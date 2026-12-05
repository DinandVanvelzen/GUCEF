#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the voice service (ZONOS3-Mini: text to speech with voice cloning behind the OpenAI speech API) in
# namespace tts. Idempotent.
#
# - In-cluster API: http://tts.tts.svc.cluster.local:8000  (POST /v1/audio/speech, GET /v2/speakers)
#   Not reachable from the LAN: the voice assistant (../voice) and other services of the cluster use it.
# - Runs on the media GPU of the node (../nvidia/media_gpu.sh), on the CPU when there is none.
# - The first start builds the server and downloads about 7 GB, which takes a while.
# - Voices: the ones the model's project ships, and one for every recording in TTS_RECORDINGS_DIR (./voices.sh).
# Settings: config.env (see config.env.example)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="tts"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

# shellcheck source=defaults.sh
. "${SCRIPT_DIR}/defaults.sh"
# --without-teacher: this run sets up zonos-as-teacher as plain zonos (train.sh, to free its video memory); config.env
# stays as it is, so the next run without the option brings the full decoder back
if [ "${1:-}" = "--without-teacher" ]; then
    TTS_ENGINES="${TTS_ENGINES//zonos-as-teacher/zonos}"
    TTS_TEACHER=false
fi
# shellcheck source=../nvidia/media_gpu.sh
. "${SCRIPT_DIR}/../nvidia/media_gpu.sh"

PROBLEM="$(tts_engines_problem)"
[ -z "${PROBLEM}" ] || fail "${PROBLEM}" "Check TTS_ENGINES in config.env."
# Piper alone runs on the CPU
tts_has_engine zonos || TTS_GPU="none"

${KC} get nodes >/dev/null 2>&1 || fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."

# Storage class: TTS_STORAGE_CLASS if set, else longhorn-jbod when present (everything on the volume can be made again,
# the recordings are kept on this machine), else the cluster default
if [ -n "${TTS_STORAGE_CLASS}" ]; then
    ${KC} get storageclass "${TTS_STORAGE_CLASS}" >/dev/null 2>&1 || fail "Storage class ${TTS_STORAGE_CLASS} (TTS_STORAGE_CLASS) does not exist."
elif ${KC} get storageclass longhorn-jbod >/dev/null 2>&1; then
    TTS_STORAGE_CLASS="longhorn-jbod"
else
    TTS_STORAGE_CLASS=$(${KC} get storageclass -o jsonpath='{range .items[?(@.metadata.annotations.storageclass\.kubernetes\.io/is-default-class=="true")]}{.metadata.name}{"\n"}{end}' | head -n 1)
    [ -n "${TTS_STORAGE_CLASS}" ] || fail "No storage class found." "Set TTS_STORAGE_CLASS in config.env."
fi

# The node (TTS_NODE, else one whose GPU is free for this) and its media GPU
gucef_media_node "${KC}" "${TTS_NODE}" "${TTS_GPU}" "${TTS_MIN_VRAM_MIB}" || fail "${MEDIA_GPU_REASON}" "Check TTS_NODE and TTS_GPU in config.env."
TTS_NODE="${MEDIA_NODE}"
gucef_media_gpu_yaml
if [ "${MEDIA_GPU_MODE}" = "none" ]; then
    TTS_DEVICE="cpu"
    TTS_CUDA_ARCH="cpu"
    TTS_IMAGE_BUILD="${TTS_IMAGE_RUN}"
else
    TTS_DEVICE="cuda"
    TTS_CUDA_ARCH="$(tts_cuda_arch "${MEDIA_GPU_CAPABILITY}")"
fi
TTS_NODE="$(${KC} get node "${TTS_NODE}" -o jsonpath='{.metadata.labels.kubernetes\.io/hostname}')"
echo "Node:          ${TTS_NODE}"
echo "Device:        ${TTS_DEVICE}${MEDIA_GPU_UUID:+ ${MEDIA_GPU_UUID}} (${MEDIA_GPU_REASON})"
echo "Storage class: ${TTS_STORAGE_CLASS}"
echo "Engines:       ${TTS_ENGINES}"
TTS_UPSTREAM=""
tts_has_engine zonos && TTS_UPSTREAM="127.0.0.1:8000"
TTS_TARGET_PORT="gateway"
tts_has_engine piper || TTS_TARGET_PORT="http"

${KC} create namespace ${NAMESPACE} --dry-run=client -o yaml | ${KC} apply -f -

if ${KC} -n ${NAMESPACE} get pvc tts-data-pvc >/dev/null 2>&1; then
    echo "PVC tts-data-pvc exists; keeping it."
else
    ${KC} apply -f - <<EOT
apiVersion: v1
kind: PersistentVolumeClaim
metadata:
  name: tts-data-pvc
  namespace: ${NAMESPACE}
spec:
  accessModes:
    - ReadWriteOnce
  storageClassName: ${TTS_STORAGE_CLASS}
  resources:
    requests:
      storage: ${TTS_PVC_SIZE}
EOT
fi

SCRIPTS=()
for file in "${SCRIPT_DIR}"/container/*; do
    SCRIPTS+=("--from-file=${file}")
done
${KC} -n ${NAMESPACE} create configmap tts-scripts "${SCRIPTS[@]}" --dry-run=client -o yaml | ${KC} apply -f -
SCRIPTS_CHECKSUM="$(cat "${SCRIPT_DIR}"/container/* | sha256sum | cut -c1-16)"

# keeps the parts of the template of the engines that are set up
engine_blocks()
{
    local drop=""
    tts_has_engine zonos || drop+='/^# BEGIN zonos$/,/^# END zonos$/d;'
    tts_has_engine piper || drop+='/^# BEGIN piper$/,/^# END piper$/d;'
    sed -e "${drop}/^# \(BEGIN\|END\) \(zonos\|piper\)$/d"
}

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

render "${SCRIPT_DIR}/deployment.yaml.tmpl" TTS_NODE TTS_IMAGE_BUILD TTS_IMAGE_RUN TTS_IMAGE_GATEWAY TTS_ZONOS_REPO TTS_ZONOS_REF TTS_CUDA_ARCH \
    TTS_RUST_URL TTS_RUST_SHA256 TTS_MODEL_REPO TTS_MODEL_REVISION TTS_REFERENCE_SECONDS TTS_DEVICE TTS_EXTRA_ARGS TTS_MEMORY_LIMIT \
    SCRIPTS_CHECKSUM MEDIA_RUNTIME_CLASS_YAML MEDIA_GPU_ENV_YAML MEDIA_GPU_LIMIT_YAML TTS_UPSTREAM TTS_TARGET_PORT TTS_TEACHER | engine_blocks | grep -v '^$' | ${KC} apply -f - \
    || fail "The deployment could not be applied."

echo "Waiting for the voice service. The first start builds it and downloads the models; follow it with:"
echo "  ${KC} -n ${NAMESPACE} logs -f deploy/tts -c build    (then -c models, -c voices, -c tts)"
# Waits on the deployment itself, not with "rollout status": that gives up at once on a deployment that once passed its
# progress deadline, also while its pod is still downloading.
wait_ready() {
    local deadline=$(( $(date +%s) + 3600 )) state restarts
    while [ "$(date +%s)" -lt "${deadline}" ]; do
        state="$(${KC} -n ${NAMESPACE} get deployment tts -o jsonpath='{.metadata.generation} {.status.observedGeneration} {.spec.replicas} {.status.updatedReplicas} {.status.availableReplicas} {.status.replicas}')"
        # generation observed, and as many updated, available and existing pods as wanted
        echo "${state}" | awk 'NF == 6 && $1 == $2 && $3 == $4 && $3 == $5 && $3 == $6 {ok = 1} END {exit !ok}' && return 0
        restarts="$(${KC} -n ${NAMESPACE} get pods -l app=tts -o jsonpath='{range .items[*].status.initContainerStatuses[*]}{.restartCount}{"\n"}{end}{range .items[*].status.containerStatuses[*]}{.restartCount}{"\n"}{end}' | sort -rn | head -n 1)"
        [ "${restarts:-0}" -ge 5 ] && return 1
        sleep 10
    done
    return 1
}
wait_ready || fail "The voice service did not become ready." "Check: ${KC} -n ${NAMESPACE} describe pod -l app=tts"

# recordings that are on this machine become voices right away
if compgen -G "${TTS_RECORDINGS_DIR}/*" >/dev/null; then
    "${SCRIPT_DIR}/voices.sh" sync --cluster || fail "The recordings in ${TTS_RECORDINGS_DIR} could not be copied to the service."
fi

echo
echo "================================================================"
echo "Text to speech is up: http://tts.${NAMESPACE}.svc.cluster.local:8000/v1/audio/speech (in the cluster only)"
echo "  Voices:            ${SCRIPT_DIR}/voices.sh list"
echo "  Clone a voice:     ${SCRIPT_DIR}/voices.sh add recording.wav family --default"
echo "================================================================"
