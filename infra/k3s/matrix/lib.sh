#!/bin/bash
# Helper functions shared by the Matrix scripts. Sourced, not executed.
# Expects SCRIPT_DIR to be set by the caller.

source "$(dirname "${BASH_SOURCE[0]}")/../common/secrets-file.sh"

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
    MATRIX_CI_USERS=""
    MATRIX_CI_BOTS="jarvis"
    MATRIX_CI_ROOMS="false"
    MATRIX_WEB_USERS=""
    MATRIX_WEB_BOTS="jarvis"
    MATRIX_WEB_ROOMS="false"
    MATRIX_DEVICE_USERS=""
    MATRIX_DEVICE_BOTS="jarvis"
    MATRIX_DEVICE_ROOMS="false"
    MATRIX_IMAGE_USERS="*"
    MATRIX_IMAGE_BOTS="jarvis"
    MATRIX_IMAGE_ROOMS="true"
    MATRIX_IMAGEBOT="ImageGenerator"
    MATRIX_ASSET_USERS=""
    MATRIX_ASSET_BOTS="jarvis"
    MATRIX_ASSET_ROOMS="false"
    MATRIX_TASK_USERS=""
    MATRIX_EXTRA_TOOL_SOURCES=""
    MATRIX_TASK_BOTS="jarvis"
    MATRIX_TASK_SOURCES=""
    MATRIX_TASK_TIME_LIMIT="1800"
    MATRIX_TASK_MAX_TURNS="60"
    MATRIX_HUB="enabled"
    MATRIX_STT="auto"
    MATRIX_STT_MODEL=""
    MATRIX_STT_LANGUAGE=""
    MATRIX_TTS="auto"
    MATRIX_TTS_DECODER=""
    MATRIX_TTS_ENGINES="auto"
    MATRIX_TTS_OPENAI_MODEL="gpt-4o-mini-tts"
    MATRIX_CALLS="auto"
    MATRIX_CALLS_PORT="30510"
    MATRIX_CALLS_ADDRESS=""
    MATRIX_LIVEKIT="auto"
    MATRIX_HUB_AUDIO="auto"
    MATRIX_HUB_AUDIO_PORT="30511"
    MATRIX_SPEAKER="auto"
    MATRIX_WIPE="true"
    MATRIX_WIPE_ADMIN="hub-admin"
    MATRIX_VOLATILE="true"
    MATRIX_VOLATILE_IDLE_MINUTES="30"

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
    case "${MATRIX_TTS_DECODER}" in
        ""|full_mr) ;;
        *) matrix_fail "MATRIX_TTS_DECODER must be empty or full_mr, not '${MATRIX_TTS_DECODER}'." ;;
    esac
    local engine
    for engine in ${MATRIX_TTS_ENGINES}; do
        case "${engine}" in
            auto|cluster|openai) ;;
            *) matrix_fail "MATRIX_TTS_ENGINES holds auto, cluster and openai, not '${engine}'." ;;
        esac
    done
    case "${MATRIX_CALLS}" in
        auto|enabled|none) ;;
        *) matrix_fail "MATRIX_CALLS must be auto, enabled or none, not '${MATRIX_CALLS}'." ;;
    esac
    if ! [[ "${MATRIX_CALLS_PORT}" =~ ^[0-9]+$ ]] || [ "${MATRIX_CALLS_PORT}" -lt 30000 ] || [ "${MATRIX_CALLS_PORT}" -gt 65535 ]; then
        matrix_fail "MATRIX_CALLS_PORT must be a UDP port from 30000 to 65535, not '${MATRIX_CALLS_PORT}'."
    fi
    case "${MATRIX_LIVEKIT}" in
        auto|enabled|none) ;;
        *) matrix_fail "MATRIX_LIVEKIT must be auto, enabled or none, not '${MATRIX_LIVEKIT}'." ;;
    esac
    case "${MATRIX_HUB_AUDIO}" in
        auto|enabled|none) ;;
        *) matrix_fail "MATRIX_HUB_AUDIO must be auto, enabled or none, not '${MATRIX_HUB_AUDIO}'." ;;
    esac
    if ! [[ "${MATRIX_HUB_AUDIO_PORT}" =~ ^[0-9]+$ ]] || [ "${MATRIX_HUB_AUDIO_PORT}" -lt 30000 ] || [ "${MATRIX_HUB_AUDIO_PORT}" -gt 65535 ]; then
        matrix_fail "MATRIX_HUB_AUDIO_PORT must be a TCP port from 30000 to 65535, not '${MATRIX_HUB_AUDIO_PORT}'."
    fi
    case "${MATRIX_SPEAKER}" in
        auto|enabled|none) ;;
        *) matrix_fail "MATRIX_SPEAKER must be auto, enabled or none, not '${MATRIX_SPEAKER}'." ;;
    esac
    case "${MATRIX_WIPE}" in
        true) ;;
        ""|false) MATRIX_WIPE="false" ;;
        *) matrix_fail "MATRIX_WIPE must be true or false, not '${MATRIX_WIPE}'." ;;
    esac
    case "${MATRIX_VOLATILE}" in
        true) ;;
        ""|false) MATRIX_VOLATILE="false" ;;
        *) matrix_fail "MATRIX_VOLATILE must be true or false, not '${MATRIX_VOLATILE}'." ;;
    esac
    [[ "${MATRIX_VOLATILE_IDLE_MINUTES}" =~ ^[0-9]{1,5}$ ]] || matrix_fail "Invalid MATRIX_VOLATILE_IDLE_MINUTES '${MATRIX_VOLATILE_IDLE_MINUTES}'." "A number of minutes, 0 for never."
    [[ "${MATRIX_WIPE_ADMIN}" =~ ^[a-z][a-z0-9_-]{0,31}$ ]] || matrix_fail "Invalid MATRIX_WIPE_ADMIN '${MATRIX_WIPE_ADMIN}'." "Lower case letters, digits, dash and underscore, starting with a letter."
    case "${MATRIX_WIPE_ADMIN}" in
        steward|admin|root|synapse|matrix) matrix_fail "MATRIX_WIPE_ADMIN '${MATRIX_WIPE_ADMIN}' is reserved." ;;
    esac
    # All accounts, administrator first, without duplicates
    MATRIX_ALL_ACCOUNTS=$(echo ${MATRIX_ADMIN_ACCOUNT} ${MATRIX_ACCOUNTS} | tr ' ' '\n' | awk 'NF && !seen[$0]++' | tr '\n' ' ')

    # Bots: the shared rooms they join default to MATRIX_ROOMS
    [ -n "${MATRIX_BOT_ROOMS}" ] || MATRIX_BOT_ROOMS="${MATRIX_ROOMS}"
    local tools users rooms value
    local words
    for tools in CI WEB DEVICE IMAGE ASSET; do
        users="MATRIX_${tools}_USERS"
        rooms="MATRIX_${tools}_ROOMS"
        value="${!users}"
        # split without file name expansion, so that "*" is refused below
        read -r -d '' -a words <<< "${value//,/ }" || true
        printf -v "${users}" '%s' "${words[*]}"
        [[ "${!users}" =~ ^[a-z0-9._=:@/\ -]*$ ]] || matrix_fail "Invalid ${users} '${!users}'." "Account names such as alice, separated by spaces; @name:server for an account of another server."
        case "${!rooms}" in
            true|false) ;;
            *) matrix_fail "${rooms} must be true or false." ;;
        esac
    done
    # background tasks: private chats and calls only, so there is no MATRIX_TASK_ROOMS
    [[ "${MATRIX_TASK_USERS}" =~ ^[a-z0-9._=:@/,\ -]*$ ]] || matrix_fail "Invalid MATRIX_TASK_USERS '${MATRIX_TASK_USERS}'." "Account names such as alice, separated by spaces (no '*'); @name:server for an account of another server."
    read -r -a words <<< "${MATRIX_TASK_USERS//,/ }"
    MATRIX_TASK_USERS="${words[*]}"
    read -r -a words <<< "${MATRIX_TASK_SOURCES//,/ }"
    MATRIX_TASK_SOURCES="${words[*]}"
    local source
    for source in ${MATRIX_TASK_SOURCES}; do
        [[ "${source}" =~ ^[a-z0-9][a-z0-9._-]{0,63}$ ]] || matrix_fail "Invalid source '${source}' in MATRIX_TASK_SOURCES." "Names of MCP_TASK_SOURCES of ../llm/mcp/config.env: a-z, 0-9, dot, dash and underscore."
    done
    [[ "${MATRIX_TASK_TIME_LIMIT}" =~ ^[0-9]+$ ]] && [ "${MATRIX_TASK_TIME_LIMIT}" -ge 60 ] && [ "${MATRIX_TASK_TIME_LIMIT}" -le 14400 ] || matrix_fail "MATRIX_TASK_TIME_LIMIT must be 60 to 14400 seconds."
    [[ "${MATRIX_TASK_MAX_TURNS}" =~ ^[0-9]+$ ]] && [ "${MATRIX_TASK_MAX_TURNS}" -ge 1 ] && [ "${MATRIX_TASK_MAX_TURNS}" -le 500 ] || matrix_fail "MATRIX_TASK_MAX_TURNS must be 1 to 500."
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
        case "$(matrix_bot_setting "${bot}" SWITCH_VOICE)" in
            true|false) ;;
            *) matrix_fail "MATRIX_BOT_${bot^^}_SWITCH_VOICE must be true or false." ;;
        esac
    done
    # The picture bot (no language model): its account is the name in lower case; only with the picture tool
    MATRIX_IMAGEBOT_ACCOUNT=""
    if [ -n "${MATRIX_IMAGEBOT}" ]; then
        [[ "${MATRIX_IMAGEBOT}" =~ ^[A-Za-z][A-Za-z0-9_]{0,31}$ ]] || matrix_fail "Invalid MATRIX_IMAGEBOT '${MATRIX_IMAGEBOT}'." "Letters, digits and underscore, starting with a letter; empty for no picture bot."
        bot="${MATRIX_IMAGEBOT,,}"
        [[ " ${MATRIX_ALL_ACCOUNTS} " == *" ${bot} "* ]] && matrix_fail "MATRIX_IMAGEBOT '${MATRIX_IMAGEBOT}' has the name of a person's account."
        [[ " ${MATRIX_BOTS} " == *" ${bot} "* ]] && matrix_fail "MATRIX_IMAGEBOT '${MATRIX_IMAGEBOT}' has the name of a bot of MATRIX_BOTS."
        case "${bot}" in
            steward|admin|root|synapse|matrix) matrix_fail "MATRIX_IMAGEBOT '${MATRIX_IMAGEBOT}' is reserved." ;;
        esac
        [ -z "${MATRIX_IMAGE_USERS}" ] || MATRIX_IMAGEBOT_ACCOUNT="${bot}"
    fi
    # the administration account of !wipe is nobody's and no bot
    [[ " ${MATRIX_ALL_ACCOUNTS} ${MATRIX_BOTS} ${MATRIX_IMAGEBOT,,} " == *" ${MATRIX_WIPE_ADMIN} "* ]] \
        && matrix_fail "MATRIX_WIPE_ADMIN '${MATRIX_WIPE_ADMIN}' has the name of a person's account or a bot."
    return 0
}

# A setting of a bot: MATRIX_BOT_<BOT>_<KEY> from config.env, else the default for that bot (../chathub/bot-defaults.sh).
# The settings are those of IRC, see there; the room of a bot is the local part of its alias: "claude" is #claude:<server name>.
#   ROOM          its own room (answers everything), default: the name of the bot
#   CHANNELS      the shared rooms (answers when addressed), default MATRIX_BOT_ROOMS
#   SYSTEM_PROMPT, EFFORT, HEAR_VOICE (true by default), VOICE, VOICE_LANGUAGES, VOICE_ENGLISH, CALL_PROMPT
#   VOICE_ENGINE  the speech engine of VOICE (cluster, openai), default: the first one set up
#   SWITCH_VOICE  true: people can have the bot speak with another voice
#   TOOLS         the tool sources the bot has, default: ci for the bots of MATRIX_CI_BOTS, web for those of
#                 MATRIX_WEB_BOTS, devices for those of MATRIX_DEVICE_BOTS, images for those of
#                 MATRIX_IMAGE_BOTS and assets for those of MATRIX_ASSET_BOTS, as far as accounts may use them
#                 (MATRIX_CI_USERS, MATRIX_WEB_USERS, MATRIX_DEVICE_USERS, MATRIX_IMAGE_USERS, MATRIX_ASSET_USERS)
# The voice of jarvis defaults to that of the voice page (VOICE_VOICE in ../voice/config.env).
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
        TOOLS)
            local tools=""
            if [ -n "${MATRIX_CI_USERS}" ] && [[ " ${MATRIX_CI_BOTS//,/ } " == *" ${bot} "* ]]; then
                tools="ci"
            fi
            if [ -n "${MATRIX_WEB_USERS}" ] && [[ " ${MATRIX_WEB_BOTS//,/ } " == *" ${bot} "* ]]; then
                tools="${tools:+${tools},}web"
            fi
            if [ -n "${MATRIX_DEVICE_USERS}" ] && [[ " ${MATRIX_DEVICE_BOTS//,/ } " == *" ${bot} "* ]]; then
                tools="${tools:+${tools},}devices"
            fi
            if [ -n "${MATRIX_IMAGE_USERS}" ] && [[ " ${MATRIX_IMAGE_BOTS//,/ } " == *" ${bot} "* ]]; then
                tools="${tools:+${tools},}images"
            fi
            if [ -n "${MATRIX_ASSET_USERS}" ] && [[ " ${MATRIX_ASSET_BOTS//,/ } " == *" ${bot} "* ]]; then
                tools="${tools:+${tools},}assets"
            fi
            # the extra sources (MATRIX_EXTRA_TOOL_SOURCES): MATRIX_EXTRA_TOOL_BOTS holds a line "name bot,bot" for each
            local extra_name extra_bots
            while read -r extra_name extra_bots; do
                if [ -n "${extra_name}" ] && [[ ",${extra_bots}," == *",${bot},"* ]]; then
                    tools="${tools:+${tools},}${extra_name}"
                fi
            done <<< "${MATRIX_EXTRA_TOOL_BOTS}"
            echo "${tools}"
            return
            ;;
        HEAR_VOICE) echo "true"; return ;;
        VOICE)
            if [ "${bot}" = "jarvis" ]; then
                local voice
                voice=$(matrix_file_setting "${SCRIPT_DIR}/../voice/config.env" VOICE_VOICE)
                [ -z "${voice}" ] || { echo "${voice}"; return; }
            fi
            ;;
    esac
    chathub_bot_default "${bot}" "${key}" "${MATRIX_BOT_DAILY_TOKENS}" MATRIX
}

# The value of KEY in a config file of KEY=value lines, without quotes; empty when the file or the key is absent
matrix_file_setting()
{
    [ -f "$1" ] || return 0
    sed 's/\r//' "$1" | grep -E "^$2=" | tail -n 1 | cut -d= -f2- | sed -e 's/^"\(.*\)"$/\1/' -e "s/^'\(.*\)'\$/\1/"
}

# The MatrixRTC backend of ../livekit (LiveKit SFU and lk-jwt-service), for Element Call. Prints nothing when it is not
# used; otherwise "<wss url of the SFU> <https url of lk-jwt-service> <service url inside the cluster> <as_token> <hs_token>".
# MATRIX_LIVEKIT=auto uses it when ../livekit/setup.sh has been run, enabled insists on it, none is without.
matrix_livekit_settings()
{
    [ "${MATRIX_LIVEKIT}" != "none" ] || return 0
    if ! ${KC} -n livekit get secret livekit-credentials >/dev/null 2>&1 || ! ${KC} -n livekit get configmap livekit-public >/dev/null 2>&1; then
        [ "${MATRIX_LIVEKIT}" != "enabled" ] || echo "WARNING: MATRIX_LIVEKIT=enabled, but LiveKit is not installed (../livekit/setup.sh); there are no Element Call calls." >&2
        return 0
    fi
    local data sfu jwt service as_token hs_token
    data=$(${KC} -n livekit get configmap livekit-public -o jsonpath='{.data.sfu_url}{" "}{.data.jwt_url}{" "}{.data.jwt_service_url}')
    read -r sfu jwt service <<< "${data}"
    as_token=$(${KC} -n livekit get secret livekit-credentials -o jsonpath='{.data.AS_TOKEN}' | base64 -d)
    hs_token=$(${KC} -n livekit get secret livekit-credentials -o jsonpath='{.data.HS_TOKEN}' | base64 -d)
    [ -n "${sfu}" ] && [ -n "${jwt}" ] && [ -n "${service}" ] && [ -n "${as_token}" ] && [ -n "${hs_token}" ] || return 0
    echo "${sfu} ${jwt} ${service} ${as_token} ${hs_token}"
}

# Whether the hub opens its audio socket (audioCalls), for the call bridge of ../livekit: returns 0 when it does.
# MATRIX_HUB_AUDIO=auto opens it when LiveKit is installed (../livekit/setup.sh), enabled always, none never.
matrix_hub_audio_enabled()
{
    case "${MATRIX_HUB_AUDIO}" in
        enabled) return 0 ;;
        none) return 1 ;;
    esac
    ${KC} -n livekit get secret livekit-credentials >/dev/null 2>&1
}

# Whether the hub verifies speakers (the speaker section of hub.json, the voiceprint service of ../voiceprint): returns 0
# when it does. MATRIX_SPEAKER=auto verifies when the voiceprint service is installed (its Secret voiceprint-token in the
# namespace voiceprint), enabled always, none never. Only the setting and the installed service decide; whether the token can
# be read is checked by setup.sh.
matrix_hub_speaker_enabled()
{
    case "${MATRIX_SPEAKER}" in
        enabled) return 0 ;;
        none) return 1 ;;
    esac
    ${KC} -n voiceprint get secret voiceprint-token >/dev/null 2>&1
}

# The speech to text service the hub is given: prints "<base url> <model> <language>", nothing when there is none.
# MATRIX_STT=auto uses the service of ../stt when it is installed, enabled insists on it, none is without.
# The model: MATRIX_STT_MODEL, else STT_MODEL of ../stt/config.env, else the one ../stt picks for the device the service
# runs on.
matrix_stt_settings()
{
    [ "${MATRIX_STT}" != "none" ] || return 0
    if ! ${KC} -n stt get svc speaches >/dev/null 2>&1; then
        [ "${MATRIX_STT}" != "enabled" ] || echo "WARNING: MATRIX_STT=enabled, but the speech to text service is not installed (../stt/setup.sh); the bots do not hear voice messages." >&2
        return 0
    fi
    local model="${MATRIX_STT_MODEL}" language="${MATRIX_STT_LANGUAGE}" device
    local stt_config="${SCRIPT_DIR}/../stt/config.env"
    [ -n "${model}" ] || model=$(matrix_file_setting "${stt_config}" STT_MODEL)
    [ -n "${language}" ] || language=$(matrix_file_setting "${stt_config}" STT_LANGUAGE)
    if [ -z "${model}" ]; then
        device=$(${KC} -n stt get deployment speaches -o jsonpath='{.spec.template.spec.containers[*].env[?(@.name=="WHISPER__INFERENCE_DEVICE")].value}' 2>/dev/null)
        model=$(source "${SCRIPT_DIR}/../stt/defaults.sh" && stt_default_model "${device}")
    fi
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

# The speech engines the hub is given, as the entries of a JSON list, the one the bots speak with first; nothing when
# there is none. MATRIX_TTS_ENGINES=auto is the service of the cluster (../tts) when it is installed. openai sends what
# the bots say to OpenAI and is only used when asked for; it needs MATRIX_OPENAI_API_KEY in secrets.env.
#   matrix_tts_engines <url of the service of the cluster, empty when there is none>
matrix_tts_engines()
{
    [ "${MATRIX_TTS}" != "none" ] || return 0
    local url="$1" engine wanted="${MATRIX_TTS_ENGINES}" extra separator=""
    [ "${wanted}" != "auto" ] || wanted="cluster"
    for engine in ${wanted}; do
        case "${engine}" in
            auto|cluster)
                [ -n "${url}" ] || continue
                extra=""
                # the full size decoder only exists when the speech service loaded it; asking for it otherwise fails
                if [ -n "${MATRIX_TTS_DECODER}" ]; then
                    if ${KC} -n tts get deployment tts -o jsonpath='{.spec.template.spec.containers[*].env[?(@.name=="TTS_TEACHER")].value}' 2>/dev/null | grep -qx true; then
                        extra=", \"extra\": { \"decoder\": $(matrix_json_str "${MATRIX_TTS_DECODER}") }"
                    else
                        echo "WARNING: MATRIX_TTS_DECODER=${MATRIX_TTS_DECODER}, but the speech service has not loaded that decoder (TTS_ENGINES=zonos-as-teacher in ../tts/config.env, then ../tts/setup.sh); the standard one is used." >&2
                    fi
                fi
                printf '%s{ "name": "cluster", "backend": "zonos", "baseUrl": %s, "timeoutSecs": 60%s }' "${separator}" "$(matrix_json_str "${url}")" "${extra}"
                ;;
            openai)
                if [ -z "$(matrix_local_secret MATRIX_OPENAI_API_KEY)" ]; then
                    echo "WARNING: MATRIX_TTS_ENGINES names openai, but MATRIX_OPENAI_API_KEY in secrets.env is empty; that engine is left out." >&2
                    continue
                fi
                printf '%s{ "name": "openai", "backend": "openai", "baseUrl": "https://api.openai.com/v1", "model": %s, "apiKeyEnv": "MATRIX_OPENAI_API_KEY", "timeoutSecs": 60 }' "${separator}" "$(matrix_json_str "${MATRIX_TTS_OPENAI_MODEL}")"
                ;;
        esac
        separator=", "
    done
}

# The names of the voices of the speech service of the cluster, one per line; nothing when it cannot be asked
matrix_cluster_voices()
{
    ${KC} get --raw /api/v1/namespaces/tts/services/http:tts:8000/proxy/v2/speakers 2>/dev/null \
        | python3 -I -c 'import json,sys
for speaker in json.load(sys.stdin).get("speakers", []):
    print(speaker.get("label", ""))' 2>/dev/null
}

# Whether a list of voice names (one per line) holds the voice; case, "-", "_" and spaces do not tell names apart
#   matrix_has_voice <names> <voice>
matrix_has_voice()
{
    local fold='s/[-_ ]\+/ /g'
    echo "$1" | tr '[:upper:]' '[:lower:]' | sed "${fold}" | grep -qxF -- "$(echo "$2" | tr '[:upper:]' '[:lower:]' | sed "${fold}")"
}

# Opens the UDP port of the calls in the firewall (ufw) of this machine. sudo is used only when the rule is missing:
# ufw is on, this machine is the node of the hub, and no rule for the port is known. The rules file is read when it is
# readable; otherwise a marker newer than the rules file says the rule was added by an earlier run.
# Without a terminal and without passwordless sudo, the command is printed.
matrix_open_call_port()
{
    local node rules marker
    node=$(hostname | tr '[:upper:]' '[:lower:]')
    if [ "${node}" != "${MATRIX_NODE,,}" ]; then
        echo "NOTE: calls arrive on ${MATRIX_NODE}: its firewall must let UDP ${MATRIX_CALLS_PORT} in."
        return
    fi
    grep -qs '^ENABLED=yes' "${MATRIX_UFW_CONF:-/etc/ufw/ufw.conf}" || return 0
    rules="${MATRIX_UFW_RULES:-/etc/ufw/user.rules}"
    marker="${XDG_CACHE_HOME:-${HOME}/.cache}/gucef-matrix/ufw-udp-${MATRIX_CALLS_PORT}"
    if [ -r "${rules}" ]; then
        grep -q -- "-p udp --dport ${MATRIX_CALLS_PORT} -j ACCEPT" "${rules}" && return 0
    elif [ -f "${marker}" ] && [ ! "${rules}" -nt "${marker}" ]; then
        return 0
    fi
    if sudo -n true 2>/dev/null || [ -t 0 ]; then
        echo "Firewall: letting calls in on UDP ${MATRIX_CALLS_PORT} (sudo ufw allow)"
        if sudo ufw allow "${MATRIX_CALLS_PORT}/udp" >/dev/null; then
            mkdir -p "$(dirname "${marker}")" && touch "${marker}"
            return 0
        fi
    fi
    echo "WARNING: calls need UDP ${MATRIX_CALLS_PORT} open: sudo ufw allow ${MATRIX_CALLS_PORT}/udp" >&2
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
    secrets_file_check "${SCRIPT_DIR}/secrets.env" || exit 1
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
    command -v python3 >/dev/null 2>&1 || matrix_fail "python3 is not installed." "sudo apt-get install -y python3"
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
