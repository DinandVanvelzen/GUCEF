#!/bin/bash
# Makes the installation medium of a Mac: a directory (and a tar.gz of it) that installs, natively on macOS and without
# Docker or Kubernetes, the lab link (gucefLabLink), the CI MCP server (gucefMcpCi), the local LLM MCP server
# (gucefMcpLocalLlm) and, when asked, a Forgejo build runner. ../make-media.sh hands over to this script on a Mac.
#
# Usage: macos/make-media.sh [TARGET_DIR] [--build-dir DIR] [--lab-secret-file FILE] [--skip-build] [--version V]
#   TARGET_DIR             default <repository>/common/bin/cluster-node-installation-media; the medium is TARGET_DIR/gucef-lab-macos
#                          and TARGET_DIR/gucef-lab-macos-<version>-<arch>.tar.gz
#   --build-dir DIR        take the programs from an existing build tree (bin/ and lib/ with gucefLabLink, gucefMcpCi,
#                          gucefMcpLocalLlm and their plugins) instead of building them
#   --lab-secret-file FILE put the lab secret (the content of FILE) on the medium: the machines it is installed on need
#                          no approval. Treat the medium as a secret then.
#   --version V            default 1.<commit count>.<UTC time of the build>
# The medium is for the architecture of this Mac (arm64 or x86_64): make one on each kind of Mac.
# Needs the Xcode command line tools, cmake (ninja when present).

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MEDIA_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
K3S_DIR="$(cd "${MEDIA_DIR}/.." && pwd)"
GUCEF_ROOT="$(cd "${K3S_DIR}/../.." && pwd)"
TARGETS_DIR="${GUCEF_ROOT}/projects/CMake/targets"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

[ "$(uname -s)" = "Darwin" ] || fail "this script makes the medium of a Mac and runs on macOS" "../make-media.sh makes the Linux medium."

TARGET=""
BUILD_DIR_ARG=""
SECRET_FILE=""
VERSION=""
while [ $# -gt 0 ]; do
    case "$1" in
        --build-dir) [ $# -ge 2 ] || fail "--build-dir needs a directory"; BUILD_DIR_ARG="$2"; shift ;;
        --lab-secret-file) [ $# -ge 2 ] || fail "--lab-secret-file needs a file"; SECRET_FILE="$2"; shift ;;
        --version) [ $# -ge 2 ] || fail "--version needs a version"; VERSION="$2"; shift ;;
        --skip-build) ;;
        -h|--help) sed -n '2,/^# Needs the Xcode/p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'; exit 0 ;;
        -*) fail "unknown option: $1" ;;
        *) [ -z "${TARGET}" ] || fail "more than one target directory"; TARGET="$1" ;;
    esac
    shift
done
[ -n "${TARGET}" ] || TARGET="${GUCEF_ROOT}/common/bin/cluster-node-installation-media"
mkdir -p "${TARGET}" || fail "cannot create ${TARGET}"
TARGET="$(cd "${TARGET}" && pwd)"

case "$(uname -m)" in
    arm64|aarch64) ARCH="arm64" ;;
    x86_64) ARCH="x86_64" ;;
    *) fail "unknown architecture $(uname -m)" ;;
esac

for tool in cmake clang++ otool strip install_name_tool codesign shasum tar; do
    command -v "${tool}" >/dev/null 2>&1 || fail "${tool} is missing" "Install the Xcode command line tools (xcode-select --install) and cmake."
done
if [ -n "${SECRET_FILE}" ]; then
    [ -s "${SECRET_FILE}" ] || fail "the lab secret file ${SECRET_FILE} is empty or not there"
fi
if [ -n "${BUILD_DIR_ARG}" ]; then
    BUILD_DIR_ARG="$(cd "${BUILD_DIR_ARG}" 2>/dev/null && pwd)"
    for program in gucefLabLink gucefMcpCi gucefMcpLocalLlm; do
        [ -x "${BUILD_DIR_ARG}/bin/${program}" ] || fail "${program} is not in ${BUILD_DIR_ARG}/bin" "--build-dir is a build tree that holds the three programs."
    done
fi

WORK_DIR="${HOME}/Library/Caches/gucef-cluster-node-installation-media"
[ -n "${VERSION}" ] || VERSION="1.$(git -C "${GUCEF_ROOT}" rev-list --count HEAD 2>/dev/null || echo 0).$(date -u +%Y%m%d%H%M)"

GENERATOR=()
command -v ninja >/dev/null 2>&1 && GENERATOR=(-G Ninja)
JOBS="$(sysctl -n hw.ncpu 2>/dev/null || echo 4)"

# build NAME PROJECT TARGET...: a Release build with shared libraries, found by the program through @loader_path/../lib
build()
{
    local name="$1" project="$2"; shift 2
    local dir="${WORK_DIR}/build/${ARCH}/${name}"
    echo "== Building ${name}"
    cmake -S "${TARGETS_DIR}/${project}" -B "${dir}" "${GENERATOR[@]}" -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
        -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DCMAKE_BUILD_WITH_INSTALL_RPATH=ON \
        '-DCMAKE_INSTALL_RPATH=@loader_path/../lib' > "${WORK_DIR}/${name}.configure.log" 2>&1 \
        || fail "configuring ${name} failed" "See ${WORK_DIR}/${name}.configure.log"
    local targets=()
    for t in "$@"; do targets+=(--target "${t}"); done
    cmake --build "${dir}" "${targets[@]}" --parallel "${JOBS}" > "${WORK_DIR}/${name}.build.log" 2>&1 \
        || fail "building ${name} failed" "See ${WORK_DIR}/${name}.build.log"
    BUILD_DIR="${dir}"
}

mkdir -p "${WORK_DIR}"
DIST_DIR="${WORK_DIR}/dist/${ARCH}"
rm -rf "${DIST_DIR}"

LABLINK_PLUGINS="libcodecspluginMONOCYPHER.dylib libdstorepluginJSONPARSER.dylib libtablecodecpluginPARQUET.dylib libdbpluginVFSTABLES.dylib"
if [ -n "${BUILD_DIR_ARG}" ]; then
    BUILD_LABLINK="${BUILD_DIR_ARG}"; BUILD_CI="${BUILD_DIR_ARG}"; BUILD_LLM="${BUILD_DIR_ARG}"
else
    build gucef-lablink GUCEF_exe_gucefLabLink gucefLabLink codecspluginMONOCYPHER dstorepluginJSONPARSER tablecodecpluginPARQUET dbpluginVFSTABLES
    BUILD_LABLINK="${BUILD_DIR}"
    build gucef-mcp-ci GUCEF_exe_gucefMcpCi gucefMcpCi dstorepluginJSONPARSER codecspluginZLIB
    BUILD_CI="${BUILD_DIR}"
    build gucef-mcp GUCEF_exe_gucefMcpLocalLlm gucefMcpLocalLlm dstorepluginJSONPARSER
    BUILD_LLM="${BUILD_DIR}"
fi

echo "== Staging"
# shellcheck disable=SC2086
"${SCRIPT_DIR}/stage.sh" --doc "${GUCEF_ROOT}/tools/gucefLabLink/README.md:gucefLabLink.md" \
    "${BUILD_LABLINK}" "${DIST_DIR}/lablink" gucefLabLink ${LABLINK_PLUGINS} || exit 1
"${SCRIPT_DIR}/stage.sh" --doc "${GUCEF_ROOT}/tools/gucefMcpCi/README.md:gucefMcpCi.md" \
    "${BUILD_CI}" "${DIST_DIR}/mcp-ci" gucefMcpCi libdstorepluginJSONPARSER.dylib libcodecspluginZLIB.dylib || exit 1
"${SCRIPT_DIR}/stage.sh" --doc "${K3S_DIR}/llm/mcp/README.md" --doc "${GUCEF_ROOT}/tools/gucefMcpLocalLlm/README.md:gucefMcpLocalLlm.md" \
    "${BUILD_LLM}" "${DIST_DIR}/mcp-local-llm" gucefMcpLocalLlm libdstorepluginJSONPARSER.dylib || exit 1
install -m 755 "${K3S_DIR}/llm/clients/local-agent.sh" "${DIST_DIR}/mcp-local-llm/bin/" || exit 1

echo "== Medium"
MEDIUM_DIR="${TARGET}/gucef-lab-macos"
rm -rf "${MEDIUM_DIR}"
mkdir -p "${MEDIUM_DIR}/payload" "${MEDIUM_DIR}/forgejo-runner" "${MEDIUM_DIR}/runner-handlers" "${MEDIUM_DIR}/docs"
cp -R "${DIST_DIR}" "${MEDIUM_DIR}/payload/${ARCH}"
install -m 755 "${SCRIPT_DIR}/install.sh" "${MEDIUM_DIR}/install.sh"
install -m 755 "${SCRIPT_DIR}/uninstall.sh" "${MEDIUM_DIR}/uninstall.sh"
install -m 755 "${SCRIPT_DIR}/runner-sync.sh" "${MEDIUM_DIR}/runner-sync.sh"
install -m 755 "${SCRIPT_DIR}"/runner-handlers/*.sh "${MEDIUM_DIR}/runner-handlers/"
install -m 755 "${K3S_DIR}/forgejo/runner/macos/setup.sh" "${MEDIUM_DIR}/forgejo-runner/setup.sh"
install -m 755 "${K3S_DIR}/forgejo/runner/macos/uninstall.sh" "${MEDIUM_DIR}/forgejo-runner/uninstall.sh"
install -m 644 "${SCRIPT_DIR}/medium-README.txt" "${MEDIUM_DIR}/README.txt"
cp "${K3S_DIR}/lablink/README.md" "${MEDIUM_DIR}/docs/lablink-install.md"
printf '%s\n' "${VERSION}" > "${MEDIUM_DIR}/VERSION"
# the settings of the lab link of the build machine, without what belongs to one machine
if [ -f "${K3S_DIR}/lablink/config.env" ]; then
    grep -vE '^[[:space:]]*(LAB_ROLE|LAB_CLUSTER_NAME|LAB_CLAUDE_USER)=' "${K3S_DIR}/lablink/config.env" > "${MEDIUM_DIR}/lablink.env"
    grep -qE '^[[:space:]]*LAB_' "${MEDIUM_DIR}/lablink.env" || rm -f "${MEDIUM_DIR}/lablink.env"
fi
if [ -n "${SECRET_FILE}" ]; then
    ( umask 077; tr -d '\r\n ' < "${SECRET_FILE}" > "${MEDIUM_DIR}/lab-secret" )
fi
chmod -R go-w "${MEDIUM_DIR}"
( cd "${MEDIUM_DIR}" && find . -type f ! -name SHA256SUMS | sed 's#^\./##' | sort | while IFS= read -r f; do shasum -a 256 "${f}"; done > SHA256SUMS )
ARCHIVE="${TARGET}/gucef-lab-macos-${VERSION}-${ARCH}.tar.gz"
rm -f "${TARGET}"/gucef-lab-macos-*-"${ARCH}".tar.gz
tar -czf "${ARCHIVE}" -C "${TARGET}" -s ",^gucef-lab-macos,gucef-lab-macos-${VERSION}," gucef-lab-macos || fail "could not write ${ARCHIVE}"

echo
echo "Medium ${VERSION} for ${ARCH}:"
echo "  ${MEDIUM_DIR}"
echo "  ${ARCHIVE}"
echo "On a Mac of that kind: bash install.sh   (see README.txt on the medium)"
[ -z "${SECRET_FILE}" ] || echo "NOTE: the medium holds the lab secret (lab-secret)."
