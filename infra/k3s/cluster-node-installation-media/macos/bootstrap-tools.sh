#!/bin/bash
# Makes sure the build tools of the macOS scripts are there, without Homebrew and without administrator rights: a tool that is
# missing (or too old) is downloaded, checked against the checksum its publisher gives, unpacked into the tools directory and
# used from there. A tool that is on the PATH and recent enough is used as it is. Safe to run again and in parallel.
#
# Usage: bootstrap-tools.sh [--print-path] TOOL...
#   TOOL            compiler  the Xcode command line tools: only checked (a window of macOS installs them, see the message)
#                   cmake     CMake
#                   go        Go (builds the Forgejo runner)
#                   node      Node.js (the actions of the workflows, such as checkout, run on it)
#                   ccache    ccache (a build reuses the object files of earlier builds, projects/CI/scripts/ci_cell.sh)
#                   conan     Conan 2 (the Conan packages, projects/CI/scripts/ci_conan.sh): a virtual environment of python3
#   --print-path    print, on standard output, the directories to put in front of PATH for the tools asked for (empty when none
#                   is needed); all messages go to standard error. Use:
#                       TOOLS_PATH="$(bootstrap-tools.sh --print-path compiler cmake)" || exit 1
#                       PATH="${TOOLS_PATH:+${TOOLS_PATH}:}${PATH}"
# Settings (environment):
#   GUCEF_LAB_TOOLS   the tools directory, default ~/Library/Application Support/gucef-lab-tools
#   CMAKE_VERSION     default 4.5.2          GUCEF_CMAKE_MIN   the oldest CMake taken from the PATH, default 3.20
#   GO_VERSION        default 1.27.5         GUCEF_GO_MIN      the oldest Go taken from the PATH, default 1.21 (newer Go
#                                            downloads the toolchain a module asks for)
#   NODE_VERSION      default 26.15.1        GUCEF_NODE_MIN    the oldest Node taken from the PATH, default 20
#   CONAN_VERSION     default 2.36.0         a Conan 2 on the PATH is taken as it is
#   CCACHE_VERSION    default 4.14.4         CCACHE_SHA256     the checksum of its darwin archive (ccache publishes none as
#                                            a file: needed with another CCACHE_VERSION)
# Exit codes: 0 all there, 1 a tool could not be made available (the message says what to do).

TOOLS_DIR="${GUCEF_LAB_TOOLS:-${HOME}/Library/Application Support/gucef-lab-tools}"
CMAKE_VERSION="${CMAKE_VERSION:-4.5.2}"
GO_VERSION="${GO_VERSION:-1.27.5}"
CMAKE_MIN="${GUCEF_CMAKE_MIN:-3.20}"
GO_MIN="${GUCEF_GO_MIN:-1.21}"
NODE_VERSION="${NODE_VERSION:-26.15.1}"
NODE_MIN="${GUCEF_NODE_MIN:-20}"
CONAN_VERSION="${CONAN_VERSION:-2.36.0}"
CCACHE_PINNED_VERSION="4.14.4"
CCACHE_VERSION="${CCACHE_VERSION:-${CCACHE_PINNED_VERSION}}"
if [ "${CCACHE_VERSION}" = "${CCACHE_PINNED_VERSION}" ]; then
    CCACHE_SHA256="${CCACHE_SHA256:-de1429cbcd37d761c5b01153aa99f6f7df7b9a6796d0bd6661bea72782954c72}"
fi

say() { echo "$*" >&2; }
fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

[ "$(uname -s)" = "Darwin" ] || fail "this makes the build tools of a Mac"
case "$(uname -m)" in
    arm64|aarch64) GO_ARCH="arm64"; NODE_ARCH="arm64" ;;
    x86_64) GO_ARCH="amd64"; NODE_ARCH="x64" ;;
    *) fail "unknown architecture $(uname -m)" ;;
esac

PRINT_PATH=false
TOOLS=()
while [ $# -gt 0 ]; do
    case "$1" in
        --print-path) PRINT_PATH=true ;;
        -h|--help) sed -n '2,/^# Exit codes/p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'; exit 0 ;;
        compiler|cmake|go|node|ccache|conan) TOOLS+=("$1") ;;
        *) fail "unknown argument: $1" "Tools: compiler cmake go node ccache conan" ;;
    esac
    shift
done
[ ${#TOOLS[@]} -gt 0 ] || fail "no tool asked for" "Tools: compiler cmake go node ccache conan"

# version_ge A B: A >= B for dotted numbers
version_ge()
{
    local IFS=.
    local -a a=($1) b=($2)
    local i x y
    for i in 0 1 2; do
        x="${a[$i]:-0}"; y="${b[$i]:-0}"
        [ "${x}" -gt "${y}" ] 2>/dev/null && return 0
        [ "${x}" -lt "${y}" ] 2>/dev/null && return 1
    done
    return 0
}

# download URL FILE: retries, fails on an HTTP error
download()
{
    say "Downloading $1"
    curl -fsSL --retry 3 --retry-delay 3 --connect-timeout 20 -o "$2" "$1" >&2 && [ -s "$2" ]
}

# fetch_text URL: the text of a small file
fetch_text()
{
    curl -fsSL --retry 3 --retry-delay 3 --connect-timeout 20 "$1" 2>/dev/null
}

# unpack ARCHIVE FINAL_DIR SUBDIR: unpacks next to FINAL_DIR and moves it into place in one step, so a second run or a
# run that was cut off never sees half a tool
unpack()
{
    local archive="$1" final="$2" sub="$3"
    local staging="${final}.new.$$"
    rm -rf "${staging:?}"
    mkdir -p "${staging}" || return 1
    tar -xzf "${archive}" -C "${staging}" || { rm -rf "${staging:?}"; return 1; }
    [ -d "${staging}/${sub}" ] || { rm -rf "${staging:?}"; return 1; }
    if [ -d "${final}" ]; then rm -rf "${staging:?}"; return 0; fi    # another run was first
    mv "${staging}/${sub}" "${final}" || { rm -rf "${staging:?}"; return 1; }
    rm -rf "${staging:?}"
}

# verify FILE CHECKSUM
verify()
{
    local actual
    actual="$(shasum -a 256 "$1" | cut -d' ' -f1)"
    [ "${actual}" = "$2" ]
}

DL_DIR="${TOOLS_DIR}/downloads"
ADD_PATH=""
add_path() { ADD_PATH="${ADD_PATH:+${ADD_PATH}:}$1"; }

ensure_compiler()
{
    if ! xcode-select -p >/dev/null 2>&1 || ! command -v clang++ >/dev/null 2>&1; then
        fail "the Xcode command line tools are not installed" "Run  xcode-select --install  at the Mac (a window asks for a confirmation and installs them, a few minutes), then run this again."
    fi
    # a compile that works: catches an unaccepted licence and a broken installation
    local probe out
    probe="$(mktemp -d)" || fail "cannot make a temporary directory"
    printf 'int main() { return 0; }\n' > "${probe}/t.cpp"
    if ! out="$(clang++ "${probe}/t.cpp" -o "${probe}/t" 2>&1)"; then
        rm -rf "${probe:?}"
        fail "the C++ compiler does not work: ${out}" "If it names a licence: sudo xcodebuild -license accept (administrator). Otherwise reinstall the tools: sudo rm -rf /Library/Developer/CommandLineTools; xcode-select --install"
    fi
    rm -rf "${probe:?}"
}

ensure_cmake()
{
    local have
    have="$(cmake --version 2>/dev/null | head -n 1 | grep -Eo '[0-9]+\.[0-9]+(\.[0-9]+)?' | head -n 1)"
    if [ -n "${have}" ] && version_ge "${have}" "${CMAKE_MIN}"; then return 0; fi
    local home="${TOOLS_DIR}/cmake-${CMAKE_VERSION}"
    local bin="${home}/CMake.app/Contents/bin"
    if [ ! -x "${bin}/cmake" ]; then
        say "CMake ${CMAKE_MIN} or newer is not on this Mac: installing CMake ${CMAKE_VERSION} into ${TOOLS_DIR}"
        mkdir -p "${DL_DIR}" || fail "cannot make ${DL_DIR}"
        local name="cmake-${CMAKE_VERSION}-macos-universal.tar.gz"
        local base="https://github.com/Kitware/CMake/releases/download/v${CMAKE_VERSION}"
        local sum
        sum="$(fetch_text "${base}/cmake-${CMAKE_VERSION}-SHA-256.txt" | awk -v n="${name}" '$2 == n { print $1 }')"
        [ -n "${sum}" ] || fail "the checksum of ${name} could not be fetched" "Is ${base} reachable from this Mac? Is CMAKE_VERSION=${CMAKE_VERSION} a version that exists?"
        local file="${DL_DIR}/${name}"
        if [ ! -f "${file}" ] || ! verify "${file}" "${sum}"; then
            download "${base}/${name}" "${file}" || fail "downloading ${name} failed"
            verify "${file}" "${sum}" || { rm -f "${file:?}"; fail "the download of ${name} does not match its checksum" "Run this again; if it repeats, the connection changes the file."; }
        fi
        unpack "${file}" "${home}" "cmake-${CMAKE_VERSION}-macos-universal" || fail "unpacking ${name} failed"
        "${bin}/cmake" --version >/dev/null 2>&1 || fail "the CMake that was installed does not run" "Remove ${home} and run this again."
    fi
    add_path "${bin}"
}

ensure_go()
{
    local have
    have="$(go version 2>/dev/null | grep -Eo 'go[0-9]+\.[0-9]+(\.[0-9]+)?' | head -n 1)"
    have="${have#go}"
    if [ -n "${have}" ] && version_ge "${have}" "${GO_MIN}"; then return 0; fi
    local home="${TOOLS_DIR}/go-${GO_VERSION}"
    if [ ! -x "${home}/bin/go" ]; then
        say "Go ${GO_MIN} or newer is not on this Mac: installing Go ${GO_VERSION} into ${TOOLS_DIR}"
        mkdir -p "${DL_DIR}" || fail "cannot make ${DL_DIR}"
        local name="go${GO_VERSION}.darwin-${GO_ARCH}.tar.gz"
        local sum
        sum="$(fetch_text "https://dl.google.com/go/${name}.sha256" | tr -d '[:space:]')"
        printf '%s' "${sum}" | grep -Eq '^[0-9a-f]{64}$' || fail "the checksum of ${name} could not be fetched" "Is dl.google.com reachable from this Mac? Is GO_VERSION=${GO_VERSION} a version that exists?"
        local file="${DL_DIR}/${name}"
        if [ ! -f "${file}" ] || ! verify "${file}" "${sum}"; then
            download "https://dl.google.com/go/${name}" "${file}" || fail "downloading ${name} failed"
            verify "${file}" "${sum}" || { rm -f "${file:?}"; fail "the download of ${name} does not match its checksum" "Run this again; if it repeats, the connection changes the file."; }
        fi
        unpack "${file}" "${home}" "go" || fail "unpacking ${name} failed"
        "${home}/bin/go" version >/dev/null 2>&1 || fail "the Go that was installed does not run" "Remove ${home} and run this again."
    fi
    add_path "${home}/bin"
}

ensure_node()
{
    local have
    have="$(node --version 2>/dev/null | grep -Eo '[0-9]+\.[0-9]+\.[0-9]+' | head -n 1)"
    if [ -n "${have}" ] && version_ge "${have}" "${NODE_MIN}"; then return 0; fi
    local dir="node-v${NODE_VERSION}-darwin-${NODE_ARCH}"
    local home="${TOOLS_DIR}/${dir}"
    if [ ! -x "${home}/bin/node" ]; then
        say "Node.js ${NODE_MIN} or newer is not on this Mac: installing Node.js ${NODE_VERSION} into ${TOOLS_DIR}"
        mkdir -p "${DL_DIR}" || fail "cannot make ${DL_DIR}"
        local name="${dir}.tar.gz"
        local base="https://nodejs.org/dist/v${NODE_VERSION}"
        local sum
        sum="$(fetch_text "${base}/SHASUMS256.txt" | awk -v n="${name}" '$2 == n { print $1 }')"
        [ -n "${sum}" ] || fail "the checksum of ${name} could not be fetched" "Is ${base} reachable from this Mac? Is NODE_VERSION=${NODE_VERSION} a version that exists?"
        local file="${DL_DIR}/${name}"
        if [ ! -f "${file}" ] || ! verify "${file}" "${sum}"; then
            download "${base}/${name}" "${file}" || fail "downloading ${name} failed"
            verify "${file}" "${sum}" || { rm -f "${file:?}"; fail "the download of ${name} does not match its checksum" "Run this again; if it repeats, the connection changes the file."; }
        fi
        unpack "${file}" "${home}" "${dir}" || fail "unpacking ${name} failed"
        "${home}/bin/node" --version >/dev/null 2>&1 || fail "the Node.js that was installed does not run" "Remove ${home} and run this again."
    fi
    add_path "${home}/bin"
}

ensure_ccache()
{
    # any ccache on the PATH does: the options used are old ones
    command -v ccache >/dev/null 2>&1 && return 0
    local dir="ccache-${CCACHE_VERSION}-darwin"
    local home="${TOOLS_DIR}/${dir}"
    if [ ! -x "${home}/ccache" ]; then
        say "ccache is not on this Mac: installing ccache ${CCACHE_VERSION} into ${TOOLS_DIR}"
        [ -n "${CCACHE_SHA256:-}" ] || fail "no checksum for ccache ${CCACHE_VERSION}" "Set CCACHE_SHA256 to the sha256 of ${dir}.tar.gz"
        mkdir -p "${DL_DIR}" || fail "cannot make ${DL_DIR}"
        local name="${dir}.tar.gz"
        local base="https://github.com/ccache/ccache/releases/download/v${CCACHE_VERSION}"
        local file="${DL_DIR}/${name}"
        if [ ! -f "${file}" ] || ! verify "${file}" "${CCACHE_SHA256}"; then
            download "${base}/${name}" "${file}" || fail "downloading ${name} failed"
            verify "${file}" "${CCACHE_SHA256}" || { rm -f "${file:?}"; fail "the download of ${name} does not match its checksum" "Run this again; if it repeats, the connection changes the file."; }
        fi
        unpack "${file}" "${home}" "${dir}" || fail "unpacking ${name} failed"
        "${home}/ccache" --version >/dev/null 2>&1 || fail "the ccache that was installed does not run" "Remove ${home} and run this again."
    fi
    add_path "${home}"
}

ensure_conan()
{
    local have
    have="$(conan --version 2>/dev/null | grep -Eo '[0-9]+\.[0-9]+\.[0-9]+' | head -n 1)"
    if [ -n "${have}" ] && version_ge "${have}" "2.0"; then return 0; fi
    local home="${TOOLS_DIR}/conan-${CONAN_VERSION}"
    if [ ! -x "${home}/bin/conan" ]; then
        command -v python3 >/dev/null 2>&1 || fail "python3 is missing: Conan needs it" "It is part of the Xcode command line tools: xcode-select --install"
        say "Conan 2 is not on this Mac: installing Conan ${CONAN_VERSION} into ${TOOLS_DIR}"
        # a virtual environment holds the paths it was made at, so it is made in place; 'bin/conan' exists once it is whole
        rm -rf "${home:?}"
        mkdir -p "${TOOLS_DIR}" || fail "cannot make ${TOOLS_DIR}"
        python3 -m venv "${home}" >&2 || fail "python3 -m venv failed for ${home}"
        "${home}/bin/python3" -m pip install --quiet --disable-pip-version-check "conan==${CONAN_VERSION}" >&2 \
            || { rm -rf "${home:?}"; fail "installing Conan ${CONAN_VERSION} failed" "Is pypi.org reachable from this Mac?"; }
        "${home}/bin/conan" --version >/dev/null 2>&1 || { rm -rf "${home:?}"; fail "the Conan that was installed does not run"; }
    fi
    # only conan goes on the PATH, not the python of the environment
    mkdir -p "${home}/path" && ln -sf "${home}/bin/conan" "${home}/path/conan" || fail "cannot make ${home}/path"
    add_path "${home}/path"
}

for tool in "${TOOLS[@]}"; do
    case "${tool}" in
        compiler) ensure_compiler ;;
        cmake) ensure_cmake ;;
        go) ensure_go ;;
        node) ensure_node ;;
        ccache) ensure_ccache ;;
        conan) ensure_conan ;;
    esac
done
${PRINT_PATH} && printf '%s' "${ADD_PATH}"
exit 0
