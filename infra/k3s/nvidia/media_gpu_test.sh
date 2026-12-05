#!/bin/bash
# Tests of media_gpu.sh with a made up cluster: no GPU, no cluster needed. Exit code 0 when every case passes.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=media_gpu.sh
. "${SCRIPT_DIR}/media_gpu.sh"

FAILED=0
check() {
    if [ "$2" = "$3" ]; then
        echo "PASS $1"
    else
        echo "FAIL $1: expected '$3', got '$2'"
        FAILED=1
    fi
}

BIG_A="GPU-aaaa:24000:compute:12.0"
BIG_B="GPU-bbbb:24000:compute:12.0"
SCREEN="GPU-cccc:12000:display:8.6"

check "the display GPU when the LLM names the compute GPUs" \
    "$(gucef_media_gpu_pick "${BIG_A},${BIG_B},${SCREEN}" "GPU-aaaa,GPU-bbbb" 6000)" "${SCREEN}"
check "the display GPU before a compute GPU that is free" \
    "$(gucef_media_gpu_pick "${BIG_A},${SCREEN}" "" 6000)" "${SCREEN}"
check "a free compute GPU when the display GPU is taken" \
    "$(gucef_media_gpu_pick "${BIG_A},${SCREEN}" "GPU-cccc" 6000)" "${BIG_A}"
check "a display GPU that is too small is passed over" \
    "$(gucef_media_gpu_pick "${BIG_A},GPU-dddd:4000:display:7.5" "" 6000)" "${BIG_A}"
check "nothing when every GPU is taken" "$(gucef_media_gpu_pick "${BIG_A},${SCREEN}" "GPU-aaaa GPU-cccc" 0)" ""
check "nothing when a workload names all GPUs" "$(gucef_media_gpu_pick "${BIG_A},${SCREEN}" "all" 0)" ""

# a kubectl that answers from the variables of the case
fake_kubectl() {
    case "$*" in
        *annotations*) echo "${FAKE_INVENTORY}" ;;
        *labels*) echo "node" ;;
        *allocatable*) echo "${FAKE_ALLOCATABLE}" ;;
        *deployments*) echo "${FAKE_WORKLOADS}" ;;
    esac
}
select_gpu() {
    gucef_media_gpu_select fake_kubectl node "${1:-auto}" "${2:-6000}"
    echo "${MEDIA_GPU_MODE} ${MEDIA_GPU_UUID}"
}

FAKE_INVENTORY="${BIG_A},${BIG_B},${SCREEN}" FAKE_ALLOCATABLE=12 FAKE_WORKLOADS="llm|GPU-aaaa,GPU-bbbb||1"
check "three GPUs, two for the LLM" "$(select_gpu)" "named GPU-cccc"
FAKE_WORKLOADS="llm|GPU-aaaa,GPU-bbbb||1
stt|GPU-cccc||1"
check "a media workload does not take the GPU from the others" "$(select_gpu)" "named GPU-cccc"
FAKE_WORKLOADS="nvidia-device-plugin|all||
llm|GPU-aaaa,GPU-bbbb||1|node
llm|all||1|another-node"
check "the device plugin and other nodes take nothing" "$(select_gpu)" "named GPU-cccc"
FAKE_WORKLOADS="llm|all||1"
check "the LLM uses every GPU" "$(select_gpu)" "none "
FAKE_WORKLOADS="llm|all||0"
check "a workload scaled to zero takes nothing" "$(select_gpu)" "named GPU-cccc"
FAKE_INVENTORY="${SCREEN}" FAKE_ALLOCATABLE=4 FAKE_WORKLOADS="llm||1|1"
check "one GPU that holds the LLM" "$(select_gpu)" "none "
check "one GPU named on purpose" "$(select_gpu GPU-cccc)" "named GPU-cccc"
FAKE_WORKLOADS="immich||1|1"
check "one GPU without the LLM" "$(select_gpu)" "limit GPU-cccc"
check "one GPU that is too small" "$(select_gpu auto 16000)" "none "
FAKE_INVENTORY="" FAKE_ALLOCATABLE=""
check "no GPU" "$(select_gpu)" "none "
FAKE_ALLOCATABLE=4 FAKE_WORKLOADS=""
check "a GPU without inventory goes through the device plugin" "$(select_gpu)" "limit "
check "no GPU asked for" "$(select_gpu none)" "none "

# two nodes: the GPU of the first one is taken by the LLM server, the second one is free
two_nodes() {
    case "$*" in
        "get nodes -o jsonpath"*) printf 'first 1 \nsecond 1 \n' ;;
        "get node first -o jsonpath"*annotations*) echo "GPU-aaaa:24000:display:12.0" ;;
        "get node second -o jsonpath"*annotations*) echo "GPU-bbbb:12000:compute:8.6" ;;
        *labels*) echo "${3}" ;;
        *allocatable*) echo 1 ;;
        *deployments*) echo "llm||1|1|first" ;;
    esac
}
gucef_media_node two_nodes "" auto 4000
check "the node with a free GPU" "${MEDIA_NODE} ${MEDIA_GPU_MODE}" "second limit"
gucef_media_node two_nodes "" none 4000
check "without a GPU the first node" "${MEDIA_NODE} ${MEDIA_GPU_MODE}" "first none"
gucef_media_node two_nodes "first" auto 4000
check "a requested node is kept" "${MEDIA_NODE} ${MEDIA_GPU_MODE}" "first none"

exit ${FAILED}
