#!/bin/bash
# Removes the voiceprint service (Deployment, Service, NetworkPolicy, code). The volume with the packages and the model and
# the token are kept unless --wipe-data is given. The voiceprints are not here: the hub keeps them.

KUBECONFIG_PATH="/etc/rancher/k3s/k3s.yaml"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="voiceprint"
WIPE_DATA=false

for arg in "$@"; do
    case "${arg}" in
        --wipe-data) WIPE_DATA=true ;;
        *) echo "Usage: $0 [--wipe-data]"; exit 1 ;;
    esac
done

${KC} -n ${NAMESPACE} delete deployment voiceprint --ignore-not-found
${KC} -n ${NAMESPACE} delete service voiceprint --ignore-not-found
${KC} -n ${NAMESPACE} delete networkpolicy voiceprint-ingress --ignore-not-found
${KC} -n ${NAMESPACE} delete configmap voiceprint-app --ignore-not-found
if [ "${WIPE_DATA}" = true ]; then
    ${KC} -n ${NAMESPACE} delete pvc voiceprint-data-pvc --ignore-not-found
    ${KC} -n ${NAMESPACE} delete secret voiceprint-token --ignore-not-found
    ${KC} delete namespace ${NAMESPACE} --ignore-not-found
else
    echo "Kept PVC voiceprint-data-pvc and Secret voiceprint-token."
fi
