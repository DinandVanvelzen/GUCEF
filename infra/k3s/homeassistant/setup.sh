#!/bin/bash
# ---------------------------------------------------------------------------
# Installs Home Assistant in namespace homeassistant. Idempotent: a run with
# nothing to change leaves the installation as it is.
#
# - Configuration, database and accounts on PVC homeassistant-config-pvc.
# - Runs on the network of its node, for device discovery: http://<node>:38123.
# - Does the first start: the owner account (password in secrets.env) and a
#   long-lived access token for API clients in an owner-only file.
# - A Russound amplifier, when HA_RUSSOUND_HOST is set (see README.md).
#
# Needs k3s and a storage class. sudo is used only to open the firewall, when
# the rules are missing.
# Settings: config.env (see config.env.example), all optional.
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/lib.sh"

[ $# -eq 0 ] || { echo "Usage: $0"; exit 1; }

ha_load_config
ha_preflight
ha_detect_storage_class
ha_detect_node
ha_detect_locale
ha_check_port_free
echo "Storage class: ${HA_STORAGE_CLASS}"
echo "Node:          ${HA_NODE} (http://${HA_HOST}:${HA_PORT})"
echo "Time zone:     ${HA_TIME_ZONE}${HA_COUNTRY:+ (${HA_COUNTRY})}"
echo "Owner account: ${HA_OWNER}"
if [ -n "${HA_RUSSOUND_HOST}" ]; then
    echo "Russound:      ${HA_RUSSOUND_HOST}:${HA_RUSSOUND_PORT}"
else
    echo "Russound:      not configured"
fi

WORK="$(mktemp -d)"
trap 'rm -rf "${WORK:?}"' EXIT
chmod 700 "${WORK}"
mkdir "${WORK}/config"
ha_write_config_files "${WORK}/config" || ha_fail "Could not make the configuration."

ha_ensure_secrets
# The account name that goes with the password
STORED_OWNER="$(ha_local_secret HA_OWNER)"
[ -z "${STORED_OWNER}" ] || HA_OWNER="${STORED_OWNER}"
OWNER_PASSWORD="$(ha_local_secret HA_OWNER_PASSWORD)"

${KC} create namespace ${NAMESPACE} --dry-run=client -o yaml | ${KC} apply -f - || ha_fail "Could not create the namespace."

if ${KC} -n ${NAMESPACE} get pvc homeassistant-config-pvc >/dev/null 2>&1; then
    echo "PVC homeassistant-config-pvc exists; keeping it."
else
    ${KC} apply -f - <<EOT || ha_fail "Could not create the volume."
apiVersion: v1
kind: PersistentVolumeClaim
metadata:
  name: homeassistant-config-pvc
  namespace: ${NAMESPACE}
spec:
  accessModes:
    - ReadWriteOnce
  storageClassName: ${HA_STORAGE_CLASS}
  resources:
    requests:
      storage: ${HA_PVC_SIZE}
EOT
fi

${KC} -n ${NAMESPACE} create configmap homeassistant-config --from-file="${WORK}/config" --dry-run=client -o yaml \
    | ${KC} apply -f - || ha_fail "Could not store the configuration."

# Home Assistant reads its configuration at the start: a change of it restarts the pod
CONFIG_CHECKSUM="$(cd "${WORK}/config" && sha256sum -- * | sha256sum | cut -c1-16)"
ha_render "${SCRIPT_DIR}/deployment.yaml.tmpl" NAMESPACE CONFIG_CHECKSUM HA_NODE HA_IMAGE HA_PORT HA_TIME_ZONE \
    | ${KC} apply -f - || ha_fail "The deployment could not be applied."
echo "Waiting for Home Assistant (the first start downloads the image, which takes a while)..."
${KC} -n ${NAMESPACE} rollout status deployment/homeassistant --timeout=20m \
    || ha_fail "Home Assistant did not become ready." "Check: ${KC} -n ${NAMESPACE} logs deploy/homeassistant; ${KC} -n ${NAMESPACE} describe pod -l app=homeassistant"

ha_open_firewall

# ---------------------------------------------------------------------------
# First start: onboarding, owner account, access token. onboard.py runs in the
# container; what it needs, the secrets included, goes to it on stdin.
# ---------------------------------------------------------------------------
CURRENT_TOKEN=""
[ -r "${HA_TOKEN_FILE}" ] && CURRENT_TOKEN="$(tr -d '\r\n' < "${HA_TOKEN_FILE}")"

onboard_request()
{
    printf '{"port": %s' "${HA_PORT}"
    printf ', "username": %s' "$(ha_json_str "${HA_OWNER}")"
    printf ', "password": %s' "$(ha_json_str "${OWNER_PASSWORD}")"
    printf ', "name": %s' "$(ha_json_str "${HA_OWNER_NAME}")"
    printf ', "language": %s' "$(ha_json_str "${HA_LANGUAGE}")"
    printf ', "location_name": %s' "$(ha_json_str "${HA_LOCATION_NAME}")"
    printf ', "time_zone": %s' "$(ha_json_str "${HA_TIME_ZONE}")"
    printf ', "country": %s' "$(ha_json_str "${HA_COUNTRY}")"
    printf ', "currency": %s' "$(ha_json_str "${HA_CURRENCY}")"
    printf ', "latitude": %s' "$(ha_json_str "${HA_LATITUDE}")"
    printf ', "longitude": %s' "$(ha_json_str "${HA_LONGITUDE}")"
    printf ', "internal_url": %s' "$(ha_json_str "http://${HA_HOST}:${HA_PORT}")"
    printf ', "token_name": "gucef-backend"'
    printf ', "token": %s}\n' "$(ha_json_str "${CURRENT_TOKEN}")"
}

onboard_request | ${KC} -n ${NAMESPACE} exec -i deploy/homeassistant -c homeassistant -- \
    python3 -c "$(cat "${SCRIPT_DIR}/onboard.py")" > "${WORK}/onboard.json"
ONBOARD_RESULT=$?
if [ ${ONBOARD_RESULT} -eq 2 ]; then
    ha_fail "Home Assistant does not accept the account ${HA_OWNER} with the password in secrets.env." \
        "Set HA_OWNER and HA_OWNER_PASSWORD in ${SCRIPT_DIR}/secrets.env to an administrator account and run this again."
fi
[ ${ONBOARD_RESULT} -eq 0 ] || ha_fail "The first start could not be completed, see above." "Running this again continues where it stopped."

NEW_TOKEN="$(python3 -I -c 'import json,sys; print(json.load(sys.stdin)["token"] or "")' < "${WORK}/onboard.json")" \
    || ha_fail "Could not read the answer of the onboarding."
if [ -n "${NEW_TOKEN}" ]; then
    ha_write_token "${NEW_TOKEN}"
    echo "Wrote the access token to ${HA_TOKEN_FILE}"
else
    chmod 600 "${HA_TOKEN_FILE}"
fi

if [ -n "${HA_RUSSOUND_HOST}" ]; then
    timeout 5 bash -c 'exec 3<>"/dev/tcp/$0/$1"' "${HA_RUSSOUND_HOST}" "${HA_RUSSOUND_PORT}" 2>/dev/null \
        || echo "WARNING: nothing answers on ${HA_RUSSOUND_HOST}:${HA_RUSSOUND_PORT}. Run russound-pi.sh on the machine with the serial adapter (README.md); Home Assistant keeps trying."
fi

echo
echo "================================================================"
echo "Home Assistant is up."
echo "  Web page:      http://${HA_HOST}:${HA_PORT}"
echo "  Account:       ${HA_OWNER}, password HA_OWNER_PASSWORD in ${SCRIPT_DIR}/secrets.env"
echo "  API clients:   ws://${HA_HOST}:${HA_PORT}/api/websocket"
echo "                 token file ${HA_TOKEN_FILE}"
echo "  In the cluster: ws://homeassistant.${NAMESPACE}.svc.cluster.local:${HA_PORT}/api/websocket"
echo "  Found devices: Settings, Devices & services"
echo "================================================================"
