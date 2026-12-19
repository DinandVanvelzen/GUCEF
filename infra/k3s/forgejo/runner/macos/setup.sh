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
#                      one is built with Go, see below).
#   --no-start         does everything but loading the launchd agent (it starts at the next login of the user).
#   --dry-run          prints what would be done and changes nothing.
# Missing build tools (cmake, node, and Go to build the runner) are downloaded into ~/Library/Application Support/gucef-lab-tools
# (bootstrap-tools.sh): no Homebrew and no administrator rights are needed. The Xcode command line tools are the one thing that has
# to be installed by hand (xcode-select --install, a window of macOS).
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
#   FORGEJO_RUNNER_MACOS_DIR          default ~/Library/gucef-forgejo-runner (configuration, registration, work
#                                     directory); without blanks, the runner splits the path of a step's script at them
#   FORGEJO_RUNNER_MACOS_AGENT_DIR    where the launchd plist goes, default ~/Library/LaunchAgents
#   FORGEJO_RUNNER_VERSION            the version Go builds when no binary is found, default 13.2.1
# The project publishes no macOS binary of forgejo-runner. The executable is therefore taken from, in this order:
# --binary or FORGEJO_RUNNER_BIN (as it is), the one next to this script (the installation medium of a Mac carries one, built
# from the pinned version), in the settings directory or on the PATH, each only when it is the version
# FORGEJO_RUNNER_VERSION (FORGEJO_RUNNER_ANY_VERSION=true: any), else 'go install' of that version into the settings
# directory. The one that is built here is signed with the identifier org.gucef.forgejo-runner: macOS gives local network
# access to a program by its identifier.
# The jobs need on this Mac: the Xcode command line tools (clang, make, git, python3), cmake and node (the actions run on it);
# ninja and GNU timeout (coreutils, gtimeout) are used when present.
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
# The jobs run in BASE_DIR/work. forgejo-runner splits the command line of a step at blanks, so a step whose script is under a
# path with one does not start ("Application Support" is such a path).
BASE_DIR="${FORGEJO_RUNNER_MACOS_DIR:-${HOME}/Library/gucef-forgejo-runner}"
case "${BASE_DIR}" in
    *[[:space:]]*) fail "the runner directory has a blank in its path: ${BASE_DIR}" "Set FORGEJO_RUNNER_MACOS_DIR to a directory without blanks, for example /Users/Shared/gucef-forgejo-runner." ;;
esac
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
# The Xcode command line tools are checked, cmake, node and ccache are downloaded when they are not there (bootstrap-tools.sh,
# no Homebrew and no administrator rights). TOOLS_PATH is what goes in front of the PATH, also in the launchd agent of the runner.
BOOTSTRAP="${SCRIPT_DIR}/bootstrap-tools.sh"
[ -x "${BOOTSTRAP}" ] || BOOTSTRAP="${FORGEJO_DIR}/../cluster-node-installation-media/macos/bootstrap-tools.sh"
TOOLS_PATH=""
bootstrap_tools()
{
    if ${DRY_RUN}; then echo "+ ${BOOTSTRAP} --print-path $*" >&2; return 0; fi
    [ -x "${BOOTSTRAP}" ] || fail "bootstrap-tools.sh is not found next to this script" "It is part of the installation medium (macos/bootstrap-tools.sh)."
    local added
    added="$("${BOOTSTRAP}" --print-path "$@")" || exit 1
    if [ -n "${added}" ]; then
        TOOLS_PATH="${TOOLS_PATH:+${TOOLS_PATH}:}${added}"
        PATH="${added}:${PATH}"
    fi
}
echo "Checking the build tools"
bootstrap_tools compiler cmake node ccache
for tool in clang make git python3; do
    ${DRY_RUN} || command -v "${tool}" >/dev/null 2>&1 || fail "${tool} is missing although the Xcode command line tools are installed" "Reinstall them: sudo rm -rf /Library/Developer/CommandLineTools && xcode-select --install"
done

# ---- the forgejo-runner executable
# The runner has to be the version of the cluster (FORGEJO_RUNNER_VERSION): the workflows and the protocol of the server follow it.
# An executable that is given (--binary, FORGEJO_RUNNER_BIN) is used as it is; one that is found (PATH, the settings directory,
# the medium) is used when it is that version, else the pinned version is built with Go. FORGEJO_RUNNER_ANY_VERSION=true accepts any.
# A runner built with 'go install' reports "dev": the version it was built from is in <executable>.version, written by the build.
runner_version()
{
    local found
    found="$("$1" --version 2>/dev/null | head -n 1 | grep -Eo '[0-9]+\.[0-9]+\.[0-9]+' | head -n 1)"
    if [ -z "${found}" ] && [ -r "$1.version" ]; then found="$(tr -d '\r\n ' < "$1.version")"; fi
    printf '%s' "${found}"
}
runner_is_wanted()
{
    [ -x "$1" ] || return 1
    [ "${FORGEJO_RUNNER_ANY_VERSION}" = "true" ] && return 0
    local found
    found="$(runner_version "$1")"
    [ "${found}" = "${FORGEJO_RUNNER_VERSION}" ] && return 0
    echo "NOTE: not using $1: it is version ${found:-unknown}, the cluster runs ${FORGEJO_RUNNER_VERSION}" >&2
    return 1
}
RUNNER_BIN=""
if [ -n "${BINARY_ARG}" ]; then
    RUNNER_BIN="${BINARY_ARG}"
elif [ -n "${FORGEJO_RUNNER_BIN}" ]; then
    RUNNER_BIN="${FORGEJO_RUNNER_BIN}"
else
    for candidate in "${SCRIPT_DIR}/forgejo-runner" "${BASE_DIR}/bin/forgejo-runner" "$(command -v forgejo-runner 2>/dev/null)"; do
        [ -n "${candidate}" ] && runner_is_wanted "${candidate}" && { RUNNER_BIN="${candidate}"; break; }
    done
    if [ -z "${RUNNER_BIN}" ]; then
        bootstrap_tools go
        echo "Building forgejo-runner ${FORGEJO_RUNNER_VERSION} with Go"
        run mkdir -p "${BASE_DIR}/bin"
        if ${DRY_RUN}; then
            echo "+ GOBIN=${BASE_DIR}/bin go install code.forgejo.org/forgejo/runner/v${FORGEJO_RUNNER_VERSION%%.*}@v${FORGEJO_RUNNER_VERSION}" >&2
        else
            GOBIN="${BASE_DIR}/bin" go install "code.forgejo.org/forgejo/runner/v${FORGEJO_RUNNER_VERSION%%.*}@v${FORGEJO_RUNNER_VERSION}" || fail "go install of forgejo-runner failed"
            mv "${BASE_DIR}/bin/runner" "${BASE_DIR}/bin/forgejo-runner" 2>/dev/null
            printf '%s\n' "${FORGEJO_RUNNER_VERSION}" > "${BASE_DIR}/bin/forgejo-runner.version"
        fi
        RUNNER_BIN="${BASE_DIR}/bin/forgejo-runner"
    fi
fi
if ! ${DRY_RUN} && [ "${RUNNER_BIN}" = "${BASE_DIR}/bin/forgejo-runner" ] &&
   ! codesign -dv "${RUNNER_BIN}" 2>&1 | grep -q "^Identifier=${AGENT_LABEL}\$"; then
    codesign -s - --force --identifier "${AGENT_LABEL}" "${RUNNER_BIN}" >/dev/null 2>&1 || fail "signing ${RUNNER_BIN} failed"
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
PATH_VALUE="${TOOLS_PATH:+${TOOLS_PATH}:}/opt/homebrew/bin:/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin:$(dirname "${RUNNER_BIN}")"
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
