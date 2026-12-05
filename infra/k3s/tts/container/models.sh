#!/bin/bash
# ---------------------------------------------------------------------------
# Downloads the model files of models.list (next to this script) at a pinned revision into ${DATA}/models and checks
# their SHA-256. Files that are there with the right size are kept.
#
# Environment: MODEL_REPO (Hugging Face repository), MODEL_REVISION, DATA (default /data)
# ---------------------------------------------------------------------------
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
DATA="${DATA:-/data}"
# the files wanted: those of models.list, and for zonos-as-teacher (TTS_TEACHER) its own
wanted() {
    cat "${SCRIPT_DIR}/models.list"
    [ "${TTS_TEACHER:-false}" != "true" ] || cat "${SCRIPT_DIR}/models-teacher.list"
}
: "${MODEL_REPO:?}" "${MODEL_REVISION:?}"

# enough room for what is missing, before hours are spent on it
missing=0
while read -r directory file sha256 bytes; do
    case "${directory}" in ''|'#'*) continue ;; esac
    target="${DATA}/models/${directory}/$(basename "${file}")"
    [ -f "${target}" ] && [ "$(stat -c %s "${target}")" = "${bytes}" ] && continue
    have=0
    [ -f "${target}.partial" ] && have="$(stat -c %s "${target}.partial")"
    missing=$(( missing + bytes - have ))
done < <(wanted)
mkdir -p "${DATA}"
free=$(( $(df -Pk "${DATA}" | awk 'NR == 2 { print $4 }') * 1024 ))
if [ "${missing}" -gt 0 ] && [ "${free}" -lt $(( missing + 1073741824 )) ]; then
    echo "ERROR: the models need $(( missing / 1048576 + 1024 )) MiB of free space on the data volume, $(( free / 1048576 )) MiB are free." >&2
    exit 1
fi

if [ "${missing}" -gt 0 ] && ! command -v curl >/dev/null 2>&1; then
    export DEBIAN_FRONTEND=noninteractive
    apt-get update -qq && apt-get install -y -qq --no-install-recommends curl ca-certificates >/dev/null
fi

while read -r directory file sha256 bytes; do
    case "${directory}" in ''|'#'*) continue ;; esac
    target="${DATA}/models/${directory}/$(basename "${file}")"
    if [ -f "${target}" ] && [ "$(stat -c %s "${target}")" = "${bytes}" ]; then
        continue
    fi
    mkdir -p "$(dirname "${target}")"
    echo "Downloading $(basename "${file}") ($(( bytes / 1048576 )) MiB)..."
    sh "${SCRIPT_DIR}/fetch.sh" "${MODEL_HOST:-https://huggingface.co}/${MODEL_REPO}/resolve/${MODEL_REVISION}/${file}" \
        "${sha256}" "${target}"
done < <(wanted)
echo "Models are complete."
