#!/bin/bash
# ---------------------------------------------------------------------------
# Chooses the GPU of the media workloads (speech to text ../stt, the voice ../tts, pictures ../imagegen).
# Source this file, then call the functions.
#
# The media GPU is a GPU that no other workload names for itself (the local LLM server, ../llm, names its GPUs in
# NVIDIA_VISIBLE_DEVICES). Among the free ones the GPU of the display comes first, since the LLM server leaves it
# alone, then the one with the most video memory. All media workloads get the same GPU and have to fit in it together.
#
#   - several GPUs: a free one is named (NVIDIA_VISIBLE_DEVICES, no nvidia.com/gpu limit)
#   - one GPU: it is requested through the device plugin (nvidia.com/gpu: 1), unless the LLM server runs on it,
#     which leaves no video memory over
#   - no GPU, or none free: the workloads run on the CPU
# ---------------------------------------------------------------------------

# namespaces whose workloads share the media GPU: their claims do not make it taken
GUCEF_MEDIA_NAMESPACES="${GUCEF_MEDIA_NAMESPACES:-stt tts imagegen}"

# gucef_media_gpu_pick INVENTORY TAKEN MIN_VRAM_MIB
#   INVENTORY  lines "uuid:vram-mib:role:compute-capability" (annotation gucef.org/gpus, gucef_nvidia_gpu_inventory)
#   TAKEN      UUIDs that are not available, separated by spaces, commas or newlines
# Prints the line of the GPU to use, or nothing.
gucef_media_gpu_pick() {
    local taken
    taken=" $(echo "$2" | tr ',\n' '  ') "
    echo "$1" | tr ',' '\n' | grep -E '^GPU-[^:]+:[0-9]+:' | while IFS=':' read -r uuid vram role capability; do
        case "${taken}" in *" ${uuid} "*|*" all "*) continue ;; esac
        [ "${vram}" -ge "${3:-0}" ] || continue
        echo "$([ "${role}" = "display" ] && echo 1 || echo 0) ${vram} ${uuid}:${vram}:${role}:${capability}"
    done | sort -k1,1nr -k2,2nr -s | head -n 1 | cut -d' ' -f3
}

# gucef_media_gpu_select KUBECTL NODE REQUESTED MIN_VRAM_MIB
#   KUBECTL    the kubectl command with its options
#   REQUESTED  auto, none (CPU) or the UUID of a GPU
# Sets: MEDIA_GPU_MODE   named (NVIDIA_VISIBLE_DEVICES=MEDIA_GPU_UUID), limit (nvidia.com/gpu: 1) or none
#       MEDIA_GPU_UUID, MEDIA_GPU_VRAM_MIB, MEDIA_GPU_CAPABILITY (such as 8.6; empty when unknown)
#       MEDIA_GPU_REASON one line that says why
gucef_media_gpu_select() {
    local kubectl="$1" node="$2" requested="${3:-auto}" minimum="${4:-0}"
    local inventory count allocatable workloads taken line hostname
    MEDIA_GPU_MODE="none"
    MEDIA_GPU_UUID=""
    MEDIA_GPU_VRAM_MIB=""
    MEDIA_GPU_CAPABILITY=""
    if [ "${requested}" = "none" ]; then
        MEDIA_GPU_REASON="no GPU was asked for"
        return 0
    fi
    inventory="$(${kubectl} get node "${node}" -o jsonpath='{.metadata.annotations.gucef\.org/gpus}' | tr ',' '\n' | grep -E '^GPU-[^:]+:[0-9]+:')"
    allocatable="$(${kubectl} get node "${node}" -o jsonpath='{.status.allocatable.nvidia\.com/gpu}')"
    count="$(echo "${inventory}" | grep -c .)"
    if [ "${requested}" != "auto" ]; then
        line="$(echo "${inventory}" | grep "^${requested}:")"
        if [ -z "${line}" ]; then
            MEDIA_GPU_REASON="node ${node} has no GPU ${requested} (annotation gucef.org/gpus, ../nvidia/setup.sh)"
            return 1
        fi
        MEDIA_GPU_MODE="named"
        IFS=':' read -r MEDIA_GPU_UUID MEDIA_GPU_VRAM_MIB _ MEDIA_GPU_CAPABILITY <<< "${line}"
        MEDIA_GPU_REASON="as configured"
        return 0
    fi
    if [ "${count}" -eq 0 ] && [ "${allocatable:-0}" -eq 0 ]; then
        MEDIA_GPU_REASON="node ${node} has no GPU"
        return 0
    fi
    # one line per workload that runs on the node: namespace|GPUs it names|its nvidia.com/gpu limit. The device plugin
    # sees every GPU to hand them out, so it takes none.
    hostname="$(${kubectl} get node "${node}" -o jsonpath='{.metadata.labels.kubernetes\.io/hostname}')"
    workloads="$(${kubectl} get deployments,statefulsets,daemonsets -A -o jsonpath='{range .items[*]}{.metadata.namespace}{"|"}{.spec.template.spec.containers[*].env[?(@.name=="NVIDIA_VISIBLE_DEVICES")].value}{"|"}{.spec.template.spec.containers[*].resources.limits.nvidia\.com/gpu}{"|"}{.spec.replicas}{"|"}{.spec.template.spec.nodeSelector.kubernetes\.io/hostname}{"\n"}{end}' \
        | awk -F'|' -v media=" ${GUCEF_MEDIA_NAMESPACES} nvidia-device-plugin gpu-operator " -v node="${hostname:-${node}}" \
              'index(media, " " $1 " ") == 0 && $4 != "0" && ($5 == "" || $5 == node)')"
    if [ "${count}" -le 1 ]; then
        if echo "${workloads}" | awk -F'|' '$1 == "llm" && ($2 ~ /GPU-|all/ || $3 != "") { found = 1 } END { exit !found }'; then
            MEDIA_GPU_REASON="the only GPU of node ${node} holds the LLM server (name its UUID to share it anyway)"
            return 0
        fi
        MEDIA_GPU_MODE="limit"
        IFS=':' read -r MEDIA_GPU_UUID MEDIA_GPU_VRAM_MIB _ MEDIA_GPU_CAPABILITY <<< "${inventory}"
        if [ -n "${MEDIA_GPU_VRAM_MIB}" ] && [ "${MEDIA_GPU_VRAM_MIB}" -lt "${minimum}" ]; then
            MEDIA_GPU_MODE="none"
            MEDIA_GPU_REASON="the GPU has ${MEDIA_GPU_VRAM_MIB} MiB, ${minimum} MiB are needed"
            MEDIA_GPU_UUID=""
            return 0
        fi
        MEDIA_GPU_REASON="the only GPU of node ${node}"
        return 0
    fi
    taken="$(echo "${workloads}" | cut -d'|' -f2 | tr ' ,' '\n\n' | grep -E '^(GPU-|all$)')"
    line="$(gucef_media_gpu_pick "${inventory}" "${taken}" "${minimum}")"
    if [ -z "${line}" ]; then
        MEDIA_GPU_REASON="every GPU of node ${node} with ${minimum} MiB or more is named by another workload"
        return 0
    fi
    MEDIA_GPU_MODE="named"
    IFS=':' read -r MEDIA_GPU_UUID MEDIA_GPU_VRAM_MIB MEDIA_GPU_REASON MEDIA_GPU_CAPABILITY <<< "${line}"
    MEDIA_GPU_REASON="free GPU with the role ${MEDIA_GPU_REASON}"
    return 0
}

# gucef_media_node KUBECTL REQUESTED_NODE REQUESTED_GPU MIN_VRAM_MIB
#   The node for a media workload and its GPU. Without a requested node: the first node (not ephemeral) with a GPU for
#   it, else the first node. Sets MEDIA_NODE and what gucef_media_gpu_select sets; fails as that does.
gucef_media_node() {
    local kubectl="$1" requested="$2" gpu="${3:-auto}" minimum="${4:-0}" nodes node
    MEDIA_NODE="${requested}"
    if [ -z "${MEDIA_NODE}" ]; then
        nodes="$(${kubectl} get nodes -o jsonpath='{range .items[*]}{.metadata.name}{" "}{.status.allocatable.nvidia\.com/gpu}{" "}{.spec.taints[*].key}{"\n"}{end}' \
            | grep -v 'gucef.org/ephemeral')"
        if [ "${gpu}" != "none" ]; then
            for node in $(echo "${nodes}" | awk '$2 > 0 { print $1 }'); do
                if gucef_media_gpu_select "${kubectl}" "${node}" "${gpu}" "${minimum}" && [ "${MEDIA_GPU_MODE}" != "none" ]; then
                    MEDIA_NODE="${node}"
                    return 0
                fi
            done
        fi
        MEDIA_NODE="$(echo "${nodes}" | awk 'NF { print $1; exit }')"
    fi
    if [ -z "${MEDIA_NODE}" ] || ! ${kubectl} get node "${MEDIA_NODE}" >/dev/null 2>&1; then
        MEDIA_GPU_REASON="no suitable node found (node '${MEDIA_NODE}')"
        return 1
    fi
    gucef_media_gpu_select "${kubectl}" "${MEDIA_NODE}" "${gpu}" "${minimum}"
}

# The parts of a pod specification for the GPU that gucef_media_gpu_select chose, indented as in the templates of
# ../stt and ../tts. Sets MEDIA_RUNTIME_CLASS_YAML, MEDIA_GPU_LIMIT_YAML (below resources.limits) and
# MEDIA_GPU_ENV_YAML (below env).
gucef_media_gpu_yaml() {
    MEDIA_RUNTIME_CLASS_YAML=""
    MEDIA_GPU_LIMIT_YAML=""
    MEDIA_GPU_ENV_YAML=""
    case "${MEDIA_GPU_MODE}" in
        named)
            MEDIA_RUNTIME_CLASS_YAML="      runtimeClassName: nvidia"
            MEDIA_GPU_ENV_YAML="            - name: NVIDIA_VISIBLE_DEVICES
              value: \"${MEDIA_GPU_UUID}\"
            - name: NVIDIA_DRIVER_CAPABILITIES
              value: \"compute,utility\"" ;;
        limit)
            MEDIA_RUNTIME_CLASS_YAML="      runtimeClassName: nvidia"
            MEDIA_GPU_LIMIT_YAML="              nvidia.com/gpu: 1"
            MEDIA_GPU_ENV_YAML="            - name: NVIDIA_DRIVER_CAPABILITIES
              value: \"compute,utility\"" ;;
    esac
}
