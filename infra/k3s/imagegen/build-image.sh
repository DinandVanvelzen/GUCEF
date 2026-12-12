#!/bin/bash
# ---------------------------------------------------------------------------
# Makes the two images of the picture tool for k3s. Idempotent: an image that
# exists is not built or imported again.
#
#   - gucef-mcp-image:<version>: gucefMcpImage, built from the checkout this
#     script is in (Release, relocatable, in ~/.cache/gucef-mcp-image/build),
#     with its libraries and the JSON plugin, on the Ubuntu release of this
#     machine (the libraries of the build need its C++ runtime). The version is
#     a hash of the built files.
#   - gucef-sd-server:<tag>-<target>: sd-server of stable-diffusion.cpp at the
#     pinned tag SD_CPP_TAG, built with its own Dockerfile for CUDA (only the
#     architecture of the GPU, which keeps the build short) or for the CPU. The
#     source is fetched once into ~/.cache/gucef-mcp-image/sd.cpp.
#   - k3s: there is no registry, so the images are imported into the containerd
#     of k3s on this machine (sudo k3s ctr images import, only when k3s does not
#     have the image). The pod runs on this node (nodeSelector).
#
# Prints the two image names, separated by a space, on the last line of its output.
#
# Usage: build-image.sh --cuda-arch <arch>|--cpu [--force-import] [--no-import]
#   --cuda-arch     the compute capability of the GPU without the dot, such as 86
#   --cpu           sd-server without a GPU
#   --force-import  import the images into k3s also when they were imported before
#   --no-import     make the docker images only
# ---------------------------------------------------------------------------
# builds and caches go to the folders of the user who runs this; it asks for sudo itself where it needs it
[ "$(id -u)" -ne 0 ] || { echo "ERROR: Run this as your own user, not as root or through sudo: it asks for sudo itself where it needs it." >&2; exit 1; }

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GUCEF_ROOT="$(cd "${SCRIPT_DIR}/../../.." && pwd)"
CACHE_DIR="${XDG_CACHE_HOME:-${HOME}/.cache}/gucef-mcp-image"
BUILD_DIR="${CACHE_DIR}/build"
CONTEXT_DIR="${CACHE_DIR}/image"
SD_SOURCE_DIR="${CACHE_DIR}/sd.cpp"
TARGET_DIR="${GUCEF_ROOT}/projects/CMake/targets/GUCEF_exe_gucefMcpImage"
# the release of stable-diffusion.cpp the presets of models.conf were measured with
SD_CPP_REPO="https://github.com/leejet/stable-diffusion.cpp"
SD_CPP_TAG="master-1221-9e2415c"
FORCE_IMPORT=false
IMPORT=true
SD_TARGET=""

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

while [ $# -gt 0 ]; do
    case "$1" in
        --cuda-arch)
            [[ "$2" =~ ^[0-9]{2,3}$ ]] || fail "--cuda-arch needs a compute capability without the dot, such as 86."
            SD_TARGET="cuda$2"; shift ;;
        --cpu) SD_TARGET="cpu" ;;
        --force-import) FORCE_IMPORT=true ;;
        --no-import) IMPORT=false ;;
        *) echo "Usage: $0 --cuda-arch <arch>|--cpu [--force-import] [--no-import]" >&2; exit 1 ;;
    esac
    shift
done
[ -n "${SD_TARGET}" ] || { echo "Usage: $0 --cuda-arch <arch>|--cpu [--force-import] [--no-import]" >&2; exit 1; }

MISSING=()
command -v cmake >/dev/null 2>&1 || MISSING+=(cmake)
command -v ninja >/dev/null 2>&1 || MISSING+=(ninja-build)
command -v g++ >/dev/null 2>&1 || MISSING+=(build-essential)
command -v objdump >/dev/null 2>&1 || MISSING+=(binutils)
command -v git >/dev/null 2>&1 || MISSING+=(git)
[ ${#MISSING[@]} -eq 0 ] || fail "Missing build tools." "sudo apt-get install -y ${MISSING[*]}"
command -v docker >/dev/null 2>&1 || fail "docker is not installed." "It builds the images of the picture tool."
docker info >/dev/null 2>&1 || fail "docker does not answer." "Is your user in the docker group? sudo usermod -aG docker \$USER, then log in again."
[ "${IMPORT}" = "false" ] || command -v k3s >/dev/null 2>&1 || fail "k3s is not installed on this machine." "Run this on the node the pod runs on."
[ -d "${TARGET_DIR}" ] || fail "The build target ${TARGET_DIR} does not exist."
mkdir -p "${CACHE_DIR}"

# --- gucefMcpImage ---------------------------------------------------------
# CMake refuses a build folder that was configured for another source folder (another checkout)
CACHED_SOURCE="$(sed -n 's/^CMAKE_HOME_DIRECTORY:INTERNAL=//p' "${BUILD_DIR}/CMakeCache.txt" 2>/dev/null)"
if [ -n "${CACHED_SOURCE}" ] && [ "$(realpath -m "${CACHED_SOURCE}")" != "$(realpath -m "${TARGET_DIR}")" ]; then
    rm -rf "${BUILD_DIR}"
fi
echo "Building gucefMcpImage from ${GUCEF_ROOT} (log: ${CACHE_DIR}/build.log)"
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
    "${BUILD_DIR}" "${CONTEXT_DIR}/stage" gucefMcpImage libdstorepluginJSONPARSER.so >/dev/null || fail "Staging the build failed."
cp "${SCRIPT_DIR}/mcp.dockerfile" "${CONTEXT_DIR}/Dockerfile"

UBUNTU_VERSION="$(. /etc/os-release && echo "${VERSION_ID}")"
VERSION="$( (cd "${CONTEXT_DIR}" && find . -type f -print0 | sort -z | xargs -0 sha256sum; echo "${UBUNTU_VERSION}") | sha256sum | cut -c1-12)"
MCP_IMAGE="gucef-mcp-image:${VERSION}"
if ! docker image inspect "${MCP_IMAGE}" >/dev/null 2>&1; then
    echo "Building image ${MCP_IMAGE} (Ubuntu ${UBUNTU_VERSION})"
    docker build -q --build-arg UBUNTU_VERSION="${UBUNTU_VERSION}" -t "${MCP_IMAGE}" "${CONTEXT_DIR}" >/dev/null || fail "docker build failed."
    # older versions of the image are of no use to docker; k3s keeps its own copies
    docker images gucef-mcp-image --format '{{.Repository}}:{{.Tag}}' | grep -vx "${MCP_IMAGE}" | xargs -r docker rmi >/dev/null 2>&1
fi

# --- sd-server -------------------------------------------------------------
SD_IMAGE="gucef-sd-server:${SD_CPP_TAG}-${SD_TARGET}"
if ! docker image inspect "${SD_IMAGE}" >/dev/null 2>&1; then
    if [ "$(git -C "${SD_SOURCE_DIR}" describe --tags --exact-match 2>/dev/null)" != "${SD_CPP_TAG}" ]; then
        echo "Fetching stable-diffusion.cpp ${SD_CPP_TAG}"
        rm -rf "${SD_SOURCE_DIR}"
        git -c advice.detachedHead=false clone -q --branch "${SD_CPP_TAG}" --depth 1 --recurse-submodules --shallow-submodules "${SD_CPP_REPO}" "${SD_SOURCE_DIR}" \
            || fail "Fetching ${SD_CPP_REPO} failed."
    fi
    echo "Building image ${SD_IMAGE} (takes 10 to 20 minutes; log: ${CACHE_DIR}/sd-build.log)"
    if [ "${SD_TARGET}" = "cpu" ]; then
        docker build -f "${SD_SOURCE_DIR}/docker/Dockerfile" -t "${SD_IMAGE}-base" "${SD_SOURCE_DIR}" > "${CACHE_DIR}/sd-build.log" 2>&1
    else
        docker build -f "${SD_SOURCE_DIR}/docker/Dockerfile.cuda" --build-arg CUDA_ARCHITECTURES="${SD_TARGET#cuda}" \
            -t "${SD_IMAGE}-base" "${SD_SOURCE_DIR}" > "${CACHE_DIR}/sd-build.log" 2>&1
    fi
    [ $? -eq 0 ] || { tail -20 "${CACHE_DIR}/sd-build.log" >&2; fail "Building sd-server failed, see ${CACHE_DIR}/sd-build.log."; }
    SD_CONTEXT_DIR="${CACHE_DIR}/sd-image"
    rm -rf "${SD_CONTEXT_DIR}"
    mkdir -p "${SD_CONTEXT_DIR}"
    cp "${SCRIPT_DIR}/sd-server.dockerfile" "${SD_CONTEXT_DIR}/Dockerfile"
    docker build -q --build-arg BASE="${SD_IMAGE}-base" -t "${SD_IMAGE}" "${SD_CONTEXT_DIR}" >/dev/null || fail "docker build of ${SD_IMAGE} failed."
    docker rmi "${SD_IMAGE}-base" >/dev/null 2>&1
    docker images gucef-sd-server --format '{{.Repository}}:{{.Tag}}' | grep -vx "${SD_IMAGE}" | xargs -r docker rmi >/dev/null 2>&1
fi

# --- import into k3s -------------------------------------------------------
if [ "${IMPORT}" = "true" ]; then
    # The import needs root, so it is done only when k3s lacks the image. The node lists its images without root; the
    # list is capped, so the marker of an earlier import counts as well.
    NODE_IMAGES="$(kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml get node "$(hostname | tr '[:upper:]' '[:lower:]')" \
        -o jsonpath='{.status.images[*].names[*]}' 2>/dev/null | tr ' ' '\n')"
    for image in "${MCP_IMAGE}" "${SD_IMAGE}"; do
        marker="${CACHE_DIR}/imported-$(echo "${image}" | tr ':/' '__')"
        if echo "${NODE_IMAGES}" | grep -qx "docker.io/library/${image}"; then
            touch "${marker}"
        fi
        if [ ! -f "${marker}" ] || [ "${FORCE_IMPORT}" = "true" ]; then
            echo "Importing ${image} into k3s (sudo k3s ctr images import)"
            docker save "${image}" | sudo k3s ctr images import - >/dev/null || fail "Importing ${image} into k3s failed."
            rm -f "${CACHE_DIR}/imported-${image%%:*}_"*
            touch "${marker}"
        fi
    done
fi
echo "${MCP_IMAGE} ${SD_IMAGE}"
