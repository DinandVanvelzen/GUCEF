#!/bin/bash
# ---------------------------------------------------------------------------
# Swaps the model of a local LLM server between model profiles.
#
#   ./model.sh list                  the profiles, and which fit the node
#   ./model.sh use NAME|auto         serve a profile (auto: config.env settings)
#   ./model.sh status                what the instances serve, on which engine and GPUs
#
# list and use take the options of setup.sh: --node, --instance, --engine, --no-wait
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECTL="kubectl --kubeconfig ${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"

COMMAND="$1"
[ $# -gt 0 ] && shift
case "${COMMAND}" in
    list)
        exec "${SCRIPT_DIR}/setup.sh" --list-models "$@" ;;
    use)
        if [ -z "$1" ]; then
            echo "Usage: $0 use NAME|auto [--node NODE] [--instance NAME] [--engine ENGINE] [--no-wait]"
            exit 1
        fi
        NAME="$1"; shift
        # the address of the server does not change, so the MCP services are left alone
        exec "${SCRIPT_DIR}/setup.sh" --model "${NAME}" --no-mcp "$@" ;;
    status)
        ${KUBECTL} get deployments -n llm -o jsonpath='{range .items[*]}{.metadata.name}{"\n  profile: "}{.metadata.annotations.gucef\.org/llm-profile}{"\n  ready:   "}{.status.readyReplicas}{"/"}{.spec.replicas}{"\n  model:   "}{.metadata.annotations.gucef\.org/llm-model}{"\n  engine:  "}{.metadata.annotations.gucef\.org/llm-engine}{"\n  GPUs:    "}{.spec.template.spec.containers[0].env[?(@.name=="NVIDIA_VISIBLE_DEVICES")].value}{"\n"}{end}' ;;
    *)
        sed -n '2,10p' "$0"
        exit 1 ;;
esac
