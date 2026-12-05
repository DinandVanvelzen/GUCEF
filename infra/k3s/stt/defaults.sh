#!/bin/bash
# The settings of the speech to text service with their defaults: reads config.env next to this file, then fills in
# what is not set. Sourced by setup.sh and ../voice/local.sh.

STT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
if [ -f "${STT_DIR}/config.env" ]; then
    set -a
    source <(sed 's/\r//' "${STT_DIR}/config.env")
    set +a
fi
STT_MODEL="${STT_MODEL:-}"
STT_LANGUAGE="${STT_LANGUAGE:-}"
STT_DEVICE="${STT_DEVICE:-auto}"
STT_GPU="${STT_GPU:-auto}"
STT_MIN_VRAM_MIB="${STT_MIN_VRAM_MIB:-4000}"
STT_COMPUTE_TYPE="${STT_COMPUTE_TYPE:-int8_float16}"
STT_MODEL_TTL="${STT_MODEL_TTL:--1}"
STT_NODE="${STT_NODE:-}"
STT_PVC_SIZE="${STT_PVC_SIZE:-10Gi}"
STT_STORAGE_CLASS="${STT_STORAGE_CLASS:-}"
STT_MEMORY_LIMIT="${STT_MEMORY_LIMIT:-4Gi}"
STT_IMAGE_CPU="${STT_IMAGE_CPU:-ghcr.io/speaches-ai/speaches:0.8.3-cpu@sha256:21e3df06d842fb7802ab470dd77c25f0e8c0d22950e8d8c6ae886e851af53ef8}"
STT_IMAGE_CUDA="${STT_IMAGE_CUDA:-ghcr.io/speaches-ai/speaches:0.8.3-cuda@sha256:9abc6968a883e77ead9286c38a6ccf3139dcad518b783deeebb7be2ced50e972}"

# the model when STT_MODEL is not set, for the device cpu or cuda
stt_default_model() {
    if [ "$1" = "cuda" ]; then
        echo "deepdml/faster-whisper-large-v3-turbo-ct2"
    else
        echo "Systran/faster-whisper-small"
    fi
}
