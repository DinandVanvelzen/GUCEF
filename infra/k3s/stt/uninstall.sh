#!/bin/bash
# Removes the speech to text service (Deployment, Service). Kept unless --wipe-data is given: the volume with the models.

KUBECONFIG_PATH="/etc/rancher/k3s/k3s.yaml"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="stt"
WIPE_DATA=false

for arg in "$@"; do
    case "${arg}" in
        --wipe-data) WIPE_DATA=true ;;
        *) echo "Usage: $0 [--wipe-data]"; exit 1 ;;
    esac
done

${KC} -n ${NAMESPACE} delete deployment speaches --ignore-not-found
${KC} -n ${NAMESPACE} delete service speaches --ignore-not-found
if [ "${WIPE_DATA}" = true ]; then
    ${KC} -n ${NAMESPACE} delete pvc speaches-models-pvc --ignore-not-found
    ${KC} delete namespace ${NAMESPACE} --ignore-not-found
else
    echo "Kept PVC speaches-models-pvc (the downloaded models)."
fi
