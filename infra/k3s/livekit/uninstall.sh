#!/bin/bash
# Removes LiveKit (SFU, lk-jwt-service, the call bridge, ingress, configuration) and the LiveKit settings of the Matrix server.
# Kept unless --wipe-data is given: secrets.env and sealed-secret.yaml here (the API key and the tokens stay the same
# for the next install). The namespace is removed with --wipe-data.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/lib.sh"
WIPE_DATA=false
RUN_MATRIX=true

for arg in "$@"; do
    case "${arg}" in
        --wipe-data) WIPE_DATA=true ;;
        --no-matrix) RUN_MATRIX=false ;;
        *) echo "Usage: $0 [--wipe-data] [--no-matrix]"; exit 1 ;;
    esac
done

${KC} -n ${NAMESPACE} delete sealedsecret livekit-credentials --ignore-not-found 2>/dev/null
${KC} -n ${NAMESPACE} delete ingress livekit-sfu livekit-jwt --ignore-not-found
${KC} -n ${NAMESPACE} delete networkpolicy default-deny-ingress livekit-server lk-jwt-service --ignore-not-found
${KC} -n ${NAMESPACE} delete middleware strip-sfu strip-jwt --ignore-not-found
${KC} -n ${NAMESPACE} delete deployment lk-bridge lk-jwt-service livekit-server --ignore-not-found
${KC} -n ${NAMESPACE} delete service lk-jwt-service livekit-server --ignore-not-found
${KC} -n ${NAMESPACE} delete configmap livekit-public livekit-bridge-config livekit-matrix-ca --ignore-not-found
${KC} -n ${NAMESPACE} delete secret livekit-config livekit-bridge-secrets livekit-credentials --ignore-not-found

if [ "${WIPE_DATA}" = true ]; then
    ${KC} delete namespace ${NAMESPACE} --ignore-not-found
    rm -f "${SCRIPT_DIR}/secrets.env" "${SCRIPT_DIR}/sealed-secret.yaml"
    echo "Removed secrets.env and sealed-secret.yaml; the next install generates a new key."
else
    echo "Kept secrets.env and sealed-secret.yaml."
fi

# The Matrix server drops its LiveKit settings when LiveKit is gone (MATRIX_LIVEKIT=auto)
if [ "${RUN_MATRIX}" = true ] && ${KC} -n ${MATRIX_NAMESPACE} get configmap matrix-identity >/dev/null 2>&1; then
    echo "Configuring the Matrix server without LiveKit (../matrix/setup.sh)"
    bash "${MATRIX_DIR}/setup.sh" || echo "WARNING: ../matrix/setup.sh failed; run it again." >&2
else
    echo "NOTE: run ../matrix/setup.sh to make the Matrix server forget LiveKit."
fi
