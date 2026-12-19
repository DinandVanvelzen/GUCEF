#!/bin/bash
# Installs the lab link, the CI MCP server and the local LLM MCP server on this Mac, natively, for the user that runs it
# (medium of macos/make-media.sh; see README.txt). Idempotent: it installs only what changed and keeps the settings.
#
# Usage: bash install.sh [--secret S] [--approval] [--machine-name NAME] [--claude-command PATH] [--llm-endpoint URL]
#                        [--with-runner [--forgejo-url URL] [--runner-token-file FILE] [--runner-labels LABELS]]
#                        [--with-linux-node [--linux-node-cpus N] [--linux-node-memory SIZE] [--linux-node-disk SIZE]]
#                        [--allow-downgrade] [--no-start]
# The local LLM MCP server chains to the LLM servers of the lab: the lab link of this Mac gets their addresses (and the key) from
# the lab once the machine is approved. With --with-runner the build runners are set up from what the lab link gets from the
# lab as well: for every CI solution the lab gives this Mac (0 to N, by name: forgejo, jenkins, ...) its address, registration
# token and labels (made for this Mac's os and architecture), which the handler of that name (runner-handlers/<name>.sh) uses.
# This Mac only has to be approved on the hub (unless the hub limits a solution); a launchd agent checks every ten minutes, so
# nothing has to be passed by hand.
# --forgejo-url, --runner-token-file and --runner-labels override what the lab gives for the solution forgejo.
# --with-linux-node (DRAFT, see linux-node/README.md) also runs a k3s agent node in a Linux virtual machine of this Mac (Lima, Apple's
# Virtualization framework): the lab link joins it to the cluster like any other machine, so this Mac takes work of the cluster.
# Settings you give are kept in <state dir>/install.conf: a rerun without them reuses them.
# Directories (environment overrides): GUCEF_LAB_HOME (programs), GUCEF_LAB_STATE (state of the lab link),
# GUCEF_LAB_MCP (state of the MCP servers), GUCEF_LAB_AGENTS (launchd plists), GUCEF_LAB_LOGS.

MEDIUM_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
AGENT_LABEL="org.gucef.lablink"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

SECRET=""; APPROVAL=false; MACHINE_NAME=""; CLAUDE_ARG=""; LLM_ENDPOINT=""
WITH_RUNNER=false; FORGEJO_URL_ARG=""; RUNNER_TOKEN_FILE=""; RUNNER_LABELS=""
WITH_LINUX_NODE=false; LINUX_NODE_CPUS=""; LINUX_NODE_MEMORY=""; LINUX_NODE_DISK=""
ALLOW_DOWNGRADE=false; NO_START=false
while [ $# -gt 0 ]; do
    case "$1" in
        --secret) [ $# -ge 2 ] || fail "--secret needs the lab secret"; SECRET="$2"; shift ;;
        --approval) APPROVAL=true ;;
        --machine-name) [ $# -ge 2 ] || fail "--machine-name needs a name"; MACHINE_NAME="$2"; shift ;;
        --claude-command) [ $# -ge 2 ] || fail "--claude-command needs a path"; CLAUDE_ARG="$2"; shift ;;
        --llm-endpoint) [ $# -ge 2 ] || fail "--llm-endpoint needs a URL"; LLM_ENDPOINT="$2"; shift ;;
        --with-runner) WITH_RUNNER=true ;;
        --forgejo-url) [ $# -ge 2 ] || fail "--forgejo-url needs a URL"; FORGEJO_URL_ARG="$2"; shift ;;
        --runner-token-file) [ $# -ge 2 ] || fail "--runner-token-file needs a file"; RUNNER_TOKEN_FILE="$2"; shift ;;
        --runner-labels) [ $# -ge 2 ] || fail "--runner-labels needs labels"; RUNNER_LABELS="$2"; shift ;;
        --with-linux-node) WITH_LINUX_NODE=true ;;
        --linux-node-cpus) [ $# -ge 2 ] || fail "--linux-node-cpus needs a number"; LINUX_NODE_CPUS="$2"; shift ;;
        --linux-node-memory) [ $# -ge 2 ] || fail "--linux-node-memory needs a size, for example 4GiB"; LINUX_NODE_MEMORY="$2"; shift ;;
        --linux-node-disk) [ $# -ge 2 ] || fail "--linux-node-disk needs a size, for example 40GiB"; LINUX_NODE_DISK="$2"; shift ;;
        --allow-downgrade) ALLOW_DOWNGRADE=true ;;
        --no-start) NO_START=true ;;
        -h|--help) sed -n '2,/^# GUCEF_LAB_MCP/p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "Unknown argument: $1" >&2; exit 2 ;;
    esac
    shift
done

[ "$(uname -s)" = "Darwin" ] || fail "this medium installs on macOS" "The medium for Linux machines is made by make-media.sh on Linux."
[ "$(id -u)" -ne 0 ] || fail "run this as the user the work is done as, not as root" "The services are installed for that user (launchd agents, Claude Code registrations)."

INSTALL_ROOT="${GUCEF_LAB_HOME:-${HOME}/Library/Application Support/gucef-lab}"
STATE_DIR="${GUCEF_LAB_STATE:-${HOME}/Library/Application Support/gucef-lablink}"
MCP_DIR="${GUCEF_LAB_MCP:-${HOME}/Library/Application Support/gucef-mcp}"
AGENT_DIR="${GUCEF_LAB_AGENTS:-${HOME}/Library/LaunchAgents}"
LOG_DIR="${GUCEF_LAB_LOGS:-${HOME}/Library/Logs/gucef-lab}"
PLIST="${AGENT_DIR}/${AGENT_LABEL}.plist"
DOMAIN="gui/$(id -u)"
CONF="${STATE_DIR}/install.conf"

case "$(uname -m)" in
    arm64|aarch64) ARCH="arm64" ;;
    x86_64) ARCH="x86_64" ;;
    *) fail "unknown architecture $(uname -m)" ;;
esac
PAYLOAD="${MEDIUM_DIR}/payload/${ARCH}"
[ -d "${PAYLOAD}" ] || fail "this medium has no programs for ${ARCH}" "It holds: $(ls "${MEDIUM_DIR}/payload" 2>/dev/null | tr '\n' ' '). Make a medium on a Mac of this kind (macos/make-media.sh)."
MEDIUM_VERSION="$(tr -d '\r\n ' < "${MEDIUM_DIR}/VERSION" 2>/dev/null)"
[ -n "${MEDIUM_VERSION}" ] || fail "VERSION is missing on the medium"

echo "Checking the medium"
# only the files that are there: an installer package puts the parts that were chosen, not all of them
( cd "${MEDIUM_DIR}" && while read -r sum file; do [ -f "${file}" ] && printf '%s  %s\n' "${sum}" "${file}"; done < SHA256SUMS | shasum -a 256 -c - >/dev/null 2>&1 ) || fail "the checksums of the medium do not match" "The medium is damaged or changed: copy it again."

# a version a.b.c as comparable: returns 0 when $1 is lower than $2
version_lower()
{
    local a="$1" b="$2" i x y
    for i in 1 2 3; do
        x="$(echo "${a}" | cut -d. -f${i})"; y="$(echo "${b}" | cut -d. -f${i})"
        x="${x:-0}"; y="${y:-0}"
        [ "${x}" -lt "${y}" ] && return 0
        [ "${x}" -gt "${y}" ] && return 1
    done
    return 1
}

# the install lock: one installer at a time
mkdir -p "${INSTALL_ROOT}" "${STATE_DIR}" "${MCP_DIR}" "${AGENT_DIR}" "${LOG_DIR}"
chmod 700 "${STATE_DIR}"
LOCK="${INSTALL_ROOT}/.install.lock"
if ! mkdir "${LOCK}" 2>/dev/null; then
    OLD_PID="$(cat "${LOCK}/pid" 2>/dev/null)"
    if [ -n "${OLD_PID}" ] && kill -0 "${OLD_PID}" 2>/dev/null; then
        fail "another installation runs (process ${OLD_PID})"
    fi
    rm -rf "${LOCK}"; mkdir "${LOCK}" || fail "cannot take the install lock ${LOCK}"
fi
echo $$ > "${LOCK}/pid"
trap 'rm -rf "${LOCK}"' EXIT

# settings kept from earlier runs, then what is given now
# shellcheck disable=SC1090
[ -f "${CONF}" ] && . "${CONF}"
[ -n "${MACHINE_NAME}" ] && K_MACHINE_NAME="${MACHINE_NAME}"
[ -n "${CLAUDE_ARG}" ] && K_CLAUDE="${CLAUDE_ARG}"
[ -n "${LLM_ENDPOINT}" ] && K_LLM_ENDPOINT="${LLM_ENDPOINT}"
[ -n "${FORGEJO_URL_ARG}" ] && K_FORGEJO_URL="${FORGEJO_URL_ARG}"
[ -n "${RUNNER_LABELS}" ] && K_RUNNER_LABELS="${RUNNER_LABELS}"
${WITH_RUNNER} && K_WITH_RUNNER=true
${WITH_LINUX_NODE} && K_WITH_LINUX_NODE=true
[ -n "${LINUX_NODE_CPUS}" ] && K_LINUX_NODE_CPUS="${LINUX_NODE_CPUS}"
[ -n "${LINUX_NODE_MEMORY}" ] && K_LINUX_NODE_MEMORY="${LINUX_NODE_MEMORY}"
[ -n "${LINUX_NODE_DISK}" ] && K_LINUX_NODE_DISK="${LINUX_NODE_DISK}"
[ -n "${K_MACHINE_NAME}" ] || K_MACHINE_NAME="$(scutil --get LocalHostName 2>/dev/null || hostname -s)"
K_MACHINE_NAME="$(echo "${K_MACHINE_NAME}" | tr '[:upper:]' '[:lower:]')"

# ---- install the programs: <INSTALL_ROOT>/<version>, "current" points at the active one
CURRENT_VERSION=""
[ -L "${INSTALL_ROOT}/current" ] && CURRENT_VERSION="$(basename "$(readlink "${INSTALL_ROOT}/current")")"
if [ -n "${CURRENT_VERSION}" ] && version_lower "${MEDIUM_VERSION}" "${CURRENT_VERSION}" && ! ${ALLOW_DOWNGRADE}; then
    fail "version ${CURRENT_VERSION} is installed, this medium is ${MEDIUM_VERSION}" "--allow-downgrade installs the older one."
fi
PROGRAMS_CHANGED=false
VERSION_DIR="${INSTALL_ROOT}/${MEDIUM_VERSION}"
if [ ! -d "${VERSION_DIR}" ] || [ ! -f "${VERSION_DIR}/.complete" ]; then
    echo "Installing version ${MEDIUM_VERSION}"
    rm -rf "${VERSION_DIR}.new" "${VERSION_DIR}"
    mkdir -p "${VERSION_DIR}.new"
    cp -R "${PAYLOAD}/." "${VERSION_DIR}.new/" || fail "could not copy the programs"
    # not quarantined (copied from a download or a drive), signed (arm64 refuses unsigned code)
    xattr -dr com.apple.quarantine "${VERSION_DIR}.new" 2>/dev/null
    # ensure_signed FILE IDENTIFIER: a valid signature, and an ad hoc signed program with the fixed identifier macOS keeps its
    # local network permission under (an ad hoc identifier is a hash of the build and changes with it)
    ensure_signed()
    {
        if ! codesign -v "$1" >/dev/null 2>&1; then
            codesign -s - --force ${2:+--identifier "$2"} "$1" >/dev/null 2>&1
        elif [ -n "$2" ] && codesign -dv "$1" 2>&1 | grep -q '^Signature=adhoc' && ! codesign -dv "$1" 2>&1 | grep -q "^Identifier=$2\$"; then
            codesign -s - --force --identifier "$2" "$1" >/dev/null 2>&1
        fi
    }
    for f in "${VERSION_DIR}.new"/*/bin/* "${VERSION_DIR}.new"/*/lib/*.dylib; do
        [ -f "${f}" ] || continue
        case "${f}" in *.sh) continue ;; esac
        case "${f}" in */bin/*) ensure_signed "${f}" "org.gucef.$(basename "${f}")" ;; *) ensure_signed "${f}" "" ;; esac
    done
    mkdir -p "${VERSION_DIR}.new/scripts/forgejo-runner" "${VERSION_DIR}.new/scripts/runner-handlers"
    cp "${MEDIUM_DIR}/forgejo-runner/"*.sh "${VERSION_DIR}.new/scripts/forgejo-runner/" && cp "${MEDIUM_DIR}/runner-handlers/"*.sh "${VERSION_DIR}.new/scripts/runner-handlers/" &&
        cp "${MEDIUM_DIR}/runner-sync.sh" "${VERSION_DIR}.new/scripts/" || fail "could not copy the runner scripts"
    chmod +x "${VERSION_DIR}.new/scripts/runner-sync.sh" "${VERSION_DIR}.new/scripts/forgejo-runner/"*.sh "${VERSION_DIR}.new/scripts/runner-handlers/"*.sh
    # the runner of the version of the cluster, when the medium carries it (macos/make-media.sh --bundle-runner)
    if [ -x "${MEDIUM_DIR}/forgejo-runner/forgejo-runner" ]; then
        cp "${MEDIUM_DIR}/forgejo-runner/forgejo-runner" "${VERSION_DIR}.new/scripts/forgejo-runner/forgejo-runner" || fail "could not copy the runner"
        ensure_signed "${VERSION_DIR}.new/scripts/forgejo-runner/forgejo-runner" "org.gucef.forgejo-runner"
        if [ -r "${MEDIUM_DIR}/forgejo-runner/forgejo-runner.version" ]; then
            cp "${MEDIUM_DIR}/forgejo-runner/forgejo-runner.version" "${VERSION_DIR}.new/scripts/forgejo-runner/" || fail "could not copy the runner version"
        fi
    fi
    if [ -d "${MEDIUM_DIR}/linux-node" ]; then
        mkdir -p "${VERSION_DIR}.new/scripts/linux-node" && cp "${MEDIUM_DIR}/linux-node/"* "${VERSION_DIR}.new/scripts/linux-node/" || fail "could not copy the Linux node scripts"
        chmod +x "${VERSION_DIR}.new/scripts/linux-node/"*.sh
    fi
    touch "${VERSION_DIR}.new/.complete"
    mv "${VERSION_DIR}.new" "${VERSION_DIR}" || fail "could not place the programs"
    PROGRAMS_CHANGED=true
fi
if [ "${CURRENT_VERSION}" != "${MEDIUM_VERSION}" ]; then
    ln -sfn "${MEDIUM_VERSION}" "${INSTALL_ROOT}/current"
    PROGRAMS_CHANGED=true
fi
# keep the last three versions
for old in $(ls -1 "${INSTALL_ROOT}" | grep -E '^[0-9]+\.[0-9]+\.[0-9]+$' | sort -t. -k1,1n -k2,2n -k3,3n | awk -v keep=3 '{a[NR]=$0} END {for (i=1;i<=NR-keep;i++) print a[i]}'); do
    [ "${old}" = "${MEDIUM_VERSION}" ] && continue
    rm -rf "${INSTALL_ROOT:?}/${old}"
done
CURRENT="${INSTALL_ROOT}/current"
LABLINK="${CURRENT}/lablink/bin/gucefLabLink"
[ -x "${LABLINK}" ] || fail "gucefLabLink is not in ${CURRENT}/lablink/bin"

# ---- settings of the lab link
SETTINGS="${STATE_DIR}/settings.env"
if [ ! -f "${SETTINGS}" ]; then
    if [ -f "${MEDIUM_DIR}/lablink.env" ]; then cp "${MEDIUM_DIR}/lablink.env" "${SETTINGS}"
    else
        printf '%s\n' '# Settings of the lab link on this Mac (install.sh reads them; uncomment to change)' \
            '# Address ranges peers may be in, separated by spaces. Empty: the networks of this Mac' '#LAB_ALLOW="192.168.1.0/24"' \
            '#LAB_MDNS=true' '#LAB_BROADCAST=true' '# Machine: ask the cluster for the CI configuration for the CI MCP server' '#LAB_CI=true' > "${SETTINGS}"
    fi
fi
# shellcheck disable=SC1090
set -a; . <(sed 's/\r//' "${SETTINGS}"); set +a

# the networks of this Mac's interfaces, as address ranges
interface_networks()
{
    ifconfig 2>/dev/null | awk '$1 == "inet" && $2 !~ /^127\./ && $2 !~ /^169\.254\./ && $3 == "netmask" { print $2, $4 }' | while read -r addr mask; do
        local a b c d ip m net prefix=0 i=31
        IFS=. read -r a b c d <<< "${addr}"
        m=$(( mask ))
        while [ ${i} -ge 0 ] && [ $(( (m >> i) & 1 )) -eq 1 ]; do prefix=$(( prefix + 1 )); i=$(( i - 1 )); done
        ip=$(( (a << 24) | (b << 16) | (c << 8) | d )); net=$(( ip & m ))
        printf '%d.%d.%d.%d/%d\n' $(( (net >> 24) & 255 )) $(( (net >> 16) & 255 )) $(( (net >> 8) & 255 )) $(( net & 255 )) "${prefix}"
    done | sort -u
}
ALLOW="${LAB_ALLOW}"
[ -n "${ALLOW}" ] || ALLOW="$(interface_networks | tr '\n' ' ')"

# ---- the lab secret
if [ -z "${SECRET}" ] && ! ${APPROVAL}; then
    if [ -s "${MEDIUM_DIR}/lab-secret" ]; then SECRET="$(cat "${MEDIUM_DIR}/lab-secret")"
    elif [ -s "${STATE_DIR}/secret" ]; then SECRET=""      # kept from an earlier run
    elif [ -t 0 ]; then
        printf 'Lab secret of the cluster (empty: wait for approval on the cluster): '
        read -r -s SECRET; echo
    fi
fi
if [ -n "${SECRET}" ]; then
    "${LABLINK}" --state-dir "${STATE_DIR}" --set-secret "${SECRET}" >/dev/null 2>&1 || fail "could not keep the lab secret"
fi

# ---- Claude Code
find_claude()
{
    local candidate
    [ -n "${K_CLAUDE}" ] && [ -x "${K_CLAUDE}" ] && { echo "${K_CLAUDE}"; return; }
    command -v claude 2>/dev/null && return
    for candidate in "${HOME}/.local/bin/claude" "${HOME}/.claude/local/claude" /opt/homebrew/bin/claude /usr/local/bin/claude; do
        [ -x "${candidate}" ] && { echo "${candidate}"; return; }
    done
    "${SHELL:-/bin/zsh}" -lc 'command -v claude' 2>/dev/null | tail -n 1
}
CLAUDE_BIN="$(find_claude)"
[ -n "${CLAUDE_BIN}" ] && K_CLAUDE="${CLAUDE_BIN}"

# ---- the lab link as a launchd agent
xml_escape() { printf '%s' "$1" | sed -e 's/&/\&amp;/g' -e 's/</\&lt;/g' -e 's/>/\&gt;/g'; }
ARGS=( "${LABLINK}" --role machine --state-dir "${STATE_DIR}" --mcp-dir "${MCP_DIR}" --machine-name "${K_MACHINE_NAME}"
       --local-node "${K_MACHINE_NAME}" --claude-user "$(id -un)" --claude-home "${HOME}" --patch-systemctl "" )
[ -n "${CLAUDE_BIN}" ] && ARGS+=( --claude-command "${CLAUDE_BIN}" )
# the Linux node in the virtual machine: the lab link calls the join script when the cluster has a node for this machine, and takes
# the machine for a node once the marker is there
if [ "${K_WITH_LINUX_NODE}" = "true" ]; then
    ARGS+=( --join-script "${CURRENT}/scripts/linux-node/join.sh" --node-marker "${STATE_DIR}/linux-node-joined" )
fi
for range in ${ALLOW}; do ARGS+=( --allow "${range}" ); done
[ "${LAB_MDNS}" = "false" ] && ARGS+=( --no-mdns )
[ "${LAB_BROADCAST}" = "false" ] && ARGS+=( --no-broadcast )
[ "${LAB_CI}" = "false" ] && ARGS+=( --no-ci )
PLIST_TEXT="<?xml version=\"1.0\" encoding=\"UTF-8\"?>
<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">
<plist version=\"1.0\">
<dict>
    <key>Label</key><string>${AGENT_LABEL}</string>
    <key>ProgramArguments</key>
    <array>
"
for arg in "${ARGS[@]}"; do PLIST_TEXT="${PLIST_TEXT}        <string>$(xml_escape "${arg}")</string>
"; done
PLIST_TEXT="${PLIST_TEXT}    </array>
    <key>WorkingDirectory</key><string>$(xml_escape "${STATE_DIR}")</string>
    <key>EnvironmentVariables</key>
    <dict>
        <key>PATH</key><string>$(dirname "${CLAUDE_BIN:-/usr/bin/claude}"):/opt/homebrew/bin:/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin</string>
        <key>HOME</key><string>$(xml_escape "${HOME}")</string>
    </dict>
    <key>RunAtLoad</key><true/>
    <key>KeepAlive</key><dict><key>SuccessfulExit</key><false/></dict>
    <key>ThrottleInterval</key><integer>10</integer>
    <key>StandardOutPath</key><string>$(xml_escape "${LOG_DIR}")/lablink.log</string>
    <key>StandardErrorPath</key><string>$(xml_escape "${LOG_DIR}")/lablink.log</string>
</dict>
</plist>
"
PLIST_CHANGED=false
if [ "$(cat "${PLIST}" 2>/dev/null)" != "$(printf '%s' "${PLIST_TEXT}")" ]; then
    printf '%s' "${PLIST_TEXT}" > "${PLIST}"
    PLIST_CHANGED=true
fi
LOADED=false
launchctl print "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1 && LOADED=true
if ${NO_START}; then
    echo "The lab link agent is written to ${PLIST} and not loaded (--no-start)"
else
    if ${LOADED} && { ${PLIST_CHANGED} || ${PROGRAMS_CHANGED} || [ -n "${SECRET}" ]; }; then
        launchctl bootout "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1
        LOADED=false
    fi
    if ! ${LOADED}; then
        launchctl bootstrap "${DOMAIN}" "${PLIST}" || fail "launchctl could not load ${PLIST}" "The agent loads in the session of a logged in user: run this in a Terminal of that session, not over a bare ssh login. (--no-start installs without loading.)"
    fi
    launchctl kickstart "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1
    echo "The lab link runs as ${AGENT_LABEL}; log: ${LOG_DIR}/lablink.log"
fi

# ---- the MCP servers in Claude Code
register_mcp()
{
    local name="$1"; shift
    "${CLAUDE_BIN}" mcp remove "${name}" --scope user >/dev/null 2>&1
    "${CLAUDE_BIN}" mcp add --scope user "${name}" -- "$@" >/dev/null 2>&1
}
mkdir -p "${MCP_DIR}/ci" "${MCP_DIR}/logs/commands"
CI_CMD=( "${CURRENT}/mcp-ci/bin/gucefMcpCi" --stdio --mode auto --lablink-ci-dir "${MCP_DIR}/ci" )
# the wrapper gives the program the key of the LLM servers that the lab link got from the lab, and nothing else of it
LLM_WRAPPER="${MCP_DIR}/local-llm-run.sh"
LLM_WRAPPER_TEXT="#!/bin/bash
# Starts the local LLM MCP server with the key of the LLM servers of the lab (written by install.sh)
KEY_FILE=\"${MCP_DIR}/lab/llm-api-key\"
[ -r \"\${KEY_FILE}\" ] && export LOCAL_LLM_API_KEY=\"\$(head -n 1 \"\${KEY_FILE}\" | tr -d '\\r\\n ')\"
exec \"${CURRENT}/mcp-local-llm/bin/gucefMcpLocalLlm\" \"\$@\"
"
if [ "$(cat "${LLM_WRAPPER}" 2>/dev/null)" != "$(printf '%s' "${LLM_WRAPPER_TEXT}")" ]; then
    printf '%s' "${LLM_WRAPPER_TEXT}" > "${LLM_WRAPPER}"
fi
chmod 755 "${LLM_WRAPPER}"
mkdir -p "${MCP_DIR}/lab"
LLM_CMD=( "${LLM_WRAPPER}" --agent-script "${CURRENT}/mcp-local-llm/bin/local-agent.sh"
          --endpoints-file "${MCP_DIR}/lab/endpoints" --log-dir "${MCP_DIR}/logs/commands" )
[ -n "${K_LLM_ENDPOINT}" ] && LLM_CMD+=( --endpoint "${K_LLM_ENDPOINT}" )
if [ -n "${CLAUDE_BIN}" ]; then
    register_mcp ci "${CI_CMD[@]}" && echo "Registered the CI MCP server with Claude Code (ci)" || echo "WARNING: could not register ci with Claude Code" >&2
    register_mcp local-llm "${LLM_CMD[@]}" && echo "Registered the local LLM MCP server with Claude Code (local-llm)" || echo "WARNING: could not register local-llm with Claude Code" >&2
else
    echo "NOTE: Claude Code (claude) was not found, so the MCP servers are not registered. Register them when it is installed (this script again, or):"
    echo "    claude mcp add --scope user ci -- ${CI_CMD[*]}"
    echo "    claude mcp add --scope user local-llm -- ${LLM_CMD[*]}"
fi

# ---- the Forgejo build runner: set up from what the lab link got from the lab, by an agent that looks every ten minutes
SYNC_LABEL="org.gucef.lablink-runner-sync"
SYNC_PLIST="${AGENT_DIR}/${SYNC_LABEL}.plist"
SYNC_SCRIPT="${CURRENT}/scripts/runner-sync.sh"
if [ "${K_WITH_RUNNER}" = "true" ]; then
    SYNC_TEXT="<?xml version=\"1.0\" encoding=\"UTF-8\"?>
<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">
<plist version=\"1.0\">
<dict>
    <key>Label</key><string>${SYNC_LABEL}</string>
    <key>ProgramArguments</key>
    <array>
        <string>/bin/bash</string>
        <string>$(xml_escape "${SYNC_SCRIPT}")</string>
    </array>
    <key>EnvironmentVariables</key>
    <dict>
        <key>PATH</key><string>/opt/homebrew/bin:/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin</string>
        <key>HOME</key><string>$(xml_escape "${HOME}")</string>
        <key>GUCEF_LAB_STATE</key><string>$(xml_escape "${STATE_DIR}")</string>
        <key>GUCEF_LAB_MCP</key><string>$(xml_escape "${MCP_DIR}")</string>
        <key>FORGEJO_RUNNER_MACOS_AGENT_DIR</key><string>$(xml_escape "${AGENT_DIR}")</string>
    </dict>
    <key>RunAtLoad</key><true/>
    <key>StartInterval</key><integer>600</integer>
    <key>StandardOutPath</key><string>$(xml_escape "${LOG_DIR}")/runner-sync.log</string>
    <key>StandardErrorPath</key><string>$(xml_escape "${LOG_DIR}")/runner-sync.log</string>
</dict>
</plist>
"
    SYNC_CHANGED=false
    if [ "$(cat "${SYNC_PLIST}" 2>/dev/null)" != "$(printf '%s' "${SYNC_TEXT}")" ]; then
        printf '%s' "${SYNC_TEXT}" > "${SYNC_PLIST}"
        SYNC_CHANGED=true
    fi
    if ${NO_START}; then
        echo "The runner agent is written to ${SYNC_PLIST} and not loaded (--no-start)"
    else
        if launchctl print "${DOMAIN}/${SYNC_LABEL}" >/dev/null 2>&1; then
            ${SYNC_CHANGED} && launchctl bootout "${DOMAIN}/${SYNC_LABEL}" >/dev/null 2>&1
        fi
        launchctl print "${DOMAIN}/${SYNC_LABEL}" >/dev/null 2>&1 || launchctl bootstrap "${DOMAIN}" "${SYNC_PLIST}" || echo "WARNING: launchctl could not load ${SYNC_PLIST}" >&2
        echo "The Forgejo build runner follows what the lab gives this Mac (${SYNC_LABEL}, every ten minutes)"
    fi
    # now too, when the lab has given it already
    RUNNER_ARGS=()
    [ -n "${RUNNER_TOKEN_FILE}" ] && RUNNER_ARGS+=( --token-file "${RUNNER_TOKEN_FILE}" )
    ${NO_START} && RUNNER_ARGS+=( --no-start )
    GUCEF_LAB_STATE="${STATE_DIR}" GUCEF_LAB_MCP="${MCP_DIR}" FORGEJO_RUNNER_MACOS_AGENT_DIR="${AGENT_DIR}" \
        K_WITH_RUNNER=true K_FORGEJO_URL="${K_FORGEJO_URL}" K_RUNNER_LABELS="${K_RUNNER_LABELS}" \
        bash "${SYNC_SCRIPT}" "${RUNNER_ARGS[@]}" || echo "WARNING: the Forgejo build runner is not set up yet (see above); the agent tries again every ten minutes" >&2
elif [ -f "${SYNC_PLIST}" ]; then
    launchctl bootout "${DOMAIN}/${SYNC_LABEL}" >/dev/null 2>&1
    rm -f "${SYNC_PLIST}"
fi

# ---- the Linux node: a virtual machine of this Mac that the lab link joins to the cluster (DRAFT)
if [ "${K_WITH_LINUX_NODE}" = "true" ]; then
    LINUX_NODE_ARGS=()
    ${NO_START} && LINUX_NODE_ARGS+=( --no-start )
    GUCEF_LAB_STATE="${STATE_DIR}" GUCEF_LAB_AGENTS="${AGENT_DIR}" GUCEF_LAB_LOGS="${LOG_DIR}" \
        GUCEF_LINUX_NODE_CPUS="${K_LINUX_NODE_CPUS}" GUCEF_LINUX_NODE_MEMORY="${K_LINUX_NODE_MEMORY}" GUCEF_LINUX_NODE_DISK="${K_LINUX_NODE_DISK}" \
        bash "${CURRENT}/scripts/linux-node/setup.sh" "${LINUX_NODE_ARGS[@]}" || echo "WARNING: the Linux node is not set up (see above); run install.sh again after fixing it" >&2
fi

# ---- keep the settings
{
    for key in K_MACHINE_NAME K_CLAUDE K_LLM_ENDPOINT K_FORGEJO_URL K_RUNNER_LABELS K_WITH_RUNNER K_WITH_LINUX_NODE K_LINUX_NODE_CPUS K_LINUX_NODE_MEMORY K_LINUX_NODE_DISK; do
        eval "value=\${${key}}"
        [ -n "${value}" ] && printf '%s=%q\n' "${key}" "${value}"
    done
} > "${CONF}"
chmod 600 "${CONF}"
printf '%s\n' "${MEDIUM_VERSION}" > "${STATE_DIR}/installed-version"

echo
echo "Installed ${MEDIUM_VERSION} for ${K_MACHINE_NAME}."
if [ ! -s "${STATE_DIR}/secret" ]; then
    echo "This Mac has no lab secret yet: the cluster has to approve it (on the cluster: gucefLabLink --list, then --approve ${K_MACHINE_NAME})."
fi
