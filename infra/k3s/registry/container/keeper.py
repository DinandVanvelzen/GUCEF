#!/usr/bin/env python3
"""Keeps the workloads of the cluster on the images of the registry, and the registry free of images nobody needs.

Rollout of 'latest'. A workload follows 'latest' when its image is <registry>/<name>:latest or
<registry>/<name>:latest@sha256:<digest>. When 'latest' of the registry is another image, the keeper writes
<registry>/<name>:latest@sha256:<new digest> with imagePullPolicy IfNotPresent into the workload, and Kubernetes rolls it out.
A pod therefore always names one exact image: a node that has it starts the pod without the registry. A workload with any
other tag, or with a digest only, is pinned and never changed. The annotation gucef.org/follow-latest: "false" on a workload
stops the rollouts as well.

Retention, once a day. An image is deleted only when all of this holds: no pod and no workload (also not a scaled down one,
or an old revision a rollback goes to) names it by tag or digest, none of its tags is 'latest' or in KEEPER_KEEP_TAGS, it is
not among the newest KEEPER_KEEP_COUNT of its repository, and it was pushed more than KEEPER_KEEP_DAYS days ago. When the
cluster or the registry does not answer completely, nothing is deleted.

Usage: keeper.py [--once] [--dry-run]
  --once     one rollout pass and one retention pass, then exit; exit code 1 when one of them failed
  --dry-run  says what would change, changes nothing
Environment:
  KEEPER_REGISTRY_URL     the registry as the keeper reaches it, for example http://registry.registry.svc.cluster.local:30500
  KEEPER_REGISTRY_NAMES   the names of the registry in image references, space separated host:port
  KEEPER_USER             user of the registry; its password is in the file KEEPER_PASSWORD_FILE
  KEEPER_FOLLOW           false: no rollouts (default true)
  KEEPER_FOLLOW_SECONDS   seconds between two rollout passes (default 120)
  KEEPER_KEEP_COUNT       newest images kept per repository (default 10)
  KEEPER_KEEP_DAYS        days every image is kept after its push (default 90)
  KEEPER_KEEP_TAGS        further tags that are always kept, space separated (default "candidate")
  KEEPER_API_URL, KEEPER_API_TOKEN_FILE, KEEPER_API_CA_FILE   the Kubernetes API (default: that of the pod)
"""
import base64
import datetime
import json
import os
import re
import ssl
import sys
import time
import urllib.error
import urllib.parse
import urllib.request

SERVICE_ACCOUNT = "/var/run/secrets/kubernetes.io/serviceaccount/"
MANIFEST_TYPES = ", ".join(["application/vnd.oci.image.index.v1+json", "application/vnd.oci.image.manifest.v1+json",
                            "application/vnd.docker.distribution.manifest.list.v2+json",
                            "application/vnd.docker.distribution.manifest.v2+json"])
DIGEST = re.compile(r"^sha256:[0-9a-f]{64}$")
# kind: (API path, path of the pod template, whether the keeper rolls out 'latest')
WORKLOADS = {
    "Deployment": ("apis/apps/v1", "deployments", ("spec", "template"), True),
    "StatefulSet": ("apis/apps/v1", "statefulsets", ("spec", "template"), True),
    "DaemonSet": ("apis/apps/v1", "daemonsets", ("spec", "template"), True),
    "CronJob": ("apis/batch/v1", "cronjobs", ("spec", "jobTemplate", "spec", "template"), True),
    "ReplicaSet": ("apis/apps/v1", "replicasets", ("spec", "template"), False),
    "ControllerRevision": ("apis/apps/v1", "controllerrevisions", ("data", "spec", "template"), False),
    "Job": ("apis/batch/v1", "jobs", ("spec", "template"), False),
    "Pod": ("api/v1", "pods", (), False),
}


def log(message):
    print("keeper: " + message, flush=True)


def parse_reference(image, names):
    """(repository, tag, digest) of an image of this registry, None for an image of another one."""
    host, _, rest = image.partition("/")
    if host not in names or not rest:
        return None
    rest, _, digest = rest.partition("@")
    repository, colon, tag = rest.rpartition(":")
    if not colon:
        repository, tag = rest, ""
    if not tag and not digest:
        tag = "latest"
    return repository, tag, digest


class Http:
    def __init__(self, base, headers, context=None):
        self.base, self.headers, self.context = base.rstrip("/"), headers, context

    def call(self, method, path, body=None, headers=None):
        request = urllib.request.Request(self.base + path, data=body, method=method, headers={**self.headers, **(headers or {})})
        with urllib.request.urlopen(request, timeout=60, context=self.context) as answer:
            return answer.headers, answer.read()


class Cluster:
    def __init__(self, http):
        self.http = http

    def objects(self, kind):
        api, plural = WORKLOADS[kind][:2]
        items, token = [], ""
        while True:
            query = "?limit=500" + ("&continue=" + urllib.parse.quote(token) if token else "")
            page = json.loads(self.http.call("GET", "/%s/%s%s" % (api, plural, query))[1])
            items += page.get("items") or []
            token = (page.get("metadata") or {}).get("continue") or ""
            if not token:
                return items

    def patch(self, kind, namespace, name, patch):
        api, plural = WORKLOADS[kind][:2]
        self.http.call("PATCH", "/%s/namespaces/%s/%s/%s" % (api, namespace, plural, name), json.dumps(patch).encode(),
                       {"Content-Type": "application/strategic-merge-patch+json"})


class Registry:
    def __init__(self, http):
        self.http = http

    def digest(self, repository, reference):
        """The digest of a tag or digest, empty when the registry does not have it."""
        try:
            headers, _ = self.http.call("HEAD", "/v2/%s/manifests/%s" % (repository, reference), headers={"Accept": MANIFEST_TYPES})
        except urllib.error.HTTPError as error:
            if error.code == 404:
                return ""
            raise
        digest = headers.get("Docker-Content-Digest", "")
        if not DIGEST.match(digest):
            raise ValueError("no digest for %s:%s" % (repository, reference))
        return digest

    def repositories(self):
        names, last = [], ""
        while True:
            query = "?n=500" + ("&last=" + urllib.parse.quote(last, safe="") if last else "")
            page = json.loads(self.http.call("GET", "/v2/_catalog" + query)[1])["repositories"] or []
            new = [name for name in page if name not in names]
            names += new
            if not new or len(page) < 500:
                return names
            last = page[-1]

    def tags(self, repository):
        """[{tag, digest, pushed}], pushed as a datetime or None when it is not known"""
        query = '{ImageList(repo:%s){Results{Tag Digest PushTimestamp}}}' % json.dumps(repository)
        answer = json.loads(self.http.call("GET", "/v2/_zot/ext/search?query=" + urllib.parse.quote(query))[1])
        if answer.get("errors"):
            raise ValueError("the registry did not list %s: %s" % (repository, answer["errors"]))
        listed = [{"tag": r["Tag"], "digest": r["Digest"], "pushed": parse_time(r.get("PushTimestamp"))}
                  for r in answer["data"]["ImageList"]["Results"] or []]
        # the search works on a database beside the images: use it only when it agrees with the registry
        real = json.loads(self.http.call("GET", "/v2/%s/tags/list" % repository)[1]).get("tags") or []
        if sorted(real) != sorted(r["tag"] for r in listed):
            raise ValueError("the tags and the search of %s differ" % repository)
        return listed

    def children(self, repository, digest):
        """The images an index (a multi platform image, an attestation) consists of"""
        body = json.loads(self.http.call("GET", "/v2/%s/manifests/%s" % (repository, digest), headers={"Accept": MANIFEST_TYPES})[1])
        return [m["digest"] for m in body.get("manifests") or []]

    def delete(self, repository, digest):
        self.http.call("DELETE", "/v2/%s/manifests/%s" % (repository, digest))


def parse_time(text):
    match = re.match(r"^(\d{4}-\d\d-\d\dT\d\d:\d\d:\d\d)(\.\d+)?Z$", text or "")
    if not match:
        return None
    value = datetime.datetime.fromisoformat(match.group(1) + "+00:00")
    return value if value.year > 2000 else None


def template_of(item, kind):
    for key in WORKLOADS[kind][2]:
        item = (item or {}).get(key)
    return item or {}


def containers_of(template):
    spec = template.get("spec") or {}
    return [(field, c) for field in ("initContainers", "containers", "ephemeralContainers") for c in spec.get(field) or []]


def follow_latest(cluster, registry, names, dry_run):
    """Rolls out 'latest'. False when something could not be read or changed."""
    good, latest = True, {}
    for kind, (_, _, path, follows) in WORKLOADS.items():
        if not follows:
            continue
        for item in cluster.objects(kind):
            meta = item["metadata"]
            where = "%s %s/%s" % (kind, meta["namespace"], meta["name"])
            if (meta.get("annotations") or {}).get("gucef.org/follow-latest") == "false":
                continue
            changes, texts = {}, []
            for field, container in containers_of(template_of(item, kind)):
                reference = parse_reference(container.get("image", ""), names)
                if field == "ephemeralContainers" or not reference or reference[1] != "latest":
                    continue
                repository, _, current = reference
                if repository not in latest:
                    try:
                        latest[repository] = registry.digest(repository, "latest")
                    except (OSError, ValueError) as error:
                        log("the registry did not name latest of %s: %s" % (repository, error))
                        latest[repository] = None
                if latest[repository] == "":
                    log("%s: the registry has no %s:latest" % (where, repository))
                if not latest[repository]:
                    good = good and latest[repository] is not None
                    continue
                if latest[repository] == current:
                    continue
                image = "%s:latest@%s" % (container["image"].partition("/")[0] + "/" + repository, latest[repository])
                changes.setdefault(field, []).append({"name": container["name"], "image": image, "imagePullPolicy": "IfNotPresent"})
                texts.append("%s %s -> %s" % (repository, current[:19] or "latest", latest[repository][:19]))
            if not changes:
                continue
            log("%s%s: %s" % ("(dry run) " if dry_run else "", where, ", ".join(texts)))
            if dry_run:
                continue
            patch = {"spec": changes}
            for key in reversed(path):
                patch = {key: patch}
            # refused by the API when the workload was changed since it was read; the next pass sees the new state
            patch["metadata"] = {"resourceVersion": meta["resourceVersion"]}
            try:
                cluster.patch(kind, meta["namespace"], meta["name"], patch)
            except OSError as error:
                log("%s was not changed: %s" % (where, error))
                good = False
    return good


def images_in_use(cluster, names):
    """The tags and digests the cluster names, as {repository: set of tags and digests}"""
    used = {}
    for kind in WORKLOADS:
        for item in cluster.objects(kind):
            images = [c.get("image", "") for _, c in containers_of(template_of(item, kind) if kind != "Pod" else item)]
            if kind == "Pod":
                status = item.get("status") or {}
                for field in ("initContainerStatuses", "containerStatuses", "ephemeralContainerStatuses"):
                    for state in status.get(field) or []:
                        images += [state.get("image", ""), state.get("imageID", "").replace("docker-pullable://", "")]
            for image in images:
                reference = parse_reference(image, names)
                if reference:
                    used.setdefault(reference[0], set()).update(value for value in reference[1:] if value)
    return used


def images_to_delete(tags, used, keep_tags, keep_count, keep_days, now, children=lambda digest: []):
    """The digests of one repository that nothing keeps, as [(digest, [tags])]"""
    images = {}
    for entry in tags:
        image = images.setdefault(entry["digest"], {"tags": [], "pushed": []})
        image["tags"].append(entry["tag"])
        image["pushed"].append(entry["pushed"])
    limit = now - datetime.timedelta(days=keep_days)
    kept = {digest for digest, image in images.items()
            if digest in used or used.intersection(image["tags"]) or keep_tags.intersection(image["tags"])
            or None in image["pushed"] or max(image["pushed"]) > limit}
    by_age = sorted((digest for digest in images if None not in images[digest]["pushed"]),
                    key=lambda digest: max(images[digest]["pushed"]), reverse=True)
    kept.update(by_age[:keep_count])
    candidates = [digest for digest in images if digest not in kept]
    if candidates:
        # a part of an index that stays, or that is in use by its digest only, stays with it
        for digest in kept | {value for value in used if DIGEST.match(value)}:
            kept.update(children(digest))
    return [(digest, sorted(images[digest]["tags"])) for digest in candidates if digest not in kept]


def retain(cluster, registry, names, keep_tags, keep_count, keep_days, dry_run):
    now = datetime.datetime.now(datetime.timezone.utc)
    used = images_in_use(cluster, names)
    planned = []
    for repository in registry.repositories():
        def children(digest):
            try:
                return registry.children(repository, digest)
            except urllib.error.HTTPError as error:
                if error.code == 404:      # an image in use that the registry never had
                    return []
                raise
        planned += [(repository, digest, tags) for digest, tags in
                    images_to_delete(registry.tags(repository), used.get(repository, set()), keep_tags, keep_count, keep_days, now, children)]
    if not planned:
        log("retention: nothing to delete")
        return
    used = images_in_use(cluster, names)       # what came into use meanwhile
    for repository, digest, tags in planned:
        if digest in used.get(repository, set()) or used.get(repository, set()).intersection(tags):
            continue
        log("retention: %s %s (%s)" % ("would delete" if dry_run else "deleting", repository + "@" + digest, ", ".join(tags)))
        if not dry_run:
            registry.delete(repository, digest)


def read_file(path):
    with open(path, encoding="utf-8") as f:
        return f.read().strip()


def main(arguments):
    if set(arguments) - {"--once", "--dry-run"}:
        print(__doc__, file=sys.stderr)
        return 2
    once, dry_run = "--once" in arguments, "--dry-run" in arguments
    env = os.environ
    names = set(env["KEEPER_REGISTRY_NAMES"].split())
    login = "%s:%s" % (env["KEEPER_USER"], read_file(env["KEEPER_PASSWORD_FILE"]))
    registry = Registry(Http(env["KEEPER_REGISTRY_URL"], {"Authorization": "Basic " + base64.b64encode(login.encode()).decode()}))
    follow = env.get("KEEPER_FOLLOW", "true") != "false"
    follow_seconds = int(env.get("KEEPER_FOLLOW_SECONDS", "120"))
    keep_tags = {"latest"} | set(env.get("KEEPER_KEEP_TAGS", "candidate").split())
    keep_count, keep_days = int(env.get("KEEPER_KEEP_COUNT", "10")), int(env.get("KEEPER_KEEP_DAYS", "90"))
    if keep_count < 1 or keep_days < 1:
        print("keeper: KEEPER_KEEP_COUNT and KEEPER_KEEP_DAYS must be at least 1", file=sys.stderr)
        return 2
    api_url = env.get("KEEPER_API_URL", "https://kubernetes.default.svc")
    context = ssl.create_default_context(cafile=env.get("KEEPER_API_CA_FILE", SERVICE_ACCOUNT + "ca.crt")) if api_url.startswith("https:") else None
    next_retention = time.monotonic() + (0 if once else 3600)
    while True:
        good = True
        # the token of a service account is renewed in its file
        cluster = Cluster(Http(api_url, {"Authorization": "Bearer " + read_file(env.get("KEEPER_API_TOKEN_FILE", SERVICE_ACCOUNT + "token"))}, context))
        try:
            good = not follow or follow_latest(cluster, registry, names, dry_run)
        except (OSError, ValueError, KeyError) as error:
            log("the rollout pass failed: %s" % error)
            good = False
        if time.monotonic() >= next_retention:
            next_retention = time.monotonic() + 86400
            try:
                retain(cluster, registry, names, keep_tags, keep_count, keep_days, dry_run)
            except (OSError, ValueError, KeyError, TypeError) as error:
                log("the retention pass stopped, nothing more is deleted: %s" % error)
                good = False
        if once:
            return 0 if good else 1
        time.sleep(follow_seconds)


if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv[1:]))
    except KeyboardInterrupt:
        sys.exit(0)
