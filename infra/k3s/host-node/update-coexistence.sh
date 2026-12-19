#!/bin/bash
# ---------------------------------------------------------------------------
# Lets the install scripts of the lab products (lablink/install.sh, llm/mcp/install.sh, ci/mcp/install.sh,
# also when a package runs them with --upgrade) share one install root with GUPPatchingService, the update
# service (tools/GUPPatchingService), which can update the same products from signed releases. It is sourced,
# not run.
#
# The two worlds, below one install root /opt/<name>:
#
#   package    /opt/<name>/<12 hex digits>/  one directory per version, and "current", a symbolic link to the active one
#   service    /opt/<name>/current/          the active release as a real directory, earlier ones in versions/<sequence>/
#              versions/external-<time>/     a copy of an install of the package that the service replaced
#              /opt/<name>/.patch/           its journal, stage and install state
#
# The names never meet: a version directory of the package is 12 hex digits, never "current", "versions" or ".patch".
# What decides who may change the active release is the lock file /opt/<name>/.update.lock:
#
#   - gucef_update_lock takes it (flock, the same lock the service takes) and keeps it until the script ends, so
#     the install and the restart of the service that follows are never done while the update service applies a
#     release, and the update service never starts an apply while a script has the install. Whoever comes second
#     waits (the script: up to GUCEF_UPDATE_LOCK_WAIT seconds, default 600; the service tries again on its next tick)
#   - gucef_make_room_for_link: where the update service put "current" as a directory, it goes to
#     versions/package-<time> so the link of the package can take its place; the service finds the link at its next
#     check and takes that install as its baseline (it never deletes what it did not install)
#   - gucef_prune_versions keeps the newest versions of the package layout and touches nothing else: not "versions",
#     not ".patch"
# ---------------------------------------------------------------------------

GUCEF_UPDATE_LOCK_FD=""

# gucef_update_lock ROOT NAME [WAIT_SECONDS]
gucef_update_lock() {
    local root="$1" name="$2" wait="${3:-${GUCEF_UPDATE_LOCK_WAIT:-600}}"
    [ -n "${GUCEF_UPDATE_LOCK_FD}" ] && return 0
    install -d -m 755 "${root}" || return 1
    if ! command -v flock > /dev/null 2>&1; then
        echo "WARNING: flock is not installed: ${name} cannot keep out the update service (GUPPatchingService) while it changes ${root}."
        return 0
    fi
    [ -e "${root}/.update.lock" ] || ( umask 077; : >> "${root}/.update.lock" ) || return 1
    exec {GUCEF_UPDATE_LOCK_FD}>> "${root}/.update.lock" || return 1
    if ! flock -w "${wait}" "${GUCEF_UPDATE_LOCK_FD}"; then
        echo "ERROR: the update service (GUPPatchingService) or another install is changing ${root} and did not finish within ${wait} seconds."
        echo "       Nothing was changed. Run this again when it is done (the lock file is ${root}/.update.lock)."
        exec {GUCEF_UPDATE_LOCK_FD}>&-
        GUCEF_UPDATE_LOCK_FD=""
        return 1
    fi
    return 0
}

# gucef_make_room_for_link ROOT: "current" as a directory (the update service made it) goes to versions/package-<time>
gucef_make_room_for_link() {
    local root="$1" base kept count=1
    [ -d "${root}/current" ] && [ ! -L "${root}/current" ] || return 0
    base="${root}/versions/package-$(date -u +%Y%m%d%H%M%S)"
    kept="${base}"
    # two in the same second: each keeps a directory of its own
    while [ -e "${kept}" ]; do count=$(( count + 1 )); kept="${base}-${count}"; done
    install -d -m 755 "${root}/versions" || return 1
    mv -T "${root}/current" "${kept}" || return 1
    echo "The update service had installed ${root}/current as a directory: it is kept as ${kept}."
    return 0
}

# gucef_prune_versions ROOT KEEP VERSION_IN_USE: the oldest version directories of the package layout go
gucef_prune_versions() {
    local root="$1" keep="$2" in_use="$3" old name
    ls -1dt "${root}"/*/ 2>/dev/null | while read -r old; do
        name="$(basename "${old}")"
        [[ "${name}" =~ ^[0-9a-f]{12}$ ]] && echo "${old}"
    done | tail -n +$(( keep + 1 )) | while read -r old; do
        name="$(basename "${old}")"
        [ "${name}" = "${in_use}" ] && continue
        rm -rf "${old}"
    done
    # what the script moved aside from the update service: the newest ones stay
    ls -1dt "${root}"/versions/package-* 2>/dev/null | tail -n +$(( keep + 1 )) | while read -r old; do
        rm -rf "${old}"
    done
    return 0
}
