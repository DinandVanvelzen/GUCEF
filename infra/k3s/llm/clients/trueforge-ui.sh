#!/bin/bash
# ---------------------------------------------------------------------------
# The TrueForge chat UI and API (https://github.com/truefoundry/trueforge, local mode) against the local LLM server, in
# a container, served on this machine until this script is stopped: http://127.0.0.1:38790/
#
#   !!! TrueForge has NO LOGIN in local mode. Whoever reaches the address is its administrator: every user of this
#   !!! machine, and, when TRUEFORGE_UI_BIND is not a loopback address, everybody on the network.
#
# The model provider "local-llm" and the agent "local-assistant" are configured by itself, and the provider follows the
# model the server reports, also after a model switch. The container has no network besides the LLM server and sees
# nothing of this machine but its own directory: the database, and a scratch workspace the file tools of the agent work
# on (and the shell tool, when enabled). Build the image first with trueforge-install.sh.
#
# Usage: trueforge-ui.sh            serve until stopped (llm/mcp/install.sh runs it as the service gucef-trueforge)
#        trueforge-ui.sh --check    whether it can run
#
# Environment:
#   LOCAL_LLM_URL              server base URL. Without it:
#   LOCAL_LLM_ENDPOINTS_FILE   the first server of this file that answers (the file of the MCP service), else
#                              http://localhost:LLM_PORT (default 8080)
#   LOCAL_LLM_API_KEY          API key, if the server requires one; it stays outside the container
#   LOCAL_LLM_MODEL            model name (default: the model the server reports)
#   TRUEFORGE_UI_PORT          port (default 38790; TrueForge's own default 8790 is that of the service gucef-mcp)
#   TRUEFORGE_UI_BIND          address (default 127.0.0.1). Another than loopback is refused without
#   TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN  true: serve it there although it has no login
#   TRUEFORGE_UI_ALLOWED_HOSTS more names the browser may use for it, comma separated (localhost, 127.0.0.1 always)
#   TRUEFORGE_UI_NETWORK       none (default): the container reaches the LLM server only. bridge: it can reach other
#                              hosts, for remote MCP servers added in the UI
#   TRUEFORGE_UI_ALLOW_SHELL   true: the agent may run shell commands in the container (only with network none)
#   TRUEFORGE_UI_DATA_DIR      default ~/.local/state/gucef-trueforge: data/ and workspace/
#   TRUEFORGE_UI_MCP_LLM_URL, TRUEFORGE_UI_MCP_LLM_TOKEN_FILES, TRUEFORGE_UI_MCP_CI_URL, TRUEFORGE_UI_MCP_CI_TOKEN_FILES,
#   TRUEFORGE_UI_MCP_CI_ENV, TRUEFORGE_UI_MCP_ENABLE, TRUEFORGE_UI_MCP_DIRS
#                              MCP servers of this machine, offered through the gate of sandbox/mcpgate.py, which
#                              holds their tokens: read-only tools, and those TRUEFORGE_UI_MCP_ENABLE names, paths below
#                              TRUEFORGE_UI_MCP_DIRS only. Unset: none
#   TRUEFORGE_IMAGE, TRUEFORGE_MEMORY, TRUEFORGE_CPUS, TRUEFORGE_PIDS, TRUEFORGE_TMP_SIZE, TRUEFORGE_MAX_TOKENS,
#   TRUEFORGE_DOCKER           as for trueforge-agent.sh
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")" && pwd)"
UI_PY="${SCRIPT_DIR}/trueforge/ui.py"

if ! command -v python3 > /dev/null 2>&1; then
    echo "ERROR: python3 not found in PATH."
    exit 1
fi
if [ ! -f "${UI_PY}" ]; then
    echo "ERROR: ${UI_PY} is missing."
    exit 1
fi

# exec: stopping this script stops the UI
exec python3 -I "${UI_PY}" "$@"
