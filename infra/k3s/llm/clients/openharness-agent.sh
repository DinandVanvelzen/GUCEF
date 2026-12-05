#!/bin/bash
# ---------------------------------------------------------------------------
# Runs a coding task with OpenHarness (https://github.com/HKUDS/OpenHarness)
# against the local LLM server, inside a container. The agent may read and edit
# files in the working directory; with OPENHARNESS_ALLOW_SHELL=true it may also
# run shell commands there, with the tools of the image, to build and test what
# it changed. Build the image first with openharness-install.sh. Review the
# result with "git diff" afterwards, and everything the task wrote before
# running it on this machine.
#
# Usage: openharness-agent.sh [-C <dir>] "<task description>"
#        openharness-agent.sh --check      whether tasks can run
#
# The container sees only the working directory (read-write, at the same path)
# and has no network: chat completion requests go through a unix socket to this
# script, which passes them to the LLM server with the API key. It runs as the
# invoking user, with a read-only root file system and no capabilities. .git,
# bare repositories, .claude, .vscode, .mcp.json, .envrc, .githooks and what the
# git configuration refers to are read-only in it; new ones are renamed after the
# task, which then fails (exit 4). Needs docker (usable by this user) and python3.
#
# Environment:
#   LOCAL_LLM_URL      server base URL (default http://localhost:8080)
#   LOCAL_LLM_API_KEY  API key, if the server requires one
#   LOCAL_LLM_MODEL    model name (default: the model the server reports)
#   OPENHARNESS_IMAGE        the image (default gucef-openharness-agent:local)
#   OPENHARNESS_ALLOW_SHELL  true: the agent may run shell commands (default false)
#   OPENHARNESS_MEMORY       memory limit of the container (default 8g)
#   OPENHARNESS_CPUS         CPU limit (default 4)
#   OPENHARNESS_PIDS         process limit (default 1024)
#   OPENHARNESS_TMP_SIZE     size of /tmp in the container, part of the memory limit (default 2g)
#   OPENHARNESS_TIME_LIMIT   seconds a task may take (default 1800)
#   OPENHARNESS_MAX_TURNS    model turns a task may take (default 50)
#   OPENHARNESS_MAX_TOKENS   tokens per answer (default: that of OpenHarness, 16384)
#   OPENHARNESS_DOCKER       the docker command (default docker)
#
# Exit codes: 0 done, 1 failed, 2 turn limit, 4 the working directory needs a
# check (see the SECURITY lines), 124 time limit, 143 stopped.
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")" && pwd)"
HOST_PY="${SCRIPT_DIR}/openharness/host.py"

if ! command -v python3 > /dev/null 2>&1; then
    echo "ERROR: python3 not found in PATH."
    exit 1
fi
if [ ! -f "${HOST_PY}" ]; then
    echo "ERROR: ${HOST_PY} is missing."
    exit 1
fi

if [ "$1" = "--check" ]; then
    exec python3 -I "${HOST_PY}" --check
fi
WORK_DIR="$(pwd)"
if [ "$1" = "-C" ]; then
    WORK_DIR="$2"
    shift 2
fi
TASK="$1"
if [ -z "${TASK}" ]; then
    echo "Usage: $(basename "$0") [-C <dir>] \"<task description>\""
    exit 1
fi

# exec: stopping this script stops the task itself
exec python3 -I "${HOST_PY}" -C "${WORK_DIR}" "${TASK}"
