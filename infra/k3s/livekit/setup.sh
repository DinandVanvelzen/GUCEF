#!/bin/bash
# ---------------------------------------------------------------------------
# Installs LiveKit as the MatrixRTC backend of the Matrix server (../matrix), so Element Call, the calls of Element X and
# Element Web, works, and a bot can answer such a call. Namespace livekit. Idempotent.
#
# - livekit-server: the SFU. Media on hostPorts >= 30000 of the node (one UDP port, one TCP port, optionally TURN/UDP).
# - lk-jwt-service: the MatrixRTC authorization service, an application service of the Matrix server.
# - HTTPS paths on the host of the Matrix server, through Traefik: /livekit/sfu (the SFU) and /livekit/jwt.
# - The API key and the tokens of the application service are generated once (secrets.env) and kept.
# - The Matrix server is configured for it by ../matrix/setup.sh, which this script runs at the end.
# - The call bridge (bot-bridge): a bot of the chat hub answers Element Call calls. Installed when its parts are there.
#
# Options:
#   --dry-run          render and check everything, change nothing in the cluster and write no secrets
#   --render-dir DIR   with --dry-run: keep the rendered manifests in DIR
#   --no-matrix        do not run ../matrix/setup.sh at the end
# ---------------------------------------------------------------------------
# builds and caches go to the folders of the user who runs this; it asks for sudo itself where it needs it
[ "$(id -u)" -ne 0 ] || { echo "ERROR: Run this as your own user, not as root or through sudo: it asks for sudo itself where it needs it." >&2; exit 1; }

# The variables are read by name in lk_render, which shellcheck cannot see
# shellcheck disable=SC2034
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/lib.sh"
source "${SCRIPT_DIR}/../common/image-import.sh"

DRY_RUN=false
RUN_MATRIX=true
KEEP_DIR=""
while [ $# -gt 0 ]; do
    case "$1" in
        --dry-run) DRY_RUN=true; shift ;;
        --render-dir) [ -n "$2" ] || lk_fail "--render-dir needs a folder."; KEEP_DIR="$2"; shift 2 ;;
        --no-matrix) RUN_MATRIX=false; shift ;;
        *) echo "Usage: $0 [--dry-run [--render-dir DIR]] [--no-matrix]"; exit 1 ;;
    esac
done

lk_load_config
lk_preflight
lk_detect

# SECRET_DIR: the secret values of the bridge as files (kubectl --from-file), removed on exit, also with --render-dir
SECRET_DIR=$(mktemp -d)
if [ -n "${KEEP_DIR}" ]; then
    mkdir -p "${KEEP_DIR}"
    RENDER_DIR="${KEEP_DIR}"
    trap 'rm -rf "${SECRET_DIR}"' EXIT
else
    RENDER_DIR=$(mktemp -d)
    trap 'rm -rf "${RENDER_DIR}" "${SECRET_DIR}"' EXIT
fi
chmod 700 "${RENDER_DIR}" "${SECRET_DIR}"

# Applies a manifest, or in a dry run only checks that it is a valid Kubernetes document
apply_file()
{
    if [ "${DRY_RUN}" = "true" ]; then
        ${KC} apply --dry-run=client --validate=false -f "$1" >/dev/null || lk_fail "$1 is not a valid manifest."
    else
        ${KC} apply -f "$1" || lk_fail "Applying $1 failed."
    fi
}

# Storage is not needed; the SFU keeps nothing. The ports must be free on the node: another hostPort user would stop the pod.
echo "Host:          ${LIVEKIT_HOST}  (SFU ${LIVEKIT_SFU_URL}, authorization ${LIVEKIT_JWT_URL})"
echo "Node:          ${LIVEKIT_NODE}, media address ${LIVEKIT_ADDRESS}"
echo "Media ports:   UDP ${LIVEKIT_UDP_PORT}, TCP ${LIVEKIT_TCP_PORT}$([ "${LIVEKIT_TURN}" = "true" ] && echo ", TURN UDP ${LIVEKIT_TURN_UDP_PORT} (relay ${LIVEKIT_TURN_RELAY_START}-${LIVEKIT_TURN_RELAY_END})")"
echo "Certificate:   $([ "${LIVEKIT_SELF_SIGNED}" = "true" ] && echo 'self-signed (given to lk-jwt-service as the authority to trust)' || echo 'from the ClusterIssuer of the Matrix server')"
[ "${DRY_RUN}" = "false" ] || echo "DRY RUN: nothing is changed in the cluster."

# ---------------------------------------------------------------------------
# Namespace and credentials
# ---------------------------------------------------------------------------
if [ "${DRY_RUN}" = "true" ]; then
    LIVEKIT_API_KEY="APIDRYRUNKEY"
    LIVEKIT_API_SECRET="dry-run-secret"
else
    ${KC} create namespace ${NAMESPACE} --dry-run=client -o yaml | ${KC} apply -f -
    bash "${SCRIPT_DIR}/create-sealed-secret.sh" || lk_fail "Failed to create the sealed secret."
    ${KC} apply -f "${SCRIPT_DIR}/sealed-secret.yaml" -n ${NAMESPACE} || lk_fail "Applying sealed-secret.yaml failed."
    EXPECTED_KEY=$(lk_local_secret LIVEKIT_API_KEY)
    EXPECTED_HS=$(lk_local_secret LIVEKIT_HS_TOKEN)
    echo "Waiting for secret livekit-credentials..."
    for _ in $(seq 1 30); do
        [ "$(lk_secret API_KEY)" = "${EXPECTED_KEY}" ] && [ "$(lk_secret HS_TOKEN)" = "${EXPECTED_HS}" ] && break
        sleep 2
    done
    [ "$(lk_secret API_KEY)" = "${EXPECTED_KEY}" ] && [ "$(lk_secret HS_TOKEN)" = "${EXPECTED_HS}" ] \
        || lk_fail "Secret livekit-credentials was not created or does not match secrets.env." \
                   "After a cluster rebuild, delete sealed-secret.yaml and run ./setup.sh again."
    LIVEKIT_API_KEY=$(lk_secret API_KEY)
    LIVEKIT_API_SECRET=$(lk_secret API_SECRET)
fi

# ---------------------------------------------------------------------------
# Configuration of the SFU (Secret: it holds the API key) and the manifests
# ---------------------------------------------------------------------------
LIVEKIT_TURN_YAML=""
LIVEKIT_TURN_PORT_YAML=""
LIVEKIT_TURN_NETPOL_YAML=""
if [ "${LIVEKIT_TURN}" = "true" ]; then
    LIVEKIT_TURN_YAML=$'turn:\n  enabled: true\n  domain: '"${LIVEKIT_HOST}"$'\n  udp_port: '"${LIVEKIT_TURN_UDP_PORT}"$'\n  relay_range_start: '"${LIVEKIT_TURN_RELAY_START}"$'\n  relay_range_end: '"${LIVEKIT_TURN_RELAY_END}"
    LIVEKIT_TURN_PORT_YAML=$'            - name: turn-udp\n              containerPort: '"${LIVEKIT_TURN_UDP_PORT}"$'\n              hostPort: '"${LIVEKIT_TURN_UDP_PORT}"$'\n              protocol: UDP'
    LIVEKIT_TURN_NETPOL_YAML=$'        - protocol: UDP\n          port: '"${LIVEKIT_TURN_UDP_PORT}"$'\n        - protocol: UDP\n          port: '"${LIVEKIT_TURN_RELAY_START}"$'\n          endPort: '"${LIVEKIT_TURN_RELAY_END}"
    for (( P=LIVEKIT_TURN_RELAY_START; P<=LIVEKIT_TURN_RELAY_END; P++ )); do
        LIVEKIT_TURN_PORT_YAML+=$'\n            - name: relay-'"${P}"$'\n              containerPort: '"${P}"$'\n              hostPort: '"${P}"$'\n              protocol: UDP'
    done
fi
lk_render "${SCRIPT_DIR}/manifests/livekit.yaml.tmpl" LIVEKIT_TCP_PORT LIVEKIT_UDP_PORT LIVEKIT_ADDRESS LIVEKIT_API_KEY LIVEKIT_API_SECRET LIVEKIT_TURN_YAML \
    | grep -v '^$' > "${RENDER_DIR}/livekit.yaml"
LIVEKIT_CONFIG_HASH=$(sha256sum "${RENDER_DIR}/livekit.yaml" | cut -c1-16)

# lk-jwt-service: the certificate to trust for the Matrix server, when that is self-signed
LIVEKIT_JWT_TLS_ENV_YAML=""
LIVEKIT_CA_VOLUMEMOUNT_YAML=""
LIVEKIT_CA_VOLUME_YAML=""
# the call bridge asks lk-jwt-service for its token over the same address as the clients, so it needs the certificate too
LIVEKIT_BRIDGE_CA_ENV_YAML=""
LIVEKIT_BRIDGE_CA_VOLUMEMOUNT_YAML=""
LIVEKIT_BRIDGE_CA_VOLUME_YAML=""
if [ "${LIVEKIT_SELF_SIGNED}" = "true" ]; then
    ${KC} -n ${MATRIX_NAMESPACE} get secret matrix-tls -o jsonpath='{.data.tls\.crt}' | base64 -d > "${RENDER_DIR}/matrix-ca.crt" 2>/dev/null
    [ -s "${RENDER_DIR}/matrix-ca.crt" ] || lk_fail "The certificate of the Matrix server (secret matrix-tls) cannot be read."
    LIVEKIT_JWT_TLS_ENV_YAML=$'            - name: SSL_CERT_FILE\n              value: /etc/matrix-ca/ca.crt'
    LIVEKIT_CA_VOLUMEMOUNT_YAML=$'          volumeMounts:\n            - name: matrix-ca\n              mountPath: /etc/matrix-ca\n              readOnly: true'
    LIVEKIT_CA_VOLUME_YAML=$'      volumes:\n        - name: matrix-ca\n          configMap:\n            name: livekit-matrix-ca'
    LIVEKIT_BRIDGE_CA_ENV_YAML=$'          env:\n            - name: SSL_CERT_FILE\n              value: /etc/matrix-ca/ca.crt'
    LIVEKIT_BRIDGE_CA_VOLUMEMOUNT_YAML=$'            - name: matrix-ca\n              mountPath: /etc/matrix-ca\n              readOnly: true'
    LIVEKIT_BRIDGE_CA_VOLUME_YAML=$'        - name: matrix-ca\n          configMap:\n            name: livekit-matrix-ca'
elif [ "${LIVEKIT_TLS_SKIP_VERIFY}" = "true" ]; then
    LIVEKIT_JWT_TLS_ENV_YAML=$'            - name: LIVEKIT_INSECURE_SKIP_VERIFY_TLS\n              value: YES_I_KNOW_WHAT_I_AM_DOING'
fi
LIVEKIT_JWT_CONFIG_HASH=$(printf '%s\n%s\n%s\n%s' "${LIVEKIT_SFU_URL}" "${LIVEKIT_SERVER_NAME}" "${LIVEKIT_JWT_TLS_ENV_YAML}" "$(cat "${RENDER_DIR}/matrix-ca.crt" 2>/dev/null)" | sha256sum | cut -c1-16)

${KC} -n ${NAMESPACE} create secret generic livekit-config --from-file=livekit.yaml="${RENDER_DIR}/livekit.yaml" \
    --dry-run=client -o yaml > "${RENDER_DIR}/livekit-config-secret.yaml"
apply_file "${RENDER_DIR}/livekit-config-secret.yaml"
if [ -s "${RENDER_DIR}/matrix-ca.crt" ]; then
    ${KC} -n ${NAMESPACE} create configmap livekit-matrix-ca --from-file=ca.crt="${RENDER_DIR}/matrix-ca.crt" \
        --dry-run=client -o yaml > "${RENDER_DIR}/livekit-matrix-ca.yaml"
    apply_file "${RENDER_DIR}/livekit-matrix-ca.yaml"
else
    [ "${DRY_RUN}" = "true" ] || ${KC} -n ${NAMESPACE} delete configmap livekit-matrix-ca --ignore-not-found >/dev/null
fi

lk_render "${SCRIPT_DIR}/manifests/livekit-server.yaml.tmpl" LIVEKIT_NODE LIVEKIT_IMAGE LIVEKIT_UDP_PORT LIVEKIT_TCP_PORT LIVEKIT_TURN_PORT_YAML LIVEKIT_CONFIG_HASH \
    | grep -v '^$' > "${RENDER_DIR}/livekit-server.yaml"
lk_render "${SCRIPT_DIR}/manifests/lk-jwt-service.yaml.tmpl" LIVEKIT_JWT_IMAGE LIVEKIT_SFU_URL LIVEKIT_SERVER_NAME LIVEKIT_HOST LIVEKIT_HOST_ADDRESS \
    LIVEKIT_JWT_TLS_ENV_YAML LIVEKIT_CA_VOLUMEMOUNT_YAML LIVEKIT_CA_VOLUME_YAML LIVEKIT_JWT_CONFIG_HASH | grep -v '^$' > "${RENDER_DIR}/lk-jwt-service.yaml"
lk_render "${SCRIPT_DIR}/manifests/ingress.yaml.tmpl" LIVEKIT_HOST > "${RENDER_DIR}/ingress.yaml"
lk_render "${SCRIPT_DIR}/manifests/networkpolicy.yaml.tmpl" LIVEKIT_UDP_PORT LIVEKIT_TCP_PORT LIVEKIT_TURN_NETPOL_YAML \
    | grep -v '^$' > "${RENDER_DIR}/networkpolicy.yaml"
${KC} -n ${NAMESPACE} create configmap livekit-public \
    --from-literal=sfu_url="${LIVEKIT_SFU_URL}" --from-literal=jwt_url="${LIVEKIT_JWT_URL}" \
    --from-literal=jwt_service_url="http://lk-jwt-service.${NAMESPACE}.svc.cluster.local:8080" \
    --dry-run=client -o yaml > "${RENDER_DIR}/livekit-public.yaml"

if [ "${DRY_RUN}" = "false" ]; then
    PORT_SPECS=("udp/${LIVEKIT_UDP_PORT}" "tcp/${LIVEKIT_TCP_PORT}")
    if [ "${LIVEKIT_TURN}" = "true" ]; then
        PORT_SPECS+=("udp/${LIVEKIT_TURN_UDP_PORT}")
        mapfile -t -O "${#PORT_SPECS[@]}" PORT_SPECS < <(seq -f "udp/%g" "${LIVEKIT_TURN_RELAY_START}" "${LIVEKIT_TURN_RELAY_END}")
    fi
    lk_open_ports "${PORT_SPECS[@]}"
fi
for F in networkpolicy livekit-server lk-jwt-service ingress livekit-public; do
    apply_file "${RENDER_DIR}/${F}.yaml"
done
if [ "${DRY_RUN}" = "false" ]; then
    ${KC} -n ${NAMESPACE} rollout status deployment/livekit-server --timeout=5m \
        || lk_fail "LiveKit did not become ready." "Check: ${KC} -n ${NAMESPACE} logs deploy/livekit-server (a busy hostPort stops the pod)"
    ${KC} -n ${NAMESPACE} rollout status deployment/lk-jwt-service --timeout=5m \
        || lk_fail "lk-jwt-service did not become ready." "Check: ${KC} -n ${NAMESPACE} logs deploy/lk-jwt-service"
fi

# ---------------------------------------------------------------------------
# The Matrix server learns about LiveKit: homeserver.yaml, the application service registration, /.well-known
# Before the call bridge: this run also makes the token and opens the audio socket of the chat hub that the bridge uses
# ---------------------------------------------------------------------------
if [ "${DRY_RUN}" = "true" ]; then
    echo "DRY RUN: ../matrix/setup.sh would be run now."
elif [ "${RUN_MATRIX}" = "true" ]; then
    echo "Configuring the Matrix server for LiveKit (../matrix/setup.sh)"
    bash "${MATRIX_DIR}/setup.sh" || lk_fail "../matrix/setup.sh failed." "LiveKit is installed, the call bridge not yet; fix the problem and run ./setup.sh again."
else
    echo "NOTE: run ../matrix/setup.sh to make the Matrix server use LiveKit."
fi

# ---------------------------------------------------------------------------
# The call bridge: a bot of the chat hub answers Element Call calls
# ---------------------------------------------------------------------------
BRIDGE_STATUS="none (LIVEKIT_BRIDGE=none)"
if [ "${LIVEKIT_BRIDGE}" != "none" ]; then
    BRIDGE_STATUS=""
    BRIDGE_REASON=""
    # the error output of a step on one line, or a note that there is none
    bridge_error_text()
    {
        local text
        text=$(grep -v '^$' "${RENDER_DIR}/bridge-config.err" 2>/dev/null | sed 's/^ERROR: *//; s/^ *//' | tr '\n' ' ' | sed 's/ $//')
        echo "${text:-no error output}"
    }
    # each step leaves BRIDGE_REASON empty when it worked; a missing part skips the bridge, the rest of LiveKit is installed
    if ! ${KC} -n ${MATRIX_NAMESPACE} get deployment chat-hub >/dev/null 2>&1; then
        BRIDGE_REASON="the chat hub of ../matrix is not running (its bots are the accounts the bridge answers with)"
    elif ! BRIDGE_REASON=$(lk_write_bridge_config "${LIVEKIT_BRIDGE_BOT}" "${RENDER_DIR}/bridge.json" 2>"${RENDER_DIR}/bridge-config.err"); then
        # a reason on stdout, or the error of the Matrix configuration (matrix_load_config) on stderr
        [ -n "${BRIDGE_REASON}" ] || BRIDGE_REASON="the configuration of ../matrix cannot be read: $(bridge_error_text)"
    elif ! python3 -I -c 'import json,sys; json.load(open(sys.argv[1]))' "${RENDER_DIR}/bridge.json" 2>/dev/null; then
        BRIDGE_REASON="the configuration of the bridge (${RENDER_DIR}/bridge.json) is not valid JSON"
    elif ! lk_write_bridge_secrets "${LIVEKIT_BRIDGE_BOT}" "${SECRET_DIR}" 2>"${RENDER_DIR}/bridge-config.err"; then
        BRIDGE_REASON="the secrets of the bridge cannot be read: $(bridge_error_text)"
    fi
    rm -f "${RENDER_DIR}/bridge-config.err"
    if [ -n "${BRIDGE_REASON}" ]; then
        [ "${LIVEKIT_BRIDGE}" != "enabled" ] || echo "WARNING: LIVEKIT_BRIDGE=enabled, but ${BRIDGE_REASON}." >&2
        BRIDGE_STATUS="not installed: ${BRIDGE_REASON}"
        [ "${DRY_RUN}" = "true" ] || ${KC} -n ${NAMESPACE} delete deployment lk-bridge --ignore-not-found >/dev/null
    else
        BRIDGE_SECRET_ARGS=()
        for F in "${SECRET_DIR}"/*; do
            BRIDGE_SECRET_ARGS+=("--from-file=$(basename "${F}")=${F}")
        done
        ${KC} -n ${NAMESPACE} create secret generic livekit-bridge-secrets "${BRIDGE_SECRET_ARGS[@]}" --dry-run=client -o yaml > "${RENDER_DIR}/bridge-secret.yaml" \
            || lk_fail "The secret of the bridge could not be rendered."
        ${KC} -n ${NAMESPACE} create configmap livekit-bridge-config --from-file=bridge.json="${RENDER_DIR}/bridge.json" \
            --dry-run=client -o yaml > "${RENDER_DIR}/bridge-config.yaml"
        LIVEKIT_BRIDGE_CONFIG_HASH=$({ cat "${RENDER_DIR}/bridge.json" "${RENDER_DIR}/bridge-secret.yaml"; cat "${RENDER_DIR}/matrix-ca.crt" 2>/dev/null || true; } | sha256sum | cut -c1-16)
        [ -n "${LIVEKIT_BRIDGE_NODE}" ] || LIVEKIT_BRIDGE_NODE=$(hostname | tr '[:upper:]' '[:lower:]')
        if [ "${DRY_RUN}" = "true" ]; then
            LIVEKIT_BRIDGE_IMAGE="gucef-lk-bridge:dry-run"
        elif [ "$(hostname | tr '[:upper:]' '[:lower:]')" != "${LIVEKIT_BRIDGE_NODE,,}" ]; then
            BRIDGE_STATUS="not installed: its image is made on ${LIVEKIT_BRIDGE_NODE}; run ./setup.sh there"
            LIVEKIT_BRIDGE_IMAGE=""
        else
            LIVEKIT_BRIDGE_IMAGE=$(bash "${SCRIPT_DIR}/bot-bridge/build-image.sh" | tail -n 1)
            if [[ ! "${LIVEKIT_BRIDGE_IMAGE}" =~ (^|/)gucef-lk-bridge(-[a-z0-9-]+)?:[^[:space:]]+$ ]]; then
                BRIDGE_STATUS="not installed: the image could not be made"
                LIVEKIT_BRIDGE_IMAGE=""
            fi
        fi
        if [ -n "${LIVEKIT_BRIDGE_IMAGE}" ]; then
            LIVEKIT_BRIDGE_PULL_POLICY=$(image_pull_policy "${LIVEKIT_BRIDGE_IMAGE}")
            lk_render "${SCRIPT_DIR}/manifests/bridge.yaml.tmpl" LIVEKIT_BRIDGE_PULL_POLICY LIVEKIT_BRIDGE_NODE LIVEKIT_BRIDGE_IMAGE LIVEKIT_BRIDGE_CONFIG_HASH \
                LIVEKIT_BRIDGE_CA_ENV_YAML LIVEKIT_BRIDGE_CA_VOLUMEMOUNT_YAML LIVEKIT_BRIDGE_CA_VOLUME_YAML > "${RENDER_DIR}/bridge.yaml"
            apply_file "${RENDER_DIR}/bridge-secret.yaml"
            apply_file "${RENDER_DIR}/bridge-config.yaml"
            apply_file "${RENDER_DIR}/bridge.yaml"
            if [ "${DRY_RUN}" = "false" ]; then
                ${KC} -n ${NAMESPACE} rollout status deployment/lk-bridge --timeout=2m \
                    || echo "WARNING: the bridge did not start. Check: ${KC} -n ${NAMESPACE} logs deploy/lk-bridge" >&2
            fi
            if grep -q '"hub":' "${RENDER_DIR}/bridge.json"; then
                BRIDGE_STATUS="${LIVEKIT_BRIDGE_BOT} answers calls through the chat hub (${LIVEKIT_BRIDGE_IMAGE})"
            else
                BRIDGE_STATUS="${LIVEKIT_BRIDGE_BOT} answers calls by itself, without the chat hub (${LIVEKIT_BRIDGE_IMAGE})"
            fi
        fi
    fi
fi

echo
echo "================================================================"
echo "LiveKit is $([ "${DRY_RUN}" = "true" ] && echo 'checked (dry run).' || echo 'up.')"
echo "  SFU:          ${LIVEKIT_SFU_URL}"
echo "  Media:        UDP ${LIVEKIT_UDP_PORT}, TCP ${LIVEKIT_TCP_PORT} on ${LIVEKIT_ADDRESS} (the phones must reach these)"
echo "  Call bridge:  ${BRIDGE_STATUS}"
echo "  Secrets:      ${SCRIPT_DIR}/secrets.env (copy in ~/.config/gucef-k3s/livekit-secrets.env)"
echo "================================================================"
