"""Makes a data set to train a voice on, with a running voice service as the teacher (stdlib only, run with -I).

    python3 -I generate_dataset.py --dir OUT --sentences FILE --voice NAME --hours 5 \\
        (--tts-url URL | --tts-forward NS/SERVICE:PORT) (--stt-url URL | --stt-forward NS/SERVICE:PORT)

The sentences of --extra files (your own lines, names, words of your field) are all spoken, before and on top of
the --hours of general ones; more of them may be heard differently (--extra-max-wer), as names often are.
A line "sentence|seed=42" there speaks the take of that seed, for a line whose reading you chose by ear.
Each sentence is spoken by the voice service (POST /v1/audio/speech) and checked: the speech to text service has to
hear the same words, and the audio may not clip, be oddly long or short or hold long silences. What passes goes to
OUT/wavs/ and OUT/metadata.csv (id|text). One request at a time with a pause after each, so that others can use the
services. Every result is noted in OUT/results.jsonl: stop it at any moment and run it again to go on. A service that
is away (restarting) is waited for. The file OUT/pause holds it between two sentences.
"""
import argparse, array, csv, io, json, math, os, random, re, signal, socket, subprocess, sys, time, unicodedata, uuid, wave
import urllib.error, urllib.request

STOP = False


class Unavailable(Exception):
    pass


# ------------------------------------------------------------------ checks

NUMBERS = ("zero one two three four five six seven eight nine ten eleven twelve thirteen fourteen fifteen sixteen "
           "seventeen eighteen nineteen").split()
TENS = "twenty thirty forty fifty sixty seventy eighty ninety".split()
SAME = {"mr": "mister", "mrs": "missus", "dr": "doctor", "st": "saint", "ok": "okay", "alright": "all right"}


def number_words(value):
    if value < 20:
        return [NUMBERS[value]]
    if value < 100:
        return [TENS[value // 10 - 2]] + ([NUMBERS[value % 10]] if value % 10 else [])
    return [str(value)]


def words(text):
    """The words of a text as they are compared: no case, punctuation or British/American spelling differences."""
    text = unicodedata.normalize("NFKD", text).encode("ascii", "ignore").decode().lower().replace("'", "")
    found = []
    for word in re.findall(r"[a-z]+|\d+", text):
        for part in (number_words(int(word)) if word.isdigit() else SAME.get(word, word).split()):
            part = re.sub(r"our(?=$|s$|ed$|ing$|ite|able|hood|ly$|ful)", "or", part)
            part = re.sub(r"is(?=e$|es$|ed$|ing$|ation)", "iz", part)
            part = re.sub(r"(?<=[bt])re(?=$|s$)", "er", part)
            part = part.replace("ll", "l").replace("grey", "gray")
            found.append(part)
    return found


def word_errors(said, heard):
    """Word error rate of what was heard against what was to be said."""
    a, b = words(said), words(heard)
    if "".join(a) == "".join(b):
        return 0.0
    row = list(range(len(b) + 1))
    for i, x in enumerate(a, 1):
        previous, row[0] = row[0], i
        for j, y in enumerate(b, 1):
            previous, row[j] = row[j], min(row[j] + 1, row[j - 1] + 1, previous + (x != y))
    return row[-1] / max(1, len(a))


def audio_check(data, text):
    """(None, seconds) for audio that can be used, else (what is wrong, seconds). data: a 16 bit mono WAV file."""
    try:
        with wave.open(io.BytesIO(data), "rb") as clip:
            rate, width, channels = clip.getframerate(), clip.getsampwidth(), clip.getnchannels()
            frames = clip.readframes(clip.getnframes())
    except (wave.Error, EOFError) as problem:
        return "not a WAV file (%s)" % problem, 0.0
    if width != 2 or channels != 1:
        return "not 16 bit mono", 0.0
    samples = array.array("h", frames[:len(frames) // 2 * 2])
    if sys.byteorder == "big":
        samples.byteswap()
    seconds = len(samples) / rate
    if not 1.0 <= seconds <= 20.0:
        return "duration %.1f s" % seconds, seconds
    clipped = sum(1 for s in samples if s >= 32700 or s <= -32700)
    if clipped > max(3, len(samples) * 0.0001):
        return "clipped (%d samples)" % clipped, seconds
    step = rate // 50
    quiet = (32768 * 10 ** (-45 / 20)) ** 2
    loud = [sum(s * s for s in samples[i:i + step]) / step > quiet for i in range(0, len(samples) - step + 1, step)]
    if True not in loud:
        return "silent", seconds
    first, last = loud.index(True), len(loud) - 1 - loud[::-1].index(True)
    gap = longest = 0
    for value in loud[first:last + 1]:
        gap = 0 if value else gap + 1
        longest = max(longest, gap)
    if longest * 0.02 > 1.2:
        return "a silence of %.1f s" % (longest * 0.02), seconds
    if first * 0.02 > 1.5 or (len(loud) - 1 - last) * 0.02 > 2.0:
        return "long silence at an end", seconds
    speed = len(text) / ((last - first + 1) * 0.02)
    if not 7.0 <= speed <= 25.0:
        return "%.1f characters a second" % speed, seconds
    return None, seconds


# ------------------------------------------------------------------ services

class Service:
    """A service by its URL, or reached through kubectl port-forward (made again when it drops)."""

    def __init__(self, url, forward, kubectl):
        self.url, self.forward, self.kubectl, self.process = url.rstrip("/") if url else "", forward, kubectl, None

    def base(self):
        if self.url:
            return self.url
        if self.process is None or self.process.poll() is not None:
            namespace, rest = self.forward.split("/", 1)
            name, port = rest.rsplit(":", 1)
            with socket.socket() as probe:
                probe.bind(("127.0.0.1", 0))
                local = probe.getsockname()[1]
            self.process = subprocess.Popen(
                self.kubectl.split() + ["-n", namespace, "port-forward", "svc/" + name, "%d:%s" % (local, port)],
                stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=True)
            self.local = "http://127.0.0.1:%d" % local
            for _ in range(50):
                try:
                    socket.create_connection(("127.0.0.1", local), 0.2).close()
                    break
                except OSError:
                    if self.process.poll() is not None:
                        break
                    time.sleep(0.2)
        return self.local

    def request(self, path, body=None, kind=None, timeout=180):
        request = urllib.request.Request(self.base() + path, data=body, headers={"Content-Type": kind} if kind else {})
        try:
            with urllib.request.urlopen(request, timeout=timeout) as response:
                return response.read()
        except urllib.error.HTTPError as problem:
            detail = problem.read()[:300].decode("utf-8", "replace")
            if problem.code >= 500 or problem.code in (408, 429):
                raise Unavailable("HTTP %d: %s" % (problem.code, detail))
            raise ValueError("%s: HTTP %d: %s" % (path, problem.code, detail))
        except (OSError, urllib.error.URLError) as problem:
            self.close()
            raise Unavailable(str(problem))
        except Exception as problem:  # a connection cut in the middle of an answer
            self.close()
            raise Unavailable("%s: %s" % (type(problem).__name__, problem))

    def close(self):
        if self.process is not None:
            self.process.terminate()
            try:
                self.process.wait(5)
            except subprocess.TimeoutExpired:
                self.process.kill()
            self.process = None


def find_voice(listing, wanted):
    """The id of the cloned or built-in voice with that label or id ('-' and ' ' in a label are the same, as the
    name of a recording may come back with either). Trained Piper voices cannot teach."""
    def plain(label):
        return " ".join(str(label).replace("-", " ").split()).lower()

    speakers = listing.get("speakers", [])
    exact = [s for s in speakers if wanted in (s.get("id"), s.get("label"))]
    for speaker in exact or [s for s in speakers if plain(s.get("label", "")) == plain(wanted)]:
            if str(speaker.get("id", "")).startswith("piper:"):
                raise ValueError("'%s' is a trained Piper voice; the teacher has to be a voice of the server" % wanted)
            return speaker["id"]
    raise ValueError("the voice service has no voice '%s'; it has: %s"
                     % (wanted, ", ".join(str(s.get("label")) for s in speakers)))


def transcribe(service, data, model):
    boundary = uuid.uuid4().hex
    body = b""
    for name, value in (("model", model), ("language", "en"), ("temperature", "0"), ("response_format", "json")):
        body += ('--%s\r\nContent-Disposition: form-data; name="%s"\r\n\r\n%s\r\n' % (boundary, name, value)).encode()
    body += ('--%s\r\nContent-Disposition: form-data; name="file"; filename="clip.wav"\r\n'
             "Content-Type: audio/wav\r\n\r\n" % boundary).encode() + data + ("\r\n--%s--\r\n" % boundary).encode()
    return json.loads(service.request("/v1/audio/transcriptions", body, "multipart/form-data; boundary=" + boundary))["text"]


# ------------------------------------------------------------------ state

def read_results(folder):
    results = {}
    try:
        with open(os.path.join(folder, "results.jsonl"), encoding="utf-8") as lines:
            for line in lines:
                try:
                    entry = json.loads(line)
                    results[entry["i"]] = entry
                except (ValueError, KeyError):
                    continue  # a line cut off by a crash: that sentence is done again
    except FileNotFoundError:
        pass
    return results


def accepted(folder, results):
    return [results[i] for i in sorted(results)
            if results[i]["ok"] and os.path.isfile(os.path.join(folder, "wavs", results[i]["id"] + ".wav"))]


def write_metadata(folder, results):
    path = os.path.join(folder, "metadata.csv")
    with open(path + ".tmp", "w", encoding="utf-8", newline="") as target:
        writer = csv.writer(target, delimiter="|", lineterminator="\n")
        for entry in accepted(folder, results):
            writer.writerow([entry["id"], entry["text"]])
    os.replace(path + ".tmp", path)


def write_status(folder, **values):
    path = os.path.join(folder, "status.json")
    with open(path + ".tmp", "w", encoding="utf-8") as target:
        json.dump(dict(values, updated=int(time.time())), target)
    os.replace(path + ".tmp", path)


def say(text):
    print(time.strftime("%Y-%m-%d %H:%M:%S ") + text, flush=True)


def nap(seconds):
    end = time.time() + seconds
    while not STOP and time.time() < end:
        time.sleep(min(0.2, max(0.0, end - time.time())))


def read_sentences(path):
    """The sentences of a file, one per line; empty lines and lines that start with '#' are left out."""
    with open(path, encoding="utf-8-sig") as source:
        lines = [" ".join(line.split()) for line in source]
    return [line for line in lines if line and not line.startswith("#")]


def pinned_take(line):
    """(sentence, seed or None) of a line of your own: "sentence|seed=42" speaks that take, with the reading it had."""
    text, mark, seed = line.rpartition("|seed=")
    if mark and text.strip() and seed.strip().isdigit():
        return text.strip(), int(seed)
    return line, None


def generate(args, tts, stt):
    os.makedirs(os.path.join(args.dir, "wavs"), exist_ok=True)
    own = []
    for path in args.extra:
        own += [pinned_take(line) for line in read_sentences(path)]
    # (sentence, one of your own, seed of a chosen take); your own first
    queue = [(text, True, seed) for text, seed in own] + [(text, False, None) for text in read_sentences(args.sentences)]
    results = read_results(args.dir)
    voice = None
    kept_before = accepted(args.dir, results)
    done_seconds = sum(e["seconds"] for e in kept_before if not e.get("extra"))
    own_seconds = sum(e["seconds"] for e in kept_before if e.get("extra"))
    done_text = {e["text"] for e in results.values()}
    started, new_seconds, new_count, wait = time.time(), 0.0, 0, 5
    waited = 0.0
    state = "running"
    position = 0
    index = max(results, default=-1) + 1  # number of the next clip
    while position < len(queue):
        text, extra, pinned = queue[position]
        if STOP:
            state = "stopped"
            break
        if not extra and done_seconds >= args.hours * 3600:
            state = "complete"
            break
        if args.limit and new_count >= args.limit:
            state = "stopped"
            break
        if text in done_text:
            position += 1
            continue
        if os.path.exists(os.path.join(args.dir, "pause")):
            write_status(args.dir, state="paused", hours=done_seconds / 3600, target_hours=args.hours,
                         own_hours=own_seconds / 3600)
            nap(2)
            waited += 2
            continue
        try:
            if voice is None:
                found = find_voice(json.loads(tts.request("/v2/speakers", timeout=30)), args.voice)
                decoder = full_decoder(tts, found, args.language)
                say("teacher decoder: %s" % (decoder or "the standard one (zonos-as-teacher in TTS_ENGINES adds the full one)"))
                check_teacher(args, found, decoder)
                voice = found
            # a chosen take is the same every time: there is nothing to try again
            for attempt in range(1 if pinned is not None else args.attempts):
                request = {"model": "zonos3", "input": text, "voice": voice, "language": args.language,
                           "response_format": "wav", "seed": random.randrange(1, 2 ** 31) if pinned is None else pinned}
                if decoder:
                    request["decoder"] = decoder
                data = tts.request("/v1/audio/speech", json.dumps(request).encode(), "application/json")
                wrong, seconds = audio_check(data, text)
                heard = ""
                if wrong is None:
                    heard = transcribe(stt, data, args.stt_model)
                    rate = word_errors(text, heard)
                    if rate > (args.extra_max_wer if extra else args.max_wer):
                        wrong = "heard other words (%.0f%%)" % (rate * 100)
                if wrong is None or STOP:
                    break
            wait = 5
        except Unavailable as problem:
            say("the service is away (%s); trying again in %d s" % (problem, wait))
            write_status(args.dir, state="waiting for the service", hours=done_seconds / 3600, target_hours=args.hours,
                         own_hours=own_seconds / 3600)
            nap(wait)
            waited += wait
            wait = min(wait * 2, 120)
            continue
        entry = {"i": index, "id": "%06d" % index, "text": text, "ok": wrong is None, "seconds": round(seconds, 3),
                 "attempts": attempt + 1}
        if extra:
            entry["extra"] = True
        if wrong is None:
            path = os.path.join(args.dir, "wavs", entry["id"] + ".wav")
            with open(path + ".tmp", "wb") as target:
                target.write(data)
            os.replace(path + ".tmp", path)
            if extra:
                own_seconds += seconds
            else:
                done_seconds += seconds
            new_seconds += seconds
        else:
            entry["reason"], entry["heard"] = wrong, heard
        with open(os.path.join(args.dir, "results.jsonl"), "a", encoding="utf-8") as log:
            log.write(json.dumps(entry) + "\n")
        results[index] = entry
        done_text.add(text)
        new_count += 1
        index += 1
        position += 1
        kept = sum(1 for e in results.values() if e["ok"])
        spent = max(0.001, time.time() - started - waited)
        remaining = (args.hours * 3600 - done_seconds) / new_seconds * spent if new_seconds else None
        if wrong or extra or new_count % 10 == 1:
            say("%d kept, %d dropped, %.2f of %.1f h, ETA %s%s"
                % (kept, len(results) - kept, done_seconds / 3600, args.hours, duration(remaining),
                   "; dropped: %s: %r / %r" % (wrong, text, heard) if wrong else ""))
        write_status(args.dir, state="running", kept=kept, dropped=len(results) - kept, hours=done_seconds / 3600,
                     own_hours=own_seconds / 3600, target_hours=args.hours, eta_seconds=remaining,
                     audio_per_second=new_seconds / spent)
        if new_count % 25 == 0:
            write_metadata(args.dir, results)
        nap(args.pause)
    else:
        state = "out of sentences"
    write_metadata(args.dir, results)
    kept = sum(1 for e in results.values() if e["ok"])
    spent = max(0.001, time.time() - started - waited)
    lost = [e for e in results.values() if e.get("extra") and not e["ok"]]
    if lost:
        say("%d of your own sentences were dropped (see results.jsonl; --extra-max-wer allows more): %s"
            % (len(lost), " / ".join(e["text"] for e in lost[:5])))
    write_status(args.dir, state=state, kept=kept, dropped=len(results) - kept, hours=done_seconds / 3600,
                 own_hours=own_seconds / 3600, target_hours=args.hours, audio_per_second=new_seconds / spent if new_count else None)
    say("%s: %d clips, %.2f h of speech, %d dropped; this run: %.0f s of audio in %.0f s"
        % (state, kept, (done_seconds + own_seconds) / 3600, len(results) - kept, new_seconds, spent))
    return 0 if state in ("complete", "stopped") else 1


FULL_DECODER = "full_mr"


def full_decoder(tts, voice, language):
    """The name of the full size decoder when the voice service has it loaded, otherwise None."""
    request = {"model": "zonos3", "input": "Ready.", "voice": voice, "language": language, "response_format": "wav",
               "seed": 1, "decoder": FULL_DECODER}
    try:
        tts.request("/v1/audio/speech", json.dumps(request).encode(), "application/json")
    except ValueError as problem:
        if "decoder" not in str(problem).lower():
            raise
        return None
    return FULL_DECODER


def check_teacher(args, voice, decoder=None):
    """Clips of different teachers in one data set would train a mixture of voices."""
    path = os.path.join(args.dir, "teacher.json")
    now = {"voice": voice, "language": args.language}
    if decoder:
        now["decoder"] = decoder
    try:
        with open(path, encoding="utf-8") as source:
            before = json.load(source)
    except FileNotFoundError:
        with open(path, "w", encoding="utf-8") as target:
            json.dump(now, target)
        return
    if before != now:
        raise ValueError("this data set was made with %s, not %s; use another name" % (before, now))


def duration(seconds):
    if seconds is None:
        return "unknown"
    return "%dh%02dm" % (seconds // 3600, seconds % 3600 // 60)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--dir", required=True)
    parser.add_argument("--sentences", required=True)
    parser.add_argument("--extra", action="append", default=[], help="a file of your own sentences; may be repeated")
    parser.add_argument("--extra-max-wer", type=float, default=0.25)
    parser.add_argument("--voice", required=True)
    parser.add_argument("--language", default="en_gb")
    parser.add_argument("--hours", type=float, default=5.0)
    parser.add_argument("--tts-url", default="")
    parser.add_argument("--tts-forward", default="tts/tts:8000")
    parser.add_argument("--stt-url", default="")
    parser.add_argument("--stt-forward", default="stt/speaches:8000")
    parser.add_argument("--stt-model", default="deepdml/faster-whisper-large-v3-turbo-ct2")
    parser.add_argument("--kubectl", default="kubectl")
    parser.add_argument("--pause", type=float, default=0.5)
    parser.add_argument("--max-wer", type=float, default=0.0)
    parser.add_argument("--attempts", type=int, default=2)
    parser.add_argument("--limit", type=int, default=0, help="stop after this many sentences")
    args = parser.parse_args()

    def stop(*_):
        global STOP
        STOP = True

    signal.signal(signal.SIGTERM, stop)
    signal.signal(signal.SIGINT, stop)
    tts = Service(args.tts_url, args.tts_forward, args.kubectl)
    stt = Service(args.stt_url, args.stt_forward, args.kubectl)
    try:
        return generate(args, tts, stt)
    except ValueError as problem:
        say("ERROR: %s" % problem)
        write_status(args.dir, state="failed: %s" % problem)
        return 1
    finally:
        tts.close()
        stt.close()


if __name__ == "__main__":
    sys.exit(main())
