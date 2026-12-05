# Text to speech with voice cloning

[ZONOS3-Mini](https://github.com/Zyphra/ZONOS3-Mini) (Zyphra): its C++/ggml server, 43 languages including English and
Dutch, cloning from one recording, streamed audio. Code MIT, weights
[Apache-2.0](https://huggingface.co/Zyphra/ZONOS3-Mini).

- Namespace `tts`, Deployment and Service `tts`. In-cluster address `http://tts.tts.svc.cluster.local:8000`, not
  reachable from the LAN.
- `POST /v1/audio/speech` (OpenAI style): `{"model": "zonos3", "input": "...", "voice": "<id>", "language": "nl",
  "response_format": "pcm"}` streams 32 bit float mono PCM at 44.1 kHz as it is made; `"wav"` gives a whole 16 bit file.
  `voice` is an id of `GET /v2/speakers`, whose `label` is the name of the voice. `language` (`en_us`, `en_gb`, `nl`, ...)
  says how numbers and dates are read.
- No image of its own and no registry: init containers build the server from a pinned commit (a few minutes, once),
  download the pinned model files with checksums (about 7 GB) and learn the voices, all on the volume `tts-data-pvc`.
- Runs on the media GPU of the node (`TTS_GPU=auto`, `../nvidia/README.md`), shared with speech to text; on the CPU
  without one. It takes about 2.3 GB of video memory. On an RTX 3080 Ti the first audio of a sentence leaves after
  about 0.05 s and speech is made more than ten times faster than it plays.
- x86-64 only.

## Setup

`./setup.sh` (idempotent; optional settings: `cp config.env.example config.env`). Part of `../setup.sh` with
`VOICE=enabled`. `./uninstall.sh` keeps the volume, `--wipe-data` removes it.

## Voices

Built in (from the project): Cillian, Imogen, Jett, Morgana, Rupert, Sakura, Savannah, Thaddeus, Willow, Wyatt.

### Cloning a voice

Record, then one command:

```bash
./voices.sh add /path/to/recording.m4a family --default
```

| | |
|---|---|
| length | 10 to 30 seconds of speech (silence in front is cut off, only the first 30 s are used: `TTS_REFERENCE_SECONDS`, at most 60) |
| content | one person, talking naturally in full sentences, in the language the voice mostly speaks |
| quality | quiet room without echo, 20 to 40 cm from the microphone, no music, TV or second voice; not clipped |
| format | wav (best: 16 bit, 24 kHz or more, mono), mp3, m4a, ogg, opus, flac, webm, aac, mp4 |
| where | `~/.local/share/gucef/voices/<name>.<extension>` (`TTS_RECORDINGS_DIR`): private, outside the repository |

`add` copies the file there, mirrors that directory to the service and restarts it; the first start with a new
recording encodes it on the CPU. `--default` makes the voice assistant (`../voice`) speak with it. The directory can
also be filled by hand, followed by `./voices.sh sync`; `./voices.sh remove family` forgets a voice, `list` shows them.

A voice is cloned from the codes of the recording itself (raw reference); the voice embedding is stored too
(`"speaker_mode": "embedding"` in a request, or in `VOICE_TTS_EXTRA` of `../voice`, uses it; worth a try when a voice
mispronounces a language its recording is not in). Learning a voice takes one to a few minutes on the CPU and about
8 GB of main memory; the line "failed to initialize CUDA" in its log is expected, no GPU is used.

Only clone the voice of somebody who agreed to it. The recording and what is made from it stay on your machines.

## Files

| file | what |
|---|---|
| `defaults.sh` | settings with their defaults, all downloads pinned |
| `container/build.sh`, `models.sh`, `voices.sh`, `serve.sh` | the steps, the same in the cluster and in `../voice/local.sh` |
| `container/models.list` | model files with checksums |
| `voices.sh` | the voices, from your side |

## A voice from a data set of clips

`./voices.sh add FOLDER NAME` (or an archive) joins the first `TTS_REFERENCE_SECONDS` seconds of short WAV clips into
the recording of the voice, for data sets made for training a speech model.

## Trained Piper voices

`./voices.sh add voice.onnx NAME` (with `voice.onnx.json` beside it, or a folder that holds both) serves a voice that
was trained with [Piper](https://github.com/OHF-voice/piper1-gpl) (GPL-3.0, installed on the node, not part of this
repository). The `gateway` container of the pod answers for it on the CPU, in the language of the model; other
languages are spoken by a voice of the server. Clients need no change. Training clips that come with a model are not
used with it: added by themselves under another name they make a cloned voice.

## Training a Piper voice

`./train.sh auto NAME --voice VOICE` does the steps below one after the other in the background (`auto NAME log`,
`auto NAME stop`); the same command goes on after an interruption.

`train.sh` fine-tunes a Piper voice on an NVIDIA GPU of this machine, in docker, in the background, and exports it for
`voices.sh add`. It needs docker with the NVIDIA container toolkit, a driver of version 570 or newer, `python3`, about
6.5 GB of free video memory and 25 GB of disk.

```bash
./train.sh generate NAME --voice "TEACHER VOICE" --extra my-lines.txt   # optional: a large data set, see below
./train.sh prepare NAME                                      # or: prepare NAME FOLDER|ARCHIVE... for your own clips
./train.sh start NAME                                        # again after stop, a crash or a reboot: goes on
./train.sh status NAME                                       # epoch, ETA, checkpoints
./train.sh stop NAME
./train.sh export NAME                                       # or: export NAME best | NAME <epochs>
./voices.sh add ~/.local/share/gucef/piper-train/NAME/export/epoch-<N>/NAME.onnx NAME
```

NAME holds letters, digits and `-`. Everything is kept in `PIPER_TRAIN_DIR` (`~/.local/share/gucef/piper-train`),
outside the repository. Fixed sentences (`training/sample_sentences.txt`, `PIPER_TRAIN_SENTENCES`) are spoken into
`NAME/samples/epoch-<N>/` during training (`epoch-00000` is the base voice); listen to them and export the checkpoint
you like best. Only clone or train the voice of somebody who agreed to it.

### What decides the quality

- **The amount and variety of speech.** A few hundred short sentences (a quarter of an hour) leave many sound
  combinations and sentence melodies unheard: expect artifacts and odd phrasing in sentences unlike the clips. Hours of
  varied sentences do far better.
- **The right language variety.** The espeak-ng voice of the base (`en-gb-x-rp` for British English) turns the text into
  sounds. Training and speaking a British speaker as `en-us` teaches wrong ones.
- **The model.** Piper (VITS) is small and speaks at 22.05 kHz on the CPU. A voice trained from the clips of a larger
  model can come close to it on plain sentences; it does not reach its expressiveness, its 44.1 kHz or its other
  languages, and it learns the teacher's flaws too. Judge by listening.

### A data set from a voice of the service

`generate` has a voice of the running voice service (a clone, such as one made with `voices.sh add`) speak phonetically
diverse sentences of [Mozilla Common Voice](https://github.com/common-voice/common-voice) (Sentence Collector, CC0), or
those of `--sentences FILE`. The speech to text service (`../stt`) has to hear the same words
(`PIPER_TRAIN_MAX_WER`), and clips that clip, hold long silences or are oddly fast or slow are dropped. One request at a
time with a pause after each (`PIPER_TRAIN_PAUSE_SECONDS`); `generate NAME pause|continue|stop`; running the same command
again goes on, also with more `--hours`. A restarting service is waited for. Both services are reached with
`kubectl port-forward`, or set `PIPER_TRAIN_TTS_URL` and `PIPER_TRAIN_STT_URL`.

Your own sentences (`--extra FILE`, may be repeated, or `PIPER_TRAIN_EXTRA_SENTENCES`): one per line, `#` comments,
such as lines in character, names and the words of your field. They are spoken first and come on top of `--hours`; a
later run without `--extra` keeps them, and new ones can be added at any time before `prepare`. Names are often
written differently by speech recognition, so a quarter of their words may differ (`PIPER_TRAIN_EXTRA_MAX_WER`): what
is dropped is listed at the end, and listening to the clips of unusual names is worth it. Keep such a file outside the
repository, or name it `training/<name>.local.txt` (ignored by git).

How much: the default of 5 hours is more than twenty times a data set of a few hundred short clips. Measured on an
RTX 3080 Ti beside the services (pause included), 2.1 seconds of kept speech were made each second, with 8 of 100
general sentences dropped:

| general speech | generating | training (medium, estimated) |
|---|---|---|
| 3 hours | 1.5 hours | about 2 days |
| 5 hours (default) | 2.5 hours | about 3 days |
| 10 hours | 5 hours | 4 to 6 days |

piper1-gpl reports good fine-tunes from 1 to 4 hours of speech; beyond that the training time grows faster than what is
gained by it, as far as can be told without listening.

### Choices

| | |
|---|---|
| trainer | [piper1-gpl](https://github.com/OHF-voice/piper1-gpl) at a pinned commit ([TRAINING.md](https://github.com/OHF-voice/piper1-gpl/blob/main/docs/TRAINING.md)), built into an image from a pinned Python image and packages pinned by hash |
| base voice | `northern` (default): the British male `en_GB northern_english_male` medium of [rhasspy/piper-checkpoints](https://huggingface.co/datasets/rhasspy/piper-checkpoints), recordings CC-BY-SA 4.0. Its northern accent gives way to that of the data. `alan` is a southern British male, whose recordings are not licensed for commercial use. Others: `training/bases.list` (`--base`) |
| quality | medium, 22.05 kHz. `high` (bases `cori-high`, `lessac-high`, both female; no British male one) has a larger decoder that speaks about three times slower and does not make up for missing data |
| run | the base's weights with a fresh schedule, the spectral discriminator (`use_mrd`) against artifacts, the learning rate annealed over the run |
| epochs | 2000 below two hours of speech; for hours of it about 100 passes of the decoder over the audio, at least 600 (`--epochs`; `prepare` records it) |
| stop | at that number of epochs; no early stopping, since the losses do not tell how a voice sounds. Every tenth of the run a checkpoint is kept, and the one with the lowest `val_mel` |
| precision, batch | `bf16-mixed` where the GPU does it; the batch from the free video memory, smaller when it runs out |
| quality score | the MOS predictor of the trainer is off: it would fetch and run code from the internet |

Training more than the planned epochs (`start NAME --epochs N`) spreads the annealing over the new length.

### The GPU

Where k3s runs, the GPU is chosen as for the media workloads (`../nvidia/media_gpu.sh`), never one the LLM server names;
without a cluster the one with the most free video memory. Training takes the free video memory except
`PIPER_TRAIN_RESERVE_MIB`, and does not start while a speech service is starting: the services share that GPU and have to
be loaded first. The voice service takes more video memory while it is used (from about 2 to 3.6 GB while generating),
which the reserve covers; generate first, then train.

### Time and memory

Measured with medium quality on an RTX 3080 Ti beside the speech services (3 to 4 GB used), `bf16-mixed`:

| | |
|---|---|
| video memory | about 4.5 GB at batch 8, 5.5 GB at 12, 6.4 GB at 16 (clips of 3 s; longer clips take more) |
| 13 minutes of speech (300 clips), batch 12 to 16 | 11 to 18 s per epoch: 2000 epochs in 6 to 10 hours |
| 5 hours of speech, batch 8 to 16 | estimated about 5 minutes per epoch: 800 epochs in about 3 days |
| high quality | about 15 % more memory and time per step |
| speaking on the CPU (piper-tts 1.8.0, i9-10940X) | medium about 55 times faster than it plays, high 16 times; held to 4 logical CPUs: 5 and 1.8 times |
| disk | about 8 GB for a 5 hour data set with its cache, about 12 GB of checkpoints (medium) |

### Files and safety

`training/` holds the image, the settings (`defaults.sh`, `config.env`) and the steps; `test/train_test.sh` tests what
needs no GPU. A checkpoint is a Python pickle, which can run code when loaded: only the base voices of
`training/bases.list`, checked against their SHA-256, and the checkpoints of the run itself are loaded, in a container
without network.

### ZONOS3-Mini voices

The ZONOS3-Mini [repository](https://github.com/Zyphra/ZONOS3-Mini) and
[model card](https://huggingface.co/Zyphra/ZONOS3-Mini) hold inference runtimes and weights, and no code or recipe to
fine-tune the model or adapt it to a speaker; its servers load accent adapters made with Zyphra's own training code. A
clone is improved by what it is conditioned on: a longer reference (`TTS_REFERENCE_SECONDS`, up to 60) of well chosen
clips; a speaker embedding, for instance the average of those of many clips (request field
`speaker_embedding_base64`); speaker guidance (`speaker_cfg_scale`); and the full-size decoder `gguf/zac.gguf` of the
model repository in place of the pruned one this service downloads.

Original recordings of the voice, when you have them (a folder or archive with a `metadata.csv`), go in with
`--originals`. They are repeated until they make up about a quarter of the training (`--originals-share`), next to the
much larger generated set.

Your own lines (`--extra`) are spoken with a random seed each. For a line whose emphasis you chose by ear among several
takes, write `sentence|seed=42` with the seed of that take.

## Engines

`TTS_ENGINES` (config.env) lists what is set up: `zonos`, `piper`, or both (the default). Leaving an engine out and
running `setup.sh` again stops running it and keeps its downloads, builds and voices.

`zonos-as-teacher` in place of `zonos` loads ZONOS3's full size audio decoder as well. Requests get the small one unless
they ask for `"decoder": "full_mr"`, as `train.sh` does when it makes training data. Set it before a training run, and
`train.sh auto`
sets the service up without it before training (`setup.sh --without-teacher`); `setup.sh` brings it back.
