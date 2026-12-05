"""The front of the voice service: trained Piper voices next to the voices of the ZONOS server behind it.

A Piper voice is a trained model in the recordings directory: NAME.onnx with NAME.onnx.json. It speaks one language
(that of its model) on the CPU. Requests for it in that language are answered here; in another language a voice of the
ZONOS server speaks (FALLBACK_VOICE, or its first). Everything else goes to the ZONOS server unchanged.

Environment: RECORDINGS (directory), UPSTREAM (host:port of the ZONOS server; empty: Piper runs alone), PORT, FALLBACK_VOICE, SENTENCE_PAUSE
(seconds of silence between the sentences of a Piper voice).
"""
import http.client, io, json, os, re, struct, sys, threading, wave
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

RECORDINGS = os.environ.get("RECORDINGS", "/data/recordings")
UPSTREAM = os.environ.get("UPSTREAM", "127.0.0.1:8000")
PORT = int(os.environ.get("PORT", "8001"))
MAX_BODY = 256 * 1024
FALLBACK_VOICE = os.environ.get("FALLBACK_VOICE", "Rupert")
SENTENCE_PAUSE = float(os.environ.get("SENTENCE_PAUSE", "0.25"))
NAME = re.compile(r"^[A-Za-z0-9][A-Za-z0-9 -]*$")

_lock = threading.Lock()
_loaded = {}


def piper_models():
    """name (lower case) -> (name, model path, language family)"""
    found = {}
    try:
        entries = sorted(os.listdir(RECORDINGS))
    except OSError:
        return found
    for entry in entries:
        if not entry.endswith(".onnx") or not NAME.match(entry[:-5]):
            continue
        path = os.path.join(RECORDINGS, entry)
        try:
            with open(path + ".json", encoding="utf-8") as config:
                data = json.load(config)
            code = data.get("language", {}).get("code") or data.get("espeak", {}).get("voice") or ""
        except (OSError, ValueError, AttributeError):
            continue
        found[entry[:-5].lower()] = (entry[:-5], path, family(code))
    return found


def family(code):
    return re.split(r"[-_]", str(code or "").strip().lower())[0]


def load(path):
    from piper import PiperVoice
    stamp = os.stat(path).st_mtime_ns
    with _lock:
        if _loaded.get(path, (None,))[0] != stamp:
            _loaded[path] = (stamp, PiperVoice.load(path))
        return _loaded[path][1]


def upstream(method, path, body=None, headers=None, timeout=300):
    connection = http.client.HTTPConnection(UPSTREAM, timeout=timeout)
    connection.request(method, path, body=body, headers=headers or {})
    return connection, connection.getresponse()


def upstream_speakers():
    if not UPSTREAM:
        return {"speakers": []}
    connection, response = upstream("GET", "/v2/speakers", timeout=30)
    try:
        if response.status != 200:
            raise OSError("voice list: HTTP %d" % response.status)
        return json.loads(response.read())
    finally:
        connection.close()


def speakers():
    """The voice list of the ZONOS server, with the Piper voices that have no clone of their name added."""
    listing = upstream_speakers()
    known = {str(s.get("label", "")).lower() for s in listing.get("speakers", [])}
    for key, (name, _, language) in piper_models().items():
        if key not in known:
            listing.setdefault("speakers", []).append(
                {"id": "piper:" + name, "label": name, "scope": "piper", "is_default": False, "languages": [language]})
    return listing


class Handler(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"

    def log_message(self, *args):
        pass

    def reply(self, status, data, kind="application/json"):
        self.send_response(status)
        self.send_header("Content-Type", kind)
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def error(self, status, text):
        self.reply(status, json.dumps({"detail": text}).encode())

    def body(self):
        try:
            length = int(self.headers.get("Content-Length", "0"))
        except ValueError:
            length = -1
        if length < 0 or length > MAX_BODY or self.headers.get("Transfer-Encoding"):
            self.close_connection = True
            self.error(413, "the request is too large or has no length")
            return None
        return self.rfile.read(length)

    def do_GET(self):
        try:
            if self.path.split("?")[0] == "/v2/speakers":
                return self.reply(200, json.dumps(speakers()).encode())
            return self.forward("GET", None)
        except (OSError, ValueError, http.client.HTTPException) as problem:
            self.fail(problem)

    def do_DELETE(self):
        try:
            return self.forward("DELETE", None)
        except (OSError, ValueError, http.client.HTTPException) as problem:
            self.fail(problem)

    def do_POST(self):
        body = self.body()
        if body is None:
            return
        try:
            if self.path.split("?")[0] == "/v1/audio/speech":
                return self.speech(body)
            return self.forward("POST", body)
        except (OSError, ValueError, http.client.HTTPException) as problem:
            self.fail(problem)

    def fail(self, problem):
        print("%s %s failed: %s" % (self.command, self.path, problem), file=sys.stderr, flush=True)
        self.close_connection = True
        try:
            self.error(502, "the voice service could not answer")
        except OSError:
            pass

    def speech(self, body):
        try:
            request = json.loads(body)
            wanted = str(request.get("voice", ""))
        except (ValueError, AttributeError):
            return self.forward("POST", body)
        models = piper_models()
        if not models and UPSTREAM:
            return self.forward("POST", body)
        if wanted.startswith("piper:"):
            key, listing = wanted[6:].lower(), None
        else:
            key, listing = wanted.lower(), None
            if key not in models:
                listing = upstream_speakers()
                key = next((str(s.get("label", "")).lower() for s in listing.get("speakers", [])
                            if s.get("id") == wanted), key)
        if key not in models:
            return self.forward("POST", body)
        _, path, language = models[key]
        asked = family(request.get("language"))
        if asked and language and asked != language:
            # another language than the model speaks: a voice of the server
            voices = (listing or upstream_speakers()).get("speakers", [])
            other = next((s for s in voices if str(s.get("label", "")).lower() == FALLBACK_VOICE.lower()),
                         voices[0] if voices else None)
            if other is None:
                return self.error(400, "this voice only speaks '%s'" % language)
            request["voice"] = other["id"]
            return self.forward("POST", json.dumps(request).encode())
        self.piper(path, str(request.get("input", "")), str(request.get("response_format", "wav")))

    def piper(self, path, text, kind):
        if kind not in ("pcm", "wav"):
            return self.error(400, "a Piper voice answers as pcm or wav")
        if not text.strip():
            return self.error(400, "no input")
        voice = load(path)
        rate = voice.config.sample_rate
        if kind == "wav":
            data = io.BytesIO()
            with wave.open(data, "wb") as target:
                target.setnchannels(1)
                target.setsampwidth(2)
                target.setframerate(rate)
                with _lock:
                    for index, chunk in enumerate(voice.synthesize(text)):
                        if index:
                            target.writeframes(b"\0\0" * int(rate * SENTENCE_PAUSE))
                        target.writeframes(chunk.audio_int16_bytes)
            return self.reply(200, data.getvalue(), "audio/wav")
        # as the ZONOS server: 32 bit float samples, sent sentence by sentence
        self.send_response(200)
        self.send_header("Content-Type", "application/octet-stream")
        self.send_header("X-Audio-Sample-Rate", str(rate))
        self.send_header("Transfer-Encoding", "chunked")
        self.end_headers()
        with _lock:
            chunks = list(voice.synthesize(text))
        for index, chunk in enumerate(chunks):
            if index:
                self.chunk(b"\0\0\0\0" * int(rate * SENTENCE_PAUSE))
            samples = chunk.audio_float_array
            self.chunk(struct.pack("<%df" % len(samples), *samples))
        self.wfile.write(b"0\r\n\r\n")

    def chunk(self, data):
        if data:
            self.wfile.write(b"%x\r\n" % len(data) + data + b"\r\n")
            self.wfile.flush()

    def forward(self, method, body):
        if not UPSTREAM:
            if method == "GET" and self.path.split("?")[0] in ("/v2/health", "/health"):
                return self.reply(200, b'{"status": "ok"}')
            if self.path.split("?")[0] == "/v1/audio/speech":
                return self.error(400, "unknown voice: only trained Piper voices are set up")
            return self.error(404, "this needs the ZONOS engine, which is not set up")
        headers = {k: v for k, v in self.headers.items() if k.lower() in ("content-type", "accept")}
        connection, response = upstream(method, self.path, body, headers)
        try:
            self.send_response(response.status)
            length = response.getheader("Content-Length")
            for key, value in response.getheaders():
                if key.lower() not in ("connection", "transfer-encoding", "content-length", "server", "date", "keep-alive"):
                    self.send_header(key, value)
            if length is not None:
                self.send_header("Content-Length", length)
            else:
                self.send_header("Transfer-Encoding", "chunked")
            self.end_headers()
            while True:
                data = response.read1(65536)
                if not data:
                    break
                if length is not None:
                    self.wfile.write(data)
                    self.wfile.flush()
                else:
                    self.chunk(data)
            if length is None:
                self.wfile.write(b"0\r\n\r\n")
        finally:
            connection.close()


if __name__ == "__main__":
    print("voice gateway on port %d, ZONOS server %s, Piper voices: %s"
          % (PORT, UPSTREAM, ", ".join(sorted(v[0] for v in piper_models().values())) or "none"), flush=True)
    ThreadingHTTPServer(("0.0.0.0", PORT), Handler).serve_forever()
