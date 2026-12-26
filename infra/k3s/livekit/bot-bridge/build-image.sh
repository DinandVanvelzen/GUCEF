#!/bin/bash
# ---------------------------------------------------------------------------
# Makes the image gucef-lk-bridge:<version> of the call bridge. With the image registry of the cluster (../../registry) its
# image is taken when it has one, else the image is built and pushed to it; without the registry it is imported into the
# containerd of k3s on this machine. Idempotent: the version is a hash of the files, so unchanged files give the same image,
# which is not built again. Prints the image reference on the last line.
#
# Usage: build-image.sh [--build] [--force-import]
#   --build         build this checkout also when the registry has the image, and make it 'latest'
#   --force-import  without a registry: import the image into k3s also when k3s has it
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/../../common/image-import.sh"
source "${SCRIPT_DIR}/../../common/build-cache.sh"
CACHE_DIR="${BUILD_CACHE_ROOT}/gucef-lk-bridge"
FORCE_IMPORT=false
BUILD=false
for arg in "$@"; do
    case "${arg}" in
        --build) BUILD=true ;;
        --force-import) FORCE_IMPORT=true ;;
        *) echo "Usage: $0 [--build] [--force-import]" >&2; exit 1 ;;
    esac
done

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

if ! ${BUILD} && registry_images gucef-lk-bridge; then
    echo "The image registry has the image (--build builds this checkout instead)"
    echo "${IMAGE_REFS}"
    exit 0
fi
command -v docker >/dev/null 2>&1 || fail "docker is not installed." "It builds the image of the bridge."
docker info >/dev/null 2>&1 || fail "docker does not answer." "Is your user in the docker group? sudo usermod -aG docker \$USER, then log in again."
registry_installed || command -v k3s >/dev/null 2>&1 || fail "k3s is not installed on this machine." "Run this on the node the bridge runs on (LIVEKIT_BRIDGE_NODE)."
mkdir -p "${CACHE_DIR}"

VERSION="$( (cd "${SCRIPT_DIR}" && find Dockerfile requirements.txt lk_bridge -type f ! -path '*__pycache__*' -print0 | sort -z | xargs -0 sha256sum) | sha256sum | cut -c1-12)"
IMAGE="gucef-lk-bridge:${VERSION}"
if ! docker image inspect "${IMAGE}" >/dev/null 2>&1; then
    echo "Building image ${IMAGE}"
    docker build -q -t "${IMAGE}" "${SCRIPT_DIR}" >/dev/null || fail "docker build failed."
fi

image_deliver "${IMAGE}" "${FORCE_IMPORT}"
echo "${IMAGE_REF}"
