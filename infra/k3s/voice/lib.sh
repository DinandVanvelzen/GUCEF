#!/bin/bash
# Shared by setup.sh and local.sh: the settings of the voice assistant with their defaults, and the files rendered
# from them (config.json of the page, the configuration of the web server).

VOICE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
if [ -f "${VOICE_DIR}/config.env" ]; then
    set -a
    source <(sed 's/\r//' "${VOICE_DIR}/config.env")
    set +a
fi
VOICE_NAME="${VOICE_NAME:-Jarvis}"
VOICE_VOICE="${VOICE_VOICE:-Rupert}"
VOICE_LANGUAGES="${VOICE_LANGUAGES-en,nl}"
VOICE_ENGLISH="${VOICE_ENGLISH:-en_gb}"
VOICE_SYSTEM_PROMPT="${VOICE_SYSTEM_PROMPT:-You are {name\}, the voice assistant of this home. Everything you write is read aloud: plain spoken sentences, never Markdown, lists, emojis or code. Be brief, one to three short sentences unless asked for more. Answer in the language the user speaks, English or Dutch. You cannot control devices or look things up yet; say so when asked. Today is {date\}.}"
VOICE_MAX_TOKENS="${VOICE_MAX_TOKENS:-600}"
VOICE_HISTORY_MESSAGES="${VOICE_HISTORY_MESSAGES:-20}"
VOICE_LLM_URL="${VOICE_LLM_URL:-}"
VOICE_LLM_API_KEY="${VOICE_LLM_API_KEY:-}"
VOICE_LLM_MODEL="${VOICE_LLM_MODEL:-}"
[ -n "${VOICE_LLM_EXTRA}" ] || VOICE_LLM_EXTRA='{"chat_template_kwargs":{"enable_thinking":false}}'
VOICE_STT_MODEL="${VOICE_STT_MODEL:-}"
[ -n "${VOICE_TTS_EXTRA}" ] || VOICE_TTS_EXTRA='{}'
[ -n "${VOICE_LISTENER}" ] || VOICE_LISTENER='{}'
VOICE_TTS_SEED="${VOICE_TTS_SEED:-7}"
VOICE_IMAGE_WEB="${VOICE_IMAGE_WEB:-nginx:1.29-alpine@sha256:5616878291a2eed594aee8db4dade5878cf7edcb475e59193904b198d9b830de}"

voice_json_string() {
    local value="$1"
    value="${value//\\/\\\\}"
    value="${value//\"/\\\"}"
    value="${value//$'\n'/\\n}"
    value="${value//$'\r'/}"
    value="${value//$'\t'/ }"
    printf '"%s"' "${value}"
}

# the config.json of the page; STT_MODEL_NAME is the model the speech to text service runs
voice_config_json() {
    local languages="" code
    for code in $(echo "${VOICE_LANGUAGES}" | tr ',' ' '); do
        languages="${languages:+${languages},}$(voice_json_string "${code}")"
    done
    cat <<EOF
{
  "name": $(voice_json_string "${VOICE_NAME}"),
  "voice": $(voice_json_string "${VOICE_VOICE}"),
  "languages": [${languages}],
  "english": $(voice_json_string "${VOICE_ENGLISH}"),
  "systemPrompt": $(voice_json_string "${VOICE_SYSTEM_PROMPT}"),
  "maxTokens": ${VOICE_MAX_TOKENS},
  "historyMessages": ${VOICE_HISTORY_MESSAGES},
  "llmModel": $(voice_json_string "${VOICE_LLM_MODEL}"),
  "llmExtra": ${VOICE_LLM_EXTRA},
  "sttModel": $(voice_json_string "$1"),
  "ttsExtra": ${VOICE_TTS_EXTRA},
  "seed": ${VOICE_TTS_SEED},
  "listener": ${VOICE_LISTENER}
}
EOF
}

voice_render() {
    local content name value
    content=$(cat "$1")
    shopt -u patsub_replacement 2>/dev/null
    shift
    for name in "$@"; do
        value="${!name}"
        content="${content//\$\{${name}\}/${value}}"
    done
    printf '%s\n' "${content}"
}

# voice_nginx_conf LLM_URL LLM_API_KEY STT_URL TTS_URL
# LISTEN_LINES, SERVER_NAMES and AUTH_LINES are set by the caller. The URLs are the /v1 bases (TTS_URL without /v1).
voice_nginx_conf() {
    local LLM_URL="${1%/}" LLM_AUTH_LINE="" STT_URL="${3%/}" TTS_URL="${4%/}"
    if [ -n "$2" ]; then
        [[ "$2" =~ ^[A-Za-z0-9._~+/=-]+$ ]] || { echo "ERROR: the API key of the language model holds characters that are not supported." >&2; return 1; }
        LLM_AUTH_LINE="proxy_set_header Authorization \"Bearer $2\";"
    fi
    voice_render "${VOICE_DIR}/nginx.conf.tmpl" LISTEN_LINES SERVER_NAMES AUTH_LINES LLM_AUTH_LINE LLM_URL STT_URL TTS_URL
}
