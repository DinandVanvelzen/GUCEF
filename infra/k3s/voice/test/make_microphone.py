#!/usr/bin/env python3
"""Makes the WAV files the end to end test plays as microphone, with the voices the voice service ships (synthetic
speech, 16 bit mono 44.1 kHz): python make_microphone.py http://127.0.0.1:38702 OUTPUT_DIR
"""

import array
import io
import json
import sys
import urllib.request
import wave

RATE = 44100


def speakers(base):
    with urllib.request.urlopen(f"{base}/v2/speakers", timeout=30) as response:
        return {s["label"]: s["id"] for s in json.load(response)["speakers"]}


def say(base, voice, text, language):
    # the speaker embedding keeps an English voice speaking Dutch clearest
    body = {"model": "zonos3", "input": text, "voice": voice, "language": language, "response_format": "wav", "seed": 3,
            "speaker_mode": "embedding"}
    request = urllib.request.Request(f"{base}/v1/audio/speech", json.dumps(body).encode(), {"Content-Type": "application/json"})
    with urllib.request.urlopen(request, timeout=120) as response:
        with wave.open(io.BytesIO(response.read())) as audio:
            samples = array.array("h", audio.readframes(audio.getnframes()))
    # the silence around the words goes, so the timeline below is exact
    loud = [i for i, v in enumerate(samples) if abs(v) > 500]
    return samples[loud[0]:loud[-1] + 1]


def timeline(path, parts):
    samples = array.array("h")
    for part in parts:
        if isinstance(part, (int, float)):
            samples.extend(array.array("h", bytes(2 * int(part * RATE))))
        else:
            samples.extend(part)
    with wave.open(path, "wb") as out:
        out.setnchannels(1)
        out.setsampwidth(2)
        out.setframerate(RATE)
        out.writeframes(samples.tobytes())


def main():
    base, out = sys.argv[1], sys.argv[2]
    voices = speakers(base)
    english, dutch = voices["Savannah"], voices["Savannah"]
    question = say(base, english, "What is a good thing to cook with eggs and spinach?", "en_us")
    first_half = say(base, english, "I would like to know how long I should", "en_us")
    second_half = say(base, english, "boil an egg so the yolk stays soft.", "en_us")
    nederlands = say(base, dutch, "Wat kan ik vanavond koken met eieren en spinazie?", "nl")
    story = say(base, english, "Tell me a long story about an old lighthouse, at least ten sentences.", "en_us")
    stop = say(base, english, "Wait, stop. What is two plus two?", "en_us")
    timeline(f"{out}/question.wav", [4, question, 30])
    timeline(f"{out}/pause.wav", [4, first_half, 0.9, second_half, 30])
    timeline(f"{out}/dutch.wav", [4, nederlands, 30])
    timeline(f"{out}/interrupt.wav", [4, story, 7, stop, 30])


if __name__ == "__main__":
    main()
