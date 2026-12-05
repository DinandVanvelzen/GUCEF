# Speech to text

[Speaches](https://github.com/speaches-ai/speaches) (`ghcr.io/speaches-ai/speaches:0.8.3-cpu`, pinned by digest):
faster-whisper behind the OpenAI transcription API. The chat bots (`gucefChatHub`) use it to understand voice messages.

- Namespace `stt`, Deployment and Service `speaches`. In-cluster address: `http://speaches.stt.svc.cluster.local:8000/v1`.
  Not reachable from the LAN.
- `POST /v1/audio/transcriptions` (multipart, field `file`, `model`, optional `language`) gives `{"text": "..."}`. Ogg/Opus
  voice messages of Element, MP3, M4A, WAV and FLAC work as they are.
- Runs on the media GPU of the node when there is one (`STT_DEVICE=auto`, default): a GPU that no other workload names
  for itself, such as the display GPU next to the compute GPUs of the LLM server (`../nvidia`, "Media GPU"). It runs
  `large-v3-turbo` there (`int8_float16`) and shares the card with the voice service (`../tts`). Without such a GPU it
  runs on the CPU with `Systran/faster-whisper-small`, which transcribes a voice message of ten seconds in a few seconds.
- The model is kept on the volume `speaches-models-pvc` (`STT_PVC_SIZE`, default 10Gi); `./setup.sh` downloads and loads
  it right away. It stays in memory (`STT_MODEL_TTL=-1`).

## Setup

Part of the main k3s setup (`../setup.sh`, `STT=auto`: installed when `MATRIX=enabled` or `VOICE=enabled`; `STT=enabled` or `none` decides
otherwise). On its own: `cp config.env.example config.env` (optional), `./setup.sh`. Idempotent.

The language of the family (`STT_LANGUAGE=nl`) makes recognition more accurate and faster than detecting it for every
recording; a larger model (`STT_MODEL=Systran/faster-whisper-medium`) understands more and is several times slower.

`./uninstall.sh` removes the service and keeps the models; `--wipe-data` removes them too.
