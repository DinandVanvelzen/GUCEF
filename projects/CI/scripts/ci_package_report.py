#!/usr/bin/env python3
# Adds what a package run published, left unchanged or held back to the report of its tests (report.json of ci_cell.sh).
# Shared by ci_deb.sh and ci_conan.sh.
#
# usage: ci_package_report.py REPORT PACKAGES PROGRAMS
#   PACKAGES   tab separated, one line per package: name, module, version, status, the tests that hold it back
#   PROGRAMS   tab separated, one line per program: target, package, status, the tests that hold it back, the packages it
#              needs as quoted, comma separated name_version words (may be empty)
# The environment holds OWNER, DISTRIBUTION, ARCH, SCRATCH, PUBLISH_FAILED, JOB_FAILED, RUN_ID, COMMIT and REF, and optionally CELL (the id of the cell of the tests, default packages) and FEED (the
# kind of feed, recorded with what was published).
import json, os, sys

path, packages_file, programs_file = sys.argv[1:4]
env = os.environ
try:
    with open(path, encoding="utf-8") as f:
        report = json.load(f)
except (OSError, ValueError):
    report = {"schema": 1, "cell": env.get("CELL", "packages"), "platform": "linux64", "compiler": "gcc", "cppStandard": "",
              "buildType": "RelWithDebInfo", "mode": "test", "runId": env["RUN_ID"], "commit": env["COMMIT"], "ref": env["REF"],
              "products": []}

def rows(name):
    with open(name, encoding="utf-8") as f:
        return [line.rstrip("\n").split("\t") for line in f if line.strip()]

def listed(text):
    return [t for t in text.split(",") if t]

packages = [{"name": n, "module": m, "version": v, "status": s, "blockedBy": listed(b)}
            for n, m, v, s, b in sorted(rows(packages_file))]
def needed(words):
    # "name_version" of each package of a program, quoted and comma separated
    return [dict(zip(("name", "version"), entry.rsplit("_", 1))) for entry in json.loads("[%s]" % words)]

programs = [{"name": t, "package": p, "status": s, "blockedBy": listed(b), "packages": needed(w)}
            for t, p, s, b, w in rows(programs_file)]
states = {e["status"] for e in packages + programs}
if "failed" in states:
    status = "failed"
elif "blocked" in states:
    status = "partial" if "published" in states else "blocked"
else:
    status = "ok"
report["status"] = "failed" if env["JOB_FAILED"] == "true" else "ok"
report["publish"] = {"owner": env["OWNER"], "distribution": env["DISTRIBUTION"], "arch": env["ARCH"], "scratch": env["SCRATCH"] == "true",
                     "publishFailedTests": env["PUBLISH_FAILED"] == "true", "status": status,
                     "packages": packages, "programs": programs}
if env.get("FEED"):
    report["publish"]["feed"] = env["FEED"]
with open(path, "w", encoding="utf-8") as f:
    json.dump(report, f, indent=2)
    f.write("\n")
