# Local LLM server

[llama.cpp](https://github.com/ggml-org/llama.cpp) `llama-server` serving a Qwen model on the LAN.
Uses the NVIDIA GPU when available (see `../nvidia`), otherwise the CPU.

## Install

```bash
./setup.sh
```

On first run `config.env` is created with all settings commented out. Edit it and re-run `setup.sh` to apply changes.
The first start downloads the model into the `llama-server-models` PVC; later starts reuse it.

The main instance `llama-server` runs on the first GPU node that is not ephemeral, otherwise on the node `setup.sh`
runs on.

## Swapping models

```bash
./model.sh list                       # the profiles, and which fit the node
./model.sh use qwen3.8-flash-next     # serve it (downloads on first use)
./model.sh use auto                   # back to the settings of config.env
./model.sh status                     # what is served, and on which GPUs
```

`use` takes the options of `setup.sh` (`--node`, `--instance`). The server serves one model at a time at the same address,
so clients need no change; switching restarts it, and requests fail until the model is loaded. Downloaded models stay in
the model storage, so switching back downloads nothing. The instance remembers its profile.

A profile is `models/<name>.profile` (see the existing ones). Own profiles go in `models.local/` (gitignored); one with
the name of a shipped profile replaces it. The storage has to hold every model in use: set `LLM_STORAGE_SIZE`, or
`LLM_HOST_MODEL_DIR` for a directory on a large (preferably solid state) disk of the node.

## Engines

A profile that names the same model, quantization included, in [Basalt](https://github.com/jesdga95/basalt)'s format
(`PROFILE_BASALT_*`) is served by Basalt on a node whose GPUs can run it: NVIDIA Blackwell, driver 580 or newer.
Everything else is served by llama.cpp. `./model.sh list` shows which engine a profile gets, `./model.sh use NAME
--engine llama.cpp` overrides it. Name, address and APIs of the server are the same with both.

The first start on a node builds Basalt from a pinned commit and downloads the model file, or converts it from the GGUF
files of the profile, all kept below `basalt/` of the model storage. Profile arguments for llama.cpp (`PROFILE_ARGS`,
`LLM_EXTRA_ARGS`) do not apply to Basalt, which takes `PROFILE_BASALT_ENTRY`. Basalt is a young third party project that
is compiled and run on the node; `LLM_ENGINE=llama.cpp` leaves it out.

A profile without `PROFILE_BASALT_*` that serves a Qwen3.8 Flash-Next GGUF is converted for Basalt on such a node
without further settings (`basalt-detect.py` reads the model type from the file). Other models are served by llama.cpp.
A converted model is slower than an official `.basalt` file, so a profile that can name one should. A conversion needs
a base pack (about 115 GB, downloaded once) and the same room again for its result. `--engine llama.cpp` serves the
GGUF as it is.

## GPUs

On a node with several GPUs the server uses those that drive no monitor, split by layers (`LLM_GPUS` chooses others,
see `../nvidia/README.md`). Models larger than their VRAM keep the rest in memory.

## More instances, ephemeral nodes

```bash
./setup.sh --node <node>             # instance llama-server-<node> on that node
./setup.sh --instance <name> --node <node>
./uninstall.sh --node <node>         # removes that instance only
```

`config.<instance>.env` (gitignored), when present, is read after `config.env` and holds settings for that instance
only, e.g. another `LLM_MODEL_HF` or `LLM_PORT`.

On an ephemeral node (`../agent-node/join.sh --ephemeral`, such as a workstation that is not always on), the instance:

- tolerates the node's taint, and keeps its model files in a directory on the node (`LLM_HOST_MODEL_DIR`, default
  `/var/lib/gucef/llm-models`); the node has no Longhorn storage.
- listens on `LLM_PORT` of the node itself (hostPort): `http://<node>:8080`, also `http://localhost:8080` on that
  machine. Inside the cluster it is the ClusterIP service `llama-server-<node>.llm`.
- starts whenever the node is up. When the machine shuts down, it is stopped cleanly; clients then see it as
  unreachable.

`setup.sh --node` works while the node is off too: the instance starts once the node is up.

A node with an NVIDIA GPU that joins (a machine of the lab link) gets its instance by itself: the timer of
`mcp/cluster.sh` runs `setup.sh --node <node> --no-wait` for every GPU node without an instance, once the node advertises
its GPU. Not for a node labelled `gucef.org/llm=false` (`LAB_LLM=false` on that machine), nor with `LLM_AUTO_NODES=false`.

## Model selection

Unless `LLM_MODEL_HF` is set, the model is chosen from the hardware:

| Condition | Model | Size |
|---|---|---|
| VRAM + LLM pod memory limit >= 32 GiB | `unsloth/Qwen3.6-35B-A3B-GGUF:Q4_K_M` | 22 GB |
| VRAM >= 7 GB or memory limit >= 12 GiB | `unsloth/Qwen3.5-9B-GGUF:Q4_K_M` | 5.7 GB |
| otherwise | `unsloth/Qwen3.5-4B-GGUF:Q4_K_M` | 2.7 GB |

The memory limit defaults to 50% of the node's allocatable memory.
`llama-server --fit` places as many layers as fit on the GPU, keeping `LLM_VRAM_RESERVE_MIB` free. For mixture-of-experts
models (Qwen3.6-35B-A3B) the expert weights that do not fit stay in system RAM.

## API

`setup.sh` prints the URL. The service listens on `LLM_PORT` (default 8080) of the node IP.

| API | Base URL | Endpoints |
|---|---|---|
| OpenAI compatible | `http://<node-ip>:8080/v1` | `/chat/completions`, `/completions`, `/models`, `/embeddings` |
| Anthropic compatible | `http://<node-ip>:8080` | `/v1/messages`, `/v1/messages/count_tokens` |
| Health / Prometheus metrics | `http://<node-ip>:8080` | `/health`, `/metrics` |

Model name: `LLM_MODEL_ALIAS`; by default the model in lower case without owner, quantization and `-GGUF`, e.g.
`unsloth/Qwen3.6-35B-A3B-GGUF:Q4_K_M` is served as `qwen3.6-35b-a3b`. The server reports it in `/props` and
`/v1/models`; clients use it to tell servers with different models apart.

Authentication: set `LLM_API_KEY` in `config.env`. Clients send `Authorization: Bearer <key>` or `x-api-key: <key>`.
Without a key the API is open to anyone who can reach the port: keep it LAN-only, do not port-forward it.

## Resources and storage

- CPU and memory limits default to 50% of the node (`LLM_CPU_LIMIT`, `LLM_MEMORY_LIMIT`).
- PriorityClass `gucef-low-priority`: under resource pressure the LLM pod is evicted before other services.
- Model files are re-downloadable and stored on the scratch class `longhorn-jbod`. If that class does not exist,
  the cluster default StorageClass is used. Override with `LLM_STORAGE_CLASS`.

## Clients

All clients need the server URL, plus the API key if one is set.

### Claude Code against the local model: `clients/local-agent.sh` / `clients/local-agent.ps1`

Runs a task headless with Claude Code using the local model. The agent can read and edit files, not run commands.
The script reads the server's context size from `/props` and passes it to Claude Code as
`CLAUDE_CODE_AUTO_COMPACT_WINDOW`. Claude Code requires at least 100000 tokens, so the server's `LLM_CTX_SIZE`
must be 100000 or more (default 131072).

```bash
export LOCAL_LLM_URL=http://<node-ip>:8080
export LOCAL_LLM_API_KEY=<key>          # if set on the server
./clients/local-agent.sh -C ~/src/myrepo "Fix the indentation in src/foo.cpp to match the rest of the file"
git -C ~/src/myrepo diff
```

```powershell
$env:LOCAL_LLM_URL = "http://<node-ip>:8080"
.\clients\local-agent.ps1 -Dir C:\src\myrepo "Fix the indentation in src\foo.cpp to match the rest of the file"
```

### OpenHarness against the local model, in a container: `clients/openharness-agent.sh`

Runs a task headless with [OpenHarness](https://github.com/HKUDS/OpenHarness) (`openharness-ai`, pinned with all its
packages in `clients/openharness/requirements.lock`) using the local model over its OpenAI-compatible API. It runs in a
container only, so it needs docker, usable by the user (which amounts to root unless docker runs rootless), and python3.

```bash
./clients/openharness-install.sh            # builds the image; nothing else is installed on the machine
export LOCAL_LLM_URL=http://<node-ip>:8080
export LOCAL_LLM_API_KEY=<key>              # if set on the server; it stays outside the container
./clients/openharness-agent.sh -C ~/src/myrepo "Fix the indentation in src/foo.cpp to match the rest of the file"
OPENHARNESS_ALLOW_SHELL=true ./clients/openharness-agent.sh -C ~/src/myrepo "Make the tests in tests/ pass"
```

By default the agent reads, searches and edits files. With `OPENHARNESS_ALLOW_SHELL=true` it also runs shell commands
in the container, with the tools of the image. The default image has Python only. For the build tools of a project,
build on an image that has them, and Python 3.10+ with venv or apt-get:

```bash
./clients/openharness-install.sh --base-image <image@sha256:digest>
```

Settings (memory, CPUs, time and turn limits, ...) are environment variables listed in the head of
`openharness-agent.sh`. OpenHarness gets no configuration on the machine: each task writes it inside its container
from `LOCAL_LLM_URL`, `LOCAL_LLM_MODEL` and the context size the server reports.

| The container | |
|---|---|
| Files | the directory of the task, read-write at the same path; nothing else of the machine. A home directory, `/` and system directories are refused |
| Read-only in it | every `.git` and bare repository, `.claude`, `.vscode`, `.mcp.json`, `.envrc`, `.githooks`, and the files and hook directories the git configuration refers to. One that appears during a task is renamed to `*.quarantined-<id>` and the task fails (exit 4), also when another program made it meanwhile |
| Network | none. Chat completion requests go through a unix socket to the script on the machine, which passes only `/v1/chat/completions` on to `LOCAL_LLM_URL` and adds the key |
| Privileges | the invoking user, no capabilities, `no-new-privileges`, read-only root file system, no docker socket |
| Limits | memory, CPUs, processes, time and model turns; not the disk space it fills in the directory |

What it does not protect against: a container shares the kernel of the machine, it is not a virtual machine. The agent
can change or delete any other file of the directory, including ignored files that `git status` does not show. Build
files, scripts and test code it wrote run with all rights of the user once they are built or run outside the container:
read them first. The model and its server see whatever is in the directory, secrets stored there included. When the
client script is killed with `SIGKILL`, the container ends but the check of the directory does not run.

### TrueForge against the local model, in a container: `clients/trueforge-agent.sh`

[TrueForge](https://github.com/truefoundry/trueforge) is an open source agent harness, a self-hosted alternative to
managed agent services: it runs the agent loop, sessions and tools behind an HTTP API and a chat UI. Here it runs in its
[local mode](https://trueforge.dev/quickstart) (one process, SQLite) in a container, with the local model as a
`custom` (OpenAI-compatible) model provider. The version is pinned with all its npm packages and their integrity hashes
(`clients/trueforge/package-lock.json`); no install scripts of packages run, and the base image is named by digest.
Like OpenHarness it needs docker, usable by the user (which amounts to root unless docker runs rootless), and python3.

```bash
./clients/trueforge-install.sh              # builds the image; nothing else is installed on the machine
export LOCAL_LLM_URL=http://<node-ip>:8080
export LOCAL_LLM_API_KEY=<key>              # if set on the server; it stays outside the container
./clients/trueforge-agent.sh -C ~/src/myrepo "Fix the indentation in src/foo.cpp to match the rest of the file"
TRUEFORGE_ALLOW_SHELL=true ./clients/trueforge-agent.sh -C ~/src/myrepo "Make the tests in tests/ pass"
```

Each task starts a TrueForge server of its own in its container, creates a session with an inline agent through its API
(`POST /api/v1/sessions`, then `POST /api/v1/sessions/{id}/turns`) and ends with that turn: the state of the turn
decides the exit code (0 done with an answer, 1 failed, 2 turn limit, 4 the directory needs a check, 124 time limit,
143 stopped). A turn that ends in an error, waits for a person, or has no answer is a failure. Delegated tasks do not
use the server of the chat UI below, and do not show up in it: that server has no login and runs on, so a repository
handed to it would be open to everybody who reaches it.

TrueForge runs code and files in a "sandbox" it gets from a provider (the external service Daytona, or in local mode one
of its own built on bubblewrap, which the image does not have). None is configured. The agent gets its file tools from
a small MCP server in the same container (`clients/trueforge/tools.mjs`): `read_file`, `write_file`, `edit_file`,
`glob`, `grep`, which act below the directory of the task only, and `bash` when `TRUEFORGE_ALLOW_SHELL=true`. Skills and
Code Mode of TrueForge need a sandbox provider and are not available; web search, memory and subagents are off for
delegated tasks. With `TRUEFORGE_MCP=true` and the `TRUEFORGE_MCP_*` variables of
[clients/sandbox/mcpgate.py](clients/sandbox/mcpgate.py) a task also gets the read-only tools of MCP servers of the
host, limited to its directory.

`trueforge-agent.sh [-C <dir>] --question "<question>"` asks a question instead of delegating a task: the directory is
mounted read-only and the agent has `read_file`, `glob` and `grep` only, within `TRUEFORGE_QUESTION_MAX_TURNS` (30) and
`TRUEFORGE_QUESTION_TIME_LIMIT` (300 s); the MCP server `gucefMcpLocalLlm` uses this mode for its `ask_local_llm`. Any
agent run, a task or a question, stops when the same tool call fails three times in a row.

The container has the restrictions of the table above for OpenHarness: they share `clients/sandbox/`. The same limits
apply. In addition, with the shell enabled a command can reach the TrueForge server of its task, so the reported result
is no more trustworthy than the model; the check of the directory runs outside the container. The default image has
Node only; for the build tools of a project build on an image that has them (bash, grep, a glibc at least as new as
that of Debian bookworm; the Node TrueForge runs on is added to it, outside the `PATH` of the agent's commands):

```bash
./clients/trueforge-install.sh --base-image <image@sha256:digest>
```

Nothing is reported anywhere: error reporting (Sentry) is off, and a task container has no network.

### TrueForge chat UI: `clients/trueforge-ui.sh`

> **TrueForge has NO LOGIN in local mode. Whoever reaches its address is its administrator:** every user and every
> process of the machine it is served on, and everybody on the network when you serve it on another address than
> loopback. It can read all chats stored in it, change its settings and run its agents.

```bash
export LOCAL_LLM_URL=http://<node-ip>:8080  # without it: http://localhost:8080
./clients/trueforge-ui.sh                   # until stopped; open http://127.0.0.1:38790/
```

As a service that starts with the machine: `MCP_TRUEFORGE=true` and `MCP_TRUEFORGE_UI=true` in
[mcp/config.env](mcp/README.md#trueforge). From another machine, keep it on loopback and forward the port:
`ssh -L 38790:127.0.0.1:38790 <machine>`.

How the [Quickstart](https://trueforge.dev/quickstart) of TrueForge maps onto this:

| Quickstart | Here |
|---|---|
| `npx @truefoundry/trueforge` | `trueforge-ui.sh`: the pinned version in a container, with its database kept in `~/.local/state/gucef-trueforge/data` |
| `http://localhost:8790` | `http://127.0.0.1:38790/` (`TRUEFORGE_UI_PORT`): 8790 is the port of the MCP service `gucef-mcp` on every node |
| Settings, Models, add a custom provider with base URL, key, model id and context length | done by itself: provider `local-llm`, model `local-llm/local`, with the model name and context size the server reports in `/props`. It follows a model switch (`model.sh use`) within half a minute of the server being up again. Nothing to type, and no `host.docker.internal`: requests go through a unix socket to the script, which sends them to `LOCAL_LLM_URL` and adds the key |
| Connectors (MCP servers) | the MCP servers of the node (local LLMs, lab CI) through a gate on the host, as the managed agent `local-operator`: [mcp/README.md](mcp/README.md#mcp-servers-in-trueforge). Other remote servers only with `TRUEFORGE_UI_NETWORK=bridge`; TrueForge's own guard refuses addresses of private networks |
| Web search | only with `TRUEFORGE_UI_NETWORK=bridge` |
| Sandbox provider (Daytona), skills | none. The agent `local-assistant`, made once, has the file tools on a scratch workspace (`~/.local/state/gucef-trueforge/workspace`) and asks for approval before it writes; the shell tool with `TRUEFORGE_UI_ALLOW_SHELL=true` |
| Build and save agents, sessions, schedules, API and TypeScript SDK | as TrueForge offers them, on the same address (`/api/v1/docs`) |

| The UI container | |
|---|---|
| Served | by the script on `127.0.0.1` (IPv4 loopback). Requests whose `Host` or `Origin` names another site are refused, which keeps web pages open in your browser out. Another address (`TRUEFORGE_UI_BIND`) only together with `TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN=true`; there is no TLS |
| Files | its database and the scratch workspace; nothing else of the machine. Treat what agents put in the workspace, links included, as untrusted |
| Network | none besides the LLM server (`/v1/chat/completions`, and the model name and context size) and, when configured (`TRUEFORGE_UI_MCP_*`, see [clients/sandbox/mcpgate.py](clients/sandbox/mcpgate.py)), the gate to the MCP servers. `TRUEFORGE_UI_NETWORK=bridge` gives it the network of a docker container, other machines of the LAN included |
| Shell | off. When on, only without network; a command can reach the TrueForge server in the container and with it everything stored there, approvals included |
| Browser | a Content-Security-Policy keeps the page from loading anything from elsewhere (its web font from Google is not fetched) |

Settings are environment variables listed in the head of `trueforge-ui.sh`. A user of the machine can remove the data by
deleting the directory while the UI is stopped.

### Claude Code tools: MCP server `gucefMcpLocalLlm`

`tools/gucefMcpLocalLlm` in the GUCEF repository is an MCP server that lets Claude Code hand work to the local LLMs:
delegate tasks to `local-agent.sh` or, when enabled, `trueforge-agent.sh` (then the default) and `openharness-agent.sh`, digest build and test output, ask
questions about files. `setup.sh` and
`agent-node/join.sh` install it on the node as the service `gucef-mcp` ([mcp/README.md](mcp/README.md)). Its tools,
options, and how to build and register it by hand:
[tools/gucefMcpLocalLlm/README.md](../../../tools/gucefMcpLocalLlm/README.md).

### Claude token usage: `clients/claude-token-usage.py`

Totals of where the Claude tokens of a machine go, from the Claude Code transcripts (`~/.claude/projects` unless folders
are named), to compare the spend before and after a change to the local LLM tools: tokens per model, turns by activity
(explore, build, edit, delegate, subagent, prose) with their cost in token units, local model turns and the calls of the
local-llm tools. The result holds numbers and tool and program names only. Python 3.8+, standard library only.
`clients/claude-token-usage.py --days 7 --out after.json`, then
`clients/claude-token-usage.py --compare before.json after.json`.

### OpenAI-compatible tools (opencode, Continue, aider, Open WebUI, Home Assistant)

Configure an OpenAI-compatible provider with base URL `http://<node-ip>:8080/v1`, model `<model name>` (see `/v1/models`) and the API key (any
non-empty value when no key is set). Example `opencode.json`:

```json
{
  "$schema": "https://opencode.ai/config.json",
  "provider": {
    "local": {
      "npm": "@ai-sdk/openai-compatible",
      "name": "Local LLM",
      "options": { "baseURL": "http://<node-ip>:8080/v1", "apiKey": "{env:LOCAL_LLM_API_KEY}" },
      "models": { "qwen3.6-35b-a3b": { "name": "Qwen3.6 35B A3B" } }
    }
  },
  "model": "local/qwen3.6-35b-a3b"
}
```

## Operations

```bash
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml logs -f -n llm deploy/llama-server   # load / download progress
curl http://<node-ip>:8080/v1/models
./uninstall.sh                  # keeps downloaded models
./uninstall.sh --delete-models  # removes everything
```

To switch models, set `LLM_MODEL_HF` in `config.env` and re-run `setup.sh`. Downloaded models stay in the PVC.

## Benchmark checklist

Compare candidate models on representative tasks before changing the default:

1. Run 5–6 real tasks per model via `local-agent.sh`: formatting fixes, include-guard fixes, a CMake file-list update, a rename.
2. Record per task: success (diff correct without manual fixes), wall time.
3. Record tokens/s and VRAM use: the `llama-server` log prints timings per request, and `nvidia-smi` shows VRAM.
