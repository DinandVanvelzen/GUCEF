#!/usr/bin/env python3
"""Tests of the decision which container images a CI run builds (ci_image_plan.py, ci_plan.py) and of ci_image.sh, against a
git repository, an image registry and a buildctl of the test. Needs git and bash; no network, no container engine.
Usage: python3 projects/CI/scripts/tests/test_ci_images.py"""
import http.server
import json
import os
import subprocess
import sys
import tempfile
import threading
import unittest

SCRIPTS = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, SCRIPTS)
sys.dont_write_bytecode = True
import ci_image_plan as plan

TOKEN = "image-registry-token-of-the-test"
IMAGES = [
    {"name": "tool", "registryName": "gucef-tool", "kind": "deb", "builder": "buildkit", "serviceEnv": "deploy/tool/service.env"},
    {"name": "web", "registryName": "web", "kind": "dockerfile", "builder": "buildkit", "context": "deploy/web", "dockerfile": "deploy/web/Dockerfile"},
]


class RegistryHandler(http.server.BaseHTTPRequestHandler):
    def log_message(self, *arguments):
        pass

    def do_HEAD(self):
        self.do_GET()

    def do_GET(self):
        images, name = self.server.images, self.path.split("/")[3]
        self.server.logins.add(self.headers.get("Authorization", ""))
        body = None
        if self.server.broken:
            self.send_error(500)
            return
        if "/manifests/" in self.path and name in images:
            body = {"config": {"digest": "sha256:c"}}
        elif "/blobs/" in self.path:
            body = images[name]
        if body is None:
            self.send_error(404)
            return
        data = json.dumps(body).encode()
        self.send_response(200)
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        if self.command == "GET":
            self.wfile.write(data)


class ImageRunTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root, self.work = os.path.join(folder.name, "repo"), os.path.join(folder.name, "work")
        os.makedirs(self.root)
        os.makedirs(self.work)
        self.write("projects/CI/matrix/images.json", json.dumps({"schema": 1, "images": IMAGES}))
        self.write("projects/CI/matrix/matrix.json", json.dumps({"schema": 1, "cells": []}))
        self.write("projects/CI/matrix/products.json", json.dumps({"schema": 1, "products": []}))
        self.write("projects/CI/targets/all/GUCEF_exe_Tool/globpaths.txt", "tools/Tool/*\n")
        self.write("deploy/tool/service.env", 'IMAGE_NAME=team/gucef-tool\nIMAGE_TARGETS="GUCEF_exe_Tool"\nBOOTSTRAP_INI=tool.ini\n')
        self.write("deploy/web/Dockerfile", "FROM scratch\n")
        self.write("tools/Tool/main.cpp", "1\n")
        self.git("init", "-q", "-b", "master")
        self.first = self.commit()
        self.server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), RegistryHandler)
        self.server.images, self.server.logins, self.server.broken = {}, set(), False
        threading.Thread(target=self.server.serve_forever, daemon=True).start()
        self.addCleanup(self.server.server_close)
        self.addCleanup(self.server.shutdown)
        self.registry = "127.0.0.1:%d/images" % self.server.server_port

    def write(self, path, text):
        path = os.path.join(self.root, path)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", encoding="utf-8") as f:
            f.write(text)

    def git(self, *arguments):
        return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.invalid"] + list(arguments), cwd=self.root,
                              check=True, capture_output=True, text=True).stdout.strip()

    def commit(self, path=None):
        if path:
            self.write(path, "changed\n")
        self.git("add", "-A")
        self.git("commit", "-q", "-m", "x")
        return self.git("rev-parse", "HEAD")

    def pushed(self, commit, *names):
        for name in names or ("gucef-tool", "web"):
            name += "-deb-amd64" if name == "web" else "-deb-cxx17-amd64"
            self.server.images[name] = {"created": "2024-01-01T00:00:00.5Z", "config": {"Labels": {plan.COMMIT_LABEL: commit}}}

    def plan(self, **settings):
        """The images output of ci_plan.py"""
        output = os.path.join(self.work, "output")
        open(output, "w").close()
        environment = {k: v for k, v in os.environ.items() if not k.startswith(("CI_", "GITHUB_"))}
        environment.update({"GITHUB_OUTPUT": output, "CI_EVENT": "schedule", "CI_REF": "refs/heads/master", "CI_IMAGES_ENABLED": "true",
                            "CI_MATRIX_DIR": "projects/CI/matrix", "CI_IMAGE_REGISTRY": self.registry, "CI_IMAGE_REGISTRY_USER": "push",
                            "CI_IMAGE_REGISTRY_TOKEN": TOKEN}, **settings)
        done = subprocess.run([sys.executable, os.path.join(SCRIPTS, "ci_plan.py")], cwd=self.root, env=environment, capture_output=True, text=True)
        self.assertEqual(done.returncode, 0, done.stdout + done.stderr)
        self.assertNotIn(TOKEN, done.stdout + done.stderr)
        with open(output, encoding="utf-8") as f:
            return dict(line.rstrip("\n").split("=", 1) for line in f)["images"]

    def test_a_missing_image_is_built_without_a_change(self):
        self.assertEqual(self.plan(), "tool,web")
        self.pushed(self.first, "web")
        self.assertEqual(self.plan(), "tool")

    def test_an_unchanged_image_is_not_built(self):
        self.pushed(self.first)
        self.commit("docs/readme.txt")
        self.assertEqual(self.plan(), "")
        self.assertEqual(len(self.server.logins), 1)

    def test_a_change_builds_the_image_it_is_in(self):
        self.pushed(self.first)
        self.commit("tools/Tool/main.cpp")
        self.assertEqual(self.plan(), "tool")
        self.commit("deploy/web/page.html")
        self.assertEqual(self.plan(), "tool,web")

    def test_a_change_stays_due_until_it_is_pushed(self):
        self.pushed(self.first)
        self.commit("tools/Tool/main.cpp")
        later = self.commit("docs/readme.txt")
        self.assertEqual(self.plan(), "tool")
        self.pushed(later)
        self.assertEqual(self.plan(), "")

    def test_a_changed_entry_builds_the_image(self):
        self.pushed(self.first)
        self.write("projects/CI/matrix/images.json", json.dumps({"schema": 1, "images": [IMAGES[0], dict(IMAGES[1], buildArgs={"A": "1"})]}))
        self.commit()
        self.assertEqual(self.plan(), "web")

    def test_an_image_pushed_by_hand_counts_from_its_creation(self):
        for name in ("gucef-tool-deb-cxx17-amd64", "web-deb-amd64"):
            self.server.images[name] = {"created": "2037-01-01T00:00:00Z", "config": {}}
        self.assertEqual(self.plan(), "")
        self.server.images["web-deb-amd64"]["created"] = "2001-01-01T00:00:00Z"
        self.assertEqual(self.plan(), "web")

    def test_a_commit_that_is_not_in_the_repository(self):
        self.pushed("0123456789abcdef0123456789abcdef01234567", "web")
        self.pushed(self.first, "gucef-tool")
        self.assertEqual(self.plan(), "web")

    def test_a_manual_run_without_inputs_is_the_nightly_run(self):
        self.pushed(self.first, "web")
        self.commit("tools/Tool/main.cpp")
        nightly = self.plan()
        self.assertEqual(self.plan(CI_EVENT="workflow_dispatch", CI_IMAGES="", CI_PACKAGES="", CI_FORCE=""), nightly)
        self.assertEqual(nightly, "tool")

    def test_inputs_narrow_and_force(self):
        self.pushed(self.first)
        manual = {"CI_EVENT": "workflow_dispatch"}
        self.assertEqual(self.plan(CI_IMAGES="web", **manual), "web")
        self.assertEqual(self.plan(CI_IMAGES="all", **manual), "tool,web")
        self.assertEqual(self.plan(CI_IMAGES="none", CI_FORCE="true", **manual), "")
        self.assertEqual(self.plan(CI_FORCE="true", **manual), "tool,web")

    def test_a_scratch_branch_builds_only_named_images(self):
        scratch = {"CI_EVENT": "workflow_dispatch", "CI_REF": "refs/heads/scratch/x"}
        self.assertEqual(self.plan(**scratch), "")
        self.assertEqual(self.plan(CI_IMAGES="web", **scratch), "web")

    def test_a_registry_that_fails_leaves_the_changes_of_the_run(self):
        self.server.broken = True
        self.commit("tools/Tool/main.cpp")
        self.assertEqual(self.plan(CI_EVENT="push", CI_BEFORE=self.first), "tool")

    def test_latest_is_newer(self):
        second = self.commit("docs/readme.txt")
        self.pushed(second)

        def newer(commit):
            environment = dict(os.environ, CI_IMAGE_REGISTRY=self.registry, CI_MATRIX_DIR="projects/CI/matrix")
            return subprocess.run([sys.executable, os.path.join(SCRIPTS, "ci_image_plan.py"), "--latest-is-newer", "web", commit],
                                  cwd=self.root, env=environment, capture_output=True).returncode
        self.assertEqual((newer(self.first), newer(second)), (0, 1))
        self.pushed(self.first)
        self.assertEqual(newer(second), 1)

    def test_images_json_is_checked(self):
        for entry in ({"name": "a"}, {"name": "A b", "serviceEnv": "x"}, {"name": "a", "kind": "other"}, {"name": "a", "kind": "dockerfile", "dockerfile": "x"},
                      {"name": "a", "serviceEnv": "x", "format": "msi"}, {"name": "a", "serviceEnv": "x", "cxx": "12"}, {"name": "a", "serviceEnv": "x", "arch": "x86"}):
            with self.assertRaises(ValueError):
                plan.parse_images(json.dumps({"schema": 1, "images": [entry]}), "images.json")

    def test_the_name_in_the_registry_says_the_variant(self):
        def repository(**entry):
            return plan.parse_images(json.dumps({"schema": 1, "images": [dict({"name": "a", "serviceEnv": "x"}, **entry)]}), "images.json")[0]["repository"]
        self.assertEqual(repository(), "a-deb-cxx17-amd64")
        self.assertEqual(repository(format="rpm", cxx="20", arch="arm64"), "a-rpm-cxx20-arm64")
        self.assertEqual(repository(kind="dockerfile", context="x", dockerfile="x/Dockerfile"), "a-deb-amd64")

    def build(self, image, commit, **settings):
        """Runs ci_image.sh with a buildctl and a build_image.sh of the test. (exit code, output, calls, report)"""
        tools = os.path.join(self.work, "bin")
        calls = os.path.join(self.work, "calls")
        os.makedirs(tools, exist_ok=True)
        open(calls, "w").close()
        with open(os.path.join(tools, "buildctl"), "w", encoding="utf-8") as f:
            f.write('#!/bin/bash\necho "buildctl $*" >> "$CALLS"\ngrep -c auth "$DOCKER_CONFIG/config.json" > /dev/null || exit 1\n'
                    'while [ $# -gt 0 ]; do [ "$1" != --metadata-file ] || echo "{\\"containerimage.digest\\": \\"sha256:%s\\"}" > "$2"; shift; done\n' % ("d" * 64))
        with open(os.path.join(self.work, "build_image.sh"), "w", encoding="utf-8") as f:
            f.write('#!/bin/bash\necho "build_image $*" >> "$CALLS"\ncat "$REGISTRY_TOKEN_FILE"; echo\n'
                    'while [ $# -gt 0 ]; do [ "$1" != --digest-file ] || echo "sha256:%s" > "$2"; shift; done\n' % ("e" * 64))
        os.chmod(os.path.join(tools, "buildctl"), 0o755)
        environment = {k: v for k, v in os.environ.items() if not k.startswith(("CI_", "GITHUB_"))}
        environment.update({"PATH": tools + ":" + os.environ["PATH"], "CALLS": calls, "CI_IMAGES": image, "CI_SHA": commit, "CI_RUN_ID": "7",
                            "CI_REF": "refs/heads/master", "CI_SERVER_URL": "http://git.example:3000", "CI_REGISTRY_OWNER": "team",
                            "CI_REGISTRY_TOKEN": "git-token-of-the-test", "CI_IMAGE_REGISTRY": self.registry, "CI_IMAGE_REGISTRY_USER": "push",
                            "CI_IMAGE_REGISTRY_TOKEN": TOKEN, "CI_IMAGE_REPORT_DIR": os.path.join(self.work, "report"),
                            "CI_BUILD_IMAGE_SCRIPT": os.path.join(self.work, "build_image.sh"), "RUNNER_TEMP": self.work}, **settings)
        done = subprocess.run(["bash", os.path.join(SCRIPTS, "ci_image.sh")], cwd=self.root, env=environment, capture_output=True, text=True)
        with open(calls, encoding="utf-8") as f:
            called = f.read()
        with open(os.path.join(self.work, "report", "images", "images.json"), encoding="utf-8") as f:
            report = json.load(f)["images"]
        for secret in (TOKEN, "git-token-of-the-test"):
            self.assertNotIn(secret, done.stdout + done.stderr + called + json.dumps(report))
        return done.returncode, done.stdout + done.stderr, called, report

    def test_a_dockerfile_image_is_pushed_with_its_version_candidate_and_latest(self):
        code, output, called, report = self.build("web", self.first)
        self.assertEqual(code, 0, output)
        names = ",".join("%s/web-deb-amd64:%s" % (self.registry, tag) for tag in ("sha-" + self.first[:12], "candidate", "latest"))
        self.assertIn('name=%s"' % names, called)
        self.assertIn("label:org.gucef.commit=" + self.first, called)
        self.assertEqual((report[0]["status"], report[0]["digest"]), ("ok", "sha256:" + "d" * 64))

    def test_latest_does_not_go_back(self):
        second = self.commit("docs/readme.txt")
        self.pushed(second)
        code, output, called, _ = self.build("web", self.first)
        self.assertEqual(code, 0, output)
        self.assertNotIn("web-deb-amd64:latest", called)
        self.assertIn("web-deb-amd64:sha-" + self.first[:12], called)

    def test_a_base_is_built_once(self):
        entry = dict(IMAGES[1], base={"gitContext": "https://example.invalid/base.git#v1", "dockerfile": "Dockerfile"})
        self.write("projects/CI/matrix/images.json", json.dumps({"schema": 1, "images": [entry]}))
        _, output, called, _ = self.build("web", self.first)
        self.assertEqual(called.count("buildctl build"), 2, output)
        self.assertIn("build-arg:BASE=%s/web-base-deb-amd64:" % self.registry, called)
        self.server.images["web-base-deb-amd64"] = {}
        self.assertEqual(self.build("web", self.first)[2].count("buildctl build"), 1)

    def test_a_source_image_uses_the_development_image_of_the_registry(self):
        self.write("projects/CI/matrix/images.json", json.dumps({"schema": 1, "images": [dict(IMAGES[0], kind="source")]}))
        code, output, called, _ = self.build("tool", self.first)
        self.assertEqual(code, 0, output)
        self.assertIn("--dev-image %s/github-gucef-dev-base-deb-amd64:latest" % self.registry, called)
        self.assertIn("--also-tag latest", called)

    def test_a_scratch_image_goes_to_the_registry_of_the_ci_server(self):
        code, output, called, _ = self.build("web", self.first, CI_REF="refs/heads/scratch/x", CI_SCRATCH_OWNER="team-scratch")
        self.assertEqual(code, 0, output)
        self.assertIn("git.example:3000/team-scratch/web-deb-amd64:scratch-7", called)
        self.assertNotIn(":latest", called)
        self.assertNotIn(self.registry, called)

    def test_without_the_image_registry_published_images_go_to_the_ci_server(self):
        _, _, called, _ = self.build("web", self.first, CI_IMAGE_REGISTRY="")
        self.assertIn("git.example:3000/team/web-deb-amd64:latest", called)

    def test_a_project_in_a_subdir_of_the_repository(self):
        code, output, called, _ = self.build("web", self.first, CI_PROJECT_DIR=self.root, GITHUB_WORKSPACE=self.work)
        self.assertEqual(code, 0, output)
        self.assertIn("web-deb-amd64:latest", called)

    def test_a_missing_token_is_reported(self):
        code, output, called, report = self.build("web", self.first, CI_IMAGE_REGISTRY_TOKEN="")
        self.assertEqual((code, called, report[0]["status"]), (1, "", "failed"))
        self.assertIn("CI_IMAGE_REGISTRY_TOKEN is not set", output)


class ImagesOfThisRepositoryTest(unittest.TestCase):
    def test_every_file_an_entry_names_exists(self):
        root = os.path.abspath(os.path.join(SCRIPTS, "..", "..", ".."))
        images = plan.load_images(os.path.join(root, "projects/CI/matrix"))
        self.assertTrue(images)
        before = os.getcwd()
        os.chdir(root)
        self.addCleanup(os.chdir, before)
        for image in images:
            for key in ("serviceEnv", "dockerfile", "context"):
                self.assertTrue(os.path.exists(image.get(key, ".")), "%s of %s" % (key, image["name"]))
            if image["kind"] != "dockerfile":
                self.assertEqual(plan.env_value(image["serviceEnv"], "IMAGE_NAME").split("/")[-1], image["registryName"])
                bootstrap = os.path.join(os.path.dirname(image["serviceEnv"]), plan.env_value(image["serviceEnv"], "BOOTSTRAP_INI"))
                self.assertTrue(os.path.isfile(bootstrap), bootstrap)
            self.assertNotIn("*", plan.image_globs(image), image["name"])


if __name__ == "__main__":
    unittest.main()
