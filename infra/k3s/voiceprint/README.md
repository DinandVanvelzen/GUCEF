# Voiceprint service

Speaker embeddings for the chat hub (`tools/gucefChatHub`, section `speaker`): a recording goes in, a vector of 256 numbers
that describes the voice comes out. The hub compares that vector with the voiceprint an account enrolled and decides, from
accumulated speech, whether a spoken request (a call, a voice message) is by that person. The tool sources that are marked
`needsVoice` are offered only after such a pass. Optional: without this service the hub verifies nobody and those sources
are never offered.

- Namespace `voiceprint`, Deployment and Service `voiceprint`, port 38799. In-cluster address
  `http://voiceprint.voiceprint.svc.cluster.local:38799/v1`. Not reachable from the LAN; from the cluster only for the
  namespaces of `VOICEPRINT_ALLOW_NAMESPACES` (default `matrix`, a NetworkPolicy) and with the bearer token of the Secret
  `voiceprint-token`.
- `POST /v1/audio/embeddings` (multipart: `file`, optional `model`) answers `{ "model", "dimension", "embedding", "speech_ms" }`.
  The file is WAV, FLAC or OGG (Opus, Vorbis: what a Matrix voice message is); it is made 16 kHz mono, cut down to the
  frames that carry speech (an energy gate; `speech_ms` is what is left), turned into 80 bin log mel features and run through
  the model. `GET /v1/models`, `GET /health`.
- CPU only, no GPU: an embedding of a few seconds of speech takes a fraction of a second. Nothing is stored: no audio, no
  voiceprint, no name. The audio exists in memory for the length of the request; the log has one line per request with the
  path only. The voiceprints are kept by the hub, sealed (below).
- No image is built: the code of the service (`container/server.py`) is a ConfigMap on a `python:3.12-slim` pod; an init
  container installs the pinned packages of `container/requirements.txt` and downloads the model of `container/models.list`
  onto the volume `voiceprint-data-pvc` (internet needed for that, not for running), checking the sha256 of the model.

## Install

```bash
cp config.env.example config.env     # optional; everything has a default
./setup.sh                           # idempotent: changes of config.env or container/ are applied by running it again
./uninstall.sh [--wipe-data]
```

## The hub

The hub needs the token, in its own namespace, and a place for the sealed voiceprints. With the Matrix deployment of
`../matrix` (which this directory does not change) that is:

1. Copy the token: `kubectl -n voiceprint get secret voiceprint-token -o jsonpath='{.data.token}' | base64 -d |
   kubectl -n matrix create secret generic voiceprint-token --from-file=token=/dev/stdin` (mounted into the hub pod).
2. A second Secret in `matrix` with a key for the sealed store, 32 random bytes: `openssl rand -out key.bin 32` and
   `kubectl -n matrix create secret generic voiceprint-key --from-file=key=key.bin`, then delete `key.bin`. The key is kept
   apart from the data on purpose: the volume with the voiceprints and its backups do not hold it.
3. A directory of the state volume of the hub for the voiceprints (`/var/lib/gucef-chat-hub/voiceprints`, the volume that
   `../matrix/hub` already mounts) and both Secrets mounted into the hub pod (a change of `../matrix/hub/deployment.yaml.tmpl`).
4. The section of the hub configuration (`CHAT_HUB_CONFIG`):

```json
"speaker": {
  "baseUrl": "http://voiceprint.voiceprint.svc.cluster.local:38799/v1",
  "tokenFile": "/secrets/voiceprint-token/token", "tokenFileMode": "mounted-secret",
  "storeDir": "/var/lib/gucef-chat-hub/voiceprints",
  "keyFile": "/secrets/voiceprint-key/key", "keyFileMode": "mounted-secret"
}
```

Optional keys: `enrolSamples` (6), `acceptScore` (0.60), `continueScore` (0.45), `rejectScore` (0.30), `minSpeechMs` (6000),
`minTurnSpeechMs` (1200), `windowSecs` (120), `windowSpeechMs` (10000), `replayScore` (0.985), `timeoutSecs` (10).
The tool sources that need a verified voice carry `"needsVoice": true`. The README of the hub has the rest.

An unusable section (service address or key missing) is logged and leaves the gate empty: nobody is verified.

## Enrolment

A person cannot enrol from a chat. Whoever has access to the hub (`kubectl exec`) opens a window for an account (the name the hub knows it by: for Matrix the user name without the server, `alice` for `@alice:server`), and during
the window the first call of that account enrols:

```bash
kubectl -n matrix exec deploy/chat-hub -- gucefChatHub --admin voice-enrol-open alice --minutes 10
```

The first utterance of the call only starts it; the person then reads six short sentences that the bot gives, in the
call, in their normal voice and distance from the microphone. The sentences and what is heard never reach the model and
are not kept in the conversation. Six samples that do not agree with each other (more than one speaker in the room) are
thrown away and the bot starts again. The voiceprint is stored sealed and the window closes. Other commands:
`voice-enrol-close ACCOUNT`, `voice-enrol-wav ACCOUNT FILE.wav...` (from recordings, for the same administrator),
`voice-forget ACCOUNT`, `voice-list`, `voice-status ACCOUNT`, `voice-score ACCOUNT FILE.wav...`.

A voiceprint belongs to the model that made it; a change of `VOICEPRINT_MODEL_ID` makes every voiceprint unusable
(the verification then fails closed) until the people enrol again.

## What this does and does not claim

It claims: the voice in this call or recording matches the enrolled voiceprint of this account above a threshold, on enough
speech, recently, and it stops claiming that as soon as another voice speaks or the window lapses. A pass is accumulated
over several seconds of speech, not one word; a session holds while later turns match, drops at once for a turn that
scores like someone else, and drops after `windowSecs` without a turn that held it. Everything that is not a clear pass
(no voiceprint, the service down, too little speech, another model, a score in between) is no pass.

It does **not** claim, and does not provide:

- **Liveness.** A recording of the person passes. There is a crude check against the same recording being played twice in
  one call (two turns whose embeddings are almost identical); that is all.
- **Anti-replay and anti-clone.** A voice made by a cloning model from a recording of the person can pass: the calibration
  below shows two clones of one voice scoring as the same voice. Speech synthesis in the family's own voices (`../tts`) is
  the same technology.
- **Identity.** It is a second factor of convenience for sources a household wants kept from a text message that anyone
  with access to the account could send; it is not authentication for anything that must resist an attacker.

## The model and its licence

Default: WeSpeaker ResNet34 trained on VoxCeleb (`Wespeaker/wespeaker-voxceleb-resnet34`, file `voxceleb_resnet34.onnx`,
about 26 MB, 256 numbers per embedding), the best ratio of accuracy and weight among the permissively licensed speaker models
for CPU (about 0.9 % equal error rate on VoxCeleb1-O in the reports of the project).

The licence of the weights is **not settled by the sources**, and nothing here is legal advice:

- The model card on Hugging Face states Apache-2.0.
- The documentation of the WeSpeaker project says that the pretrained models trained on VoxCeleb follow the licence of
  that data set (CC BY 4.0 for its annotations; the audio itself comes from videos whose rights the data set does not
  grant), not the Apache-2.0 of the code.

For a household that runs it on its own machines this is no practical obstacle, but it is not a clean basis for
distributing a product with these weights. The engine is pluggable on purpose: the service loads whatever ONNX model
`container/models.list` names with the same interface (input `[batch, frames, 80]` log mel features of 16 kHz audio, output
`[batch, dimension]`); the SpeechBrain ECAPA-TDNN model (`speechbrain/spkrec-ecapa-voxceleb`, same training data, Apache-2.0 on
its card) would be the fallback and is not shipped here because it needs an ONNX export that this repository does not verify.
The hub talks to the service, not to a model, so swapping the model changes nothing in the hub apart from enrolling again.

## Calibration

`test/calibrate.sh` has every voice of `../tts` speak three sentences, embeds them and compares the scores; it needs the TTS
and this service up and changes nothing in the cluster. Result of a run (WeSpeaker ResNet34 on the CPU, the voices Cillian,
Imogen and two voices of the Jarvis recordings, 5 s of speech per sentence):

| pair | mean cosine |
|---|---|
| same voice, other sentence | 0.79 (lowest 0.74) |
| two different voices (Cillian, Imogen, Jarvis) | 0.09 to 0.25 |
| the two Jarvis voices (clones of one voice made from different recordings) | 0.79 |

The thresholds of the verifier (accept 0.60, continue 0.45, reject 0.30) sit between those groups. The two clones of one
voice score like the same person: that is the clone limit above, measured, and it is recorded here and not asserted. Other
readings:

- The same recording as OGG/Opus scored about 0.92 against its WAV: the codec of voice messages costs some score; accept
  is chosen with that margin.
- Speech from a speech synthesizer is more consistent than a person; people vary more from sentence to sentence, from a
  cold, and from the distance to the microphone. Calibrate on real enrolment: `voice-score` shows the scores of recordings
  of real people against their voiceprint.
- The espeak formant voices used to test the pipeline offline are not people and not a calibration (their cross scores
  reach 0.64).
