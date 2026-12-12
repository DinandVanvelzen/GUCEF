#!/usr/bin/env python3
"""
Speaker embedding service: the voice of a recording as one vector (WeSpeaker ResNet34 by default, any ONNX model with
the same interface: input [batch, frames, 80] log mel filterbank features, output [batch, dimension]).

  POST /v1/audio/embeddings   multipart: file (WAV, or what libsndfile reads: FLAC, OGG/Vorbis, OGG/Opus), model (optional)
       -> { "model": "...", "dimension": N, "embedding": [N floats, unit length], "speech_ms": M }
  GET  /v1/models             -> { "data": [ { "id": "...", "dimension": N } ] }
  GET  /health

Stateless: nothing is stored, audio is held in memory for the length of the request and never written or logged. The
bearer token (VOICEPRINT_TOKEN_FILE or VOICEPRINT_TOKEN) is required when set.

Environment: VOICEPRINT_MODEL_FILE, VOICEPRINT_MODEL_ID, VOICEPRINT_PORT (38799), VOICEPRINT_THREADS (2),
VOICEPRINT_MAX_BYTES (20 MiB), VOICEPRINT_MAX_SECONDS (60), VOICEPRINT_TOKEN_FILE, VOICEPRINT_TOKEN.
"""

import hmac
import io
import json
import math
import os
import sys
import threading
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

import numpy as np
import onnxruntime as ort
import soundfile as sf
from scipy.signal import resample_poly

SAMPLE_RATE = 16000
MEL_BINS = 80
FRAME_LEN = 400          # 25 ms
FRAME_SHIFT = 160        # 10 ms
FFT_SIZE = 512
VAD_FRAME = 320          # 20 ms
MIN_FEATURE_FRAMES = 30  # the network needs a few hundred ms to say anything


def mel_scale(freq):
    return 1127.0 * np.log(1.0 + freq / 700.0)


def mel_filterbank():
    """The Kaldi mel filterbank (low 20 Hz, high Nyquist): [MEL_BINS, FFT_SIZE/2 + 1]"""
    low, high = 20.0, SAMPLE_RATE / 2.0
    mel_low, mel_high = mel_scale(low), mel_scale(high)
    delta = (mel_high - mel_low) / (MEL_BINS + 1)
    bins = FFT_SIZE // 2 + 1
    fft_freqs = np.arange(bins) * (SAMPLE_RATE / FFT_SIZE)
    mel = mel_scale(fft_freqs)
    bank = np.zeros((MEL_BINS, bins), dtype=np.float32)
    for i in range(MEL_BINS):
        left = mel_low + i * delta
        centre = left + delta
        right = centre + delta
        up = (mel - left) / (centre - left)
        down = (right - mel) / (right - centre)
        bank[i] = np.maximum(0.0, np.minimum(up, down))
    return bank


MEL_BANK = mel_filterbank()
WINDOW = np.power(0.5 - 0.5 * np.cos(2.0 * np.pi * np.arange(FRAME_LEN) / (FRAME_LEN - 1)), 0.85).astype(np.float32)


def fbank(samples):
    """Kaldi style log mel features of 16 kHz mono float samples in [-1, 1], mean normalised over the recording"""
    wave = samples.astype(np.float32) * 32768.0
    count = 1 + (len(wave) - FRAME_LEN) // FRAME_SHIFT if len(wave) >= FRAME_LEN else 0
    if count <= 0:
        return np.zeros((0, MEL_BINS), dtype=np.float32)
    index = np.arange(FRAME_LEN)[None, :] + FRAME_SHIFT * np.arange(count)[:, None]
    frames = wave[index]
    frames = frames - frames.mean(axis=1, keepdims=True)
    previous = np.concatenate([frames[:, :1], frames[:, :-1]], axis=1)
    frames = (frames - 0.97 * previous) * WINDOW
    spectrum = np.abs(np.fft.rfft(frames, n=FFT_SIZE, axis=1)) ** 2
    mel = spectrum @ MEL_BANK.T
    features = np.log(np.maximum(mel, np.finfo(np.float32).eps)).astype(np.float32)
    return features - features.mean(axis=0, keepdims=True)


def decode(data, max_seconds):
    """16 kHz mono float samples of an audio file; raises ValueError with the reason"""
    try:
        audio, rate = sf.read(io.BytesIO(data), dtype='float32', always_2d=True)
    except Exception as error:
        raise ValueError('the recording cannot be read: ' + str(error))
    if audio.shape[0] == 0:
        raise ValueError('the recording is empty')
    if audio.shape[0] / float(rate) > max_seconds:
        raise OverflowError('the recording is longer than %d seconds' % max_seconds)
    mono = audio.mean(axis=1)
    if rate != SAMPLE_RATE:
        divisor = math.gcd(int(rate), SAMPLE_RATE)
        mono = resample_poly(mono, SAMPLE_RATE // divisor, int(rate) // divisor).astype(np.float32)
    return mono


def speech_only(samples):
    """The samples of the frames that carry speech, and how many milliseconds that is. An energy gate: a frame counts
    when it is well above the noise floor of the recording and not far under its loud parts. Without any such frame
    the whole recording is returned with 0 ms."""
    frames = len(samples) // VAD_FRAME
    if frames < 5:
        return samples, 0
    shaped = samples[:frames * VAD_FRAME].reshape(frames, VAD_FRAME)
    level = 10.0 * np.log10(np.mean(shaped.astype(np.float64) ** 2, axis=1) + 1e-10)
    floor = np.percentile(level, 10)
    loud = np.percentile(level, 95)
    threshold = max(floor + 10.0, loud - 30.0, -60.0)
    active = level > threshold
    # a gap of up to 100 ms between two active frames belongs to the speech around it
    smoothed = active.copy()
    indexes = np.flatnonzero(active)
    for before, after in zip(indexes[:-1], indexes[1:]):
        if 1 < after - before <= 6:
            smoothed[before:after] = True
    if not smoothed.any():
        return samples, 0
    kept = shaped[smoothed].reshape(-1)
    return kept, int(smoothed.sum()) * VAD_FRAME * 1000 // SAMPLE_RATE


class Engine:
    def __init__(self, model_file, model_id, threads):
        options = ort.SessionOptions()
        options.intra_op_num_threads = threads
        options.inter_op_num_threads = 1
        self.session = ort.InferenceSession(model_file, options, providers=['CPUExecutionProvider'])
        self.input_name = self.session.get_inputs()[0].name
        self.model_id = model_id
        self.lock = threading.Lock()
        self.dimension = int(self.embed(np.random.RandomState(1).randn(MIN_FEATURE_FRAMES * 4, MEL_BINS).astype(np.float32)).shape[0])

    def embed(self, features):
        with self.lock:
            out = self.session.run(None, {self.input_name: features[None, :, :]})[0]
        vector = np.asarray(out, dtype=np.float32).reshape(-1)
        norm = float(np.linalg.norm(vector))
        return vector / norm if norm > 0.0 else vector


def parse_multipart(content_type, body):
    """The parts of a multipart/form-data body: {name: bytes}"""
    boundary = None
    for item in content_type.split(';')[1:]:
        key, _, value = item.strip().partition('=')
        if key.lower() == 'boundary':
            boundary = value.strip('"')
    if not boundary:
        raise ValueError('no multipart boundary')
    delimiter = b'--' + boundary.encode('latin-1')
    parts = {}
    for chunk in body.split(delimiter)[1:]:
        if chunk.startswith(b'--'):
            break
        head, separator, content = chunk.lstrip(b'\r\n').partition(b'\r\n\r\n')
        if not separator:
            continue
        name = None
        for line in head.decode('latin-1').split('\r\n'):
            if line.lower().startswith('content-disposition'):
                for item in line.split(';')[1:]:
                    key, _, value = item.strip().partition('=')
                    if key.lower() == 'name':
                        name = value.strip('"')
        if name is not None:
            parts[name] = content[:-2] if content.endswith(b'\r\n') else content
    return parts


class Handler(BaseHTTPRequestHandler):
    server_version = 'voiceprint'
    protocol_version = 'HTTP/1.1'
    engine = None
    token = ''
    max_bytes = 20 * 1024 * 1024
    max_seconds = 60

    def log_message(self, fmt, *args):
        # request lines only: no bodies, no names, no addresses of who spoke
        sys.stderr.write('voiceprint: %s %s\n' % (self.command, self.path.split('?')[0]))

    def send_json(self, status, payload):
        body = json.dumps(payload).encode('utf-8')
        self.send_response(status)
        self.send_header('Content-Type', 'application/json')
        self.send_header('Content-Length', str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def authorised(self):
        if not self.token:
            return True
        given = self.headers.get('Authorization', '')
        return given.startswith('Bearer ') and hmac.compare_digest(given[7:].encode('utf-8'), self.token.encode('utf-8'))

    def do_GET(self):
        path = self.path.split('?')[0]
        if path == '/health':
            return self.send_json(200, {'status': 'ok'})
        if not self.authorised():
            return self.send_json(401, {'error': 'a bearer token is needed'})
        if path in ('/v1/models', '/models'):
            return self.send_json(200, {'data': [{'id': self.engine.model_id, 'dimension': self.engine.dimension}]})
        return self.send_json(404, {'error': 'not found'})

    def do_POST(self):
        path = self.path.split('?')[0]
        length = int(self.headers.get('Content-Length', '0') or 0)
        if not self.authorised():
            self.rfile.read(min(length, self.max_bytes))
            return self.send_json(401, {'error': 'a bearer token is needed'})
        if path not in ('/v1/audio/embeddings', '/audio/embeddings'):
            return self.send_json(404, {'error': 'not found'})
        if length <= 0 or length > self.max_bytes:
            self.close_connection = True
            return self.send_json(413, {'error': 'the request is empty or larger than %d bytes' % self.max_bytes})
        body = self.rfile.read(length)
        try:
            parts = parse_multipart(self.headers.get('Content-Type', ''), body)
            if 'file' not in parts:
                return self.send_json(400, {'error': 'the form has no file'})
            requested = parts.get('model', b'').decode('utf-8', 'replace').strip()
            if requested and requested != self.engine.model_id:
                return self.send_json(404, {'error': 'the model %s is not served' % requested[:80]})
            samples = decode(parts['file'], self.max_seconds)
            speech, speech_ms = speech_only(samples)
            features = fbank(speech)
            if features.shape[0] < MIN_FEATURE_FRAMES:
                features = fbank(samples)
                speech_ms = 0
            if features.shape[0] < MIN_FEATURE_FRAMES:
                return self.send_json(422, {'error': 'the recording is too short to hold a voice'})
            vector = self.engine.embed(features)
            return self.send_json(200, {'model': self.engine.model_id, 'dimension': int(vector.shape[0]),
                                        'embedding': [float(x) for x in vector], 'speech_ms': int(speech_ms)})
        except OverflowError as error:
            return self.send_json(413, {'error': str(error)})
        except ValueError as error:
            return self.send_json(400, {'error': str(error)})
        except Exception as error:
            sys.stderr.write('voiceprint: embedding failed: %s\n' % type(error).__name__)
            return self.send_json(500, {'error': 'the embedding failed'})


def read_token():
    path = os.environ.get('VOICEPRINT_TOKEN_FILE', '')
    if path:
        with open(path, 'r') as handle:
            return handle.read().strip()
    return os.environ.get('VOICEPRINT_TOKEN', '').strip()


def main():
    model_file = os.environ.get('VOICEPRINT_MODEL_FILE', '/models/voxceleb_resnet34.onnx')
    model_id = os.environ.get('VOICEPRINT_MODEL_ID', 'wespeaker-voxceleb-resnet34')
    port = int(os.environ.get('VOICEPRINT_PORT', '38799'))
    Handler.engine = Engine(model_file, model_id, int(os.environ.get('VOICEPRINT_THREADS', '2')))
    Handler.token = read_token()
    Handler.max_bytes = int(os.environ.get('VOICEPRINT_MAX_BYTES', str(20 * 1024 * 1024)))
    Handler.max_seconds = int(os.environ.get('VOICEPRINT_MAX_SECONDS', '60'))
    server = ThreadingHTTPServer(('0.0.0.0', port), Handler)
    sys.stderr.write('voiceprint: %s, dimension %d, port %d, %s\n' % (model_id, Handler.engine.dimension, port,
                     'token required' if Handler.token else 'no token'))
    server.serve_forever()


if __name__ == '__main__':
    main()
