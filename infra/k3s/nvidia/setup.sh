#!/bin/bash
# ---------------------------------------------------------------------------
# Kubernetes side of NVIDIA GPU support:
#   - labels this node as having NVIDIA GPUs (+ count and VRAM sizes)
#   - installs the NVIDIA k8s device plugin with GPU time-slicing
#   - runs a smoke test pod that executes nvidia-smi
#
# Requires nvidia/setup-host.sh to have completed (driver + container toolkit).
# Skips itself when there is no NVIDIA GPU.
# Settings: config.env (see config.env.example)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"
KUBECTL="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="nvidia-device-plugin"
RELEASE_NAME="nvidia-device-plugin"
SMOKE_TEST_POD="gpu-smoke-test"

# shellcheck source=node_detect.sh
. "${SCRIPT_DIR}/node_detect.sh"

if [ -f "${SCRIPT_DIR}/config.env" ]; then
    # shellcheck disable=SC1091
    . "${SCRIPT_DIR}/config.env"
fi
GPU_TIMESLICE_REPLICAS="${GPU_TIMESLICE_REPLICAS:-4}"
NVIDIA_DEVICE_PLUGIN_VERSION="${NVIDIA_DEVICE_PLUGIN_VERSION:-0.20.1}"

if ! gucef_has_nvidia_gpu; then
    echo "No NVIDIA GPU found. Skipping NVIDIA device plugin setup."
    exit 0
fi

if ! command -v nvidia-container-runtime > /dev/null 2>&1; then
    echo "NVIDIA container toolkit not installed. Run 'sudo ${SCRIPT_DIR}/setup-host.sh' first. Skipping."
    exit 0
fi

LOADED_DRIVER="$(gucef_loaded_nvidia_driver_version)"
if [ -z "${LOADED_DRIVER}" ]; then
    echo "NVIDIA driver not loaded (reboot pending?). Skipping."
    exit 0
fi

NODE_NAME="$(gucef_k8s_node_name "${KUBECONFIG_PATH}")"
if [ -z "${NODE_NAME}" ]; then
    echo "ERROR: could not determine the Kubernetes node name of this machine."
    exit 1
fi
VRAM_MIB="$(gucef_nvidia_vram_mib)"
GPU_COUNT="$(gucef_nvidia_pci_addresses | wc -l)"
VRAM_TOTAL_MIB="$(gucef_nvidia_vram_list_mib | awk '{sum += $1} END {if (NR) print sum}')"
echo "Node ${NODE_NAME}: NVIDIA driver ${LOADED_DRIVER}, ${GPU_COUNT} GPU(s), VRAM ${VRAM_TOTAL_MIB:-unknown} MiB total, ${VRAM_MIB:-unknown} MiB on the smallest"

# ---------------------------------------------------------------------------
# Node labels
#   nvidia.com/gpu.present  - selects the node for the device plugin DaemonSet
#   gucef.org/gpu           - GPU vendor, used by other components in this repo
#   gucef.org/gpu-vram-mib  - VRAM of the smallest GPU, used to size single GPU workloads (e.g. LLM model choice)
#   gucef.org/gpu-count     - number of physical GPUs
#   gucef.org/gpu-vram-total-mib - VRAM of all GPUs together
# ---------------------------------------------------------------------------
${KUBECTL} label node "${NODE_NAME}" --overwrite \
    nvidia.com/gpu.present=true \
    gucef.org/gpu=nvidia \
    gucef.org/gpu-count="${GPU_COUNT}"
if [ -n "${VRAM_MIB}" ]; then
    ${KUBECTL} label node "${NODE_NAME}" --overwrite gucef.org/gpu-vram-mib="${VRAM_MIB}" \
        gucef.org/gpu-vram-total-mib="${VRAM_TOTAL_MIB}"
fi

# The GPUs one by one, for workloads that choose their GPUs (llm/setup.sh): "uuid:vram-mib:role:compute-capability",
# comma separated, and the driver version
GPU_INVENTORY="$(gucef_nvidia_gpu_inventory | paste -sd, -)"
if [ -n "${GPU_INVENTORY}" ]; then
    ${KUBECTL} annotate node "${NODE_NAME}" --overwrite gucef.org/gpus="${GPU_INVENTORY}" \
        gucef.org/nvidia-driver="${LOADED_DRIVER}"
fi

# ---------------------------------------------------------------------------
# Device plugin with time-slicing
# Time-slicing advertises each physical GPU as GPU_TIMESLICE_REPLICAS
# "nvidia.com/gpu" resources so several pods can share it. VRAM is not isolated.
# Tolerations: the chart defaults, plus the taint of ephemeral nodes
# (agent-node/join.sh --ephemeral) so the GPUs of those nodes are advertised too.
# ---------------------------------------------------------------------------
VALUES_FILE="$(mktemp)"
trap 'rm -f "${VALUES_FILE}"' EXIT
cat > "${VALUES_FILE}" <<EOF
runtimeClassName: nvidia
tolerations:
  - key: CriticalAddonsOnly
    operator: Exists
  - key: nvidia.com/gpu
    operator: Exists
    effect: NoSchedule
  - key: gucef.org/ephemeral
    operator: Exists
    effect: NoSchedule
config:
  default: time-slicing
  map:
    time-slicing: |-
      version: v1
      flags:
        migStrategy: none
      sharing:
        timeSlicing:
          renameByDefault: false
          failRequestsGreaterThanOne: false
          resources:
            - name: nvidia.com/gpu
              replicas: ${GPU_TIMESLICE_REPLICAS}
EOF

helm repo add nvdp https://nvidia.github.io/k8s-device-plugin --kubeconfig "${KUBECONFIG_PATH}" > /dev/null 2>&1 || true
helm repo update nvdp --kubeconfig "${KUBECONFIG_PATH}"

helm upgrade --install "${RELEASE_NAME}" nvdp/nvidia-device-plugin \
    --version "${NVIDIA_DEVICE_PLUGIN_VERSION}" \
    --namespace "${NAMESPACE}" \
    --create-namespace \
    --kubeconfig "${KUBECONFIG_PATH}" \
    --values "${VALUES_FILE}" \
    --wait --timeout 5m

# after an upgrade the plugin pods start again: until they run, the node shows the GPUs of before but has none healthy
for daemonset in $(${KUBECTL} get ds -n "${NAMESPACE}" -o name 2>/dev/null); do
    ${KUBECTL} rollout status "${daemonset}" -n "${NAMESPACE}" --timeout=300s > /dev/null || echo "WARNING: ${daemonset} is not rolled out yet."
done
echo "Waiting for the node to advertise nvidia.com/gpu..."
GPU_CAPACITY=""
for _ in $(seq 1 30); do
    GPU_CAPACITY="$(${KUBECTL} get node "${NODE_NAME}" -o jsonpath='{.status.allocatable.nvidia\.com/gpu}')"
    if [ -n "${GPU_CAPACITY}" ] && [ "${GPU_CAPACITY}" != "0" ]; then
        break
    fi
    sleep 5
done
if [ -z "${GPU_CAPACITY}" ] || [ "${GPU_CAPACITY}" = "0" ]; then
    echo "ERROR: node ${NODE_NAME} does not advertise nvidia.com/gpu. Check the device plugin logs:"
    echo "  ${KUBECTL} logs -n ${NAMESPACE} -l app.kubernetes.io/name=nvidia-device-plugin"
    exit 1
fi
echo "Node ${NODE_NAME} advertises nvidia.com/gpu: ${GPU_CAPACITY}"

# ---------------------------------------------------------------------------
# Smoke test: run nvidia-smi in a pod using the nvidia runtime
# ---------------------------------------------------------------------------
# twice: a device plugin that has just registered can refuse the first pod (no healthy devices yet)
SMOKE_PASSED=false
for attempt in 1 2; do
    ${KUBECTL} delete pod "${SMOKE_TEST_POD}" -n "${NAMESPACE}" --ignore-not-found > /dev/null
    ${KUBECTL} apply -n "${NAMESPACE}" -f "${SCRIPT_DIR}/gpu-test-pod.yaml" > /dev/null
    if ${KUBECTL} wait pod "${SMOKE_TEST_POD}" -n "${NAMESPACE}" --for=jsonpath='{.status.phase}'=Succeeded --timeout=300s > /dev/null 2>&1; then
        SMOKE_PASSED=true
        break
    fi
    [ "${attempt}" = "1" ] && echo "The GPU smoke test is tried once more in 20 seconds." && sleep 20
done
if [ "${SMOKE_PASSED}" = "true" ]; then
    ${KUBECTL} logs "${SMOKE_TEST_POD}" -n "${NAMESPACE}"
    echo "GPU smoke test passed."
    ${KUBECTL} delete pod "${SMOKE_TEST_POD}" -n "${NAMESPACE}" > /dev/null
else
    echo "ERROR: GPU smoke test failed. Pod status and logs:"
    ${KUBECTL} describe pod "${SMOKE_TEST_POD}" -n "${NAMESPACE}" | tail -n 20
    ${KUBECTL} logs "${SMOKE_TEST_POD}" -n "${NAMESPACE}"
    exit 1
fi
