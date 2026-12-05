#!/bin/bash
# Removes the voice assistant (namespace voice: page, web server, certificate, password). The services behind it stay,
# the chat hub uses speech to text too. --all also removes the voice service (../tts), keeping its volume;
# ../stt/uninstall.sh removes speech to text. The docker setup of local.sh is removed with ./local.sh down.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
ALL=false

for arg in "$@"; do
    case "${arg}" in
        --all) ALL=true ;;
        *) echo "Usage: $0 [--all]"; exit 1 ;;
    esac
done

${KC} delete namespace voice --ignore-not-found
if [ "${ALL}" = true ]; then
    "${SCRIPT_DIR}/../tts/uninstall.sh"
fi
