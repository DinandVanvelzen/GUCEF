#!/bin/bash
# ---------------------------------------------------------------------------
# Makes the image of the Jenkins server and brings it to k3s: to the image registry of the cluster (../registry) when it is
# installed, else into the containerd of k3s on this machine, pinned. Prints the image reference on the last line.
#
# Usage: create_jenkins_server_image.sh [--build]
#   --build  build it also when the registry has the image, and make it 'latest'
# ---------------------------------------------------------------------------
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/../common/image-import.sh"
IMAGE="vanvelzen/jenkins-server-base:latest"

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

if ! ${BUILD} && registry_images jenkins-server-base; then
    echo "The image registry has the image (--build builds it again)"
    echo "${IMAGE_REFS}"
    exit 0
fi
# --pull refreshes the base image: plugins resolve to their latest releases, which require a recent Jenkins core
docker build --pull -f "${SCRIPT_DIR}/jenkins_server_build_image.dockerfile" -t "${IMAGE}" "${SCRIPT_DIR}" || fail "docker build failed."
docker run --rm --entrypoint java "${IMAGE}" -jar /usr/share/jenkins/jenkins.war --version || fail "The image does not run."
# the tag is the same for every build, so an import never relies on k3s having it
image_deliver "${IMAGE}" true
echo "${IMAGE_REF}"
