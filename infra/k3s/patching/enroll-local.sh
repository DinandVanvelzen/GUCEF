#!/bin/bash
# ---------------------------------------------------------------------------
# Pairs the update service of THIS machine with the hub of the lab, when this machine is the hub (the service gucef-lablink
# with the role cluster runs here). The other machines are paired by their lablink, over the link it has to the hub, once
# the hub has approved them; the hub is trusted by being what it is, so its own update service is paired here, with a
# window the hub opens for it on the local machine only: the pairing listener is reached at 127.0.0.1.
#
# Idempotent: nothing is done while the update service holds credentials. Called by install.sh of this directory and by
# lablink/install.sh (whichever comes last on the hub does the work).
#
# Usage: sudo ./enroll-local.sh [--quiet-when-not-a-hub]
# ---------------------------------------------------------------------------

QUIET=false
[ "$1" = "--quiet-when-not-a-hub" ] && QUIET=true
CONFIG_DIR="${GUP_CONFIG_DIR:-/etc/gup-patching}"
SETTINGS_FILE="${CONFIG_DIR}/GUPPatchingService.json"
GUP="${GUP_PROGRAM:-/opt/gup-patching/current/bin/GUPPatchingService}"
LABLINK_ARGS="${GUP_LABLINK_ARGS:-/etc/gucef-lablink/args.env}"
LABLINK="${GUP_LABLINK_PROGRAM:-/opt/gucef-lablink/current/bin/gucefLabLink}"
STATE_DIR="${GUP_LABLINK_STATE_DIR:-/var/lib/gucef-lablink}"
SERVICE="${GUP_SERVICE:-gup-patching}"
SYSTEMCTL="${GUP_SYSTEMCTL:-systemctl}"
PAIRING_PORT="${GUP_HUB_PAIRING_PORT:-47815}"
SESSION_PORT="${GUP_HUB_SESSION_PORT:-47814}"

note() { [ "${QUIET}" = "true" ] || echo "$1"; }

[ -f "${LABLINK_ARGS}" ] && grep -q -- '--role cluster' "${LABLINK_ARGS}" || { note "This machine is not the hub of the lab: its update service is enrolled by gucef-lablink once the hub approved the machine."; exit 0; }
[ -x "${GUP}" ] && [ -x "${LABLINK}" ] && [ -f "${SETTINGS_FILE}" ] || { note "The update service or the hub is not installed here yet: run this again after both are."; exit 0; }
if grep -q -- '--no-patch' "${LABLINK_ARGS}"; then
    note "The hub runs without its patch endpoint (--no-patch): nothing to pair with."
    exit 0
fi

paired() {
    "${GUP}" status "configPath=${SETTINGS_FILE}" 2>&1 | grep -q '"paired": *true'
}
if paired; then
    note "The update service of the hub is paired with it already."
    exit 0
fi

# the hub answers a command of the command line from its main loop: it has to run
for _ in $(seq 1 30); do
    "${SYSTEMCTL}" is-active --quiet gucef-lablink.service && break
    sleep 1
done
NAME="$(sed -n 's/.*"name": *"\([^"]*\)".*/\1/p' "${SETTINGS_FILE}" | head -1)"
NAME="${NAME:-$(uname -n | tr '[:upper:]' '[:lower:]')}"
PAIRED=false
for _ in $(seq 1 5); do
    CODE=""
    for _ in $(seq 1 10); do
        OUTPUT="$("${LABLINK}" --state-dir "${STATE_DIR}" --fleet-pair 2>&1)"
        CODE="$(sed -n 's/.*--code \([A-Z0-9-]*\).*/\1/p' <<< "${OUTPUT}" | head -1)"
        [ -n "${CODE}" ] && break
        sleep 3
    done
    if [ -z "${CODE}" ]; then
        echo "WARNING: the hub gave no pairing window for its own update service: ${OUTPUT}"
        exit 1
    fi
    # the code is given to the program in its environment, not on its command line
    PAIR_OUTPUT="$(GUCEF_CONSOLE_LOGGER=stderr GUCEF_PAIRING_CODE="${CODE}" "${GUP}" pair --hub "127.0.0.1:${PAIRING_PORT}" --code-env GUCEF_PAIRING_CODE \
        --name "${NAME}" --save-hub "127.0.0.1:${SESSION_PORT}" "configPath=${SETTINGS_FILE}" 2>&1)"
    PAIR_EXIT=$?
    grep -E "^pair:" <<< "${PAIR_OUTPUT}"
    [ "${PAIR_EXIT}" -eq 0 ] && { PAIRED=true; break; }
    sleep 3
done
if [ "${PAIRED}" != "true" ]; then
    echo "WARNING: the update service of the hub could not be paired."
    exit 1
fi
"${SYSTEMCTL}" restart "${SERVICE}.service" 2> /dev/null
echo "The update service of the hub is paired with it as ${NAME}."
exit 0
