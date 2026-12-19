#!/bin/bash
# ---------------------------------------------------------------------------
# Makes an install medium for the machines of the home lab: a directory, e.g.
# on a USB stick, with packages of the services and an install.sh that
# installs and sets them up. On a machine of the lab network:
#
#   sudo bash /media/<user>/<stick>/gucef-lab/install.sh
#
# and the machine finds the cluster, joins it as a node (Linux) and gets the
# MCP services of the nodes in Claude Code, as infra/k3s/lablink does from
# a checkout, without building there.
#
#   On a Mac this script hands over to macos/make-media.sh (see README.md, "macOS").
#
#   - build: Release builds of gucefMcpLocalLlm and gucefLabLink from this
#     checkout, relocatable, per architecture, in
#     ~/.cache/gucef-cluster-node-installation-media. The architecture of this
#     machine is built here; arm64 on an amd64 machine is cross compiled in a
#     container (docker, cross/arm64.Dockerfile)
#   - test: the test applications of both; a failure makes no medium. arm64
#     tests on an amd64 machine run when QEMU runs arm64 programs
#     (binfmt_misc, Ubuntu: sudo apt-get install qemu-user-static), otherwise
#     they are skipped
#   - packages (CPack, packaging/): gucef-k3s-scripts, and gucef-mcp,
#     gucef-lablink and gucef-patching (the update service GUPPatchingService,
#     with the public key of the releases of the lab) per architecture, as DEB,
#     and as RPM when rpmbuild is there (sudo apt-get install rpm)
#   - medium: TARGET/gucef-lab with linux/ (the packages), docs/ (the README
#     of each service and its program), install.sh, README.txt, SHA256SUMS;
#     lablink.env with the settings of lablink/config.env of this checkout
#     that apply to every machine (LAB_ALLOW and the like); with
#     --with-secret also the lab secret
#   - Windows: with --windows-bin DIR (the bin directory of a Windows build of
#     gucefLabLink, which cannot be built here) also windows/ with the setup
#     program gucefLabLink-<version>-setup.exe, an installer for the Windows
#     service (CPack and NSIS, lablink/windows-installer). It needs makensis
#     (Ubuntu: sudo apt-get install nsis); without it windows/ gets a ZIP of the
#     same files. On Windows itself lablink/build-installer.ps1 makes the setup
#     program from a checkout
#
#   - releases: with --release-repository and --release-key every product is also
#     published as a signed release (PatchSetGenerator, tools/PatchSetGenerator)
#     into a repository directory, from the same build outputs as the packages:
#     gucef-lablink, gucef-mcp, gucefMcpCi and GUPPatchingService, per architecture
#     in the channel <channel>-<architecture> (amd64, arm64). The directory is the
#     one a lab hub shares to its nodes (gucefLabLink --patch-repository DIR), so
#     GUPPatchingService on a node updates from it. The packages stay the way a
#     node gets its first install; the package gucef-patching sets up the update
#     service on it, which then updates every product from the releases the hub
#     pushes, the packages and GUPPatchingService both can update an install
#     afterwards (host-node/update-coexistence.sh). The public key of the
#     releases is taken from the key file (its .pub, or PatchSetGenerator
#     public-key) and goes into the package gucef-patching as release-key.pub: the
#     private key is never on the medium. Without
#     PatchSetGenerator built (common/bin/CBNINJA_PatchSetGenerator*, or
#     --patchsetgenerator PATH) the releases are skipped with a message
#
# Usage: ./make-media.sh [TARGET] [--arch LIST] [--with-secret] [--skip-tests] [--windows-bin DIR]
#                        [--release-repository DIR --release-key FILE [--release-channel NAME] [--patchsetgenerator PATH]]
#   TARGET         the directory the medium goes in, e.g. the mount point of a
#                  USB stick; default: common/bin/cluster-node-installation-media
#                  of this checkout
#   --arch LIST    comma separated architectures: amd64, arm64; default
#                  amd64,arm64 (arm64: Raspberry Pi, Orange Pi 5, Banana Pi
#                  and other 64-bit ARM boards with a 64-bit OS)
#   --with-secret  put the lab secret of this cluster (sudo
#                  gucefLabLink --init made it) on the medium: machines link
#                  without approval. Whoever has the medium has the secret
#   --skip-tests   make the medium without running the tests
#   --windows-bin DIR  the directory with gucefLabLink.exe and its DLLs of a
#                  Windows build: the medium gets the Windows setup program
#   --windows-patching-bin DIR  the directory with GUPPatchingService.exe, its DLLs
#                  and GUPPatchingService_bootstrap.ini of a Windows build: the
#                  setup program also sets up the update service (with the public
#                  key of --release-key), untested on Windows
#   --windows-runner-bin FILE  path to forgejo-runner.exe for Windows to bundle
#                  in the setup program (default: downloads the official release)
#   --no-windows-runner  exclude the Forgejo CI runner component from the
#                  Windows setup program
#   --release-repository DIR  publish signed releases of the products into this
#                  repository directory (made when it is not there)
#   --release-key FILE  the private key file of PatchSetGenerator keygen, which signs the
#                  releases; keep it off the machines that serve the repository. Its
#                  public key goes into the package gucef-patching: without this
#                  option the update service is installed but not started
#   --release-channel NAME  the channel of the releases, default stable; the
#                  architecture is added: stable-amd64, stable-arm64
#   --patchsetgenerator PATH  the PatchSetGenerator program, default the one of a
#                  build in common/bin or on the PATH
#
# Internal: --packages-for ARCH --work-dir DIR --version VERSION [--public-key-file FILE] builds,
# tests and packages the programs for ARCH in the current environment.
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
K3S_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
GUCEF_ROOT="$(cd "${K3S_DIR}/../.." && pwd)"

# On a Mac the medium is made by macos/make-media.sh (programs built natively, no packages, launchd instead of systemd)
if [ "$(uname -s)" = "Darwin" ]; then
    exec bash "${SCRIPT_DIR}/macos/make-media.sh" "$@"
fi
TARGETS_DIR="${GUCEF_ROOT}/projects/CMake/targets"
LAB_STATE_DIR="/var/lib/gucef-lablink"

TARGET=""
ARCHES="amd64,arm64"
WITH_SECRET=false
SKIP_TESTS=false
WINDOWS_BIN=""
WINDOWS_PATCHING_BIN=""
WINDOWS_RUNNER_BIN=""
WINDOWS_RUNNER_VERSION="13.2.1"
NO_WINDOWS_RUNNER=false
RELEASE_REPOSITORY=""
RELEASE_KEY=""
RELEASE_CHANNEL="stable"
PATCHSETGENERATOR=""
PUBLIC_KEY_FILE=""
STAGE_RELEASES=false
PACKAGES_FOR=""
WORK_DIR=""
VERSION=""
while [ $# -gt 0 ]; do
    case "$1" in
        --arch) ARCHES="$2"; shift ;;
        --with-secret) WITH_SECRET=true ;;
        --skip-tests) SKIP_TESTS=true ;;
        --windows-bin) WINDOWS_BIN="$2"; shift ;;
        --windows-patching-bin) WINDOWS_PATCHING_BIN="$2"; shift ;;
        --windows-runner-bin) WINDOWS_RUNNER_BIN="$2"; shift ;;
        --no-windows-runner) NO_WINDOWS_RUNNER=true ;;
        --release-repository) RELEASE_REPOSITORY="$2"; shift ;;
        --release-key) RELEASE_KEY="$2"; shift ;;
        --release-channel) RELEASE_CHANNEL="$2"; shift ;;
        --patchsetgenerator) PATCHSETGENERATOR="$2"; shift ;;
        --stage-releases) STAGE_RELEASES=true ;;
        --public-key-file) PUBLIC_KEY_FILE="$2"; shift ;;
        --packages-for) PACKAGES_FOR="$2"; shift ;;
        --work-dir) WORK_DIR="$2"; shift ;;
        --version) VERSION="$2"; shift ;;
        -*) echo "Unknown option: $1"; exit 1 ;;
        *) TARGET="$1" ;;
    esac
    shift
done
TARGET="${TARGET:-${GUCEF_ROOT}/common/bin/cluster-node-installation-media}"

# builds run as the user, also under sudo
BUILD_USER="$(id -un 2>/dev/null)"
[ "$(id -u)" -eq 0 ] && [ -n "${SUDO_USER}" ] && BUILD_USER="${SUDO_USER}"
BUILD_UID="$(id -u "${BUILD_USER}" 2>/dev/null || id -u)"
as_builder() { if [ "$(id -u)" = "${BUILD_UID}" ]; then "$@"; else sudo -u "${BUILD_USER}" -H "$@"; fi; }
as_root() { if [ "$(id -u)" -eq 0 ]; then "$@"; else sudo "$@"; fi; }
BUILDER_HOME="$(getent passwd "${BUILD_USER}" 2>/dev/null | cut -d: -f6)"
BUILDER_HOME="${BUILDER_HOME:-${HOME}}"
WORK_DIR="${WORK_DIR:-${BUILDER_HOME}/.cache/gucef-cluster-node-installation-media}"
LOG_DIR="${WORK_DIR}/logs"
PACKAGES_DIR="${WORK_DIR}/packages"

HOST_ARCH="$(dpkg --print-architecture 2>/dev/null)"
if [ -z "${HOST_ARCH}" ]; then
    case "$(uname -m)" in x86_64) HOST_ARCH=amd64 ;; aarch64) HOST_ARCH=arm64 ;; *) HOST_ARCH="$(uname -m)" ;; esac
fi
multiarch_triplet() { case "$1" in amd64) echo x86_64-linux-gnu ;; arm64) echo aarch64-linux-gnu ;; esac; }

# ---------------------------------------------------------------------------
# The program packages of one architecture: build, test, stage, package
# ---------------------------------------------------------------------------
program_packages() {
    local arch="$1" build_root="${WORK_DIR}/build/$1" dist_dir="${WORK_DIR}/dist/$1"
    local cmake_args=() tools_prefix="" glibc
    if [ "${arch}" != "${HOST_ARCH}" ]; then
        tools_prefix="$(multiarch_triplet "${arch}")-"
        cmake_args=("-DCMAKE_TOOLCHAIN_FILE=${SCRIPT_DIR}/cross/$(multiarch_triplet "${arch}").cmake")
    fi
    export OBJDUMP="${tools_prefix}objdump" STRIP="${tools_prefix}strip"

    build() {
        local name="$1" project="$2"; shift 2
        echo "Building ${name} (${arch})"
        # relocatable: the installed copy finds its libraries next to itself
        # the generated CMake files of GUCEF ask for CMake 2.6; CMake 4 refuses that without a policy minimum
        as_builder cmake -S "${TARGETS_DIR}/${project}" -B "${build_root}/${name}" -G Ninja "${cmake_args[@]}" \
            -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DCMAKE_BUILD_WITH_INSTALL_RPATH=ON '-DCMAKE_INSTALL_RPATH=$ORIGIN/../lib' \
            > "${LOG_DIR}/build-${name}-${arch}.log" 2>&1 &&
        local targets=()
        [ $# -gt 0 ] && targets=(--target "$@")
        as_builder cmake --build "${build_root}/${name}" "${targets[@]}" >> "${LOG_DIR}/build-${name}-${arch}.log" 2>&1
        if [ $? -ne 0 ]; then
            grep -E 'error' "${LOG_DIR}/build-${name}-${arch}.log" | head -20
            echo "ERROR: the build of ${name} (${arch}) failed, see ${LOG_DIR}/build-${name}-${arch}.log"
            exit 1
        fi
    }

    run_test() {
        local name="$1" program="$2"; shift 2
        echo "Testing ${name} (${arch})"
        if ! ( cd "${build_root}/${name}/bin" && as_builder env GUCEF_CONSOLE_LOGGER=none "$@" "./${program}" > "${LOG_DIR}/test-${name}-${arch}.log" 2>&1 ); then
            python3 - "${build_root}/${name}/bin/${program}_Results.xml" <<'PYEOF' 2>/dev/null
import sys, xml.etree.ElementTree as ET
for case in ET.parse(sys.argv[1]).getroot().iter("testcase"):
    for result in case:
        if result.tag == "failure":
            print("  failed: " + case.get("name", ""))
            break
PYEOF
            echo "ERROR: the tests of ${name} (${arch}) failed, see ${LOG_DIR}/test-${name}-${arch}.log"
            exit 1
        fi
    }

    build gucef-mcp GUCEF_exe_gucefMcpLocalLlm_TestApp
    # the program and its tests are two projects: the tests compile the sources of the program themselves
    build gucef-lablink GUCEF_exe_gucefLabLink gucefLabLink codecspluginMONOCYPHER \
        dstorepluginJSONPARSER tablecodecpluginPARQUET dbpluginVFSTABLES
    build gucef-lablink-test GUCEF_exe_gucefLabLink_TestApp gucefLabLink_TestApp codecspluginMONOCYPHER \
        dstorepluginJSONPARSER tablecodecpluginPARQUET dbpluginVFSTABLES
    as_builder cp "${build_root}/gucef-lablink/bin/gucefLabLink" "${build_root}/gucef-lablink-test/bin/gucefLabLink" || exit 1
    if [ "${SKIP_TESTS}" != "true" ]; then
        run_test gucef-mcp gucefMcpLocalLlm_TestApp LOCAL_AGENT_SCRIPT="${K3S_DIR}/llm/clients/local-agent.sh" \
            LOCAL_LLM_URL= LOCAL_LLM_API_KEY= PATH="${BUILDER_HOME}/.local/bin:${BUILDER_HOME}/.opencode/bin:${BUILDER_HOME}/bin:${PATH}"
        run_test gucef-lablink-test gucefLabLink_TestApp
        echo "Tests passed (${arch})."
    fi

    as_builder rm -rf "${dist_dir}" "${WORK_DIR}/package/${arch}"
    as_builder "${SCRIPT_DIR}/stage.sh" \
        --doc "${K3S_DIR}/llm/mcp/README.md" --doc "${GUCEF_ROOT}/tools/gucefMcpLocalLlm/README.md:gucefMcpLocalLlm.md" \
        "${build_root}/gucef-mcp" "${dist_dir}/gucef-mcp" gucefMcpLocalLlm libdstorepluginJSONPARSER.so || exit 1
    as_builder install -m 755 "${K3S_DIR}/llm/clients/local-agent.sh" "${dist_dir}/gucef-mcp/bin/"
    as_builder "${SCRIPT_DIR}/stage.sh" \
        --doc "${K3S_DIR}/lablink/README.md" --doc "${GUCEF_ROOT}/tools/gucefLabLink/README.md:gucefLabLink.md" \
        "${build_root}/gucef-lablink" "${dist_dir}/gucef-lablink" gucefLabLink libcodecspluginMONOCYPHER.so \
        libdstorepluginJSONPARSER.so libtablecodecpluginPARQUET.so libdbpluginVFSTABLES.so || exit 1

    # the update service: in a package of its own (gucef-patching) and a release of its own (GUPPatchingService)
    build gucef-patching GUCEF_exe_GUPPatchingService GUPPatchingService dstorepluginJSONPARSER codecspluginMONOCYPHER \
        codecspluginZLIB vfspluginPATCHER vfspluginDRN
    as_builder "${SCRIPT_DIR}/stage.sh" \
        --doc "${GUCEF_ROOT}/tools/GUPPatchingService/README.md" \
        "${build_root}/gucef-patching" "${dist_dir}/gucef-patching" GUPPatchingService libdstorepluginJSONPARSER.so \
        libcodecspluginMONOCYPHER.so libcodecspluginZLIB.so libvfspluginPATCHER.so libvfspluginDRN.so || exit 1
    # the plugin list and the settings the service starts with beside it, as it looks for them
    as_builder install -m 644 "${GUCEF_ROOT}/tools/GUPPatchingService/config/GUPPatchingService_bootstrap.ini" "${dist_dir}/gucef-patching/bin/" || exit 1
    as_builder install -d -m 755 "${dist_dir}/gucef-patching/config" || exit 1
    as_builder install -m 644 "${GUCEF_ROOT}/tools/GUPPatchingService/config/GUPPatchingService.example.json" "${dist_dir}/gucef-patching/config/" || exit 1
    as_builder install -m 644 "${GUCEF_ROOT}/tools/GUPPatchingService/config/gup-patching.service.example" "${dist_dir}/gucef-patching/config/" || exit 1
    # the package is that release and the public key of the releases of this lab: the key is not part of the release
    as_builder rm -rf "${dist_dir}/gucef-patching-package"
    as_builder cp -a "${dist_dir}/gucef-patching" "${dist_dir}/gucef-patching-package" || exit 1
    if [ -n "${PUBLIC_KEY_FILE}" ] && [ -f "${PUBLIC_KEY_FILE}" ]; then
        as_builder install -m 644 "${PUBLIC_KEY_FILE}" "${dist_dir}/gucef-patching-package/release-key.pub" || exit 1
    fi

    # the programs that only the releases carry: the CI MCP client (no package: a checkout installs it)
    if [ "${STAGE_RELEASES}" = "true" ]; then
        build gucef-mcp-ci GUCEF_exe_gucefMcpCi gucefMcpCi dstorepluginJSONPARSER codecspluginZLIB
        as_builder "${SCRIPT_DIR}/stage.sh" \
            --doc "${K3S_DIR}/ci/mcp/README.md" --doc "${GUCEF_ROOT}/tools/gucefMcpCi/README.md:gucefMcpCi.md" \
            "${build_root}/gucef-mcp-ci" "${dist_dir}/gucef-mcp-ci" gucefMcpCi libdstorepluginJSONPARSER.so libcodecspluginZLIB.so || exit 1
    fi

    # the newest glibc the programs need, for the package dependencies
    glibc="$(find "${dist_dir}" -type f \( -path '*/bin/*' -o -name '*.so*' \) -exec "${OBJDUMP}" -T {} + 2>/dev/null | \
        grep -o 'GLIBC_[0-9.]*' | sed 's/GLIBC_//' | sort -uV | tail -1)"
    echo "${glibc}" > "${dist_dir}/glibc"

    # the system libraries of a staged program: "DEB-DEPENDS|RPM-REQUIRES", found from the libraries it links against
    system_dependencies() {
        local dir="$1" so path owner deb="" rpm="" own triplet
        own="$(ls "${dir}/lib")"
        triplet="$(multiarch_triplet "${arch}")"
        for so in $(find "${dir}" -type f \( -path '*/bin/*' -o -name '*.so*' \) -exec "${OBJDUMP}" -p {} + 2>/dev/null | awk '/NEEDED/ {print $2}' | sort -u); do
            echo "${own}" | grep -qx "${so}" && continue
            rpm="${rpm}, ${so}()(64bit)"
            [ "${so}" = "libc.so.6" ] && [ -n "${glibc}" ] && rpm="${rpm}, libc.so.6(GLIBC_${glibc})(64bit)"
            owner=""
            if command -v dpkg > /dev/null 2>&1; then
                for path in "/lib/${triplet}/${so}" "/usr/lib/${triplet}/${so}"; do
                    [ -e "${path}" ] || continue
                    for candidate in "${path}" "$(readlink -f "${path}")"; do
                        owner="$(dpkg -S "${candidate}" 2>/dev/null | head -1 | cut -d: -f1)"
                        [ -n "${owner}" ] && break 2
                    done
                done
            fi
            if [ -z "${owner}" ]; then
                echo "WARNING: no DEB package found for ${so} (${arch}); the DEB packages do not depend on it." >&2
                continue
            fi
            [ "${owner}" = "libc6" ] && [ -n "${glibc}" ] && owner="libc6 (>= ${glibc})"
            case ", ${deb}, " in *", ${owner}, "*) ;; *) deb="${deb}, ${owner}" ;; esac
        done
        echo "${deb#, }|${rpm#, }"
    }

    local name libraries source
    for name in gucef-mcp gucef-lablink gucef-patching; do
        echo "Packaging ${name} ${VERSION} (${arch})"
        source="${dist_dir}/${name}"
        [ "${name}" = "gucef-patching" ] && source="${dist_dir}/gucef-patching-package"
        libraries="$(system_dependencies "${source}")"
        as_builder cmake -S "${SCRIPT_DIR}/packaging" -B "${WORK_DIR}/package/${arch}/${name}" \
            -DGUCEF_PACKAGE="${name}" -DGUCEF_PACKAGE_VERSION="${VERSION}" -DGUCEF_PACKAGE_SOURCE="${source}" \
            -DGUCEF_PACKAGE_ARCH="${arch}" \
            "-DGUCEF_PACKAGE_DEB_LIBRARIES=${libraries%%|*}" "-DGUCEF_PACKAGE_RPM_LIBRARIES=${libraries#*|}" \
            -DGUCEF_PACKAGE_OUTPUT="${PACKAGES_DIR}" > "${LOG_DIR}/package-${name}-${arch}.log" 2>&1 &&
        ( cd "${WORK_DIR}/package/${arch}/${name}" && as_builder cpack >> "${LOG_DIR}/package-${name}-${arch}.log" 2>&1 )
        if [ $? -ne 0 ]; then
            tail -20 "${LOG_DIR}/package-${name}-${arch}.log"
            echo "ERROR: packaging ${name} (${arch}) failed, see ${LOG_DIR}/package-${name}-${arch}.log"
            exit 1
        fi
    done
}

if [ -n "${PACKAGES_FOR}" ]; then
    [ -n "${VERSION}" ] || { echo "ERROR: --packages-for needs --version"; exit 1; }
    program_packages "${PACKAGES_FOR}"
    exit 0
fi

# ---------------------------------------------------------------------------
# Checks
# ---------------------------------------------------------------------------
MISSING=()
for tool in cmake cpack ninja g++ strip objdump sha256sum; do
    command -v "${tool}" > /dev/null 2>&1 || MISSING+=("${tool}")
done
if [ ${#MISSING[@]} -gt 0 ]; then
    echo "ERROR: these are needed: ${MISSING[*]} (Ubuntu: sudo apt-get install cmake ninja-build build-essential binutils)"
    exit 1
fi
command -v rpmbuild > /dev/null 2>&1 || echo "NOTE: rpmbuild is not there, so no RPM packages (Ubuntu: sudo apt-get install rpm)."

ARCH_LIST=()
for arch in ${ARCHES//,/ }; do
    case "${arch}" in
        amd64|arm64) ;;
        *) echo "ERROR: unknown architecture ${arch}: amd64 or arm64"; exit 1 ;;
    esac
    if [ "${arch}" != "${HOST_ARCH}" ]; then
        if [ ! -f "${SCRIPT_DIR}/cross/${arch}.Dockerfile" ]; then
            echo "ERROR: ${arch} cannot be built on this ${HOST_ARCH} machine; build it on a ${arch} machine (--arch ${arch})."
            exit 1
        fi
        if ! as_builder docker info > /dev/null 2>&1; then
            echo "ERROR: ${arch} is cross compiled in a container: docker is needed, usable by ${BUILD_USER}, or leave ${arch} out (--arch ${HOST_ARCH})."
            exit 1
        fi
    fi
    ARCH_LIST+=("${arch}")
done

if [ -n "${WINDOWS_BIN}" ]; then
    WINDOWS_BIN="$(cd "${WINDOWS_BIN}" 2> /dev/null && pwd)"
    if [ -z "${WINDOWS_BIN}" ] || [ ! -f "${WINDOWS_BIN}/gucefLabLink.exe" ]; then
        echo "ERROR: --windows-bin needs the directory with gucefLabLink.exe and its DLLs of a Windows build."
        exit 1
    fi
    command -v makensis > /dev/null 2>&1 || echo "NOTE: makensis is not there, so windows/ gets a ZIP and no setup program (Ubuntu: sudo apt-get install nsis)."
fi

# the signed releases: both options, or none
if [ -n "${RELEASE_REPOSITORY}" ] || [ -n "${RELEASE_KEY}" ]; then
    if [ -z "${RELEASE_REPOSITORY}" ] || [ -z "${RELEASE_KEY}" ]; then
        echo "ERROR: --release-repository and --release-key go together: the directory of the releases and the private key file that signs them."
        echo "       PatchSetGenerator keygen --private-key FILE makes a key file."
        exit 1
    fi
    if [ ! -f "${RELEASE_KEY}" ]; then
        echo "ERROR: the release key ${RELEASE_KEY} is not there (PatchSetGenerator keygen --private-key ${RELEASE_KEY} makes it)."
        exit 1
    fi
    if [ -z "${PATCHSETGENERATOR}" ]; then
        for candidate in "${GUCEF_ROOT}"/common/bin/CBNINJA_PatchSetGenerator*/bin/PatchSetGenerator "$(command -v PatchSetGenerator 2>/dev/null)"; do
            [ -x "${candidate}" ] && { PATCHSETGENERATOR="${candidate}"; break; }
        done
    fi
    if [ -z "${PATCHSETGENERATOR}" ] || [ ! -x "${PATCHSETGENERATOR}" ]; then
        echo "NOTE: PatchSetGenerator is not built, so the signed releases are skipped. Build it:"
        echo "      cmake -G Ninja -S ${TARGETS_DIR}/GUCEF_exe_PatchSetGenerator -B ${GUCEF_ROOT}/common/bin/CBNINJA_PatchSetGenerator -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DCMAKE_POLICY_VERSION_MINIMUM=3.5"
        echo "      ninja -C ${GUCEF_ROOT}/common/bin/CBNINJA_PatchSetGenerator    (or pass --patchsetgenerator PATH)"
        RELEASE_REPOSITORY=""
    else
        STAGE_RELEASES=true
    fi
fi

# the public key of the releases, for the package gucef-patching: the file of keygen beside the key, else derived from the key
PUBLIC_KEY_OPTION=()
if [ -n "${RELEASE_KEY}" ]; then
    PUBLIC_KEY_FILE="${WORK_DIR}/release-key.pub"
    as_builder mkdir -p "${WORK_DIR}" || exit 1
    if [ -f "${RELEASE_KEY}.pub" ] && grep -qE '^[0-9a-fA-F]{64}$' "${RELEASE_KEY}.pub"; then
        as_builder cp "${RELEASE_KEY}.pub" "${PUBLIC_KEY_FILE}" || exit 1
    elif [ -n "${PATCHSETGENERATOR}" ] && [ -x "${PATCHSETGENERATOR}" ]; then
        as_builder rm -f "${PUBLIC_KEY_FILE}"
        as_builder env GUCEF_CONSOLE_LOGGER=none "${PATCHSETGENERATOR}" public-key --private-key "${RELEASE_KEY}" --public-key "${PUBLIC_KEY_FILE}" > /dev/null 2>&1
    fi
    if [ ! -s "${PUBLIC_KEY_FILE}" ] || ! grep -qE '^[0-9a-fA-F]{64}$' "${PUBLIC_KEY_FILE}"; then
        echo "ERROR: the public key of ${RELEASE_KEY} is not at hand (${RELEASE_KEY}.pub is missing and PatchSetGenerator public-key could not derive it)."
        exit 1
    fi
    PUBLIC_KEY_OPTION=(--public-key-file "${PUBLIC_KEY_FILE}")
fi

LAB_SECRET=""
if [ "${WITH_SECRET}" = "true" ]; then
    LAB_SECRET="$(as_root cat "${LAB_STATE_DIR}/secret" 2>/dev/null | tr -d '[:space:]')"
    if [ -z "${LAB_SECRET}" ]; then
        echo "ERROR: there is no lab secret in ${LAB_STATE_DIR} on this machine: run --with-secret on the cluster (lablink/install.sh made it)."
        exit 1
    fi
fi

as_builder mkdir -p "${LOG_DIR}" || exit 1
as_builder rm -rf "${PACKAGES_DIR}" "${WORK_DIR}/package" "${WORK_DIR}/dist"
VERSION="1.$(git -C "${GUCEF_ROOT}" rev-list --count HEAD 2>/dev/null || echo 0).$(date -u +%Y%m%d%H%M)"

# ---------------------------------------------------------------------------
# Packages
# ---------------------------------------------------------------------------
echo "Packaging gucef-k3s-scripts ${VERSION}"
as_builder cmake -S "${SCRIPT_DIR}/packaging" -B "${WORK_DIR}/package/all/gucef-k3s-scripts" \
    -DGUCEF_PACKAGE=gucef-k3s-scripts -DGUCEF_PACKAGE_VERSION="${VERSION}" -DGUCEF_PACKAGE_SOURCE="${K3S_DIR}" \
    -DGUCEF_PACKAGE_OUTPUT="${PACKAGES_DIR}" > "${LOG_DIR}/package-gucef-k3s-scripts.log" 2>&1 &&
( cd "${WORK_DIR}/package/all/gucef-k3s-scripts" && as_builder cpack >> "${LOG_DIR}/package-gucef-k3s-scripts.log" 2>&1 )
if [ $? -ne 0 ]; then
    tail -20 "${LOG_DIR}/package-gucef-k3s-scripts.log"
    echo "ERROR: packaging gucef-k3s-scripts failed, see ${LOG_DIR}/package-gucef-k3s-scripts.log"
    exit 1
fi

UNTESTED=()
for arch in "${ARCH_LIST[@]}"; do
    if [ "${arch}" = "${HOST_ARCH}" ]; then
        ( program_packages "${arch}" ) || exit 1
        continue
    fi
    image="gucef-cross-${arch}"
    echo "Preparing the ${arch} build container"
    if ! as_builder docker build -q -t "${image}" -f "${SCRIPT_DIR}/cross/${arch}.Dockerfile" "${SCRIPT_DIR}/cross" > "${LOG_DIR}/container-${arch}.log" 2>&1; then
        tail -20 "${LOG_DIR}/container-${arch}.log"
        echo "ERROR: the ${arch} build container failed, see ${LOG_DIR}/container-${arch}.log"
        exit 1
    fi
    test_option=()
    stage_option=()
    [ "${STAGE_RELEASES}" = "true" ] && stage_option=(--stage-releases)
    if [ "${SKIP_TESTS}" = "true" ]; then
        test_option=(--skip-tests)
    elif ! grep -qs '^enabled' "/proc/sys/fs/binfmt_misc/qemu-$(multiarch_triplet "${arch}" | cut -d- -f1)"; then
        echo "NOTE: this machine does not run ${arch} programs (Ubuntu: sudo apt-get install qemu-user-static), so the ${arch} tests are skipped."
        test_option=(--skip-tests)
        UNTESTED+=("${arch}")
    fi
    # the checkout read-only and the work directory at the same paths as here
    as_builder docker run --rm -u "${BUILD_UID}:$(id -g "${BUILD_USER}")" -e HOME=/tmp \
        -v "${GUCEF_ROOT}:${GUCEF_ROOT}:ro" -v "${WORK_DIR}:${WORK_DIR}" "${image}" \
        bash "${SCRIPT_DIR}/make-media.sh" --packages-for "${arch}" --work-dir "${WORK_DIR}" --version "${VERSION}" "${test_option[@]}" "${stage_option[@]}" "${PUBLIC_KEY_OPTION[@]}" \
        || exit 1
done

# ---------------------------------------------------------------------------
# Releases: one signed release per product and architecture, from the build outputs the packages were made of
# ---------------------------------------------------------------------------
PUBLISHED=()
if [ -n "${RELEASE_REPOSITORY}" ]; then
    mkdir -p "${RELEASE_REPOSITORY}" || { echo "ERROR: cannot write ${RELEASE_REPOSITORY}"; exit 1; }
    for arch in "${ARCH_LIST[@]}"; do
        case "${arch}" in amd64) platform="linux/x86_64" ;; arm64) platform="linux/aarch64" ;; esac
        # product id and the staged directory of its files
        for entry in gucef-lablink:gucef-lablink gucef-mcp:gucef-mcp gucefMcpCi:gucef-mcp-ci GUPPatchingService:gucef-patching; do
            product="${entry%%:*}"
            source_dir="${WORK_DIR}/dist/${arch}/${entry#*:}"
            if [ ! -d "${source_dir}" ]; then
                echo "ERROR: ${source_dir} is not there: the release of ${product} (${arch}) cannot be made."
                exit 1
            fi
            echo "Publishing ${product} ${VERSION} (${arch}) to ${RELEASE_REPOSITORY}, channel ${RELEASE_CHANNEL}-${arch}"
            if ! as_builder env GUCEF_CONSOLE_LOGGER=none "${PATCHSETGENERATOR}" publish --source "${source_dir}" --repository "${RELEASE_REPOSITORY}" \
                    --product "${product}" --channel "${RELEASE_CHANNEL}-${arch}" --private-key "${RELEASE_KEY}" --version "${VERSION}" \
                    --platform "${platform}" > "${LOG_DIR}/release-${product}-${arch}.log" 2>&1; then
                tail -20 "${LOG_DIR}/release-${product}-${arch}.log"
                echo "ERROR: publishing ${product} (${arch}) failed, see ${LOG_DIR}/release-${product}-${arch}.log"
                exit 1
            fi
            PUBLISHED+=("${product}/${RELEASE_CHANNEL}-${arch}")
        done
    done
    if [ -f "${RELEASE_KEY}.pub" ]; then
        if as_builder env GUCEF_CONSOLE_LOGGER=none "${PATCHSETGENERATOR}" verify-repo --repository "${RELEASE_REPOSITORY}" --public-key "${RELEASE_KEY}.pub" \
                > "${LOG_DIR}/release-verify.log" 2>&1; then
            echo "The repository ${RELEASE_REPOSITORY} verifies with ${RELEASE_KEY}.pub."
        else
            tail -20 "${LOG_DIR}/release-verify.log"
            echo "ERROR: the repository ${RELEASE_REPOSITORY} does not verify, see ${LOG_DIR}/release-verify.log"
            exit 1
        fi
    fi
fi

# ---------------------------------------------------------------------------
# Medium
# ---------------------------------------------------------------------------
MEDIUM_DIR="${TARGET}/gucef-lab"
if ! mkdir -p "${MEDIUM_DIR}/linux" "${MEDIUM_DIR}/docs/gucef-mcp" "${MEDIUM_DIR}/docs/gucef-lablink" 2> /dev/null; then
    echo "ERROR: cannot write ${MEDIUM_DIR}"
    exit 1
fi
rm -f "${MEDIUM_DIR}"/linux/*.deb "${MEDIUM_DIR}"/linux/*.rpm "${MEDIUM_DIR}/lab-secret" "${MEDIUM_DIR}/lablink.env"
cp "${PACKAGES_DIR}"/*.deb "${MEDIUM_DIR}/linux/" || exit 1
cp "${PACKAGES_DIR}"/*.rpm "${MEDIUM_DIR}/linux/" 2> /dev/null
cp "${SCRIPT_DIR}/medium-install.sh" "${MEDIUM_DIR}/install.sh"
cp "${SCRIPT_DIR}/medium-uninstall.sh" "${MEDIUM_DIR}/uninstall.sh"
echo "${VERSION}" > "${MEDIUM_DIR}/VERSION"
cp "${SCRIPT_DIR}/medium-README.txt" "${MEDIUM_DIR}/README.txt"
cp "${K3S_DIR}/llm/mcp/README.md" "${MEDIUM_DIR}/docs/gucef-mcp/README.md"
cp "${GUCEF_ROOT}/tools/gucefMcpLocalLlm/README.md" "${MEDIUM_DIR}/docs/gucef-mcp/gucefMcpLocalLlm.md"
cp "${K3S_DIR}/lablink/README.md" "${MEDIUM_DIR}/docs/gucef-lablink/README.md"
cp "${GUCEF_ROOT}/tools/gucefLabLink/README.md" "${MEDIUM_DIR}/docs/gucef-lablink/gucefLabLink.md"
chmod 755 "${MEDIUM_DIR}/install.sh" "${MEDIUM_DIR}/uninstall.sh" 2> /dev/null

# the lab link settings of this checkout that apply to every machine; the role, name and user are each machine's own
if [ -f "${K3S_DIR}/lablink/config.env" ]; then
    grep -vE '^[[:space:]]*(LAB_ROLE|LAB_CLUSTER_NAME|LAB_CLAUDE_USER)=' "${K3S_DIR}/lablink/config.env" > "${MEDIUM_DIR}/lablink.env"
    grep -qE '^[[:space:]]*LAB_' "${MEDIUM_DIR}/lablink.env" || rm -f "${MEDIUM_DIR}/lablink.env"
fi
if [ -n "${LAB_SECRET}" ]; then
    ( umask 077 && echo "${LAB_SECRET}" > "${MEDIUM_DIR}/lab-secret" )
fi
# the Windows setup program: the Windows build of the lab link packed with the installation scripts
rm -f "${MEDIUM_DIR}"/windows/gucefLabLink-*-setup.exe "${MEDIUM_DIR}"/windows/gucefLabLink-*-setup.zip "${MEDIUM_DIR}/windows/setup-with-lab-secret.cmd"
if [ -n "${WINDOWS_BIN}" ]; then
    echo "Packaging the Windows setup program from ${WINDOWS_BIN}"
    WINDOWS_WORK="${WORK_DIR}/package/windows"
    as_builder rm -rf "${WINDOWS_WORK}" "${WORK_DIR}/windows-installer"
    WINDOWS_PATCHING_OPTIONS=()
    [ -n "${WINDOWS_PATCHING_BIN}" ] && WINDOWS_PATCHING_OPTIONS+=("-DPATCHING_BIN_DIR=${WINDOWS_PATCHING_BIN}")
    [ -n "${WINDOWS_PATCHING_BIN}" ] && [ -n "${PUBLIC_KEY_FILE}" ] && WINDOWS_PATCHING_OPTIONS+=("-DRELEASE_PUBLIC_KEY=${PUBLIC_KEY_FILE}")
    if ${NO_WINDOWS_RUNNER}; then
        WINDOWS_PATCHING_OPTIONS+=("-DWITH_RUNNER=OFF")
    else
        WINDOWS_PATCHING_OPTIONS+=("-DWITH_RUNNER=ON")
        if [ -z "${WINDOWS_RUNNER_BIN}" ]; then
            RUNNER_CACHE="${WORK_DIR}/windows-runner"
            as_builder mkdir -p "${RUNNER_CACHE}"
            CACHED_RUNNER="${RUNNER_CACHE}/forgejo-runner-${WINDOWS_RUNNER_VERSION}-windows-amd64.exe"
            if [ -s "${CACHED_RUNNER}" ] && [ "$(head -c 2 "${CACHED_RUNNER}" 2>/dev/null)" = "MZ" ]; then
                WINDOWS_RUNNER_BIN="${CACHED_RUNNER}"
            elif command -v go > /dev/null 2>&1; then
                echo "Building forgejo-runner ${WINDOWS_RUNNER_VERSION} (windows/amd64) with Go"
                RUNNER_MAJOR="${WINDOWS_RUNNER_VERSION%%.*}"
                if as_builder env CGO_ENABLED=0 GOOS=windows GOARCH=amd64 GOBIN="${RUNNER_CACHE}/gobin" \
                    go install "code.forgejo.org/forgejo/runner/v${RUNNER_MAJOR}@v${WINDOWS_RUNNER_VERSION}" >> "${LOG_DIR}/package-windows.log" 2>&1; then
                    BUILT_RUNNER="${RUNNER_CACHE}/gobin/windows_amd64/runner.exe"
                    [ -f "${BUILT_RUNNER}" ] || BUILT_RUNNER="${RUNNER_CACHE}/gobin/runner.exe"
                    if [ -f "${BUILT_RUNNER}" ] && [ "$(head -c 2 "${BUILT_RUNNER}" 2>/dev/null)" = "MZ" ]; then
                        as_builder mv "${BUILT_RUNNER}" "${CACHED_RUNNER}"
                        WINDOWS_RUNNER_BIN="${CACHED_RUNNER}"
                    fi
                fi
            fi
            [ -n "${WINDOWS_RUNNER_BIN}" ] || echo "NOTE: forgejo-runner.exe is not bundled (install Go or pass --windows-runner-bin FILE); runner scripts are still included."
        fi
        [ -n "${WINDOWS_RUNNER_BIN}" ] && WINDOWS_PATCHING_OPTIONS+=("-DFORGEJO_RUNNER_BIN=${WINDOWS_RUNNER_BIN}")
    fi
    as_builder cmake -S "${K3S_DIR}/lablink/windows-installer" -B "${WINDOWS_WORK}" -DLABLINK_BIN_DIR="${WINDOWS_BIN}" "${WINDOWS_PATCHING_OPTIONS[@]}" \
        > "${LOG_DIR}/package-windows.log" 2>&1 &&
    as_builder cpack --config "${WINDOWS_WORK}/CPackConfig.cmake" -B "${WORK_DIR}/windows-installer" >> "${LOG_DIR}/package-windows.log" 2>&1
    if [ $? -ne 0 ]; then
        echo "ERROR: the Windows setup program could not be made, see ${LOG_DIR}/package-windows.log"
        exit 1
    fi
    mkdir -p "${MEDIUM_DIR}/windows" || exit 1
    cp "${WORK_DIR}"/windows-installer/gucefLabLink-*-setup.* "${MEDIUM_DIR}/windows/" || exit 1
    # with the lab secret on the medium: a launcher that gives it to the setup program (run as an administrator)
    if [ -n "${LAB_SECRET}" ]; then
        printf '%s\r\n' '@echo off' 'rem Runs the setup program with the lab secret of this medium: the machine links without approval.' \
            'set /p LAB_SECRET=<"%~dp0..\lab-secret"' \
            'for %%f in ("%~dp0gucefLabLink-*-setup.exe") do "%%f" /SECRET=%LAB_SECRET%' > "${MEDIUM_DIR}/windows/setup-with-lab-secret.cmd"
    fi
fi
( cd "${MEDIUM_DIR}" && find . -type f ! -name SHA256SUMS -printf '%P\n' | sort | xargs sha256sum > SHA256SUMS )
# one file to copy to another machine, named by its version and unpacking to gucef-lab-<version>; older ones next to it go
ARCHIVE="${TARGET}/gucef-lab-${VERSION}.tar.gz"
rm -f "${TARGET}"/gucef-lab-*.tar.gz "${TARGET}/gucef-lab.tar.gz"
tar -C "${TARGET}" --transform "s,^gucef-lab,gucef-lab-${VERSION}," -czf "${ARCHIVE}" gucef-lab || { echo "ERROR: cannot write ${ARCHIVE}"; exit 1; }
[ "$(id -u)" -eq 0 ] && [ "${BUILD_USER}" != "root" ] && chown -R "${BUILD_USER}" "${MEDIUM_DIR}" "${ARCHIVE}" 2> /dev/null
sync

echo ""
echo "Install medium ${VERSION} in ${MEDIUM_DIR}, and as one file: ${ARCHIVE}"
( cd "${MEDIUM_DIR}" && find . -type f -printf '  %P\n' | sort )
for arch in "${ARCH_LIST[@]}"; do
    echo "${arch}: built on glibc $(cat "${WORK_DIR}/dist/${arch}/glibc" 2>/dev/null): for Linux distributions with that glibc or newer."
done
[ ${#UNTESTED[@]} -gt 0 ] && echo "Not tested: ${UNTESTED[*]}."
if [ ${#PUBLISHED[@]} -gt 0 ]; then
    echo "Signed releases ${VERSION} in ${RELEASE_REPOSITORY}: ${PUBLISHED[*]}"
    echo "The hub shares them with: gucefLabLink --patch-repository ${RELEASE_REPOSITORY}"
fi
echo "On a machine of the lab network:  sudo bash <where the medium is mounted>/gucef-lab/install.sh"
if [ -n "${LAB_SECRET}" ]; then
    echo "The medium holds the lab secret: machines link without approval. Keep it like a key; delete lab-secret from it when done."
else
    echo "Without the lab secret on it, install.sh asks for it; a machine without it waits for approval on the cluster."
fi
exit 0
