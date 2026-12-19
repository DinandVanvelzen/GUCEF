#!/bin/bash
# Sets up the build runners of this Mac from what the lab link got from the lab: one per CI solution (0 to N: forgejo,
# jenkins, ...) that the lab gives this Mac. Run by the launchd agent org.gucef.lablink-runner-sync (install.sh
# --with-runner) at load and every ten minutes, and by install.sh. Idempotent and quiet: while the lab has no runner
# configuration for this Mac (the machine is not approved yet, or not allowed) there is nothing to do, and once a runner
# is set up the run changes nothing.
#
# For every name in <mcp dir>/runner/solutions the handler runner-handlers/<name>.sh is called (the user's directory
# ~/Library/Application Support/gucef-lab/runner-handlers first, then the one of this install) with the directory of the
# solution in GUCEF_LAB_RUNNER_DIR. A solution without a handler is skipped with a line.
#
# Usage: runner-sync.sh [handler option ...]     (the options go to every handler)

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
STATE_DIR="${GUCEF_LAB_STATE:-${HOME}/Library/Application Support/gucef-lablink}"
MCP_DIR="${GUCEF_LAB_MCP:-${HOME}/Library/Application Support/gucef-mcp}"
INSTALL_ROOT="${GUCEF_LAB_HOME:-${HOME}/Library/Application Support/gucef-lab}"
CONF="${STATE_DIR}/install.conf"

# shellcheck disable=SC1090
[ -f "${CONF}" ] && . "${CONF}"
[ "${K_WITH_RUNNER}" = "true" ] || exit 0

if [ ! -s "${MCP_DIR}/runner/solutions" ]; then
    echo "The lab has no runner configuration for this Mac yet (${MCP_DIR}/runner): waiting for the lab link"
    exit 0
fi

export GUCEF_LAB_MCP="${MCP_DIR}"
STATUS=0
while IFS= read -r name; do
    name="$(printf '%s' "${name}" | tr -d '\r')"
    case "${name}" in ''|*[!A-Za-z0-9_-]*) continue ;; esac
    HANDLER=""
    for dir in "${INSTALL_ROOT}/runner-handlers" "${SCRIPT_DIR}/runner-handlers"; do
        [ -x "${dir}/${name}.sh" ] && { HANDLER="${dir}/${name}.sh"; break; }
    done
    if [ -z "${HANDLER}" ]; then
        echo "The lab gives this Mac a runner of ${name}; there is no handler runner-handlers/${name}.sh for it: skipped"
        continue
    fi
    echo "== ${name}"
    export GUCEF_LAB_RUNNER_DIR="${MCP_DIR}/runner/${name}"
    # the overrides of install.sh are for the solution of Forgejo
    if [ "${name}" = "forgejo" ]; then
        [ -n "${K_FORGEJO_URL}" ] && export FORGEJO_URL="${K_FORGEJO_URL}"
        [ -n "${K_RUNNER_LABELS}" ] && export FORGEJO_RUNNER_MACOS_LABELS="${K_RUNNER_LABELS}"
    fi
    "${HANDLER}" "$@" || STATUS=1
done < "${MCP_DIR}/runner/solutions"
exit ${STATUS}
