#!/usr/bin/env python3
"""Runs the registry program (zot) only while its image store lies on the mounted network share.

The store is a folder of a share that the node mounts. When the share is not mounted, the same path is a folder on the disk
of the node, and the images would land there unnoticed. The guard refuses to start the program then, and stops it when the
share stops answering while it runs. The pod ends, and Kubernetes starts it again until the share is back.

Usage: guard.py <program> [arguments]
Environment:
  STORE_DIR            the folder of the share in the container (default /share)
  STORE_FSTYPES        accepted file system types, space separated (default "cifs smb3 nfs nfs4")
  GUARD_INTERVAL       seconds between two checks (default 15)
  GUARD_TIMEOUT        seconds a check may take (default 20)
  GUARD_FAILURES       failed checks in a row that stop the program (default 4)
  GUARD_MOUNTINFO      the mount table to read (default /proc/self/mountinfo; the tests give their own)
Exit code: that of the program, or 1 when the guard refused to start it or stopped it.
"""
import os
import re
import signal
import subprocess
import sys
import time


def log(message):
    print("guard: " + message, file=sys.stderr, flush=True)


def file_system_of(path, mountinfo):
    """(type, mount point) of the mount that holds the path: the longest mount point above it, the last one of equal length."""
    best, best_type = "", ""
    with open(mountinfo, encoding="utf-8", errors="surrogateescape") as table:
        for line in table:
            fields = line.split()
            if "-" not in fields[6:]:
                continue
            fs_type = fields[fields.index("-", 6) + 1]
            # a space, tab, newline or backslash of a path is written as \040, \011, \012 or \134
            point = re.sub(r"\\([0-7]{3})", lambda m: chr(int(m.group(1), 8)), fields[4])
            if (path == point or path.startswith(point.rstrip("/") + "/")) and len(point) >= len(best):
                best, best_type = point, fs_type
    return best_type, best


def problem_of_mount(path, accepted, mountinfo):
    fs_type, point = file_system_of(path, mountinfo)
    if fs_type in accepted:
        return ""
    return ("%s lies on a '%s' file system mounted at '%s', not on a network share (%s): the share is not mounted on the node"
            % (path, fs_type, point, " ".join(accepted)))


# run as a process of its own: a call on a share that hangs cannot be interrupted, but the guard can stop waiting for it
PROBE = """
import os, sys
path = os.path.join(sys.argv[1], ".guard-probe")
with open(path, "w") as f:
    f.write("probe")
with open(path) as f:
    assert f.read() == "probe"
os.unlink(path)
"""


def problem_of_store(path, timeout):
    probe = subprocess.Popen([sys.executable, "-I", "-c", PROBE, path], stdin=subprocess.DEVNULL,
                             stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True)
    try:
        _, error = probe.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        probe.kill()    # not waited for: a process in a hanging call ends when the call does
        return "%s does not answer within %g seconds" % (path, timeout)
    if probe.returncode != 0:
        return "%s cannot be written: %s" % (path, (error.strip().splitlines() or ["unknown error"])[-1])
    return ""


def main(arguments):
    if not arguments:
        print(__doc__, file=sys.stderr)
        return 2
    store = os.path.normpath(os.environ.get("STORE_DIR", "/share"))
    accepted = os.environ.get("STORE_FSTYPES", "cifs smb3 nfs nfs4").split()
    interval = float(os.environ.get("GUARD_INTERVAL", "15"))
    timeout = float(os.environ.get("GUARD_TIMEOUT", "20"))
    limit = int(os.environ.get("GUARD_FAILURES", "4"))
    mountinfo = os.environ.get("GUARD_MOUNTINFO", "/proc/self/mountinfo")

    problem = problem_of_mount(store, accepted, mountinfo) or problem_of_store(store, timeout)
    if problem:
        log("not started: " + problem)
        return 1
    log("%s is on the share, starting %s" % (store, arguments[0]))

    try:
        program = subprocess.Popen(arguments)
    except OSError as error:
        log("%s cannot be started: %s" % (arguments[0], error))
        return 1
    stopping = []

    def stop(signum, _frame):
        stopping.append(signum)
        program.send_signal(signal.SIGTERM)

    signal.signal(signal.SIGTERM, stop)
    signal.signal(signal.SIGINT, stop)

    failures = 0
    next_check = time.monotonic() + interval
    while True:
        try:
            code = program.wait(timeout=max(0.05, min(1.0, next_check - time.monotonic())))
            return 0 if stopping and code == -signal.SIGTERM else (code if code >= 0 else 128 - code)
        except subprocess.TimeoutExpired:
            pass
        if stopping or time.monotonic() < next_check:
            continue
        problem = problem_of_mount(store, accepted, mountinfo) or problem_of_store(store, timeout)
        next_check = time.monotonic() + interval
        failures = failures + 1 if problem else 0
        if problem:
            log("check %d of %d failed: %s" % (failures, limit, problem))
        if failures >= limit:
            log("stopping the program: the share is gone")
            program.terminate()
            try:
                program.wait(timeout=20)
            except subprocess.TimeoutExpired:
                program.kill()
            return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
