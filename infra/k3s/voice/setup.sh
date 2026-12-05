#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the voice assistant in namespace voice: the web page one talks to, and the web server that passes its calls
# on to speech to text (../stt), the language model (../llm) and the voice (../tts). Idempotent.
#
#   ./setup.sh               sets up ../stt and ../tts first (their setup is idempotent), then the page
#   ./setup.sh --page-only   the page and its settings only; the services are set up when they are not there
#
# The browser gives the microphone only to pages on localhost or https:
#   - on this machine:   kubectl -n voice port-forward deploy/voice 38700:8080, then http://localhost:38700
#   - on other devices:  https://<this node>:30790 with the user and password printed at the end; the certificate is
#                        made here, so the browser asks once whether to trust it
# Settings: config.env (see config.env.example)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="voice"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

PAGE_ONLY=false
for arg in "$@"; do
    case "${arg}" in
        --page-only) PAGE_ONLY=true ;;
        *) echo "Usage: $0 [--page-only]"; exit 1 ;;
    esac
done

# shellcheck source=lib.sh
. "${SCRIPT_DIR}/lib.sh"
VOICE_NODEPORT="${VOICE_NODEPORT:-30790}"
VOICE_USER="${VOICE_USER:-voice}"
VOICE_PASSWORD="${VOICE_PASSWORD:-}"
VOICE_HOSTNAMES="${VOICE_HOSTNAMES:-}"
VOICE_TLS_SECRET="${VOICE_TLS_SECRET:-}"

${KC} get nodes >/dev/null 2>&1 || fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."
command -v openssl >/dev/null 2>&1 || fail "openssl is not installed." "sudo apt-get install -y openssl"
[[ "${VOICE_USER}" =~ ^[A-Za-z0-9._-]+$ ]] || fail "Invalid VOICE_USER '${VOICE_USER}'."

# the services behind the page
if [ "${PAGE_ONLY}" != "true" ] || ! ${KC} -n stt get deployment speaches >/dev/null 2>&1; then
    "${SCRIPT_DIR}/../stt/setup.sh" || fail "The speech to text service (../stt) could not be set up."
fi
if [ "${PAGE_ONLY}" != "true" ] || ! ${KC} -n tts get deployment tts >/dev/null 2>&1; then
    "${SCRIPT_DIR}/../tts/setup.sh" || fail "The voice service (../tts) could not be set up."
fi

# The language model
LLM_URL="${VOICE_LLM_URL}"
LLM_KEY="${VOICE_LLM_API_KEY}"
if [ -z "${LLM_URL}" ]; then
    PORT="$(${KC} -n llm get svc llama-server -o jsonpath='{.spec.ports[0].port}' 2>/dev/null)"
    [ -n "${PORT}" ] || fail "There is no language model in the cluster (../llm)." "Install it, or set VOICE_LLM_URL in config.env."
    LLM_URL="http://llama-server.llm.svc.cluster.local:${PORT}/v1"
    [ -n "${LLM_KEY}" ] || LLM_KEY="$(${KC} -n llm get secret llama-server-secrets -o jsonpath='{.data.LLAMA_API_KEY}' 2>/dev/null | base64 -d)"
fi

# The model the speech to text service runs
STT_MODEL_NAME="${VOICE_STT_MODEL}"
if [ -z "${STT_MODEL_NAME}" ]; then
    STT_DEVICE_RUNNING="$(${KC} -n stt get deployment speaches -o jsonpath='{.spec.template.spec.containers[0].env[?(@.name=="WHISPER__INFERENCE_DEVICE")].value}')"
    STT_MODEL_NAME="$(. "${SCRIPT_DIR}/../stt/defaults.sh"; echo "${STT_MODEL:-$(stt_default_model "${STT_DEVICE_RUNNING:-cpu}")}")"
fi

${KC} create namespace ${NAMESPACE} --dry-run=client -o yaml | ${KC} apply -f - || fail "Could not create the namespace."

WORK="$(mktemp -d)"
trap 'rm -rf "${WORK:?}"' EXIT
chmod 700 "${WORK}"

# The certificate: made here for the names of this machine, unless VOICE_TLS_SECRET names one. Made again when the
# names change or it expires within a month.
if [ -z "${VOICE_TLS_SECRET}" ]; then
    VOICE_TLS_SECRET="voice-tls"
    SANS="DNS:localhost,IP:127.0.0.1"
    for address in $(${KC} get nodes -o jsonpath='{range .items[*]}{.status.addresses[?(@.type=="InternalIP")].address}{"\n"}{end}'); do
        SANS="${SANS},IP:${address}"
    done
    for name in $(hostname) $(echo "${VOICE_HOSTNAMES}" | tr ',' ' '); do
        if [[ "${name}" =~ ^[0-9.]+$ ]]; then SANS="${SANS},IP:${name}"; else SANS="${SANS},DNS:${name}"; fi
    done
    EXISTING_SANS="$(${KC} -n ${NAMESPACE} get secret voice-tls -o jsonpath='{.metadata.annotations.gucef\.org/sans}' 2>/dev/null)"
    ${KC} -n ${NAMESPACE} get secret voice-tls -o jsonpath='{.data.tls\.crt}' 2>/dev/null | base64 -d > "${WORK}/old.crt"
    if [ "${EXISTING_SANS}" != "${SANS}" ] || ! openssl x509 -checkend 2592000 -noout -in "${WORK}/old.crt" >/dev/null 2>&1; then
        echo "Making a certificate for ${SANS}"
        openssl req -x509 -newkey rsa:2048 -nodes -days 397 -subj "/CN=voice assistant" -addext "subjectAltName=${SANS}" \
            -addext "extendedKeyUsage=serverAuth" -keyout "${WORK}/tls.key" -out "${WORK}/tls.crt" 2>/dev/null \
            || fail "openssl could not make the certificate."
        ${KC} -n ${NAMESPACE} create secret tls voice-tls --cert="${WORK}/tls.crt" --key="${WORK}/tls.key" --dry-run=client -o yaml \
            | ${KC} apply -f - || fail "Could not store the certificate."
        ${KC} -n ${NAMESPACE} annotate secret voice-tls --overwrite gucef.org/sans="${SANS}" >/dev/null
    fi
fi

# The password of the https port: VOICE_PASSWORD, else the one made before, else a new one
if [ -z "${VOICE_PASSWORD}" ]; then
    VOICE_PASSWORD="$(${KC} -n ${NAMESPACE} get secret voice-password -o jsonpath='{.data.password}' 2>/dev/null | base64 -d)"
fi
[ -n "${VOICE_PASSWORD}" ] || VOICE_PASSWORD="$(openssl rand -hex 9)"
printf '%s' "${VOICE_PASSWORD}" > "${WORK}/password"
${KC} -n ${NAMESPACE} create secret generic voice-password --from-file=password="${WORK}/password" --dry-run=client -o yaml \
    | ${KC} apply -f - || fail "Could not store the password."
printf '%s:%s\n' "${VOICE_USER}" "$(openssl passwd -apr1 -stdin < "${WORK}/password")" > "${WORK}/htpasswd"

voice_config_json "${STT_MODEL_NAME}" > "${WORK}/config.json"
{
    LISTEN_LINES="listen 8443 ssl;
    ssl_certificate /etc/nginx/tls/tls.crt;
    ssl_certificate_key /etc/nginx/tls/tls.key;" SERVER_NAMES="_" AUTH_LINES="auth_basic \"voice assistant\";
    auth_basic_user_file /etc/nginx/conf.d/htpasswd;" \
        voice_nginx_conf "${LLM_URL}" "${LLM_KEY}" "http://speaches.stt.svc.cluster.local:8000/v1" "http://tts.tts.svc.cluster.local:8000" || exit 1
    # plain http for kubectl port-forward, which arrives on the loopback of the pod
    printf 'server { listen 127.0.0.1:8080 default_server; return 421; }\n'
    LISTEN_LINES="listen 127.0.0.1:8080;" SERVER_NAMES="localhost 127.0.0.1" AUTH_LINES="" \
        voice_nginx_conf "${LLM_URL}" "${LLM_KEY}" "http://speaches.stt.svc.cluster.local:8000/v1" "http://tts.tts.svc.cluster.local:8000" || exit 1
} > "${WORK}/default.conf" || fail "Could not render the configuration of the web server."

# the web server reads the password file as its own user
${KC} -n ${NAMESPACE} create secret generic voice-config --from-file=default.conf="${WORK}/default.conf" \
    --from-file=config.json="${WORK}/config.json" --from-file=htpasswd="${WORK}/htpasswd" --dry-run=client -o yaml \
    | ${KC} apply -f - || fail "Could not store the configuration."

files_configmap()
{
    local name="$1" file args=()
    shift
    for file in "$@"; do
        args+=("--from-file=${file}")
    done
    ${KC} -n ${NAMESPACE} create configmap "${name}" "${args[@]}" --dry-run=client -o yaml | ${KC} apply -f -
}
files_configmap voice-web "${SCRIPT_DIR}"/web/* || fail "Could not store the page."
files_configmap voice-scripts "${SCRIPT_DIR}"/container/* "${SCRIPT_DIR}/../tts/container/fetch.sh" || fail "Could not store the scripts."

CONFIG_CHECKSUM="$({ cat "${WORK}/default.conf" "${WORK}/config.json" "${SCRIPT_DIR}"/web/* "${SCRIPT_DIR}"/container/* "${SCRIPT_DIR}/../tts/container/fetch.sh"
    echo "${VOICE_USER}:${VOICE_PASSWORD}"; } | sha256sum | cut -c1-16)"
voice_render "${SCRIPT_DIR}/deployment.yaml.tmpl" VOICE_IMAGE_WEB VOICE_NODEPORT VOICE_TLS_SECRET CONFIG_CHECKSUM \
    | ${KC} apply -f - || fail "The deployment could not be applied."
${KC} -n ${NAMESPACE} rollout status deployment/voice --timeout=10m \
    || fail "The web server did not become ready." "Check: ${KC} -n ${NAMESPACE} logs deploy/voice -c web"

NODE_ADDRESS="$(${KC} get nodes -o jsonpath='{.items[0].status.addresses[?(@.type=="InternalIP")].address}')"
echo
echo "================================================================"
echo "The voice assistant is up. It speaks with the voice '${VOICE_VOICE}'."
echo "  On this machine:   kubectl -n ${NAMESPACE} port-forward deploy/voice 38700:8080"
echo "                     then open http://localhost:38700"
echo "  On other devices:  https://${NODE_ADDRESS}:${VOICE_NODEPORT}   user ${VOICE_USER}, password:"
echo "                     ${KC} -n ${NAMESPACE} get secret voice-password -o jsonpath='{.data.password}' | base64 -d"
echo "  Another voice:     ${SCRIPT_DIR}/../tts/voices.sh add recording.wav family --default"
echo "================================================================"
