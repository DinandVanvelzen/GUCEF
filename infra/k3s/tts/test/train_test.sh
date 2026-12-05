#!/bin/bash
# The parts of voice training (../train.sh) that need no GPU, docker or network: data set checks, choosing sentences,
# data set generation against a fake voice and speech to text service, choosing the GPU, checkpoints. Needs python3 and
# tar. Exit code 0 when every case passes.
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TRAINING="${SCRIPT_DIR}/training"
WORK="$(mktemp -d)"
trap 'rm -rf -- "${WORK:?}"' EXIT
FAILED=0
check() { local name="$1"; shift; if "$@"; then echo "PASS ${name}"; else echo "FAIL ${name}"; FAILED=1; fi; }

# ---- python parts -----------------------------------------------------------
PYTHONDONTWRITEBYTECODE=1 python3 -I -B - "${TRAINING}" "${WORK}" <<'PY' || FAILED=1
import array, io, json, math, os, sys, tarfile, threading, wave, zipfile, argparse, contextlib
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
sys.dont_write_bytecode = True
training, work = sys.argv[1], sys.argv[2]
sys.path.append(training)
import checkpoints, export_voice, generate_dataset as gen, prepare_dataset as prep, run_training, select_sentences

failed = []
def case(name, ok):
    print(("PASS " if ok else "FAIL ") + name)
    if not ok:
        failed.append(name)

def tone(seconds=2.0, rate=24000, level=0.3, gap=0.0):
    samples = array.array("h", (int(32767 * level * math.sin(i * 0.1)) for i in range(int(rate * seconds))))
    if gap:
        samples[len(samples) // 2:len(samples) // 2] = array.array("h", bytes(2 * int(rate * gap)))
    data = io.BytesIO()
    with wave.open(data, "wb") as clip:
        clip.setnchannels(1); clip.setsampwidth(2); clip.setframerate(rate); clip.writeframes(samples.tobytes())
    return data.getvalue()

def write(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as target:
        target.write(data)

def quietly(call, *args, **kwargs):
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        try:
            return call(*args, **kwargs), out.getvalue()
        except ValueError as problem:
            return problem, out.getvalue()

# data sets: two archives and a metadata.csv with CRLF lines, beside a folder of samples that is not part of it
source = os.path.join(work, "set")
for number, name in ((0, "a.zip"), (1, "b.tar")):
    parts = [("%04d.wav" % (number * 12 + i), tone(1.5 + i * 0.1)) for i in range(1, 13)]
    os.makedirs(source, exist_ok=True)
    if name.endswith(".zip"):
        with zipfile.ZipFile(os.path.join(source, name), "w") as archive:
            for part, data in parts:
                archive.writestr(part, data)
    else:
        with tarfile.open(os.path.join(source, name), "w") as archive:
            for part, data in parts + [("../escape.wav", tone())]:
                info = tarfile.TarInfo(part); info.size = len(data); archive.addfile(info, io.BytesIO(data))
write(os.path.join(source, "samples", "other.wav"), tone(rate=8000))
table = "".join('%04d|Sentence number %s, "quoted".\r\n' % (i, "x" * i) for i in range(1, 25))
write(os.path.join(source, "metadata.csv"), table.encode())
out = os.path.join(work, "out")
report, text = quietly(prep.prepare, [source], out)
case("a data set of archives is accepted", isinstance(report, dict) and report["clips"] == 24 and report["errors"] == [])
case("clips beside the archives are left alone", isinstance(report, dict) and list(report["sample_rates"]) == ["24000"])
case("an archive cannot write outside its folder", not os.path.exists(os.path.join(work, "escape.wav")))
import csv
with open(os.path.join(out, "metadata.csv"), encoding="utf-8", newline="") as lines:
    rows = list(csv.reader(lines, delimiter="|"))
case("texts read back as written, quotes and all", rows[0] == ["0001", 'Sentence number x, "quoted".'])
case("short data sets are said to be short", "minutes of speech" in text)
write(os.path.join(source, "metadata.csv"), (table + "0099|No such clip.\n0001|\n").encode())
result, text = quietly(prep.prepare, [source], os.path.join(work, "out2"))
case("missing clips and empty texts stop it", isinstance(result, ValueError) and "0099: no WAV file" in text and "empty text" in text)
case("nothing is left behind then", not os.path.exists(os.path.join(work, "out2")))
write(os.path.join(source, "metadata.csv"), (table + "0099|No such clip.\n").encode())
report, _ = quietly(prep.prepare, [source], os.path.join(work, "out3"), skip_bad=True)
case("--skip-bad leaves them out", isinstance(report, dict) and report["clips"] == 24)
loose = os.path.join(work, "loose")
for i in range(20):
    write(os.path.join(loose, "wavs", "%d.wav" % i), tone(1.2, 22050 if i else 44100))
write(os.path.join(loose, "wavs", "20.wav"), b"RIFF nonsense")
write(os.path.join(loose, "metadata.csv"), "".join("%d.wav|raw|Text %d.\n" % (i, i) for i in range(21)).encode())
report, text = quietly(prep.prepare, [loose], os.path.join(work, "out4"), skip_bad=True)
case("loose clips, mixed rates and a broken file are reported",
     isinstance(report, dict) and report["clips"] == 20 and "mixed sample rates" in text and "not a readable" in text)
case("run length: 2000 epochs for little audio", prep.recommended_epochs(800, 2.6) == 2000)
case("run length: about 100 vocoder passes for hours", prep.recommended_epochs(5 * 3600, 3.0) == 800)

# sentences
case("sentences with digits or abbreviations are left out",
     select_sentences.clean("We met at 5 o'clock in the large garden.") is None
     and select_sentences.clean("Mr. Brown went home to see his dog.") is None
     and select_sentences.clean("They work for the BBC in the city.") is None)
case("typographic quotes are made plain", select_sentences.clean("‘Well, I never saw such a thing!") is None
     and select_sentences.clean("It’s a long way to the nearest town.") == "It's a long way to the nearest town.")
pool = ["The cat sat on the mat near the door."] * 1 + ["The cat sat on the mat near the floor.",
        "Quizzical judges vexed the bright young wizard."]
chosen = select_sentences.select(pool, 5.0, select_sentences.letter_units)
case("diverse sentences come first", len(chosen) == 2 and pool[2] in chosen)

# checks of generated clips
case("same words despite case, spelling and numbers", gen.word_errors("The colour of twenty-one centres.", "the color of 21 centers") == 0)
case("another word counts", gen.word_errors("The cat sat on the mat.", "The cat sat on a mat.") > 0)
long_text = "x" * 30
case("good audio passes", gen.audio_check(tone(2.0), long_text)[0] is None)
case("clipped audio fails", "clipped" in gen.audio_check(tone(2.0, level=1.3 if False else 1.0), long_text)[0])
case("long silences fail", "silence" in gen.audio_check(tone(2.0, gap=1.6), "x" * 40)[0])
case("odd speed fails", "characters" in gen.audio_check(tone(8.0), "Short one.")[0])
voices = {"speakers": [{"label": "my voice long", "id": "own_1"}, {"label": "my voice", "id": "own_2"},
                       {"label": "trained", "id": "piper:trained"}]}
case("a voice is found with '-' for ' '", gen.find_voice(voices, "My-Voice-Long") == "own_1" and gen.find_voice(voices, "my voice") == "own_2")
case("a trained Piper voice cannot teach", isinstance(quietly(gen.find_voice, voices, "trained")[0], ValueError))

# generation against a fake service: the second sentence is heard wrong, the service is away once
sentences = ["This is the first sentence here.", "This one is heard wrongly today.", "And this is the third sentence."]
state = {"spoken": "", "away": 1, "requests": 0, "full": False, "decoder": None}
class Fake(BaseHTTPRequestHandler):
    def log_message(self, *args): pass
    def answer(self, status, data):
        self.send_response(status); self.send_header("Content-Length", str(len(data))); self.end_headers(); self.wfile.write(data)
    def do_GET(self): self.answer(200, json.dumps(voices).encode())
    def do_POST(self):
        body = self.rfile.read(int(self.headers["Content-Length"]))
        if self.path == "/v1/audio/speech":
            if state["away"]:
                state["away"] -= 1
                return self.answer(503, b"restarting")
            request = json.loads(body)
            if request.get("decoder") and not state["full"]:
                return self.answer(400, b'{"detail":"Unknown decoder \'full_mr\'; this server serves: keep2_plain."}')
            if request["input"] == "Ready.":
                return self.answer(200, tone(2.0, 44100))
            state["decoder"] = request.get("decoder")
            state["spoken"] = request["input"]; state["requests"] += 1
            return self.answer(200, tone(2.0, 44100))
        heard = "something else" if "wrongly" in state["spoken"] else state["spoken"]
        self.answer(200, json.dumps({"text": heard}).encode())
server = ThreadingHTTPServer(("127.0.0.1", 0), Fake)
threading.Thread(target=server.serve_forever, daemon=True).start()
teacher = os.path.join(work, "teacher")
write(os.path.join(work, "sentences.txt"), ("\n".join(sentences) + "\n").encode())
args = argparse.Namespace(dir=teacher, sentences=os.path.join(work, "sentences.txt"), voice="my voice", language="en_gb",
                          hours=1.0, stt_model="m", pause=0.0, max_wer=0.0, attempts=2, limit=1, extra=[],
                          extra_max_wer=0.25)
url = "http://127.0.0.1:%d" % server.server_address[1]
gen.nap = lambda seconds: None
services = (gen.Service(url, "", ""), gen.Service(url, "", ""))
code, text = quietly(gen.generate, args, *services)
case("generation waits for a service that is away", code == 0 and "away" in text and state["requests"] == 1)
args.limit = 0
code, text = quietly(gen.generate, args, *services)
with open(os.path.join(teacher, "metadata.csv")) as lines:
    metadata = lines.read().splitlines()
case("it goes on where it stopped and drops what is heard wrong",
     metadata == ["000000|" + sentences[0], "000002|" + sentences[2]] and state["requests"] == 4)
own = os.path.join(work, "own.local.txt")
write(own, "# names\r\nPlease call Aunt Wilhelmina today.\r\n\r\n".encode())
args.extra, args.hours = [own], 0.0
code, text = quietly(gen.generate, args, *services)
with open(os.path.join(teacher, "metadata.csv")) as lines:
    metadata = lines.read().splitlines()
case("your own sentences come on top, also when the hours are reached",
     code == 0 and metadata[-1] == "000003|Please call Aunt Wilhelmina today." and len(metadata) == 3 and state["requests"] == 5)
args.extra, args.hours = [], 1.0
args.voice = "my voice long"
write(os.path.join(work, "sentences.txt"), ("\n".join(sentences + ["A fourth sentence for another voice."]) + "\n").encode())
case("another teacher is refused", isinstance(quietly(gen.generate, args, *services)[0], ValueError))
state["full"] = True
args.voice, args.dir, args.limit = "my voice", os.path.join(work, "teacher-full"), 1
code, text = quietly(gen.generate, args, *services)
case("the full decoder teaches where the service has it", code == 0 and state["decoder"] == "full_mr" and "full_mr" in text)
server.shutdown()

# checkpoints
run = os.path.join(work, "run")
def checkpoint(name, whole=True):
    path = os.path.join(run, "checkpoints", name)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with zipfile.ZipFile(path, "w") as archive:
        archive.writestr("data", "x" * 1000)
    if not whole:
        os.truncate(path, 500)
case("a new run starts from the base", checkpoints.resume(run) is None)
checkpoint("epoch=9.ckpt"); checkpoint("last.ckpt"); write(os.path.join(run, "checkpoints", "last.json"), b'{"epochs": 7}')
case("it goes on from the newest", checkpoints.resume(run).endswith("epoch=9.ckpt"))
write(os.path.join(run, "checkpoints", "last.json"), b'{"epochs": 13}')
checkpoint("best-mel-epoch=11.ckpt"); checkpoint("epoch=19.ckpt", whole=False)
case("a cut off checkpoint is passed over", checkpoints.resume(run).endswith("last.ckpt"))
case("checkpoints are found by name and epochs",
     checkpoints.find(run, "best").endswith("best-mel-epoch=11.ckpt") and checkpoints.find(run, "10").endswith("epoch=9.ckpt")
     and checkpoints.find(run, "20") is None)
os.remove(os.path.join(run, "checkpoints", "last.json"))
case("last.ckpt without its note counts as newest", checkpoints.resume(run).endswith("last.ckpt"))
write(os.path.join(run, "progress.json"), json.dumps({"state": "training", "epochs": 3, "max_epochs": 9, "eta_seconds": 5400, "updated": 1}).encode())
case("status shows epoch and ETA", "epoch 3 of 9" in checkpoints.status(run) and "1h30m" in checkpoints.status(run))

# training supervision and export
case("batches shrink and end", run_training.next_batch(16) == 12 and run_training.next_batch(5) is None)
fake = os.path.join(work, "fake.py")
write(fake, b"import sys\nopen(sys.argv[1],'a').write(sys.argv[-1]+' ')\nsys.exit(75 if int(sys.argv[-1]) > 10 else 0)\n")
tried = os.path.join(work, "tried")
with contextlib.redirect_stdout(io.StringIO()):
    code = run_training.supervise([tried], 24, [sys.executable, fake])
case("out of memory goes on with a smaller batch", code == 0 and open(tried).read() == "24 18 13 9 ")
config = export_voice.voice_config({"audio": {"sample_rate": 22050}, "espeak": {"voice": "en-gb-x-rp"}}, "n", "en_GB", "medium", 0.5, 0.3, 1.0)
case("the voice config names its language and settings",
     config["language"]["code"] == "en_GB" and config["audio"] == {"sample_rate": 22050, "quality": "medium"} and config["inference"]["noise_w"] == 0.3)
sys.exit(1 if failed else 0)
PY

# ---- the GPU ----------------------------------------------------------------
mkdir -p "${WORK}/bin"
cat > "${WORK}/bin/nvidia-smi" <<'EOT'
#!/bin/bash
printf '%b' "${FAKE_GPUS}"
EOT
cat > "${WORK}/bin/kubectl" <<'EOT'
#!/bin/bash
args="$*"
case "${args}" in
    *"-n llm get"*) echo "GPU-llm1,GPU-llm2" ;;
    *"-n tts get deployment"*) echo "${FAKE_TTS:-1 1}" ;;
    *"-n stt get deployment"*) echo "1 1" ;;
    *"get nodes -o"*) [ -z "${FAKE_DOWN}" ] || exit 1; echo "node1 GPU-llm1:24000:compute:12.0,GPU-llm2:24000:compute:12.0,GPU-free:12000:display:8.6" ;;
    *"gucef\.org/gpus"*) echo "GPU-llm1:24000:compute:12.0,GPU-llm2:24000:compute:12.0,GPU-free:12000:display:8.6" ;;
    *allocatable*) echo 3 ;;
    *hostname*) echo node1 ;;
    *"deployments,statefulsets,daemonsets -A"*) echo "llm|GPU-llm1,GPU-llm2||1|" ;;
esac
EOT
chmod +x "${WORK}/bin/"*
: > "${WORK}/kubeconfig"
# gpu GPUS [settings...]: "uuid reason" of the chosen GPU
gpu() {
    local gpus="$1"
    shift
    env PATH="${WORK}/bin:${PATH}" KUBECONFIG_PATH="${WORK}/kubeconfig" FAKE_GPUS="${gpus}" "$@" bash -c '
        . "$0/defaults.sh"; . "$0/gpu.sh"
        if piper_train_gpu; then echo "${TRAIN_GPU_UUID} ${TRAIN_GPU_FREE_MIB}"; else echo "FAIL ${TRAIN_GPU_REASON}"; fi' "${TRAINING}"
}
ALL='GPU-llm1, 500, 24000\nGPU-llm2, 100, 24000\nGPU-free, 8600, 12000\n'
case_is() { [[ "$2" == $1 ]] || { echo "     got: $2"; return 1; }; }
check "the GPU the LLM server leaves free is taken" case_is "GPU-free 8600" "$(gpu "${ALL}" PIPER_TRAIN_GPU=auto)"
check "a GPU of the LLM server is refused also when named" case_is "FAIL *LLM server*" "$(gpu "${ALL}" PIPER_TRAIN_GPU=GPU-llm1)"
check "too little free video memory is said" case_is "FAIL *2000 MiB*" "$(gpu 'GPU-llm1, 500, 24000\nGPU-free, 2000, 12000\n' PIPER_TRAIN_GPU=auto)"
check "no GPU is said" case_is "FAIL no NVIDIA GPU*" "$(gpu '' PIPER_TRAIN_GPU=auto)"
check "a cluster that does not answer stops it" case_is "FAIL *cannot be asked*" "$(gpu "${ALL}" PIPER_TRAIN_GPU=auto FAKE_DOWN=1)"
check "without a cluster the freest GPU is taken" case_is "GPU-b 9000" "$(gpu 'GPU-a, 7000, 12000\nGPU-b, 9000, 12000\n' PIPER_TRAIN_GPU=auto PIPER_TRAIN_CLUSTER=none)"
speech() { env PATH="${WORK}/bin:${PATH}" KUBECONFIG_PATH="${WORK}/kubeconfig" FAKE_TTS="$1" bash -c '. "$0/defaults.sh"; . "$0/gpu.sh"; piper_train_speech_ready' "${TRAINING}"; }
check "speech services that are up or off do not hold training back" speech "0 "
check "a speech service that is starting holds it back" eval '! speech "1 "'

# ---- settings and the script ------------------------------------------------
settings() { bash -c '. "$0/defaults.sh"; PIPER_TRAIN_RESERVE_MIB=1500; '"$1" "${TRAINING}"; }
check "every base voice is complete" eval '[ -z "$(awk "!/^#/ && (NF != 8 || length(\$7) != 64)" "${TRAINING}/bases.list")" ] && settings "piper_train_base northern && [ \${BASE_QUALITY} = medium ] && ! piper_train_base nobody"'
check "the batch follows the free video memory" settings '[ "$(piper_train_batch 7900 medium) $(piper_train_batch 12000 medium) $(piper_train_batch 6000 medium)" = "12 24 8" ]'
mkdir -p "${WORK}/repo" && git -C "${WORK}/repo" init -q 2>/dev/null
if command -v git >/dev/null 2>&1; then
    check "no work directory inside a repository" eval '! PIPER_TRAIN_DIR="${WORK}/repo/x" "${SCRIPT_DIR}/train.sh" status test >/dev/null 2>&1'
fi
check "names that are no voice names are refused" eval '! PIPER_TRAIN_DIR="${WORK}/dir" "${SCRIPT_DIR}/train.sh" status "../x" >/dev/null 2>&1'
check "a run that never ran says so" eval 'PIPER_TRAIN_DIR="${WORK}/dir" "${SCRIPT_DIR}/train.sh" status test | grep -q "nothing has run"'
exit ${FAILED}
