#!/bin/bash
# ---------------------------------------------------------------------------
# Where the image scripts keep their builds and sources. Sourced by the build-image.sh scripts, not executed.
#
# Sets BUILD_CACHE_ROOT to the first of:
#   1. BUILD_CACHE_DIR of the environment
#   2. BUILD_CACHE_DIR of ../config.env (config.env.example)
#   3. ${XDG_CACHE_HOME:-~/.cache}
# On a k3s node give it a disk other than that of the system: when that one fills up, k3s stops pods and removes images.
# A folder that was asked for and cannot be used (a disk that is not mounted) is an error, never a reason to build on the
# system disk after all.
# ---------------------------------------------------------------------------

BUILD_CACHE_ROOT="${BUILD_CACHE_DIR:-}"
if [ -z "${BUILD_CACHE_ROOT}" ] && [ -f "$(dirname "${BASH_SOURCE[0]}")/../config.env" ]; then
    BUILD_CACHE_ROOT="$(sed 's/\r//' "$(dirname "${BASH_SOURCE[0]}")/../config.env" | grep -E '^BUILD_CACHE_DIR=' | tail -n 1 | cut -d= -f2-)"
fi
if [ -z "${BUILD_CACHE_ROOT}" ]; then
    BUILD_CACHE_ROOT="${XDG_CACHE_HOME:-${HOME}/.cache}"
elif [[ "${BUILD_CACHE_ROOT}" != /* ]] || [ ! -d "${BUILD_CACHE_ROOT}" ] || [ ! -w "${BUILD_CACHE_ROOT}" ]; then
    echo "ERROR: BUILD_CACHE_DIR '${BUILD_CACHE_ROOT}' is not a folder $(id -un) can write to. Is its disk mounted?" >&2
    exit 1
fi
