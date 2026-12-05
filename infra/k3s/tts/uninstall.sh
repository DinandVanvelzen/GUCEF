#!/bin/bash
# Removes the voice service (Deployment, Service, scripts). Kept unless --wipe-data is given: the volume with the models,
# the build and the voices. The recordings on this machine (TTS_RECORDINGS_DIR) are never touched.

KUBECONFIG_PATH="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="tts"
WIPE_DATA=false

for arg in "$@"; do
    case "${arg}" in
        --wipe-data) WIPE_DATA=true ;;
        *) echo "Usage: $0 [--wipe-data]"; exit 1 ;;
    esac
done

${KC} -n ${NAMESPACE} delete deployment tts --ignore-not-found
${KC} -n ${NAMESPACE} delete service tts --ignore-not-found
${KC} -n ${NAMESPACE} delete configmap tts-scripts --ignore-not-found
if [ "${WIPE_DATA}" = true ]; then
    ${KC} -n ${NAMESPACE} delete pvc tts-data-pvc --ignore-not-found
    ${KC} delete namespace ${NAMESPACE} --ignore-not-found
else
    echo "Kept PVC tts-data-pvc (models, build and voices)."
fi
