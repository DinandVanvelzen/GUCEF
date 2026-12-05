# Voice assistant

Talk to the local language model in a browser and get a spoken answer, in a built in or a cloned voice. Speak
naturally, in English or Dutch; talking while it answers interrupts it.

```
 browser                                                     server
 microphone -> Silero VAD -> Smart Turn --- audio of a turn -> speech to text   (../stt, Whisper)
                  |                    <--- text -------------
                  |                    --- conversation ----> language model    (../llm)
                  |                    <--- answer, streamed -
                  |  sentence by sentence -------------------> voice             (../tts, ZONOS3-Mini)
 speaker    <- playback <-------------- audio, streamed ------
```

## Setup

| | command |
|---|---|
| in the cluster | `../setup.sh` with `VOICE=enabled` in `../config.env`, or `./setup.sh` (sets up `../stt` and `../tts` too) |
| without a cluster deployment, in docker on this machine | `./local.sh` (then http://localhost:38700), `./local.sh down` |
| another voice | `../tts/voices.sh add recording.wav family --default` (format and length: `../tts/README.md`) |
| remove | `./uninstall.sh` (`--all`: also the voice service) |

Settings are optional: `cp config.env.example config.env`.

Needs: for `setup.sh` the cluster of `../setup.sh` with `../llm`, and `openssl` and `curl`; for `local.sh` docker, `curl`,
a language model (the cluster's, or `VOICE_LLM_URL`) and, to use a GPU, the NVIDIA driver and container toolkit
(`../nvidia/setup-host.sh`). Both are x86-64 only and need about 25 GB of disk (images, models, build) and, to learn a
voice, about 8 GB of free main memory. The first start downloads and builds everything; it can be interrupted and run
again.

Measured from the end of speech to the first audio, with a 125B model on its own GPUs: 1.3 to 1.5 s with the media
services on an RTX 3080 Ti (together about 3.7 GB of its memory), about 4 s with them on 28 processor cores. A turn the
turn detector does not judge finished waits for the 1.8 s of silence.

The media GPU is chosen automatically (`../nvidia/README.md`): a GPU the LLM server does not use. Without one both
services run on the CPU; speech recognition stays usable there, the voice is slower than speech on most processors.
Non NVIDIA GPUs are not used.

## The microphone and https

A browser gives the microphone only to pages on `localhost` or `https`.

| from | how |
|---|---|
| the machine with cluster access | `kubectl -n voice port-forward deploy/voice 38700:8080`, open http://localhost:38700 |
| phone, tablet, other computer | `https://<node>:30790`, user `voice`, password: `kubectl -n voice get secret voice-password -o jsonpath='{.data.password}' \| base64 -d` |
| the docker setup from another computer | `ssh -L 38700:localhost:38700 <this machine>`, open http://localhost:38700 there (it listens on this machine only) |

The certificate of the https port is made by `setup.sh` and signed by itself: the browser warns once and asks whether
to continue. For a certificate that devices trust, put it in a TLS secret in namespace `voice` and name it in
`VOICE_TLS_SECRET`, and add the names devices use to `VOICE_HOSTNAMES` for the one made here.

The page can reach exactly: the model list and chat of the language model, transcription, the voice list and speech.
The key of the language model stays in the web server.

## Using it

- **Start** asks for the microphone. Speak; a short pause ends your turn when it sounds finished, a pause in the middle
  of a sentence does not (a pause of 1.8 s always ends it).
- Speaking while it answers stops the answer; so do **Interrupt** and Escape. What was not heard of the answer is
  forgotten.
- Echo cancellation is the browser's. With open loudspeakers it may still hear itself and interrupt; headphones, or
  raising `bargeThreshold` in `VOICE_LISTENER`, help.
- The language of each turn is detected among `VOICE_LANGUAGES`; the selector fixes it.
- The line under the text box shows the time from the end of your speech to the first audio.
- The language model serves one request at a time: while it works for something else, the answer waits.
- The conversation lives in the page; reloading starts a new one.

## Why this design

- **No server of its own.** The page orchestrates the turn; behind it are three services with HTTP APIs and nginx.
  A GUCEF C++ server in between would add a hop and need WebRTC or WebSocket audio transport, while the browser already
  has capture, echo cancellation and playback. The page's logic is plain JavaScript modules without a build step or
  packages. A device without a browser (a wake word satellite) needs a server side loop, which `gucefChatHub`
  (`CUtteranceCollector`, speech to text and model clients) is the place for.
- **Frameworks** (Pipecat, LiveKit Agents) bring a Python or Go runtime, a media transport and their own pipeline
  model for what is a few hundred lines here. The LiveKit turn detector's licence ties it to LiveKit Agents.
- **Speech to speech models** would replace `web/services.js` and the turn taking; none that fits a 12 GB card next to
  this also speaks Dutch.

## Components and licences

| component | what | licence |
|---|---|---|
| [ZONOS3-Mini](https://huggingface.co/Zyphra/ZONOS3-Mini) | voice, cloning | code MIT, weights Apache-2.0 |
| [Speaches](https://github.com/speaches-ai/speaches) with [Whisper large-v3-turbo](https://huggingface.co/deepdml/faster-whisper-large-v3-turbo-ct2) | speech to text | MIT, MIT |
| [Silero VAD](https://github.com/snakers4/silero-vad) v6.3 | speech detection, in the browser | MIT |
| [Smart Turn](https://github.com/pipecat-ai/smart-turn) v3.2 | turn detection, in the browser | BSD-2-Clause |
| [onnxruntime-web](https://github.com/microsoft/onnxruntime) 1.31.1 | runs the two | MIT |
| nginx | web server | BSD-2-Clause |

The CUDA images are under NVIDIA's container licence. Everything downloaded is pinned by digest or SHA-256
(`../tts/defaults.sh`, `../tts/container/models.list`, `container/vendor.list`).

## Files and tests

| file | what |
|---|---|
| `web/` | the page: `listener.js` (turn taking), `conversation.js`, `services.js` (the three APIs), `models.js`, `speech-features.js`, `text.js` |
| `setup.sh`, `deployment.yaml.tmpl`, `nginx.conf.tmpl`, `lib.sh` | the cluster deployment |
| `local.sh` | the same in docker |
| `test/logic_test.mjs` | turn taking, sentence cutting, interruption: `node test/logic_test.mjs`, no services |
| `test/setup_sim_test.sh` | the setup scripts against made up clusters with several, one, a small and no GPU |
| `test/run_e2e.sh` | a headless Chromium talks to the assistant of `local.sh` with synthetic speech |
| `../nvidia/media_gpu_test.sh`, `../tts/test/fetch_test.sh` | the GPU choice, the resumable downloads |
