#!/bin/bash
# Removes Home Assistant (Deployment, Service, configuration of setup.sh).
# Kept unless --wipe-data is given: the namespace and the PVC homeassistant-config-pvc (configuration, accounts,
# devices, history). Kept in any case: config.env, secrets.env and the firewall rules.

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
    echo "WARNING: --wipe-data deletes the Home Assistant configuration, accounts, devices and history."
    read -r -p "Type 'wipe' to continue: " CONFIRM
    if [ "${CONFIRM}" != "wipe" ]; then
        echo "Aborted."
        exit 1
    fi
fi

ha_load_config

${KC} -n ${NAMESPACE} delete deployment homeassistant --ignore-not-found
${KC} -n ${NAMESPACE} delete service homeassistant --ignore-not-found
${KC} -n ${NAMESPACE} delete configmap homeassistant-config --ignore-not-found

if [ "${WIPE_DATA}" = true ]; then
    ${KC} -n ${NAMESPACE} delete pvc homeassistant-config-pvc --ignore-not-found
    ${KC} delete namespace ${NAMESPACE} --ignore-not-found
    # the token belongs to the accounts that are gone
    rm -f "${HA_TOKEN_FILE}"
    echo "Local secrets.env is kept: a new installation uses the same password."
else
    echo "Kept PVC homeassistant-config-pvc; ./setup.sh brings Home Assistant back with it."
fi
