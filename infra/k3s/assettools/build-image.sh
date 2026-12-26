#!/bin/bash
# ---------------------------------------------------------------------------
# Builds AssetToolsMcp from the checkout this script is in and makes the image
# gucef-asset-tools:<version> for k3s. Idempotent: a re-run builds what changed;
# the version is a hash of the built files, so unchanged files give the same
# image, which is not built or imported again.
#
#   - build: Release, relocatable, in <BUILD_CACHE_DIR>/gucef-asset-tools/build
#   - build: only the program and the plugins of its remote mode (JSON, the
#     cryptography of the device key and its links, PNG for contact sheets); the
#     importers and converters of the local mode are not built
#   - image: the program, its libraries and those plugins on the Ubuntu release
#     of this machine (the libraries of the build need its C++ runtime)
#   - with the image registry of the cluster (../registry): its image is taken
#     when it has one, else the image is built and pushed to it. Without it the
#     image is imported into the containerd of k3s on this machine (sudo). The pod runs on this node (nodeSelector)
#
# Prints the image reference on the last line of its output.
#
# Usage: build-image.sh [--build] [--force-import] [--no-import]
#   --build         build this checkout also when the image registry of the cluster
#                   (../registry) has the image that CI built, and make it 'latest'
#   --force-import  import the image into k3s also when it was imported before
#                   (k3s was reinstalled, or its images were removed)
#   --no-import     make the docker image only
# ---------------------------------------------------------------------------
# builds and caches go to the folders of the user who runs this; it asks for sudo itself where it needs it
[ "$(id -u)" -ne 0 ] || { echo "ERROR: Run this as your own user, not as root or through sudo: it asks for sudo itself where it needs it." >&2; exit 1; }

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/../common/image-import.sh"
source "${SCRIPT_DIR}/../common/build-cache.sh"
GUCEF_ROOT="$(cd "${SCRIPT_DIR}/../../.." && pwd)"
CACHE_DIR="${BUILD_CACHE_ROOT}/gucef-asset-tools"
BUILD_DIR="${CACHE_DIR}/build"
CONTEXT_DIR="${CACHE_DIR}/image"
TARGET_DIR="${GUCEF_ROOT}/projects/CMake/targets/GUCEF_exe_AssetToolsMcp"
FORCE_IMPORT=false
IMPORT=true
BUILD=false
for arg in "$@"; do
    case "${arg}" in
        --build) BUILD=true ;;
        --force-import) FORCE_IMPORT=true ;;
        --no-import) IMPORT=false ;;
        *) echo "Usage: $0 [--build] [--force-import] [--no-import]" >&2; exit 1 ;;
    esac
done

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

if ! ${BUILD} && ${IMPORT} && registry_images gucef-asset-tools; then
    echo "The image registry has the image (--build builds this checkout instead)"
    echo "${IMAGE_REFS}"
    exit 0
fi

MISSING=()
command -v cmake >/dev/null 2>&1 || MISSING+=(cmake)
command -v ninja >/dev/null 2>&1 || MISSING+=(ninja-build)
command -v g++ >/dev/null 2>&1 || MISSING+=(build-essential)
command -v objdump >/dev/null 2>&1 || MISSING+=(binutils)
[ ${#MISSING[@]} -eq 0 ] || fail "Missing build tools." "sudo apt-get install -y ${MISSING[*]}"
command -v docker >/dev/null 2>&1 || fail "docker is not installed." "It builds the image of the asset tools."
docker info >/dev/null 2>&1 || fail "docker does not answer." "Is your user in the docker group? sudo usermod -aG docker \$USER, then log in again."
[ "${IMPORT}" = "false" ] || registry_installed || command -v k3s >/dev/null 2>&1 || fail "k3s is not installed on this machine." "Run this on the node the pod runs on."
[ -d "${TARGET_DIR}" ] || fail "The build target ${TARGET_DIR} does not exist."

mkdir -p "${CACHE_DIR}"
# CMake refuses a build folder that was configured for another source folder (another checkout)
CACHED_SOURCE="$(sed -n 's/^CMAKE_HOME_DIRECTORY:INTERNAL=//p' "${BUILD_DIR}/CMakeCache.txt" 2>/dev/null)"
if [ -n "${CACHED_SOURCE}" ] && [ "$(realpath -m "${CACHED_SOURCE}")" != "$(realpath -m "${TARGET_DIR}")" ]; then
    rm -rf "${BUILD_DIR}"
fi
echo "Building AssetToolsMcp from ${GUCEF_ROOT} (log: ${CACHE_DIR}/build.log)"
# the generated CMake files of GUCEF ask for CMake 2.6; CMake 4 refuses that without a policy minimum
cmake -S "${TARGET_DIR}" -B "${BUILD_DIR}" -G Ninja \
    -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON \
    -DCMAKE_BUILD_WITH_INSTALL_RPATH=ON '-DCMAKE_INSTALL_RPATH=$ORIGIN/../lib' > "${CACHE_DIR}/build.log" 2>&1 \
    && cmake --build "${BUILD_DIR}" --target AssetToolsMcp dstorepluginJSONPARSER codecspluginMONOCYPHER imgpluginFreeImage \
        >> "${CACHE_DIR}/build.log" 2>&1
if [ $? -ne 0 ]; then
    grep -E ' error|Error [0-9]|FAILED' "${CACHE_DIR}/build.log" | head -20 >&2
    fail "The build failed, see ${CACHE_DIR}/build.log."
fi

rm -rf "${CONTEXT_DIR}"
mkdir -p "${CONTEXT_DIR}"
"${GUCEF_ROOT}/infra/k3s/cluster-node-installation-media/stage.sh" \
    "${BUILD_DIR}" "${CONTEXT_DIR}/stage" AssetToolsMcp libdstorepluginJSONPARSER.so libcodecspluginMONOCYPHER.so libimgpluginFreeImage.so >/dev/null || fail "Staging the build failed."
cp "${SCRIPT_DIR}/mcp.dockerfile" "${CONTEXT_DIR}/Dockerfile"

UBUNTU_VERSION="$(. /etc/os-release && echo "${VERSION_ID}")"
VERSION="$( (cd "${CONTEXT_DIR}" && find . -type f -print0 | sort -z | xargs -0 sha256sum; echo "${UBUNTU_VERSION}") | sha256sum | cut -c1-12)"
IMAGE="gucef-asset-tools:${VERSION}"

if ! docker image inspect "${IMAGE}" >/dev/null 2>&1; then
    echo "Building image ${IMAGE} (Ubuntu ${UBUNTU_VERSION})"
    docker build -q --build-arg UBUNTU_VERSION="${UBUNTU_VERSION}" -t "${IMAGE}" "${CONTEXT_DIR}" >/dev/null || fail "docker build failed."
fi

if [ "${IMPORT}" = "true" ]; then
    image_deliver "${IMAGE}" "${FORCE_IMPORT}"
else
    docker_remove_older_versions "${IMAGE}"
    IMAGE_REF="${IMAGE}"
fi
echo "${IMAGE_REF}"
