#!/bin/bash
# Helper functions shared by the Matrix scripts. Sourced, not executed.
# Expects SCRIPT_DIR to be set by the caller.

KUBECONFIG_PATH="/etc/rancher/k3s/k3s.yaml"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="matrix"
PG_NAMESPACE="postgresql"
MATRIX_SYNAPSE_IMAGE_DEFAULT="matrixdotorg/synapse:v1.166.0"
MATRIX_ELEMENT_IMAGE_DEFAULT="vectorim/element-web:v1.12.36"
source "$(dirname "${BASH_SOURCE[0]}")/../chathub/bot-defaults.sh"

matrix_fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

# Defaults, then config.env, then validation.
matrix_load_config()
{
    MATRIX_HOST=""
    MATRIX_SERVER_NAME=""
    MATRIX_BRAND="Home Chat"
    MATRIX_ADMIN_ACCOUNT=""
    MATRIX_ACCOUNTS=""
    MATRIX_ROOMS="family"
    MATRIX_FEDERATION="false"
    MATRIX_TLS_ISSUER=""
    MATRIX_PVC_SIZE="20Gi"
    MATRIX_STORAGE_CLASS=""
    MATRIX_MAX_UPLOAD="100M"
    MATRIX_SYNAPSE_IMAGE="${MATRIX_SYNAPSE_IMAGE_DEFAULT}"
    MATRIX_ELEMENT_IMAGE="${MATRIX_ELEMENT_IMAGE_DEFAULT}"
    MATRIX_DEFAULT_ENCRYPTION="off"
    MATRIX_BOTS="qwen jarvis claude gpt gemini grok"
    MATRIX_BOT_ROOMS=""
    MATRIX_BOT_DAILY_TOKENS="200000"
    MATRIX_HUB="enabled"
    MATRIX_STT="auto"
    MATRIX_STT_MODEL=""
    MATRIX_STT_LANGUAGE=""
    MATRIX_TTS="auto"
    MATRIX_CALLS="auto"
    MATRIX_CALLS_PORT="30510"
    MATRIX_CALLS_ADDRESS=""

    if [ -f "${SCRIPT_DIR}/config.env" ]; then
        set -a
        source <(sed 's/\r//' "${SCRIPT_DIR}/config.env")
        set +a
    fi

    if [ -z "${MATRIX_ADMIN_ACCOUNT}" ]; then
        MATRIX_ADMIN_ACCOUNT=$(echo "${SUDO_USER:-${USER}}" | tr '[:upper:]' '[:lower:]' | tr -c 'a-z0-9_\n' '_')
    fi
    local acct
    for acct in ${MATRIX_ADMIN_ACCOUNT} ${MATRIX_ACCOUNTS}; do
        [[ "${acct}" =~ ^[a-z][a-z0-9_]{0,31}$ ]] \
            || matrix_fail "Invalid account name '${acct}'." "Use lower case letters, digits and underscore, starting with a letter."
        case "${acct}" in
            steward|admin|root|synapse|matrix) matrix_fail "Account name '${acct}' is reserved." ;;
        esac
    done
    local room
    for room in ${MATRIX_ROOMS}; do
        [[ "${room}" =~ ^[a-z0-9][a-z0-9_-]{0,62}$ ]] || matrix_fail "Invalid room '${room}' in MATRIX_ROOMS." "Use lower case letters, digits, dash and underscore."
    done
    case "${MATRIX_FEDERATION}" in
        true|false) ;;
        *) matrix_fail "MATRIX_FEDERATION must be true or false, not '${MATRIX_FEDERATION}'." ;;
    esac
    case "${MATRIX_DEFAULT_ENCRYPTION}" in
        off|invite|all) ;;
        *) matrix_fail "MATRIX_DEFAULT_ENCRYPTION must be off, invite or all, not '${MATRIX_DEFAULT_ENCRYPTION}'." ;;
    esac
    case "${MATRIX_HUB}" in
        enabled|none) ;;
        *) matrix_fail "MATRIX_HUB must be enabled or none, not '${MATRIX_HUB}'." ;;
    esac
    case "${MATRIX_STT}" in
        auto|enabled|none) ;;
        *) matrix_fail "MATRIX_STT must be auto, enabled or none, not '${MATRIX_STT}'." ;;
    esac
    case "${MATRIX_TTS}" in
        auto|enabled|none) ;;
        *) matrix_fail "MATRIX_TTS must be auto, enabled or none, not '${MATRIX_TTS}'." ;;
    esac
    case "${MATRIX_CALLS}" in
        auto|enabled|none) ;;
        *) matrix_fail "MATRIX_CALLS must be auto, enabled or none, not '${MATRIX_CALLS}'." ;;
    esac
    if ! [[ "${MATRIX_CALLS_PORT}" =~ ^[0-9]+$ ]] || [ "${MATRIX_CALLS_PORT}" -lt 30000 ] || [ "${MATRIX_CALLS_PORT}" -gt 65535 ]; then
        matrix_fail "MATRIX_CALLS_PORT must be a UDP port from 30000 to 65535, not '${MATRIX_CALLS_PORT}'."
    fi
    # All accounts, administrator first, without duplicates
    MATRIX_ALL_ACCOUNTS=$(echo ${MATRIX_ADMIN_ACCOUNT} ${MATRIX_ACCOUNTS} | tr ' ' '\n' | awk 'NF && !seen[$0]++' | tr '\n' ' ')

    # Bots: the shared rooms they join default to MATRIX_ROOMS
    [ -n "${MATRIX_BOT_ROOMS}" ] || MATRIX_BOT_ROOMS="${MATRIX_ROOMS}"
    local bot
    for bot in ${MATRIX_BOTS}; do
        [[ "${bot}" =~ ^[a-z][a-z0-9_]{0,31}$ ]] || matrix_fail "Invalid bot name '${bot}' in MATRIX_BOTS."
        [[ " ${MATRIX_ALL_ACCOUNTS} " == *" ${bot} "* ]] && matrix_fail "Bot '${bot}' has the name of a person's account."
        case "${bot}" in
            steward|admin|root|synapse|matrix) matrix_fail "Bot name '${bot}' is reserved." ;;
        esac
        [ -n "$(matrix_bot_setting "${bot}" VENDOR)" ] || matrix_fail "Bot '${bot}' has no vendor." "Set MATRIX_BOT_${bot^^}_VENDOR and MATRIX_BOT_${bot^^}_BASE_URL in config.env."
        local room
        room=$(matrix_bot_setting "${bot}" ROOM)
        [ -z "${room}" ] || [[ "${room}" =~ ^[a-z0-9][a-z0-9_-]{0,62}$ ]] || matrix_fail "Invalid room '${room}' of bot ${bot}." "Use lower case letters, digits, dash and underscore."
    done
}

# A setting of a bot: MATRIX_BOT_<BOT>_<KEY> from config.env, else the default for that bot (../chathub/bot-defaults.sh).
# The settings are those of IRC, see there; the room of a bot is the local part of its alias: "claude" is #claude:<server name>.
#   ROOM          its own room (answers everything), default: the name of the bot
#   CHANNELS      the shared rooms (answers when addressed), default MATRIX_BOT_ROOMS
#   SYSTEM_PROMPT, EFFORT, HEAR_VOICE (true by default), VOICE, VOICE_LANGUAGES, VOICE_ENGLISH, CALL_PROMPT
matrix_bot_setting()
{
    local bot="$1" key="$2" var
    var="MATRIX_BOT_${bot^^}_${key}"
    if [ -n "${!var+set}" ]; then
        echo "${!var}"
        return
    fi
    case "${key}" in
        ROOM) echo "${bot}"; return ;;
        CHANNELS) echo "${MATRIX_BOT_ROOMS}"; return ;;
        SYSTEM_PROMPT) echo ""; return ;;
        HEAR_VOICE) echo "true"; return ;;
    esac
    chathub_bot_default "${bot}" "${key}" "${MATRIX_BOT_DAILY_TOKENS}" MATRIX
}

# The speech to text service the hub is given: prints "<base url> <model> <language>", nothing when there is none.
# MATRIX_STT=auto uses the service of ../stt when it is installed, enabled insists on it, none is without.
matrix_stt_settings()
{
    [ "${MATRIX_STT}" != "none" ] || return 0
    if ! ${KC} -n stt get svc speaches >/dev/null 2>&1; then
        [ "${MATRIX_STT}" != "enabled" ] || echo "WARNING: MATRIX_STT=enabled, but the speech to text service is not installed (../stt/setup.sh); the bots do not hear voice messages." >&2
        return 0
    fi
    local model="${MATRIX_STT_MODEL}" language="${MATRIX_STT_LANGUAGE}" stt_model stt_language
    local stt_config="${SCRIPT_DIR}/../stt/config.env"
    if [ -f "${stt_config}" ]; then
        stt_model=$(sed 's/\r//' "${stt_config}" | grep -E '^STT_MODEL=' | tail -n 1 | cut -d= -f2-)
        stt_language=$(sed 's/\r//' "${stt_config}" | grep -E '^STT_LANGUAGE=' | tail -n 1 | cut -d= -f2-)
    fi
    [ -n "${model}" ] || model="${stt_model:-Systran/faster-whisper-small}"
    [ -n "${language}" ] || language="${stt_language}"
    echo "http://speaches.stt.svc.cluster.local:8000/v1 ${model} ${language}"
}

# The speech synthesis service the hub is given: prints its base url, nothing when there is none.
# MATRIX_TTS=auto uses the service of ../tts when it is installed, enabled insists on it, none is without.
matrix_tts_settings()
{
    [ "${MATRIX_TTS}" != "none" ] || return 0
    if ! ${KC} -n tts get svc tts >/dev/null 2>&1; then
        [ "${MATRIX_TTS}" != "enabled" ] || echo "WARNING: MATRIX_TTS=enabled, but the speech synthesis service is not installed (../tts/setup.sh); the bots do not speak." >&2
        return 0
    fi
    echo "http://tts.tts.svc.cluster.local:8000/v1"
}

matrix_find_kubeseal()
{
    if command -v kubeseal >/dev/null 2>&1; then
        command -v kubeseal
    elif [ -x "${HOME}/.local/bin/kubeseal" ]; then
        echo "${HOME}/.local/bin/kubeseal"
    fi
}

# Verifies everything the Matrix server needs from the rest of the k3s setup.
matrix_preflight()
{
    ${KC} get nodes >/dev/null 2>&1 \
        || matrix_fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."
    ${KC} -n kube-system get deployment sealed-secrets >/dev/null 2>&1 \
        || matrix_fail "The Sealed Secrets controller is not installed." "Run ../sealed-secrets/setup.sh first."
    KUBESEAL_BIN=$(matrix_find_kubeseal)
    [ -n "${KUBESEAL_BIN}" ] || matrix_fail "kubeseal is not installed." "Run ../sealed-secrets/setup.sh, it installs the CLI."
    export KUBESEAL_BIN
    ${KC} get crd certificates.cert-manager.io >/dev/null 2>&1 \
        || matrix_fail "cert-manager is not installed." "Run ../cert-manager/setup.sh first."
    ${KC} get ingressclass traefik >/dev/null 2>&1 \
        || matrix_fail "The Traefik ingress controller is not installed." "k3s installs it unless it was started with --disable traefik."
    ${KC} get namespace "${PG_NAMESPACE}" >/dev/null 2>&1 \
        || matrix_fail "PostgreSQL is not installed (namespace ${PG_NAMESPACE} not found)." "Run ../postgresql/setup.sh first."
    PG_POD=$(${KC} -n "${PG_NAMESPACE}" get pod -o jsonpath='{.items[0].metadata.name}' 2>/dev/null)
    [ -n "${PG_POD}" ] || matrix_fail "No PostgreSQL pod found in namespace ${PG_NAMESPACE}." "Run ../postgresql/setup.sh and wait for the pod to start."
    local pg_service
    pg_service=$(${KC} -n "${PG_NAMESPACE}" get svc -o jsonpath='{range .items[?(@.spec.clusterIP!="None")]}{.metadata.name}{"\n"}{end}' 2>/dev/null | head -n 1)
    [ -n "${pg_service}" ] || matrix_fail "No PostgreSQL service found in namespace ${PG_NAMESPACE}."
    MATRIX_PG_HOST="${pg_service}.${PG_NAMESPACE}.svc.cluster.local"
    ${KC} -n "${PG_NAMESPACE}" get secret postgresql-credentials >/dev/null 2>&1 \
        || matrix_fail "Secret postgresql-credentials not found in namespace ${PG_NAMESPACE}." "Run ../postgresql/setup.sh first."
    if [ -n "${MATRIX_TLS_ISSUER}" ]; then
        ${KC} get clusterissuer "${MATRIX_TLS_ISSUER}" >/dev/null 2>&1 \
            || matrix_fail "ClusterIssuer ${MATRIX_TLS_ISSUER} (MATRIX_TLS_ISSUER) does not exist."
    fi
    command -v curl >/dev/null 2>&1 || matrix_fail "curl is not installed." "sudo apt-get install -y curl"
    command -v openssl >/dev/null 2>&1 || matrix_fail "openssl is not installed." "sudo apt-get install -y openssl"
}

# Storage class: MATRIX_STORAGE_CLASS if set, else longhorn-raid when present, else the cluster default.
matrix_detect_storage_class()
{
    if [ -n "${MATRIX_STORAGE_CLASS}" ]; then
        ${KC} get storageclass "${MATRIX_STORAGE_CLASS}" >/dev/null 2>&1 \
            || matrix_fail "Storage class ${MATRIX_STORAGE_CLASS} (MATRIX_STORAGE_CLASS) does not exist."
        return
    fi
    if ${KC} get storageclass longhorn-raid >/dev/null 2>&1; then
        MATRIX_STORAGE_CLASS="longhorn-raid"
        return
    fi
    MATRIX_STORAGE_CLASS=$(${KC} get storageclass -o jsonpath='{range .items[?(@.metadata.annotations.storageclass\.kubernetes\.io/is-default-class=="true")]}{.metadata.name}{"\n"}{end}' | head -n 1)
    [ -n "${MATRIX_STORAGE_CLASS}" ] || matrix_fail "No storage class found." "Set MATRIX_STORAGE_CLASS in config.env."
}

# The name of the server: MATRIX_HOST if set, else matrix.<address of the first non-ephemeral node>.nip.io.
# The server name is permanent: once the server has run, the name it ran with (ConfigMap matrix-identity) wins
# over a different setting, which is refused.
matrix_detect_host()
{
    local node ip stored
    node=$(${KC} get nodes -o jsonpath='{range .items[*]}{.metadata.name}{" "}{.spec.taints[*].key}{"\n"}{end}' 2>/dev/null \
        | awk '$0 !~ /gucef.org\/ephemeral/ {print $1; exit}')
    [ -n "${node}" ] || matrix_fail "No node without the gucef.org/ephemeral taint found."
    MATRIX_NODE="${node}"
    MATRIX_NODE_IP=$(${KC} get node "${node}" -o jsonpath='{.status.addresses[?(@.type=="InternalIP")].address}' 2>/dev/null)
    stored=$(${KC} -n ${NAMESPACE} get configmap matrix-identity -o jsonpath='{.data.server_name}' 2>/dev/null)
    if [ -z "${MATRIX_HOST}" ]; then
        MATRIX_HOST=$(${KC} -n ${NAMESPACE} get configmap matrix-identity -o jsonpath='{.data.host}' 2>/dev/null)
    fi
    if [ -z "${MATRIX_HOST}" ]; then
        [ -n "${MATRIX_NODE_IP}" ] || matrix_fail "Could not detect the address of node ${node}." "Set MATRIX_HOST in config.env."
        MATRIX_HOST="matrix.${MATRIX_NODE_IP}.nip.io"
        MATRIX_HOST_AUTODETECTED=true
    fi
    [ -n "${MATRIX_SERVER_NAME}" ] || MATRIX_SERVER_NAME="${stored:-${MATRIX_HOST}}"
    if [ -n "${stored}" ] && [ "${stored}" != "${MATRIX_SERVER_NAME}" ]; then
        matrix_fail "The server runs as ${stored}, but MATRIX_SERVER_NAME is ${MATRIX_SERVER_NAME}." \
            "The server name is permanent. Set it back, or remove the server with ./uninstall.sh --wipe-data to start over."
    fi
    [[ "${MATRIX_HOST}" =~ ^[A-Za-z0-9.-]+$ ]] || matrix_fail "Invalid MATRIX_HOST '${MATRIX_HOST}'."
    [[ "${MATRIX_SERVER_NAME}" =~ ^[A-Za-z0-9.-]+(:[0-9]+)?$ ]] || matrix_fail "Invalid MATRIX_SERVER_NAME '${MATRIX_SERVER_NAME}'."
}

# Reads one key of the Secret matrix-credentials
matrix_secret()
{
    ${KC} -n ${NAMESPACE} get secret matrix-credentials -o jsonpath="{.data.$1}" 2>/dev/null | base64 -d
}

# Value of KEY in the local secrets.env, empty when absent
matrix_local_secret()
{
    [ -f "${SCRIPT_DIR}/secrets.env" ] || return 0
    sed 's/\r//' "${SCRIPT_DIR}/secrets.env" | grep -E "^$1=" | tail -n 1 | cut -d= -f2-
}

# Account password that is easy to type on a phone: three common words and a number, e.g. "maple-tiger-river-42"
MATRIX_PASSWORD_WORDS=(
    apple acorn anchor arrow badge bakery banana basket beach berry bicycle blanket
    bottle bridge brook bubble button cabin cactus camera candle canoe carpet castle
    cherry circle cloud clover cocoa comet cookie copper cotton crayon daisy desert
    dolphin donkey dragon drum eagle engine falcon feather fern forest fossil fox
    garden giant ginger glacier globe goose grape guitar hammer harbor hazel helmet
    honey island jacket jelly jungle kettle kitten koala ladder lemon lantern lion
    mango maple marble meadow melon mirror monkey moon muffin nest ocean olive orange
    otter owl panda paper parrot peach pebble pencil pepper piano pillow pirate planet
    pocket pony puzzle rabbit rainbow river robin rocket saddle salmon sandal silver
    snail spoon squid star sunset tiger tomato tractor tulip turtle violin wagon
    walnut whale window yogurt zebra zipper
)
matrix_easy_password()
{
    local n=${#MATRIX_PASSWORD_WORDS[@]} words="" i r
    for i in 1 2 3; do
        r=$(od -An -N4 -tu4 /dev/urandom | tr -d ' ')
        words="${words}${MATRIX_PASSWORD_WORDS[$(( r % n ))]}-"
    done
    r=$(od -An -N4 -tu4 /dev/urandom | tr -d ' ')
    echo "${words}$(( 10 + r % 90 ))"
}

# Prints FILE with ${NAME} replaced by the value of variable NAME, for each NAME given.
# Other ${...} text is left as it is.
matrix_render()
{
    local file="$1"; shift
    local content name value
    content=$(cat "${file}")
    shopt -u patsub_replacement 2>/dev/null
    for name in "$@"; do
        value="${!name}"
        content="${content//\$\{${name}\}/${value}}"
    done
    printf '%s\n' "${content}"
}

# A JSON string of the text
matrix_json_str()
{
    local s="$1"
    shopt -u patsub_replacement 2>/dev/null
    s="${s//\\/\\\\}"
    s="${s//\"/\\\"}"
    s="${s//$'\n'/\\n}"
    s="${s//$'\t'/\\t}"
    s="${s//$'\r'/}"
    printf '"%s"' "${s}"
}

# A string made safe for a URL path segment
matrix_urlenc()
{
    local s="$1" i c out=""
    for (( i=0; i<${#s}; i++ )); do
        c="${s:i:1}"
        case "${c}" in
            [A-Za-z0-9._~-]) out+="${c}" ;;
            *) out+=$(printf '%%%02X' "'${c}") ;;
        esac
    done
    printf '%s' "${out}"
}
