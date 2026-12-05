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

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/lib.sh"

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
${KC} apply -f "${SCRIPT_DIR}/sealed-secret.yaml" -n ${NAMESPACE}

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
matrix_render "${SCRIPT_DIR}/synapse/homeserver.yaml.tmpl" MATRIX_SERVER_NAME MATRIX_HOST MATRIX_DB_PASSWORD_YAML MATRIX_PG_HOST \
    MATRIX_MAX_UPLOAD MATRIX_DEFAULT_ENCRYPTION MATRIX_REGISTRATION_SECRET_YAML MATRIX_MACAROON_SECRET_YAML MATRIX_FORM_SECRET_YAML MATRIX_FEDERATION_CONFIG > "${RENDER_DIR}/homeserver.yaml"
cp "${SCRIPT_DIR}/synapse/log.config" "${RENDER_DIR}/log.config"
${KC} -n ${NAMESPACE} create secret generic synapse-config \
    --from-file=homeserver.yaml="${RENDER_DIR}/homeserver.yaml" \
    --from-file=log.config="${RENDER_DIR}/log.config" \
    --dry-run=client -o yaml | ${KC} apply -f -
CONFIG_SUM=$(cat "${RENDER_DIR}/homeserver.yaml" | sha256sum | cut -c1-16)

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
# The login of a person is listed in the summary; with "quiet" as the fifth argument it is not (bots).
ensure_account()
{
    local acct="$1" pass="$2" mode="$3" admin="$4" quiet="$5" mxid out code
    mxid="@${acct}:${MATRIX_SERVER_NAME}"
    out=$(matrix_admin GET "/_synapse/admin/v2/users/$(matrix_urlenc "${mxid}")")
    code=$(echo "${out}" | tail -n 1)
    if [ "${code}" = "200" ] && [ "${mode}" != "reset" ]; then
        return
    fi
    out=$(matrix_admin PUT "/_synapse/admin/v2/users/$(matrix_urlenc "${mxid}")" \
        "{\"password\":$(matrix_json_str "${pass}"),\"admin\":${admin},\"displayname\":$(matrix_json_str "${acct}"),\"logout_devices\":false}")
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

# The rooms: MATRIX_ROOMS, the rooms of the bots and the rooms they are in
ALL_ROOMS="${MATRIX_ROOMS}"
for BOT in ${ACTIVE_BOTS}; do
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
for BOT in ${ACTIVE_BOTS}; do
    ensure_account "${BOT}" "$(matrix_local_secret "MATRIX_BOT_PASSWORD_${BOT}")" reset false quiet >/dev/null
    matrix_admin POST "/_synapse/admin/v1/users/$(matrix_urlenc "@${BOT}:${MATRIX_SERVER_NAME}")/override_ratelimit" \
        '{"messages_per_second":0,"burst_count":0}' >/dev/null
done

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
curl -s -m 10 -X POST "${API}/_matrix/client/v3/logout" -H "Authorization: Bearer ${TOKEN}" >/dev/null

# ---------------------------------------------------------------------------
# gucefChatHub: the bots
# ---------------------------------------------------------------------------
HUB_STATUS=""
if [ -n "${ACTIVE_BOTS}" ]; then
    read -r STT_URL STT_MODEL STT_LANGUAGE <<< "$(matrix_stt_settings)"
    TTS_URL="$(matrix_tts_settings)"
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
    HUB_PORTS_YAML=""
    if [ -n "${CALLS_ADDRESS}" ]; then
        HUB_PORTS_YAML=$'ports:\n            - containerPort: '"${MATRIX_CALLS_PORT}"$'\n              hostPort: '"${MATRIX_CALLS_PORT}"$'\n              protocol: UDP'
    fi
    # the configuration; the secrets are environment variables from the Secret matrix-hub-secrets
    {
        echo "{"
        echo "  \"backend\": \"matrix\","
        echo "  \"matrix\": { \"homeserverUrl\": \"http://synapse.${NAMESPACE}.svc.cluster.local:8008\", \"serverName\": $(matrix_json_str "${MATRIX_SERVER_NAME}"), \"syncTimeoutSecs\": 10 },"
        if [ -n "${STT_URL}" ]; then
            echo "  \"stt\": { \"baseUrl\": $(matrix_json_str "${STT_URL}"), \"model\": $(matrix_json_str "${STT_MODEL}"), \"language\": $(matrix_json_str "${STT_LANGUAGE}"), \"echoTranscript\": true },"
        fi
        if [ -n "${TTS_URL}" ]; then
            echo "  \"tts\": { \"backend\": \"zonos\", \"baseUrl\": $(matrix_json_str "${TTS_URL}"), \"timeoutSecs\": 60 },"
        fi
        if [ -n "${CALLS_ADDRESS}" ]; then
            echo "  \"calls\": { \"enabled\": true, \"udpPort\": ${MATRIX_CALLS_PORT}, \"announcedAddress\": $(matrix_json_str "${CALLS_ADDRESS}") },"
        fi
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
            if [ -n "${TTS_URL}" ] && [ -n "${VOICE}" ]; then
                echo "      \"voice\": { \"speak\": true, \"voice\": $(matrix_json_str "${VOICE}"), \"languages\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" VOICE_LANGUAGES)"),"
                echo "                 \"english\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" VOICE_ENGLISH)"), \"callSystemPrompt\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" CALL_PROMPT)") },"
            fi
            echo "      \"systemPrompt\": $(matrix_json_str "$(matrix_bot_setting "${BOT}" SYSTEM_PROMPT)") }"
        done
        echo "  ]"
        echo "}"
    } > "${RENDER_DIR}/hub.json"
    if command -v python3 >/dev/null 2>&1 && ! python3 -I -c 'import json,sys; json.load(open(sys.argv[1]))' "${RENDER_DIR}/hub.json" 2>/dev/null; then
        matrix_fail "The hub configuration is not valid JSON." "Check the MATRIX_BOT_* settings in config.env."
    fi

    HUB_SECRET_ARGS=()
    for BOT in ${ACTIVE_BOTS}; do
        HUB_SECRET_ARGS+=(--from-literal="MATRIX_BOT_PASSWORD_${BOT}=$(matrix_local_secret "MATRIX_BOT_PASSWORD_${BOT}")")
        KEY=$(matrix_bot_setting "${BOT}" API_KEY)
        [ -n "${KEY}" ] && HUB_SECRET_ARGS+=(--from-literal="${KEY}=$(matrix_local_secret "${KEY}")")
    done
    ${KC} -n ${NAMESPACE} create secret generic matrix-hub-secrets "${HUB_SECRET_ARGS[@]}" --dry-run=client -o yaml > "${RENDER_DIR}/hub-secret.yaml"
    ${KC} apply -f "${RENDER_DIR}/hub-secret.yaml" >/dev/null
    ${KC} -n ${NAMESPACE} create configmap matrix-hub-config --from-file=hub.json="${RENDER_DIR}/hub.json" --dry-run=client -o yaml | ${KC} apply -f - >/dev/null
    CHAT_HUB_CONFIG_HASH=$(cat "${RENDER_DIR}/hub.json" "${RENDER_DIR}/hub-secret.yaml" | sha256sum | cut -c1-16)
    MATRIX_HUB_NODE="${MATRIX_NODE}"

    # A hub that the CI deployed (an image of the registry, by digest) keeps its image: nothing is built or imported
    CURRENT_HUB_IMAGE=$(${KC} -n ${NAMESPACE} get deployment chat-hub -o jsonpath='{.spec.template.spec.containers[0].image}' 2>/dev/null || true)
    if [[ "${CURRENT_HUB_IMAGE}" == */*@sha256:* ]]; then
        MATRIX_HUB_IMAGE="${CURRENT_HUB_IMAGE}"
        MATRIX_HUB_PULL_POLICY=IfNotPresent
        matrix_render "${SCRIPT_DIR}/hub/deployment.yaml.tmpl" MATRIX_HUB_IMAGE MATRIX_HUB_PULL_POLICY CHAT_HUB_CONFIG_HASH MATRIX_HUB_NODE HUB_PORTS_YAML | ${KC} apply -f -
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
            if [[ "${MATRIX_HUB_IMAGE}" != gucef-irc-hub:* ]]; then
                echo "ERROR: the image of the hub could not be made."
                PROVISION_FAIL=1
                HUB_STATUS="not installed: the image could not be made"
            else
                MATRIX_HUB_PULL_POLICY=Never
                matrix_render "${SCRIPT_DIR}/hub/deployment.yaml.tmpl" MATRIX_HUB_IMAGE MATRIX_HUB_PULL_POLICY CHAT_HUB_CONFIG_HASH MATRIX_HUB_NODE HUB_PORTS_YAML | ${KC} apply -f -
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
        [ -z "${CALLS_ADDRESS}" ] || HUB_STATUS="${HUB_STATUS}; calls: UDP ${MATRIX_CALLS_PORT} on ${CALLS_ADDRESS} (open it in the firewall of the node)"
        [ -z "${CALLS_ADDRESS}" ] || [ -n "${TTS_URL}" ] || HUB_STATUS="${HUB_STATUS} (the bots answer calls in text: no speech synthesis, ../tts/setup.sh)"
    else
        HUB_STATUS="${HUB_STATUS}; voice messages are not understood (no speech to text service: ../stt/setup.sh)"
    fi
else
    ${KC} -n ${NAMESPACE} delete deployment chat-hub --ignore-not-found >/dev/null
    ${KC} -n ${NAMESPACE} delete configmap matrix-hub-config --ignore-not-found >/dev/null
    ${KC} -n ${NAMESPACE} delete secret matrix-hub-secrets --ignore-not-found >/dev/null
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
echo "  Bots:         ${HUB_STATUS}"
if [ -n "${ACTIVE_BOTS}" ]; then
    echo "                $(for B in ${ACTIVE_BOTS}; do echo -n "${B} (#$(matrix_bot_setting "${B}" ROOM):${MATRIX_SERVER_NAME}) "; done)"
fi
[ -z "${INACTIVE_BOTS}" ] || echo -n "                not running: ${INACTIVE_BOTS}" | sed '2,$s/^/                              /'
echo "  All passwords: ${SCRIPT_DIR}/secrets.env (copy in ~/.config/gucef-k3s/matrix-secrets.env)"
echo "================================================================"
[ "${PROVISION_FAIL}" = "0" ] || matrix_fail "Provisioning had errors, see above. The setup is safe to run again."
