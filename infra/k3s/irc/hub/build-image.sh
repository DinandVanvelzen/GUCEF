#!/bin/bash
# ---------------------------------------------------------------------------
# Builds gucefChatHub from the checkout this script is in and makes the image
# gucef-irc-hub:<version> for k3s. Idempotent: a re-run builds what changed;
# the version is a hash of the built files, so unchanged files give the same
# image, which is not built or imported again.
#
#   - build: Release, relocatable, in <BUILD_CACHE_DIR>/gucef-irc-hub/build
#   - image: the program, its libraries and the plugins (JSON, Opus voice codec, speech engines, speaker verification) on the Ubuntu
#     release of this machine (the libraries of the build need its C++ runtime)
#   - with the image registry of the cluster (../../registry): its image is taken
#     when it has one, else the image is built and pushed to it. Without it the
#     image is imported into the containerd of k3s on this machine (sudo). The hub runs on this node (nodeSelector)
#
# Prints the image reference on the last line of its output.
#
# Usage: build-image.sh [--build] [--force-import]
#   --build         build this checkout also when the image registry of the cluster
#                   (../../registry) has the image that CI built, and make it 'latest'
#   --force-import  import the image into k3s also when it was imported before
#                   (k3s was reinstalled, or its images were removed)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/../../common/image-import.sh"
source "${SCRIPT_DIR}/../../common/build-cache.sh"
GUCEF_ROOT="$(cd "${SCRIPT_DIR}/../../../.." && pwd)"
CACHE_DIR="${BUILD_CACHE_ROOT}/gucef-irc-hub"
BUILD_DIR="${CACHE_DIR}/build"
CONTEXT_DIR="${CACHE_DIR}/image"
TARGET_DIR="${GUCEF_ROOT}/projects/CMake/targets/GUCEF_exe_gucefChatHub"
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

if ! ${BUILD} && registry_images gucef-irc-hub; then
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
command -v docker >/dev/null 2>&1 || fail "docker is not installed." "It builds the image of the hub."
docker info >/dev/null 2>&1 || fail "docker does not answer." "Is your user in the docker group? sudo usermod -aG docker \$USER, then log in again."
registry_installed || command -v k3s >/dev/null 2>&1 || fail "k3s is not installed on this machine." "Run this on the node the hub runs on (IRC_NODE)."
[ -d "${TARGET_DIR}" ] || fail "The build target ${TARGET_DIR} does not exist."

mkdir -p "${CACHE_DIR}"
# CMake refuses a build folder that was configured for another source folder (another checkout or target)
CACHED_SOURCE="$(sed -n 's/^CMAKE_HOME_DIRECTORY:INTERNAL=//p' "${BUILD_DIR}/CMakeCache.txt" 2>/dev/null)"
if [ -n "${CACHED_SOURCE}" ] && [ "$(realpath -m "${CACHED_SOURCE}")" != "$(realpath -m "${TARGET_DIR}")" ]; then
    rm -rf "${BUILD_DIR}"
fi
echo "Building gucefChatHub from ${GUCEF_ROOT} (log: ${CACHE_DIR}/build.log)"
# the generated CMake files of GUCEF ask for CMake 2.6; CMake 4 refuses that without a policy minimum
cmake -S "${TARGET_DIR}" -B "${BUILD_DIR}" -G Ninja \
    -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON \
    -DCMAKE_BUILD_WITH_INSTALL_RPATH=ON '-DCMAKE_INSTALL_RPATH=$ORIGIN/../lib' > "${CACHE_DIR}/build.log" 2>&1 \
    && cmake --build "${BUILD_DIR}" >> "${CACHE_DIR}/build.log" 2>&1
if [ $? -ne 0 ]; then
    grep -E ' error|Error [0-9]|FAILED' "${CACHE_DIR}/build.log" | head -20 >&2
    fail "The build failed, see ${CACHE_DIR}/build.log."
fi

rm -rf "${CONTEXT_DIR}"
mkdir -p "${CONTEXT_DIR}"
"${GUCEF_ROOT}/infra/k3s/cluster-node-installation-media/stage.sh" \
    --doc "${GUCEF_ROOT}/tools/gucefChatHub/README.md:README.md" \
    "${BUILD_DIR}" "${CONTEXT_DIR}/stage" gucefChatHub libdstorepluginJSONPARSER.so libaudiovoicecodecOPUS.so libspeechpluginOPENAI.so libspeechpluginZONOS.so libcodecspluginSTBRUMMEHASH.so libspeechpluginVOICEPRINT.so libcodecspluginMONOCYPHER.so >/dev/null || fail "Staging the build failed."
cp "${SCRIPT_DIR}/hub.dockerfile" "${CONTEXT_DIR}/Dockerfile"

UBUNTU_VERSION="$(. /etc/os-release && echo "${VERSION_ID}")"
VERSION="$( (cd "${CONTEXT_DIR}" && find . -type f -print0 | sort -z | xargs -0 sha256sum; echo "${UBUNTU_VERSION}") | sha256sum | cut -c1-12)"
IMAGE="gucef-irc-hub:${VERSION}"

if ! docker image inspect "${IMAGE}" >/dev/null 2>&1; then
    echo "Building image ${IMAGE} (Ubuntu ${UBUNTU_VERSION})"
    docker build -q --build-arg UBUNTU_VERSION="${UBUNTU_VERSION}" -t "${IMAGE}" "${CONTEXT_DIR}" >/dev/null || fail "docker build failed."
fi

image_deliver "${IMAGE}" "${FORCE_IMPORT}"
echo "${IMAGE_REF}"
