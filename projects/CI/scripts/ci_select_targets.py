#!/usr/bin/env python3
# Says which executable targets a package run is about: those of CI_PACKAGES (comma separated programs or targets, or
# 'all': every executable target of the platform that is not a test application) and those behind the images of CI_IMAGES
# ('all' or names of images.json). Shared by ci_deb.sh and ci_conan.sh.
#
# usage: ci_select_targets.py IMAGES_JSON TARGET_LIST_DIR
# Prints one line per target, tab separated: the target and the service file of its image or '-'. The environment holds
# CI_PACKAGES and CI_IMAGES, and CI_TARGET_PREFIX the prefix of the executable targets (default GUCEF_exe_). Fails when a
# program is unknown.
import json, os, re, sys

images_file, list_dir = sys.argv[1:3]
prefix = os.environ.get("CI_TARGET_PREFIX") or "GUCEF_exe_"
targets = sorted(t for t in os.listdir(list_dir) if t.startswith(prefix))
words = lambda name: [w.strip() for w in os.environ.get(name, "").split(",") if w.strip()]

def env_value(path, key):
    value = ""
    with open(path, encoding="utf-8") as f:
        for line in f:
            if line.startswith(key + "="):
                value = line[len(key) + 1:].strip().strip("\"'")
    return value

with open(images_file, encoding="utf-8") as f:
    images = json.load(f)["images"]
services = {}
for image in images:
    # only an image made of Debian packages needs those of its programs
    if image.get("kind", "deb") != "deb":
        continue
    for target in env_value(image["serviceEnv"], "IMAGE_TARGETS").split():
        services[target] = (image["name"], image["serviceEnv"])

selected, unknown = [], []
for word in words("CI_PACKAGES"):
    if word == "all":
        selected += [t for t in targets if not re.search("test", t, re.I)]
        continue
    match = [t for t in targets if t == word or t == prefix + word]
    if match:
        selected += match
    else:
        unknown.append(word)
wanted_images = words("CI_IMAGES")
for target, (name, _) in services.items():
    if "all" in wanted_images or name in wanted_images:
        selected.append(target)
if unknown:
    print("ERROR: no executable target for: %s" % ", ".join(unknown), file=sys.stderr)
    sys.exit(1)
for target in dict.fromkeys(selected):
    print(target, services.get(target, ("", "-"))[1])
