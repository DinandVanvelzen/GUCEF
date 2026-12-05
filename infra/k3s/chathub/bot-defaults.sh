#!/bin/bash
# The default settings of the bots of gucefChatHub, shared by irc/lib.sh and matrix/lib.sh. Sourced, not executed.
#
# The settings of a bot, and what they mean to the hub:
#   VENDOR        anthropic, openai, openai-compatible or llamacpp
#   BASE_URL      the API up to and including its version
#   MODEL         the model; empty for llama-server (it serves one)
#   API_KEY       the name of the key in secrets.env; the bot runs only when that key has a value
#   DISPLAY_NAME  what people see the bot as
#   DAILY_TOKENS  tokens a person may use per day, 0: no limit
#   MAX_TOKENS, EFFORT (anthropic)
#   VOICE         Matrix: the voice of the speech synthesis service the bot talks with in a call; empty: it answers a
#                 call in text. With it: VOICE_LANGUAGES, VOICE_ENGLISH (en-GB or en-US), CALL_PROMPT
#   SWITCH_VOICE  Matrix: true: people can have the bot speak with another voice

CHATHUB_LLM_NAMESPACE="llm"
source "$(dirname "${BASH_SOURCE[0]}")/voice-defaults.sh"

# The default of one setting of a bot, empty when there is none.
#   chathub_bot_default <bot> <key> <daily tokens default of the bots of the cloud> <prefix of the names of the API keys: IRC, MATRIX>
chathub_bot_default()
{
    local bot="$1" key="$2" daily="$3" prefix="$4" value
    case "${bot}:${key}" in
        qwen:VENDOR) value="llamacpp" ;;
        qwen:BASE_URL) value="http://llama-server.${CHATHUB_LLM_NAMESPACE}.svc.cluster.local:8080/v1" ;;
        qwen:DISPLAY_NAME) value="Qwen, running on our own server" ;;
        qwen:DAILY_TOKENS) value="0" ;;
        qwen:MAX_TOKENS) value="2048" ;;
        jarvis:VENDOR) value="llamacpp" ;;
        jarvis:BASE_URL) value="http://llama-server.${CHATHUB_LLM_NAMESPACE}.svc.cluster.local:8080/v1" ;;
        jarvis:DISPLAY_NAME) value="${CHATHUB_VOICE_NAME}, the voice assistant of this home" ;;
        jarvis:DAILY_TOKENS) value="0" ;;
        jarvis:MAX_TOKENS) value="${CHATHUB_VOICE_MAX_TOKENS}" ;;
        jarvis:VOICE) value="${CHATHUB_VOICE_VOICE}" ;;
        jarvis:VOICE_LANGUAGES) value="${CHATHUB_VOICE_LANGUAGES}" ;;
        jarvis:VOICE_ENGLISH) [ "${CHATHUB_VOICE_ENGLISH}" = "en_us" ] && value="en-US" || value="en-GB" ;;
        jarvis:CALL_PROMPT) value="${CHATHUB_VOICE_SYSTEM_PROMPT}" ;;
        *:VOICE_ENGLISH) value="en-GB" ;;
        jarvis:SWITCH_VOICE) value="true" ;;
        *:SWITCH_VOICE) value="false" ;;
        claude:VENDOR) value="anthropic" ;;
        claude:BASE_URL) value="https://api.anthropic.com/v1" ;;
        claude:MODEL) value="claude-opus-5-5" ;;
        claude:API_KEY) value="${prefix}_ANTHROPIC_API_KEY" ;;
        claude:DISPLAY_NAME) value="Claude, by Anthropic" ;;
        claude:EFFORT) value="low" ;;
        gpt:VENDOR) value="openai" ;;
        gpt:BASE_URL) value="https://api.openai.com/v1" ;;
        gpt:MODEL) value="gpt-5" ;;
        gpt:API_KEY) value="${prefix}_OPENAI_API_KEY" ;;
        gpt:DISPLAY_NAME) value="GPT, by OpenAI" ;;
        gemini:VENDOR) value="openai-compatible" ;;
        gemini:BASE_URL) value="https://generativelanguage.googleapis.com/v1beta/openai" ;;
        gemini:MODEL) value="gemini-2.5-flash" ;;
        gemini:API_KEY) value="${prefix}_GEMINI_API_KEY" ;;
        gemini:DISPLAY_NAME) value="Gemini, by Google" ;;
        grok:VENDOR) value="openai-compatible" ;;
        grok:BASE_URL) value="https://api.x.ai/v1" ;;
        grok:MODEL) value="grok-4" ;;
        grok:API_KEY) value="${prefix}_XAI_API_KEY" ;;
        grok:DISPLAY_NAME) value="Grok, by xAI" ;;
        *:DAILY_TOKENS) value="${daily}" ;;
        *:MAX_TOKENS) value="4096" ;;
        *:DISPLAY_NAME) value="${bot}" ;;
        *) value="" ;;
    esac
    echo "${value}"
}
