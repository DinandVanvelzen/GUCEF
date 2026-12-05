#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the speech to text service (Speaches: faster-whisper behind the OpenAI transcription API) in namespace
# stt. Idempotent.
#
# - In-cluster API: http://speaches.stt.svc.cluster.local:8000/v1  (POST /audio/transcriptions, GET /models)
#   Not reachable from the LAN: the chat hub (../chathub, gucefChatHub) and other services of the cluster use it.
# - Runs on the media GPU of the node (../nvidia/media_gpu.sh: not the GPUs of the LLM server), else on the CPU.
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

# shellcheck source=defaults.sh
. "${SCRIPT_DIR}/defaults.sh"
# shellcheck source=../nvidia/media_gpu.sh
. "${SCRIPT_DIR}/../nvidia/media_gpu.sh"
case "${STT_DEVICE}" in
    auto|cpu|cuda) ;;
    *) fail "STT_DEVICE must be auto, cpu or cuda, not '${STT_DEVICE}'." ;;
esac

${KC} get nodes >/dev/null 2>&1 || fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."
command -v curl >/dev/null 2>&1 || fail "curl is not installed." "sudo apt-get install -y curl"

# Storage class: STT_STORAGE_CLASS if set, else longhorn-jbod when present (the models can be downloaded again, so no
# redundancy is needed), else the cluster default
if [ -n "${STT_STORAGE_CLASS}" ]; then
    ${KC} get storageclass "${STT_STORAGE_CLASS}" >/dev/null 2>&1 || fail "Storage class ${STT_STORAGE_CLASS} (STT_STORAGE_CLASS) does not exist."
elif ${KC} get storageclass longhorn-jbod >/dev/null 2>&1; then
    STT_STORAGE_CLASS="longhorn-jbod"
else
    STT_STORAGE_CLASS=$(${KC} get storageclass -o jsonpath='{range .items[?(@.metadata.annotations.storageclass\.kubernetes\.io/is-default-class=="true")]}{.metadata.name}{"\n"}{end}' | head -n 1)
    [ -n "${STT_STORAGE_CLASS}" ] || fail "No storage class found." "Set STT_STORAGE_CLASS in config.env."
fi

# The node (STT_NODE, else one whose GPU is free for this) and its media GPU
[ "${STT_DEVICE}" = "cpu" ] && STT_GPU="none"
gucef_media_node "${KC}" "${STT_NODE}" "${STT_GPU}" "${STT_MIN_VRAM_MIB}" || fail "${MEDIA_GPU_REASON}" "Check STT_NODE and STT_GPU in config.env."
STT_NODE="${MEDIA_NODE}"
gucef_media_gpu_yaml
if [ "${MEDIA_GPU_MODE}" = "none" ]; then
    [ "${STT_DEVICE}" != "cuda" ] || fail "STT_DEVICE=cuda, but there is no GPU for it: ${MEDIA_GPU_REASON}." "Set STT_GPU to a GPU UUID, or STT_DEVICE=auto."
    STT_DEVICE="cpu"
else
    STT_DEVICE="cuda"
fi
STT_MODEL="${STT_MODEL:-$(stt_default_model "${STT_DEVICE}")}"
[[ "${STT_MODEL}" =~ ^[A-Za-z0-9._/-]+$ ]] || fail "Invalid STT_MODEL '${STT_MODEL}'."
STT_NODE="$(${KC} get node "${STT_NODE}" -o jsonpath='{.metadata.labels.kubernetes\.io/hostname}')"
echo "Node:          ${STT_NODE}"
echo "Model:         ${STT_MODEL}"
echo "Device:        ${STT_DEVICE}${MEDIA_GPU_UUID:+ ${MEDIA_GPU_UUID}} (${MEDIA_GPU_REASON})"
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
    STT_DEVICE_ENV_YAML="            - name: WHISPER__INFERENCE_DEVICE
              value: \"cuda\"
            - name: WHISPER__COMPUTE_TYPE
              value: \"${STT_COMPUTE_TYPE}\""
else
    STT_IMAGE="${STT_IMAGE_CPU}"
    STT_DEVICE_ENV_YAML="            - name: WHISPER__INFERENCE_DEVICE
              value: \"cpu\""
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

render "${SCRIPT_DIR}/deployment.yaml.tmpl" STT_NODE STT_IMAGE STT_MEMORY_LIMIT STT_MODEL_TTL STT_DEVICE_ENV_YAML \
    MEDIA_RUNTIME_CLASS_YAML MEDIA_GPU_ENV_YAML MEDIA_GPU_LIMIT_YAML | grep -v '^$' | ${KC} apply -f - \
    || fail "The deployment could not be applied."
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
    LOAD_BODY=$(mktemp)
    CODE=$(curl -s -m 900 -o "${LOAD_BODY}" -w '%{http_code}' -X POST "http://127.0.0.1:${LOCAL_PORT}/v1/models/${STT_MODEL}")
    if [ "${CODE}" = "200" ] || [ "${CODE}" = "201" ]; then
        echo "Model loaded."
    else
        echo "WARNING: loading the model gave HTTP ${CODE}; it is loaded on the first request instead."
        head -c 400 "${LOAD_BODY}"; echo
        echo "  The log of the service says why: ${KC} -n ${NAMESPACE} logs deploy/speaches --tail=40"
    fi
    rm -f "${LOAD_BODY}"
fi

# A second of silence: loads the model into memory, so the first one who speaks does not wait for that
WARM_FILE=$(mktemp --suffix=.wav)
{ printf 'RIFF\x24\x7d\x00\x00WAVEfmt \x10\x00\x00\x00\x01\x00\x01\x00\x80\x3e\x00\x00\x00\x7d\x00\x00\x02\x00\x10\x00data\x00\x7d\x00\x00'; head -c 32000 /dev/zero; } > "${WARM_FILE}"
curl -s -m 600 -o /dev/null -X POST "http://127.0.0.1:${LOCAL_PORT}/v1/audio/transcriptions" -F "file=@${WARM_FILE}" -F "model=${STT_MODEL}" \
    || echo "WARNING: the model could not be warmed up; the first transcription takes longer."
rm -f "${WARM_FILE}"

echo
echo "================================================================"
echo "Speech to text is up: http://speaches.${NAMESPACE}.svc.cluster.local:8000/v1 (in the cluster only)"
echo "  model: ${STT_MODEL}${STT_LANGUAGE:+, language ${STT_LANGUAGE}}"
echo "  For the chat hub: \"stt\": { \"baseUrl\": \"http://speaches.${NAMESPACE}.svc.cluster.local:8000/v1\", \"model\": \"${STT_MODEL}\" }"
echo "================================================================"
