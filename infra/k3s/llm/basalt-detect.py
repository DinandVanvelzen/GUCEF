"""Prints the file pattern of a GGUF model that Basalt can convert, or nothing (../engine-basalt.sh).

    python3 basalt-detect.py PROFILE_HF PROFILE_ARGS

PROFILE_HF is repository[:quant]; a "--hf-file NAME" in PROFILE_ARGS names the file instead. Only the Qwen3.8
Flash-Next architecture is accepted: the sections a conversion takes from a base pack have to belong to the same model.
"""
import json, os, re, struct, sys, urllib.request

ENDPOINT = os.environ.get("HF_ENDPOINT", "https://huggingface.co").rstrip("/")
ARCHITECTURE = "qwen4exp"


def fetch(path, extra=None):
    headers = {"User-Agent": "gucef-llm-setup"}
    headers.update(extra or {})
    request = urllib.request.Request(ENDPOINT + path, headers=headers)
    token = os.environ.get("HF_TOKEN", "")
    if token:
        # not passed on to the file host a redirect points at
        request.add_unredirected_header("Authorization", "Bearer " + token)
    return urllib.request.urlopen(request, timeout=15)


def architecture(repo, name):
    """general.architecture from the header of the GGUF file; only its first bytes are downloaded."""
    with fetch("/%s/resolve/main/%s" % (repo, name), {"Range": "bytes=0-65535"}) as response:
        head = response.read(65536)
    key = b"general.architecture"
    at = head.find(key)
    if not head.startswith(b"GGUF") or at < 0:
        return ""
    at += len(key)
    kind, length = struct.unpack_from("<IQ", head, at)
    if kind != 8:       # not a string
        return ""
    return head[at + 12:at + 12 + length].decode("ascii", "replace")


def pattern_of(name):
    """All shards of the model the file belongs to."""
    return re.sub(r"-\d{5}-of-(\d{5})\.gguf$", r"-*-of-\1.gguf", name)


def main():
    repo, _, quant = sys.argv[1].partition(":")
    named = re.search(r"--hf-file[ =](\S+)", sys.argv[2] if len(sys.argv) > 2 else "")
    if named:
        first = named.group(1)
    elif quant:
        wanted = re.compile(r"(^|[-./_])%s($|[-./])" % re.escape(quant), re.I)
        with fetch("/api/models/%s/tree/main?recursive=true" % repo) as response:
            listing = json.load(response)
        files = sorted(e["path"] for e in listing
                       if e["path"].endswith(".gguf") and wanted.search(e["path"])
                       and not os.path.basename(e["path"]).startswith(("mmproj", "imatrix")))
        if not files:
            return
        first = files[0]
    else:
        return
    if architecture(repo, first) == ARCHITECTURE:
        print(pattern_of(first))


try:
    main()
except (OSError, ValueError, KeyError, struct.error) as error:
    print("Could not ask Hugging Face about the model: %s" % error, file=sys.stderr)
