#!/bin/bash
# ---------------------------------------------------------------------------
# Installs web search and page reading for the chat bots in namespace websearch. Idempotent.
#
# - SearXNG, a search engine that asks other search engines; it needs no account or key.
# - gucefMcpWeb, which offers web_search and web_read over MCP at
#   http://websearch.websearch.svc.cluster.local:38794/mcp, for clients with the token of the Secret
#   websearch-credentials. A NetworkPolicy lets only namespace matrix reach it, and lets it reach only the public
#   internet.
#
# ../matrix/setup.sh runs this when MATRIX_WEB_USERS is set. Settings: config.env (see config.env.example).
#
# Usage: setup.sh [--build] [--force-import]
#   --build         build the image from this checkout also when the image registry (../registry) has it
#   --force-import  import the image into k3s again (k3s was reinstalled, or its images were removed)
# ---------------------------------------------------------------------------
# builds and caches go to the folders of the user who runs this; it asks for sudo itself where it needs it
[ "$(id -u)" -ne 0 ] || { echo "ERROR: Run this as your own user, not as root or through sudo: it asks for sudo itself where it needs it." >&2; exit 1; }

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="/etc/rancher/k3s/k3s.yaml"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="websearch"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}
source "${SCRIPT_DIR}/../common/image-import.sh"

BUILD_ARGS=()
case "$1" in
    "") ;;
    --build) BUILD_ARGS+=(--build) ;;
    --force-import) BUILD_ARGS+=(--force-import) ;;
    *) echo "Usage: $0 [--build] [--force-import]" >&2; exit 1 ;;
esac

WEBSEARCH_SAFE_SEARCH="1"
WEBSEARCH_CONTACT_URL=""
WEBSEARCH_DENY=""
WEBSEARCH_SEARXNG_IMAGE="searxng/searxng:2026.12.6-410179429"
if [ -f "${SCRIPT_DIR}/config.env" ]; then
    set -a
    source <(sed 's/\r//' "${SCRIPT_DIR}/config.env")
    set +a
fi
case "${WEBSEARCH_SAFE_SEARCH}" in
    0|1|2) ;;
    *) fail "WEBSEARCH_SAFE_SEARCH must be 0, 1 or 2." ;;
esac
[[ "${WEBSEARCH_CONTACT_URL}" =~ ^[A-Za-z0-9.:/@_+~-]*$ ]] || fail "WEBSEARCH_CONTACT_URL holds characters a web or mail address does not have."
[[ "${WEBSEARCH_SEARXNG_IMAGE}" =~ ^[A-Za-z0-9.:/@_-]+$ ]] || fail "Invalid WEBSEARCH_SEARXNG_IMAGE."

command -v openssl >/dev/null 2>&1 || fail "openssl is not installed." "sudo apt-get install -y openssl"
${KC} get nodes >/dev/null 2>&1 \
    || fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."
# the image is imported into the containerd of this machine, so the pod runs here
WEBSEARCH_NODE=$(hostname | tr '[:upper:]' '[:lower:]')
${KC} get node "${WEBSEARCH_NODE}" >/dev/null 2>&1 || fail "This machine (${WEBSEARCH_NODE}) is not a node of the cluster." "Run this on a node."

# The network of an IPv4 range (a.b.c.d/len, the bits after the prefix cleared), as a network policy wants it; fails on an
# octet above 255 or a prefix outside 1-32
network_of()
{
    local ip="${1%/*}" len="${1#*/}" a b c d n mask
    IFS=. read -r a b c d <<< "${ip}"
    (( 10#${a} <= 255 && 10#${b} <= 255 && 10#${c} <= 255 && 10#${d} <= 255 && 10#${len} >= 1 && 10#${len} <= 32 )) || return 1
    n=$(( (10#${a} << 24) | (10#${b} << 16) | (10#${c} << 8) | 10#${d} ))
    mask=$(( (0xFFFFFFFF << (32 - 10#${len})) & 0xFFFFFFFF ))
    n=$(( n & mask ))
    echo "$(( n >> 24 & 255 )).$(( n >> 16 & 255 )).$(( n >> 8 & 255 )).$(( n & 255 ))/$(( 10#${len} ))"
}

# the addresses of the nodes are refused too, also those that are public
WEBSEARCH_DENY_ARGS=""
# the same ranges as exceptions to the egress of the network policy
WEBSEARCH_DENY_NETPOL=""
NODE_ADDRESSES=$(${KC} get nodes -o jsonpath='{range .items[*].status.addresses[*]}{.address}{"\n"}{end}' 2>/dev/null \
    | grep -E '^([0-9]{1,3}\.){3}[0-9]{1,3}$' | sed 's|$|/32|')
for range in ${NODE_ADDRESSES} ${WEBSEARCH_DENY//,/ }; do
    [[ "${range}" =~ ^([0-9]{1,3}\.){3}[0-9]{1,3}(/[0-9]{1,2})?$ ]] || fail "'${range}' in WEBSEARCH_DENY is not an address range such as 203.0.113.7/32."
    [[ "${range}" == */* ]] || range="${range}/32"
    WEBSEARCH_DENY_ARGS+=$'\n            - --deny\n            - '"${range}"
    network=$(network_of "${range}") || fail "'${range}' in WEBSEARCH_DENY is not an address range such as 203.0.113.7/32."
    WEBSEARCH_DENY_NETPOL+=$'\n              - '"${network}"
done

BUILD_LOG=$(mktemp)
trap 'rm -f "${BUILD_LOG}"' EXIT
bash "${SCRIPT_DIR}/build-image.sh" "${BUILD_ARGS[@]}" | tee "${BUILD_LOG}"
[ "${PIPESTATUS[0]}" -eq 0 ] || fail "Making the image of the web tools failed."
WEBSEARCH_MCP_IMAGE=$(tail -n 1 "${BUILD_LOG}")
WEBSEARCH_MCP_PULL_POLICY=$(image_pull_policy "${WEBSEARCH_MCP_IMAGE}")

${KC} create namespace ${NAMESPACE} --dry-run=client -o yaml | ${KC} apply -f - >/dev/null || fail "Creating namespace ${NAMESPACE} failed."
# the token the clients present and the key of SearXNG are made once and kept in the cluster
if ! ${KC} -n ${NAMESPACE} get secret websearch-credentials >/dev/null 2>&1; then
    SECRET_DIR=$(mktemp -d)
    trap 'rm -rf "${BUILD_LOG}" "${SECRET_DIR}"' EXIT
    openssl rand -hex 32 | tr -d '\n' > "${SECRET_DIR}/token"
    openssl rand -hex 32 | tr -d '\n' > "${SECRET_DIR}/searxng-secret"
    ${KC} -n ${NAMESPACE} create secret generic websearch-credentials \
        --from-file=token="${SECRET_DIR}/token" --from-file=searxng-secret="${SECRET_DIR}/searxng-secret" >/dev/null \
        || fail "Creating the Secret websearch-credentials failed."
    rm -rf "${SECRET_DIR}"
fi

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
WEBSEARCH_CONFIG_HASH=$( { cat "${SCRIPT_DIR}/deployment.yaml.tmpl"; echo "${WEBSEARCH_SAFE_SEARCH} ${WEBSEARCH_CONTACT_URL}";
    ${KC} -n ${NAMESPACE} get secret websearch-credentials -o jsonpath='{.data}'; } | sha256sum | cut -c1-16)
render "${SCRIPT_DIR}/deployment.yaml.tmpl" WEBSEARCH_MCP_PULL_POLICY WEBSEARCH_SAFE_SEARCH WEBSEARCH_CONFIG_HASH WEBSEARCH_NODE WEBSEARCH_SEARXNG_IMAGE \
    WEBSEARCH_CONTACT_URL WEBSEARCH_MCP_IMAGE WEBSEARCH_DENY_ARGS WEBSEARCH_DENY_NETPOL | ${KC} apply -f - || fail "Applying the deployment failed."
${KC} -n ${NAMESPACE} rollout status deployment/websearch --timeout=5m \
    || fail "The web search service did not start." "Check: ${KC} -n ${NAMESPACE} logs deploy/websearch -c searxng (or -c mcp)"

# whether the search engines answer from here
if ${KC} -n ${NAMESPACE} exec deploy/websearch -c searxng -- \
        wget -q -T 30 -O - 'http://127.0.0.1:8080/search?format=json&q=wikipedia' 2>/dev/null | grep -q '"url"'; then
    echo "Web search: running, a test search gives results."
else
    echo "WARNING: the web search service runs, but a test search gave no results. The search engines may be unreachable" >&2
    echo "         or turn this address away for a while: ${KC} -n ${NAMESPACE} logs deploy/websearch -c searxng" >&2
fi
