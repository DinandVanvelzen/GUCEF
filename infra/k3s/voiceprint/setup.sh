#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the voiceprint service (speaker embeddings for the chat hub: gucefChatHub "speaker") in namespace voiceprint.
# Optional: without it the hub verifies nobody and a tool source with needsVoice is never offered. Idempotent.
#
# - In-cluster API: http://voiceprint.voiceprint.svc.cluster.local:38799/v1  (POST /audio/embeddings, GET /models)
#   Not reachable from the LAN, and from the cluster only for the namespaces of VOICEPRINT_ALLOW_NAMESPACES (NetworkPolicy);
#   every request needs the bearer token of the Secret voiceprint-token.
# - CPU only, no GPU. Stateless: it keeps no audio and no voiceprints (the hub keeps those, sealed).
# - The Python packages and the model live on the volume voiceprint-data-pvc; an init container fetches them (internet needed)
#   and checks the sha256 of the model against container/models.list. The code of the service is a ConfigMap made of
#   container/server.py: no image is built.
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="/etc/rancher/k3s/k3s.yaml"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="voiceprint"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

# shellcheck source=defaults.sh
. "${SCRIPT_DIR}/defaults.sh"
[[ "${VOICEPRINT_PORT}" =~ ^[0-9]+$ ]] && [ "${VOICEPRINT_PORT}" -ge 30000 ] && [ "${VOICEPRINT_PORT}" -le 65535 ] \
    || fail "VOICEPRINT_PORT must be a port from 30000 to 65535, not '${VOICEPRINT_PORT}'."
[[ "${VOICEPRINT_MODEL_ID}" =~ ^[A-Za-z0-9._-]+$ ]] || fail "Invalid VOICEPRINT_MODEL_ID '${VOICEPRINT_MODEL_ID}'."
[[ "${VOICEPRINT_THREADS}" =~ ^[0-9]+$ ]] || fail "VOICEPRINT_THREADS must be a number."
[[ "${VOICEPRINT_MAX_SECONDS}" =~ ^[0-9]+$ ]] || fail "VOICEPRINT_MAX_SECONDS must be a number."
[[ "${VOICEPRINT_IMAGE}" =~ ^[A-Za-z0-9._/:@-]+$ ]] || fail "Invalid VOICEPRINT_IMAGE '${VOICEPRINT_IMAGE}'."
for ns in ${VOICEPRINT_ALLOW_NAMESPACES}; do
    [[ "${ns}" =~ ^[a-z0-9]([-a-z0-9]*[a-z0-9])?$ ]] || fail "Invalid namespace '${ns}' in VOICEPRINT_ALLOW_NAMESPACES."
done

MODEL_LINE=$(grep -v '^#' "${SCRIPT_DIR}/container/models.list" | awk -F'\t' -v id="${VOICEPRINT_MODEL_ID}" '$1 == id' | head -n 1)
[ -n "${MODEL_LINE}" ] || fail "The model ${VOICEPRINT_MODEL_ID} is not in container/models.list."
VOICEPRINT_MODEL_FILE="/data/models/$(echo "${MODEL_LINE}" | cut -f2)"

${KC} get nodes >/dev/null 2>&1 || fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."
command -v curl >/dev/null 2>&1 || fail "curl is not installed." "sudo apt-get install -y curl"
command -v openssl >/dev/null 2>&1 || fail "openssl is not installed." "sudo apt-get install -y openssl"

# Storage class: VOICEPRINT_STORAGE_CLASS if set, else longhorn-jbod when present (everything on it can be downloaded again),
# else the cluster default
if [ -n "${VOICEPRINT_STORAGE_CLASS}" ]; then
    ${KC} get storageclass "${VOICEPRINT_STORAGE_CLASS}" >/dev/null 2>&1 || fail "Storage class ${VOICEPRINT_STORAGE_CLASS} (VOICEPRINT_STORAGE_CLASS) does not exist."
elif ${KC} get storageclass longhorn-jbod >/dev/null 2>&1; then
    VOICEPRINT_STORAGE_CLASS="longhorn-jbod"
else
    VOICEPRINT_STORAGE_CLASS=$(${KC} get storageclass -o jsonpath='{range .items[?(@.metadata.annotations.storageclass\.kubernetes\.io/is-default-class=="true")]}{.metadata.name}{"\n"}{end}' | head -n 1)
    [ -n "${VOICEPRINT_STORAGE_CLASS}" ] || fail "No storage class found." "Set VOICEPRINT_STORAGE_CLASS in config.env."
fi
VOICEPRINT_NODE_YAML="      # no node chosen: the scheduler picks"
if [ -n "${VOICEPRINT_NODE}" ]; then
    VOICEPRINT_NODE="$(${KC} get node "${VOICEPRINT_NODE}" -o jsonpath='{.metadata.labels.kubernetes\.io/hostname}')" \
        || fail "Node ${VOICEPRINT_NODE} (VOICEPRINT_NODE) does not exist."
    VOICEPRINT_NODE_YAML="      nodeSelector:
        kubernetes.io/hostname: ${VOICEPRINT_NODE}"
fi
VOICEPRINT_ALLOW_YAML=""
for ns in ${VOICEPRINT_ALLOW_NAMESPACES}; do
    VOICEPRINT_ALLOW_YAML="${VOICEPRINT_ALLOW_YAML}        - namespaceSelector:
            matchLabels:
              kubernetes.io/metadata.name: ${ns}
"
done
[ -n "${VOICEPRINT_ALLOW_YAML}" ] || fail "VOICEPRINT_ALLOW_NAMESPACES is empty: nobody could reach the service."
echo "Model:         ${VOICEPRINT_MODEL_ID}"
echo "Storage class: ${VOICEPRINT_STORAGE_CLASS}"
echo "Reachable by:  ${VOICEPRINT_ALLOW_NAMESPACES}"

${KC} create namespace ${NAMESPACE} --dry-run=client -o yaml | ${KC} apply -f -

if ${KC} -n ${NAMESPACE} get pvc voiceprint-data-pvc >/dev/null 2>&1; then
    echo "PVC voiceprint-data-pvc exists; keeping it."
else
    ${KC} apply -f - <<EOT
apiVersion: v1
kind: PersistentVolumeClaim
metadata:
  name: voiceprint-data-pvc
  namespace: ${NAMESPACE}
spec:
  accessModes:
    - ReadWriteOnce
  storageClassName: ${VOICEPRINT_STORAGE_CLASS}
  resources:
    requests:
      storage: ${VOICEPRINT_PVC_SIZE}
EOT
fi

# The bearer token: made once, kept. The hub needs a copy in its namespace (README.md)
if ${KC} -n ${NAMESPACE} get secret voiceprint-token >/dev/null 2>&1; then
    echo "Secret voiceprint-token exists; keeping it."
else
    openssl rand -hex 32 | tr -d '\n' | ${KC} -n ${NAMESPACE} create secret generic voiceprint-token --from-file=token=/dev/stdin \
        || fail "The token could not be made."
fi

# The code: the service, the fetcher, the package list and the model list
${KC} -n ${NAMESPACE} create configmap voiceprint-app \
    --from-file=server.py="${SCRIPT_DIR}/container/server.py" \
    --from-file=fetch.py="${SCRIPT_DIR}/container/fetch.py" \
    --from-file=init.sh="${SCRIPT_DIR}/container/init.sh" \
    --from-file=requirements.txt="${SCRIPT_DIR}/container/requirements.txt" \
    --from-file=models.list="${SCRIPT_DIR}/container/models.list" \
    --dry-run=client -o yaml | ${KC} apply -f - || fail "The code of the service could not be applied."

render()
{
    local content name value
    content=$(cat "$1")
    shopt -u patsub_replacement 2>/dev/null
    shift
    for name in "$@"; do
        value="${!name}"
        content="${content//\$\{${name}\}/${value}}"
    done
    printf '%s\n' "${content}"
}

render "${SCRIPT_DIR}/deployment.yaml.tmpl" VOICEPRINT_NODE_YAML VOICEPRINT_IMAGE VOICEPRINT_MODEL_ID VOICEPRINT_MODEL_FILE VOICEPRINT_PORT \
    VOICEPRINT_THREADS VOICEPRINT_MAX_SECONDS VOICEPRINT_MEMORY_LIMIT VOICEPRINT_ALLOW_YAML | grep -v '^$' | ${KC} apply -f - \
    || fail "The deployment could not be applied."
# the code may have changed under a pod that keeps running
${KC} -n ${NAMESPACE} rollout restart deployment/voiceprint >/dev/null
${KC} -n ${NAMESPACE} rollout status deployment/voiceprint --timeout=15m \
    || fail "The voiceprint service did not become ready." "Check: ${KC} -n ${NAMESPACE} logs deploy/voiceprint -c fetch ; ${KC} -n ${NAMESPACE} logs deploy/voiceprint"

# A check through a port-forward: the models answer and a second of silence is refused or embedded without an error
LOCAL_PORT=28799
${KC} -n ${NAMESPACE} port-forward svc/voiceprint ${LOCAL_PORT}:${VOICEPRINT_PORT} >/dev/null 2>&1 &
PF_PID=$!
trap 'kill ${PF_PID} 2>/dev/null' EXIT
for _ in $(seq 1 30); do
    curl -s -m 3 "http://127.0.0.1:${LOCAL_PORT}/health" >/dev/null 2>&1 && break
    sleep 1
done
TOKEN=$(${KC} -n ${NAMESPACE} get secret voiceprint-token -o jsonpath='{.data.token}' | base64 -d)
if curl -s -m 5 -H "Authorization: Bearer ${TOKEN}" "http://127.0.0.1:${LOCAL_PORT}/v1/models" | grep -q "\"${VOICEPRINT_MODEL_ID}\""; then
    echo "The service answers with the model ${VOICEPRINT_MODEL_ID}."
else
    echo "WARNING: the service did not answer as expected: ${KC} -n ${NAMESPACE} logs deploy/voiceprint"
fi
UNAUTHORISED=$(curl -s -m 5 -o /dev/null -w '%{http_code}' "http://127.0.0.1:${LOCAL_PORT}/v1/models")
[ "${UNAUTHORISED}" = "401" ] || echo "WARNING: a request without the token gave HTTP ${UNAUTHORISED}, not 401."

echo
echo "================================================================"
echo "The voiceprint service is up: http://voiceprint.${NAMESPACE}.svc.cluster.local:${VOICEPRINT_PORT}/v1 (in the cluster only, for: ${VOICEPRINT_ALLOW_NAMESPACES})"
echo "  Next, see README.md: the token for the hub, the \"speaker\" section of its configuration, and enrolment."
echo "================================================================"
