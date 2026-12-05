#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the device tools of the chat bots in namespace devicecontrol. Idempotent.
#
# - gucefMcpDevices, which offers devices_list, device_get and device_command over MCP at
#   http://devicecontrol.devicecontrol.svc.cluster.local:38795/mcp, for clients with the token of the Secret
#   devicecontrol-credentials. It mirrors the devices of one Home Assistant over its WebSocket API and, with
#   DEVICES_WIIM_HOSTS, controls WiiM streamers directly over their local API.
# - The Home Assistant: the one ../homeassistant installed in this cluster, found by itself with the token file that
#   script wrote; another one with DEVICES_HA_URL and DEVICES_HA_TOKEN_FILE in config.env.
# - A NetworkPolicy lets only namespace matrix reach it, and lets it reach only the API of that Home Assistant and
#   of the WiiM streamers.
# - Commands are taken for lights, switches and media players (DEVICES_COMMAND_TYPES); other devices can be looked at.
#
# ../matrix/setup.sh runs this when MATRIX_DEVICE_USERS is set. Settings: config.env (see config.env.example).
# A new access token of Home Assistant reaches the service with the next run.
#
# Usage: setup.sh [--force-import]
#   --force-import  import the image into k3s again (k3s was reinstalled, or its images were removed)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="/etc/rancher/k3s/k3s.yaml"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="devicecontrol"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

BUILD_ARGS=()
case "$1" in
    "") ;;
    --force-import) BUILD_ARGS+=(--force-import) ;;
    *) echo "Usage: $0 [--force-import]" >&2; exit 1 ;;
esac

DEVICES_HA_URL=""
DEVICES_HA_TOKEN_FILE=""
DEVICES_HA_CA_FILE=""
DEVICES_COMMAND_TYPES="light,switch,media_player"
DEVICES_WIIM_HOSTS=""
DEVICES_WIIM_CA_FILE=""
DEVICES_WIIM_TLS_NAME=""
DEVICES_WIIM_ALLOW_UNVERIFIED_TLS="false"
DEVICES_HA_IGNORE=""
if [ -f "${SCRIPT_DIR}/config.env" ]; then
    set -a
    source <(sed 's/\r//' "${SCRIPT_DIR}/config.env")
    set +a
fi
DEVICES_COMMAND_TYPES="${DEVICES_COMMAND_TYPES// /}"
[[ "${DEVICES_COMMAND_TYPES}" =~ ^[a-z_]+(,[a-z_]+)*$ ]] || fail "DEVICES_COMMAND_TYPES must be capability types separated by commas, such as light,switch,media_player."
[ -z "${DEVICES_HA_URL}" ] || [[ "${DEVICES_HA_URL}" =~ ^wss?://[A-Za-z0-9.-]+(:[0-9]+)?(/[A-Za-z0-9._/-]*)?$ ]] \
    || fail "DEVICES_HA_URL must be a ws:// or wss:// address, such as ws://homeassistant.local:8123/api/websocket."
[ -z "${DEVICES_HA_CA_FILE}" ] || [ -r "${DEVICES_HA_CA_FILE}" ] || fail "DEVICES_HA_CA_FILE ${DEVICES_HA_CA_FILE} cannot be read."
DEVICES_WIIM_HOSTS="${DEVICES_WIIM_HOSTS// /}"
IPV4='([0-9]{1,3}\.){3}[0-9]{1,3}'
[ -z "${DEVICES_WIIM_HOSTS}" ] || [[ "${DEVICES_WIIM_HOSTS}" =~ ^${IPV4}(:[0-9]+)?(,${IPV4}(:[0-9]+)?)*$ ]] \
    || fail "DEVICES_WIIM_HOSTS must be IPv4 addresses (with :PORT where it is not 443) separated by commas, such as 192.0.2.21,192.0.2.22."
[ -z "${DEVICES_WIIM_CA_FILE}" ] || [ -r "${DEVICES_WIIM_CA_FILE}" ] || fail "DEVICES_WIIM_CA_FILE ${DEVICES_WIIM_CA_FILE} cannot be read."
[ -z "${DEVICES_WIIM_TLS_NAME}" ] || [[ "${DEVICES_WIIM_TLS_NAME}" =~ ^[A-Za-z0-9.-]+$ ]] || fail "DEVICES_WIIM_TLS_NAME must be a host name."
[ -z "${DEVICES_WIIM_TLS_NAME}" ] || [ -n "${DEVICES_WIIM_CA_FILE}" ] || fail "DEVICES_WIIM_TLS_NAME goes with DEVICES_WIIM_CA_FILE."
[[ "${DEVICES_WIIM_ALLOW_UNVERIFIED_TLS}" =~ ^(true|false)$ ]] || fail "DEVICES_WIIM_ALLOW_UNVERIFIED_TLS must be true or false."
if [ -n "${DEVICES_WIIM_HOSTS}" ] && [ -z "${DEVICES_WIIM_CA_FILE}" ] && [ "${DEVICES_WIIM_ALLOW_UNVERIFIED_TLS}" != "true" ]; then
    fail "A WiiM answers HTTPS with a self-signed certificate." \
         "Set DEVICES_WIIM_CA_FILE to that certificate, or DEVICES_WIIM_ALLOW_UNVERIFIED_TLS=true for the home network."
fi
# a streamer both know is one device, served by the WiiM backend
[ -n "${DEVICES_HA_IGNORE}" ] || [ -z "${DEVICES_WIIM_HOSTS}" ] || DEVICES_HA_IGNORE="linkplay"
[ "${DEVICES_HA_IGNORE}" != "none" ] || DEVICES_HA_IGNORE=""
DEVICES_HA_IGNORE="${DEVICES_HA_IGNORE// /}"
[ -z "${DEVICES_HA_IGNORE}" ] || [[ "${DEVICES_HA_IGNORE}" =~ ^[A-Za-z0-9_.:-]+(,[A-Za-z0-9_.:-]+)*$ ]] \
    || fail "DEVICES_HA_IGNORE must be entity ids, INTEGRATION:UNIQUE_ID or integrations separated by commas."

command -v openssl >/dev/null 2>&1 || fail "openssl is not installed." "sudo apt-get install -y openssl"
${KC} get nodes >/dev/null 2>&1 \
    || fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."
# the image is imported into the containerd of this machine, so the pod runs here
DEVICES_NODE=$(hostname | tr '[:upper:]' '[:lower:]')
${KC} get node "${DEVICES_NODE}" >/dev/null 2>&1 || fail "This machine (${DEVICES_NODE}) is not a node of the cluster." "Run this on a node."

# The value of KEY in a config file of KEY=value lines, without quotes; empty when the file or the key is absent
file_setting()
{
    [ -f "$1" ] || return 0
    sed 's/\r//' "$1" | grep -E "^$2=" | tail -n 1 | cut -d= -f2- | sed -e 's/^"\(.*\)"$/\1/' -e "s/^'\(.*\)'\$/\1/"
}

# The Home Assistant: from config.env, else the one of ../homeassistant. That one runs on the network of its node, so
# what the pod reaches is the address of a node; every node is allowed, as Home Assistant may move to another one.
NODE_ADDRESSES=$(${KC} get nodes -o jsonpath='{range .items[*].status.addresses[?(@.type=="InternalIP")]}{.address}{"\n"}{end}' 2>/dev/null \
    | grep -E '^([0-9]{1,3}\.){3}[0-9]{1,3}$')
if [ -z "${DEVICES_HA_URL}" ]; then
    ${KC} -n homeassistant get svc homeassistant >/dev/null 2>&1 \
        || fail "No Home Assistant found." "Install it with ../homeassistant/setup.sh, or set DEVICES_HA_URL and DEVICES_HA_TOKEN_FILE in config.env."
    DEVICES_HA_PORT=$(${KC} -n homeassistant get svc homeassistant -o jsonpath='{.spec.ports[0].port}')
    [[ "${DEVICES_HA_PORT}" =~ ^[0-9]+$ ]] || fail "Could not read the port of the service homeassistant."
    DEVICES_HA_URL="ws://homeassistant.homeassistant.svc.cluster.local:${DEVICES_HA_PORT}/api/websocket"
    if [ -z "${DEVICES_HA_TOKEN_FILE}" ]; then
        DEVICES_HA_TOKEN_FILE=$(file_setting "${SCRIPT_DIR}/../homeassistant/config.env" HA_TOKEN_FILE)
        [ -n "${DEVICES_HA_TOKEN_FILE}" ] || DEVICES_HA_TOKEN_FILE="${HOME}/.config/gucef-k3s/homeassistant.token"
    fi
    HA_ADDRESSES="${NODE_ADDRESSES}"
else
    HA_HOST=$(echo "${DEVICES_HA_URL}" | sed -E 's|^wss?://([^:/]+).*|\1|')
    DEVICES_HA_PORT=$(echo "${DEVICES_HA_URL}" | sed -nE 's|^wss?://[^:/]+:([0-9]+).*|\1|p')
    if [ -z "${DEVICES_HA_PORT}" ]; then
        [[ "${DEVICES_HA_URL}" == wss://* ]] && DEVICES_HA_PORT=443 || DEVICES_HA_PORT=80
    fi
    if [[ "${HA_HOST}" == *.svc.cluster.local ]]; then
        HA_ADDRESSES="${NODE_ADDRESSES}"
    elif [[ "${HA_HOST}" =~ ^([0-9]{1,3}\.){3}[0-9]{1,3}$ ]]; then
        HA_ADDRESSES="${HA_HOST}"
    else
        HA_ADDRESSES=$(getent ahostsv4 "${HA_HOST}" 2>/dev/null | awk '{print $1}' | sort -u)
        [ -n "${HA_ADDRESSES}" ] || fail "The name ${HA_HOST} of DEVICES_HA_URL does not resolve here." "Give its address in DEVICES_HA_URL."
    fi
    [ -n "${DEVICES_HA_TOKEN_FILE}" ] || fail "DEVICES_HA_URL is set without DEVICES_HA_TOKEN_FILE."
fi
[ -s "${DEVICES_HA_TOKEN_FILE}" ] && [ -r "${DEVICES_HA_TOKEN_FILE}" ] \
    || fail "The access token of Home Assistant cannot be read from ${DEVICES_HA_TOKEN_FILE}." \
            "../homeassistant/setup.sh writes it; for another installation set DEVICES_HA_TOKEN_FILE in config.env."
DEVICES_HA_PEERS_YAML=""
for address in ${HA_ADDRESSES}; do
    DEVICES_HA_PEERS_YAML+=$'\n        - ipBlock:\n            cidr: '"${address}/32"
done
[ -n "${DEVICES_HA_PEERS_YAML}" ] || fail "Could not find the address of Home Assistant for the NetworkPolicy."
DEVICES_CA_ARGS=""
[ -z "${DEVICES_HA_CA_FILE}" ] || DEVICES_CA_ARGS=$'\n            - --ha-ca-file\n            - /etc/gucef-mcp-devices/ha-ca.crt'

# The WiiM streamers: their arguments and an egress rule per streamer
DEVICES_WIIM_ARGS=""
DEVICES_WIIM_EGRESS_YAML=""
[ -z "${DEVICES_HA_IGNORE}" ] || DEVICES_WIIM_ARGS+=$'\n            - --ha-ignore\n            - "'"${DEVICES_HA_IGNORE}"'"'
if [ -n "${DEVICES_WIIM_HOSTS}" ]; then
    DEVICES_WIIM_ARGS+=$'\n            - --wiim-hosts\n            - "'"${DEVICES_WIIM_HOSTS}"'"'
    [ -z "${DEVICES_WIIM_CA_FILE}" ] || DEVICES_WIIM_ARGS+=$'\n            - --wiim-ca-file\n            - /etc/gucef-mcp-devices/wiim-ca.crt'
    [ -z "${DEVICES_WIIM_TLS_NAME}" ] || DEVICES_WIIM_ARGS+=$'\n            - --wiim-tls-name\n            - '"${DEVICES_WIIM_TLS_NAME}"
    [ "${DEVICES_WIIM_ALLOW_UNVERIFIED_TLS}" != "true" ] || DEVICES_WIIM_ARGS+=$'\n            - --wiim-allow-unverified-tls'
    for host in ${DEVICES_WIIM_HOSTS//,/ }; do
        address="${host%%:*}"
        port=443
        [ "${host}" = "${address}" ] || port="${host#*:}"
        DEVICES_WIIM_EGRESS_YAML+=$'\n    - to:\n        - ipBlock:\n            cidr: '"${address}/32"$'\n      ports:\n        - protocol: TCP\n          port: '"${port}"
    done
fi

BUILD_LOG=$(mktemp)
SECRET_DIR=$(mktemp -d)
trap 'rm -rf "${BUILD_LOG}" "${SECRET_DIR}"' EXIT
chmod 700 "${SECRET_DIR}"
bash "${SCRIPT_DIR}/build-image.sh" "${BUILD_ARGS[@]}" | tee "${BUILD_LOG}"
[ "${PIPESTATUS[0]}" -eq 0 ] || fail "Making the image of the device tools failed."
DEVICES_MCP_IMAGE=$(tail -n 1 "${BUILD_LOG}")

${KC} create namespace ${NAMESPACE} --dry-run=client -o yaml | ${KC} apply -f - >/dev/null || fail "Creating namespace ${NAMESPACE} failed."
# the token the clients present is made once and kept in the cluster; the token of Home Assistant is taken along at
# every run, so a new one arrives
${KC} -n ${NAMESPACE} get secret devicecontrol-credentials -o jsonpath='{.data.token}' 2>/dev/null | base64 -d > "${SECRET_DIR}/token"
[ -s "${SECRET_DIR}/token" ] || openssl rand -hex 32 | tr -d '\n' > "${SECRET_DIR}/token"
tr -d '\r\n' < "${DEVICES_HA_TOKEN_FILE}" > "${SECRET_DIR}/ha-token"
SECRET_FILES=(--from-file=token="${SECRET_DIR}/token" --from-file=ha-token="${SECRET_DIR}/ha-token")
[ -z "${DEVICES_HA_CA_FILE}" ] || SECRET_FILES+=(--from-file=ha-ca.crt="${DEVICES_HA_CA_FILE}")
[ -z "${DEVICES_WIIM_CA_FILE}" ] || SECRET_FILES+=(--from-file=wiim-ca.crt="${DEVICES_WIIM_CA_FILE}")
${KC} -n ${NAMESPACE} create secret generic devicecontrol-credentials "${SECRET_FILES[@]}" --dry-run=client -o yaml \
    | ${KC} apply -f - >/dev/null || fail "Storing the Secret devicecontrol-credentials failed."

# Prints the template with ${NAME} replaced by the value of variable NAME, for each NAME given
render()
{
    local content name value
    content=$(cat "$1"); shift
    shopt -u patsub_replacement 2>/dev/null
    for name in "$@"; do
        value="${!name}"
        content="${content//\$\{${name}\}/${value}}"
    done
    printf '%s\n' "${content}"
}
# a changed setting or token starts a new pod
DEVICES_CONFIG_HASH=$( { cat "${SCRIPT_DIR}/deployment.yaml.tmpl"; echo "${DEVICES_HA_URL} ${DEVICES_COMMAND_TYPES} ${DEVICES_WIIM_ARGS}";
    ${KC} -n ${NAMESPACE} get secret devicecontrol-credentials -o jsonpath='{.data}'; } | sha256sum | cut -c1-16)
render "${SCRIPT_DIR}/deployment.yaml.tmpl" DEVICES_CONFIG_HASH DEVICES_NODE DEVICES_MCP_IMAGE DEVICES_HA_URL DEVICES_COMMAND_TYPES \
    DEVICES_CA_ARGS DEVICES_WIIM_ARGS DEVICES_HA_PEERS_YAML DEVICES_HA_PORT DEVICES_WIIM_EGRESS_YAML | ${KC} apply -f - || fail "Applying the deployment failed."
${KC} -n ${NAMESPACE} rollout status deployment/devicecontrol --timeout=5m \
    || fail "The device tools did not start." "Check: ${KC} -n ${NAMESPACE} logs deploy/devicecontrol"

# whether it got into Home Assistant: the backend says so in the log
CONNECTED=false
for attempt in 1 2 3 4 5 6; do
    if ${KC} -n ${NAMESPACE} logs deploy/devicecontrol --tail=200 2>/dev/null | grep -q 'signed in to Home Assistant'; then
        CONNECTED=true
        break
    fi
    sleep 5
done
if [ "${CONNECTED}" = "true" ]; then
    echo "Device tools: running, connected to ${DEVICES_HA_URL}."
else
    echo "Device tools: running for ${DEVICES_HA_URL}; whether it got in is not in the log yet:" >&2
    echo "         ${KC} -n ${NAMESPACE} logs deploy/devicecontrol" >&2
fi
[ -z "${DEVICES_WIIM_HOSTS}" ] || echo "WiiM streamers controlled directly: ${DEVICES_WIIM_HOSTS}"
echo "Commands for: ${DEVICES_COMMAND_TYPES}"
