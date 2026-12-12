"""Audio helpers: cutting utterances out of a stream by loudness, resampling, and sample format changes."""

import numpy as np


def to_float(samples: np.ndarray) -> np.ndarray:
    return samples.astype(np.float32) / 32768.0


def float_to_int16(samples: np.ndarray) -> np.ndarray:
    return (np.clip(samples, -1.0, 1.0) * 32767.0).astype(np.int16)


def resample(samples: np.ndarray, src_rate: int, dst_rate: int) -> np.ndarray:
    """Linear interpolation resampling of mono samples (any dtype in, float32 out)."""
    samples = samples.astype(np.float32)
    if src_rate == dst_rate or samples.size == 0:
        return samples
    out_len = max(1, int(round(samples.size * dst_rate / src_rate)))
    positions = np.linspace(0, samples.size - 1, out_len)
    return np.interp(positions, np.arange(samples.size), samples).astype(np.float32)


def wav_bytes(samples16: np.ndarray, rate: int) -> bytes:
    """A 16 bit mono WAV file."""
    data = samples16.astype("<i2").tobytes()
    header = b"RIFF" + (36 + len(data)).to_bytes(4, "little") + b"WAVEfmt " + (16).to_bytes(4, "little")
    header += (1).to_bytes(2, "little") + (1).to_bytes(2, "little") + rate.to_bytes(4, "little")
    header += (rate * 2).to_bytes(4, "little") + (2).to_bytes(2, "little") + (16).to_bytes(2, "little")
    return header + b"data" + len(data).to_bytes(4, "little") + data


class Segmenter:
    """Cuts a stream of 16 bit mono samples into utterances: speech starts when a frame is louder than `level` (RMS, 0..1
    of full scale) and ends after `silence_ms` of quieter frames. Utterances shorter than `min_ms` are dropped as noise;
    one longer than `max_ms` is cut."""

    def __init__(self, rate: int, level: float = 0.015, silence_ms: int = 700, min_ms: int = 300, max_ms: int = 30000,
                 pre_roll_ms: int = 200):
        self.rate = rate
        self.level = level
        self.silence_samples = rate * silence_ms // 1000
        self.min_samples = rate * min_ms // 1000
        self.max_samples = rate * max_ms // 1000
        self.pre_roll_samples = rate * pre_roll_ms // 1000
        self.speaking = False
        self._chunks = []
        self._length = 0
        self._quiet = 0
        self._pre = np.zeros(0, dtype=np.int16)

    def _loud(self, frame: np.ndarray) -> bool:
        if frame.size == 0:
            return False
        rms = float(np.sqrt(np.mean(np.square(frame.astype(np.float32) / 32768.0))))
        return rms >= self.level

    def feed(self, frame: np.ndarray):
        """Takes one frame (int16 mono). Returns (started, utterances): whether speech started with this frame, and the
        utterances that ended with it (zero or one, as int16 arrays)."""
        loud = self._loud(frame)
        started = False
        done = []
        if not self.speaking:
            if loud:
                self.speaking = True
                started = True
                self._chunks = [self._pre, frame]
                self._length = self._pre.size + frame.size
                self._quiet = 0
            else:
                self._pre = np.concatenate([self._pre, frame])[-self.pre_roll_samples:]
            return started, done
        self._chunks.append(frame)
        self._length += frame.size
        self._quiet = 0 if loud else self._quiet + frame.size
        if self._quiet >= self.silence_samples or self._length >= self.max_samples:
            utterance = np.concatenate(self._chunks)
            speech_samples = self._length - self._quiet
            if speech_samples >= self.min_samples:
                done.append(utterance)
            self.speaking = False
            self._chunks = []
            self._length = 0
            self._quiet = 0
            self._pre = np.zeros(0, dtype=np.int16)
        return started, done
