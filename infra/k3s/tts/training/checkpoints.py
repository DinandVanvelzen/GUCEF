"""The checkpoints and progress of a training run, without torch (stdlib only).

    python3 -I checkpoints.py resume RUN         the checkpoint to go on from (nothing: start from the base voice)
    python3 -I checkpoints.py find RUN WHICH     WHICH: last, best, an epoch number or a file name
    python3 -I checkpoints.py list RUN
    python3 -I checkpoints.py status RUN         the progress of training and of data set generation
"""
import json, os, re, sys, time, zipfile


def complete(path):
    """A checkpoint is a zip archive; one cut off by a crash or a full disk has no directory at its end."""
    try:
        with zipfile.ZipFile(path) as archive:
            return len(archive.namelist()) > 0
    except (OSError, zipfile.BadZipFile):
        return False


def checkpoints(run):
    """[(epochs trained, name)] of the whole checkpoints of a run, oldest first."""
    folder = os.path.join(run, "checkpoints")
    found = []
    try:
        names = os.listdir(folder)
    except OSError:
        return found
    for name in names:
        if not name.endswith(".ckpt") or not complete(os.path.join(folder, name)):
            continue
        match = re.search(r"epoch=(\d+)", name)
        if match:
            epochs = int(match.group(1)) + 1
        elif name == "last.ckpt":
            try:
                with open(os.path.join(folder, "last.json"), encoding="utf-8") as source:
                    epochs = int(json.load(source)["epochs"])
            except (OSError, ValueError, KeyError):
                epochs = 0
        else:
            continue
        found.append((epochs, name))
    return sorted(found, key=lambda e: (e[0], e[1] == "last.ckpt", e[1]))


def resume(run):
    found = checkpoints(run)
    # last.ckpt without its note (a crash between the two writes) is still the newest state
    if any(n == "last.ckpt" and e == 0 for e, n in found):
        found = [e for e in found if e[1] == "last.ckpt"]
    return os.path.join(run, "checkpoints", found[-1][1]) if found else None


def find(run, which):
    found = checkpoints(run)
    if which == "last":
        return resume(run)
    if which == "best":
        matches = [n for _, n in found if n.startswith("best-")]
    elif which.isdigit():
        matches = [n for e, n in found if e == int(which)]
    else:
        matches = [n for _, n in found if n in (which, which + ".ckpt")]
    return os.path.join(run, "checkpoints", matches[-1]) if matches else None


def hours(seconds):
    if seconds is None:
        return "unknown"
    return "%dh%02dm" % (seconds // 3600, seconds % 3600 // 60)


def load(path):
    try:
        with open(path, encoding="utf-8") as source:
            return json.load(source)
    except (OSError, ValueError):
        return None


def status(run, now=None):
    now = now or time.time()
    lines = []
    generation = load(os.path.join(run, "teacher", "status.json"))
    if generation:
        lines.append("data set generation: %s; %s clips kept, %s dropped, %.2f of %.1f h (+ %.2f h of your own "
                     "sentences); ETA %s (%d s ago)"
                     % (generation.get("state"), generation.get("kept", "?"), generation.get("dropped", "?"),
                        generation.get("hours", 0), generation.get("target_hours", 0), generation.get("own_hours", 0),
                        hours(generation.get("eta_seconds")), now - generation.get("updated", now)))
    report = load(os.path.join(run, "dataset", "report.json"))
    if report:
        lines.append("data set: %d clips, %.1f minutes" % (report["clips"], report["minutes"]))
    progress = load(os.path.join(run, "progress.json"))
    if progress:
        lines.append("training: %s; epoch %d of %d; %s s/epoch; ETA %s; batch %s; peak video memory %s MiB (%d s ago)"
                     % (progress.get("state"), progress.get("epochs", 0), progress.get("max_epochs", 0),
                        progress.get("seconds_per_epoch", "?"), hours(progress.get("eta_seconds")),
                        progress.get("batch", "?"), progress.get("vram_peak_mib", "?"),
                        now - progress.get("updated", now)))
        losses = progress.get("losses") or {}
        if losses:
            lines.append("losses: " + ", ".join("%s %.4f" % kv for kv in sorted(losses.items())))
    for epochs, name in checkpoints(run):
        lines.append("checkpoint: %-36s after %d epochs" % (name, epochs))
    try:
        samples = sorted(os.listdir(os.path.join(run, "samples")))
    except OSError:
        samples = []
    if samples:
        lines.append("samples: %s" % os.path.join(run, "samples", samples[-1]))
    return "\n".join(lines) if lines else "nothing has run yet"


def main():
    command, run = sys.argv[1], sys.argv[2]
    if command == "resume":
        print(resume(run) or "")
    elif command == "find":
        path = find(run, sys.argv[3])
        if not path:
            sys.exit("no whole checkpoint '%s' in %s" % (sys.argv[3], run))
        print(path)
    elif command == "list":
        for epochs, name in checkpoints(run):
            print("%6d epochs  %s" % (epochs, name))
    elif command == "status":
        print(status(run))
    else:
        sys.exit("unknown command " + command)


if __name__ == "__main__":
    main()
