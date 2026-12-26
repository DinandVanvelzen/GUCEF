#!/usr/bin/env python3
"""Decides which container images of images.json a CI run builds. Used by ci_plan.py and ci_image.sh.

A nightly run, a push and a manual run without the input 'images' build the images that need it:
  - the registry has no 'latest' of the image, or
  - files the image is made of changed between the commit 'latest' was built from and the commit of the run. CI writes that
    commit into the image as the label org.gucef.commit, so a change stays due until an image with it was pushed, also
    when a run failed. An image without the label was pushed by hand: the commits after its creation count.
Without a registry that can be asked, the changes of the run (a push) or of the change window decide.
A run of a branch that is not published (a scratch snapshot) builds only the images it names.

images.json (hand maintained): { "schema": 1, "images": [ { ... } ] }, with per image
  name, registryName   the name in CI_IMAGES, and the last part of the image name in the registry
  format, cxx, arch    the variant: deb (default) or rpm; the C++ standard its programs are compiled for (default "17"; for
                       dockerfile default none); amd64 (default) or arm64. They are part of the name of the image in the
                       registry, <registryName>-<format>-cxx<NN>-<arch>, so every variant has a latest of its own
  builder              buildkit
  kind                 deb (default): the Debian packages of its program (serviceEnv), nothing is compiled
                       source: compiled in the development image from the checkouts (serviceEnv)
                       dockerfile: a Dockerfile of its own (dockerfile, context, buildArgs); with 'base' (gitContext,
                       dockerfile, buildArgs) an image is built first that the Dockerfile gets as its argument BASE
  serviceEnv           the service file (infra/k3s/gucef_service/service.env.example), for deb and source
  paths                globs of files the image is made of, relative to the project: for deb and source in addition to
                       those of its programs, for dockerfile in place of the whole context

usage: ci_image_plan.py --latest-is-newer NAME COMMIT   exit code 0 when 'latest' of the image was built from a commit that
                                                        COMMIT is an ancestor of
Environment: CI_IMAGE_REGISTRY (host:port/path), CI_IMAGE_REGISTRY_USER, CI_IMAGE_REGISTRY_TOKEN or
CI_IMAGE_REGISTRY_TOKEN_FILE, CI_MATRIX_DIR (default projects/CI/matrix)
"""
import base64
import fnmatch
import json
import os
import re
import subprocess
import sys
import urllib.error
import urllib.request

COMMIT_LABEL = "org.gucef.commit"
INDEX_TYPES = ["application/vnd.oci.image.index.v1+json", "application/vnd.docker.distribution.manifest.list.v2+json"]
MANIFEST_TYPES = INDEX_TYPES + ["application/vnd.oci.image.manifest.v1+json", "application/vnd.docker.distribution.manifest.v2+json"]
KINDS = {"deb": ("serviceEnv",), "source": ("serviceEnv",), "dockerfile": ("dockerfile", "context")}
NAME = re.compile(r"^[a-z0-9][a-z0-9._-]*$")
VARIANTS = {"format": ("deb", "rpm"), "cxx": ("", "98", "11", "14", "17", "20", "23"), "arch": ("amd64", "arm64")}


def load_images(matrix_dir):
    """The entries of images.json, checked, with their defaults filled in. An empty list without the file."""
    path = os.path.join(matrix_dir, "images.json")
    if not os.path.isfile(path):
        return []
    with open(path, encoding="utf-8") as f:
        return parse_images(f.read(), path)


def registry_name(image):
    """The name of an image in the registry, with its variant: the same as registry_repository of infra/k3s/common/registry.sh"""
    return "-".join([image["registryName"], image["format"]] + (["cxx" + image["cxx"]] if image["cxx"] else []) + [image["arch"]])


def parse_images(text, path):
    data = json.loads(text)
    if data.get("schema") != 1:
        raise ValueError("%s: schema %r is not supported, expected 1" % (path, data.get("schema")))
    images = []
    for entry in data.get("images", []):
        image = dict({"registryName": entry.get("name", ""), "builder": "buildkit", "kind": "deb", "paths": [], "format": "deb",
                      "cxx": "" if entry.get("kind") == "dockerfile" else "17", "arch": "amd64"}, **entry)
        if image["kind"] not in KINDS or not all(isinstance(image.get(key), str) and NAME.match(image[key]) for key in ("name", "registryName", "builder")) \
                or not all(isinstance(image.get(key), str) and image[key] for key in KINDS[image["kind"]]) \
                or not all(image[key] in values for key, values in VARIANTS.items()):
            raise ValueError("%s: invalid entry %r" % (path, entry))
        image["repository"] = registry_name(image)
        images.append(image)
    return images


def select_images(images, words):
    """The images CI_IMAGES names: names or 'all'. Raises ValueError for a name that is not in images.json."""
    if "all" in words:
        return images
    unknown = [w for w in words if w not in [i["name"] for i in images]]
    if unknown:
        raise ValueError("unknown image(s): %s. Known images: %s (or all)" % (", ".join(unknown), ", ".join(i["name"] for i in images) or "none"))
    return [i for i in images if i["name"] in words]


def read_lines(path):
    if not os.path.isfile(path):
        return []
    with open(path, encoding="utf-8") as f:
        return [line.strip().replace("\\", "/").replace("//", "/") for line in f if line.strip()]


def env_value(path, key):
    value = ""
    for line in read_lines(path):
        if line.startswith(key + "="):
            value = line[len(key) + 1:].strip().strip("\"'")
    return value


def image_globs(image, targets_dir="projects/CI/targets"):
    """The globs of the files the image is made of"""
    globs = list(image["paths"])
    if image["kind"] == "dockerfile":
        return [image["dockerfile"]] + (globs or [image["context"].rstrip("/") + "/*"])
    globs.append(os.path.dirname(image["serviceEnv"]) + "/" + env_value(image["serviceEnv"], "BOOTSTRAP_INI"))
    globs.append(image["serviceEnv"])
    globs += ["infra/k3s/gucef_service/docker/*", "infra/k3s/gucef_service/scripts/build_image.sh",
              "infra/k3s/gucef_service/scripts/stage_install.sh", "infra/k3s/gucef_service/scripts/check_libs.sh"]
    if image["kind"] == "source":
        globs.append(os.path.normpath(os.path.join(os.path.dirname(image["serviceEnv"]), env_value(image["serviceEnv"], "DOCKERFILE") or "Dockerfile")))
    for target in env_value(image["serviceEnv"], "IMAGE_TARGETS").split():
        found = read_lines("%s/all/%s/globpaths.txt" % (targets_dir, target)) + read_lines("%s/linux64/%s/globpaths.txt" % (targets_dir, target))
        if not found:
            return ["*"]        # it is not known what the program is made of: any change counts
        globs += found
    for extra in env_value(image["serviceEnv"], "EXTRA_PROGRAMS").split():
        globs.append(extra.partition("=")[2] + "/*")
    return globs


def git(*arguments):
    done = subprocess.run(["git", "-c", "safe.directory=*"] + list(arguments), capture_output=True, text=True)
    return done.stdout if done.returncode == 0 else None


def files_since(reference):
    """The files changed since ('commit', hash) or ('time', timestamp), None when git does not know the commit"""
    kind, value = reference
    if kind == "commit":
        out = git("diff", "--name-only", "--relative", value, "HEAD")
    else:
        out = git("log", "--since=" + value, "--name-only", "--relative", "--pretty=format:")
    return None if out is None else sorted({line for line in out.splitlines() if line})


def entry_changed(image, commit, matrix_dir):
    """True when images.json says something else about how the image is made than at the commit"""
    text = git("show", "%s:./%s/images.json" % (commit, matrix_dir.strip("/")))
    try:
        before = parse_images(text or "", "images.json")
    except ValueError:
        return False        # the list of that commit is not known or of another form: the files decide
    return image not in before


class ImageRegistry:
    """The registry the published images are in: <host:port>/<path>/<repository>"""

    def __init__(self, location, user, token):
        self.host, _, self.path = location.partition("/")
        self.headers = {}
        if user and token:
            self.headers["Authorization"] = "Basic " + base64.b64encode(("%s:%s" % (user, token)).encode()).decode()

    def get(self, name, kind, reference, accept):
        request = urllib.request.Request("http://%s/v2/%s%s/%s/%s" % (self.host, self.path + "/" if self.path else "", name, kind, reference),
                                         headers=dict(self.headers, Accept=", ".join(accept)))
        with urllib.request.urlopen(request, timeout=30) as answer:
            return json.loads(answer.read())

    def latest(self, name):
        """What 'latest' of the image was made from: ('commit', hash), ('time', timestamp), or None when there is none"""
        try:
            manifest = self.get(name, "manifests", "latest", MANIFEST_TYPES)
        except urllib.error.HTTPError as error:
            if error.code == 404:
                return None
            raise
        if manifest.get("manifests"):
            platforms = [m for m in manifest["manifests"] if (m.get("platform") or {}).get("architecture") == "amd64"] or manifest["manifests"]
            manifest = self.get(name, "manifests", platforms[0]["digest"], MANIFEST_TYPES)
        config = self.get(name, "blobs", manifest["config"]["digest"], ["*/*"])
        commit = ((config.get("config") or {}).get("Labels") or {}).get(COMMIT_LABEL, "")
        if re.match(r"^[0-9a-f]{12,64}$", commit):
            return ("commit", commit)
        # the time without its fraction, which git does not read
        return ("time", re.sub(r"\.\d+", "", config.get("created") or "") or "1970-01-02T00:00:00Z")


def registry_from_environment():
    """The registry of the published images, None when CI has none configured"""
    location = os.environ.get("CI_IMAGE_REGISTRY", "")
    if not location:
        return None
    token = os.environ.get("CI_IMAGE_REGISTRY_TOKEN", "")
    if not token and os.path.isfile(os.environ.get("CI_IMAGE_REGISTRY_TOKEN_FILE", "")):
        with open(os.environ["CI_IMAGE_REGISTRY_TOKEN_FILE"], encoding="utf-8") as f:
            token = f.read().strip()
    return ImageRegistry(location, os.environ.get("CI_IMAGE_REGISTRY_USER", ""), token)


def due_images(images, registry, run_files, matrix_dir="projects/CI/matrix", say=print):
    """The images that are missing from the registry or that changed since their 'latest'"""
    due = []
    for image in images:
        reference, files, why = None, run_files, "changes of this run"
        if registry:
            try:
                reference = registry.latest(image["repository"])
                if reference is None:
                    say("image %s: build, the registry has no latest" % image["name"])
                    due.append(image)
                    continue
            except (OSError, ValueError, KeyError) as error:
                say("WARNING: image %s: the registry did not say what latest is (%s): the changes of this run decide" % (image["name"], error))
        if reference:
            files = files_since(reference)
            why = "changes since %s" % reference[1][:19]
            if files is None:
                say("image %s: build, the commit %s of its latest is not in this repository" % (image["name"], reference[1][:12]))
                due.append(image)
                continue
            if reference[0] == "commit" and entry_changed(image, reference[1], matrix_dir):
                say("image %s: build, its entry in images.json changed" % image["name"])
                due.append(image)
                continue
        globs = image_globs(image)
        hit = next((f for f in files if any(fnmatch.fnmatch(f, g) for g in globs)), "")
        say("image %s: %s" % (image["name"], "build, %s: %s" % (why, hit) if hit else "unchanged (%s)" % why))
        if hit:
            due.append(image)
    return due


def main(arguments):
    if len(arguments) != 3 or arguments[0] != "--latest-is-newer":
        print(__doc__, file=sys.stderr)
        return 2
    image = select_images(load_images(os.environ.get("CI_MATRIX_DIR", "projects/CI/matrix")), [arguments[1]])[0]
    registry = registry_from_environment()
    try:
        reference = registry.latest(image["repository"]) if registry else None
    except (OSError, ValueError, KeyError) as error:
        print("the registry did not say what latest is: %s" % error, file=sys.stderr)
        return 1
    if not reference or reference[0] != "commit" or reference[1] == arguments[2]:
        return 1
    return 0 if git("merge-base", "--is-ancestor", arguments[2], reference[1]) is not None else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
