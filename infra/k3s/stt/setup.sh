#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the speech to text service (Speaches: faster-whisper behind the OpenAI transcription API) in namespace
# stt. Idempotent.
#
# - In-cluster API: http://speaches.stt.svc.cluster.local:8000/v1  (POST /audio/transcriptions, GET /models)
#   Not reachable from the LAN: the chat hub (../chathub, gucefChatHub) and other services of the cluster use it.
# - Runs on the CPU of a node; STT_DEVICE=cuda in config.env gives it a GPU of its own.
# - The model is loaded on the first request and kept on the volume speaches-models-pvc. This script loads the
#   model right away, so the first voice message does not wait for the download.
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="/etc/rancher/k3s/k3s.yaml"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="stt"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

STT_MODEL="Systran/faster-whisper-small"
STT_LANGUAGE=""
STT_DEVICE="cpu"
STT_NODE=""
STT_PVC_SIZE="10Gi"
STT_STORAGE_CLASS=""
STT_MEMORY_LIMIT="4Gi"
STT_IMAGE_CPU="ghcr.io/speaches-ai/speaches:0.8.3-cpu@sha256:21e3df06d842fb7802ab470dd77c25f0e8c0d22950e8d8c6ae886e851af53ef8"
STT_IMAGE_CUDA="ghcr.io/speaches-ai/speaches:0.8.3-cuda@sha256:9abc6968a883e77ead9286c38a6ccf3139dcad518b783deeebb7be2ced50e972"
if [ -f "${SCRIPT_DIR}/config.env" ]; then
    set -a
    source <(sed 's/\r//' "${SCRIPT_DIR}/config.env")
    set +a
fi
case "${STT_DEVICE}" in
    cpu|cuda) ;;
    *) fail "STT_DEVICE must be cpu or cuda, not '${STT_DEVICE}'." ;;
esac
[[ "${STT_MODEL}" =~ ^[A-Za-z0-9._/-]+$ ]] || fail "Invalid STT_MODEL '${STT_MODEL}'."

${KC} get nodes >/dev/null 2>&1 || fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."
command -v curl >/dev/null 2>&1 || fail "curl is not installed." "sudo apt-get install -y curl"

# Storage class: STT_STORAGE_CLASS if set, else longhorn-raid when present, else the cluster default
if [ -n "${STT_STORAGE_CLASS}" ]; then
    ${KC} get storageclass "${STT_STORAGE_CLASS}" >/dev/null 2>&1 || fail "Storage class ${STT_STORAGE_CLASS} (STT_STORAGE_CLASS) does not exist."
elif ${KC} get storageclass longhorn-raid >/dev/null 2>&1; then
    STT_STORAGE_CLASS="longhorn-raid"
else
    STT_STORAGE_CLASS=$(${KC} get storageclass -o jsonpath='{range .items[?(@.metadata.annotations.storageclass\.kubernetes\.io/is-default-class=="true")]}{.metadata.name}{"\n"}{end}' | head -n 1)
    [ -n "${STT_STORAGE_CLASS}" ] || fail "No storage class found." "Set STT_STORAGE_CLASS in config.env."
fi

# The node: STT_NODE, else the first node that is not ephemeral (with a GPU for cuda)
if [ -n "${STT_NODE}" ]; then
    ${KC} get node "${STT_NODE}" >/dev/null 2>&1 || fail "Node ${STT_NODE} (STT_NODE) does not exist."
else
    STT_NODE=$(${KC} get nodes -o jsonpath='{range .items[*]}{.metadata.name}{" "}{.status.allocatable.nvidia\.com/gpu}{" "}{.spec.taints[*].key}{"\n"}{end}' 2>/dev/null \
        | awk -v cuda="${STT_DEVICE}" '$0 !~ /gucef.org\/ephemeral/ { if ( cuda != "cuda" || $2 > 0 ) { print $1; exit } }')
    [ -n "${STT_NODE}" ] || fail "No suitable node found$([ "${STT_DEVICE}" = "cuda" ] && echo ' (none with a GPU that is not ephemeral)')." "Set STT_NODE in config.env."
fi
echo "Node:          ${STT_NODE}"
echo "Model:         ${STT_MODEL} on the ${STT_DEVICE}"
echo "Storage class: ${STT_STORAGE_CLASS}"

${KC} create namespace ${NAMESPACE} --dry-run=client -o yaml | ${KC} apply -f -

if ${KC} -n ${NAMESPACE} get pvc speaches-models-pvc >/dev/null 2>&1; then
    echo "PVC speaches-models-pvc exists; keeping it."
else
    ${KC} apply -f - <<EOT
apiVersion: v1
kind: PersistentVolumeClaim
metadata:
  name: speaches-models-pvc
  namespace: ${NAMESPACE}
spec:
  accessModes:
    - ReadWriteOnce
  storageClassName: ${STT_STORAGE_CLASS}
  resources:
    requests:
      storage: ${STT_PVC_SIZE}
EOT
fi

if [ "${STT_DEVICE}" = "cuda" ]; then
    STT_IMAGE="${STT_IMAGE_CUDA}"
    STT_RUNTIME_CLASS_YAML="      runtimeClassName: nvidia"
    STT_GPU_LIMIT_YAML="              nvidia.com/gpu: 1"
else
    STT_IMAGE="${STT_IMAGE_CPU}"
    STT_RUNTIME_CLASS_YAML=""
    STT_GPU_LIMIT_YAML=""
fi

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

render "${SCRIPT_DIR}/deployment.yaml.tmpl" STT_NODE STT_IMAGE STT_MEMORY_LIMIT STT_RUNTIME_CLASS_YAML STT_GPU_LIMIT_YAML | grep -v '^$' | ${KC} apply -f -
${KC} -n ${NAMESPACE} rollout status deployment/speaches --timeout=10m \
    || fail "Speaches did not become ready." "Check: ${KC} -n ${NAMESPACE} logs deploy/speaches"

# Load the model now: the first request would otherwise wait for the download
LOCAL_PORT=28000
${KC} -n ${NAMESPACE} port-forward svc/speaches ${LOCAL_PORT}:8000 >/dev/null 2>&1 &
PF_PID=$!
trap 'kill ${PF_PID} 2>/dev/null' EXIT
for _ in $(seq 1 30); do
    curl -s -m 3 "http://127.0.0.1:${LOCAL_PORT}/health" >/dev/null 2>&1 && break
    sleep 1
done
if curl -s -m 3 "http://127.0.0.1:${LOCAL_PORT}/v1/models" | grep -q "\"${STT_MODEL}\""; then
    echo "Model ${STT_MODEL} is on the volume."
else
    echo "Loading model ${STT_MODEL} (a download of a few hundred MB)..."
    CODE=$(curl -s -m 900 -o /dev/null -w '%{http_code}' -X POST "http://127.0.0.1:${LOCAL_PORT}/v1/models/${STT_MODEL}")
    if [ "${CODE}" = "200" ] || [ "${CODE}" = "201" ]; then
        echo "Model loaded."
    else
        echo "WARNING: loading the model gave HTTP ${CODE}; it is loaded on the first request instead."
    fi
fi

echo
echo "================================================================"
echo "Speech to text is up: http://speaches.${NAMESPACE}.svc.cluster.local:8000/v1 (in the cluster only)"
echo "  model: ${STT_MODEL}${STT_LANGUAGE:+, language ${STT_LANGUAGE}}"
echo "  For the chat hub: \"stt\": { \"baseUrl\": \"http://speaches.${NAMESPACE}.svc.cluster.local:8000/v1\", \"model\": \"${STT_MODEL}\" }"
echo "================================================================"
