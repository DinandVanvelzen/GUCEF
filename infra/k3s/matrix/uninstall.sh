#!/bin/bash
# Removes the Matrix server (Deployments, Services, Ingress, configuration, certificate).
# Kept unless --wipe-data is given: the PVC synapse-data-pvc (media, signing key), the PVC chat-hub-data, the PostgreSQL
# database synapse (messages, accounts, rooms), the Secret matrix-credentials and the ConfigMap
# matrix-identity (the permanent server name).

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/lib.sh"
WIPE_DATA=false

for arg in "$@"; do
    case "${arg}" in
        --wipe-data) WIPE_DATA=true ;;
        *) echo "Usage: $0 [--wipe-data]"; exit 1 ;;
    esac
done

if [ "${WIPE_DATA}" = true ]; then
    echo "WARNING: --wipe-data deletes all Matrix accounts, rooms, messages and media."
    read -r -p "Type 'wipe' to continue: " CONFIRM
    if [ "${CONFIRM}" != "wipe" ]; then
        echo "Aborted."
        exit 1
    fi
fi

${KC} -n ${NAMESPACE} delete ingress matrix --ignore-not-found
${KC} -n ${NAMESPACE} delete deployment chat-hub --ignore-not-found
${KC} -n ${NAMESPACE} delete configmap matrix-hub-config --ignore-not-found
${KC} -n ${NAMESPACE} delete secret matrix-hub-secrets matrix-hub-tools matrix-hub-audio voiceprint-token voiceprint-key --ignore-not-found
${KC} -n ${NAMESPACE} delete service chat-hub-audio --ignore-not-found
${KC} -n ${NAMESPACE} delete networkpolicy chat-hub --ignore-not-found
${KC} -n ${NAMESPACE} delete deployment synapse element-web --ignore-not-found
${KC} -n ${NAMESPACE} delete service synapse element-web --ignore-not-found
${KC} -n ${NAMESPACE} delete secret synapse-config --ignore-not-found
${KC} -n ${NAMESPACE} delete configmap element-config --ignore-not-found
${KC} -n ${NAMESPACE} delete certificate matrix-tls --ignore-not-found
${KC} -n ${NAMESPACE} delete issuer matrix-selfsigned --ignore-not-found
${KC} -n ${NAMESPACE} delete secret matrix-tls --ignore-not-found

if [ "${WIPE_DATA}" = true ]; then
    ${KC} -n ${NAMESPACE} delete pvc synapse-data-pvc chat-hub-data --ignore-not-found
    PGPOD=$(${KC} -n ${PG_NAMESPACE} get pod -o jsonpath='{.items[0].metadata.name}')
    PGPASS=$(${KC} -n ${PG_NAMESPACE} get secret postgresql-credentials -o jsonpath='{.data.POSTGRES_PASSWORD}' | base64 -d)
    ${KC} -n ${PG_NAMESPACE} exec "${PGPOD}" -c postgres -- env PGPASSWORD="${PGPASS}" psql -U postgres -c "DROP DATABASE IF EXISTS synapse;"
    ${KC} -n ${PG_NAMESPACE} exec "${PGPOD}" -c postgres -- env PGPASSWORD="${PGPASS}" psql -U postgres -c "DROP ROLE IF EXISTS synapse;"
    ${KC} delete namespace ${NAMESPACE} --ignore-not-found
    echo "Local secrets.env and sealed-secret.yaml are kept; delete them to start with new passwords."
else
    echo "Kept PVCs synapse-data-pvc and chat-hub-data, database synapse, Secret matrix-credentials and the server name."
fi
