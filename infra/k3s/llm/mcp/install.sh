#!/bin/bash
# ---------------------------------------------------------------------------
# Builds, tests and installs the MCP server gucefMcpLocalLlm on this machine
# and runs it as the systemd service gucef-mcp, for every Claude session that
# needs it: local ones over http://127.0.0.1:MCP_PORT/mcp, sessions on other
# machines over https://<this machine>:MCP_TLS_PORT/mcp. Idempotent: a re-run
# builds what changed, and installs and restarts only when the result differs.
#
#   - build: a Release build of the checkout this script is in, in
#     /var/lib/gucef-mcp/build, as the user the service runs as
#   - test: the test application of the server; a failure keeps the version
#     that is installed
#   - install: the server, its libraries and the coding agent client, stripped,
#     in /opt/gucef-mcp/<version>; /opt/gucef-mcp/current points to the one in
#     use. A running session keeps the version it started with until the restart
#   - service: gucef-mcp, as that user, from boot. The bearer token clients send
#     is the lab MCP token, /var/lib/gucef-mcp/lab-token, which llm/mcp/cluster.sh
#     makes and its DaemonSet delivers: the same on every node. Until it is there
#     the service makes and uses /var/lib/gucef-mcp/token of its own
#   - HTTPS: with the certificate of this node, which llm/mcp/cluster.sh on a
#     server makes and its DaemonSet copies to /var/lib/gucef-mcp/tls. Until it
#     is there only the local listener runs; the service starts HTTPS once it is
#   - LLM servers: /var/lib/gucef-mcp/endpoints, kept up to date by the same
#     DaemonSet; the server reads it again when it changes
#   - model catalogue: /var/lib/gucef-mcp/model-catalogue.json, the same way
#   - model switching (MCP_ALLOW_SWITCH=true, off by default): the service may
#     run llm/model.sh of this checkout, when the service user has the access to
#     the cluster and the settings it needs; the node is then labelled
#     gucef.org/mcp-switch=true, so the other MCP services can name it
#   - OpenHarness (MCP_OPENHARNESS=true, off by default): a second coding agent
#     for the delegate tools, in a container. Its image is built by
#     llm/clients/openharness-install.sh as the service user, who has to be able
#     to use docker already; nothing else of it is installed on this machine.
#     Shell commands in the container only with MCP_OPENHARNESS_ALLOW_SHELL=true
#   - TrueForge (MCP_TRUEFORGE=true, off by default): a coding agent for the
#     delegate tools that is then their default, in a container, with the image
#     of llm/clients/trueforge-install.sh, on the same conditions. Shell
#     commands only with MCP_TRUEFORGE_ALLOW_SHELL=true
#   - TrueForge chat UI (MCP_TRUEFORGE_UI=true with MCP_TRUEFORGE, off by
#     default): the service gucef-trueforge, as the same user, serves it on
#     http://127.0.0.1:38790/. IT HAS NO LOGIN: every user of this machine can
#     use it. Its data is in /var/lib/gucef-mcp/trueforge
#   - MCP servers for the chat UI (MCP_TRUEFORGE_UI_MCP, on with the UI): this
#     server and the CI one (ci/mcp/install.sh), read-only tools only unless
#     MCP_TRUEFORGE_UI_MCP_ENABLE names more; paths of this machine only below
#     MCP_TRUEFORGE_UI_MCP_DIRS. Delegated TrueForge tasks get read-only tools
#     only with MCP_TRUEFORGE_AGENT_MCP=true
#   - ask_local_llm (MCP_AGENTIC_DEFAULT=true, the default): a sandboxed agent
#     that searches the allowed directory answers the question; false: the model
#     gets the files the call names
#   - Claude Code of the user: the coding agent and the registration need a
#     claude command. When the user has Claude Code only as an editor extension
#     (VS Code and forks), a wrapper ~/.local/bin/claude runs the newest one.
#     The local server is registered as local-llm (--scope user)
#
# Without a checkout around this script, as in the package gucef-k3s-scripts,
# it installs the built files of the package gucef-mcp (/usr/lib/gucef-mcp)
# instead of building, and its settings are /etc/gucef-mcp/settings.env.
#
# Usage: sudo ./install.sh [--user NAME] [--skip-tests] [--prebuilt DIR] [--upgrade]
#   --user NAME     the user the service runs as; default: the user that ran sudo.
#                   Its files are the ones the tools work on
#   --skip-tests    install without running the tests
#   --prebuilt DIR  install the built files in DIR (bin/, lib/) instead of building
#   --upgrade       only when the service is installed already: install the new
#                   files for the user it runs as (used by the package)
# Settings: config.env next to this script (see config.env.example)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GUCEF_ROOT="$(cd "${SCRIPT_DIR}/../../../.." && pwd)"
STATE_DIR="/var/lib/gucef-mcp"
BUILD_DIR="${STATE_DIR}/build"
INSTALL_ROOT="/opt/gucef-mcp"
CONFIG_DIR="/etc/gucef-mcp"
UNIT_DIR="/etc/systemd/system"
SERVICE="gucef-mcp"
UI_SERVICE="gucef-trueforge"
PACKAGE_DIR="/usr/lib/gucef-mcp"
KEEP_VERSIONS=3

SERVICE_USER="${SUDO_USER:-}"
SKIP_TESTS=false
PREBUILT=""
UPGRADE=false
while [ $# -gt 0 ]; do
    case "$1" in
        --user) SERVICE_USER="$2"; shift ;;
        --skip-tests) SKIP_TESTS=true ;;
        --prebuilt) PREBUILT="$2"; shift ;;
        --upgrade) UPGRADE=true ;;
        *) echo "Unknown option: $1"; exit 1 ;;
    esac
    shift
done

if [ "$(id -u)" -ne 0 ]; then
    echo "ERROR: run with sudo: it installs a systemd service."
    exit 1
fi
if [ "${UPGRADE}" = "true" ]; then
    SERVICE_USER="$(sed -n 's/^User=//p' "${UNIT_DIR}/${SERVICE}.service" 2>/dev/null)"
    [ -n "${SERVICE_USER}" ] || exit 0
fi
SETTINGS_FILE="${SCRIPT_DIR}/config.env"
if [ ! -d "${GUCEF_ROOT}/projects/CMake/targets/GUCEF_exe_gucefMcpLocalLlm_TestApp" ]; then
    PREBUILT="${PREBUILT:-${PACKAGE_DIR}}"
    SETTINGS_FILE="${CONFIG_DIR}/settings.env"
fi
if [ -n "${PREBUILT}" ] && [ ! -x "${PREBUILT}/bin/gucefMcpLocalLlm" ]; then
    echo "ERROR: ${PREBUILT}/bin/gucefMcpLocalLlm is not there: install the package gucef-mcp, or run this from a checkout."
    exit 1
fi
if [ -z "${SERVICE_USER}" ] || [ "${SERVICE_USER}" = "root" ]; then
    echo "ERROR: the service runs as a user, not root. Run with sudo from that user, or pass --user NAME."
    exit 1
fi
if ! id "${SERVICE_USER}" > /dev/null 2>&1; then
    echo "ERROR: there is no user ${SERVICE_USER}."
    exit 1
fi
SERVICE_GROUP="$(id -gn "${SERVICE_USER}")"
SERVICE_HOME="$(getent passwd "${SERVICE_USER}" | cut -d: -f6)"
as_user() { sudo -u "${SERVICE_USER}" -H "$@"; }

if [ ! -f "${SETTINGS_FILE}" ]; then
    install -d -m 755 "$(dirname "${SETTINGS_FILE}")"
    cp "${SCRIPT_DIR}/config.env.example" "${SETTINGS_FILE}"
    chown "${SERVICE_USER}:${SERVICE_GROUP}" "${SETTINGS_FILE}"
    echo "Created ${SETTINGS_FILE} (all settings commented out, defaults apply)."
fi
# shellcheck disable=SC1090
. "${SETTINGS_FILE}"
MCP_PORT="${MCP_PORT:-8790}"
MCP_TLS_PORT="${MCP_TLS_PORT:-8791}"
MCP_ALLOW_COMMANDS="${MCP_ALLOW_COMMANDS:-cmake --build *|ctest *|ninja *|make *}"
MCP_MODEL="${MCP_MODEL:-}"
MCP_REGISTER_CLAUDE="${MCP_REGISTER_CLAUDE:-true}"
MCP_CLAUDE_NAME="${MCP_CLAUDE_NAME:-local-llm}"
MCP_ALLOW_SWITCH="${MCP_ALLOW_SWITCH:-false}"
MCP_SWITCH_KUBECONFIG="${MCP_SWITCH_KUBECONFIG:-/etc/rancher/k3s/k3s.yaml}"
MCP_OPENHARNESS="${MCP_OPENHARNESS:-false}"
MCP_OPENHARNESS_ALLOW_SHELL="${MCP_OPENHARNESS_ALLOW_SHELL:-false}"
MCP_OPENHARNESS_BASE_IMAGE="${MCP_OPENHARNESS_BASE_IMAGE:-}"
MCP_OPENHARNESS_MEMORY="${MCP_OPENHARNESS_MEMORY:-8g}"
MCP_OPENHARNESS_CPUS="${MCP_OPENHARNESS_CPUS:-4}"
MCP_TRUEFORGE="${MCP_TRUEFORGE:-false}"
MCP_TRUEFORGE_ALLOW_SHELL="${MCP_TRUEFORGE_ALLOW_SHELL:-false}"
MCP_TRUEFORGE_BASE_IMAGE="${MCP_TRUEFORGE_BASE_IMAGE:-}"
MCP_TRUEFORGE_MEMORY="${MCP_TRUEFORGE_MEMORY:-8g}"
MCP_TRUEFORGE_CPUS="${MCP_TRUEFORGE_CPUS:-4}"
MCP_TRUEFORGE_QUESTION_MAX_TURNS="${MCP_TRUEFORGE_QUESTION_MAX_TURNS:-30}"
MCP_TRUEFORGE_QUESTION_TIME_LIMIT="${MCP_TRUEFORGE_QUESTION_TIME_LIMIT:-300}"
MCP_TRUEFORGE_MAX_TURNS="${MCP_TRUEFORGE_MAX_TURNS:-50}"
MCP_AGENTIC_DEFAULT="${MCP_AGENTIC_DEFAULT:-true}"
MCP_CONVENTIONS="${MCP_CONVENTIONS:-true}"
MCP_AGENT_SESSIONS="${MCP_AGENT_SESSIONS:-2}"
MCP_DEFAULT_AGENT="${MCP_DEFAULT_AGENT:-}"
MCP_AGENT_TIMEOUT="${MCP_AGENT_TIMEOUT:-900}"
MCP_TRUEFORGE_UI="${MCP_TRUEFORGE_UI:-false}"
MCP_TRUEFORGE_UI_PORT="${MCP_TRUEFORGE_UI_PORT:-38790}"
MCP_TRUEFORGE_UI_BIND="${MCP_TRUEFORGE_UI_BIND:-127.0.0.1}"
MCP_TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN="${MCP_TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN:-false}"
MCP_TRUEFORGE_UI_ALLOWED_HOSTS="${MCP_TRUEFORGE_UI_ALLOWED_HOSTS:-}"
MCP_TRUEFORGE_UI_NETWORK="${MCP_TRUEFORGE_UI_NETWORK:-none}"
MCP_TRUEFORGE_UI_ALLOW_SHELL="${MCP_TRUEFORGE_UI_ALLOW_SHELL:-false}"
MCP_TRUEFORGE_UI_MCP="${MCP_TRUEFORGE_UI_MCP:-true}"
MCP_TRUEFORGE_UI_MCP_CI="${MCP_TRUEFORGE_UI_MCP_CI:-true}"
MCP_TRUEFORGE_UI_MCP_ENABLE="${MCP_TRUEFORGE_UI_MCP_ENABLE:-}"
MCP_TRUEFORGE_UI_MCP_DIRS="${MCP_TRUEFORGE_UI_MCP_DIRS:-}"
MCP_TRUEFORGE_AGENT_MCP="${MCP_TRUEFORGE_AGENT_MCP:-false}"
MCP_TASK_SOURCES="${MCP_TASK_SOURCES:-}"
# where ci/mcp/install.sh says how its local HTTP server is reached
CI_MCP_HTTP_ENV="/etc/gucef-ci/mcp-http.env"
# the port of an LLM server on this machine, for the UI while the cluster has named no server yet
MCP_LLM_PORT="$( [ -r "${SCRIPT_DIR}/../config.env" ] && . "${SCRIPT_DIR}/../config.env" > /dev/null 2>&1; echo "${LLM_PORT:-8080}" )"

# model switching: llm/model.sh next to this directory, run by the service as its user, never as root. It deploys with
# the settings of the checkout, so the user has to read all of them: a setting it cannot read would be dropped
MCP_SWITCH_COMMAND=""
if [ "${MCP_ALLOW_SWITCH}" = "true" ]; then
    LLM_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
    PROBLEM=""
    for file in "${LLM_DIR}/model.sh" "${LLM_DIR}/setup.sh" "${LLM_DIR}/config.env" "${LLM_DIR}"/config.*.env \
                "${LLM_DIR}"/models.local/*.profile "${MCP_SWITCH_KUBECONFIG}"; do
        case "${file}" in *\**) continue ;; esac       # a pattern nothing matches
        if [ ! -f "${file}" ]; then
            PROBLEM="${file} is not there"
        elif ! as_user test -r "${file}"; then
            PROBLEM="${SERVICE_USER} cannot read ${file}"
        fi
        [ -z "${PROBLEM}" ] || break
    done
    if [ -z "${PROBLEM}" ] && ! as_user bash -c 'command -v kubectl' > /dev/null 2>&1; then
        PROBLEM="${SERVICE_USER} has no kubectl"
    fi
    if [ -z "${PROBLEM}" ]; then
        MCP_SWITCH_COMMAND="${LLM_DIR}/model.sh"
    else
        echo "WARNING: MCP_ALLOW_SWITCH is true but models cannot be switched from here: ${PROBLEM}."
    fi
fi

# ---------------------------------------------------------------------------
# The claude command of the user. The coding agent (local-agent.sh) runs it,
# and the registration below needs it. A user who has Claude Code only as an
# editor extension (VS Code and its forks keep a native binary inside the
# extension folder) has no such command, so a small wrapper in ~/.local/bin,
# which is on the PATH of the service, runs the newest one of those. A claude
# command that exists already is left alone.
# ---------------------------------------------------------------------------
CLAUDE_WRAPPER="${SERVICE_HOME}/.local/bin/claude"
CLAUDE_WRAPPER_MARK="# gucef-mcp: claude command"
if ! as_user bash -lc 'command -v claude' > /dev/null 2>&1 && [ ! -e "${CLAUDE_WRAPPER}" ]; then
    if compgen -G "${SERVICE_HOME}/.vscode*/extensions/anthropic.claude-code-*/resources/native-binary/claude" > /dev/null \
            || compgen -G "${SERVICE_HOME}/.cursor*/extensions/anthropic.claude-code-*/resources/native-binary/claude" > /dev/null \
            || compgen -G "${SERVICE_HOME}/.windsurf*/extensions/anthropic.claude-code-*/resources/native-binary/claude" > /dev/null; then
        install -d -m 755 -o "${SERVICE_USER}" -g "${SERVICE_GROUP}" "${SERVICE_HOME}/.local" "${SERVICE_HOME}/.local/bin"
        cat > "${CLAUDE_WRAPPER}" <<'WRAPPEREOF'
#!/bin/bash
# gucef-mcp: claude command
# Runs the Claude Code binary of the newest editor extension installed for this user, so that
# tools that need a "claude" command (the coding agent of the service gucef-mcp) find one.
# Written by llm/mcp/install.sh; delete this file if you install Claude Code another way.
BIN="$(ls -d "${HOME}"/.vscode*/extensions/anthropic.claude-code-*/resources/native-binary/claude \
              "${HOME}"/.cursor*/extensions/anthropic.claude-code-*/resources/native-binary/claude \
              "${HOME}"/.windsurf*/extensions/anthropic.claude-code-*/resources/native-binary/claude 2>/dev/null \
        | awk -F/ '{ v = $0; sub(/.*anthropic\.claude-code-/, "", v); sub(/\/.*/, "", v); print v "\t" $0 }' \
        | sort -V | tail -n 1 | cut -f2)"
[ -x "${BIN}" ] || { echo "ERROR: no Claude Code binary found in the editor extensions of ${HOME}" >&2; exit 127; }
exec "${BIN}" "$@"
WRAPPEREOF
        chown "${SERVICE_USER}:${SERVICE_GROUP}" "${CLAUDE_WRAPPER}"
        chmod 755 "${CLAUDE_WRAPPER}"
        echo "Created ${CLAUDE_WRAPPER}: Claude Code of ${SERVICE_USER} is an editor extension, this runs it as 'claude'."
    fi
fi

install -d -m 750 -o "${SERVICE_USER}" -g "${SERVICE_GROUP}" "${STATE_DIR}" "${STATE_DIR}/logs"
# the MCP profiles of applications and the tokens of their callers, filled by the DaemonSet of cluster.sh
install -d -m 700 -o "${SERVICE_USER}" -g "${SERVICE_GROUP}" "${STATE_DIR}/profiles"
# the git repositories that profiles of run_agent_task may name as sources: a file of the service user only
if [ -n "${MCP_TASK_SOURCES}" ]; then
    SOURCES_JSON="$(python3 - ${MCP_TASK_SOURCES} <<'PYEOF'
import json, re, sys
sources = []
for pair in sys.argv[1:]:
    name, _, path = pair.partition("=")
    if not re.fullmatch(r"[a-z0-9][a-z0-9._-]{0,63}", name) or not path.startswith("/") or "\n" in path:
        sys.exit("MCP_TASK_SOURCES: '%s' is not name=/absolute/path with a name of [a-z0-9._-]" % pair)
    if any(s["name"] == name for s in sources):
        sys.exit("MCP_TASK_SOURCES: the name '%s' is there twice" % name)
    sources.append({"name": name, "repo": path.rstrip("/") or "/"})
print(json.dumps({"format": "GUCEF.AgentTaskSources", "version": 1, "sources": sources}, indent=2))
PYEOF
)" || exit 1
    for pair in ${MCP_TASK_SOURCES}; do
        if ! as_user git -C "${pair#*=}" rev-parse --verify --quiet HEAD^{commit} > /dev/null 2>&1; then
            echo "ERROR: MCP_TASK_SOURCES: ${pair#*=} is not a git repository with a commit that ${SERVICE_USER} can read."
            exit 1
        fi
    done
    install -m 600 -o "${SERVICE_USER}" -g "${SERVICE_GROUP}" /dev/null "${STATE_DIR}/task-sources.json.new"
    echo "${SOURCES_JSON}" > "${STATE_DIR}/task-sources.json.new"
    mv -f "${STATE_DIR}/task-sources.json.new" "${STATE_DIR}/task-sources.json"
fi
install -d -m 755 "${INSTALL_ROOT}" "${CONFIG_DIR}"
STAGE="$(mktemp -d "${INSTALL_ROOT}/.stage.XXXXXX")"
trap 'rm -rf "${STAGE}"' EXIT

if [ -n "${PREBUILT}" ]; then
    cp -a "${PREBUILT}/." "${STAGE}/" || exit 1
    SKIP_TESTS=true
else
    # -----------------------------------------------------------------------
    # Build tools
    # -----------------------------------------------------------------------
    MISSING_PACKAGES=()
    command -v cmake > /dev/null 2>&1 || MISSING_PACKAGES+=(cmake)
    command -v ninja > /dev/null 2>&1 || MISSING_PACKAGES+=(ninja-build)
    command -v g++ > /dev/null 2>&1 || MISSING_PACKAGES+=(build-essential)
    command -v openssl > /dev/null 2>&1 || MISSING_PACKAGES+=(openssl)
    command -v curl > /dev/null 2>&1 || MISSING_PACKAGES+=(curl)
    command -v strip > /dev/null 2>&1 || MISSING_PACKAGES+=(binutils)
    [ -e /usr/lib/x86_64-linux-gnu/libssl.so.3 ] || ls /usr/lib/*/libssl.so.3 > /dev/null 2>&1 || MISSING_PACKAGES+=(libssl3)
    # gucefCORE links against the X11 client library, on a machine without a desktop too
    [ -e /usr/include/X11/Xlib.h ] || MISSING_PACKAGES+=(libx11-dev)
    if [ ${#MISSING_PACKAGES[@]} -gt 0 ]; then
        if command -v apt-get > /dev/null 2>&1; then
            echo "Installing ${MISSING_PACKAGES[*]}"
            apt-get update -q && DEBIAN_FRONTEND=noninteractive apt-get install -y -q "${MISSING_PACKAGES[@]}" || exit 1
        else
            echo "ERROR: install these first: ${MISSING_PACKAGES[*]}"
            exit 1
        fi
    fi

    # -----------------------------------------------------------------------
    # Build
    # -----------------------------------------------------------------------
    install -d -m 755 -o "${SERVICE_USER}" -g "${SERVICE_GROUP}" "${BUILD_DIR}"
    echo "Building gucefMcpLocalLlm from ${GUCEF_ROOT}"
    # relocatable: the installed copy finds its libraries next to itself, never in the build tree
    # the generated CMake files of GUCEF ask for CMake 2.6; CMake 4 refuses that without a policy minimum
    as_user cmake -S "${GUCEF_ROOT}/projects/CMake/targets/GUCEF_exe_gucefMcpLocalLlm_TestApp" -B "${BUILD_DIR}" -G Ninja \
        -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DCMAKE_BUILD_WITH_INSTALL_RPATH=ON '-DCMAKE_INSTALL_RPATH=$ORIGIN/../lib' \
        > "${STATE_DIR}/logs/build.log" 2>&1 &&
    as_user cmake --build "${BUILD_DIR}" >> "${STATE_DIR}/logs/build.log" 2>&1
    if [ $? -ne 0 ]; then
        grep -E 'error|Error' "${STATE_DIR}/logs/build.log" | head -20
        echo "ERROR: the build failed, see ${STATE_DIR}/logs/build.log. The installed version stays."
        exit 1
    fi

    # the files of an installation: the server, the libraries it and its JSON plugin load from the build, the agent client
    "${GUCEF_ROOT}/infra/k3s/cluster-node-installation-media/stage.sh" \
        --doc "${SCRIPT_DIR}/README.md" --doc "${GUCEF_ROOT}/tools/gucefMcpLocalLlm/README.md:gucefMcpLocalLlm.md" \
        "${BUILD_DIR}" "${STAGE}" gucefMcpLocalLlm libdstorepluginJSONPARSER.so || exit 1
    install -m 755 "${GUCEF_ROOT}/infra/k3s/llm/clients/local-agent.sh" \
        "${GUCEF_ROOT}/infra/k3s/llm/clients/openharness-agent.sh" \
        "${GUCEF_ROOT}/infra/k3s/llm/clients/openharness-install.sh" "${STAGE}/bin/" || exit 1
    install -m 755 "${GUCEF_ROOT}/infra/k3s/llm/clients/trueforge-agent.sh" \
        "${GUCEF_ROOT}/infra/k3s/llm/clients/trueforge-install.sh" \
        "${GUCEF_ROOT}/infra/k3s/llm/clients/trueforge-ui.sh" "${STAGE}/bin/" || exit 1
    install -m 644 "${GUCEF_ROOT}/tools/gucefMcpLocalLlm/agent-conventions.md" "${STAGE}/bin/" || exit 1
    # what the agent clients are made of: the shared sandbox and the image of each
    for file in sandbox/sandbox.py sandbox/image.sh \
                openharness/Dockerfile openharness/requirements.in openharness/requirements.lock openharness/host.py openharness/runner.py \
                trueforge/Dockerfile trueforge/package.json trueforge/package-lock.json trueforge/host.py trueforge/ui.py \
                trueforge/harness.mjs trueforge/tools.mjs trueforge/runner.mjs trueforge/ui.mjs sandbox/mcpgate.py; do
        install -D -m 644 "${GUCEF_ROOT}/infra/k3s/llm/clients/${file}" "${STAGE}/bin/${file}" || exit 1
    done
fi
chmod -R a+rX,go-w "${STAGE}"

# ---------------------------------------------------------------------------
# The sandboxed agents (OpenHarness, TrueForge): only their sandbox images,
# built as the service user, who is the one that runs the containers. Whatever
# is missing leaves the agent off; this script gives nobody access to docker,
# which amounts to root on the machine.
# ---------------------------------------------------------------------------
# prepare_agent NAME TITLE SETTING BASE_IMAGE: sets AGENT_IMAGE, empty when the agent is not offered
prepare_agent() {
    local name="$1" title="$2" setting="$3" base="$4" problem=""
    local script="${STAGE}/bin/${name}-install.sh" log="${STATE_DIR}/logs/${name}.log"
    AGENT_IMAGE=""
    if [ ! -x "${script}" ]; then
        problem="the installed files do not include it: run this from a checkout"
    elif ! command -v python3 > /dev/null 2>&1; then
        problem="there is no python3"
    elif ! as_user bash -c 'command -v docker' > /dev/null 2>&1; then
        problem="there is no docker, and ${title} only runs inside a container"
    elif ! as_user docker info > /dev/null 2>&1; then
        problem="${SERVICE_USER} cannot use docker (membership of the group docker, which is root access, or rootless docker)"
    else
        local command=("${script}")
        [ -n "${base}" ] && command+=(--base-image "${base}")
        echo "Preparing the ${title} image"
        if as_user "${command[@]}" > "${log}" 2>&1; then
            AGENT_IMAGE="$(as_user "${command[@]}" --print-tag)"
        else
            tail -n 15 "${log}"
            problem="its image could not be built, see ${log}"
        fi
    fi
    [ -z "${problem}" ] || echo "WARNING: ${setting} is true but ${title} is not offered: ${problem}."
}
MCP_OPENHARNESS_IMAGE=""
if [ "${MCP_OPENHARNESS}" = "true" ]; then
    prepare_agent openharness OpenHarness MCP_OPENHARNESS "${MCP_OPENHARNESS_BASE_IMAGE}"
    MCP_OPENHARNESS_IMAGE="${AGENT_IMAGE}"
fi
MCP_TRUEFORGE_IMAGE=""
if [ "${MCP_TRUEFORGE}" = "true" ]; then
    prepare_agent trueforge TrueForge MCP_TRUEFORGE "${MCP_TRUEFORGE_BASE_IMAGE}"
    MCP_TRUEFORGE_IMAGE="${AGENT_IMAGE}"
fi
if [ "${MCP_TRUEFORGE_UI}" = "true" ] && [ -z "${MCP_TRUEFORGE_IMAGE}" ]; then
    echo "WARNING: MCP_TRUEFORGE_UI is true but the TrueForge UI is not installed: it needs TrueForge (MCP_TRUEFORGE=true)."
    MCP_TRUEFORGE_UI=false
fi
VERSION="$(cd "${STAGE}" && find . -type f -print0 | sort -z | xargs -0 sha256sum | sha256sum | cut -c1-12)"
# the update service (GUPPatchingService) can update this install too: whoever changes it holds the lock, and this
# script keeps it until it ends, restart of the service included (host-node/update-coexistence.sh)
# shellcheck disable=SC1091
. "${SCRIPT_DIR}/../../host-node/update-coexistence.sh" || exit 1
gucef_update_lock "${INSTALL_ROOT}" "gucef-mcp" || exit 1
# read after the lock: the update service may have changed it while this script built
CURRENT_VERSION="$(basename "$(readlink "${INSTALL_ROOT}/current" 2>/dev/null)")"

if [ "${VERSION}" = "${CURRENT_VERSION}" ]; then
    echo "Version ${VERSION} is installed already."
else
    if [ "${SKIP_TESTS}" != "true" ]; then
        echo "Testing version ${VERSION}"
        # no console logger: without it the test application opens a terminal window of the desktop
        TEST_ENV=(GUCEF_CONSOLE_LOGGER=none LOCAL_AGENT_SCRIPT="${GUCEF_ROOT}/infra/k3s/llm/clients/local-agent.sh"
                  PATH="${SERVICE_HOME}/.local/bin:${SERVICE_HOME}/.opencode/bin:${SERVICE_HOME}/bin:${PATH}")
        TEST_ENV+=(LOCAL_OPENHARNESS_SCRIPT="${GUCEF_ROOT}/infra/k3s/llm/clients/openharness-agent.sh")
        [ -n "${MCP_OPENHARNESS_IMAGE}" ] && TEST_ENV+=(OPENHARNESS_TEST_IMAGE="${MCP_OPENHARNESS_IMAGE}")
        TEST_ENV+=(LOCAL_TRUEFORGE_SCRIPT="${GUCEF_ROOT}/infra/k3s/llm/clients/trueforge-agent.sh")
        [ -n "${MCP_TRUEFORGE_IMAGE}" ] && TEST_ENV+=(TRUEFORGE_TEST_IMAGE="${MCP_TRUEFORGE_IMAGE}")
        FIRST_ENDPOINT="$(grep -v '^#' "${STATE_DIR}/endpoints" 2>/dev/null | sed 's/^ephemeral //' | awk 'NF {print $1; exit}')"
        [ -n "${FIRST_ENDPOINT}" ] && TEST_ENV+=(LOCAL_LLM_URL="${FIRST_ENDPOINT}")
        if ! ( cd "${BUILD_DIR}/bin" && as_user env "${TEST_ENV[@]}" ./gucefMcpLocalLlm_TestApp > "${STATE_DIR}/logs/test.log" 2>&1 ); then
            python3 - "${BUILD_DIR}/bin/gucefMcpLocalLlm_TestApp_Results.xml" <<'PYEOF' 2>/dev/null
import sys, xml.etree.ElementTree as ET
for case in ET.parse(sys.argv[1]).getroot().iter("testcase"):
    for result in case:
        if result.tag == "failure":
            print("  failed: " + case.get("name", ""))
PYEOF
            echo "ERROR: the tests failed, see ${STATE_DIR}/logs/test.log. The installed version stays."
            exit 1
        fi
        echo "Tests passed."
    fi
    gucef_make_room_for_link "${INSTALL_ROOT}" || exit 1
    mv "${STAGE}" "${INSTALL_ROOT}/${VERSION}"
    trap - EXIT
    ln -sfn "${VERSION}" "${INSTALL_ROOT}/current.new"
    mv -T "${INSTALL_ROOT}/current.new" "${INSTALL_ROOT}/current"
    echo "Installed version ${VERSION} in ${INSTALL_ROOT}/${VERSION}"
    # the newest versions stay, for sessions that started on them and to go back
    gucef_prune_versions "${INSTALL_ROOT}" "${KEEP_VERSIONS}" "${VERSION}"
fi

# ---------------------------------------------------------------------------
# Service
# ---------------------------------------------------------------------------
CONFIG_FILE="${CONFIG_DIR}/config.env"
NEW_CONFIG="$(cat <<EOF
# written by llm/mcp/install.sh from ${SCRIPT_DIR}/config.env
MCP_PORT="${MCP_PORT}"
MCP_TLS_PORT="${MCP_TLS_PORT}"
MCP_ALLOW_COMMANDS="${MCP_ALLOW_COMMANDS}"
MCP_MODEL="${MCP_MODEL}"
MCP_SWITCH_COMMAND="${MCP_SWITCH_COMMAND}"
MCP_SWITCH_KUBECONFIG="${MCP_SWITCH_KUBECONFIG}"
MCP_OPENHARNESS_IMAGE="${MCP_OPENHARNESS_IMAGE}"
MCP_OPENHARNESS_ALLOW_SHELL="${MCP_OPENHARNESS_ALLOW_SHELL}"
MCP_OPENHARNESS_MEMORY="${MCP_OPENHARNESS_MEMORY}"
MCP_OPENHARNESS_CPUS="${MCP_OPENHARNESS_CPUS}"
MCP_TRUEFORGE_IMAGE="${MCP_TRUEFORGE_IMAGE}"
MCP_TRUEFORGE_ALLOW_SHELL="${MCP_TRUEFORGE_ALLOW_SHELL}"
MCP_TRUEFORGE_MEMORY="${MCP_TRUEFORGE_MEMORY}"
MCP_TRUEFORGE_CPUS="${MCP_TRUEFORGE_CPUS}"
MCP_TRUEFORGE_QUESTION_MAX_TURNS="${MCP_TRUEFORGE_QUESTION_MAX_TURNS}"
MCP_TRUEFORGE_QUESTION_TIME_LIMIT="${MCP_TRUEFORGE_QUESTION_TIME_LIMIT}"
MCP_TRUEFORGE_MAX_TURNS="${MCP_TRUEFORGE_MAX_TURNS}"
MCP_AGENTIC_DEFAULT="${MCP_AGENTIC_DEFAULT}"
MCP_CONVENTIONS="${MCP_CONVENTIONS}"
MCP_AGENT_SESSIONS="${MCP_AGENT_SESSIONS}"
MCP_DEFAULT_AGENT="${MCP_DEFAULT_AGENT}"
MCP_AGENT_TIMEOUT="${MCP_AGENT_TIMEOUT}"
MCP_TRUEFORGE_UI="${MCP_TRUEFORGE_UI}"
MCP_TRUEFORGE_UI_PORT="${MCP_TRUEFORGE_UI_PORT}"
MCP_TRUEFORGE_UI_BIND="${MCP_TRUEFORGE_UI_BIND}"
MCP_TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN="${MCP_TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN}"
MCP_TRUEFORGE_UI_ALLOWED_HOSTS="${MCP_TRUEFORGE_UI_ALLOWED_HOSTS}"
MCP_TRUEFORGE_UI_NETWORK="${MCP_TRUEFORGE_UI_NETWORK}"
MCP_TRUEFORGE_UI_ALLOW_SHELL="${MCP_TRUEFORGE_UI_ALLOW_SHELL}"
MCP_LLM_PORT="${MCP_LLM_PORT}"
MCP_TRUEFORGE_UI_MCP="${MCP_TRUEFORGE_UI_MCP}"
MCP_TRUEFORGE_UI_MCP_CI="${MCP_TRUEFORGE_UI_MCP_CI}"
MCP_TRUEFORGE_UI_MCP_ENABLE="${MCP_TRUEFORGE_UI_MCP_ENABLE}"
MCP_TRUEFORGE_UI_MCP_DIRS="${MCP_TRUEFORGE_UI_MCP_DIRS}"
MCP_TRUEFORGE_AGENT_MCP="${MCP_TRUEFORGE_AGENT_MCP}"
CI_MCP_HTTP_ENV="${CI_MCP_HTTP_ENV}"
EOF
)"
CONFIG_CHANGED=false
if [ "$(cat "${CONFIG_FILE}" 2>/dev/null)" != "${NEW_CONFIG}" ]; then
    echo "${NEW_CONFIG}" > "${CONFIG_FILE}"
    CONFIG_CHANGED=true
fi

cat > "${INSTALL_ROOT}/run.sh" <<'EOF'
#!/bin/bash
# Starts the MCP server of the service gucef-mcp, written by llm/mcp/install.sh
. /etc/gucef-mcp/config.env
STATE_DIR=/var/lib/gucef-mcp
TLS_DIR="${STATE_DIR}/tls"
# the coding agent and the build tools of the user
export PATH="${HOME}/.local/bin:${HOME}/.opencode/bin:${HOME}/bin:${PATH}"
[ -s "${STATE_DIR}/llm-api-key" ] && LOCAL_LLM_API_KEY="$(cat "${STATE_DIR}/llm-api-key")" && export LOCAL_LLM_API_KEY

# the lab MCP token of the cluster, the same on every node; a token of this node until it is there
TOKEN_FILE="${STATE_DIR}/token"
if [ -s "${STATE_DIR}/lab-token" ]; then
    TOKEN_FILE="${STATE_DIR}/lab-token"
    rm -f "${STATE_DIR}/own-token"
else
    touch "${STATE_DIR}/own-token"
fi
ARGS=(--listen "127.0.0.1:${MCP_PORT}" --token-file "${TOKEN_FILE}" --endpoints-file "${STATE_DIR}/endpoints"
      --agent-script /opt/gucef-mcp/current/bin/local-agent.sh --log-dir "${STATE_DIR}/logs/commands")
IFS='|' read -r -a COMMANDS <<< "${MCP_ALLOW_COMMANDS}"
for command in "${COMMANDS[@]}"; do
    [ -n "${command}" ] && ARGS+=(--allow-command "${command}")
done
[ -n "${MCP_MODEL}" ] && ARGS+=(--model "${MCP_MODEL}")

# the model catalogue of the cluster, and llm/model.sh where switching is allowed; in the environment, which a version
# without model tools ignores
export LOCAL_LLM_CATALOGUE_FILE="${STATE_DIR}/model-catalogue.json"
if [ -n "${MCP_SWITCH_COMMAND}" ]; then
    export LOCAL_LLM_SWITCH_COMMAND="${MCP_SWITCH_COMMAND}" KUBECONFIG_PATH="${MCP_SWITCH_KUBECONFIG}"
fi

# the second coding agent, where its image was built; in the environment for the same reason
if [ -n "${MCP_OPENHARNESS_IMAGE}" ]; then
    export LOCAL_OPENHARNESS_SCRIPT=/opt/gucef-mcp/current/bin/openharness-agent.sh
    export OPENHARNESS_IMAGE="${MCP_OPENHARNESS_IMAGE}" OPENHARNESS_ALLOW_SHELL="${MCP_OPENHARNESS_ALLOW_SHELL}"
    export OPENHARNESS_MEMORY="${MCP_OPENHARNESS_MEMORY}" OPENHARNESS_CPUS="${MCP_OPENHARNESS_CPUS}"
fi
# TrueForge, the same way; installed, it is the default agent of the delegate tools unless MCP_DEFAULT_AGENT names another
if [ -n "${MCP_TRUEFORGE_IMAGE}" ]; then
    export LOCAL_TRUEFORGE_SCRIPT=/opt/gucef-mcp/current/bin/trueforge-agent.sh
    export TRUEFORGE_IMAGE="${MCP_TRUEFORGE_IMAGE}" TRUEFORGE_ALLOW_SHELL="${MCP_TRUEFORGE_ALLOW_SHELL}"
    export TRUEFORGE_MEMORY="${MCP_TRUEFORGE_MEMORY}" TRUEFORGE_CPUS="${MCP_TRUEFORGE_CPUS}"
    export TRUEFORGE_MAX_TURNS="${MCP_TRUEFORGE_MAX_TURNS}"
    # read-only MCP tools for its tasks, on their directory only; never a tool that delegates
    if [ "${MCP_TRUEFORGE_AGENT_MCP}" = "true" ]; then
        export TRUEFORGE_MCP=true TRUEFORGE_MCP_LLM_URL="http://127.0.0.1:${MCP_PORT}/mcp"
        export TRUEFORGE_MCP_LLM_TOKEN_FILES="${STATE_DIR}/lab-token:${STATE_DIR}/token"
        [ "${MCP_TRUEFORGE_UI_MCP_CI}" = "true" ] && export TRUEFORGE_MCP_CI_ENV="${CI_MCP_HTTP_ENV}"
    fi
fi
[ -n "${MCP_DEFAULT_AGENT}" ] && export LOCAL_AGENT_DEFAULT="${MCP_DEFAULT_AGENT}"
# the MCP profiles of run_agent_task, which trueforge-agent.sh reads, and the caller tokens of their applications
PROFILES_DIR="${STATE_DIR}/profiles"
export LOCAL_LLM_PROFILES_DIR="${PROFILES_DIR}"
ARGS+=(--profiles-dir "${PROFILES_DIR}" --token-set-dir "${PROFILES_DIR}")
# the git repositories profiles may name as sources; read at every task, so a change needs no restart
[ -f "${STATE_DIR}/task-sources.json" ] && ARGS+=(--sources-file "${STATE_DIR}/task-sources.json")
# how long a delegated task or a question to the agent may take, in seconds
export LOCAL_LLM_TIMEOUT="${MCP_AGENT_TIMEOUT}"

# ask_local_llm: a sandboxed agent that searches the directory answers, unless LOCAL_LLM_AGENTIC_DEFAULT is false, which
# hands the named files to the model; the limits bound that read-only run
export LOCAL_LLM_AGENTIC_DEFAULT="${MCP_AGENTIC_DEFAULT}"
export LOCAL_LLM_AGENT_SESSIONS="${MCP_AGENT_SESSIONS}"
export TRUEFORGE_QUESTION_MAX_TURNS="${MCP_TRUEFORGE_QUESTION_MAX_TURNS}"
export TRUEFORGE_QUESTION_TIME_LIMIT="${MCP_TRUEFORGE_QUESTION_TIME_LIMIT}"

# the conventions every delegated task starts with
if [ "${MCP_CONVENTIONS}" = "true" ] && [ -f /opt/gucef-mcp/current/bin/agent-conventions.md ]; then
    export LOCAL_LLM_CONVENTIONS=/opt/gucef-mcp/current/bin/agent-conventions.md
fi

if [ -s "${TLS_DIR}/tls.crt" ] && [ -s "${TLS_DIR}/tls.key" ]; then
    ARGS+=(--listen-tls "0.0.0.0:${MCP_TLS_PORT}" --tls-cert "${TLS_DIR}/tls.crt" --tls-key "${TLS_DIR}/tls.key")
    # the names clients on other machines use for this one
    HOST="$(hostname)"
    for name in "${HOST}" "${HOST,,}" "$(hostname -f 2>/dev/null)" $(hostname -I 2>/dev/null); do
        [ -n "${name}" ] && ARGS+=(--allowed-host "${name}")
    done
    rm -f "${STATE_DIR}/no-tls"
else
    touch "${STATE_DIR}/no-tls"
fi
exec /opt/gucef-mcp/current/bin/gucefMcpLocalLlm "${ARGS[@]}"
EOF
chmod 755 "${INSTALL_ROOT}/run.sh"

cat > "${INSTALL_ROOT}/run-trueforge-ui.sh" <<'EOF'
#!/bin/bash
# Starts the TrueForge chat UI of the service gucef-trueforge, written by llm/mcp/install.sh. It has no login
. /etc/gucef-mcp/config.env
STATE_DIR=/var/lib/gucef-mcp
[ -s "${STATE_DIR}/llm-api-key" ] && LOCAL_LLM_API_KEY="$(cat "${STATE_DIR}/llm-api-key")" && export LOCAL_LLM_API_KEY
export LOCAL_LLM_ENDPOINTS_FILE="${STATE_DIR}/endpoints" LLM_PORT="${MCP_LLM_PORT}"
export TRUEFORGE_IMAGE="${MCP_TRUEFORGE_IMAGE}" TRUEFORGE_MEMORY="${MCP_TRUEFORGE_MEMORY}" TRUEFORGE_CPUS="${MCP_TRUEFORGE_CPUS}"
export TRUEFORGE_UI_DATA_DIR="${STATE_DIR}/trueforge"
export TRUEFORGE_UI_PORT="${MCP_TRUEFORGE_UI_PORT}" TRUEFORGE_UI_BIND="${MCP_TRUEFORGE_UI_BIND}"
export TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN="${MCP_TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN}"
export TRUEFORGE_UI_ALLOWED_HOSTS="${MCP_TRUEFORGE_UI_ALLOWED_HOSTS}"
export TRUEFORGE_UI_NETWORK="${MCP_TRUEFORGE_UI_NETWORK}" TRUEFORGE_UI_ALLOW_SHELL="${MCP_TRUEFORGE_UI_ALLOW_SHELL}"
# the MCP servers of this machine, through a gate outside the container: their tokens stay here
if [ "${MCP_TRUEFORGE_UI_MCP}" = "true" ]; then
    export TRUEFORGE_UI_MCP_LLM_URL="http://127.0.0.1:${MCP_PORT}/mcp"
    export TRUEFORGE_UI_MCP_LLM_TOKEN_FILES="${STATE_DIR}/lab-token:${STATE_DIR}/token"
    [ "${MCP_TRUEFORGE_UI_MCP_CI}" = "true" ] && export TRUEFORGE_UI_MCP_CI_ENV="${CI_MCP_HTTP_ENV}"
    export TRUEFORGE_UI_MCP_ENABLE="${MCP_TRUEFORGE_UI_MCP_ENABLE}" TRUEFORGE_UI_MCP_DIRS="${MCP_TRUEFORGE_UI_MCP_DIRS}"
fi
exec /opt/gucef-mcp/current/bin/trueforge-ui.sh "$@"
EOF
chmod 755 "${INSTALL_ROOT}/run-trueforge-ui.sh"

UNIT_CHANGED=false
write_unit() {
    local file="$1" content="$2"
    if [ "$(cat "${file}" 2>/dev/null)" != "${content}" ]; then
        echo "${content}" > "${file}"
        UNIT_CHANGED=true
    fi
}
write_unit "${UNIT_DIR}/${SERVICE}.service" "$(cat <<EOF
[Unit]
Description=GUCEF MCP server: local LLM tools for Claude sessions
After=network-online.target
Wants=network-online.target

[Service]
User=${SERVICE_USER}
Group=${SERVICE_GROUP}
WorkingDirectory=${SERVICE_HOME}
ExecStart=${INSTALL_ROOT}/run.sh
Restart=on-failure
RestartSec=5
KillSignal=SIGTERM
TimeoutStopSec=30

[Install]
WantedBy=multi-user.target
EOF
)"
# HTTPS starts once the certificate of the node is there, the lab MCP token is used once it is there
write_unit "${UNIT_DIR}/${SERVICE}-tls.path" "$(cat <<EOF
[Unit]
Description=Restarts gucef-mcp for the certificate of the node and the lab MCP token once they are there

[Path]
PathChanged=${STATE_DIR}/tls/tls.key
PathChanged=${STATE_DIR}/lab-token
Unit=${SERVICE}-tls.service

[Install]
WantedBy=multi-user.target
EOF
)"
write_unit "${UNIT_DIR}/${SERVICE}-tls.service" "$(cat <<EOF
[Unit]
Description=Restarts gucef-mcp when it runs without the certificate or the lab MCP token and they are there

[Service]
Type=oneshot
ExecStart=/bin/sh -c 'if { [ -e ${STATE_DIR}/no-tls ] && [ -s ${STATE_DIR}/tls/tls.key ]; } || { [ -e ${STATE_DIR}/own-token ] && [ -s ${STATE_DIR}/lab-token ]; }; then systemctl try-restart ${SERVICE}.service; fi'
EOF
)"

# the chat UI of TrueForge, only where it is asked for
if [ "${MCP_TRUEFORGE_UI}" = "true" ]; then
    write_unit "${UNIT_DIR}/${UI_SERVICE}.service" "$(cat <<EOF
[Unit]
Description=TrueForge chat UI against the local LLM server (no login)
After=network-online.target docker.service
Wants=network-online.target

[Service]
User=${SERVICE_USER}
Group=${SERVICE_GROUP}
WorkingDirectory=${STATE_DIR}
ExecStart=${INSTALL_ROOT}/run-trueforge-ui.sh
Restart=always
RestartSec=10
KillMode=mixed
KillSignal=SIGTERM
TimeoutStopSec=60

[Install]
WantedBy=multi-user.target
EOF
)"
elif [ -e "${UNIT_DIR}/${UI_SERVICE}.service" ]; then
    systemctl disable --now "${UI_SERVICE}.service" > /dev/null 2>&1
    rm -f "${UNIT_DIR}/${UI_SERVICE}.service"
    systemctl daemon-reload
    echo "Removed the service ${UI_SERVICE}; its data stays in ${STATE_DIR}/trueforge."
fi

systemctl enable --quiet "${SERVICE}.service" "${SERVICE}-tls.path"
[ "${UNIT_CHANGED}" = "true" ] && systemctl daemon-reload
# a path unit watches the paths it had when it started: it starts again so that it watches those of its definition
systemctl stop "${SERVICE}-tls.service" > /dev/null 2>&1
systemctl restart "${SERVICE}-tls.path"
# a service that runs with a token of its own while the lab MCP token is there, or without HTTPS while the
# certificate is there, starts again to take them
STALE=false
{ [ -e "${STATE_DIR}/own-token" ] && [ -s "${STATE_DIR}/lab-token" ]; } && STALE=true
{ [ -e "${STATE_DIR}/no-tls" ] && [ -s "${STATE_DIR}/tls/tls.key" ]; } && STALE=true
if ! systemctl is-active --quiet "${SERVICE}.service"; then
    systemctl start "${SERVICE}.service"
elif [ "${VERSION}" != "${CURRENT_VERSION}" ] || [ "${CONFIG_CHANGED}" = "true" ] || [ "${UNIT_CHANGED}" = "true" ] || [ "${STALE}" = "true" ]; then
    echo "Restarting ${SERVICE}: work that runs on it now is ended."
    systemctl restart "${SERVICE}.service"
fi

# ready when the local listener answers
for _ in $(seq 1 60); do
    { [ -s "${STATE_DIR}/token" ] || [ -s "${STATE_DIR}/lab-token" ]; } && curl -s -o /dev/null -m 2 "http://127.0.0.1:${MCP_PORT}/mcp" && break
    sleep 1
done
TOKEN="$(cat "${STATE_DIR}/lab-token" 2>/dev/null)"
[ -n "${TOKEN}" ] || TOKEN="$(cat "${STATE_DIR}/token" 2>/dev/null)"
INIT='{"jsonrpc":"2.0","id":1,"method":"initialize","params":{"protocolVersion":"2025-11-25","capabilities":{},"clientInfo":{"name":"install.sh","version":"1"}}}'
if [ -n "${TOKEN}" ] && curl -s -m 30 -H "Authorization: Bearer ${TOKEN}" -H "Content-Type: application/json" \
        -H "Accept: application/json, text/event-stream" -d "${INIT}" "http://127.0.0.1:${MCP_PORT}/mcp" | grep -q '"result"'; then
    echo "${SERVICE} answers on http://127.0.0.1:${MCP_PORT}/mcp"
else
    echo "ERROR: ${SERVICE} does not answer. See: journalctl -u ${SERVICE} -n 50"
    exit 1
fi

UI_PROBLEM=false
if [ "${MCP_TRUEFORGE_UI}" = "true" ]; then
    # wrong settings (an unknown tool, a directory that cannot be allowed) are reported here, not by a failing service
    if UI_CHECK="$(as_user "${INSTALL_ROOT}/run-trueforge-ui.sh" --check 2>&1)"; then
        echo "${UI_CHECK}" | grep -E 'MCP|WARNING'
    else
        echo "${UI_CHECK}"
        UI_PROBLEM=true
    fi
    if [ "${MCP_TRUEFORGE_UI_MCP}" = "true" ]; then
        if [ "${MCP_TRUEFORGE_UI_MCP_CI}" = "true" ] && [ ! -f "${CI_MCP_HTTP_ENV}" ]; then
            echo "The CI tools reach the TrueForge UI once the CI MCP server serves HTTP here: sudo ${SCRIPT_DIR}/../../ci/mcp/install.sh"
            echo "  (without a lab CI: MCP_TRUEFORGE_UI_MCP_CI=false)"
        fi
        case " ${MCP_TRUEFORGE_UI_MCP_ENABLE//,/ } " in
            *" switch_local_model "*)
                [ -n "${MCP_SWITCH_COMMAND}" ] || echo "WARNING: switch_local_model is enabled for TrueForge, but this server cannot switch models (MCP_ALLOW_SWITCH)." ;;
        esac
        case " ${MCP_TRUEFORGE_UI_MCP_ENABLE//,/ } " in
            *" run_and_digest "*)
                [ -n "${MCP_ALLOW_COMMANDS}" ] || echo "WARNING: run_and_digest is enabled for TrueForge, but MCP_ALLOW_COMMANDS is empty." ;;
        esac
    fi
fi
if [ "${MCP_TRUEFORGE_UI}" = "true" ] && [ "${UI_PROBLEM}" != "true" ]; then
    systemctl enable --quiet "${UI_SERVICE}.service"
    if ! systemctl is-active --quiet "${UI_SERVICE}.service"; then
        systemctl start "${UI_SERVICE}.service"
    elif [ "${VERSION}" != "${CURRENT_VERSION}" ] || [ "${CONFIG_CHANGED}" = "true" ] || [ "${UNIT_CHANGED}" = "true" ]; then
        echo "Restarting ${UI_SERVICE}: a running turn of its chat ends."
        systemctl restart "${UI_SERVICE}.service"
    fi
    UI_ADDRESS="${MCP_TRUEFORGE_UI_BIND}"
    case "${UI_ADDRESS}" in 0.0.0.0|::) UI_ADDRESS="127.0.0.1" ;; *:*) UI_ADDRESS="[${UI_ADDRESS}]" ;; esac
    UI_URL="http://${UI_ADDRESS}:${MCP_TRUEFORGE_UI_PORT}/"
    UI_READY=false
    for _ in $(seq 1 90); do
        curl -sf -o /dev/null -m 2 "${UI_URL}api/v1/capabilities" && UI_READY=true && break
        sleep 1
    done
    if [ "${UI_READY}" = "true" ]; then
        echo "TrueForge chat UI: ${UI_URL}  -  NO LOGIN: whoever reaches it controls it, every user of this machine included."
    else
        echo "WARNING: the TrueForge UI does not answer on ${UI_URL}. See: journalctl -u ${UI_SERVICE} -n 50"
    fi
    case "${MCP_TRUEFORGE_UI_BIND}" in
        127.*|localhost|::1) ;;
        *) echo "WARNING: the TrueForge UI listens on ${MCP_TRUEFORGE_UI_BIND} WITHOUT LOGIN: anyone who can reach it is its administrator." ;;
    esac
fi

# ---------------------------------------------------------------------------
# The node tells the cluster whether its service switches models (server nodes)
# ---------------------------------------------------------------------------
NODE_DETECT="${SCRIPT_DIR}/../../nvidia/node_detect.sh"
if [ -r "${MCP_SWITCH_KUBECONFIG}" ] && [ -r "${NODE_DETECT}" ] && command -v kubectl > /dev/null 2>&1; then
    # shellcheck source=../../nvidia/node_detect.sh
    . "${NODE_DETECT}"
    NODE="$(gucef_k8s_node_name "${MCP_SWITCH_KUBECONFIG}")"
    if [ -n "${NODE}" ]; then
        if [ -n "${MCP_SWITCH_COMMAND}" ]; then
            LABEL="gucef.org/mcp-switch=true"
        else
            LABEL="gucef.org/mcp-switch-"
        fi
        kubectl --kubeconfig "${MCP_SWITCH_KUBECONFIG}" label node "${NODE}" "${LABEL}" --overwrite > /dev/null 2>&1 ||
            echo "WARNING: node ${NODE} could not be labelled; other MCP services may not name it for model switching."
    fi
fi

# ---------------------------------------------------------------------------
# Claude Code of the user
# ---------------------------------------------------------------------------
CLAUDE_BIN="$(as_user bash -lc 'command -v claude' 2>/dev/null)"
LOCAL_URL="http://127.0.0.1:${MCP_PORT}/mcp"
if [ "${MCP_REGISTER_CLAUDE}" = "true" ] && [ -n "${CLAUDE_BIN}" ]; then
    # registered again each time: the token may have changed
    as_user "${CLAUDE_BIN}" mcp remove "${MCP_CLAUDE_NAME}" --scope user > /dev/null 2>&1
    if as_user "${CLAUDE_BIN}" mcp add --transport http "${MCP_CLAUDE_NAME}" "${LOCAL_URL}" --scope user \
            --header "Authorization: Bearer ${TOKEN}" > /dev/null; then
        echo "Registered ${MCP_CLAUDE_NAME} with Claude Code of ${SERVICE_USER}; sessions started from now on have it."
    else
        echo "WARNING: registering with Claude Code failed."
    fi
fi

HOST="$(hostname)"
echo ""
echo "gucef-mcp ${VERSION} runs as ${SERVICE_USER}."
if [ "${MCP_REGISTER_CLAUDE}" != "true" ] || [ -z "${CLAUDE_BIN}" ]; then
    echo "  Local Claude Code:"
    echo "    claude mcp add --transport http ${MCP_CLAUDE_NAME} ${LOCAL_URL} --scope user --header \"Authorization: Bearer \$(sudo cat ${STATE_DIR}/token)\""
fi
if [ -s "${STATE_DIR}/tls/tls.crt" ]; then
    echo "  From another machine (it trusts ${STATE_DIR}/tls/ca.crt of this one, copied there):"
    echo "    export NODE_EXTRA_CA_CERTS=/path/to/gucef-mcp-ca.crt    (before starting claude)"
    echo "    claude mcp add --transport http ${HOST,,}-llm https://${HOST}:${MCP_TLS_PORT}/mcp --scope user --header \"Authorization: Bearer <token of ${STATE_DIR}/token>\""
else
    echo "  HTTPS for other machines starts once this node's certificate is there: run llm/mcp/cluster.sh on a server"
    echo "  (llm/setup.sh does) after this machine joined the cluster."
fi
if [ "${UI_PROBLEM}" = "true" ]; then
    echo ""
    echo "ERROR: gucef-mcp is installed, but the TrueForge UI cannot start with these settings (see above) and was left as"
    echo "       it is. Correct ${SETTINGS_FILE} and run this again."
    exit 1
fi
