#!/bin/bash
# Chooses the GPU of this machine that training runs on. Source this file after defaults.sh.
#
# Where k3s runs, the rule of the media workloads is used (../../nvidia/media_gpu.sh): never a GPU the local LLM
# server names, the display GPU first. Without a cluster, a GPU with enough free video memory.

# shellcheck source=../../nvidia/media_gpu.sh
. "${PIPER_TRAIN_SCRIPTS}/../../nvidia/media_gpu.sh"

# The kubectl command, or nothing on a machine without a cluster. PIPER_TRAIN_CLUSTER=none ignores the cluster.
piper_train_kubectl() {
    [ "${PIPER_TRAIN_CLUSTER:-auto}" = "none" ] && return 0
    local config="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"
    command -v kubectl >/dev/null 2>&1 || return 0
    [ -e "${config}" ] && echo "kubectl --kubeconfig ${config} --request-timeout=20s"
}

# piper_train_gpu: sets TRAIN_GPU_UUID, TRAIN_GPU_FREE_MIB and TRAIN_GPU_REASON; fails with the reason set
piper_train_gpu() {
    local local_gpus kubectl node="" llm="" inventory uuid free total
    TRAIN_GPU_UUID=""
    TRAIN_GPU_FREE_MIB=""
    local_gpus="$(nvidia-smi --query-gpu=uuid,memory.free,memory.total --format=csv,noheader,nounits 2>/dev/null | tr -d ' ')"
    if [ -z "${local_gpus}" ]; then
        TRAIN_GPU_REASON="no NVIDIA GPU found (nvidia-smi); training a voice needs one"
        return 1
    fi
    kubectl="$(piper_train_kubectl)"
    if [ -n "${kubectl}" ]; then
        if ! inventory="$(${kubectl} get nodes -o jsonpath='{range .items[*]}{.metadata.name}{" "}{.metadata.annotations.gucef\.org/gpus}{"\n"}{end}')" \
           || ! llm="$(${kubectl} -n llm get deployments,statefulsets,daemonsets -o jsonpath='{range .items[*]}{.spec.template.spec.containers[*].env[?(@.name=="NVIDIA_VISIBLE_DEVICES")].value}{"\n"}{end}')"; then
            TRAIN_GPU_REASON="there is a cluster on this machine but it cannot be asked which GPUs the LLM server uses (set PIPER_TRAIN_CLUSTER=none only if that server does not run)"
            return 1
        fi
        # every GPU the LLM server names, also while it is scaled down: it will want it back
        llm="$(echo "${llm}" | tr ' ,' '\n\n' | grep '^GPU-')"
        for uuid in $(echo "${local_gpus}" | cut -d, -f1); do
            node="$(echo "${inventory}" | grep -F "${uuid}" | cut -d' ' -f1 | head -n 1)"
            [ -n "${node}" ] && break
        done
    fi
    if [ -n "${node}" ]; then
        if ! gucef_media_node "${kubectl}" "${node}" "${PIPER_TRAIN_GPU}" 0 || [ "${MEDIA_GPU_MODE}" = "none" ]; then
            TRAIN_GPU_REASON="${MEDIA_GPU_REASON}"
            return 1
        fi
        uuid="${MEDIA_GPU_UUID}"
        TRAIN_GPU_REASON="${MEDIA_GPU_REASON}"
        if [ -z "${uuid}" ] && [ "$(echo "${local_gpus}" | wc -l)" -eq 1 ]; then
            uuid="$(echo "${local_gpus}" | cut -d, -f1)"
        fi
    elif [ "${PIPER_TRAIN_GPU}" != "auto" ]; then
        uuid="${PIPER_TRAIN_GPU}"
        TRAIN_GPU_REASON="as configured"
    else
        # no cluster: the freest GPU that has enough
        uuid="$(echo "${local_gpus}" | sort -t, -k2,2nr | awk -F, -v need="${PIPER_TRAIN_MIN_FREE_MIB}" -v llm=" $(echo ${llm}) " \
            '$2 >= need && index(llm, " " $1 " ") == 0 { print $1; exit }')"
        TRAIN_GPU_REASON="the GPU with the most free video memory"
        if [ -z "${uuid}" ]; then
            TRAIN_GPU_REASON="no GPU has ${PIPER_TRAIN_MIN_FREE_MIB} MiB of video memory free: $(echo ${local_gpus})"
            return 1
        fi
    fi
    if [ -n "${llm}" ] && echo "${llm}" | grep -qxF "${uuid}"; then
        TRAIN_GPU_REASON="GPU ${uuid} belongs to the LLM server (namespace llm); it is not used"
        return 1
    fi
    free="$(echo "${local_gpus}" | awk -F, -v u="${uuid}" '$1 == u { print $2 }')"
    if [ -z "${free}" ]; then
        TRAIN_GPU_REASON="GPU '${uuid}' is not a GPU of this machine (nvidia-smi -L)"
        return 1
    fi
    if [ "${free}" -lt "${PIPER_TRAIN_MIN_FREE_MIB}" ]; then
        TRAIN_GPU_REASON="GPU ${uuid} has ${free} MiB of video memory free, ${PIPER_TRAIN_MIN_FREE_MIB} MiB are needed (PIPER_TRAIN_MIN_FREE_MIB)"
        return 1
    fi
    TRAIN_GPU_UUID="${uuid}"
    TRAIN_GPU_FREE_MIB="${free}"
    return 0
}

# piper_train_speech_ready: fails while a speech service of the cluster that should run is not up. Those services share
# the GPU: training that starts without them takes the video memory they need to come back.
piper_train_speech_ready() {
    local kubectl service state
    kubectl="$(piper_train_kubectl)"
    [ -n "${kubectl}" ] || return 0
    for service in tts/tts stt/speaches; do
        state="$(${kubectl} -n "${service%/*}" get deployment "${service#*/}" -o jsonpath='{.spec.replicas} {.status.availableReplicas}' 2>/dev/null)" || continue
        if echo "${state}" | awk '$1 > 0 && $2 + 0 < $1 { found = 1 } END { exit !found }'; then
            TRAIN_GPU_REASON="the service ${service} is not up (starting?). It shares the GPU: start training once it runs, or scale it to 0"
            return 1
        fi
    done
    return 0
}
