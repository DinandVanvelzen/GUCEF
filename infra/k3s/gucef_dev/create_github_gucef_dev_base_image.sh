#!/bin/bash
# ---------------------------------------------------------------------------
# Makes the image of the GUCEF codebase development environment and brings it to k3s: to the image registry of the cluster
# (../registry) when it is installed, else into the containerd of k3s on this machine, pinned. Docker keeps it as well: the
# service images are built in it. Prints the image reference on the last line.
#
# Usage: create_github_gucef_dev_base_image.sh [--build]
#   --build  build it also when the registry has the image, and make it 'latest'
# ---------------------------------------------------------------------------
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/../common/image-import.sh"
IMAGE="vanvelzen/github-gucef-dev-base:latest"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}
BUILD=false
case "${1:-}" in
    --build) BUILD=true ;;
    "") ;;
    *) echo "Usage: $0 [--build]" >&2; exit 2 ;;
esac

if ! ${BUILD} && registry_images github-gucef-dev-base; then
    echo "The image registry has the image (--build builds it again)"
    echo "${IMAGE_REFS}"
    exit 0
fi
docker build -f "${SCRIPT_DIR}/github_gucef_dev_base_image.dockerfile" -t "${IMAGE}" "${SCRIPT_DIR}" || fail "docker build failed."
# the tag is the same for every build, so an import never relies on k3s having it
image_deliver "${IMAGE}" true
echo "${IMAGE_REF}"
