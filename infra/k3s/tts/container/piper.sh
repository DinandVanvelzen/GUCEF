#!/bin/sh
# ---------------------------------------------------------------------------
# Runs the gateway of the voice service (gateway.py) in a Python image: makes
# the environment of the Piper engine (piper.requirements, pinned by hash) once
# in ${PIPER_ENVS} on the data volume, then serves.
# ---------------------------------------------------------------------------
set -e
SCRIPTS="$(dirname "$0")"
ENVS="${PIPER_ENVS:-/data/piper}"
ENV="${ENVS}/$(sha256sum "${SCRIPTS}/piper.requirements" | cut -c1-12)"
if [ ! -f "${ENV}/.ready" ]; then
    echo "Installing the Piper engine into ${ENV}..."
    python3 -m venv --clear "${ENV}"
    "${ENV}/bin/pip" install --no-cache-dir -q --require-hashes -r "${SCRIPTS}/piper.requirements"
    touch "${ENV}/.ready"
fi
[ "$1" = "install" ] && exit 0
exec "${ENV}/bin/python" -u "${SCRIPTS}/gateway.py"
