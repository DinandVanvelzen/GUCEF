"""Makes one reference recording for voices.sh out of a folder of short clips.

    python3 -I make_reference.py FOLDER SECONDS OUT.wav

The WAV files below FOLDER are joined in the order of their names, a short pause between them, until SECONDS are
reached. Clips have to be PCM WAV files of one sample rate, channel count and sample width.
"""
import os, sys, wave

PAUSE_SECONDS = 0.25


def main():
    folder, seconds, out = sys.argv[1], float(sys.argv[2]), sys.argv[3]
    clips = sorted((os.path.join(d, f) for d, _, files in os.walk(folder) for f in files if f.lower().endswith(".wav")),
                   key=lambda p: (os.path.basename(p), p))
    if not clips:
        sys.exit("no .wav files in " + folder)
    shape, frames, parts, used = None, 0, [], 0
    for path in clips:
        try:
            with wave.open(path, "rb") as clip:
                this = (clip.getnchannels(), clip.getsampwidth(), clip.getframerate())
                count = clip.getnframes()
                data = clip.readframes(count)
        except (wave.Error, EOFError) as error:
            print("left out %s: %s" % (path, error), file=sys.stderr)
            continue
        if shape is None:
            shape = this
        if this != shape:
            print("left out %s: another format than the first clip" % path, file=sys.stderr)
            continue
        channels, width, rate = shape
        pause = int(rate * PAUSE_SECONDS) if parts else 0
        # whole clips only: a cut off word teaches a wrong ending
        if parts and (frames + pause + count) > seconds * rate:
            break
        parts.append((b"\x80" if width == 1 else b"\x00") * (pause * channels * width) + data)
        frames += pause + count
        used += 1
    if not parts:
        sys.exit("no usable .wav file in " + folder)
    channels, width, rate = shape
    with wave.open(out, "wb") as target:
        target.setnchannels(channels)
        target.setsampwidth(width)
        target.setframerate(rate)
        target.writeframes(b"".join(parts))
    print("%d clips, %.1f s, %d Hz" % (used, frames / rate, rate))


if __name__ == "__main__":
    main()
