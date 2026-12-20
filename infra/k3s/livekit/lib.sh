#!/bin/bash
# Helper functions shared by the LiveKit scripts. Sourced, not executed. Expects SCRIPT_DIR to be set by the caller.

source "$(dirname "${BASH_SOURCE[0]}")/../common/secrets-file.sh"

KUBECONFIG_PATH="/etc/rancher/k3s/k3s.yaml"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="livekit"
MATRIX_NAMESPACE="matrix"
MATRIX_DIR="$(cd "${SCRIPT_DIR}/../matrix" && pwd)"
LIVEKIT_IMAGE_DEFAULT="livekit/livekit-server:v1.14.0"
LIVEKIT_JWT_IMAGE_DEFAULT="ghcr.io/element-hq/lk-jwt-service:0.10.1"

lk_fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

# Defaults, then config.env, then validation.
lk_load_config()
{
    LIVEKIT_HOST=""
    LIVEKIT_NODE=""
    LIVEKIT_ADDRESS=""
    LIVEKIT_HOST_ADDRESS=""
    LIVEKIT_UDP_PORT="30882"
    LIVEKIT_TCP_PORT="30881"
    LIVEKIT_TURN="false"
    LIVEKIT_TURN_UDP_PORT="30478"
    LIVEKIT_TURN_RELAY_PORTS="30900-30919"
    LIVEKIT_IMAGE="${LIVEKIT_IMAGE_DEFAULT}"
    LIVEKIT_JWT_IMAGE="${LIVEKIT_JWT_IMAGE_DEFAULT}"
    LIVEKIT_TLS_SKIP_VERIFY="false"
    LIVEKIT_BRIDGE="auto"
    LIVEKIT_BRIDGE_BOT="jarvis"
    LIVEKIT_BRIDGE_USERS=""
    LIVEKIT_BRIDGE_NODE=""
    LIVEKIT_BRIDGE_HUB_URL=""
    LIVEKIT_BRIDGE_VAD_LEVEL="0.015"
    LIVEKIT_BRIDGE_VAD_SILENCE_MS="700"

    if [ -f "${SCRIPT_DIR}/config.env" ]; then
        set -a
        # shellcheck disable=SC1090
        source <(sed 's/\r//' "${SCRIPT_DIR}/config.env")
        set +a
    fi

    local name
    for name in LIVEKIT_UDP_PORT LIVEKIT_TCP_PORT LIVEKIT_TURN_UDP_PORT; do
        if ! [[ "${!name}" =~ ^[0-9]+$ ]] || [ "${!name}" -lt 30000 ] || [ "${!name}" -gt 65535 ]; then
            lk_fail "${name} must be a port from 30000 to 65535, not '${!name}'."
        fi
    done
    [[ "${LIVEKIT_TURN_RELAY_PORTS}" =~ ^([0-9]+)-([0-9]+)$ ]] || lk_fail "LIVEKIT_TURN_RELAY_PORTS must be a range like 30900-30919, not '${LIVEKIT_TURN_RELAY_PORTS}'."
    LIVEKIT_TURN_RELAY_START="${BASH_REMATCH[1]}"
    LIVEKIT_TURN_RELAY_END="${BASH_REMATCH[2]}"
    if [ "${LIVEKIT_TURN_RELAY_START}" -lt 30000 ] || [ "${LIVEKIT_TURN_RELAY_END}" -gt 65535 ] || [ "${LIVEKIT_TURN_RELAY_END}" -lt "${LIVEKIT_TURN_RELAY_START}" ] \
            || [ $(( LIVEKIT_TURN_RELAY_END - LIVEKIT_TURN_RELAY_START )) -ge 100 ]; then
        lk_fail "LIVEKIT_TURN_RELAY_PORTS must be at most 100 ports, all from 30000 to 65535."
    fi
    [ "${LIVEKIT_UDP_PORT}" != "${LIVEKIT_TURN_UDP_PORT}" ] || lk_fail "LIVEKIT_UDP_PORT and LIVEKIT_TURN_UDP_PORT must differ."
    case "${LIVEKIT_TURN}" in
        true|false) ;;
        *) lk_fail "LIVEKIT_TURN must be true or false, not '${LIVEKIT_TURN}'." ;;
    esac
    case "${LIVEKIT_TLS_SKIP_VERIFY}" in
        true|false) ;;
        *) lk_fail "LIVEKIT_TLS_SKIP_VERIFY must be true or false, not '${LIVEKIT_TLS_SKIP_VERIFY}'." ;;
    esac
    case "${LIVEKIT_BRIDGE}" in
        auto|enabled|none) ;;
        *) lk_fail "LIVEKIT_BRIDGE must be auto, enabled or none, not '${LIVEKIT_BRIDGE}'." ;;
    esac
    [[ "${LIVEKIT_BRIDGE_BOT}" =~ ^[a-z][a-z0-9_]{0,31}$ ]] || lk_fail "Invalid LIVEKIT_BRIDGE_BOT '${LIVEKIT_BRIDGE_BOT}'."
    [ -z "${LIVEKIT_BRIDGE_HUB_URL}" ] || [ "${LIVEKIT_BRIDGE_HUB_URL}" = "none" ] || [[ "${LIVEKIT_BRIDGE_HUB_URL}" =~ ^wss?://[A-Za-z0-9._-]+(:[0-9]+)?(/[A-Za-z0-9._/-]*)?$ ]] \
        || lk_fail "LIVEKIT_BRIDGE_HUB_URL must be empty, none or a ws:// or wss:// address, not '${LIVEKIT_BRIDGE_HUB_URL}'."
    [[ "${LIVEKIT_BRIDGE_VAD_LEVEL}" =~ ^0?\.[0-9]+$ ]] || lk_fail "LIVEKIT_BRIDGE_VAD_LEVEL must be a fraction like 0.015, not '${LIVEKIT_BRIDGE_VAD_LEVEL}'."
    [[ "${LIVEKIT_BRIDGE_VAD_SILENCE_MS}" =~ ^[0-9]+$ ]] || lk_fail "LIVEKIT_BRIDGE_VAD_SILENCE_MS must be a number of milliseconds."
}

lk_preflight()
{
    secrets_file_check "${SCRIPT_DIR}/secrets.env" || exit 1
    ${KC} get nodes >/dev/null 2>&1 \
        || lk_fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."
    ${KC} -n kube-system get deployment sealed-secrets >/dev/null 2>&1 \
        || lk_fail "The Sealed Secrets controller is not installed." "Run ../sealed-secrets/setup.sh first."
    ${KC} get crd middlewares.traefik.io >/dev/null 2>&1 \
        || lk_fail "The Traefik ingress controller (middlewares.traefik.io) is not installed." "k3s installs it unless it was started with --disable traefik."
    ${KC} -n "${MATRIX_NAMESPACE}" get configmap matrix-identity >/dev/null 2>&1 \
        || lk_fail "The Matrix server is not installed." "Run ../matrix/setup.sh first: LiveKit is the call backend of that server."
    command -v openssl >/dev/null 2>&1 || lk_fail "openssl is not installed." "sudo apt-get install -y openssl"
    command -v python3 >/dev/null 2>&1 || lk_fail "python3 is not installed." "sudo apt-get install -y python3"
}

# The host, server name, node and addresses, from the Matrix server unless config.env says otherwise
lk_detect()
{
    LIVEKIT_MATRIX_HOST=$(${KC} -n "${MATRIX_NAMESPACE}" get configmap matrix-identity -o jsonpath='{.data.host}')
    LIVEKIT_SERVER_NAME=$(${KC} -n "${MATRIX_NAMESPACE}" get configmap matrix-identity -o jsonpath='{.data.server_name}')
    [ -n "${LIVEKIT_HOST}" ] || LIVEKIT_HOST="${LIVEKIT_MATRIX_HOST}"
    [[ "${LIVEKIT_HOST}" =~ ^[A-Za-z0-9.-]+$ ]] || lk_fail "Invalid host '${LIVEKIT_HOST}'."
    if [ -z "${LIVEKIT_NODE}" ]; then
        # the node the Matrix server picks: the first one without the ephemeral taint
        LIVEKIT_NODE=$(${KC} get nodes -o jsonpath='{range .items[*]}{.metadata.name}{" "}{.spec.taints[*].key}{"\n"}{end}' \
            | awk '$0 !~ /gucef.org\/ephemeral/ {print $1; exit}')
    fi
    [ -n "${LIVEKIT_NODE}" ] || lk_fail "No node found for LiveKit." "Set LIVEKIT_NODE in config.env."
    ${KC} get node "${LIVEKIT_NODE}" >/dev/null 2>&1 || lk_fail "Node ${LIVEKIT_NODE} (LIVEKIT_NODE) does not exist."
    LIVEKIT_NODE_IP=$(${KC} get node "${LIVEKIT_NODE}" -o jsonpath='{.status.addresses[?(@.type=="InternalIP")].address}')
    [ -n "${LIVEKIT_ADDRESS}" ] || LIVEKIT_ADDRESS="${LIVEKIT_NODE_IP}"
    [ -n "${LIVEKIT_HOST_ADDRESS}" ] || LIVEKIT_HOST_ADDRESS="${LIVEKIT_NODE_IP}"
    [ -n "${LIVEKIT_ADDRESS}" ] && [ -n "${LIVEKIT_HOST_ADDRESS}" ] || lk_fail "Could not detect the address of node ${LIVEKIT_NODE}." "Set LIVEKIT_ADDRESS and LIVEKIT_HOST_ADDRESS in config.env."
    [[ "${LIVEKIT_ADDRESS}" =~ ^[0-9.:a-fA-F]+$ ]] || lk_fail "LIVEKIT_ADDRESS must be an IP address, not '${LIVEKIT_ADDRESS}'."
    [[ "${LIVEKIT_HOST_ADDRESS}" =~ ^[0-9.:a-fA-F]+$ ]] || lk_fail "LIVEKIT_HOST_ADDRESS must be an IP address, not '${LIVEKIT_HOST_ADDRESS}'."
    # A self-signed certificate of the Matrix server is handed to lk-jwt-service and the bridge as the authority to trust
    LIVEKIT_SELF_SIGNED=false
    ${KC} -n "${MATRIX_NAMESPACE}" get issuer matrix-selfsigned >/dev/null 2>&1 && LIVEKIT_SELF_SIGNED=true
    LIVEKIT_SFU_URL="wss://${LIVEKIT_HOST}/livekit/sfu"
    LIVEKIT_JWT_URL="https://${LIVEKIT_HOST}/livekit/jwt"
}

# Value of KEY in the local secrets.env, empty when absent
lk_local_secret()
{
    [ -f "${SCRIPT_DIR}/secrets.env" ] || return 0
    sed 's/\r//' "${SCRIPT_DIR}/secrets.env" | grep -E "^$1=" | tail -n 1 | cut -d= -f2-
}

# Reads one key of the Secret livekit-credentials
lk_secret()
{
    ${KC} -n ${NAMESPACE} get secret livekit-credentials -o jsonpath="{.data.$1}" 2>/dev/null | base64 -d
}

# Replaces ${NAME} in a template by the value of the variable NAME, for the names given
lk_render()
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
lk_json_str()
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

# Opens the media ports of LiveKit in ufw on this machine, when it is the node and ufw is on and lacks a rule. Needs
# root only then: the rules are read without it when they are readable, else a marker of an earlier run counts.
#   lk_open_ports <proto/port>...
lk_open_ports()
{
    local node rules marker spec port proto missing=()
    node=$(hostname | tr '[:upper:]' '[:lower:]')
    if [ "${node}" != "${LIVEKIT_NODE,,}" ]; then
        echo "NOTE: media arrives on ${LIVEKIT_NODE}: its firewall must let in: $*"
        return 0
    fi
    grep -qs '^ENABLED=yes' "${LIVEKIT_UFW_CONF:-/etc/ufw/ufw.conf}" || return 0
    rules="${LIVEKIT_UFW_RULES:-/etc/ufw/user.rules}"
    for spec in "$@"; do
        proto="${spec%%/*}"; port="${spec##*/}"
        marker="${XDG_CACHE_HOME:-${HOME}/.cache}/gucef-livekit/ufw-${proto}-${port}"
        if [ -r "${rules}" ]; then
            grep -q -- "-p ${proto} --dport ${port} -j ACCEPT" "${rules}" && continue
        elif [ -f "${marker}" ] && [ ! "${rules}" -nt "${marker}" ]; then
            continue
        fi
        missing+=("${spec}")
    done
    [ ${#missing[@]} -gt 0 ] || return 0
    if sudo -n true 2>/dev/null || [ -t 0 ]; then
        for spec in "${missing[@]}"; do
            proto="${spec%%/*}"; port="${spec##*/}"
            echo "Firewall: letting in ${spec} (sudo ufw allow)"
            if sudo ufw allow "${port}/${proto}" >/dev/null; then
                marker="${XDG_CACHE_HOME:-${HOME}/.cache}/gucef-livekit/ufw-${proto}-${port}"
                mkdir -p "$(dirname "${marker}")" && touch "${marker}"
            else
                echo "WARNING: could not open ${spec}: sudo ufw allow ${port}/${proto}" >&2
            fi
        done
    else
        for spec in "${missing[@]}"; do
            echo "WARNING: media needs ${spec} open: sudo ufw allow ${spec##*/}/${spec%%/*}" >&2
        done
    fi
}

# The settings of the bridge for one bot of the chat hub, taken from the Matrix setup (../matrix) so the call and the chat
# are one bot: its model, prompt for calls and voice. Writes the JSON configuration to the file and prints nothing; when
# the bridge cannot be set up it prints the reason and returns 1.
#   lk_write_bridge_config <bot> <output file>
# Sets LIVEKIT_BRIDGE_HUB_URL to what the bridge uses; call it with the configuration of ../matrix loaded. Left empty it is
# the audio socket of the chat hub, when ../matrix runs the hub and does not keep that socket shut, so that the bridge only
# moves audio; "none" gives the standalone pipeline of the bridge.
lk_resolve_hub_url()
{
    if [ "${LIVEKIT_BRIDGE_HUB_URL}" = "none" ]; then
        LIVEKIT_BRIDGE_HUB_URL=""
    elif [ -z "${LIVEKIT_BRIDGE_HUB_URL}" ] && [ "${MATRIX_HUB}" = "enabled" ] && [ "${MATRIX_HUB_AUDIO}" != "none" ]; then
        LIVEKIT_BRIDGE_HUB_URL="ws://chat-hub-audio.${NAMESPACE}.svc.cluster.local:${MATRIX_HUB_AUDIO_PORT}/call"
    fi
}

lk_write_bridge_config()
{
    local bot="$1" out="$2"
    (
        SCRIPT_DIR="${MATRIX_DIR}"
        # shellcheck disable=SC1091
        source "${MATRIX_DIR}/lib.sh"
        matrix_load_config
        KC="${KC}"
        lk_resolve_hub_url
        local stt tts voice vendor key_env base_url model prompt url english users
        if [ -n "${LIVEKIT_BRIDGE_HUB_URL}" ]; then
            # the chat hub talks for the bot: tools, memory, rules and the voice are its settings, the bridge only moves audio
            [ -n "$(matrix_local_secret "MATRIX_BOT_PASSWORD_${bot}")" ] || { echo "no MATRIX_BOT_PASSWORD_${bot} in ../matrix/secrets.env (run ../matrix/setup.sh)"; exit 1; }
            [ -n "$(matrix_local_secret "MATRIX_HUB_AUDIO_TOKEN")" ] || { echo "no MATRIX_HUB_AUDIO_TOKEN in ../matrix/secrets.env: the token of the audio socket of the hub (run ../matrix/setup.sh; MATRIX_HUB_AUDIO must not be none)"; exit 1; }
            users="${LIVEKIT_BRIDGE_USERS}"
            {
                echo "{"
                echo "  \"botName\": $(matrix_json_str "$(matrix_bot_setting "${bot}" DISPLAY_NAME | sed 's/,.*//')"),"
                echo "  \"matrix\": { \"homeserverUrl\": \"http://synapse.matrix.svc.cluster.local:8008\", \"serverName\": $(matrix_json_str "${LIVEKIT_SERVER_NAME}"), \"user\": $(matrix_json_str "${bot}"), \"passwordEnv\": \"BRIDGE_MATRIX_PASSWORD\" },"
                echo "  \"livekit\": { \"publicUrl\": $(matrix_json_str "${LIVEKIT_SFU_URL}"), \"jwtUrl\": $(matrix_json_str "${LIVEKIT_JWT_URL}"), \"internalUrl\": \"ws://livekit-server.livekit.svc.cluster.local:7880\" },"
                echo "  \"hub\": { \"url\": $(matrix_json_str "${LIVEKIT_BRIDGE_HUB_URL}"), \"tokenEnv\": \"BRIDGE_HUB_TOKEN\", \"bot\": $(matrix_json_str "${bot}") },"
                echo "  \"users\": [ $(for u in ${users}; do printf '%s%s' "${sep:-}" "$(matrix_json_str "${u}")"; sep=", "; done) ]"
                echo "}"
            } > "${out}"
            exit 0
        fi
        stt=$(matrix_stt_settings)
        tts=$(matrix_tts_settings)
        [ -n "${stt}" ] || { echo "there is no speech to text service (../stt/setup.sh)"; exit 1; }
        [ -n "${tts}" ] || { echo "there is no speech synthesis service (../tts/setup.sh)"; exit 1; }
        voice=$(matrix_bot_setting "${bot}" VOICE)
        [ -n "${voice}" ] || { echo "the bot ${bot} has no voice (MATRIX_BOT_${bot^^}_VOICE)"; exit 1; }
        vendor=$(matrix_bot_setting "${bot}" VENDOR)
        case "${vendor}" in
            llamacpp|openai|openai-compatible) ;;
            *) echo "the bot ${bot} uses the vendor ${vendor}: the bridge speaks OpenAI style APIs only"; exit 1 ;;
        esac
        [ -n "$(matrix_local_secret "MATRIX_BOT_PASSWORD_${bot}")" ] || { echo "no MATRIX_BOT_PASSWORD_${bot} in ../matrix/secrets.env (run ../matrix/setup.sh)"; exit 1; }
        key_env=$(matrix_bot_setting "${bot}" API_KEY)
        base_url=$(matrix_bot_setting "${bot}" BASE_URL)
        model=$(matrix_bot_setting "${bot}" MODEL)
        prompt=$(matrix_bot_setting "${bot}" CALL_PROMPT)
        english=$(matrix_bot_setting "${bot}" VOICE_ENGLISH)
        english=$(echo "${english}" | tr 'A-Z-' 'a-z_')
        read -r url stt_model stt_language <<< "${stt}"
        users="${LIVEKIT_BRIDGE_USERS}"
        {
            echo "{"
            echo "  \"botName\": $(matrix_json_str "$(matrix_bot_setting "${bot}" DISPLAY_NAME | sed 's/,.*//')"),"
            echo "  \"matrix\": { \"homeserverUrl\": \"http://synapse.matrix.svc.cluster.local:8008\", \"serverName\": $(matrix_json_str "${LIVEKIT_SERVER_NAME}"), \"user\": $(matrix_json_str "${bot}"), \"passwordEnv\": \"BRIDGE_MATRIX_PASSWORD\" },"
            echo "  \"livekit\": { \"publicUrl\": $(matrix_json_str "${LIVEKIT_SFU_URL}"), \"jwtUrl\": $(matrix_json_str "${LIVEKIT_JWT_URL}"), \"internalUrl\": \"ws://livekit-server.livekit.svc.cluster.local:7880\" },"
            echo "  \"stt\": { \"baseUrl\": $(matrix_json_str "${url}"), \"model\": $(matrix_json_str "${stt_model}"), \"language\": $(matrix_json_str "${stt_language}") },"
            echo "  \"tts\": { \"baseUrl\": $(matrix_json_str "${tts}"), \"model\": \"zonos3\", \"voice\": $(matrix_json_str "${voice}"), \"english\": $(matrix_json_str "${english}") },"
            echo "  \"llm\": { \"baseUrl\": $(matrix_json_str "${base_url}"), \"model\": $(matrix_json_str "${model}"), \"apiKeyEnv\": $(matrix_json_str "${key_env:+BRIDGE_LLM_API_KEY}"), \"maxTokens\": $(matrix_bot_setting "${bot}" MAX_TOKENS), \"systemPrompt\": $(matrix_json_str "${prompt}") },"
            echo "  \"users\": [ $(for u in ${users}; do printf '%s%s' "${sep:-}" "$(matrix_json_str "${u}")"; sep=", "; done) ],"
            echo "  \"vad\": { \"level\": ${LIVEKIT_BRIDGE_VAD_LEVEL}, \"silenceMs\": ${LIVEKIT_BRIDGE_VAD_SILENCE_MS} }"
            echo "}"
        } > "${out}"
    )
}

# The secrets of the bridge for one bot, one file per key in the folder (file name = key, content = the value without a
# newline, mode 0600), for `kubectl create secret --from-file`: the values never appear on a command line. Returns 1 when
# the Matrix configuration cannot be read.
#   lk_write_bridge_secrets <bot> <folder>
lk_write_bridge_secrets()
{
    local bot="$1" dir="$2"
    (
        umask 077
        SCRIPT_DIR="${MATRIX_DIR}"
        # shellcheck disable=SC1091
        source "${MATRIX_DIR}/lib.sh"
        matrix_load_config
        lk_resolve_hub_url
        local key_env
        printf '%s' "$(matrix_local_secret "MATRIX_BOT_PASSWORD_${bot}")" > "${dir}/BRIDGE_MATRIX_PASSWORD"
        if [ -n "${LIVEKIT_BRIDGE_HUB_URL}" ]; then
            printf '%s' "$(matrix_local_secret "MATRIX_HUB_AUDIO_TOKEN")" > "${dir}/BRIDGE_HUB_TOKEN"
            exit 0
        fi
        key_env=$(matrix_bot_setting "${bot}" API_KEY)
        [ -z "${key_env}" ] || printf '%s' "$(matrix_local_secret "${key_env}")" > "${dir}/BRIDGE_LLM_API_KEY"
    )
}
