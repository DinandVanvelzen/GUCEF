#!/bin/bash
# Removes the Forgejo Actions runner of this Mac that runner/macos/setup.sh installed: stops and unloads the launchd agent
# and deletes its plist. The registration and the work directory stay, so a later setup.sh run takes the same runner
# again; the runner entry in Forgejo stays until it is deleted in the web interface (Site administration, Actions, Runners).
#
# Usage: runner/macos/uninstall.sh [--purge] [--dry-run]
#   --purge      also deletes the settings directory (configuration, registration, work directory) and the logs.
#   --dry-run    prints what would be done and changes nothing.

AGENT_LABEL="org.gucef.forgejo-runner"
BASE_DIR="${FORGEJO_RUNNER_MACOS_DIR:-${HOME}/Library/Application Support/gucef-forgejo-runner}"
LOG_DIR="${HOME}/Library/Logs/gucef-forgejo-runner"
AGENT_DIR="${FORGEJO_RUNNER_MACOS_AGENT_DIR:-${HOME}/Library/LaunchAgents}"
PLIST="${AGENT_DIR}/${AGENT_LABEL}.plist"
DOMAIN="gui/$(id -u)"

PURGE=false
DRY_RUN=false
while [ $# -gt 0 ]; do
    case "$1" in
        --purge) PURGE=true ;;
        --dry-run) DRY_RUN=true ;;
        -h|--help) sed -n '2,/^#   --dry-run/p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "Unknown argument: $1" >&2; echo "Usage: $0 [--purge] [--dry-run]" >&2; exit 2 ;;
    esac
    shift
done

[ "$(uname -s)" = "Darwin" ] || { echo "ERROR: this script removes the runner from macOS" >&2; exit 1; }
[ "$(id -u)" -ne 0 ] || { echo "ERROR: run this as the user the runner was installed for, not as root" >&2; exit 1; }

run()
{
    if ${DRY_RUN}; then echo "+ $*" >&2; else "$@"; fi
}

if launchctl print "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1; then
    echo "Unloading ${AGENT_LABEL}"
    run launchctl bootout "${DOMAIN}/${AGENT_LABEL}"
fi
[ -f "${PLIST}" ] && { echo "Removing ${PLIST}"; run rm -f "${PLIST}"; }
if ${PURGE}; then
    echo "Removing ${BASE_DIR} and ${LOG_DIR}"
    run rm -rf "${BASE_DIR}" "${LOG_DIR}"
else
    echo "Kept ${BASE_DIR} (registration, work directory); --purge removes it"
fi
