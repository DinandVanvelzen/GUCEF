#!/usr/bin/env python3
"""
Calibration of the speaker embeddings with the voices of the local speech synthesis service: every voice speaks the same
sentences, the voiceprint service embeds them, and the scores of the same voice (other sentence) and of another voice are
compared with the thresholds of the verifier (gucefSPEECH CSpeakerVerifierSettings: accept 0.60, continue 0.45, reject 0.30).

  calibrate.py --tts http://127.0.0.1:18000 --service http://127.0.0.1:38799/v1 --token-file FILE [--voices a,b,c] [--max-voices 4]

Asserted: the mean score of the same voice is clearly above the mean score of another voice (exit code 1 otherwise).
Recorded, never asserted: the matrix of all scores and which pairs of voices pass the accept score. A voice that a synthesis
service clones from a recording of a person can score high against the voiceprint of that person: that is what this
verification cannot stop, and the output shows how often it happens.
"""
import argparse
import itertools
import json
import math
import sys
import urllib.request
import uuid

SENTENCES = [
    'Good morning. Please tell me what the weather will be like tomorrow, and whether I need an umbrella in the afternoon.',
    'The build of last night finished without errors, and the new version of the service is ready for the family to try.',
    'I would like to listen to some quiet music while I cook dinner, nothing too loud, perhaps something with a piano.',
]


def post_json(url, payload, timeout=300):
    request = urllib.request.Request(url, json.dumps(payload).encode('utf-8'), {'Content-Type': 'application/json'})
    with urllib.request.urlopen(request, timeout=timeout) as response:
        return response.read()


def embed(service, token, audio):
    boundary = uuid.uuid4().hex
    body = ('--%s\r\nContent-Disposition: form-data; name="file"; filename="a.wav"\r\nContent-Type: audio/wav\r\n\r\n' % boundary).encode() + \
        audio + ('\r\n--%s--\r\n' % boundary).encode()
    request = urllib.request.Request(service + '/audio/embeddings', body, {'Content-Type': 'multipart/form-data; boundary=' + boundary,
                                                                            'Authorization': 'Bearer ' + token})
    with urllib.request.urlopen(request, timeout=120) as response:
        answer = json.loads(response.read())
    return answer['embedding'], answer['speech_ms']


def cosine(a, b):
    return sum(x * y for x, y in zip(a, b)) / (math.sqrt(sum(x * x for x in a)) * math.sqrt(sum(y * y for y in b)))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--tts', required=True)
    parser.add_argument('--service', required=True)
    parser.add_argument('--token-file', required=True)
    parser.add_argument('--voices', default='')
    parser.add_argument('--max-voices', type=int, default=4)
    parser.add_argument('--model', default='zonos3')
    parser.add_argument('--accept', type=float, default=0.60)
    args = parser.parse_args()
    token = open(args.token_file).read().strip()

    with urllib.request.urlopen(args.tts + '/v2/speakers', timeout=30) as response:
        speakers = json.loads(response.read())
    speakers = speakers if isinstance(speakers, list) else speakers.get('speakers', speakers.get('data', []))
    chosen = [v for v in args.voices.split(',') if v]
    ids = {}
    for speaker in speakers:
        label = speaker.get('label') or speaker.get('name') or speaker.get('id')
        ids[label] = speaker.get('id')
    if not chosen:
        chosen = list(ids)[:args.max_voices]
    if len(chosen) < 2:
        print('need at least two voices, the service has: %s' % ', '.join(ids), file=sys.stderr)
        return 2

    vectors = {}
    for voice in chosen:
        for index, sentence in enumerate(SENTENCES):
            audio = post_json(args.tts + '/v1/audio/speech', {'model': args.model, 'input': sentence, 'voice': ids.get(voice, voice),
                                                              'response_format': 'wav'})
            vector, speech_ms = embed(args.service, token, audio)
            vectors[(voice, index)] = vector
            print('%-20s sentence %d: %5d ms of speech' % (voice, index, speech_ms))

    same, other = [], []
    for (a, i), (b, j) in itertools.combinations(vectors, 2):
        score = cosine(vectors[(a, i)], vectors[(b, j)])
        (same if a == b else other).append(score)
    print()
    print('same voice, other sentence: mean %.2f  min %.2f  (%d pairs)' % (sum(same) / len(same), min(same), len(same)))
    print('another voice:              mean %.2f  max %.2f  (%d pairs)' % (sum(other) / len(other), max(other), len(other)))
    print('pairs of another voice at or above accept %.2f: %d of %d' % (args.accept, sum(1 for s in other if s >= args.accept), len(other)))
    print()
    print('voice vs voice (mean over sentence pairs):')
    for a in chosen:
        print('  %-20s' % a + ' '.join('%5.2f' % (sum(cosine(vectors[(a, i)], vectors[(b, j)]) for i in range(len(SENTENCES)) for j in range(len(SENTENCES))
                                                       if a != b or i != j) / (len(SENTENCES) ** 2 - (len(SENTENCES) if a == b else 0))) for b in chosen))
    if sum(same) / len(same) <= sum(other) / len(other) + 0.15:
        print('FAILED: the same voice does not score clearly above another voice', file=sys.stderr)
        return 1
    print('OK')
    return 0


if __name__ == '__main__':
    sys.exit(main())
