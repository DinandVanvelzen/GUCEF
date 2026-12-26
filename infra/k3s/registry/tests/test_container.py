#!/usr/bin/env python3
"""Tests of the guard and the keeper of the registry image: no cluster, no registry, no share. Run by run_tests.sh."""
import contextlib
import datetime
import io
import os
import signal
import subprocess
import sys
import tempfile
import time
import unittest
import urllib.error

CONTAINER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "container")
sys.path.insert(0, CONTAINER)
sys.dont_write_bytecode = True
import guard
import keeper

NAMES = {"registry.example:30500"}
BASE = "registry.example:30500/images/"
NOW = datetime.datetime(2030, 1, 1, tzinfo=datetime.timezone.utc)


def digest(character):
    return "sha256:" + character * 64


def quiet(function, *arguments, **named):
    with contextlib.redirect_stdout(io.StringIO()) as out:
        result = function(*arguments, **named)
    return result, out.getvalue()


class GuardTest(unittest.TestCase):
    def setUp(self):
        self.folder = tempfile.TemporaryDirectory()
        self.addCleanup(self.folder.cleanup)
        self.store = os.path.join(self.folder.name, "the store")
        os.mkdir(self.store)
        self.table = os.path.join(self.folder.name, "mountinfo")
        self.mount("cifs")

    def mount(self, fs_type):
        """The mount table of a container whose store is on a file system of this type; it is replaced in one step"""
        with open(self.table + ".new", "w", encoding="utf-8") as f:
            f.write("20 1 259:2 / / rw,relatime - ext4 /dev/root rw\n")
            f.write("21 20 0:50 /x %s rw,relatime shared:1 - %s //server/share rw\n" % (self.store.replace(" ", "\\040"), fs_type))
        os.replace(self.table + ".new", self.table)

    def start(self, *program, **settings):
        environment = {**os.environ, "STORE_DIR": self.store, "GUARD_MOUNTINFO": self.table, "GUARD_INTERVAL": "0.1", "GUARD_FAILURES": "2", **settings}
        process = subprocess.Popen([sys.executable, os.path.join(CONTAINER, "guard.py")] + list(program), env=environment, stderr=subprocess.PIPE, text=True)
        self.addCleanup(process.kill)
        return process

    def test_mount_table(self):
        self.assertEqual(guard.file_system_of(self.store, self.table), ("cifs", self.store))
        self.assertEqual(guard.file_system_of(self.store + "2", self.table), ("ext4", "/"))

    def test_the_program_runs_on_the_share(self):
        process = self.start("sh", "-c", "exit 7")
        self.assertIn("is on the share", process.communicate(timeout=30)[1])
        self.assertEqual(process.returncode, 7)
        self.assertEqual(os.listdir(self.store), [])

    def test_without_the_share_nothing_starts_and_nothing_is_written(self):
        self.mount("ext4")
        marker = os.path.join(self.store, "written")
        process = self.start("touch", marker)
        self.assertIn("the share is not mounted on the node", process.communicate(timeout=30)[1])
        self.assertEqual(process.returncode, 1)
        self.assertEqual(os.listdir(self.store), [])

    def test_a_share_that_goes_away_stops_the_program(self):
        process = self.start("sleep", "60")
        time.sleep(1)
        self.assertIsNone(process.poll())
        self.mount("ext4")
        self.assertIn("stopping the program: the share is gone", process.communicate(timeout=30)[1])
        self.assertEqual(process.returncode, 1)

    def test_a_store_that_cannot_be_written_stops_the_program(self):
        process = self.start("sleep", "60")
        time.sleep(1)
        os.rename(self.store, self.store + ".gone")
        self.assertIn("cannot be written", process.communicate(timeout=30)[1])
        self.assertEqual(process.returncode, 1)

    def test_one_failed_check_does_not_stop_it(self):
        process = self.start("sleep", "60", GUARD_FAILURES="1000")
        time.sleep(0.5)
        os.rename(self.store, self.store + ".gone")
        time.sleep(1)
        os.rename(self.store + ".gone", self.store)
        self.assertIsNone(process.poll())
        process.send_signal(signal.SIGTERM)
        self.assertIn("failed", process.communicate(timeout=30)[1])
        self.assertEqual(process.returncode, 0)

    def test_a_program_that_cannot_be_started(self):
        process = self.start("/no/such/program")
        error = process.communicate(timeout=30)[1]
        self.assertIn("cannot be started", error)
        self.assertNotIn("Traceback", error)
        self.assertEqual(process.returncode, 1)


def workload(name, image, annotations=None, cron=False, init=None):
    template = {"spec": {"containers": [{"name": "main", "image": image}]}}
    if init:
        template["spec"]["initContainers"] = [{"name": "first", "image": init}]
    spec = {"jobTemplate": {"spec": {"template": template}}} if cron else {"template": template}
    return {"metadata": {"namespace": "ns", "name": name, "resourceVersion": "5", "annotations": annotations or {}}, "spec": spec}


class FakeCluster:
    def __init__(self, **objects):
        self.items, self.patches = objects, []

    def objects(self, kind):
        found = self.items.get(kind, [])
        if isinstance(found, Exception):
            raise found
        return found

    def patch(self, kind, namespace, name, patch):
        self.patches.append((kind, name, patch))


class FakeRegistry:
    def __init__(self, latest=None, tags=None, children=None):
        self.latest, self.tag_lists, self.parts, self.deleted = latest or {}, tags or {}, children or {}, []

    def digest(self, repository, reference):
        value = self.latest.get(repository, "")
        if isinstance(value, Exception):
            raise value
        return value

    def repositories(self):
        return list(self.tag_lists)

    def tags(self, repository):
        found = self.tag_lists[repository]
        if isinstance(found, Exception):
            raise found
        return found

    def children(self, repository, wanted):
        return self.parts.get(wanted, [])

    def delete(self, repository, wanted):
        self.deleted.append((repository, wanted))


class ReferenceTest(unittest.TestCase):
    def test_references(self):
        for image, expected in ((BASE + "web", ("images/web", "latest", "")), (BASE + "web:1.2", ("images/web", "1.2", "")),
                                (BASE + "web:latest@" + digest("a"), ("images/web", "latest", digest("a"))),
                                (BASE + "web@" + digest("a"), ("images/web", "", digest("a"))),
                                ("docker.io/library/web:latest", None), ("busybox", None), ("other:30500/images/web:latest", None)):
            self.assertEqual(keeper.parse_reference(image, NAMES), expected, image)


class FollowTest(unittest.TestCase):
    def follow(self, registry, dry_run=False, **objects):
        cluster = FakeCluster(**objects)
        good, _ = quiet(keeper.follow_latest, cluster, registry, NAMES, dry_run)
        return good, cluster.patches

    def test_only_followers_of_latest_are_changed(self):
        registry = FakeRegistry(latest={"images/web": digest("b")})
        good, patches = self.follow(registry, Deployment=[
            workload("old", BASE + "web:latest@" + digest("a")), workload("bare", BASE + "web:latest"),
            workload("current", BASE + "web:latest@" + digest("b")), workload("version", BASE + "web:1.0"),
            workload("digest", BASE + "web@" + digest("a")), workload("foreign", "docker.io/library/web:latest"),
            workload("held", BASE + "web:latest@" + digest("a"), {"gucef.org/follow-latest": "false"})])
        self.assertTrue(good)
        self.assertEqual([name for _, name, _ in patches], ["old", "bare"])
        self.assertEqual(patches[0][2], {"metadata": {"resourceVersion": "5"}, "spec": {"template": {"spec": {"containers": [
            {"name": "main", "image": BASE + "web:latest@" + digest("b"), "imagePullPolicy": "IfNotPresent"}]}}}})

    def test_cron_jobs_and_init_containers(self):
        registry = FakeRegistry(latest={"images/web": digest("b")})
        _, patches = self.follow(registry, CronJob=[workload("nightly", "busybox", cron=True, init=BASE + "web:latest")])
        spec = patches[0][2]["spec"]["jobTemplate"]["spec"]["template"]["spec"]
        self.assertEqual(list(spec), ["initContainers"])

    def test_nothing_changes_without_an_answer_or_a_latest(self):
        for answer, good in ((urllib.error.URLError("down"), False), ("", True)):
            result = self.follow(FakeRegistry(latest={"images/web": answer}), StatefulSet=[workload("db", BASE + "web:latest@" + digest("a"))])
            self.assertEqual(result, (good, []))

    def test_dry_run(self):
        self.assertEqual(self.follow(FakeRegistry(latest={"images/web": digest("b")}), True, Deployment=[workload("old", BASE + "web:latest")]), (True, []))


def pushed(tag, character, days):
    return {"tag": tag, "digest": digest(character), "pushed": None if days is None else NOW - datetime.timedelta(days=days)}


class RetentionTest(unittest.TestCase):
    def chosen(self, tags, used=(), count=1, children=None):
        found = keeper.images_to_delete(tags, set(used), {"latest", "candidate"}, count, 90, NOW, lambda d: (children or {}).get(d, []))
        return sorted(tag for _, names in found for tag in names)

    TAGS = [pushed("new", "a", 100), pushed("v3", "b", 200), pushed("v2", "c", 300), pushed("v1", "d", 400)]

    def test_age_and_count(self):
        self.assertEqual(self.chosen(self.TAGS), ["v1", "v2", "v3"])
        self.assertEqual(self.chosen(self.TAGS, count=3), ["v1"])
        self.assertEqual(self.chosen(self.TAGS + [pushed("fresh", "e", 1), pushed("fresh2", "f", 89)]), ["new", "v1", "v2", "v3"])

    def test_what_a_workload_uses_stays(self):
        self.assertEqual(self.chosen(self.TAGS, used=["v1"]), ["v2", "v3"])
        self.assertEqual(self.chosen(self.TAGS, used=[digest("c")]), ["v1", "v3"])

    def test_the_other_tag_of_an_image_in_use_stays(self):
        self.assertEqual(self.chosen(self.TAGS + [pushed("same-as-v1", "d", 400)], used=["same-as-v1"]), ["v2", "v3"])

    def test_latest_candidate_and_unknown_push_times_stay(self):
        self.assertEqual(self.chosen(self.TAGS + [pushed("latest", "d", 400), pushed("candidate", "c", 300)]), ["v3"])
        self.assertEqual(self.chosen(self.TAGS + [pushed("odd", "9", None)]), ["v1", "v2", "v3"])

    def test_parts_of_an_index_stay_with_it(self):
        self.assertEqual(self.chosen(self.TAGS, used=[digest("7")], children={digest("7"): [digest("d")], digest("a"): [digest("c")]}), ["v3"])

    def retain(self, cluster, registry, dry_run=False):
        return quiet(keeper.retain, cluster, registry, NAMES, {"latest"}, 1, 90, dry_run)

    def old(self):
        return {"images/web": [{"tag": t, "digest": digest(c), "pushed": datetime.datetime(year, 1, 1, tzinfo=datetime.timezone.utc)}
                               for t, c, year in (("a", "a", 2024), ("b", "b", 2023), ("c", "c", 2022))]}

    def test_deletes_only_what_no_object_names(self):
        for kind in ("Deployment", "ReplicaSet", "Job"):
            registry = FakeRegistry(tags=self.old())
            self.retain(FakeCluster(**{kind: [workload("w", BASE + "web:c")]}), registry)
            self.assertEqual(registry.deleted, [("images/web", digest("b"))], kind)

    def test_the_digest_a_pod_runs(self):
        registry = FakeRegistry(tags=self.old())
        pod = {"metadata": {"namespace": "ns", "name": "p"}, "spec": {"containers": [{"name": "m", "image": "x"}]},
               "status": {"containerStatuses": [{"image": "x", "imageID": BASE + "web@" + digest("b")}]}}
        self.retain(FakeCluster(Pod=[pod]), registry)
        self.assertEqual(registry.deleted, [("images/web", digest("c"))])

    def test_dry_run_deletes_nothing(self):
        registry = FakeRegistry(tags=self.old())
        _, text = self.retain(FakeCluster(), registry, True)
        self.assertEqual((registry.deleted, text.count("would delete")), ([], 2))

    def test_an_incomplete_answer_deletes_nothing(self):
        tags = dict(self.old(), **{"images/zoo": ValueError("the tags and the search of images/zoo differ")})
        registry = FakeRegistry(tags=tags)
        with self.assertRaises(ValueError):
            self.retain(FakeCluster(), registry)
        self.assertEqual(registry.deleted, [])
        registry = FakeRegistry(tags=self.old())
        with self.assertRaises(OSError):
            self.retain(FakeCluster(CronJob=urllib.error.URLError("down")), registry)
        self.assertEqual(registry.deleted, [])

    def test_the_search_must_agree_with_the_registry(self):
        class Answers:
            def call(self, method, path, body=None, headers=None):
                if "_zot" in path:
                    return {}, b'{"data":{"ImageList":{"Results":[{"Tag":"a","Digest":"%s","PushTimestamp":"2024-01-01T00:00:00Z"}]}}}' % digest("a").encode()
                return {}, b'{"tags":["a","b"]}'
        with self.assertRaises(ValueError):
            keeper.Registry(Answers()).tags("images/web")

    def test_times(self):
        self.assertIsNone(keeper.parse_time("0001-01-01T00:00:00Z"))
        self.assertIsNone(keeper.parse_time(None))
        self.assertEqual(keeper.parse_time("2024-05-06T07:08:09.123456789Z").minute, 8)


if __name__ == "__main__":
    unittest.main()
