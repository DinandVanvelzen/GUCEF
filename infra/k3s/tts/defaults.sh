#!/bin/bash
# The settings of the voice service with their defaults: reads config.env next to this file, then fills in what is not
# set. Sourced by setup.sh, voices.sh and ../voice/local.sh. Everything downloaded is pinned.

TTS_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
if [ -f "${TTS_DIR}/config.env" ]; then
    set -a
    source <(sed 's/\r//' "${TTS_DIR}/config.env")
    set +a
fi
# the engines that are set up: zonos (clones voices from recordings, wants a GPU), piper (trained voices, runs on the CPU).
# zonos-as-teacher in place of zonos adds ZONOS3's full size audio decoder, for making training data (train.sh)
TTS_ENGINES="${TTS_ENGINES:-zonos,piper}"
TTS_ENGINES="$(echo "${TTS_ENGINES}" | tr ',' ' ' | tr '[:upper:]' '[:lower:]' | xargs)"
tts_has_engine() {
    case " ${TTS_ENGINES} " in
        *" $1 "*) return 0 ;;
        *" zonos-as-teacher "*) [ "$1" = "zonos" ] ;;
        *) return 1 ;;
    esac
}
TTS_TEACHER=false
case " ${TTS_ENGINES} " in *" zonos-as-teacher "*) TTS_TEACHER=true ;; esac
# Prints why TTS_ENGINES is not usable, or nothing
tts_engines_problem() {
    local engine
    for engine in ${TTS_ENGINES}; do
        case "${engine}" in zonos|zonos-as-teacher|piper) ;; *) echo "TTS_ENGINES names '${engine}'; the engines are zonos, zonos-as-teacher and piper." ;; esac
    done
    [ -n "${TTS_ENGINES}" ] || echo "TTS_ENGINES names no engine."
}
TTS_GPU="${TTS_GPU:-auto}"
TTS_MIN_VRAM_MIB="${TTS_MIN_VRAM_MIB:-4000}"
TTS_NODE="${TTS_NODE:-}"
TTS_RECORDINGS_DIR="${TTS_RECORDINGS_DIR:-${HOME}/.local/share/gucef/voices}"
TTS_RECORDINGS_DIR="${TTS_RECORDINGS_DIR/#\~/${HOME}}"
TTS_REFERENCE_SECONDS="${TTS_REFERENCE_SECONDS:-30}"
# two requests at a time: each more takes video memory
TTS_EXTRA_ARGS="${TTS_EXTRA_ARGS---batch 2}"
TTS_PVC_SIZE="${TTS_PVC_SIZE:-20Gi}"
TTS_STORAGE_CLASS="${TTS_STORAGE_CLASS:-}"
TTS_MEMORY_LIMIT="${TTS_MEMORY_LIMIT:-16Gi}"
TTS_ZONOS_REPO="${TTS_ZONOS_REPO:-https://github.com/Zyphra/ZONOS3-Mini}"
TTS_ZONOS_REF="${TTS_ZONOS_REF:-a50e14117d99181ba7f28047b451ba03ba1a09a9}"
TTS_MODEL_REPO="${TTS_MODEL_REPO:-Zyphra/ZONOS3-Mini}"
TTS_MODEL_REVISION="${TTS_MODEL_REVISION:-2921b8821772b0bd10a04456863d21abf9d2f283}"
TTS_RUST_URL="${TTS_RUST_URL:-https://static.rust-lang.org/dist/2026-11-27/rust-1.100.1-x86_64-unknown-linux-gnu.tar.xz}"
TTS_RUST_SHA256="${TTS_RUST_SHA256:-cf0d1dc00dbccc0bc63ec0bdb3da8bafe3e969cb3fbfa36dc5e6205467a50fea}"
# CUDA 12.8 runs with the oldest driver ../nvidia accepts (570)
TTS_IMAGE_BUILD="${TTS_IMAGE_BUILD:-nvidia/cuda:12.8.1-devel-ubuntu24.04@sha256:520292dbb4f755fd360766059e62956e9379485d9e073bbd2f6e3c20c270ed66}"
TTS_IMAGE_GATEWAY="${TTS_IMAGE_GATEWAY:-python@sha256:5b5fe805d367f8f5a359ded6ab2652b7f9a206453ee6ee789c0045ba6ec15016}"
TTS_IMAGE_RUN="${TTS_IMAGE_RUN:-ubuntu:24.04@sha256:261d8cb462e9e7dba34577fd5e443220b1d9cc650157958bbab4523a5c5124e2}"

# the compute capability the GPU code is built for, from a capability such as 8.6; several when it is not known
tts_cuda_arch() {
    if [[ "$1" =~ ^([0-9]+)\.([0-9]+)$ ]]; then
        echo "${BASH_REMATCH[1]}${BASH_REMATCH[2]}"
    else
        echo "75;80;86;89;90"
    fi
}
