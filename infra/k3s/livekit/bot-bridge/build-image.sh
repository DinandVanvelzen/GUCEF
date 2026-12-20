#!/bin/bash
# ---------------------------------------------------------------------------
# Makes the image gucef-lk-bridge:<version> of the call bridge and imports it into the containerd of k3s on this machine
# (there is no registry). Idempotent: the version is a hash of the files, so unchanged files give the same image, which is
# not built or imported again. Prints the image name on the last line.
#
# Usage: build-image.sh [--force-import]
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/../../common/image-import.sh"
source "${SCRIPT_DIR}/../../common/build-cache.sh"
CACHE_DIR="${BUILD_CACHE_ROOT}/gucef-lk-bridge"
FORCE_IMPORT=false
[ "$1" = "--force-import" ] && FORCE_IMPORT=true

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

command -v docker >/dev/null 2>&1 || fail "docker is not installed." "It builds the image of the bridge."
docker info >/dev/null 2>&1 || fail "docker does not answer." "Is your user in the docker group? sudo usermod -aG docker \$USER, then log in again."
command -v k3s >/dev/null 2>&1 || fail "k3s is not installed on this machine." "Run this on the node the bridge runs on (LIVEKIT_BRIDGE_NODE)."
mkdir -p "${CACHE_DIR}"

VERSION="$( (cd "${SCRIPT_DIR}" && find Dockerfile requirements.txt lk_bridge -type f ! -path '*__pycache__*' -print0 | sort -z | xargs -0 sha256sum) | sha256sum | cut -c1-12)"
IMAGE="gucef-lk-bridge:${VERSION}"
if ! docker image inspect "${IMAGE}" >/dev/null 2>&1; then
    echo "Building image ${IMAGE}"
    docker build -q -t "${IMAGE}" "${SCRIPT_DIR}" >/dev/null || fail "docker build failed."
fi

k3s_import_image "${IMAGE}" "${FORCE_IMPORT}"
echo "${IMAGE}"
