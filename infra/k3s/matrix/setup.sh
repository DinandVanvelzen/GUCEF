#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the Matrix server (Synapse) and its browser client (Element Web) in namespace matrix. Idempotent.
#
# - Messages, accounts and rooms in PostgreSQL (database and role "synapse" in my-postgres).
# - Media (photos, videos, files) and the signing key on PVC synapse-data-pvc.
# - HTTPS on port 443 of the cluster through Traefik, for MATRIX_HOST: Element Web at /, the Matrix API at /_matrix.
# - A closed home server: nobody can register from a client, federation is off unless MATRIX_FEDERATION=true.
# - Accounts and rooms (MATRIX_ADMIN_ACCOUNT, MATRIX_ACCOUNTS, MATRIX_ROOMS) are made by this script.
#
# Options:
#   --new-password <account>     give the account a new generated password (three words and a
#                                number); printed at the end
#   --reset-password <account>   set the account's password to the value in secrets.env
#                                (MATRIX_PASSWORD_<account>), e.g. after editing it there
#   Both may be given more than once.
# ---------------------------------------------------------------------------
# builds and caches go to the folders of the user who runs this; it asks for sudo itself where it needs it
[ "$(id -u)" -ne 0 ] || { echo "ERROR: Run this as your own user, not as root or through sudo: it asks for sudo itself where it needs it." >&2; exit 1; }

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/lib.sh"
source "${SCRIPT_DIR}/../common/image-import.sh"

RESET_PASSWORDS=""
NEW_PASSWORDS=""
while [ $# -gt 0 ]; do
    case "$1" in
        --new-password)
            [ -n "$2" ] || matrix_fail "--new-password needs an account name."
            NEW_PASSWORDS="${NEW_PASSWORDS} $2"
            RESET_PASSWORDS="${RESET_PASSWORDS} $2"
            shift 2
            ;;
        --reset-password)
            [ -n "$2" ] || matrix_fail "--reset-password needs an account name."
            RESET_PASSWORDS="${RESET_PASSWORDS} $2"
            shift 2
            ;;
        *) echo "Usage: $0 [--new-password <account>]... [--reset-password <account>]..."; exit 1 ;;
    esac
done

matrix_load_config
matrix_preflight
matrix_detect_storage_class
matrix_detect_host
for ACCT in ${RESET_PASSWORDS}; do
    [[ " ${MATRIX_ALL_ACCOUNTS} " == *" ${ACCT} "* ]] || matrix_fail "${ACCT} is not in MATRIX_ADMIN_ACCOUNT or MATRIX_ACCOUNTS."
done
echo "Storage class: ${MATRIX_STORAGE_CLASS}"
echo "Host:          ${MATRIX_HOST}$([ "${MATRIX_HOST_AUTODETECTED}" = "true" ] && echo ' (auto-detected; set MATRIX_HOST in config.env to use a DNS name)')"
echo "Server name:   ${MATRIX_SERVER_NAME} (permanent)"
echo "Accounts:      ${MATRIX_ALL_ACCOUNTS}(administrator: ${MATRIX_ADMIN_ACCOUNT})"
echo "Rooms:         ${MATRIX_ROOMS}"
echo "Federation:    ${MATRIX_FEDERATION}"

# ---------------------------------------------------------------------------
# Namespace and credentials
# ---------------------------------------------------------------------------
${KC} create namespace ${NAMESPACE} --dry-run=client -o yaml | ${KC} apply -f -

# --new-password: drop the old value; create-sealed-secret.sh generates a new one
for ACCT in ${NEW_PASSWORDS}; do
    [ -f "${SCRIPT_DIR}/secrets.env" ] && sed -i "/^MATRIX_PASSWORD_${ACCT}=/d" "${SCRIPT_DIR}/secrets.env"
done
bash "${SCRIPT_DIR}/create-sealed-secret.sh" || matrix_fail "Failed to create the sealed secret."
${KC} apply -f "${SCRIPT_DIR}/sealed-secret.yaml" -n ${NAMESPACE} || matrix_fail "Applying sealed-secret.yaml failed."

# The sealed-secrets controller needs a moment to produce or update the Secret
EXPECTED_STEWARD=$(matrix_local_secret MATRIX_STEWARD_PASSWORD)
echo "Waiting for secret matrix-credentials..."
for _ in $(seq 1 30); do
    [ "$(matrix_secret STEWARD_PASSWORD)" = "${EXPECTED_STEWARD}" ] && break
    sleep 2
done
[ "$(matrix_secret STEWARD_PASSWORD)" = "${EXPECTED_STEWARD}" ] || matrix_fail "Secret matrix-credentials was not created or does not match secrets.env." \
    "After a cluster rebuild, delete sealed-secret.yaml and run ./setup.sh again."

MATRIX_DB_PASSWORD=$(matrix_secret DB_PASSWORD)
MATRIX_REGISTRATION_SECRET=$(matrix_secret REGISTRATION_SECRET)
MATRIX_MACAROON_SECRET=$(matrix_secret MACAROON_SECRET)
MATRIX_FORM_SECRET=$(matrix_secret FORM_SECRET)
STEWARD_PASSWORD=$(matrix_secret STEWARD_PASSWORD)
# The values go between double quotes in homeserver.yaml
for VAR in MATRIX_DB_PASSWORD MATRIX_REGISTRATION_SECRET MATRIX_MACAROON_SECRET MATRIX_FORM_SECRET; do
    VAL="${!VAR}"
    VAL="${VAL//\\/\\\\}"
    printf -v "${VAR}_YAML" '%s' "${VAL//\"/\\\"}"
done

# The server name is permanent: remember it, and the host it was reached at
${KC} -n ${NAMESPACE} create configmap matrix-identity \
    --from-literal=server_name="${MATRIX_SERVER_NAME}" --from-literal=host="${MATRIX_HOST}" \
    --dry-run=client -o yaml | ${KC} apply -f -

# ---------------------------------------------------------------------------
# Database and role in my-postgres. Synapse needs the C collation.
# ---------------------------------------------------------------------------
PG_SUPER_PASS=$(${KC} -n ${PG_NAMESPACE} get secret postgresql-credentials -o jsonpath='{.data.POSTGRES_PASSWORD}' | base64 -d)
[ -n "${PG_SUPER_PASS}" ] || matrix_fail "Could not read the PostgreSQL superuser password."

psql_exec()
{
    ${KC} -n ${PG_NAMESPACE} exec -i ${PG_POD} -c postgres -- env PGPASSWORD="${PG_SUPER_PASS}" psql -U postgres -v ON_ERROR_STOP=1 -tA "$@"
}

if [ "$(psql_exec -c "SELECT 1 FROM pg_roles WHERE rolname='synapse'")" != "1" ]; then
    echo "Creating database role synapse..."
    # Password passed through stdin as a psql variable to avoid quoting problems
    printf "CREATE ROLE synapse LOGIN PASSWORD :'pw';\n" | psql_exec -v "pw=${MATRIX_DB_PASSWORD}" || exit 1
else
    printf "ALTER ROLE synapse PASSWORD :'pw';\n" | psql_exec -v "pw=${MATRIX_DB_PASSWORD}" >/dev/null || exit 1
fi
if [ "$(psql_exec -c "SELECT 1 FROM pg_database WHERE datname='synapse'")" != "1" ]; then
    echo "Creating database synapse..."
    psql_exec -c "CREATE DATABASE synapse OWNER synapse ENCODING 'UTF8' LC_COLLATE='C' LC_CTYPE='C' TEMPLATE template0" || exit 1
fi

# ---------------------------------------------------------------------------
# Volume for media and the signing key
# ---------------------------------------------------------------------------
if ${KC} -n ${NAMESPACE} get pvc synapse-data-pvc >/dev/null 2>&1; then
    echo "PVC synapse-data-pvc exists; keeping it."
else
    ${KC} apply -f - <<EOT
apiVersion: v1
kind: PersistentVolumeClaim
metadata:
  name: synapse-data-pvc
  namespace: ${NAMESPACE}
spec:
  accessModes:
    - ReadWriteOnce
  storageClassName: ${MATRIX_STORAGE_CLASS}
  resources:
    requests:
      storage: ${MATRIX_PVC_SIZE}
EOT
fi

# ---------------------------------------------------------------------------
# TLS certificate for MATRIX_HOST: from the ClusterIssuer MATRIX_TLS_ISSUER, else self-signed
# ---------------------------------------------------------------------------
if [ -n "${MATRIX_TLS_ISSUER}" ]; then
    ISSUER_NAME="${MATRIX_TLS_ISSUER}"
    ISSUER_KIND="ClusterIssuer"
    CERT_DURATION=""
    ${KC} -n ${NAMESPACE} delete issuer matrix-selfsigned --ignore-not-found >/dev/null
else
    ISSUER_NAME="matrix-selfsigned"
    ISSUER_KIND="Issuer"
    # long-lived: devices that accepted the certificate are not asked again for years
    CERT_DURATION=$'  duration: 87600h\n  renewBefore: 720h'
    ${KC} apply -f - <<EOT
apiVersion: cert-manager.io/v1
kind: Issuer
metadata:
  name: matrix-selfsigned
  namespace: ${NAMESPACE}
spec:
  selfSigned: {}
EOT
fi
${KC} apply -f - <<EOT
apiVersion: cert-manager.io/v1
kind: Certificate
metadata:
  name: matrix-tls
  namespace: ${NAMESPACE}
spec:
  secretName: matrix-tls
  commonName: ${MATRIX_HOST}
${CERT_DURATION}
  privateKey:
    algorithm: ECDSA
    size: 256
  dnsNames:
    - ${MATRIX_HOST}
  issuerRef:
    name: ${ISSUER_NAME}
    kind: ${ISSUER_KIND}
EOT
${KC} -n ${NAMESPACE} wait --for=condition=Ready certificate/matrix-tls --timeout=180s \
    || matrix_fail "Certificate matrix-tls is not ready." "Check: ${KC} -n ${NAMESPACE} describe certificate matrix-tls"

# ---------------------------------------------------------------------------
# Synapse configuration (Secret synapse-config: it holds the database password and the secrets of Synapse)
# and the configuration of Element Web
# ---------------------------------------------------------------------------
if [ "${MATRIX_FEDERATION}" = "true" ]; then
    MATRIX_FEDERATION_CONFIG=$'# Federation: other servers find this one through /.well-known/matrix/server on port 443\nserve_server_wellknown: true'
else
    MATRIX_FEDERATION_CONFIG=$'# Closed home server: no other server is talked to\nfederation_domain_whitelist: []\ntrusted_key_servers: []\nsuppress_key_server_warning: true'
fi
RENDER_DIR=$(mktemp -d)
trap 'rm -rf "${RENDER_DIR}"' EXIT
chmod 700 "${RENDER_DIR}"
# With a self-signed certificate browsers do not run the service worker of Element, which is what logs in to fetch
# pictures and files: they are then served without a login, to whoever knows the address of one
MATRIX_MEDIA_CONFIG=""
if [ -z "${MATRIX_TLS_ISSUER}" ]; then
    MATRIX_MEDIA_CONFIG="enable_authenticated_media: false"
fi
# MatrixRTC: Element Call (the calls of Element X and Element Web) through the LiveKit of ../livekit, when that is installed.
# lk-jwt-service is an application service of this server: Synapse hands it the token requests of the clients
# (/_matrix/client/v1/rtc/livekit) and tells the clients where the SFU is (/_matrix/client/v1/rtc/transports and the
# rtc_foci of /.well-known/matrix/client).
MATRIX_LIVEKIT_CONFIG=""
LIVEKIT_STATUS="not used (../livekit/setup.sh installs it)"
HAS_LIVEKIT_REGISTRATION=false
read -r LK_SFU_URL LK_JWT_URL LK_SERVICE_URL LK_AS_TOKEN LK_HS_TOKEN <<< "$(matrix_livekit_settings)"
if [ -n "${LK_SFU_URL}" ]; then
    # lk-jwt-service asks this server who a caller is, and finds it the way other servers do: /.well-known/matrix/server,
    # else port 8448, where nothing listens. A closed server needs that page too then; it stays closed, federation is
    # refused by federation_domain_whitelist
    if [ "${MATRIX_FEDERATION}" != "true" ]; then
        MATRIX_FEDERATION_CONFIG+=$'\n# lk-jwt-service finds this server through /.well-known/matrix/server on port 443\nserve_server_wellknown: true'
    fi
    MATRIX_LIVEKIT_CONFIG=$(cat <<EOT
# MatrixRTC through LiveKit (../livekit)
experimental_features:
  msc4143_enabled: true
  msc4075_enabled: true
  msc4354_enabled: true
  msc4502_enabled: true
  msc4512_enabled: true
# delayed events: the "dead man's switch" with which a call member leaves when its client disappears
max_event_delay_duration: 24h
rc_delayed_event_mgmt:
  per_second: 1
  burst_count: 20
matrix_rtc:
  transports:
    - type: livekit
      url: "${LK_SFU_URL}"
      livekit_service_url: "${LK_JWT_URL}"
app_service_config_files:
  - /config/livekit-appservice.yaml
extra_well_known_client_content:
  org.matrix.msc4143.rtc_foci:
    - type: livekit
      livekit_service_url: "${LK_JWT_URL}"
EOT
)
    cat > "${RENDER_DIR}/livekit-appservice.yaml" <<EOT
id: "LiveKit JWT service"
as_token: "${LK_AS_TOKEN}"
hs_token: "${LK_HS_TOKEN}"
sender_localpart: "_lk_jwt_service"
namespaces:
  users:
    - exclusive: false
      regex: ".*"
url: null
io.element.msc4502.scopes: [ "urn:matrix:client:io.element.msc4502:rooms:is_joined" ]
io.element.msc4512.proxy_prefix: "rtc/livekit"
io.element.msc4512.proxy_url: "${LK_SERVICE_URL}"
EOT
    HAS_LIVEKIT_REGISTRATION=true
    LIVEKIT_STATUS="Element Call through ${LK_SFU_URL}"
fi
matrix_render "${SCRIPT_DIR}/synapse/homeserver.yaml.tmpl" MATRIX_SERVER_NAME MATRIX_HOST MATRIX_DB_PASSWORD_YAML MATRIX_PG_HOST \
    MATRIX_MAX_UPLOAD MATRIX_DEFAULT_ENCRYPTION MATRIX_REGISTRATION_SECRET_YAML MATRIX_MACAROON_SECRET_YAML MATRIX_FORM_SECRET_YAML MATRIX_FEDERATION_CONFIG MATRIX_MEDIA_CONFIG MATRIX_LIVEKIT_CONFIG > "${RENDER_DIR}/homeserver.yaml"
cp "${SCRIPT_DIR}/synapse/log.config" "${RENDER_DIR}/log.config"
SYNAPSE_CONFIG_ARGS=(--from-file=homeserver.yaml="${RENDER_DIR}/homeserver.yaml" --from-file=log.config="${RENDER_DIR}/log.config")
[ "${HAS_LIVEKIT_REGISTRATION}" = "false" ] || SYNAPSE_CONFIG_ARGS+=(--from-file=livekit-appservice.yaml="${RENDER_DIR}/livekit-appservice.yaml")
${KC} -n ${NAMESPACE} create secret generic synapse-config "${SYNAPSE_CONFIG_ARGS[@]}" \
    --dry-run=client -o yaml | ${KC} apply -f -
CONFIG_SUM=$(cat "${RENDER_DIR}/homeserver.yaml" "${RENDER_DIR}/livekit-appservice.yaml" 2>/dev/null | sha256sum | cut -c1-16)

matrix_render "${SCRIPT_DIR}/element/config.json.tmpl" MATRIX_HOST MATRIX_SERVER_NAME MATRIX_BRAND > "${RENDER_DIR}/config.json"
${KC} -n ${NAMESPACE} create configmap element-config \
    --from-file=config.json="${RENDER_DIR}/config.json" \
    --dry-run=client -o yaml | ${KC} apply -f -

# ---------------------------------------------------------------------------
# Servers
# ---------------------------------------------------------------------------
matrix_render "${SCRIPT_DIR}/synapse/deployment.yaml.tmpl" MATRIX_SYNAPSE_IMAGE | ${KC} apply -f -
# Synapse reads its configuration at start: a changed configuration restarts it
if [ "$(${KC} -n ${NAMESPACE} get deployment synapse -o jsonpath='{.spec.template.metadata.annotations.config-sum}')" != "${CONFIG_SUM}" ]; then
    ${KC} -n ${NAMESPACE} patch deployment synapse --type merge \
        -p "{\"spec\":{\"template\":{\"metadata\":{\"annotations\":{\"config-sum\":\"${CONFIG_SUM}\"}}}}}" >/dev/null
fi
matrix_render "${SCRIPT_DIR}/element/deployment.yaml.tmpl" MATRIX_ELEMENT_IMAGE MATRIX_HOST | ${KC} apply -f -
${KC} -n ${NAMESPACE} rollout status deployment/synapse --timeout=10m \
    || matrix_fail "Synapse did not become ready." "Check: ${KC} -n ${NAMESPACE} logs deploy/synapse"
${KC} -n ${NAMESPACE} rollout status deployment/element-web --timeout=5m \
    || matrix_fail "Element Web did not become ready." "Check: ${KC} -n ${NAMESPACE} logs deploy/element-web"
# lk-jwt-service (../livekit) goes on using what it last found of this server, also a failed lookup. The configuration it
# was last started against is noted on it, so it restarts when that changes, like Synapse above
if [ "${HAS_LIVEKIT_REGISTRATION}" = "true" ] && ${KC} -n livekit get deployment lk-jwt-service >/dev/null 2>&1 \
    && [ "$(${KC} -n livekit get deployment lk-jwt-service -o jsonpath='{.spec.template.metadata.annotations.matrix-config-sum}')" != "${CONFIG_SUM}" ]; then
    ${KC} -n livekit patch deployment lk-jwt-service --type merge \
        -p "{\"spec\":{\"template\":{\"metadata\":{\"annotations\":{\"matrix-config-sum\":\"${CONFIG_SUM}\"}}}}}" >/dev/null \
        && ${KC} -n livekit rollout status deployment/lk-jwt-service --timeout=3m \
        || echo "WARNING: lk-jwt-service did not restart; Element Call calls may fail until it has. Check: ${KC} -n livekit logs deploy/lk-jwt-service" >&2
fi

# ---------------------------------------------------------------------------
# Provisioning through a port-forward to the Synapse service
# ---------------------------------------------------------------------------
LOCAL_PORT=28008
${KC} -n ${NAMESPACE} port-forward svc/synapse ${LOCAL_PORT}:8008 >/dev/null 2>&1 &
PF_PID=$!
trap 'kill ${PF_PID} 2>/dev/null; rm -rf "${RENDER_DIR}"' EXIT
API="http://127.0.0.1:${LOCAL_PORT}"
for _ in $(seq 1 30); do
    curl -s -m 5 "${API}/health" | grep -q OK && break
    sleep 1
done
curl -s -m 5 "${API}/health" | grep -q OK || matrix_fail "Synapse does not answer through the port-forward."

PROVISION_FAIL=0
# "account password" lines of the accounts created or given a password in this run
NEW_LOGINS=""

# Logs ACCOUNT in with PASSWORD; prints the access token, nothing when the login is refused
matrix_login()
{
    curl -s -m 15 -X POST "${API}/_matrix/client/v3/login" -H 'Content-Type: application/json' \
        -d "{\"type\":\"m.login.password\",\"identifier\":{\"type\":\"m.id.user\",\"user\":$(matrix_json_str "$1")},\"password\":$(matrix_json_str "$2")}" \
        | sed -n 's/.*"access_token" *: *"\([^"]*\)".*/\1/p'
}

# The steward is the server admin of setup.sh. It is made with the shared secret, the one way to make a first admin.
TOKEN=$(matrix_login steward "${STEWARD_PASSWORD}")
if [ -z "${TOKEN}" ]; then
    echo "Creating account steward..."
    ${KC} -n ${NAMESPACE} exec deploy/synapse -- register_new_matrix_user -c /config/homeserver.yaml \
        -u steward -p "${STEWARD_PASSWORD}" -a "http://localhost:8008" >/dev/null 2>&1
    TOKEN=$(matrix_login steward "${STEWARD_PASSWORD}")
fi
[ -n "${TOKEN}" ] || matrix_fail "Could not log in as the account steward." \
    "If it was made with another password, deactivate it or set MATRIX_STEWARD_PASSWORD in secrets.env to that password."

# Admin API call as steward: matrix_admin METHOD PATH [JSON]; prints the body, then the status code on its own line
matrix_admin()
{
    local body=()
    [ -z "$3" ] || body=( -d "$3" )
    curl -s -m 20 -X "$1" "${API}$2" -H "Authorization: Bearer ${TOKEN}" -H 'Content-Type: application/json' \
        "${body[@]}" -w '\n%{http_code}\n'
}

# Creates ACCOUNT with PASSWORD when it does not exist; with "reset" sets the password of an existing one.
# The login of a person is listed in the summary; with "quiet" as the fifth argument it is not (bots). The sixth argument
# is the display name, default the account name.
ensure_account()
{
    local acct="$1" pass="$2" mode="$3" admin="$4" quiet="$5" display="${6:-$1}" mxid out code
    mxid="@${acct}:${MATRIX_SERVER_NAME}"
    out=$(matrix_admin GET "/_synapse/admin/v2/users/$(matrix_urlenc "${mxid}")")
    code=$(echo "${out}" | tail -n 1)
    if [ "${code}" = "200" ] && [ "${mode}" != "reset" ]; then
        return
    fi
    out=$(matrix_admin PUT "/_synapse/admin/v2/users/$(matrix_urlenc "${mxid}")" \
        "{\"password\":$(matrix_json_str "${pass}"),\"admin\":${admin},\"displayname\":$(matrix_json_str "${display}"),\"logout_devices\":false}")
    code=$(echo "${out}" | tail -n 1)
    if [ "${code}" = "200" ] || [ "${code}" = "201" ]; then
        if [ "${code}" = "201" ]; then echo "Account ${acct}: created."; else echo "Account ${acct}: password set."; fi
        [ -n "${quiet}" ] || NEW_LOGINS="${NEW_LOGINS}${acct} ${pass}"$'\n'
    else
        echo "ERROR: creating or updating account ${acct}: $(echo "${out}" | head -n -1)"
        PROVISION_FAIL=1
    fi
}


# ---------------------------------------------------------------------------
# Bots (gucefChatHub): a bot runs when its model can be reached: llama-server in namespace llm, or a vendor whose API key
# is in secrets.env. Each has an account of its own (they do not count as people), a room of its own and the shared rooms.
# ---------------------------------------------------------------------------
ACTIVE_BOTS=""
INACTIVE_BOTS=""
if [ "${MATRIX_HUB}" = "enabled" ]; then
    for BOT in ${MATRIX_BOTS}; do
        KEY=$(matrix_bot_setting "${BOT}" API_KEY)
        if [ -n "${KEY}" ]; then
            if [ -n "$(matrix_local_secret "${KEY}")" ]; then
                ACTIVE_BOTS="${ACTIVE_BOTS}${BOT} "
            else
                INACTIVE_BOTS="${INACTIVE_BOTS}${BOT} (put the API key in ${KEY} in secrets.env)"$'\n'
            fi
        elif [[ "$(matrix_bot_setting "${BOT}" BASE_URL)" == *".${CHATHUB_LLM_NAMESPACE}.svc"* ]] && ! ${KC} -n ${CHATHUB_LLM_NAMESPACE} get svc llama-server >/dev/null 2>&1; then
            INACTIVE_BOTS="${INACTIVE_BOTS}${BOT} (the local LLM server is not installed: ../llm/setup.sh)"$'\n'
        else
            ACTIVE_BOTS="${ACTIVE_BOTS}${BOT} "
        fi
    done
fi
echo "Bots:          ${ACTIVE_BOTS:-none}"
# The picture bot (MATRIX_IMAGEBOT): no model, the picture tool only; its hub entry is written once the tool is there
IMAGE_BOT=""
if [ "${MATRIX_HUB}" = "enabled" ] && [ -n "${MATRIX_IMAGEBOT_ACCOUNT}" ]; then
    if [ -n "$(matrix_local_secret "MATRIX_BOT_PASSWORD_${MATRIX_IMAGEBOT_ACCOUNT}")" ]; then
        IMAGE_BOT="${MATRIX_IMAGEBOT_ACCOUNT}"
        echo "Picture bot:   ${MATRIX_IMAGEBOT} (${IMAGE_BOT})"
    else
        echo "WARNING: no MATRIX_BOT_PASSWORD_${MATRIX_IMAGEBOT_ACCOUNT} in secrets.env (./create-sealed-secret.sh): there is no picture bot." >&2
    fi
fi

# The rooms: MATRIX_ROOMS, the rooms of the bots and the rooms they are in
ALL_ROOMS="${MATRIX_ROOMS}"
for BOT in ${ACTIVE_BOTS} ${IMAGE_BOT}; do
    ALL_ROOMS="${ALL_ROOMS} $(matrix_bot_setting "${BOT}" ROOM) $(matrix_bot_setting "${BOT}" CHANNELS)"
done
ALL_ROOMS=$(echo ${ALL_ROOMS} | tr ' ' '\n' | awk 'NF && !seen[tolower($0)]++' | tr '\n' ' ')

for ACCT in ${MATRIX_ALL_ACCOUNTS}; do
    PASS=$(matrix_local_secret "MATRIX_PASSWORD_${ACCT}")
    [ -n "${PASS}" ] || { echo "ERROR: no MATRIX_PASSWORD_${ACCT} in secrets.env"; PROVISION_FAIL=1; continue; }
    MODE=""
    [[ " ${RESET_PASSWORDS} " == *" ${ACCT} "* ]] && MODE=reset
    ADMIN=false
    [ "${ACCT}" = "${MATRIX_ADMIN_ACCOUNT}" ] && ADMIN=true
    ensure_account "${ACCT}" "${PASS}" "${MODE}" "${ADMIN}"
done

# Bots: their passwords are those of secrets.env, set on every run; the rate limits of the server do not apply to them
for BOT in ${ACTIVE_BOTS} ${IMAGE_BOT}; do
    DISPLAY_NAME="${BOT}"
    [ "${BOT}" != "${IMAGE_BOT}" ] || DISPLAY_NAME="${MATRIX_IMAGEBOT}"
    ensure_account "${BOT}" "$(matrix_local_secret "MATRIX_BOT_PASSWORD_${BOT}")" reset false quiet "${DISPLAY_NAME}" >/dev/null
    matrix_admin POST "/_synapse/admin/v1/users/$(matrix_urlenc "@${BOT}:${MATRIX_SERVER_NAME}")/override_ratelimit" \
        '{"messages_per_second":0,"burst_count":0}' >/dev/null
done

# !wipe: a server administrator of its own for the hub, used for the admin API only (redactions, media, purges of the
# private chats of a person who asks). Its password is set on every run; without MATRIX_WIPE the hub does not get it.
WIPE_ADMIN=""
if [ "${MATRIX_HUB}" = "enabled" ] && [ "${MATRIX_WIPE}" = "true" ]; then
    if [ -n "$(matrix_local_secret MATRIX_WIPE_ADMIN_PASSWORD)" ]; then
        ensure_account "${MATRIX_WIPE_ADMIN}" "$(matrix_local_secret MATRIX_WIPE_ADMIN_PASSWORD)" reset true quiet "Chat hub administration" >/dev/null
        matrix_admin POST "/_synapse/admin/v1/users/$(matrix_urlenc "@${MATRIX_WIPE_ADMIN}:${MATRIX_SERVER_NAME}")/override_ratelimit" \
            '{"messages_per_second":0,"burst_count":0}' >/dev/null
        WIPE_ADMIN="${MATRIX_WIPE_ADMIN}"
    else
        echo "WARNING: no MATRIX_WIPE_ADMIN_PASSWORD in secrets.env (./create-sealed-secret.sh): !wipe clears the memory of the hub only." >&2
    fi
fi

# Rooms: created by the steward when their alias is free; every account of this server finds them in the room
# directory and joins them. The administrator is invited as a moderator.
ADMIN_MXID="@${MATRIX_ADMIN_ACCOUNT}:${MATRIX_SERVER_NAME}"
for ROOM in ${ALL_ROOMS}; do
    ALIAS="#${ROOM}:${MATRIX_SERVER_NAME}"
    OUT=$(curl -s -m 15 -o /dev/null -w '%{http_code}' -H "Authorization: Bearer ${TOKEN}" \
        "${API}/_matrix/client/v3/directory/room/$(matrix_urlenc "${ALIAS}")")
    if [ "${OUT}" = "200" ]; then
        echo "Room ${ALIAS}: exists."
        continue
    fi
    OUT=$(curl -s -m 30 -X POST "${API}/_matrix/client/v3/createRoom" -H "Authorization: Bearer ${TOKEN}" -H 'Content-Type: application/json' \
        -d "{\"preset\":\"public_chat\",\"visibility\":\"public\",\"room_alias_name\":$(matrix_json_str "${ROOM}"),\"name\":$(matrix_json_str "${ROOM}"),\"topic\":\"\",\"invite\":[$(matrix_json_str "${ADMIN_MXID}")],\"power_level_content_override\":{\"users\":{\"${ADMIN_MXID}\":100}}}")
    if echo "${OUT}" | grep -q '"room_id"'; then
        echo "Room ${ALIAS}: created."
    else
        echo "ERROR: creating room ${ALIAS}: ${OUT}"
        PROVISION_FAIL=1
    fi
done
# Call chats: a voice call needs a chat of exactly two, so every person gets one with each bot that has a voice
# access token of an account, made by the steward: matrix_token_for <user id>
matrix_token_for()
{
    matrix_admin POST "/_synapse/admin/v1/users/$(matrix_urlenc "$1")/login" '{}' | sed -n 's/.*"access_token" *: *"\([^"]*\)".*/\1/p'
}

if [ "${MATRIX_CALLS}" != "none" ]; then
    for BOT in ${ACTIVE_BOTS}; do
        [ -n "$(matrix_bot_setting "${BOT}" VOICE)" ] || continue
        BOT_MXID="@${BOT}:${MATRIX_SERVER_NAME}"
        BOT_TOKEN=$(matrix_token_for "${BOT_MXID}")
        for ACCT in ${MATRIX_ALL_ACCOUNTS}; do
            ACCT_MXID="@${ACCT}:${MATRIX_SERVER_NAME}"
            ACCT_TOKEN=$(matrix_token_for "${ACCT_MXID}")
            if ! PERSON_TOKEN="${ACCT_TOKEN}" BOT_TOKEN="${BOT_TOKEN}" \
                    python3 -I "${SCRIPT_DIR}/call_chat.py" "${API}" "${ACCT_MXID}" "${BOT_MXID}" "Call ${BOT^}"; then
                echo "ERROR: the call chat of ${ACCT} with ${BOT} could not be made."
                PROVISION_FAIL=1
            fi
            [ -z "${ACCT_TOKEN}" ] || curl -s -m 10 -X POST "${API}/_matrix/client/v3/logout" -H "Authorization: Bearer ${ACCT_TOKEN}" >/dev/null
        done
        [ -z "${BOT_TOKEN}" ] || curl -s -m 10 -X POST "${API}/_matrix/client/v3/logout" -H "Authorization: Bearer ${BOT_TOKEN}" >/dev/null
    done
fi
curl -s -m 10 -X POST "${API}/_matrix/client/v3/logout" -H "Authorization: Bearer ${TOKEN}" >/dev/null

# ---------------------------------------------------------------------------
# gucefChatHub: the bots
# ---------------------------------------------------------------------------
HUB_STATUS=""
if [ -n "${ACTIVE_BOTS}${IMAGE_BOT}" ]; then
    read -r STT_URL STT_MODEL STT_LANGUAGE <<< "$(matrix_stt_settings)"
    TTS_ENGINES_JSON="$(matrix_tts_engines "$(matrix_tts_settings)")"
    CLUSTER_VOICES=""
    if [[ "${TTS_ENGINES_JSON}" == *'"name": "cluster"'* ]]; then
        CLUSTER_VOICES="$(matrix_cluster_voices)"
        [ -z "${CLUSTER_VOICES}" ] || echo "Voices:        $(echo "${CLUSTER_VOICES}" | paste -sd, - | sed 's/,/, /g')"
    fi
    for BOT in ${ACTIVE_BOTS}; do
        VOICE=$(matrix_bot_setting "${BOT}" VOICE)
        ENGINE=$(matrix_bot_setting "${BOT}" VOICE_ENGINE)
        if [ -n "${VOICE}" ] && [ -n "${CLUSTER_VOICES}" ] && { [ -z "${ENGINE}" ] || [ "${ENGINE}" = "cluster" ]; } \
                && ! matrix_has_voice "${CLUSTER_VOICES}" "${VOICE}"; then
            echo "WARNING: the speech service lists no voice '${VOICE}' (MATRIX_BOT_${BOT^^}_VOICE)." >&2
        fi
    done
    # calls need the speech to text service: what is said in a call goes through it
    CALLS_ADDRESS=""
    if [ "${MATRIX_CALLS}" != "none" ]; then
        if [ -n "${STT_URL}" ]; then
            CALLS_ADDRESS="${MATRIX_CALLS_ADDRESS:-${MATRIX_NODE_IP}}"
            [ -n "${CALLS_ADDRESS}" ] || matrix_fail "Could not detect the address of the node for calls." "Set MATRIX_CALLS_ADDRESS in config.env."
        elif [ "${MATRIX_CALLS}" = "enabled" ]; then
            echo "WARNING: MATRIX_CALLS=enabled, but there is no speech to text service (../stt/setup.sh); the bots take no calls." >&2
        fi
    fi
    if [ -n "${CALLS_ADDRESS}" ]; then
        matrix_open_call_port
    fi
    # the audio socket (audioCalls) for the call bridge of ../livekit; its token is MATRIX_HUB_AUDIO_TOKEN of secrets.env
    HUB_AUDIO=false
    if matrix_hub_audio_enabled; then
        if [ -n "$(matrix_local_secret MATRIX_HUB_AUDIO_TOKEN)" ]; then
            HUB_AUDIO=true
        else
            matrix_fail "There is no MATRIX_HUB_AUDIO_TOKEN in secrets.env." "It is generated by create-sealed-secret.sh; run ./setup.sh again."
        fi
    fi
    # speaker verification (the speaker section): the token of the voiceprint service is copied from its namespace, the key of
    # the sealed store is MATRIX_SPEAKER_KEY of secrets.env
    HUB_SPEAKER=false
    VOICEPRINT_TOKEN=""
    VOICEPRINT_PORT=""
    if matrix_hub_speaker_enabled; then
        VOICEPRINT_TOKEN=$(${KC} -n voiceprint get secret voiceprint-token -o jsonpath='{.data.token}' 2>/dev/null | base64 -d 2>/dev/null || true)
        if [ -z "${VOICEPRINT_TOKEN}" ]; then
            echo "WARNING: MATRIX_SPEAKER=${MATRIX_SPEAKER}, but the token of the voiceprint service cannot be read (../voiceprint/setup.sh); nobody is verified." >&2
        elif [ -z "$(matrix_local_secret MATRIX_SPEAKER_KEY)" ]; then
            matrix_fail "There is no MATRIX_SPEAKER_KEY in secrets.env." "It is generated by create-sealed-secret.sh; run ./setup.sh again."
        else
            HUB_SPEAKER=true
            VOICEPRINT_PORT=$(${KC} -n voiceprint get svc voiceprint -o jsonpath='{.spec.ports[0].port}' 2>/dev/null || true)
            [ -n "${VOICEPRINT_PORT}" ] || VOICEPRINT_PORT=38799
            if ! ${KC} -n voiceprint get networkpolicy voiceprint-ingress -o jsonpath='{..kubernetes\.io/metadata\.name}' 2>/dev/null | tr ' ' '\n' | grep -qx "${NAMESPACE}"; then
                echo "WARNING: the voiceprint service does not admit the namespace ${NAMESPACE} (VOICEPRINT_ALLOW_NAMESPACES in ../voiceprint/config.env); run ../voiceprint/setup.sh again." >&2
            fi
        fi
    fi
    HUB_SPEAKER_MOUNT_YAML=""
    HUB_SPEAKER_VOLUME_YAML=""
    if [ "${HUB_SPEAKER}" = "true" ]; then
        HUB_SPEAKER_MOUNT_YAML=$'- name: voiceprint-token\n              mountPath: /secrets/voiceprint-token\n              readOnly: true\n            - name: voiceprint-key\n              mountPath: /secrets/voiceprint-key\n              readOnly: true'
        HUB_SPEAKER_VOLUME_YAML=$'- name: voiceprint-token\n          secret:\n            secretName: voiceprint-token\n            defaultMode: 0440\n        - name: voiceprint-key\n          secret:\n            secretName: voiceprint-key\n            defaultMode: 0440'
    fi
    HUB_PORTS_YAML=""
    HUB_AUDIO_MOUNT_YAML=""
    HUB_AUDIO_VOLUME_YAML=""
    if [ -n "${CALLS_ADDRESS}" ] || [ "${HUB_AUDIO}" = "true" ]; then
        HUB_PORTS_YAML="ports:"
        if [ -n "${CALLS_ADDRESS}" ]; then
            HUB_PORTS_YAML+=$'\n            - containerPort: '"${MATRIX_CALLS_PORT}"$'\n              hostPort: '"${MATRIX_CALLS_PORT}"$'\n              protocol: UDP'
        fi
        if [ "${HUB_AUDIO}" = "true" ]; then
            HUB_PORTS_YAML+=$'\n            - containerPort: '"${MATRIX_HUB_AUDIO_PORT}"$'\n              protocol: TCP'
        fi
    fi
    if [ "${HUB_AUDIO}" = "true" ]; then
        HUB_AUDIO_MOUNT_YAML=$'- name: audio\n              mountPath: /etc/gucef-chat-hub-audio\n              readOnly: true'
        HUB_AUDIO_VOLUME_YAML=$'- name: audio\n          secret:\n            secretName: matrix-hub-audio\n            defaultMode: 0440'
    fi
    # the tools of the bots, from MCP servers; their tokens and the authorities they are trusted by reach the hub as
    # files of the Secret matrix-hub-tools
    TOOL_SOURCES_JSON=""
    TOOLS_STATUS=""
    HUB_TOOL_FILES=()
    # CI: the read-only CI MCP server of this machine (../ci/mcp), for the accounts of MATRIX_CI_USERS
    if [ -n "${MATRIX_CI_USERS}" ]; then
        CI_READONLY_ENV="/etc/gucef-ci/readonly.env"
        if [ ! -f "${CI_READONLY_ENV}" ]; then
            if [ -f /etc/gucef-ci/ci.json ]; then
                echo "Installing the read-only CI server for the bots (sudo ../ci/mcp/install.sh)"
                sudo bash "${SCRIPT_DIR}/../ci/mcp/install.sh" --role gateway || echo "WARNING: ../ci/mcp/install.sh failed." >&2
            else
                echo "WARNING: MATRIX_CI_USERS is set, but this machine has no CI gateway (../ci/mcp/install.sh --role gateway)." >&2
            fi
        fi
        CI_READONLY_URL=$(matrix_file_setting "${CI_READONLY_ENV}" CI_READONLY_URL)
        CI_READONLY_TOKEN_FILE=$(matrix_file_setting "${CI_READONLY_ENV}" CI_READONLY_TOKEN_FILE)
        CI_READONLY_CA_FILE=$(matrix_file_setting "${CI_READONLY_ENV}" CI_READONLY_CA_FILE)
        if [ -n "${CI_READONLY_URL}" ] && [ -r "${CI_READONLY_TOKEN_FILE}" ] && [ -r "${CI_READONLY_CA_FILE}" ]; then
            TOOL_SOURCES_JSON="{ \"name\": \"ci\", \"url\": $(matrix_json_str "${CI_READONLY_URL}"), \"caFile\": \"/etc/gucef-chat-hub-tools/ci-ca.crt\", \"tokenFile\": \"/etc/gucef-chat-hub-tools/ci.token\", \"tokenFileMode\": \"mounted-secret\", \"users\": $(matrix_json_str "${MATRIX_CI_USERS// /,}"), \"rooms\": ${MATRIX_CI_ROOMS} }"
            HUB_TOOL_FILES+=(--from-file=ci.token="${CI_READONLY_TOKEN_FILE}" --from-file=ci-ca.crt="${CI_READONLY_CA_FILE}")
            TOOLS_STATUS="CI (read only) for ${MATRIX_CI_USERS}"
        else
            echo "WARNING: the bots get no CI tools: ${CI_READONLY_ENV} or the files it names cannot be read by $(id -un)." >&2
            echo "         Run: sudo ${SCRIPT_DIR}/../ci/mcp/install.sh" >&2
        fi
    fi
    # the internet: search and page reading (../websearch), for the accounts of MATRIX_WEB_USERS. The bot asks a web
    # specialist, which is the only one that gets these tools
    if [ -n "${MATRIX_WEB_USERS}" ]; then
        echo "Web search for the bots (../websearch/setup.sh)"
        bash "${SCRIPT_DIR}/../websearch/setup.sh" || echo "WARNING: ../websearch/setup.sh failed." >&2
        ${KC} -n websearch get secret websearch-credentials -o jsonpath='{.data.token}' 2>/dev/null | base64 -d > "${RENDER_DIR}/web.token"
        if [ -s "${RENDER_DIR}/web.token" ] && ${KC} -n websearch get deployment websearch >/dev/null 2>&1; then
            TOOL_SOURCES_JSON="${TOOL_SOURCES_JSON:+${TOOL_SOURCES_JSON}, }{ \"name\": \"web\", \"url\": \"http://websearch.websearch.svc.cluster.local:38794/mcp\", \"allowPlainHttp\": true, \"tokenFile\": \"/etc/gucef-chat-hub-tools/web.token\", \"tokenFileMode\": \"mounted-secret\", \"specialist\": \"web\", \"timeoutSecs\": 45, \"users\": $(matrix_json_str "${MATRIX_WEB_USERS// /,}"), \"rooms\": ${MATRIX_WEB_ROOMS} }"
            HUB_TOOL_FILES+=(--from-file=web.token="${RENDER_DIR}/web.token")
            TOOLS_STATUS="${TOOLS_STATUS:+${TOOLS_STATUS}; }web search for ${MATRIX_WEB_USERS}"
        else
            echo "WARNING: the bots get no web search: the service of ../websearch is not installed." >&2
        fi
    fi
    # the devices of the home (../devicecontrol), for the accounts of MATRIX_DEVICE_USERS. The bot has the tools itself:
    # a specialist would add a model call to every spoken command. device_command changes things, so the hub is told
    # to allow it; after a web lookup it is refused for the rest of that message, and the answers of the conversation
    # that came from the web are not shown to a request with it
    if [ -n "${MATRIX_DEVICE_USERS}" ]; then
        echo "Device tools for the bots (../devicecontrol/setup.sh)"
        bash "${SCRIPT_DIR}/../devicecontrol/setup.sh" || echo "WARNING: ../devicecontrol/setup.sh failed." >&2
        ${KC} -n devicecontrol get secret devicecontrol-credentials -o jsonpath='{.data.token}' 2>/dev/null | base64 -d > "${RENDER_DIR}/devices.token"
        if [ -s "${RENDER_DIR}/devices.token" ] && ${KC} -n devicecontrol get deployment devicecontrol >/dev/null 2>&1; then
            TOOL_SOURCES_JSON="${TOOL_SOURCES_JSON:+${TOOL_SOURCES_JSON}, }{ \"name\": \"devices\", \"url\": \"http://devicecontrol.devicecontrol.svc.cluster.local:38795/mcp\", \"allowPlainHttp\": true, \"tokenFile\": \"/etc/gucef-chat-hub-tools/devices.token\", \"tokenFileMode\": \"mounted-secret\", \"allowChanges\": true, \"timeoutSecs\": 45, \"users\": $(matrix_json_str "${MATRIX_DEVICE_USERS// /,}"), \"rooms\": ${MATRIX_DEVICE_ROOMS} }"
            HUB_TOOL_FILES+=(--from-file=devices.token="${RENDER_DIR}/devices.token")
            TOOLS_STATUS="${TOOLS_STATUS:+${TOOLS_STATUS}; }devices for ${MATRIX_DEVICE_USERS}"
        else
            echo "WARNING: the bots get no device tools: the service of ../devicecontrol is not installed." >&2
        fi
    fi
    # pictures (../imagegen), for the accounts of MATRIX_IMAGE_USERS. image_generate changes nothing outside the
    # conversation, so it is read only; the picture comes back with the answer and the hub posts it in the room of the
    # request. Making one takes up to a few minutes, and a PNG of 1024x1024 is a few MiB
    if [ -n "${MATRIX_IMAGE_USERS}" ]; then
        echo "Picture tool for the bots (../imagegen/setup.sh)"
        bash "${SCRIPT_DIR}/../imagegen/setup.sh" || echo "WARNING: ../imagegen/setup.sh failed." >&2
        ${KC} -n imagegen get secret imagegen-credentials -o jsonpath='{.data.token}' 2>/dev/null | base64 -d > "${RENDER_DIR}/images.token"
        if [ -s "${RENDER_DIR}/images.token" ] && ${KC} -n imagegen get deployment imagegen >/dev/null 2>&1; then
            TOOL_SOURCES_JSON="${TOOL_SOURCES_JSON:+${TOOL_SOURCES_JSON}, }{ \"name\": \"images\", \"url\": \"http://imagegen.imagegen.svc.cluster.local:38796/mcp\", \"allowPlainHttp\": true, \"tokenFile\": \"/etc/gucef-chat-hub-tools/images.token\", \"tokenFileMode\": \"mounted-secret\", \"timeoutSecs\": 300, \"maxResponseMiB\": 24, \"background\": true, \"users\": $(matrix_json_str "${MATRIX_IMAGE_USERS// /,}"), \"rooms\": ${MATRIX_IMAGE_ROOMS} }"
            HUB_TOOL_FILES+=(--from-file=images.token="${RENDER_DIR}/images.token")
            TOOLS_STATUS="${TOOLS_STATUS:+${TOOLS_STATUS}; }pictures for ${MATRIX_IMAGE_USERS}"
        else
            echo "WARNING: the bots get no picture tool: the service of ../imagegen is not installed." >&2
        fi
    fi
    # the asset store (../assettools), for the accounts of MATRIX_ASSET_USERS: read only, through the asset specialist
    # (asset_lookup), which alone gets the four tools. The titles and descriptions of packs are written by their sellers,
    # so the results count as content from outside (no device command or task after them); the contact sheets it renders
    # are of the owner's own assets and are posted after the answer
    if [ -n "${MATRIX_ASSET_USERS}" ]; then
        echo "Asset tools for the bots (../assettools/setup.sh)"
        bash "${SCRIPT_DIR}/../assettools/setup.sh" || echo "WARNING: ../assettools/setup.sh failed." >&2
        ${KC} -n assettools get secret assettools-credentials -o jsonpath='{.data.token}' 2>/dev/null | base64 -d > "${RENDER_DIR}/assets.token"
        if [ -s "${RENDER_DIR}/assets.token" ] && ${KC} -n assettools get deployment assettools >/dev/null 2>&1; then
            TOOL_SOURCES_JSON="${TOOL_SOURCES_JSON:+${TOOL_SOURCES_JSON}, }{ \"name\": \"assets\", \"url\": \"http://assettools.assettools.svc.cluster.local:38798/mcp\", \"allowPlainHttp\": true, \"tokenFile\": \"/etc/gucef-chat-hub-tools/assets.token\", \"tokenFileMode\": \"mounted-secret\", \"specialist\": \"assets\", \"tools\": \"store_search,store_asset,store_pack,render_sheet\", \"timeoutSecs\": 120, \"maxResponseMiB\": 16, \"users\": $(matrix_json_str "${MATRIX_ASSET_USERS// /,}"), \"rooms\": ${MATRIX_ASSET_ROOMS} }"
            HUB_TOOL_FILES+=(--from-file=assets.token="${RENDER_DIR}/assets.token")
            TOOLS_STATUS="${TOOLS_STATUS:+${TOOLS_STATUS}; }assets (read only) for ${MATRIX_ASSET_USERS}"
        else
            echo "WARNING: the bots get no asset tools: the service of ../assettools is not installed." >&2
        fi
    fi
    # further tool sources from MATRIX_EXTRA_TOOL_SOURCES: the address and the token of each come from a Secret of the
    # serving side and reach the hub as files of matrix-hub-tools, so the configuration holds neither
    MATRIX_EXTRA_TOOL_BOTS=""
    if [ -n "${MATRIX_EXTRA_TOOL_SOURCES}" ]; then
        EXTRA_DIR="${RENDER_DIR}/extra"
        rm -rf "${EXTRA_DIR}"
        ( umask 077; mkdir -p "${EXTRA_DIR}" )
        if EXTRA_STATUS=$(MATRIX_EXTRA_TOOL_SOURCES="${MATRIX_EXTRA_TOOL_SOURCES}" python3 -I "${SCRIPT_DIR}/extra_tool_sources.py" "${EXTRA_DIR}" ${KC}); then
            [ -z "${EXTRA_STATUS}" ] || echo "${EXTRA_STATUS}"
            EXTRA_FRAGMENT=$(cat "${EXTRA_DIR}/sources.fragment")
            if [ -n "${EXTRA_FRAGMENT}" ]; then
                TOOL_SOURCES_JSON="${TOOL_SOURCES_JSON:+${TOOL_SOURCES_JSON}, }${EXTRA_FRAGMENT}"
                for EXTRA_FILE in "${EXTRA_DIR}"/*.token "${EXTRA_DIR}"/*.url "${EXTRA_DIR}"/*.ca.crt; do
                    [ -f "${EXTRA_FILE}" ] && HUB_TOOL_FILES+=(--from-file="$(basename "${EXTRA_FILE}")=${EXTRA_FILE}")
                done
                MATRIX_EXTRA_TOOL_BOTS=$(cat "${EXTRA_DIR}/bots.txt")
                TOOLS_STATUS="${TOOLS_STATUS:+${TOOLS_STATUS}; }extra tool sources (MATRIX_EXTRA_TOOL_SOURCES)"
            fi
        else
            matrix_fail "MATRIX_EXTRA_TOOL_SOURCES could not be used." "See the message above; the format is in config.env.example."
        fi
    fi
    # background tasks: run_agent_task of the LLM gateway (../llm/mcp) with the profile chat-tasks, which names only
    # sources (copies of repositories of the gateway machine, MCP_TASK_SOURCES there) and no tools. The profile is
    # declared here; the gateway provisions its caller token into the Secret gucef-mcp-profile-chat-tasks of this
    # namespace, from which the hub gets the token, the authority and the address of the gateway
    TASKS_JSON=""
    if [ -n "${MATRIX_TASK_USERS}" ] && [ -z "${MATRIX_TASK_SOURCES}" ]; then
        echo "WARNING: MATRIX_TASK_USERS is set, but MATRIX_TASK_SOURCES names no sources: the bots start no tasks." >&2
    elif [ -n "${MATRIX_TASK_USERS}" ]; then
        TASK_PROFILE_JSON="{ \"name\": \"chat-tasks\", \"sources\": [ $(printf '"%s", ' ${MATRIX_TASK_SOURCES} | sed 's/, $//') ], \"timeLimitSeconds\": ${MATRIX_TASK_TIME_LIMIT}, \"maxTurns\": ${MATRIX_TASK_MAX_TURNS} }"
        ${KC} -n ${NAMESPACE} create configmap chat-tasks-profile --from-literal=profile.json="${TASK_PROFILE_JSON}" --dry-run=client -o yaml \
            | ${KC} label --local -f - gucef.org/mcp-profile=true -o yaml > "${RENDER_DIR}/task-profile.yaml"
        ${KC} apply -f "${RENDER_DIR}/task-profile.yaml" >/dev/null
        ( umask 077
          ${KC} -n ${NAMESPACE} get secret gucef-mcp-profile-chat-tasks -o jsonpath='{.data.caller-token}' 2>/dev/null | base64 -d > "${RENDER_DIR}/task.token"
          ${KC} -n ${NAMESPACE} get secret gucef-mcp-profile-chat-tasks -o jsonpath='{.data.ca\.crt}' 2>/dev/null | base64 -d > "${RENDER_DIR}/task-ca.crt" )
        TASK_URL="$(${KC} -n ${NAMESPACE} get secret gucef-mcp-profile-chat-tasks -o jsonpath='{.data.mcp-urls}' 2>/dev/null | base64 -d | awk 'NF >= 2 { print $2; exit }')"
        if [ -s "${RENDER_DIR}/task.token" ] && [ -s "${RENDER_DIR}/task-ca.crt" ] && [[ "${TASK_URL}" =~ ^https://[A-Za-z0-9.:\[\]-]+/mcp$ ]]; then
            HUB_TOOL_FILES+=(--from-file=task.token="${RENDER_DIR}/task.token" --from-file=task-ca.crt="${RENDER_DIR}/task-ca.crt")
            TASKS_JSON="{ \"url\": $(matrix_json_str "${TASK_URL}"), \"caFile\": \"/etc/gucef-chat-hub-tools/task-ca.crt\", \"tokenFileMode\": \"mounted-secret\", \"users\": $(matrix_json_str "${MATRIX_TASK_USERS// /,}"), \"maxPerPerson\": 1, \"stateDir\": \"/var/lib/gucef-chat-hub/tasks\", \"kinds\": [ { \"name\": \"code\", \"use\": \"look into code, explain it, find a bug or make a change; the agent gets copies of the repositories ${MATRIX_TASK_SOURCES}\", \"profile\": \"chat-tasks\", \"tokenFile\": \"/etc/gucef-chat-hub-tools/task.token\" } ] }"
            TOOLS_STATUS="${TOOLS_STATUS:+${TOOLS_STATUS}; }background tasks for ${MATRIX_TASK_USERS}"
        else
            echo "WARNING: the bots start no tasks yet: the LLM gateway has not provisioned the profile chat-tasks." >&2
            echo "         It needs ../llm/mcp/install.sh (with MCP_TASK_SOURCES) on the gateway machine and its profile timer;" >&2
            echo "         run this script again once the Secret gucef-mcp-profile-chat-tasks is in namespace ${NAMESPACE}." >&2
        fi
    else
        ${KC} -n ${NAMESPACE} delete configmap chat-tasks-profile --ignore-not-found >/dev/null
    fi
    if [ ${#HUB_TOOL_FILES[@]} -gt 0 ]; then
        ${KC} -n ${NAMESPACE} create secret generic matrix-hub-tools "${HUB_TOOL_FILES[@]}" --dry-run=client -o yaml > "${RENDER_DIR}/hub-tools.yaml"
        ${KC} apply -f "${RENDER_DIR}/hub-tools.yaml" >/dev/null
    else
        ${KC} -n ${NAMESPACE} delete secret matrix-hub-tools --ignore-not-found >/dev/null
        : > "${RENDER_DIR}/hub-tools.yaml"
    fi

    # the configuration; the secrets are environment variables from the Secret matrix-hub-secrets
    {
        echo "{"
        echo "  \"backend\": \"matrix\","
        echo "  \"matrix\": { \"homeserverUrl\": \"http://synapse.${NAMESPACE}.svc.cluster.local:8008\", \"serverName\": $(matrix_json_str "${MATRIX_SERVER_NAME}"), \"syncTimeoutSecs\": 10 },"
        if [ -n "${STT_URL}" ]; then
            echo "  \"stt\": { \"baseUrl\": $(matrix_json_str "${STT_URL}"), \"model\": $(matrix_json_str "${STT_MODEL}"), \"language\": $(matrix_json_str "${STT_LANGUAGE}"), \"echoTranscript\": true },"
        fi
        if [ -n "${TTS_ENGINES_JSON}" ]; then
            echo "  \"ttsEngines\": [ ${TTS_ENGINES_JSON} ],"
        fi
        if [ -n "${CALLS_ADDRESS}" ]; then
            echo "  \"calls\": { \"enabled\": true, \"udpPort\": ${MATRIX_CALLS_PORT}, \"announcedAddress\": $(matrix_json_str "${CALLS_ADDRESS}") },"
        fi
        if [ "${HUB_AUDIO}" = "true" ]; then
            echo "  \"audioCalls\": { \"enabled\": true, \"port\": ${MATRIX_HUB_AUDIO_PORT}, \"tokenFile\": \"/etc/gucef-chat-hub-audio/token\", \"tokenFileMode\": \"mounted-secret\" },"
        fi
        if [ "${HUB_SPEAKER}" = "true" ]; then
            echo "  \"speaker\": { \"baseUrl\": \"http://voiceprint.voiceprint.svc.cluster.local:${VOICEPRINT_PORT}/v1\", \"tokenFile\": \"/secrets/voiceprint-token/token\", \"tokenFileMode\": \"mounted-secret\", \"storeDir\": \"/var/lib/gucef-chat-hub/voiceprints\", \"keyFile\": \"/secrets/voiceprint-key/key\", \"keyFileMode\": \"mounted-secret\" },"
        fi
        if [ -n "${TOOL_SOURCES_JSON}" ]; then
            echo "  \"toolSources\": [ ${TOOL_SOURCES_JSON} ],"
        fi
        if [ -n "${TASKS_JSON}" ]; then
            echo "  \"tasks\": ${TASKS_JSON},"
        fi
        echo "  \"sessionsDir\": \"/var/lib/gucef-chat-hub/sessions\","
        if [ -n "${WIPE_ADMIN}" ]; then
            echo "  \"wipe\": { \"enabled\": true, \"adminAccount\": $(matrix_json_str "${WIPE_ADMIN}"), \"passwordEnv\": \"MATRIX_WIPE_ADMIN_PASSWORD\", \"confirmSeconds\": 120 },"
        else
            echo "  \"wipe\": { \"enabled\": false, \"adminAccount\": $(matrix_json_str "${MATRIX_WIPE_ADMIN}"), \"confirmSeconds\": 120 },"
        fi
        echo "  \"volatile\": { \"enabled\": ${MATRIX_VOLATILE}, \"idleMinutes\": ${MATRIX_VOLATILE_IDLE_MINUTES} },"
        echo "  \"threads\": 8,"
        echo "  \"bots\": ["
        FIRST=true
        for BOT in ${ACTIVE_BOTS}; do
            ${FIRST} || echo "    ,"
            FIRST=false
            KEY=$(matrix_bot_setting "${BOT}" API_KEY)
            CHANNELS=$(echo $(matrix_bot_setting "${BOT}" CHANNELS) | tr ' ' ',')
            echo "    { \"nick\": $(matrix_json_str "${BOT}"), \"passwordEnv\": $(matrix_json_str "MATRIX_BOT_PASSWORD_${BOT}"),"
            echo "      \"displayName\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" DISPLAY_NAME)"),"
            echo "      \"room\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" ROOM)"), \"channels\": $(matrix_json_str "${CHANNELS}"),"
            echo "      \"vendor\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" VENDOR)"), \"baseUrl\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" BASE_URL)"),"
            echo "      \"model\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" MODEL)"), \"apiKeyEnv\": $(matrix_json_str "${KEY}"),"
            echo "      \"effort\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" EFFORT)"),"
            echo "      \"maxTokens\": $(matrix_bot_setting "${BOT}" MAX_TOKENS), \"dailyTokens\": $(matrix_bot_setting "${BOT}" DAILY_TOKENS),"
            echo "      \"hearVoice\": $(matrix_bot_setting "${BOT}" HEAR_VOICE),"
            VOICE=$(matrix_bot_setting "${BOT}" VOICE)
            if [ -n "${TTS_ENGINES_JSON}" ] && [ -n "${VOICE}" ]; then
                echo "      \"voice\": { \"speak\": true, \"voice\": $(matrix_json_str "${VOICE}"), \"languages\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" VOICE_LANGUAGES)"),"
                echo "                 \"engine\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" VOICE_ENGINE)"), \"switchable\": $(matrix_bot_setting "${BOT}" SWITCH_VOICE),"
                echo "                 \"english\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" VOICE_ENGLISH)"), \"callSystemPrompt\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" CALL_PROMPT)") },"
            fi
            if [ -n "${TOOL_SOURCES_JSON}" ]; then
                echo "      \"tools\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" TOOLS)"),"
            fi
            if [ -n "${TASKS_JSON}" ] && [[ " ${MATRIX_TASK_BOTS//,/ } " == *" ${BOT} "* ]]; then
                echo "      \"tasks\": true,"
            fi
            echo "      \"systemPrompt\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" SYSTEM_PROMPT)") }"
        done
        # the picture bot: what people write to it is the prompt of the picture tool, it has no model
        if [ -n "${IMAGE_BOT}" ] && [[ "${TOOL_SOURCES_JSON}" == *'"name": "images"'* ]]; then
            ${FIRST} || echo "    ,"
            FIRST=false
            CHANNELS=$(echo $(matrix_bot_setting "${IMAGE_BOT}" CHANNELS) | tr ' ' ',')
            echo "    { \"nick\": $(matrix_json_str "${IMAGE_BOT}"), \"passwordEnv\": $(matrix_json_str "MATRIX_BOT_PASSWORD_${IMAGE_BOT}"), \"kind\": \"image\","
            echo "      \"displayName\": $(matrix_json_str "${MATRIX_IMAGEBOT}"), \"tools\": \"images\","
            echo "      \"room\": $(matrix_json_str "$(matrix_bot_setting "${IMAGE_BOT}" ROOM)"), \"channels\": $(matrix_json_str "${CHANNELS}") }"
        elif [ -n "${IMAGE_BOT}" ]; then
            echo "WARNING: the picture bot ${MATRIX_IMAGEBOT} is left out: the picture tool is not available." >&2
        fi
        echo "  ]"
        echo "}"
    } > "${RENDER_DIR}/hub.json"
    if command -v python3 >/dev/null 2>&1 && ! python3 -I -c 'import json,sys; json.load(open(sys.argv[1]))' "${RENDER_DIR}/hub.json" 2>/dev/null; then
        matrix_fail "The hub configuration is not valid JSON." "Check the MATRIX_BOT_* settings in config.env."
    fi

    if [ "${HUB_SPEAKER}" != "true" ] && [[ "${TOOL_SOURCES_JSON}" == *'"needsVoice": true'* ]]; then
        echo "WARNING: a tool source has needsVoice, but speaker verification is off (MATRIX_SPEAKER, ../voiceprint/setup.sh): it is never offered." >&2
    fi
    HUB_SECRET_ARGS=()
    for BOT in ${ACTIVE_BOTS}; do
        HUB_SECRET_ARGS+=(--from-literal="MATRIX_BOT_PASSWORD_${BOT}=$(matrix_local_secret "MATRIX_BOT_PASSWORD_${BOT}")")
        KEY=$(matrix_bot_setting "${BOT}" API_KEY)
        [ -n "${KEY}" ] && HUB_SECRET_ARGS+=(--from-literal="${KEY}=$(matrix_local_secret "${KEY}")")
    done
    [ -z "${IMAGE_BOT}" ] || HUB_SECRET_ARGS+=(--from-literal="MATRIX_BOT_PASSWORD_${IMAGE_BOT}=$(matrix_local_secret "MATRIX_BOT_PASSWORD_${IMAGE_BOT}")")
    [ -z "${WIPE_ADMIN}" ] || HUB_SECRET_ARGS+=(--from-literal="MATRIX_WIPE_ADMIN_PASSWORD=$(matrix_local_secret MATRIX_WIPE_ADMIN_PASSWORD)")
    # the key of the speech engine, unless a bot brought it along already
    if [[ "${TTS_ENGINES_JSON}" == *'"name": "openai"'* ]] && [[ " ${HUB_SECRET_ARGS[*]} " != *"MATRIX_OPENAI_API_KEY="* ]]; then
        HUB_SECRET_ARGS+=(--from-literal="MATRIX_OPENAI_API_KEY=$(matrix_local_secret MATRIX_OPENAI_API_KEY)")
    fi
    ${KC} -n ${NAMESPACE} create secret generic matrix-hub-secrets "${HUB_SECRET_ARGS[@]}" --dry-run=client -o yaml > "${RENDER_DIR}/hub-secret.yaml"
    ${KC} apply -f "${RENDER_DIR}/hub-secret.yaml" >/dev/null
    if [ "${HUB_AUDIO}" = "true" ]; then
        ${KC} -n ${NAMESPACE} create secret generic matrix-hub-audio --from-literal=token="$(matrix_local_secret MATRIX_HUB_AUDIO_TOKEN)" --dry-run=client -o yaml > "${RENDER_DIR}/hub-audio-secret.yaml"
        ${KC} apply -f "${RENDER_DIR}/hub-audio-secret.yaml" >/dev/null
        matrix_render "${SCRIPT_DIR}/hub/audio.yaml.tmpl" MATRIX_HUB_AUDIO_PORT MATRIX_CALLS_PORT > "${RENDER_DIR}/hub-audio.yaml"
        ${KC} apply -f "${RENDER_DIR}/hub-audio.yaml" >/dev/null
    else
        ${KC} -n ${NAMESPACE} delete service chat-hub-audio --ignore-not-found >/dev/null
        ${KC} -n ${NAMESPACE} delete networkpolicy chat-hub --ignore-not-found >/dev/null
        ${KC} -n ${NAMESPACE} delete secret matrix-hub-audio --ignore-not-found >/dev/null
        : > "${RENDER_DIR}/hub-audio-secret.yaml"
    fi
    if [ "${HUB_SPEAKER}" = "true" ]; then
        { ${KC} -n ${NAMESPACE} create secret generic voiceprint-token --from-literal=token="${VOICEPRINT_TOKEN}" --dry-run=client -o yaml
          echo "---"
          ${KC} -n ${NAMESPACE} create secret generic voiceprint-key --from-literal=key="$(matrix_local_secret MATRIX_SPEAKER_KEY)" --dry-run=client -o yaml
        } > "${RENDER_DIR}/hub-speaker-secret.yaml"
        ${KC} apply -f "${RENDER_DIR}/hub-speaker-secret.yaml" >/dev/null
    else
        # the key stays in secrets.env and the voiceprints on the state volume: only the copies in the cluster go
        ${KC} -n ${NAMESPACE} delete secret voiceprint-token voiceprint-key --ignore-not-found >/dev/null
        : > "${RENDER_DIR}/hub-speaker-secret.yaml"
    fi
    ${KC} -n ${NAMESPACE} create configmap matrix-hub-config --from-file=hub.json="${RENDER_DIR}/hub.json" --dry-run=client -o yaml | ${KC} apply -f - >/dev/null
    CHAT_HUB_CONFIG_HASH=$(cat "${RENDER_DIR}/hub.json" "${RENDER_DIR}/hub-secret.yaml" "${RENDER_DIR}/hub-tools.yaml" "${RENDER_DIR}/hub-audio-secret.yaml" "${RENDER_DIR}/hub-speaker-secret.yaml" | sha256sum | cut -c1-16)
    MATRIX_HUB_NODE="${MATRIX_NODE}"

    # A hub that the CI deployed (an image of the registry, by digest) keeps its image: nothing is built or imported
    CURRENT_HUB_IMAGE=$(${KC} -n ${NAMESPACE} get deployment chat-hub -o jsonpath='{.spec.template.spec.containers[0].image}' 2>/dev/null || true)
    if [[ "${CURRENT_HUB_IMAGE}" == */*@sha256:* ]]; then
        MATRIX_HUB_IMAGE="${CURRENT_HUB_IMAGE}"
        MATRIX_HUB_PULL_POLICY=IfNotPresent
        matrix_render "${SCRIPT_DIR}/hub/deployment.yaml.tmpl" MATRIX_HUB_IMAGE MATRIX_HUB_PULL_POLICY CHAT_HUB_CONFIG_HASH MATRIX_HUB_NODE HUB_PORTS_YAML HUB_AUDIO_MOUNT_YAML HUB_AUDIO_VOLUME_YAML HUB_SPEAKER_MOUNT_YAML HUB_SPEAKER_VOLUME_YAML MATRIX_STORAGE_CLASS | ${KC} apply -f -
        ${KC} -n ${NAMESPACE} rollout status deployment/chat-hub --timeout=2m || {
            echo "ERROR: the hub did not start. Check: ${KC} -n ${NAMESPACE} logs deploy/chat-hub"
            PROVISION_FAIL=1
        }
        HUB_STATUS="running (${MATRIX_HUB_IMAGE}, from the registry)"
    else
        # The image is made on this machine and imported into its containerd, so the hub runs here. It is the image of the
        # IRC hub (../irc/hub): one program, whatever chat server it serves.
        THIS_NODE=$(hostname | tr '[:upper:]' '[:lower:]')
        if [ "${THIS_NODE}" != "${MATRIX_HUB_NODE,,}" ]; then
            echo "ERROR: the hub runs on ${MATRIX_HUB_NODE} and its image is made there; run ./setup.sh on ${MATRIX_HUB_NODE}."
            PROVISION_FAIL=1
            HUB_STATUS="not installed: run ./setup.sh on ${MATRIX_HUB_NODE}"
        else
            MATRIX_HUB_IMAGE=$(bash "${SCRIPT_DIR}/../irc/hub/build-image.sh" | tail -n 1)
            if [[ ! "${MATRIX_HUB_IMAGE}" =~ (^|/)gucef-irc-hub(-[a-z0-9-]+)?:[^[:space:]]+$ ]]; then
                echo "ERROR: the image of the hub could not be made."
                PROVISION_FAIL=1
                HUB_STATUS="not installed: the image could not be made"
            else
                MATRIX_HUB_PULL_POLICY=$(image_pull_policy "${MATRIX_HUB_IMAGE}")
                matrix_render "${SCRIPT_DIR}/hub/deployment.yaml.tmpl" MATRIX_HUB_IMAGE MATRIX_HUB_PULL_POLICY CHAT_HUB_CONFIG_HASH MATRIX_HUB_NODE HUB_PORTS_YAML HUB_AUDIO_MOUNT_YAML HUB_AUDIO_VOLUME_YAML HUB_SPEAKER_MOUNT_YAML HUB_SPEAKER_VOLUME_YAML MATRIX_STORAGE_CLASS | ${KC} apply -f -
                if ! ${KC} -n ${NAMESPACE} rollout status deployment/chat-hub --timeout=2m; then
                    # an image that was imported before may be gone (k3s reinstalled): import it again
                    if ${KC} -n ${NAMESPACE} get pods -l app=chat-hub -o jsonpath='{.items[*].status.containerStatuses[*].state.waiting.reason}' | grep -q ErrImageNeverPull; then
                        bash "${SCRIPT_DIR}/../irc/hub/build-image.sh" --force-import >/dev/null
                        ${KC} -n ${NAMESPACE} delete pod -l app=chat-hub --wait=false >/dev/null
                    fi
                    ${KC} -n ${NAMESPACE} rollout status deployment/chat-hub --timeout=2m || {
                        echo "ERROR: the hub did not start. Check: ${KC} -n ${NAMESPACE} logs deploy/chat-hub"
                        PROVISION_FAIL=1
                    }
                fi
                HUB_STATUS="running (${MATRIX_HUB_IMAGE})"
            fi
        fi
    fi
    if [ -n "${STT_URL}" ]; then
        HUB_STATUS="${HUB_STATUS}; voice messages: ${STT_MODEL}"
        [ "${HUB_SPEAKER}" != "true" ] || HUB_STATUS="${HUB_STATUS}; speaker verification: on (enrol: see README.md)"
        [ "${HUB_AUDIO}" != "true" ] || HUB_STATUS="${HUB_STATUS}; audio socket: chat-hub-audio.${NAMESPACE}.svc.cluster.local:${MATRIX_HUB_AUDIO_PORT}"
        [ -z "${CALLS_ADDRESS}" ] || HUB_STATUS="${HUB_STATUS}; calls: UDP ${MATRIX_CALLS_PORT} on ${CALLS_ADDRESS}"
        [ -z "${CALLS_ADDRESS}" ] || [ -n "${TTS_ENGINES_JSON}" ] || HUB_STATUS="${HUB_STATUS} (the bots answer calls in text: no speech synthesis, ../tts/setup.sh)"
    else
        HUB_STATUS="${HUB_STATUS}; voice messages are not understood (no speech to text service: ../stt/setup.sh)"
    fi
else
    ${KC} -n ${NAMESPACE} delete deployment chat-hub --ignore-not-found >/dev/null
    ${KC} -n ${NAMESPACE} delete configmap matrix-hub-config --ignore-not-found >/dev/null
    ${KC} -n ${NAMESPACE} delete secret matrix-hub-secrets matrix-hub-audio voiceprint-token voiceprint-key --ignore-not-found >/dev/null
    ${KC} -n ${NAMESPACE} delete service chat-hub-audio --ignore-not-found >/dev/null
    ${KC} -n ${NAMESPACE} delete networkpolicy chat-hub --ignore-not-found >/dev/null
    HUB_STATUS="not running: no bots (MATRIX_HUB=${MATRIX_HUB})"
fi

# ---------------------------------------------------------------------------
# Summary
# ---------------------------------------------------------------------------
echo
echo "================================================================"
echo "Matrix server is up."
echo "  Browser:      https://${MATRIX_HOST}/"
echo "  Phone apps:   Element or Element X, homeserver https://${MATRIX_HOST}"
echo "  User names:   the account name, e.g. ${MATRIX_ADMIN_ACCOUNT} (full form @${MATRIX_ADMIN_ACCOUNT}:${MATRIX_SERVER_NAME})"
echo "  Rooms:        $(for R in ${MATRIX_ROOMS}; do echo -n "#${R}:${MATRIX_SERVER_NAME} "; done)(find them in the room directory)"
if [ -z "${MATRIX_TLS_ISSUER}" ]; then
    FP=$(${KC} -n ${NAMESPACE} get secret matrix-tls -o jsonpath='{.data.tls\.crt}' | base64 -d | openssl x509 -noout -fingerprint -sha256 2>/dev/null | cut -d= -f2)
    echo "  Certificate:  self-signed; SHA-256 ${FP}"
    echo "                Browsers ask once to accept it. Phone apps need it installed as trusted, or set MATRIX_TLS_ISSUER."
fi
if [ -n "${NEW_LOGINS}" ]; then
    echo "  Logins made or changed in this run:"
    echo -n "${NEW_LOGINS}" | while read -r A P; do echo "    ${A}  ${P}"; done
fi
echo "  Element Call: ${LIVEKIT_STATUS}"
echo "  Bots:         ${HUB_STATUS}"
if [ -n "${ACTIVE_BOTS}" ]; then
    echo "                $(for B in ${ACTIVE_BOTS}; do echo -n "${B} (#$(matrix_bot_setting "${B}" ROOM):${MATRIX_SERVER_NAME}) "; done)"
fi
[ -z "${INACTIVE_BOTS}" ] || echo -n "                not running: ${INACTIVE_BOTS}" | sed '2,$s/^/                              /'
[ -z "${TOOLS_STATUS}" ] || echo "  Bot tools:    ${TOOLS_STATUS}"
[ -z "${IMAGE_BOT}" ] || echo "  Picture bot:  ${MATRIX_IMAGEBOT} (#$(matrix_bot_setting "${IMAGE_BOT}" ROOM):${MATRIX_SERVER_NAME}; addressed by name in the shared rooms)"
echo "  All passwords: ${SCRIPT_DIR}/secrets.env (copy in ~/.config/gucef-k3s/matrix-secrets.env)"
echo "================================================================"
[ "${PROVISION_FAIL}" = "0" ] || matrix_fail "Provisioning had errors, see above. The setup is safe to run again."
