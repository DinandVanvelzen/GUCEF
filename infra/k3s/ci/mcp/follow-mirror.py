#!/usr/bin/env python3
# Keeps the owner of the published repository in the CI registry in step with the mirror Forgejo pulls
# (forgejo/repos.conf): a CI whose remotes name the source of a mirror reads the repository of that mirror.
#
# Usage: follow-mirror.py <ci.json> <repos.conf> [--check]
# Exit 0: nothing to change. 3: changed (with --check: would change, nothing is written). 1: an error.
import json
import re
import shutil
import sys


def normal(url):
    url = url.strip().lower()
    url = re.sub(r"^git@([^:/]+):", r"https://\1/", url)
    url = url.rstrip("/")
    return url[:-4] if url.endswith(".git") else url


def main():
    if len(sys.argv) < 3:
        print("Usage: follow-mirror.py <ci.json> <repos.conf> [--check]", file=sys.stderr)
        return 1
    registry_path, conf_path = sys.argv[1], sys.argv[2]
    check = "--check" in sys.argv[3:]
    with open(registry_path) as f:
        registry = json.load(f)
    mirrors = []
    with open(conf_path) as f:
        for line in f:
            words = line.split()
            if len(words) >= 4 and not words[0].startswith("#") and words[2] == "pull":
                mirrors.append((words[0], words[1], words[3]))

    changed = False
    for ci in registry.get("ci", []):
        if ci.get("backend") != "forgejo":
            continue
        old, repo, remotes = ci.get("owner", ""), ci.get("repo", ""), ci.get("remotes", [])
        for owner, name, source in mirrors:
            if name.lower() != repo.lower() or owner == old or normal(source) not in [normal(r) for r in remotes]:
                continue
            print("CI %s: the published repository is %s/%s (was %s/%s)" % (ci.get("id"), owner, name, old, repo))
            ci["owner"] = owner
            ci["repo"] = name
            ci["remotes"] = [r.replace("/%s/%s.git" % (old, repo), "/%s/%s.git" % (owner, name))
                             if normal(r) != normal(source) else r for r in remotes]
            changed = True
            break
    if not changed:
        return 0
    if not check:
        shutil.copy2(registry_path, registry_path + ".bak")
        with open(registry_path, "w") as f:
            json.dump(registry, f, indent=2)
            f.write("\n")
    return 3


if __name__ == "__main__":
    sys.exit(main())
