#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the asset tools of the chat bots in namespace assettools. Idempotent.
#
# - AssetToolsMcp in its remote mode: a paired device of the asset store service (../assetstore), offering the
#   read-only tools store_search, store_asset, store_pack and render_sheet over MCP at
#   http://assettools.assettools.svc.cluster.local:38798/mcp, for clients with the token of the Secret
#   assettools-credentials.
# - Read only on the side of the server: exposure.json opens no group of tools that change something and denies the
#   read tools the bots do not need (the online stores, jobs, the workbench session); the tool profile "find" limits
#   the list further. The chat hub offers the four tools above to its asset specialist only.
# - The device is paired once: this script opens a pairing window on the asset store service of this cluster
#   (kubectl exec, its admin command pair-open, kind relay, roles owner,mcp, one device, two minutes) and hands the
#   code to the pod through standard input. The credentials of the device stay on the volume assettools-data. For a
#   store outside this cluster (ASSETTOOLS_STORE) it asks for the code of a pairing window opened there.
# - A NetworkPolicy lets only namespace matrix in, and lets the pod reach only the asset store service.
# - Local clients (ASSETTOOLS_LOCAL_PORT, default 38798): the same tools on 127.0.0.1 of this machine, nothing on the
#   LAN. The token goes to ~/.config/gucef-k3s/assettools-mcp.token of the user who runs this, mode
#   600, and the server "assettools" is registered with that user's Claude Code (scope user); a header helper reads the
#   token from that file, so it is not copied into the Claude Code settings.
#
# ../matrix/setup.sh runs this when MATRIX_ASSET_USERS is set. Settings: config.env (see config.env.example).
#
# Usage: setup.sh [--build] [--force-import] [--pair-again]
#   --build         build the image from this checkout also when the image registry (../registry) has it
#   --force-import  import the image into k3s again (k3s was reinstalled, or its images were removed)
#   --pair-again    pair the device again (the store revoked it, or its credentials were lost)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="/etc/rancher/k3s/k3s.yaml"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="assettools"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}
source "${SCRIPT_DIR}/../common/image-import.sh"

# the image is built in the cache of the user and the token goes to the user's folder: run as that user; build-image.sh
# asks for sudo itself, only to import the image into k3s
[ "$(id -u)" -ne 0 ] || fail "Run this as your own user, not as root or through sudo." \
    "It asks for sudo itself where it needs it. Files an earlier run as root left: sudo chown -R \$USER: ~/.cache/gucef-asset-tools"

BUILD_ARGS=()
PAIR_AGAIN=false
for arg in "$@"; do
    case "${arg}" in
        --build) BUILD_ARGS+=(--build) ;;
        --force-import) BUILD_ARGS+=(--force-import) ;;
        --pair-again) PAIR_AGAIN=true ;;
        *) echo "Usage: $0 [--build] [--force-import] [--pair-again]" >&2; exit 1 ;;
    esac
done

ASSETTOOLS_STORE=""
ASSETTOOLS_STORE_NAMESPACE="assetstore"
ASSETTOOLS_PAIRING_PORT="47401"
ASSETTOOLS_DEVICE_NAME="chat assistant"
ASSETTOOLS_LOCAL_PORT="38798"
ASSETTOOLS_REGISTER_CLAUDE="true"
if [ -f "${SCRIPT_DIR}/config.env" ]; then
    set -a
    source <(sed 's/\r//' "${SCRIPT_DIR}/config.env")
    set +a
fi
[ -z "${ASSETTOOLS_STORE}" ] || [[ "${ASSETTOOLS_STORE}" =~ ^[A-Za-z0-9.-]+:[0-9]+$ ]] \
    || fail "ASSETTOOLS_STORE must be HOST:PORT of the session port of the asset store service, such as 192.0.2.10:47400."
[[ "${ASSETTOOLS_STORE_NAMESPACE}" =~ ^[a-z0-9-]+$ ]] || fail "ASSETTOOLS_STORE_NAMESPACE must be the name of a namespace."
[[ "${ASSETTOOLS_PAIRING_PORT}" =~ ^[0-9]+$ ]] || fail "ASSETTOOLS_PAIRING_PORT must be a port number."
# the server accepts a request only when the port of its Host header is the port it listens on (38798), so the local port
# is that port too
[ -z "${ASSETTOOLS_LOCAL_PORT}" ] || [ "${ASSETTOOLS_LOCAL_PORT}" = "38798" ] \
    || fail "ASSETTOOLS_LOCAL_PORT must be empty (no local port) or 38798, the port of the server in the pod."
[[ "${ASSETTOOLS_REGISTER_CLAUDE}" =~ ^(true|false)$ ]] || fail "ASSETTOOLS_REGISTER_CLAUDE must be true or false."
[[ "${ASSETTOOLS_DEVICE_NAME}" =~ ^[A-Za-z0-9\ ._()-]{1,64}$ ]] || fail "ASSETTOOLS_DEVICE_NAME must be 1 to 64 letters, digits, spaces, dots, dashes or brackets."

command -v openssl >/dev/null 2>&1 || fail "openssl is not installed." "sudo apt-get install -y openssl"
${KC} get nodes >/dev/null 2>&1 \
    || fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."
# the image is imported into the containerd of this machine, so the pod runs here
ASSETTOOLS_NODE=$(hostname | tr '[:upper:]' '[:lower:]')
${KC} get node "${ASSETTOOLS_NODE}" >/dev/null 2>&1 || fail "This machine (${ASSETTOOLS_NODE}) is not a node of the cluster." "Run this on a node."

# --- the asset store service -------------------------------------------------
# In this cluster: the Service of ../assetstore. Its pod runs on the network of its node (LAN discovery) or in the pod
# network; the NetworkPolicy allows both.
NODE_ADDRESSES=$(${KC} get nodes -o jsonpath='{range .items[*].status.addresses[?(@.type=="InternalIP")]}{.address}{"\n"}{end}' 2>/dev/null \
    | grep -E '^([0-9]{1,3}\.){3}[0-9]{1,3}$')
STORE_IN_CLUSTER=false
if [ -z "${ASSETTOOLS_STORE}" ]; then
    ${KC} -n "${ASSETTOOLS_STORE_NAMESPACE}" get deployment assetstore >/dev/null 2>&1 \
        || fail "No asset store service in namespace ${ASSETTOOLS_STORE_NAMESPACE}." \
                "Deploy it (../assetstore/README.md), or set ASSETTOOLS_STORE in config.env to a service elsewhere."
    STORE_PORT=$(${KC} -n "${ASSETTOOLS_STORE_NAMESPACE}" get svc assetstore -o jsonpath='{.spec.ports[0].port}' 2>/dev/null)
    [[ "${STORE_PORT}" =~ ^[0-9]+$ ]] || fail "Could not read the port of the Service assetstore in namespace ${ASSETTOOLS_STORE_NAMESPACE}."
    ASSETTOOLS_STORE="assetstore.${ASSETTOOLS_STORE_NAMESPACE}.svc.cluster.local:${STORE_PORT}"
    STORE_ADDRESSES="${NODE_ADDRESSES}"
    STORE_IN_CLUSTER=true
else
    STORE_HOST="${ASSETTOOLS_STORE%:*}"
    if [[ "${STORE_HOST}" =~ ^([0-9]{1,3}\.){3}[0-9]{1,3}$ ]]; then
        STORE_ADDRESSES="${STORE_HOST}"
    else
        STORE_ADDRESSES=$(getent ahostsv4 "${STORE_HOST}" 2>/dev/null | awk '{print $1}' | sort -u)
        [ -n "${STORE_ADDRESSES}" ] || fail "The name ${STORE_HOST} of ASSETTOOLS_STORE does not resolve here." "Give its address in ASSETTOOLS_STORE."
    fi
fi
ASSETTOOLS_STORE_PORT="${ASSETTOOLS_STORE##*:}"
ASSETTOOLS_STORE_PEERS_YAML=""
for address in ${STORE_ADDRESSES}; do
    ASSETTOOLS_STORE_PEERS_YAML+=$'\n        - ipBlock:\n            cidr: '"${address}/32"
done
if [ "${STORE_IN_CLUSTER}" = "true" ]; then
    ASSETTOOLS_STORE_PEERS_YAML+=$'\n        - namespaceSelector:\n            matchLabels:\n              kubernetes.io/metadata.name: '"${ASSETTOOLS_STORE_NAMESPACE}"
fi
[ -n "${ASSETTOOLS_STORE_PEERS_YAML}" ] || fail "Could not find the address of the asset store service for the NetworkPolicy."

# --- the local port --------------------------------------------------------------
# A host port on the loopback address of the node: the portmap plugin of the pod network forwards it to the pod, with
# the node's pod network gateway (the first address of its pod CIDR) or the node's own address as the source.
ASSETTOOLS_LOCAL_PORT_YAML=""
ASSETTOOLS_LOCAL_PEERS_YAML=""
if [ -n "${ASSETTOOLS_LOCAL_PORT}" ]; then
    POD_CIDR=$(${KC} get node "${ASSETTOOLS_NODE}" -o jsonpath='{.spec.podCIDR}' 2>/dev/null)
    [[ "${POD_CIDR}" =~ ^([0-9]{1,3}\.[0-9]{1,3}\.[0-9]{1,3}\.)([0-9]{1,3})/[0-9]{1,2}$ ]] \
        || fail "Could not read the pod CIDR of node ${ASSETTOOLS_NODE} for the local port." "Set ASSETTOOLS_LOCAL_PORT= in config.env to go without it."
    POD_GATEWAY="${BASH_REMATCH[1]}$(( BASH_REMATCH[2] + 1 ))"
    ASSETTOOLS_LOCAL_PORT_YAML=$'\n              hostPort: '"${ASSETTOOLS_LOCAL_PORT}"$'\n              hostIP: 127.0.0.1'
    ASSETTOOLS_LOCAL_PEERS_YAML=$'\n        - ipBlock:\n            cidr: '"${POD_GATEWAY}/32"
    for address in $(${KC} get node "${ASSETTOOLS_NODE}" -o jsonpath='{range .status.addresses[?(@.type=="InternalIP")]}{.address}{"\n"}{end}' \
            | grep -E '^([0-9]{1,3}\.){3}[0-9]{1,3}$'); do
        ASSETTOOLS_LOCAL_PEERS_YAML+=$'\n        - ipBlock:\n            cidr: '"${address}/32"
    done
fi

# --- the image ---------------------------------------------------------------
BUILD_LOG=$(mktemp)
SECRET_DIR=$(mktemp -d)
trap 'rm -rf "${BUILD_LOG}" "${SECRET_DIR}"' EXIT
chmod 700 "${SECRET_DIR}"
bash "${SCRIPT_DIR}/build-image.sh" "${BUILD_ARGS[@]}" | tee "${BUILD_LOG}"
[ "${PIPESTATUS[0]}" -eq 0 ] || fail "Making the image of the asset tools failed."
ASSETTOOLS_IMAGE=$(tail -n 1 "${BUILD_LOG}")
ASSETTOOLS_PULL_POLICY=$(image_pull_policy "${ASSETTOOLS_IMAGE}")
[[ "${ASSETTOOLS_IMAGE}" =~ (^|/)gucef-asset-tools(-[a-z0-9-]+)?:[^[:space:]]+$ ]] || fail "build-image.sh did not name its image."

${KC} create namespace ${NAMESPACE} --dry-run=client -o yaml | ${KC} apply -f - >/dev/null || fail "Creating namespace ${NAMESPACE} failed."
# the token the clients present is made once and kept in the cluster
${KC} -n ${NAMESPACE} get secret assettools-credentials -o jsonpath='{.data.token}' 2>/dev/null | base64 -d > "${SECRET_DIR}/token"
[ -s "${SECRET_DIR}/token" ] || openssl rand -hex 32 | tr -d '\n' > "${SECRET_DIR}/token"
${KC} -n ${NAMESPACE} create secret generic assettools-credentials --from-file=token="${SECRET_DIR}/token" --dry-run=client -o yaml \
    | ${KC} apply -f - >/dev/null || fail "Storing the Secret assettools-credentials failed."
${KC} -n ${NAMESPACE} create configmap assettools-settings --from-file=settings.json="${SCRIPT_DIR}/settings.json" \
    --from-file=exposure.json="${SCRIPT_DIR}/exposure.json" --dry-run=client -o yaml \
    | ${KC} apply -f - >/dev/null || fail "Storing the ConfigMap assettools-settings failed."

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
ASSETTOOLS_CONFIG_HASH=$( { cat "${SCRIPT_DIR}/deployment.yaml.tmpl" "${SCRIPT_DIR}/settings.json" "${SCRIPT_DIR}/exposure.json";
    echo "${ASSETTOOLS_STORE} ${ASSETTOOLS_LOCAL_PORT}"; ${KC} -n ${NAMESPACE} get secret assettools-credentials -o jsonpath='{.data}'; } | sha256sum | cut -c1-16)
render "${SCRIPT_DIR}/deployment.yaml.tmpl" ASSETTOOLS_PULL_POLICY ASSETTOOLS_CONFIG_HASH ASSETTOOLS_NODE ASSETTOOLS_IMAGE ASSETTOOLS_STORE \
    ASSETTOOLS_STORE_PEERS_YAML ASSETTOOLS_STORE_PORT ASSETTOOLS_PAIRING_PORT ASSETTOOLS_LOCAL_PORT_YAML ASSETTOOLS_LOCAL_PEERS_YAML \
    | ${KC} apply -f - || fail "Applying the deployment failed."
${KC} -n ${NAMESPACE} rollout status deployment/assettools --timeout=5m \
    || fail "The asset tools did not start." "Check: ${KC} -n ${NAMESPACE} logs deploy/assettools"

# --- the pairing ---------------------------------------------------------------
# paired: the credential store of the device is on its volume
PAIRED=false
${KC} -n ${NAMESPACE} exec deploy/assettools -c mcp -- test -s /data/credentials/credentials.bin >/dev/null 2>&1 && PAIRED=true
if [ "${PAIRED}" != "true" ] || [ "${PAIR_AGAIN}" = "true" ]; then
    CODE=""
    if [ "${STORE_IN_CLUSTER}" = "true" ]; then
        echo "Pairing the asset tools with the asset store service (a pairing window of two minutes for one device)"
        WINDOW=$(${KC} -n "${ASSETTOOLS_STORE_NAMESPACE}" exec deploy/assetstore -- /opt/assetstore/bin/AssetStoreService \
            --config /opt/assetstore/config/site/AssetStoreService.json --data-dir /data \
            --admin pair-open --kind relay --roles owner,mcp --seconds 120 --count 1 2>/dev/null)
        CODE=$(printf '%s' "${WINDOW}" | sed -n 's/.*"code"[[:space:]]*:[[:space:]]*"\([^"]*\)".*/\1/p' | head -n 1)
        unset WINDOW
        [ -n "${CODE}" ] || fail "The asset store service did not open a pairing window." \
            "Check: ${KC} -n ${ASSETTOOLS_STORE_NAMESPACE} logs deploy/assetstore"
    elif [ -t 0 ]; then
        echo "Open a pairing window on the asset store service at ${ASSETTOOLS_STORE}:"
        echo "  AssetStoreService --admin pair-open --kind relay --roles owner,mcp --seconds 300 --count 1"
        read -r -s -p "and type the code it answers: " CODE
        echo
        [ -n "${CODE}" ] || fail "No code was given: the asset tools are not paired."
    else
        fail "The asset tools are not paired, and the store is outside this cluster." "Run this script in a terminal to type the code of a pairing window."
    fi
    # the code goes through standard input, never into an argument of kubectl or into the cluster
    PAIR_HOST="${ASSETTOOLS_STORE%:*}"
    if ! printf '%s\n' "${CODE}" | ${KC} -n ${NAMESPACE} exec -i deploy/assettools -c mcp -- /bin/sh -c \
        'read -r code; exec /opt/gucef-asset-tools/bin/AssetToolsMcp --remote "$1" --data-dir /data --pairing-endpoint "$2" --device-name "$3" --pair-only --pair-code "$code"' \
        pair "${ASSETTOOLS_STORE}" "${PAIR_HOST}:${ASSETTOOLS_PAIRING_PORT}" "${ASSETTOOLS_DEVICE_NAME}" >/dev/null 2>&1; then
        unset CODE
        fail "The pairing did not work." "Check that the pairing port ${ASSETTOOLS_PAIRING_PORT} of the store can be reached, then run: $0 --pair-again"
    fi
    unset CODE
    echo "Asset tools: paired as \"${ASSETTOOLS_DEVICE_NAME}\" (the store lists it with: AssetStoreService --admin devices)."
fi

# whether the running server reached the store: it says so in the log
CONNECTED=false
for attempt in 1 2 3 4 5 6; do
    if ${KC} -n ${NAMESPACE} logs deploy/assettools -c mcp --tail=300 2>/dev/null | grep -qE 'RemoteAssetStoreService: connected as device|AssetStoreServiceKeeper: the asset store service is (open|connected)'; then
        CONNECTED=true
        break
    fi
    sleep 5
done
if [ "${CONNECTED}" = "true" ]; then
    echo "Asset tools: running, connected to the asset store service at ${ASSETTOOLS_STORE}."
else
    echo "Asset tools: running for ${ASSETTOOLS_STORE}; whether it is connected is not in the log yet:" >&2
    echo "         ${KC} -n ${NAMESPACE} logs deploy/assettools" >&2
fi
echo "Tools (read only): store_search, store_asset, store_pack, render_sheet"

# --- local clients -----------------------------------------------------------------
if [ -n "${ASSETTOOLS_LOCAL_PORT}" ]; then
    CONFIG_DIR="${HOME}/.config/gucef-k3s"
    TOKEN_FILE="${CONFIG_DIR}/assettools-mcp.token"
    HELPER_FILE="${CONFIG_DIR}/assettools-mcp-headers.sh"
    install -d -m 700 "${CONFIG_DIR}" || fail "Could not make ${CONFIG_DIR}."
    install -m 600 "${SECRET_DIR}/token" "${TOKEN_FILE}" || fail "Could not write ${TOKEN_FILE}."
    # prints the header of the MCP requests; Claude Code runs it for each connection (headersHelper)
    printf '%s\n' '#!/bin/sh' "exec printf '{\"Authorization\": \"Bearer %s\"}' \"\$(cat '${TOKEN_FILE}')\"" > "${SECRET_DIR}/helper"
    install -m 700 "${SECRET_DIR}/helper" "${HELPER_FILE}" || fail "Could not write ${HELPER_FILE}."
    LOCAL_URL="http://127.0.0.1:${ASSETTOOLS_LOCAL_PORT}/mcp"
    SERVER_JSON='{"type":"http","url":"'"${LOCAL_URL}"'","headersHelper":"'"${HELPER_FILE}"'"}'

    # whether the port answers: an MCP request without the token is refused (401), not left unanswered
    STATUS=""
    for attempt in 1 2 3 4 5 6; do
        STATUS=$(curl -s -o /dev/null -w '%{http_code}' -m 5 -X POST "${LOCAL_URL}" -H 'Content-Type: application/json' -d '{}' 2>/dev/null)
        [ "${STATUS}" = "401" ] && break
        sleep 5
    done
    if [ "${STATUS}" = "401" ]; then
        echo "Asset tools: local clients at ${LOCAL_URL} (token in ${TOKEN_FILE})."
    else
        echo "Asset tools: ${LOCAL_URL} does not answer as expected (HTTP ${STATUS:-none}); check the portmap plugin of the pod network." >&2
    fi

    if [ "${ASSETTOOLS_REGISTER_CLAUDE}" = "true" ]; then
        if command -v claude >/dev/null 2>&1; then
            claude mcp remove --scope user assettools >/dev/null 2>&1
            if claude mcp add-json --scope user assettools "${SERVER_JSON}" >/dev/null; then
                echo "Asset tools: registered as MCP server \"assettools\" with Claude Code; restart its sessions to load the tools."
            else
                echo "Asset tools: registering with Claude Code failed; by hand: claude mcp add-json --scope user assettools '${SERVER_JSON}'" >&2
            fi
        else
            echo "Asset tools: Claude Code is not on the PATH; to register later: claude mcp add-json --scope user assettools '${SERVER_JSON}'"
        fi
    fi
fi
