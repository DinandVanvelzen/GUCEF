#!/bin/bash
# The settings of Piper voice training (../train.sh) with their defaults: reads ../config.env, then fills in what is
# not set. Everything downloaded is pinned.

PIPER_TRAIN_SCRIPTS="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
if [ -f "${PIPER_TRAIN_SCRIPTS}/../config.env" ]; then
    set -a
    # shellcheck source=/dev/null
    source <(sed 's/\r//' "${PIPER_TRAIN_SCRIPTS}/../config.env")
    set +a
fi

# work directory: data sets, checkpoints, samples, downloads. Never inside a git repository.
PIPER_TRAIN_DIR="${PIPER_TRAIN_DIR:-${HOME}/.local/share/gucef/piper-train}"
PIPER_TRAIN_DIR="${PIPER_TRAIN_DIR/#\~/${HOME}}"

# GPU: auto (a GPU the LLM server does not name, see gpu.sh) or a UUID
PIPER_TRAIN_GPU="${PIPER_TRAIN_GPU:-auto}"
# free video memory a GPU needs, and what training leaves free for the speech services that share the GPU
PIPER_TRAIN_MIN_FREE_MIB="${PIPER_TRAIN_MIN_FREE_MIB:-6500}"
PIPER_TRAIN_RESERVE_MIB="${PIPER_TRAIN_RESERVE_MIB:-2000}"

PIPER_TRAIN_BASE="${PIPER_TRAIN_BASE:-northern}"
# empty: from the free video memory / from the data set
PIPER_TRAIN_BATCH="${PIPER_TRAIN_BATCH:-}"
PIPER_TRAIN_EPOCHS="${PIPER_TRAIN_EPOCHS:-}"
# auto: bf16-mixed where the GPU does it, else 32-true
PIPER_TRAIN_PRECISION="${PIPER_TRAIN_PRECISION:-auto}"
PIPER_TRAIN_SAVE_MINUTES="${PIPER_TRAIN_SAVE_MINUTES:-10}"
# empty: a twentieth of the run
PIPER_TRAIN_SAMPLES_EVERY="${PIPER_TRAIN_SAMPLES_EVERY:-}"
# empty: a tenth of the run; each kept checkpoint takes about 1 GB (2 GB for high quality)
PIPER_TRAIN_KEEP_EVERY="${PIPER_TRAIN_KEEP_EVERY:-}"
PIPER_TRAIN_SENTENCES="${PIPER_TRAIN_SENTENCES:-${PIPER_TRAIN_SCRIPTS}/sample_sentences.txt}"

# inference settings written into the exported voice; empty: those of the base voice
PIPER_TRAIN_NOISE_SCALE="${PIPER_TRAIN_NOISE_SCALE:-}"
PIPER_TRAIN_NOISE_W="${PIPER_TRAIN_NOISE_W:-}"
PIPER_TRAIN_LENGTH_SCALE="${PIPER_TRAIN_LENGTH_SCALE:-1.0}"

# data set generation with the running voice service as the teacher
# hours of speech of general sentences; your own sentences (a file, private: keep it outside the repository or name it
# *.local.txt) come on top
PIPER_TRAIN_HOURS="${PIPER_TRAIN_HOURS:-5}"
PIPER_TRAIN_EXTRA_SENTENCES="${PIPER_TRAIN_EXTRA_SENTENCES:-}"
PIPER_TRAIN_EXTRA_MAX_WER="${PIPER_TRAIN_EXTRA_MAX_WER:-0.25}"
PIPER_TRAIN_TTS_URL="${PIPER_TRAIN_TTS_URL:-}"
PIPER_TRAIN_STT_URL="${PIPER_TRAIN_STT_URL:-}"
PIPER_TRAIN_STT_MODEL="${PIPER_TRAIN_STT_MODEL:-deepdml/faster-whisper-large-v3-turbo-ct2}"
PIPER_TRAIN_PAUSE_SECONDS="${PIPER_TRAIN_PAUSE_SECONDS:-0.5}"
PIPER_TRAIN_MAX_WER="${PIPER_TRAIN_MAX_WER:-0}"

# piper1-gpl (GPL-3.0, built into the training image, not part of this repository)
PIPER_TRAIN_REPO="${PIPER_TRAIN_REPO:-https://github.com/OHF-voice/piper1-gpl}"
PIPER_TRAIN_REF="${PIPER_TRAIN_REF:-de58f1d636f8b4f9cc839f67a34e45f45b6e7fa7}"
PIPER_TRAIN_BASE_IMAGE="${PIPER_TRAIN_BASE_IMAGE:-python@sha256:44cf1793efa7c7a476bb0f2cff81443f4a072c90c1cb127e2924933daa3e8c64}"
PIPER_TRAIN_CHECKPOINTS_URL="${PIPER_TRAIN_CHECKPOINTS_URL:-https://huggingface.co/datasets/rhasspy/piper-checkpoints/resolve/d9dcad1bab528e4cb78c823999b7fb4a591ce11e}"
# sentences to generate a data set from: Mozilla Common Voice, Sentence Collector, CC0
PIPER_TRAIN_CORPUS_URL="${PIPER_TRAIN_CORPUS_URL:-https://raw.githubusercontent.com/common-voice/common-voice/54ca0b89dc9fee419a8a40f5fe122bffbee74805/server/data/en/sentence-collector.txt}"
PIPER_TRAIN_CORPUS_SHA256="${PIPER_TRAIN_CORPUS_SHA256:-31ac8e200449ebd7aee4a8c6bd16d4dafd076cf11f7c3efe1035f0283712d136}"

# piper_train_base NAME: sets BASE_PATH, BASE_SHA256, BASE_QUALITY, BASE_ESPEAK, BASE_LANGUAGE, BASE_NOISE_SCALE,
# BASE_NOISE_W from bases.list
piper_train_base() {
    local line
    line="$(awk -v name="$1" '$1 == name' "${PIPER_TRAIN_SCRIPTS}/bases.list")"
    [ -n "${line}" ] || return 1
    read -r _ BASE_QUALITY BASE_ESPEAK BASE_LANGUAGE BASE_NOISE_SCALE BASE_NOISE_W BASE_SHA256 BASE_PATH <<< "${line}"
}

# piper_train_batch FREE_MIB QUALITY: the batch size for that much free video memory (bf16-mixed, measured; see
# ../README.md). With 32-true a batch takes about twice as much; when it does not fit, training goes on smaller.
piper_train_batch() {
    local usable=$(( $1 - PIPER_TRAIN_RESERVE_MIB ))
    local batch=8
    if [ "$2" = "high" ]; then
        [ "${usable}" -ge 6800 ] && batch=12
        [ "${usable}" -ge 8600 ] && batch=16
        [ "${usable}" -ge 12000 ] && batch=24
        [ "${usable}" -ge 16000 ] && batch=32
    else
        [ "${usable}" -ge 5800 ] && batch=12
        [ "${usable}" -ge 7600 ] && batch=16
        [ "${usable}" -ge 10000 ] && batch=24
        [ "${usable}" -ge 13000 ] && batch=32
    fi
    echo "${batch}"
}
