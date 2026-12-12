#!/bin/bash
# The settings of the voiceprint service with their defaults: reads config.env next to this file, then fills in what is not
# set. Sourced by setup.sh.

VOICEPRINT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
if [ -f "${VOICEPRINT_DIR}/config.env" ]; then
    set -a
    source <(sed 's/\r//' "${VOICEPRINT_DIR}/config.env")
    set +a
fi
VOICEPRINT_MODEL_ID="${VOICEPRINT_MODEL_ID:-wespeaker-voxceleb-resnet34}"
VOICEPRINT_PORT="${VOICEPRINT_PORT:-38799}"
VOICEPRINT_THREADS="${VOICEPRINT_THREADS:-2}"
VOICEPRINT_NODE="${VOICEPRINT_NODE:-}"
VOICEPRINT_ALLOW_NAMESPACES="${VOICEPRINT_ALLOW_NAMESPACES:-matrix}"
VOICEPRINT_PVC_SIZE="${VOICEPRINT_PVC_SIZE:-3Gi}"
VOICEPRINT_STORAGE_CLASS="${VOICEPRINT_STORAGE_CLASS:-}"
VOICEPRINT_MEMORY_LIMIT="${VOICEPRINT_MEMORY_LIMIT:-1Gi}"
VOICEPRINT_MAX_SECONDS="${VOICEPRINT_MAX_SECONDS:-60}"
VOICEPRINT_IMAGE="${VOICEPRINT_IMAGE:-python:3.12-slim}"
