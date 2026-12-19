#!/bin/bash
# Installs a Forgejo Actions runner on this Mac, as a launchd agent of the logged in user, registered with the central
# Forgejo, so the macOS cells of the build matrix (runner label gucef-macos) are built on this machine. Idempotent: a
# rerun registers again only when the label set or the instance changed, and reloads the agent only when it is not
# loaded or its files changed.
#
# Usage: runner/macos/setup.sh [--token-file FILE] [--binary FILE] [--no-start] [--dry-run]
#   --token-file FILE  file holding the registration token of the instance. Without it the token comes from, in this order:
#                      the environment variable FORGEJO_RUNNER_TOKEN; what the lab link of this Mac got from the lab
#                      (<mcp dir>/runner/forgejo/registration-token, handed to an approved machine that the hub allows: the
#                      solution "forgejo" of --runner, see tools/gucefLabLink); the secret forgejo-runner-registration of the cluster
#                      when kubectl on this Mac reaches it. Needed for the first registration and when the labels,
#                      the name or the instance change. Otherwise copy it from the web interface of Forgejo: Site
#                      administration, Actions, Runners, Create new runner.
#   --binary FILE      the forgejo-runner executable to use (else FORGEJO_RUNNER_BIN, else the one on the PATH, else
#                      one is installed with Homebrew or built with Go, see below).
#   --no-start         does everything but loading the launchd agent (it starts at the next login of the user).
#   --dry-run          prints what would be done and changes nothing.
# Missing build tools (cmake, node, ninja, coreutils) and the runner itself are installed with Homebrew when it is there.
# Settings (environment, or ../../config.env which the other Forgejo scripts read):
#   FORGEJO_URL                       address of the instance, for example http://worker.lan:32001; default the address
#                                     the lab link got from the lab (<mcp dir>/runner/forgejo/url), else
#                                     http://FORGEJO_HOST:FORGEJO_HTTP_PORT of config.env
#   FORGEJO_RUNNER_MACOS_LABELS       default the labels the lab link got from the lab (<mcp dir>/runner/forgejo/labels), else
#                                     gucef-macos:host (jobs run directly on this Mac, there are no job containers)
#   GUCEF_LAB_MCP                     the <mcp dir> of the lab link of this Mac, default ~/Library/Application Support/gucef-mcp
#   GUCEF_LAB_RUNNER_SOLUTION         the name of the solution of the lab this runner is, default forgejo (<mcp dir>/runner/<name>/)
#   FORGEJO_RUNNER_MACOS_NAME         default <local host name>-macos
#   FORGEJO_RUNNER_MACOS_CAPACITY     jobs at the same time, default 1
#   FORGEJO_RUNNER_MACOS_DIR          default ~/Library/Application Support/gucef-forgejo-runner (configuration,
#                                     registration, work directory)
#   FORGEJO_RUNNER_MACOS_AGENT_DIR    where the launchd plist goes, default ~/Library/LaunchAgents
#   FORGEJO_RUNNER_VERSION            the version Go builds when no binary is found, default 13.2.1
# The project publishes no macOS binary of forgejo-runner. The executable is therefore taken from, in this order:
# --binary or FORGEJO_RUNNER_BIN, forgejo-runner on the PATH, 'brew install forgejo-runner', or 'go install' of the
# version FORGEJO_RUNNER_VERSION into the settings directory.
# The jobs need on this Mac: the Xcode command line tools (clang, make), cmake, git, python3 and node (the actions run on
# it); ninja and GNU timeout (coreutils, gtimeout) are used when present. The Xcode command line tools cannot be
# installed unattended: without them the script stops and names the command (xcode-select --install).
# Remove again with runner/macos/uninstall.sh.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
FORGEJO_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"
AGENT_LABEL="org.gucef.forgejo-runner"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

TOKEN_FILE=""
BINARY_ARG=""
NO_START=false
DRY_RUN=false
while [ $# -gt 0 ]; do
    case "$1" in
        --token-file) [ $# -ge 2 ] || fail "--token-file needs a file"; TOKEN_FILE="$2"; shift ;;
        --binary) [ $# -ge 2 ] || fail "--binary needs a file"; BINARY_ARG="$2"; shift ;;
        --no-start) NO_START=true ;;
        --dry-run) DRY_RUN=true ;;
        -h|--help) sed -n '2,/^# Remove again/p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "Unknown argument: $1" >&2; echo "Usage: $0 [--token-file FILE] [--binary FILE] [--no-start] [--dry-run]" >&2; exit 2 ;;
    esac
    shift
done

[ "$(uname -s)" = "Darwin" ] || fail "this script installs the runner on macOS" "The runner of the cluster is installed with runner/setup.sh."
[ "$(id -u)" -ne 0 ] || fail "run this as the user the builds run as, not as root" "The agent is installed for that user (launchd, gui domain)."

# Settings of the other Forgejo scripts, then the defaults
if [ -f "${FORGEJO_DIR}/config.env" ]; then
    # shellcheck disable=SC1090
    set -a; source <(sed 's/\r//' "${FORGEJO_DIR}/config.env"); set +a
fi
FORGEJO_HTTP_PORT="${FORGEJO_HTTP_PORT:-32001}"
FORGEJO_RUNNER_VERSION="${FORGEJO_RUNNER_VERSION:-13.2.1}"
# what the lab link of this Mac got from the lab (infra/k3s/lablink): the address, the labels and the registration token
LABLINK_RUNNER_DIR="${GUCEF_LAB_MCP:-${HOME}/Library/Application Support/gucef-mcp}/runner/${GUCEF_LAB_RUNNER_SOLUTION:-forgejo}"
lablink_value()
{
    [ -r "${LABLINK_RUNNER_DIR}/$1" ] && tr -d '\r' < "${LABLINK_RUNNER_DIR}/$1" | awk 'NF { printf "%s%s", sep, $1; sep="," } END { print "" }'
}
if [ -z "${FORGEJO_URL}" ]; then
    FORGEJO_URL="$(lablink_value url)"
fi
if [ -z "${FORGEJO_RUNNER_MACOS_LABELS}" ]; then
    FORGEJO_RUNNER_MACOS_LABELS="$(lablink_value labels)"
fi
if [ -z "${FORGEJO_URL}" ] && [ -n "${FORGEJO_HOST}" ]; then
    FORGEJO_URL="http://${FORGEJO_HOST}:${FORGEJO_HTTP_PORT}"
fi
[ -n "${FORGEJO_URL}" ] || fail "the address of Forgejo is not known" "The lab link has none for this Mac yet (${LABLINK_RUNNER_DIR}/url: the lab has to approve this machine and allow it a runner), or set FORGEJO_URL (for example http://worker.lan:${FORGEJO_HTTP_PORT}) or FORGEJO_HOST in ${FORGEJO_DIR}/config.env."
FORGEJO_URL="${FORGEJO_URL%/}"
LABELS="${FORGEJO_RUNNER_MACOS_LABELS:-gucef-macos:host}"
HOST_NAME="$(scutil --get LocalHostName 2>/dev/null || hostname -s)"
RUNNER_NAME="${FORGEJO_RUNNER_MACOS_NAME:-${HOST_NAME}-macos}"
CAPACITY="${FORGEJO_RUNNER_MACOS_CAPACITY:-1}"
BASE_DIR="${FORGEJO_RUNNER_MACOS_DIR:-${HOME}/Library/Application Support/gucef-forgejo-runner}"
LOG_DIR="${HOME}/Library/Logs/gucef-forgejo-runner"
AGENT_DIR="${FORGEJO_RUNNER_MACOS_AGENT_DIR:-${HOME}/Library/LaunchAgents}"
PLIST="${AGENT_DIR}/${AGENT_LABEL}.plist"
CONFIG_FILE="${BASE_DIR}/config.yml"
REGISTRATION_FILE="${BASE_DIR}/.runner"
STATE_FILE="${BASE_DIR}/.registered"      # instance, name and labels of the last registration
DOMAIN="gui/$(id -u)"

run()
{
    if ${DRY_RUN}; then echo "+ $*" >&2; else "$@"; fi
}

# ---- prerequisites
echo "Checking the build tools"
xcode-select -p >/dev/null 2>&1 || fail "the Xcode command line tools are not installed" "Run: xcode-select --install (it asks for confirmation in a dialog), then run this script again."
for tool in clang make git python3; do
    command -v "${tool}" >/dev/null 2>&1 || fail "${tool} is missing although the Xcode command line tools are installed" "Reinstall them: sudo rm -rf /Library/Developer/CommandLineTools && xcode-select --install"
done
# what Homebrew can supply, installed when missing (idempotent: nothing is done when all are there)
MISSING_FORMULAE=""
command -v cmake >/dev/null 2>&1 || MISSING_FORMULAE="${MISSING_FORMULAE} cmake"
command -v node >/dev/null 2>&1 || MISSING_FORMULAE="${MISSING_FORMULAE} node"
command -v ninja >/dev/null 2>&1 || MISSING_FORMULAE="${MISSING_FORMULAE} ninja"
command -v timeout >/dev/null 2>&1 || command -v gtimeout >/dev/null 2>&1 || MISSING_FORMULAE="${MISSING_FORMULAE} coreutils"
if [ -n "${MISSING_FORMULAE}" ]; then
    if command -v brew >/dev/null 2>&1; then
        echo "Installing with Homebrew:${MISSING_FORMULAE}"
        # shellcheck disable=SC2086
        run brew install ${MISSING_FORMULAE}
    else
        command -v cmake >/dev/null 2>&1 || fail "cmake is not installed" "Install Homebrew (https://brew.sh) and run this script again: it installs cmake, node, ninja and coreutils itself. Or install cmake from cmake.org."
        echo "NOTE: not installed (Homebrew is missing, so they are not installed here):${MISSING_FORMULAE}. node is needed by the actions that check out the code; ninja and coreutils (GNU timeout) are optional." >&2
    fi
fi

# ---- the forgejo-runner executable
RUNNER_BIN=""
if [ -n "${BINARY_ARG}" ]; then
    RUNNER_BIN="${BINARY_ARG}"
elif [ -n "${FORGEJO_RUNNER_BIN}" ]; then
    RUNNER_BIN="${FORGEJO_RUNNER_BIN}"
elif command -v forgejo-runner >/dev/null 2>&1; then
    RUNNER_BIN="$(command -v forgejo-runner)"
elif [ -x "${BASE_DIR}/bin/forgejo-runner" ]; then
    RUNNER_BIN="${BASE_DIR}/bin/forgejo-runner"
elif command -v brew >/dev/null 2>&1; then
    echo "Installing forgejo-runner with Homebrew"
    run brew install forgejo-runner
    RUNNER_BIN="$(command -v forgejo-runner)"
    ${DRY_RUN} && [ -z "${RUNNER_BIN}" ] && RUNNER_BIN="forgejo-runner"
elif command -v go >/dev/null 2>&1; then
    echo "Building forgejo-runner ${FORGEJO_RUNNER_VERSION} with Go"
    run mkdir -p "${BASE_DIR}/bin"
    if ${DRY_RUN}; then
        echo "+ GOBIN=${BASE_DIR}/bin go install code.forgejo.org/forgejo/runner/v${FORGEJO_RUNNER_VERSION%%.*}@v${FORGEJO_RUNNER_VERSION}" >&2
    else
        GOBIN="${BASE_DIR}/bin" go install "code.forgejo.org/forgejo/runner/v${FORGEJO_RUNNER_VERSION%%.*}@v${FORGEJO_RUNNER_VERSION}" || fail "go install of forgejo-runner failed"
        mv "${BASE_DIR}/bin/runner" "${BASE_DIR}/bin/forgejo-runner" 2>/dev/null
    fi
    RUNNER_BIN="${BASE_DIR}/bin/forgejo-runner"
else
    fail "no forgejo-runner executable found" "The project publishes none for macOS. Install Homebrew (then rerun), or Go (then rerun), or pass --binary FILE."
fi
if ! ${DRY_RUN}; then
    [ -x "${RUNNER_BIN}" ] || fail "${RUNNER_BIN} is not an executable"
    echo "Runner executable: ${RUNNER_BIN} ($("${RUNNER_BIN}" --version 2>/dev/null | head -n 1))"
fi

# ---- configuration
CONFIG_TEXT="log:
  level: info
runner:
  file: ${REGISTRATION_FILE}
  capacity: ${CAPACITY}
  timeout: 3h
cache:
  enabled: true
host:
  workdir_parent: ${BASE_DIR}/work
"
run mkdir -p "${BASE_DIR}/work" "${LOG_DIR}" "${AGENT_DIR}"
CONFIG_CHANGED=false
if [ "$(cat "${CONFIG_FILE}" 2>/dev/null)" != "$(printf '%s' "${CONFIG_TEXT}")" ]; then
    CONFIG_CHANGED=true
    if ${DRY_RUN}; then echo "+ write ${CONFIG_FILE}" >&2; else printf '%s' "${CONFIG_TEXT}" > "${CONFIG_FILE}"; fi
fi

# ---- registration, when the instance, the name or the labels changed (or there is none yet)
WANTED_STATE="${FORGEJO_URL} ${RUNNER_NAME} ${LABELS}"
REGISTERED=false
if [ -f "${REGISTRATION_FILE}" ] && [ "$(cat "${STATE_FILE}" 2>/dev/null)" = "${WANTED_STATE}" ]; then
    REGISTERED=true
    echo "Already registered with ${FORGEJO_URL} as ${RUNNER_NAME} (${LABELS})"
fi
if ! ${REGISTERED}; then
    TOKEN="${FORGEJO_RUNNER_TOKEN}"
    [ -z "${TOKEN}" ] && [ -n "${TOKEN_FILE}" ] && TOKEN="$(tr -d '\r\n ' < "${TOKEN_FILE}" 2>/dev/null)"
    if [ -z "${TOKEN}" ] && [ -r "${LABLINK_RUNNER_DIR}/registration-token" ]; then
        TOKEN="$(tr -d '\r\n ' < "${LABLINK_RUNNER_DIR}/registration-token" 2>/dev/null)"
        [ -n "${TOKEN}" ] && echo "Took the registration token from the lab link (${LABLINK_RUNNER_DIR})"
    fi
    if [ -z "${TOKEN}" ] && command -v kubectl >/dev/null 2>&1; then
        TOKEN="$(kubectl -n forgejo get secret forgejo-runner-registration -o jsonpath='{.data.token}' 2>/dev/null | base64 -D 2>/dev/null | tr -d '\r\n ')"
        [ -n "${TOKEN}" ] && echo "Took the registration token from the cluster"
    fi
    if [ -z "${TOKEN}" ] && ! ${DRY_RUN}; then
        fail "a registration token is needed" "The lab link has none for this Mac yet (the lab has to approve this machine, and the hub has to hand out the solution forgejo: --runner name=forgejo on the hub, not limited to other machines, systems or architectures), or pass --token-file FILE or set FORGEJO_RUNNER_TOKEN; see --help."
    fi
    echo "Registering with ${FORGEJO_URL} as ${RUNNER_NAME} (${LABELS})"
    if ${DRY_RUN}; then
        echo "+ ${RUNNER_BIN} register --no-interactive --instance ${FORGEJO_URL} --token <token> --name ${RUNNER_NAME} --labels ${LABELS} --config ${CONFIG_FILE}" >&2
    else
        # the agent must not run while the registration file is replaced
        launchctl bootout "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1
        rm -f "${REGISTRATION_FILE}"
        ( cd "${BASE_DIR}" && "${RUNNER_BIN}" register --no-interactive --instance "${FORGEJO_URL}" --token "${TOKEN}" \
            --name "${RUNNER_NAME}" --labels "${LABELS}" --config "${CONFIG_FILE}" ) || fail "the registration failed" "Check the address, that the token is the one of the instance, and that this Mac reaches ${FORGEJO_URL}."
        printf '%s\n' "${WANTED_STATE}" > "${STATE_FILE}"
        chmod 600 "${REGISTRATION_FILE}" "${STATE_FILE}" 2>/dev/null
    fi
fi

# ---- the launchd agent
PATH_VALUE="/opt/homebrew/bin:/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin:$(dirname "${RUNNER_BIN}")"
PLIST_TEXT="<?xml version=\"1.0\" encoding=\"UTF-8\"?>
<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">
<plist version=\"1.0\">
<dict>
    <key>Label</key><string>${AGENT_LABEL}</string>
    <key>ProgramArguments</key>
    <array>
        <string>${RUNNER_BIN}</string>
        <string>daemon</string>
        <string>--config</string>
        <string>${CONFIG_FILE}</string>
    </array>
    <key>WorkingDirectory</key><string>${BASE_DIR}</string>
    <key>EnvironmentVariables</key>
    <dict>
        <key>PATH</key><string>${PATH_VALUE}</string>
    </dict>
    <key>RunAtLoad</key><true/>
    <key>KeepAlive</key><true/>
    <key>StandardOutPath</key><string>${LOG_DIR}/runner.log</string>
    <key>StandardErrorPath</key><string>${LOG_DIR}/runner.log</string>
</dict>
</plist>
"
PLIST_CHANGED=false
if [ "$(cat "${PLIST}" 2>/dev/null)" != "$(printf '%s' "${PLIST_TEXT}")" ]; then
    PLIST_CHANGED=true
    if ${DRY_RUN}; then echo "+ write ${PLIST}" >&2; else printf '%s' "${PLIST_TEXT}" > "${PLIST}"; fi
fi
LOADED=false
launchctl print "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1 && LOADED=true
if ${DRY_RUN}; then
    echo "+ launchctl bootstrap ${DOMAIN} ${PLIST}" >&2
elif ${NO_START}; then
    echo "The agent is written to ${PLIST} and not loaded (--no-start)"
else
    if ${LOADED} && { ${PLIST_CHANGED} || ${CONFIG_CHANGED} || ! ${REGISTERED}; }; then
        launchctl bootout "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1
        LOADED=false
    fi
    if ! ${LOADED}; then
        launchctl bootstrap "${DOMAIN}" "${PLIST}" || fail "launchctl could not load ${PLIST}" "The agent loads in the session of a logged in user: run this from that session, not over a bare ssh login."
    fi
    launchctl kickstart "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1
    echo "The runner ${RUNNER_NAME} runs as ${AGENT_LABEL}; log: ${LOG_DIR}/runner.log"
fi
echo "Jobs with 'runs-on: ${LABELS%%:*}' are taken by this Mac once the matrix cell is enabled (projects/ProjectGenerator.ini, toolchain appleclang-macos)."
