"""Init container of a Basalt LLM server (../engine-basalt.sh), in a Python image.

Makes the Python environment of the Basalt server and the model file (pack) it serves, both on the model
storage; what is there already is kept. The pack is downloaded (an interrupted download continues where it stopped), or converted here from the same GGUF files
llama.cpp would serve, taking the draft layer and vision sections from a downloaded base pack of the same model.
"""
import hashlib, http.client, json, os, shutil, subprocess, sys, time, urllib.request

home = os.environ["BASALT_HOME"]
packs = os.environ["BASALT_PACKS"]
pack_repo = os.environ["BASALT_PACK_REPO"]
pack_file = os.environ["BASALT_PACK_FILE"]
pack_revision = os.environ.get("BASALT_PACK_REVISION", "")
convert_repo = os.environ.get("BASALT_CONVERT_REPO", "")
convert_files = os.environ.get("BASALT_CONVERT_FILES", "")
convert_out = os.environ.get("BASALT_CONVERT_OUT", "")
hf_cache = os.environ["HF_CACHE"]
HF_ENDPOINT = os.environ.get("HF_ENDPOINT", "https://huggingface.co").rstrip("/")


def run(*args):
    print("+", " ".join(args), flush=True)
    subprocess.run(args, check=True)


venv = os.path.join(home, ".venv")
python = os.path.join(venv, "bin", "python")
if not os.path.exists(os.path.join(venv, ".ready")):
    run(sys.executable, "-m", "venv", "--clear", venv)
    run(python, "-m", "pip", "install", "--no-cache-dir", "-q",
        "-r", os.path.join(home, "requirements.txt"), "huggingface_hub", "hf_xet")
    open(os.path.join(venv, ".ready"), "w").close()

target = os.path.join(packs, convert_out or pack_file)
if os.path.exists(target):
    print("Model file", target, "is there.")
    sys.exit(0)

os.makedirs(packs, exist_ok=True)

def download_file(repo, name, revision, target):
    """Downloads one large file of a Hugging Face repository over HTTP, continuing where an earlier attempt stopped."""
    revision = revision or "main"
    headers = {"User-Agent": "gucef-llm-prepare"}
    token = os.environ.get("HF_TOKEN", "")

    def request(url, extra=None):
        req = urllib.request.Request(url, headers=dict(headers, **(extra or {})))
        if token:
            # not passed on to the file host a redirect points at
            req.add_unredirected_header("Authorization", "Bearer " + token)
        return urllib.request.urlopen(req, timeout=60)

    folder = name.rsplit("/", 1)[0] if "/" in name else ""
    listing = "%s/api/models/%s/tree/%s/%s" % (HF_ENDPOINT, repo, revision, folder)
    entry = next((e for e in json.load(request(listing)) if e["path"] == name), None)
    if entry is None:
        sys.exit("no file %s in %s at %s" % (name, repo, revision))
    size, digest = entry["size"], entry.get("lfs", {}).get("oid", "")

    partial = target + ".part"
    have = os.path.getsize(partial) if os.path.exists(partial) else 0
    free = shutil.disk_usage(os.path.dirname(target)).free
    print("downloading %s from %s: %.1f GB (%.1f GB there already), %.1f GB free"
          % (name, repo, size / 1e9, have / 1e9, free / 1e9), flush=True)
    if free < size - have:
        sys.exit("not enough room for the download")

    failures = 0
    while have < size:
        before = have
        try:
            with request("%s/%s/resolve/%s/%s" % (HF_ENDPOINT, repo, revision, name),
                         {"Range": "bytes=%d-" % have} if have else None) as response:
                if have and response.status != 206:
                    raise OSError("the server does not continue downloads (HTTP %d)" % response.status)
                with open(partial, "ab") as out:
                    shutil.copyfileobj(response, out, 8 * 1024 * 1024)
        except (OSError, http.client.HTTPException) as error:
            print("download interrupted: %s" % error, flush=True)
        have = os.path.getsize(partial) if os.path.exists(partial) else 0
        failures = 0 if have > before else failures + 1
        if failures >= 20:
            sys.exit("the download makes no progress; what is there is kept in " + partial)
        if have < size:
            time.sleep(min(60, 5 * (failures + 1)))

    if have != size:
        os.remove(partial)
        sys.exit("the downloaded file has the wrong size; removed")
    if digest:
        print("checking the download", flush=True)
        check = hashlib.sha256()
        with open(partial, "rb") as data:
            for block in iter(lambda: data.read(8 * 1024 * 1024), b""):
                check.update(block)
        if check.hexdigest() != digest:
            os.remove(partial)
            sys.exit("the downloaded file does not match its checksum; removed")
    os.replace(partial, target)


# runs in the environment made above, which has huggingface_hub
FETCH = r'''
import sys
from huggingface_hub import snapshot_download
repo, pattern, where = sys.argv[1:4]
snapshot_download(repo, allow_patterns=[pattern], cache_dir=where)
'''

base = os.path.join(packs, pack_file)
if not os.path.exists(base):
    download_file(pack_repo, pack_file, pack_revision, base)

if convert_out:
    run(python, "-c", FETCH, convert_repo, convert_files, hf_cache)
    first = subprocess.run(
        [python, "-c",
         "import sys, glob, os\n"
         "from huggingface_hub import snapshot_download\n"
         "d = snapshot_download(sys.argv[1], allow_patterns=[sys.argv[2]], cache_dir=sys.argv[3], local_files_only=True)\n"
         "print(sorted(glob.glob(os.path.join(d, sys.argv[2])))[0])",
         convert_repo, convert_files, hf_cache],
        check=True, capture_output=True, text=True).stdout.strip()
    need, free = os.path.getsize(base) * 1.05, shutil.disk_usage(packs).free
    if free < need:
        sys.exit("not enough room to convert: %.0f GB needed, %.0f GB free" % (need / 1e9, free / 1e9))
    partial = target + ".partial"
    run(python, os.path.join(home, "tools", "convert", "convert.py"),
        # --compat-bf16: a GGUF that quantizes small projections the engine reads as BF16 is refused without it
        "--gguf", first, "--sections-from", base, "--out", partial, "--compat-bf16", "--force")
    os.replace(partial, target)
print("Model file", target, "is ready.")
