#!/bin/bash
# ---------------------------------------------------------------------------
# Runs a coding task with TrueForge (https://github.com/truefoundry/trueforge) against the local LLM server, inside a
# container: TrueForge starts there in its local mode, and the task runs as a session of its API. The agent may read,
# search and edit files in the working directory; with TRUEFORGE_ALLOW_SHELL=true it may also run shell commands there,
# with the tools of the image, to build and test what it changed. Build the image first with trueforge-install.sh.
# Review the result with "git diff" afterwards, and everything the task wrote before running it on this machine.
#
# Usage: trueforge-agent.sh [-C <dir>] "<task description>"
#        trueforge-agent.sh [-C <dir>] --question "<question>"   answer a question about the files; nothing is changed
#        trueforge-agent.sh [-C <dir>] --run "<command>"         run a shell command in the sandbox, without the agent:
#                                      to check what a task wrote. Needs TRUEFORGE_ALLOW_SHELL=true
#        trueforge-agent.sh -C <dir> --profile <name> "<task>"   a task with the MCP tools of a profile (below)
#        trueforge-agent.sh --check      whether tasks can run
#
# In place of "<task>", "<question>" or "<command>": --task-file <path>, a file of this user that nobody else can read
# (mode 0600, no symbolic link, at most 1 MiB of UTF-8) holding it, so that it is not on a command line; a caller of a
# task with a profile should always use it. The container gets the task, and the instructions of a profile, as files of
# the private directory of the run (mounted read-only), never as an argument or an environment variable.
#
# With --profile the task is no coding task: <dir> is a scratch directory, empty or holding the copies of the sources
# of the profile that the caller put there, the agent has file tools there and no shell (whatever
# TRUEFORGE_ALLOW_SHELL says), the MCP tools of the profile through the gate of sandbox/mcpgate.py (none for a profile
# without upstream) and none of TRUEFORGE_MCP, and writes its result to report.md in <dir>. The profile is
# $LOCAL_LLM_PROFILES_DIR/<name>/profile.json (<name>: letters, digits, '.', '_', '-'); its limits on calls, turns, time
# and the size of the final answer apply. After the task a line "MCP CALLS: {"calls":{...},"refused":n,"limit":bool}"
# gives the calls the gate passed per tool, the ones it refused and whether one was refused at a call limit. When the
# profile is not valid or its server offers none of its tools, the run ends before the agent starts with a line
# "PROFILE UNAVAILABLE: <reason>" and exit code 3.
#
# The container sees only the working directory (at the same path; read-write for a task, read-only for a question,
# which has no write, edit or shell tool either) and has no network: chat completion requests go through a unix socket
# to this script, which passes them to the LLM server with the API key. It runs as the invoking user, with a read-only
# root file system and no capabilities. .git, bare repositories, .claude, .vscode, .mcp.json, .envrc, .githooks and
# what the git configuration refers to are read-only in it; new ones are renamed after the task, which then fails
# (exit 4). Needs docker (usable by this user) and python3.
#
# Environment:
#   LOCAL_LLM_URL      server base URL (default http://localhost:8080)
#   LOCAL_LLM_API_KEY  API key, if the server requires one
#   LOCAL_LLM_MODEL    model name (default: the model the server reports)
#   TRUEFORGE_IMAGE        the image (default gucef-trueforge-agent:local)
#   TRUEFORGE_ALLOW_SHELL  true: the agent may run shell commands (default false)
#   TRUEFORGE_MEMORY       memory limit of the container (default 8g)
#   TRUEFORGE_CPUS         CPU limit (default 4)
#   TRUEFORGE_PIDS         process limit (default 1024)
#   TRUEFORGE_TMP_SIZE     size of /tmp in the container, part of the memory limit (default 2g)
#   TRUEFORGE_TIME_LIMIT   seconds a task may take (default 1800)
#   TRUEFORGE_MAX_TURNS    model turns a task may take (default 50)
#   TRUEFORGE_QUESTION_TIME_LIMIT  seconds a question may take (default 300)
#   TRUEFORGE_QUESTION_MAX_TURNS   model turns a question may take (default 30)
#   TRUEFORGE_MAX_TOKENS   tokens per answer (default: a quarter of the context of the server, at most 16384)
#   TRUEFORGE_DOCKER       the docker command (default docker)
#   LOCAL_LLM_PROFILES_DIR the directory of the MCP profiles, for --profile
#   TRUEFORGE_MCP          true: the task gets the read-only tools of the MCP servers of this machine, limited to the
#                          working directory, through a gate on a unix socket (default false). The servers:
#                          TRUEFORGE_MCP_LLM_URL, TRUEFORGE_MCP_LLM_TOKEN_FILES, TRUEFORGE_MCP_CI_URL,
#                          TRUEFORGE_MCP_CI_TOKEN_FILES, TRUEFORGE_MCP_CI_ENV (see sandbox/mcpgate.py). Never a tool
#                          that delegates or changes anything
#
# Exit codes: 0 done, 1 failed, 2 turn limit, 3 the profile is unavailable (--profile only), 4 the working directory
# needs a check (see the SECURITY lines), 124 time limit, 143 stopped.
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")" && pwd)"
HOST_PY="${SCRIPT_DIR}/trueforge/host.py"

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
MODE=()
if [ "$1" = "--question" ] || [ "$1" = "--run" ]; then
    MODE=("$1")
    shift
elif [ "$1" = "--profile" ]; then
    if [ -z "$2" ]; then
        echo "Usage: $(basename "$0") -C <dir> --profile <name> \"<task>\""
        exit 1
    fi
    MODE=("$1" "$2")
    shift 2
fi
TASK=("$1")
if [ "$1" = "--task-file" ] && [ $# -eq 2 ] && [ -n "$2" ]; then
    TASK=("$1" "$2")
elif [ -z "$1" ] || [ "$1" = "--task-file" ]; then
    echo "Usage: $(basename "$0") [-C <dir>] [--question|--run|--profile <name>] \"<task description, question or command>\"|--task-file <path>"
    exit 1
fi

# exec: stopping this script stops the task itself
exec python3 -I "${HOST_PY}" -C "${WORK_DIR}" "${MODE[@]}" "${TASK[@]}"
