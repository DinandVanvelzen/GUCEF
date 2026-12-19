#!/bin/bash
# Stages a program of a macOS build with the libraries it needs, the macOS counterpart of ../stage.sh.
#
# Usage: stage.sh [--doc FILE[:NAME]]... BUILD_DIR STAGE_DIR PROGRAM [LIBRARY.dylib ...]
#   BUILD_DIR    a build tree with bin/ and lib/
#   STAGE_DIR    gets bin/PROGRAM, lib/ with the named libraries and every library of the build tree they and the
#                program need (found with otool -L, @rpath entries), and the documents
# The files are stripped and signed again: macOS on Apple silicon does not run a binary without a valid signature. They are signed
# with the identity in GUCEF_MACOS_CODESIGN_IDENTITY (a "Developer ID Application: ..." certificate of the keychain, with the hardened
# runtime and a timestamp, as notarization needs); empty or not set: ad hoc, which runs on this Mac and on those that trust the medium.

DOCS=()
while [ "${1#--}" != "$1" ]; do
    case "$1" in
        --doc) DOCS+=("$2"); shift 2 ;;
        *) echo "Unknown option: $1" >&2; exit 2 ;;
    esac
done
if [ $# -lt 3 ]; then
    echo "Usage: $0 [--doc FILE[:NAME]]... BUILD_DIR STAGE_DIR PROGRAM [LIBRARY.dylib ...]" >&2
    exit 2
fi
BUILD_DIR="$1"; STAGE_DIR="$2"; PROGRAM="$3"; shift 3

[ -x "${BUILD_DIR}/bin/${PROGRAM}" ] || { echo "ERROR: ${BUILD_DIR}/bin/${PROGRAM} is not there" >&2; exit 1; }
rm -rf "${STAGE_DIR}"
mkdir -p "${STAGE_DIR}/bin" "${STAGE_DIR}/lib"
cp "${BUILD_DIR}/bin/${PROGRAM}" "${STAGE_DIR}/bin/${PROGRAM}"

SEEN=" "
# copy_library NAME: the library NAME of the build tree and, recursively, what it needs. Libraries of the system are skipped.
copy_library()
{
    local name="$1" source dep
    case "${SEEN}" in *" ${name} "*) return 0 ;; esac
    SEEN="${SEEN}${name} "
    source=""
    for dir in "${BUILD_DIR}/lib" "${BUILD_DIR}/bin"; do
        [ -e "${dir}/${name}" ] && { source="${dir}/${name}"; break; }
    done
    if [ -z "${source}" ]; then
        echo "WARNING: ${name} is not in ${BUILD_DIR}/lib: expected to be a library of the system" >&2
        return 0
    fi
    cp -L "${source}" "${STAGE_DIR}/lib/${name}"
    for dep in $(otool -L "${source}" | awk 'NR>1 && $1 ~ /^@rpath\// { sub("@rpath/", "", $1); print $1 }'); do
        copy_library "${dep}"
    done
}

for dep in $(otool -L "${BUILD_DIR}/bin/${PROGRAM}" | awk 'NR>1 && $1 ~ /^@rpath\// { sub("@rpath/", "", $1); print $1 }'); do
    copy_library "${dep}"
done
for library in "$@"; do
    copy_library "${library}"
done

# the libraries find each other in lib/, the program finds lib/ beside bin/
for file in "${STAGE_DIR}"/lib/*.dylib; do
    [ -e "${file}" ] || continue
    otool -l "${file}" | grep -q "@loader_path" || install_name_tool -add_rpath "@loader_path" "${file}" 2>/dev/null
done
otool -l "${STAGE_DIR}/bin/${PROGRAM}" | grep -q "@loader_path/../lib" || install_name_tool -add_rpath "@loader_path/../lib" "${STAGE_DIR}/bin/${PROGRAM}" 2>/dev/null

strip -x "${STAGE_DIR}/bin/${PROGRAM}" 2>/dev/null
for file in "${STAGE_DIR}"/lib/*.dylib; do
    [ -e "${file}" ] || continue
    strip -x "${file}" 2>/dev/null
done
SIGN_ARGS=( -s - --force )
[ -n "${GUCEF_MACOS_CODESIGN_IDENTITY}" ] && SIGN_ARGS=( -s "${GUCEF_MACOS_CODESIGN_IDENTITY}" --force --options runtime --timestamp )
# The program has a fixed identifier: macOS keeps the permission to use the local network (System Settings, Privacy & Security,
# Local Network) under it. The default identifier of an ad hoc signature is a hash that changes with every build, so every
# version would ask again, and a program started by launchd is blocked from the lab network until it is allowed.
codesign "${SIGN_ARGS[@]}" --identifier "org.gucef.${PROGRAM}" "${STAGE_DIR}/bin/${PROGRAM}" >/dev/null 2>&1 || { echo "ERROR: could not sign ${STAGE_DIR}/bin/${PROGRAM}" >&2; exit 1; }
for file in "${STAGE_DIR}"/lib/*.dylib; do
    [ -e "${file}" ] || continue
    codesign "${SIGN_ARGS[@]}" "${file}" >/dev/null 2>&1 || { echo "ERROR: could not sign ${file}" >&2; exit 1; }
done

for entry in "${DOCS[@]}"; do
    path="${entry%%:*}"; docname="${entry#*:}"
    [ "${docname}" = "${entry}" ] && docname="$(basename "${path}")"
    cp "${path}" "${STAGE_DIR}/${docname}"
done
chmod -R a+rX,go-w "${STAGE_DIR}"
echo "Staged ${PROGRAM}: $(ls "${STAGE_DIR}/lib" | wc -l | tr -d ' ') libraries in ${STAGE_DIR}"
