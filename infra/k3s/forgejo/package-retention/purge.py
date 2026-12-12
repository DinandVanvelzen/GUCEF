#!/usr/bin/env python3
# Deletes the package versions of the scratch owner that are older than MAX_AGE_HOURS. Environment: FORGEJO_URL,
# SCRATCH_OWNER (its name ends in -scratch: nothing is ever deleted of another owner), MAX_AGE_HOURS (default 24),
# TOKEN (write:package of a user that may delete the packages of the owner), DRY_RUN=1 only lists. Packages of every type
# are deleted: Debian, Conan, container and generic ones. Names and versions are quoted, so a Conan version such as
# 0.1.0+1796453758.gf7eb74f2e407 reaches the API as one path segment.
import datetime
import json
import os
import sys
import urllib.error
import urllib.parse
import urllib.request


def main():
    base = os.environ["FORGEJO_URL"].rstrip("/") + "/api/v1/packages/"
    owner = os.environ["SCRATCH_OWNER"]
    if not owner.endswith("-scratch"):
        print("Refusing to purge %s: only an owner whose name ends in -scratch is purged" % owner)
        return 1
    hours = float(os.environ.get("MAX_AGE_HOURS", "24"))
    dry = os.environ.get("DRY_RUN") == "1"
    headers = {"Authorization": "token " + os.environ["TOKEN"]}

    def call(url, method="GET"):
        with urllib.request.urlopen(urllib.request.Request(url, headers=headers, method=method), timeout=60) as response:
            return response.read()

    # the list is read completely before anything is deleted, so no page shifts under it
    packages = []
    page = 1
    while True:
        batch = json.loads(call(base + urllib.parse.quote(owner) + "?limit=50&page=%d" % page))
        if not batch:
            break
        packages += batch
        page += 1

    limit = datetime.datetime.now(datetime.timezone.utc) - datetime.timedelta(hours=hours)
    deleted, failed = 0, 0
    for package in packages:
        created = datetime.datetime.fromisoformat(package["created_at"].replace("Z", "+00:00"))
        if created > limit:
            continue
        label = "%s %s %s (%s)" % (package["type"], package["name"], package["version"], package["created_at"])
        if dry:
            print("would delete " + label)
            continue
        url = base + "/".join(urllib.parse.quote(part, safe="") for part in (owner, package["type"], package["name"], package["version"]))
        try:
            call(url, "DELETE")
            deleted += 1
            print("deleted " + label)
        except urllib.error.HTTPError as e:
            # deleting an image can take the untagged versions it refers to with it
            if e.code != 404:
                failed += 1
                print("deleting %s failed: HTTP %d" % (label, e.code))
    print("%s: %d package versions, %d deleted, %d failed" % (owner, len(packages), deleted, failed))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
