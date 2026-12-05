"""Checks a data set of clips and brings it into the form training reads (stdlib only; 7z for .7z archives).

    python3 -I prepare_dataset.py --out DIR [--metadata FILE] [--skip-bad] [--originals SOURCE]... SOURCE...

SOURCE: a folder or an archive (.7z, .zip, .tar, .tar.*) with PCM WAV clips. A folder that holds archives is read from
those (and its own WAV files); otherwise from the WAV files in it and below it. The texts are lines "id|text" (a third
column, as of LJSpeech, is taken instead of the second) in metadata.csv in a source, or in --metadata. Result:
DIR/audio/<id>.wav, DIR/metadata.csv, DIR/report.json. Anything unusable is reported and stops it, unless --skip-bad.
"""
import argparse, array, csv, filecmp, json, os, re, shutil, subprocess, sys, tarfile, tempfile, wave, zipfile

MINIMUM_CLIPS = 20
# samples of the waveform the decoder of a Piper voice trains on per clip and epoch, as seconds at 22.05 kHz
SEGMENT_SECONDS = 8192 / 22050


def is_archive(name):
    return bool(re.search(r"\.(7z|zip|tar|tar\.gz|tgz|tar\.xz|tar\.bz2)$", name.lower()))


def inside(path, folder):
    return os.path.realpath(path).startswith(os.path.realpath(folder) + os.sep)


def unpack(archive, folder):
    lower = archive.lower()
    if lower.endswith(".zip"):
        with zipfile.ZipFile(archive) as source:
            source.extractall(folder)  # zipfile drops absolute and ".." parts of names
    elif lower.endswith(".7z"):
        if subprocess.run(["7z", "x", "-y", "-bd", "-o" + folder, "--", archive], stdout=subprocess.DEVNULL).returncode:
            raise ValueError("could not unpack " + archive)
    else:
        with tarfile.open(archive) as source:
            members = []
            for member in source.getmembers():
                target = os.path.join(folder, member.name)
                if (member.isfile() or member.isdir()) and inside(target, folder):
                    members.append(member)
            source.extractall(folder, members=members, **({"filter": "data"} if hasattr(tarfile, "data_filter") else {}))


def files_below(folder):
    for directory, names, files in os.walk(folder):
        names.sort()
        for name in sorted(files):
            path = os.path.join(directory, name)
            if os.path.isfile(path) and not os.path.islink(path):
                yield path


def collect(source, work, clips, tables):
    """Adds the WAV files of a source to clips (stem -> [paths]) and its metadata.csv files to tables."""
    if os.path.isdir(source):
        top = sorted(os.path.join(source, n) for n in os.listdir(source))
        archives = [p for p in top if os.path.isfile(p) and is_archive(p)]
        if os.path.isfile(os.path.join(source, "metadata.csv")):
            tables.append(os.path.join(source, "metadata.csv"))
        if archives:
            for path in top:
                if os.path.isfile(path) and path.lower().endswith(".wav"):
                    clips.setdefault(os.path.basename(path)[:-4], []).append(path)
            for archive in archives:
                collect(archive, work, clips, tables)
            return
        folder = source
    elif os.path.isfile(source) and is_archive(source):
        folder = tempfile.mkdtemp(dir=work)
        unpack(source, folder)
        tables.extend(p for p in files_below(folder) if os.path.basename(p) == "metadata.csv")
    else:
        raise ValueError("%s is neither a folder nor an archive" % source)
    for path in files_below(folder):
        if path.lower().endswith(".wav"):
            clips.setdefault(os.path.basename(path)[:-4], []).append(path)


def read_table(path):
    """[(id, text)] of a metadata file: id|text or id|raw text|spoken text; quotes are taken as they are."""
    rows = []
    with open(path, encoding="utf-8-sig", newline="") as source:
        lines = source.read().splitlines()
    for number, line in enumerate(lines, 1):
        if not line.strip():
            continue
        if "|" not in line:
            raise ValueError("%s line %d has no '|': %r" % (path, number, line[:80]))
        parts = line.split("|")
        text = parts[-1]
        # a field quoted as CSV does it
        if len(text) > 1 and text.startswith('"') and text.endswith('"') and '""' in text[1:-1] + '""':
            text = text[1:-1].replace('""', '"')
        name = os.path.basename(parts[0].strip().replace("\\", "/"))
        if name.lower().endswith(".wav"):
            name = name[:-4]
        rows.append((name, " ".join(text.split())))
    return rows


def inspect(path):
    """(rate, channels, seconds, peak as a share of full scale or None)"""
    with wave.open(path, "rb") as clip:
        rate, channels, width = clip.getframerate(), clip.getnchannels(), clip.getsampwidth()
        count = clip.getnframes()
        data = clip.readframes(count)
    if len(data) < count * channels * width:
        raise wave.Error("the file is cut off")
    peak = None
    if width == 2 and data:
        samples = array.array("h", data[:len(data) // 2 * 2])
        if sys.byteorder == "big":
            samples.byteswap()
        peak = max(max(samples), -min(samples)) / 32767.0
    return rate, channels, count / rate if rate else 0.0, peak


def recommended_epochs(seconds, mean):
    """Run length of a fine-tune (docs/TRAINING.md of piper1-gpl, "How Long To Train"): 2000 epochs for little audio;
    for hours of it about 100 passes of the decoder over the waveform, never fewer than 600 epochs."""
    if seconds < 2 * 3600:
        return 2000
    return int(min(2000, max(600, round(100 * mean / SEGMENT_SECONDS / 50) * 50)))


def prepare(sources, out, metadata=None, skip_bad=False, minimum=MINIMUM_CLIPS, originals=(), originals_share=0.25):
    errors, warnings = [], []
    work = tempfile.mkdtemp(prefix=".unpack-", dir=os.path.dirname(os.path.abspath(out)))
    staging = tempfile.mkdtemp(prefix=".dataset-", dir=os.path.dirname(os.path.abspath(out)))
    try:
        os.mkdir(os.path.join(staging, "audio"))
        rows, rates, seconds, quiet, clipped, short, long_, digits, stereo = [], {}, [], [], [], [], [], [], 0
        original_rows, unused = [], 0
        # the original recordings of a voice are a group of their own: their ids may be those of the other data
        for group, (prefix, members) in enumerate((("", sources), ("original-", list(originals)))):
            if not members:
                continue
            clips, tables = {}, []
            for source in members:
                collect(source, work, clips, tables)
            if metadata and not group:
                tables = [metadata]
            if not tables:
                raise ValueError("no metadata.csv in %s; name one with --metadata" % ", ".join(members))
            texts = {}
            for table in tables:
                for name, text in read_table(table):
                    if name in texts and texts[name] != text:
                        errors.append("id %s has two different texts" % name)
                    elif name in texts and len(tables) == 1:
                        errors.append("id %s is listed twice" % name)
                    texts[name] = text
            for number, (name, text) in enumerate(texts.items()):
                if not name or not text:
                    errors.append("%s: empty %s" % (name or "(no id)", "text" if name else "id"))
                    continue
                paths = clips.get(name)
                if not paths:
                    errors.append("%s: no WAV file" % name)
                    continue
                if any(not filecmp.cmp(paths[0], other, shallow=False) for other in paths[1:]):
                    errors.append("%s: several different WAV files of this name" % name)
                    continue
                try:
                    rate, channels, length, peak = inspect(paths[0])
                except (wave.Error, EOFError, OSError) as problem:
                    errors.append("%s: not a readable PCM WAV file (%s)" % (name, problem))
                    continue
                if length < 0.3:
                    errors.append("%s: only %.2f s long" % (name, length))
                    continue
                safe = name if re.match(r"^[A-Za-z0-9][A-Za-z0-9._-]{0,80}$", name) else "utt%06d" % number
                safe = prefix + safe
                shutil.copyfile(paths[0], os.path.join(staging, "audio", safe + ".wav"))
                rows.append((safe, text))
                if group:
                    original_rows.append(((safe, text), length))
                rates[rate] = rates.get(rate, 0) + 1
                seconds.append(length)
                stereo += channels > 1
                if peak is not None and peak < 0.01:
                    quiet.append(name)
                if peak is not None and peak >= 0.999:
                    clipped.append(name)
                if length < 1.0:
                    short.append(name)
                if length > 20.0:
                    long_.append(name)
                if re.search(r"\d", text):
                    digits.append(name)
            unused += len([n for n in clips if n not in texts])
        if unused:
            warnings.append("%d WAV files have no text and are not used" % unused)
        if len(rates) > 1:
            warnings.append("mixed sample rates: " + ", ".join("%d Hz (%d)" % r for r in sorted(rates.items())))
        if any(r < 22050 for r in rates):
            warnings.append("clips below 22050 Hz lack high frequencies that training cannot bring back")
        for found, what in ((quiet, "nearly silent"), (clipped, "reach full scale (clipped?)"), (short, "shorter than 1 s"),
                            (long_, "longer than 20 s"), (digits, "have digits in the text (espeak reads them its way)")):
            if found:
                warnings.append("%d clips %s: %s" % (len(found), what, ", ".join(found[:5])))
        if stereo:
            warnings.append("%d clips are not mono; they are mixed down" % stereo)
        total = sum(seconds)
        mean = total / len(seconds) if seconds else 0.0
        if total < 3600:
            warnings.append("only %.0f minutes of speech: expect audible flaws, above all in sentences unlike the "
                            "clips; hours of varied sentences do far better" % (total / 60))
        report = {"clips": len(rows), "minutes": round(total / 60, 2), "mean_seconds": round(mean, 2),
                  "sample_rates": {str(k): v for k, v in rates.items()}, "errors": errors, "warnings": warnings,
                  "recommended_epochs": recommended_epochs(total, mean)}
        for line in warnings:
            print("warning: " + line)
        for line in errors[:30]:
            print("ERROR: " + line)
        if len(errors) > 30:
            print("... and %d more errors" % (len(errors) - 30))
        print("%d usable clips, %.1f minutes, %.1f s on average; %d problems"
              % (len(rows), total / 60, mean, len(errors)))
        # original recordings are repeated until they are about originals_share of the training, so that a much larger
        # amount of other data does not drown them
        repeats = 1
        if original_rows and originals_share > 0:
            own = sum(length for _, length in original_rows)
            other = total - own
            share = min(originals_share, 0.9)
            repeats = max(1, min(20, round(share * other / ((1 - share) * own)))) if other > 0 else 1
            report["original_clips"], report["original_repeats"] = len(original_rows), repeats
            print("%d original clips, each used %d times" % (len(original_rows), repeats))
        if errors and not skip_bad:
            raise ValueError("the data set has problems; repair them, or leave those clips out with --skip-bad")
        if len(rows) < minimum:
            raise ValueError("%d usable clips are too few (at least %d)" % (len(rows), minimum))
        with open(os.path.join(staging, "metadata.csv"), "w", encoding="utf-8", newline="") as target:
            csv.writer(target, delimiter="|", lineterminator="\n").writerows(
                rows + [row for row, _ in original_rows] * (repeats - 1))
        with open(os.path.join(staging, "report.json"), "w", encoding="utf-8") as target:
            json.dump(report, target, indent=1)
        os.chmod(staging, 0o755)
        if os.path.isdir(out):
            shutil.rmtree(out)
        os.rename(staging, out)
        return report
    finally:
        shutil.rmtree(work, ignore_errors=True)
        shutil.rmtree(staging, ignore_errors=True)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--out", required=True)
    parser.add_argument("--metadata")
    parser.add_argument("--originals", action="append", default=[], help="original recordings of the voice")
    parser.add_argument("--originals-share", type=float, default=0.25)
    parser.add_argument("--skip-bad", action="store_true")
    parser.add_argument("--minimum", type=int, default=MINIMUM_CLIPS)
    parser.add_argument("sources", nargs="+")
    args = parser.parse_args()
    try:
        prepare(args.sources, args.out, args.metadata, args.skip_bad, args.minimum, args.originals, args.originals_share)
    except (ValueError, OSError, zipfile.BadZipFile, tarfile.TarError) as problem:
        print("ERROR: %s" % problem, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
