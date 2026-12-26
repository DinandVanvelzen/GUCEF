#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the picture tool of the chat bots in namespace imagegen. Idempotent.
#
# - sd-server of stable-diffusion.cpp makes the pictures, with the model of IMAGEGEN_MODEL (models.conf). It listens
#   on the loopback of its pod only.
# - gucefMcpImage offers it as the tool image_generate over MCP at
#   http://imagegen.imagegen.svc.cluster.local:38796/mcp, for clients with the token of the Secret
#   imagegen-credentials.
# - It runs on the media GPU of this machine (../nvidia/media_gpu.sh), next to speech to text and the voice. Its
#   video memory budget is what the GPU has free now, less a margin for the others (IMAGEGEN_VRAM_HEADROOM_MIB);
#   weights that do not fit stay in main memory. Without a GPU it runs on the CPU (minutes per picture).
# - The model files are fetched once by a job into the volume imagegen-models (12 to 30 GB) and checked against
#   their sha256. The pod itself has no network access out; a NetworkPolicy lets only namespace matrix in.
#
# ../matrix/setup.sh runs this when MATRIX_IMAGE_USERS is set. Settings: config.env (see config.env.example).
# Run it again after the other workloads of the GPU changed, so the budget is measured again.
#
# Usage: setup.sh [--build] [--force-import]
#   --build         build the image from this checkout also when the image registry (../registry) has it
#   --force-import  import the images into k3s again (k3s was reinstalled, or its images were removed)
# ---------------------------------------------------------------------------
# builds and caches go to the folders of the user who runs this; it asks for sudo itself where it needs it
[ "$(id -u)" -ne 0 ] || { echo "ERROR: Run this as your own user, not as root or through sudo: it asks for sudo itself where it needs it." >&2; exit 1; }

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="/etc/rancher/k3s/k3s.yaml"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="imagegen"
# video memory sd-server uses besides its managed budget (CUDA context, cuBLAS work space), measured
IMAGEGEN_CONTEXT_MIB=700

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

IMAGEGEN_MODEL="zimage"
IMAGEGEN_GPU="auto"
IMAGEGEN_VRAM_MIB=""
IMAGEGEN_VRAM_HEADROOM_MIB="1024"
IMAGEGEN_MIN_VRAM_MIB="1536"
IMAGEGEN_MAX_WAITING="4"
if [ -f "${SCRIPT_DIR}/config.env" ]; then
    set -a
    source <(sed 's/\r//' "${SCRIPT_DIR}/config.env")
    set +a
fi
[[ "${IMAGEGEN_MODEL}" =~ ^[a-z0-9_-]+$ ]] || fail "IMAGEGEN_MODEL must be the name of a preset of models.conf."
[[ "${IMAGEGEN_GPU}" =~ ^(auto|none|GPU-[0-9a-fA-F-]+)$ ]] || fail "IMAGEGEN_GPU must be auto, none or the UUID of a GPU."
for name in IMAGEGEN_VRAM_HEADROOM_MIB IMAGEGEN_MIN_VRAM_MIB IMAGEGEN_MAX_WAITING; do
    [[ "${!name}" =~ ^[0-9]+$ ]] || fail "${name} must be a number."
done
[ -z "${IMAGEGEN_VRAM_MIB}" ] || [[ "${IMAGEGEN_VRAM_MIB}" =~ ^[0-9]+$ ]] || fail "IMAGEGEN_VRAM_MIB must be a number of MiB."
[ "${IMAGEGEN_MAX_WAITING}" -ge 1 ] && [ "${IMAGEGEN_MAX_WAITING}" -le 64 ] || fail "IMAGEGEN_MAX_WAITING must be 1 to 64."

# --- the preset ------------------------------------------------------------
PRESET_LINES=$(sed 's/\r//' "${SCRIPT_DIR}/models.conf" | grep -E "^${IMAGEGEN_MODEL}\|")
SETTINGS_LINE=$(echo "${PRESET_LINES}" | grep -E "^${IMAGEGEN_MODEL}\|settings\|" | head -n 1)
[ -n "${SETTINGS_LINE}" ] || fail "models.conf has no preset '${IMAGEGEN_MODEL}'." \
    "Presets: $(sed -n 's/^\([a-z0-9_-]*\)|settings|.*/\1/p' "${SCRIPT_DIR}/models.conf" | tr '\n' ' ')"
IFS='|' read -r _ _ IMAGEGEN_STEPS IMAGEGEN_CFG IMAGEGEN_SAMPLER IMAGEGEN_MEMORY_LIMIT IMAGEGEN_LICENCE <<< "${SETTINGS_LINE}"
IMAGEGEN_SD_ARGS_YAML=""
IMAGEGEN_FILES_YAML=""
while IFS='|' read -r _ option path sha url; do
    [[ "${option}" =~ ^--[a-z-]+$ ]] || fail "models.conf: invalid option '${option}' in preset ${IMAGEGEN_MODEL}."
    [[ "${path}" =~ ^[A-Za-z0-9._-]+/[A-Za-z0-9._-]+$ ]] || fail "models.conf: invalid file '${path}' in preset ${IMAGEGEN_MODEL}."
    [[ "${sha}" =~ ^[0-9a-f]{64}$ ]] || fail "models.conf: the file ${path} has no sha256."
    [[ "${url}" =~ ^https://[A-Za-z0-9./_?=%-]+$ ]] || fail "models.conf: invalid address for ${path}."
    IMAGEGEN_SD_ARGS_YAML+="            - ${option}"$'\n'"            - /models/${path}"$'\n'
    IMAGEGEN_FILES_YAML+="    ${path} ${sha} ${url}"$'\n'
done < <(echo "${PRESET_LINES}" | grep -vE "^${IMAGEGEN_MODEL}\|settings\|")
[ -n "${IMAGEGEN_FILES_YAML}" ] || fail "models.conf: preset ${IMAGEGEN_MODEL} names no files."
IMAGEGEN_TIMEOUT_SECONDS=600

command -v openssl >/dev/null 2>&1 || fail "openssl is not installed." "sudo apt-get install -y openssl"
${KC} get nodes >/dev/null 2>&1 \
    || fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."
# the images are imported into the containerd of this machine, so the pod runs here
IMAGEGEN_NODE=$(hostname | tr '[:upper:]' '[:lower:]')
${KC} get node "${IMAGEGEN_NODE}" >/dev/null 2>&1 || fail "This machine (${IMAGEGEN_NODE}) is not a node of the cluster." "Run this on a node."

# --- the GPU and its video memory budget -----------------------------------
# shellcheck source=../nvidia/media_gpu.sh
. "${SCRIPT_DIR}/../nvidia/media_gpu.sh"
gucef_media_gpu_select "${KC}" "${IMAGEGEN_NODE}" "${IMAGEGEN_GPU}" 0 || fail "${MEDIA_GPU_REASON}" "Check IMAGEGEN_GPU in config.env."
gucef_media_gpu_yaml
if [ "${MEDIA_GPU_MODE}" = "none" ]; then
    echo "WARNING: no GPU for the pictures (${MEDIA_GPU_REASON}): they are made on the CPU, which takes minutes." >&2
    BUILD_ARGS+=(--cpu)
    IMAGEGEN_DEVICE="CPU"
    IMAGEGEN_TIMEOUT_SECONDS=1800
else
    command -v nvidia-smi >/dev/null 2>&1 || fail "nvidia-smi is not installed on this machine." "It measures the free video memory; see ../nvidia/setup.sh."
    read -r GPU_TOTAL GPU_USED GPU_CAPABILITY <<< "$(nvidia-smi --query-gpu=memory.total,memory.used,compute_cap --format=csv,noheader,nounits -i "${MEDIA_GPU_UUID}" | tr -d ',')"
    [[ "${GPU_TOTAL}" =~ ^[0-9]+$ ]] && [[ "${GPU_USED}" =~ ^[0-9]+$ ]] || fail "nvidia-smi could not measure the memory of GPU ${MEDIA_GPU_UUID}."
    [ -n "${MEDIA_GPU_CAPABILITY}" ] || MEDIA_GPU_CAPABILITY="${GPU_CAPABILITY}"
    [[ "${MEDIA_GPU_CAPABILITY}" =~ ^[0-9]+\.[0-9]+$ ]] || fail "The compute capability of GPU ${MEDIA_GPU_UUID} is not known."
    BUILD_ARGS+=(--cuda-arch "${MEDIA_GPU_CAPABILITY/./}")
    # the memory a running picture server holds now is its own, not taken by the others
    OWN_MIB=$(nvidia-smi --query-compute-apps=gpu_uuid,process_name,used_memory --format=csv,noheader,nounits \
        | awk -F', *' -v gpu="${MEDIA_GPU_UUID}" '$1 == gpu && $2 ~ /sd-server/ { sum += $3 } END { print sum + 0 }')
    FREE_MIB=$(( GPU_TOTAL - GPU_USED + OWN_MIB ))
    if [ -n "${IMAGEGEN_VRAM_MIB}" ]; then
        BUDGET_MIB="${IMAGEGEN_VRAM_MIB}"
    else
        BUDGET_MIB=$(( FREE_MIB - IMAGEGEN_VRAM_HEADROOM_MIB - IMAGEGEN_CONTEXT_MIB ))
    fi
    [ "${BUDGET_MIB}" -ge "${IMAGEGEN_MIN_VRAM_MIB}" ] \
        || fail "GPU ${MEDIA_GPU_UUID} has ${FREE_MIB} MiB free; with ${IMAGEGEN_VRAM_HEADROOM_MIB} MiB left to the others that leaves ${BUDGET_MIB} MiB, ${IMAGEGEN_MIN_VRAM_MIB} MiB are needed." \
                "Free video memory, set IMAGEGEN_VRAM_MIB or IMAGEGEN_VRAM_HEADROOM_MIB, or IMAGEGEN_GPU=none for the CPU."
    IMAGEGEN_MAX_VRAM_GIB=$(awk -v mib="${BUDGET_MIB}" 'BEGIN { printf "%.1f", int(mib * 10 / 1024) / 10 }')
    IMAGEGEN_SD_ARGS_YAML+="            - --offload-to-cpu"$'\n'"            - --max-vram"$'\n'"            - \"${IMAGEGEN_MAX_VRAM_GIB}\""$'\n'
    IMAGEGEN_DEVICE="GPU ${MEDIA_GPU_UUID} (${MEDIA_GPU_REASON}), ${IMAGEGEN_MAX_VRAM_GIB} GiB of ${FREE_MIB} MiB free"
fi
IMAGEGEN_SD_ARGS_YAML="${IMAGEGEN_SD_ARGS_YAML%$'\n'}"
IMAGEGEN_FILES_YAML="${IMAGEGEN_FILES_YAML%$'\n'}"

# --- images ----------------------------------------------------------------
BUILD_LOG=$(mktemp)
SECRET_DIR=$(mktemp -d)
trap 'rm -rf "${BUILD_LOG}" "${SECRET_DIR}"' EXIT
chmod 700 "${SECRET_DIR}"
bash "${SCRIPT_DIR}/build-image.sh" "${BUILD_ARGS[@]}" | tee "${BUILD_LOG}"
[ "${PIPESTATUS[0]}" -eq 0 ] || fail "Making the images of the picture tool failed."
read -r IMAGEGEN_MCP_IMAGE IMAGEGEN_SD_IMAGE <<< "$(tail -n 1 "${BUILD_LOG}")"
[ -n "${IMAGEGEN_SD_IMAGE}" ] || fail "build-image.sh did not name its images."
IMAGEGEN_MCP_PULL_POLICY=$(image_pull_policy "${IMAGEGEN_MCP_IMAGE}")
IMAGEGEN_SD_PULL_POLICY=$(image_pull_policy "${IMAGEGEN_SD_IMAGE}")

${KC} create namespace ${NAMESPACE} --dry-run=client -o yaml | ${KC} apply -f - >/dev/null || fail "Creating namespace ${NAMESPACE} failed."
# the token the clients present is made once and kept in the cluster
${KC} -n ${NAMESPACE} get secret imagegen-credentials -o jsonpath='{.data.token}' 2>/dev/null | base64 -d > "${SECRET_DIR}/token"
[ -s "${SECRET_DIR}/token" ] || openssl rand -hex 32 | tr -d '\n' > "${SECRET_DIR}/token"
${KC} -n ${NAMESPACE} create secret generic imagegen-credentials --from-file=token="${SECRET_DIR}/token" --dry-run=client -o yaml \
    | ${KC} apply -f - >/dev/null || fail "Storing the Secret imagegen-credentials failed."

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

# --- the model files -------------------------------------------------------
# a job per set of files: one that completed before is not run again
IMAGEGEN_JOB_NAME="imagegen-models-$(echo "${IMAGEGEN_FILES_YAML} ${IMAGEGEN_SD_IMAGE}" | sha256sum | cut -c1-10)"
if [ "$(${KC} -n ${NAMESPACE} get job "${IMAGEGEN_JOB_NAME}" -o jsonpath='{.status.succeeded}' 2>/dev/null)" != "1" ]; then
    ${KC} -n ${NAMESPACE} delete job "${IMAGEGEN_JOB_NAME}" --ignore-not-found >/dev/null
    render "${SCRIPT_DIR}/models-job.yaml.tmpl" IMAGEGEN_SD_PULL_POLICY IMAGEGEN_JOB_NAME IMAGEGEN_NODE IMAGEGEN_SD_IMAGE IMAGEGEN_FILES_YAML \
        | ${KC} apply -f - >/dev/null || fail "Applying the job that fetches the models failed."
    echo "Fetching the model files of ${IMAGEGEN_MODEL} into the volume imagegen-models (once; follow it with:"
    echo "  ${KC} -n ${NAMESPACE} logs -f job/${IMAGEGEN_JOB_NAME})"
    while true; do
        STATE=$(${KC} -n ${NAMESPACE} get job "${IMAGEGEN_JOB_NAME}" -o jsonpath='{.status.succeeded}/{.status.failed}' 2>/dev/null)
        case "${STATE}" in
            1/*) break ;;
            */3) fail "Fetching the model files failed." "${KC} -n ${NAMESPACE} logs job/${IMAGEGEN_JOB_NAME}" ;;
        esac
        sleep 10
    done
fi
${KC} -n ${NAMESPACE} get jobs -l app=imagegen-models -o name 2>/dev/null | grep -v "/${IMAGEGEN_JOB_NAME}\$" \
    | xargs -r ${KC} -n ${NAMESPACE} delete >/dev/null 2>&1
${KC} -n ${NAMESPACE} get configmaps -o name 2>/dev/null | grep '/imagegen-models-' | grep -v "/${IMAGEGEN_JOB_NAME}\$" \
    | xargs -r ${KC} -n ${NAMESPACE} delete >/dev/null 2>&1

# --- the server ------------------------------------------------------------
# a changed setting or token starts a new pod
IMAGEGEN_CONFIG_HASH=$( { cat "${SCRIPT_DIR}/deployment.yaml.tmpl"; echo "${IMAGEGEN_SD_ARGS_YAML} ${IMAGEGEN_STEPS} ${IMAGEGEN_CFG}";
    echo "${IMAGEGEN_SAMPLER} ${IMAGEGEN_MAX_WAITING} ${MEDIA_GPU_UUID}";
    ${KC} -n ${NAMESPACE} get secret imagegen-credentials -o jsonpath='{.data}'; } | sha256sum | cut -c1-16)
render "${SCRIPT_DIR}/deployment.yaml.tmpl" IMAGEGEN_MCP_PULL_POLICY IMAGEGEN_SD_PULL_POLICY IMAGEGEN_CONFIG_HASH IMAGEGEN_NODE IMAGEGEN_SD_IMAGE IMAGEGEN_MCP_IMAGE \
    IMAGEGEN_CFG IMAGEGEN_SAMPLER IMAGEGEN_STEPS IMAGEGEN_MAX_WAITING IMAGEGEN_TIMEOUT_SECONDS IMAGEGEN_MEMORY_LIMIT \
    IMAGEGEN_SD_ARGS_YAML MEDIA_RUNTIME_CLASS_YAML MEDIA_GPU_ENV_YAML MEDIA_GPU_LIMIT_YAML \
    | grep -v '^$' | ${KC} apply -f - || fail "Applying the deployment failed."
${KC} -n ${NAMESPACE} rollout status deployment/imagegen --timeout=5m \
    || fail "The picture tool did not start." "Check: ${KC} -n ${NAMESPACE} logs deploy/imagegen -c sd, and -c mcp"

echo "Picture tool: running, model ${IMAGEGEN_MODEL} (licence ${IMAGEGEN_LICENCE}), ${IMAGEGEN_STEPS} steps."
echo "Device:       ${IMAGEGEN_DEVICE}"
