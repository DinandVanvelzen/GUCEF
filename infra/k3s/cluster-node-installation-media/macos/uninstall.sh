#!/bin/bash
# Removes what install.sh installed on this Mac: the lab link agent, the MCP registrations in Claude Code, the programs and,
# when installed, the Forgejo build runner and the Linux machine of the Linux node. The state (lab secret, settings) stays unless --purge.
#
# Usage: bash uninstall.sh [--purge]

MEDIUM_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
AGENT_LABEL="org.gucef.lablink"
PURGE=false
while [ $# -gt 0 ]; do
    case "$1" in
        --purge) PURGE=true ;;
        -h|--help) sed -n '2,/^# Usage/p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "Unknown argument: $1" >&2; exit 2 ;;
    esac
    shift
done
[ "$(uname -s)" = "Darwin" ] || { echo "ERROR: this removes the installation of macOS" >&2; exit 1; }
[ "$(id -u)" -ne 0 ] || { echo "ERROR: run this as the user that ran install.sh, not as root" >&2; exit 1; }

INSTALL_ROOT="${GUCEF_LAB_HOME:-${HOME}/Library/Application Support/gucef-lab}"
STATE_DIR="${GUCEF_LAB_STATE:-${HOME}/Library/Application Support/gucef-lablink}"
MCP_DIR="${GUCEF_LAB_MCP:-${HOME}/Library/Application Support/gucef-mcp}"
AGENT_DIR="${GUCEF_LAB_AGENTS:-${HOME}/Library/LaunchAgents}"
LOG_DIR="${GUCEF_LAB_LOGS:-${HOME}/Library/Logs/gucef-lab}"
PLIST="${AGENT_DIR}/${AGENT_LABEL}.plist"
DOMAIN="gui/$(id -u)"

# shellcheck disable=SC1090
[ -f "${STATE_DIR}/install.conf" ] && . "${STATE_DIR}/install.conf"

if launchctl print "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1; then
    echo "Unloading ${AGENT_LABEL}"
    launchctl bootout "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1
fi
rm -f "${PLIST}"
# the line of the lab link in the profile of the login shell (zsh)
if [ -f "${HOME}/.zprofile" ] && grep -q '# gucef-lab' "${HOME}/.zprofile"; then
    sed -i '' '/# gucef-lab/d' "${HOME}/.zprofile"
    echo "Removed NODE_EXTRA_CA_CERTS from ${HOME}/.zprofile"
fi
SYNC_LABEL="org.gucef.lablink-runner-sync"
if launchctl print "${DOMAIN}/${SYNC_LABEL}" >/dev/null 2>&1; then
    echo "Unloading ${SYNC_LABEL}"
    launchctl bootout "${DOMAIN}/${SYNC_LABEL}" >/dev/null 2>&1
fi
rm -f "${AGENT_DIR}/${SYNC_LABEL}.plist" "${MCP_DIR}/local-llm-run.sh"

CLAUDE_BIN="${K_CLAUDE}"
[ -x "${CLAUDE_BIN}" ] || CLAUDE_BIN="$(command -v claude 2>/dev/null)"
if [ -x "${CLAUDE_BIN}" ]; then
    for name in ci local-llm; do
        "${CLAUDE_BIN}" mcp remove "${name}" --scope user >/dev/null 2>&1 && echo "Removed ${name} from Claude Code"
    done
    # the services of the nodes that the lab link registered
    if [ -f "${STATE_DIR}/claude-registrations" ]; then
        while IFS= read -r name; do
            [ -n "${name}" ] && "${CLAUDE_BIN}" mcp remove "${name}" --scope user >/dev/null 2>&1
        done < "${STATE_DIR}/claude-registrations"
    fi
fi

# the Linux machine of the Linux node
if [ -x "${MEDIUM_DIR}/linux-node/uninstall.sh" ]; then
    GUCEF_LAB_STATE="${STATE_DIR}" GUCEF_LAB_AGENTS="${AGENT_DIR}" "${MEDIUM_DIR}/linux-node/uninstall.sh"
fi

if [ -x "${MEDIUM_DIR}/forgejo-runner/uninstall.sh" ]; then
    if [ -f "${FORGEJO_RUNNER_MACOS_AGENT_DIR:-${HOME}/Library/LaunchAgents}/org.gucef.forgejo-runner.plist" ]; then
        if ${PURGE}; then "${MEDIUM_DIR}/forgejo-runner/uninstall.sh" --purge; else "${MEDIUM_DIR}/forgejo-runner/uninstall.sh"; fi
    fi
fi

echo "Removing ${INSTALL_ROOT}"
rm -rf "${INSTALL_ROOT}"
rm -rf "${LOG_DIR}"
if ${PURGE}; then
    echo "Removing ${STATE_DIR} and ${MCP_DIR}"
    rm -rf "${STATE_DIR}" "${MCP_DIR}"
else
    echo "Kept ${STATE_DIR} (lab secret, settings) and ${MCP_DIR}; --purge removes them"
fi
