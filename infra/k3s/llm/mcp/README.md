# MCP service `gucef-mcp`

Every node of the cluster runs the MCP server `gucefMcpLocalLlm` (see [../README.md](../README.md#claude-code-tools-mcp-server-gucefmcplocalllm))
as the systemd service `gucef-mcp`, for as long as the node is up. Any Claude session can use it:

| Client | URL |
|---|---|
| Claude Code on the node | `http://127.0.0.1:8790/mcp` |
| Claude Code on another machine | `https://<node>:8791/mcp` |

Both need the lab MCP token, `/var/lib/gucef-mcp/lab-token`, the same on every node (until it is there, a node
uses a token of its own, `/var/lib/gucef-mcp/token`). The tools work on the node: paths are paths
of that node and commands run there, as the user the service runs as. The server says so in its instructions.

## Setup

Nothing to do by hand on the nodes:

- `llm/setup.sh` (on a server) installs the service on the server and brings the cluster side up to date
- `lablink/install.sh` (on a server) does the same, and `cluster.sh` installs the timer `gucef-mcp-cluster`, which
  runs it again within 2 minutes when nodes or LLM servers change
- `agent-node/join.sh` installs the service on a machine that joins; the timer then gives it its certificate and the
  LLM servers

The service runs as the user that ran `sudo`. To install or update it alone:

```bash
sudo llm/mcp/install.sh            # on the node, from the user the service runs as
sudo llm/mcp/cluster.sh            # on a server: certificates and LLM servers for all nodes
```

| Script | Runs on | What it does |
|---|---|---|
| `install.sh [--user NAME] [--skip-tests] [--prebuilt DIR] [--upgrade]` | every node, as root | builds the checkout it is in (`/var/lib/gucef-mcp/build`), runs the tests, installs the server stripped in `/opt/gucef-mcp/<version>`, sets up and (re)starts the service, registers it with Claude Code of the user as `local-llm`. Without a checkout (package `gucef-k3s-scripts`, see [../../cluster-node-installation-media/README.md](../../cluster-node-installation-media/README.md)) it installs the files of the package `gucef-mcp` instead of building |
| `uninstall.sh [--purge]` | the node, as root | removes the service and the TrueForge UI service; `--purge` also `/var/lib/gucef-mcp` (the data of TrueForge included) and the images of OpenHarness and TrueForge |
| `cluster.sh [--if-changed]` | a server, as root | the certificate authority, a certificate per node, the list of LLM servers, the model catalogue, and the DaemonSet that copies them to each node; installs the timer `gucef-mcp-cluster` that runs it with `--if-changed` every 2 minutes (only when nodes, LLM servers, active models, profiles, benchmark records or the scripts changed, and once a day) |
| `catalogue.py --llm-dir DIR --out FILE` | run by `cluster.sh` | writes the model catalogue; only reads the cluster |
| `profiles.sh`, `profiles.py` | run by `cluster.sh` | the MCP profiles of applications: tokens, server certificates, Secrets and the profile files of the nodes, see [Profiles of applications](#profiles-of-applications) |

`install.sh` is idempotent: it installs and restarts only when the build or the settings differ. A failing build or
test keeps the installed version. Restarting ends work that runs on the service at that moment. Settings:
`config.env` next to the script, or `/etc/gucef-mcp/settings.env` without a checkout ([config.env.example](config.env.example)): ports, the commands `run_and_digest` may
run, the preferred model, model switching, OpenHarness, TrueForge, the Claude Code registration.

The coding agent behind `delegate_to_local_llm` runs a `claude` command, and the registration needs one too. Both
look for it on the `PATH` of the service user, which includes `~/.local/bin`. A user who has Claude Code only as an
editor extension (VS Code, Cursor, Windsurf) has none, so `install.sh` writes a small wrapper `~/.local/bin/claude`
that runs the newest `anthropic.claude-code-*` binary of those extensions; it is marked `# gucef-mcp: claude command`
and `uninstall.sh` removes it. A `claude` command that exists already is never replaced.

## TrueForge

[TrueForge](https://github.com/truefoundry/trueforge) as a coding agent of the delegate tools, and as their default once
installed, and optionally its chat UI. Off unless set in `config.env`:

```bash
MCP_TRUEFORGE=true
#MCP_TRUEFORGE_ALLOW_SHELL=true                # shell commands in the sandbox, to build and test
#MCP_TRUEFORGE_BASE_IMAGE=<image@sha256:...>   # the build tools of the sandbox
#MCP_DEFAULT_AGENT=claude-code                 # another default agent
#MCP_TRUEFORGE_UI=true                         # the chat UI, service gucef-trueforge. NO LOGIN
#MCP_TRUEFORGE_UI_MCP_DIRS=/path/to/repository # what its MCP tools may be told about, see below
```

It is opt in because installing it builds an image of several hundred MB from third party packages, needs a service user
that can use docker, and changes which agent a task without `agent` runs. With `MCP_TRUEFORGE=true`, `install.sh` builds
the image of [../clients/trueforge-agent.sh](../clients/trueforge-agent.sh) as the service user (log:
`/var/lib/gucef-mcp/logs/trueforge.log`); when docker, python3 or the image is missing, it warns and the other agents
stay as they are. The package `gucef-mcp` does not include it.

> **The chat UI has NO LOGIN.** With `MCP_TRUEFORGE_UI=true` the service `gucef-trueforge` serves it, as the service
> user, on `http://127.0.0.1:38790/`: every user and process of the node controls it. Keep it on loopback and reach it
> with `ssh -L 38790:127.0.0.1:38790 <node>`. It is not part of the HTTPS listener and does not take the MCP token.

Its data is in `/var/lib/gucef-mcp/trueforge`. It uses the LLM servers of the endpoints file (the first that answers),
without that file `http://localhost:LLM_PORT` of `../config.env`.

```bash
systemctl status gucef-trueforge
journalctl -u gucef-trueforge -f
```

What the sandboxes allow and do not protect against:
[../README.md](../README.md#trueforge-against-the-local-model-in-a-container-clientstrueforge-agentsh). Everyone who holds
the MCP token can start tasks, with shell commands inside the sandbox when those are allowed.

## MCP servers in TrueForge

The chat UI uses this MCP server and the [CI one](../../ci/mcp/README.md) of the node. Setup, in this order or the
other:

```bash
sudo infra/k3s/ci/mcp/install.sh     # with MCP_TRUEFORGE_UI=true set: also the local HTTP server of gucefMcpCi
sudo infra/k3s/llm/mcp/install.sh
```

In the UI, the agent `local-operator` has the servers `gucef-llm` and `gucef-ci`. It is managed: the UI keeps it as the
host offers the tools, so changes made to it do not stay. Other agents can add the two servers.

TrueForge reaches MCP servers by URL only (streamable HTTP or SSE); it starts no stdio servers. `gucefMcpCi`, which
Claude Code starts over stdio, therefore also runs as the service `gucef-ci-mcp` on `127.0.0.1:38791`.

The container of the UI has no network. It talks to a unix socket that [../clients/sandbox/mcpgate.py](../clients/sandbox/mcpgate.py)
serves on the host, which

- adds the bearer token of the server, so that no token enters the container,
- passes MCP only (`initialize`, `ping`, `tools/list`, `tools/call` and their notifications), to the configured URL only,
- offers the tools of the table below and refuses every other call, including tools it does not know and arguments it
  does not know,
- accepts paths only below `MCP_TRUEFORGE_UI_MCP_DIRS`, after links are followed.

| Tool | Offered | What it can do |
|---|---|---|
| `local_llm_status`, `list_local_models` | by default | reads the state of the LLM servers and the model catalogue |
| `ask_local_llm` | by default, once a directory is allowed | reads files below the allowed directories |
| `ci_resolve_repo`, `ci_describe` | by default; `repo_dir` needs an allowed directory | reads remotes and CI files |
| `ci_status`, `ci_report`, `ci_job_details`, `ci_images`, `ci_release_status` | by default | reads runs, logs, images, releases |
| `ci_submit` | `MCP_TRUEFORGE_UI_MCP_ENABLE`, with approval | sends a working tree of an allowed directory (or a published commit) to the CI |
| `ci_cancel`, `ci_cleanup` | enable, with approval | stops runs, removes scratch branches and reports |
| `ci_deploy`, `ci_rollback` | enable, with approval; needs the scope `deploy` | changes what runs on the cluster |
| `switch_local_model` | enable, with approval; needs `MCP_ALLOW_SWITCH=true` | restarts the model server TrueForge runs on; `force` and `allow_download` are refused |
| `delegate_to_local_llm`, `delegate_batch` | enable and an allowed directory, with approval | a sandboxed agent (`trueforge` or `openharness`, never `claude-code`) edits files of the directory |
| `run_and_digest` | enable and an allowed directory, with approval | runs a command of `MCP_ALLOW_COMMANDS` on the host as the service user |

Paths in `repo_dir`, `working_dir`, `base_dir` and `paths` are paths of the node, not of the workspace of the UI, which
cannot see them. They must be absolute (`paths` may be relative to `base_dir`), below an allowed directory, without a
hidden file or directory below it, without wildcards, and a directory may not belong to a git working tree that starts
above the allowed directories.

> **Limits.** The UI has NO LOGIN: every user and process that reaches it can use every offered tool, including reading
> the files below the allowed directories through `ask_local_llm` (secrets in files that are not hidden included).
> **Approval is no protection against them**: TrueForge asks before a call of a changing tool in `local-operator` and in
> agents with its default approval settings, but whoever controls the UI or its API can approve, allow a tool for a
> whole session, or make an agent without approvals. It protects against a model that calls a tool on its own. What is
> not enabled in `config.env` cannot be called by anyone through the UI. `run_and_digest` is a shell of the service user
> in all but name: build tools run what their arguments and files say, and its command and arguments are not limited to
> the allowed directories. With `MCP_TRUEFORGE_UI_ALLOW_SHELL=true` no changing tool is offered. Whatever a tool
> returns (CI logs, file contents) goes to the model and is stored in the chat history.

`MCP_TRUEFORGE_AGENT_MCP=true` gives delegated TrueForge tasks the read-only tools, limited to the directory of the task.
They are never offered a tool that delegates or changes anything, so a delegated task cannot delegate again. The
`claude-code` agent runs with `--strict-mcp-config` and no MCP server.

### Tests

| What | How |
|---|---|
| the gate against fake and real MCP servers, `trueforge-ui.sh` with a fake docker | `gucefMcpLocalLlm_TestApp` with `LOCAL_TRUEFORGE_SCRIPT=<checkout>/infra/k3s/llm/clients/trueforge-agent.sh`; `gucefMcpCi_TestApp` with `MCPGATE_SCRIPT=<checkout>/infra/k3s/llm/clients/sandbox/mcpgate.py`. `install.sh` of each sets these |
| TrueForge in its real container: registration, approval, what the container reaches, delegated tasks, questions (read-only) | the same test application with `TRUEFORGE_TEST_IMAGE` (`install.sh` sets it when it built the image), or `python3 tests/gucefMcpLocalLlm_TestApp/scripts/e2e_trueforge_mcp.py infra/k3s/llm/clients build [<gucefMcpLocalLlm> [<gucefMcpCi>]]` |
| both `install.sh` and `uninstall.sh` on a fresh machine, client and gateway node, in a throwaway container | `python3 tests/gucefMcpLocalLlm_TestApp/scripts/test_mcp_install.py` (needs docker; builds what it installs). `--from-source`: on a bare machine that gets its packages, builds and tests the checkout |

## OpenHarness as a second agent

Off by default. Set in `config.env` and run `install.sh` again:

```bash
MCP_OPENHARNESS=true
#MCP_OPENHARNESS_ALLOW_SHELL=true               # shell commands in the sandbox, to build and test
#MCP_OPENHARNESS_BASE_IMAGE=<image@sha256:...>  # the build tools of the sandbox
```

`install.sh` builds the image of [../clients/openharness-agent.sh](../clients/openharness-agent.sh) as the service user
(log: `/var/lib/gucef-mcp/logs/openharness.log`); the delegate tools then take `agent=openharness`, and
`local_llm_status` reports whether it is ready. The service user has to be able to use docker already: `install.sh`
does not add anyone to the group `docker`, which amounts to root on the machine, and leaves the agent off with a
warning when docker, python3 or the image is missing. The package `gucef-mcp` does not include it.

What the sandbox allows and what it does not protect against:
[../README.md](../README.md#openharness-against-the-local-model-in-a-container-clientsopenharness-agentsh). Everyone who
holds the MCP token can start tasks, with shell commands inside the sandbox when those are allowed. `delegate_batch`
runs one container per task at the same time, each with the memory and CPU limit of `config.env`. Images of earlier
builds stay (`docker image ls gucef-openharness-agent`); `uninstall.sh --purge` removes them all.

## What the cluster gives each node

`cluster.sh` keeps in namespace `gucef-mcp`, and DaemonSet `gucef-mcp-sync` copies to `/var/lib/gucef-mcp` of each
node (owned by the service user), within a minute of a change:

| File | From | Used for |
|---|---|---|
| `tls/tls.crt`, `tls/tls.key` | Secret `gucef-mcp-tls`: a certificate for the node's name, host name and address, valid 2 years, renewed by `cluster.sh` 60 days before it expires | HTTPS; the server reads them again when they change |
| `tls/ca.crt` | Secret `gucef-mcp-ca`: the authority, made once | what clients on other machines trust |
| `endpoints` | ConfigMap `gucef-mcp-endpoints`: the LoadBalancer address of each LLM instance, and node address and host port of instances on ephemeral nodes | the LLM servers; the server reads the file again when it changes |
| `llm-api-key` | `LLM_API_KEY` of `llm/config.env` | when the LLM servers require a key |
| `model-catalogue.json` | ConfigMap `gucef-mcp-catalogue`, see below | `list_local_models`, `switch_local_model`, the rates of `local_llm_status` |
| `lab-token` | Secret `gucef-mcp-llm`: made once | the bearer token every node's MCP service accepts; the service restarts once to take it |
| `mcp-nodes` | ConfigMap `gucef-mcp-endpoints`: every node with its HTTPS endpoint | `gucefLabLink`, which registers them with Claude Code of the machines of the lab |

Until a node has its certificate the service listens on the local port only; it starts HTTPS by itself once the
certificate is there (`gucef-mcp-tls.path`). Namespace `gucef-mcp` holds the keys of all nodes: whoever can read
Secrets there, or is root on a node, can read them.

## Models: catalogue, token rates, switching

The model catalogue holds per LLM instance (deployment `llama-server*` of namespace `llm`): its node, GPUs and VRAM,
the model profile, engine and model it serves, every model profile with whether it fits the node
(`llm/setup.sh --list-models --json`, see [../README.md](../README.md#swapping-models)), whether its model files
count as downloaded, and the measured token rates. `list_local_models` shows it, together with what each server
answers at that moment. It reaches the nodes within a few minutes of a change.

Token rates are measured by hand, on a ready instance that is otherwise idle:

```bash
llm/benchmark.sh                          # the main instance
llm/benchmark.sh --node <node>            # the instance of a node
llm/benchmark.sh --instance <name> --dry-run
```

It reads a prompt of a few thousand tokens and generates a few hundred, and keeps the prompt reading and generation
rates with date, token counts and engine build in ConfigMap `llm/llm-benchmarks`, one record per node, instance,
profile and engine. A combination without a record is shown as not measured.

A profile counts as downloaded on an instance when the catalogue saw it served and ready there, or it was measured
there, with the same engine, since the model storage of the instance was made. Files downloaded before the catalogue
existed are only known for the profiles served or measured since; for others `switch_local_model` asks for
`allow_download`.

### Switching from an MCP service

Off by default. On a server node set in `config.env` and run `install.sh` again:

```bash
MCP_ALLOW_SWITCH=true
```

`switch_local_model(instance, profile)` of that node's service then runs `llm/model.sh use` of the checkout
`install.sh` ran from, as the service user: use the checkout the LLM servers were deployed from, since its
`config*.env` and `models.local/` apply. The user has to read those and the kubeconfig
(`MCP_SWITCH_KUBECONFIG`, default `/etc/rancher/k3s/k3s.yaml`), which gives full access to the cluster; `install.sh`
gives nobody access, it warns and leaves switching off when something is missing. Everyone who holds the MCP token can
then switch models. The node is labelled `gucef.org/mcp-switch=true`, which the other services name when asked to
switch.

Only profiles of the catalogue that fit the instance are accepted. Without `force` a server with busy request slots,
one that cannot be asked, or one that is switched off is left alone; without `allow_download` a profile not known to
be downloaded is. One switch runs at a time per MCP service. It ends when the server is ready (the timeout is
`--switch-timeout`, 7800 s); a switch that is cancelled or times out has usually changed the cluster already. The
full output is in `/var/lib/gucef-mcp/logs/commands/switch-*.log`.

## A machine with Claude sessions

The server reads and edits paths of the machine it runs on, so a server on another machine is of no use for the code of
this one. Every machine where Claude sessions work on code runs the service itself, pointed at the model server:

- The service user can use docker, `config.env` has `MCP_TRUEFORGE=true`, and `install.sh` builds the TrueForge image.
- The LLM servers are those of `/var/lib/gucef-mcp/endpoints`. A node of the cluster gets the file from `cluster.sh`; on
  any other machine write it by hand, one URL per line.
- `local_llm_status` lists `trueforge` as `ready: image ..., question mode`. Without it `ask_local_llm` answers from
  named files only, which is wrong for questions about a whole repository.
- Clients that declare the MCP tasks extension get long agent runs as tasks, see
  [the server](../../../../tools/gucefMcpLocalLlm/README.md#tasks); every other client waits for the call.
- `delegate_to_local_llm` takes `verify` (build and test commands run in the sandbox after the agent) with
  `MCP_TRUEFORGE_ALLOW_SHELL=true` and an image with the toolchain, see `config.env.example`.
- Over HTTP a client ends a request after 60 s unless the `timeout` (milliseconds) of the server in its configuration
  is higher: set it above `--timeout` of the server (900 s unless configured). Progress notifications do not extend it.

## Profiles of applications

A profile lets an application give an agent task (`run_agent_task`, see [../README.md](../README.md#claude-code-tools-mcp-server-gucefmcplocalllm))
the MCP tools of that application, and nothing else. The application declares it; `cluster.sh` provisions it.

An application declares a profile with a ConfigMap in its own namespace, labelled `gucef.org/mcp-profile: "true"`, key
`profile.json`: the keys of a profile file (see the header of `../clients/sandbox/mcpgate.py`) except `upstream`, plus
the `service` (a Service of the same namespace), its `port` and the `path` of the MCP endpoint:

```yaml
apiVersion: v1
kind: ConfigMap
metadata:
  name: gucef-mcp-profile-investment-research
  namespace: investment
  labels:
    gucef.org/mcp-profile: "true"
data:
  profile.json: |
    { "name": "investment-research", "service": "investment-research-mcp", "port": 47204, "path": "/mcp",
      "tools": { "get_status": { "maxCalls": 3 }, "add_note": { "maxCalls": 10 } },
      "maxCalls": 80, "timeLimitSeconds": 2400, "maxTurns": 80 }
```

The name is at most 40 characters of `a-z`, `0-9` and `-`. Every run of `cluster.sh` (the timer, within 2 minutes of a change
of the ConfigMap or of the cluster IP of the Service) for every such ConfigMap:

1. checks it. A ConfigMap that is not valid, names a Service or port that does not exist in its namespace, uses a name
   that another ConfigMap owns, or would collide with a Secret this mechanism did not make, is skipped with the reason in
   the journal of `gucef-mcp-cluster`; nothing of it is provisioned, and what was provisioned before stays as it was
2. makes `upstream-token` and `caller-token` (32 random bytes, base64url) once and keeps them; they never rotate by
   themselves. To rotate, delete the Secret `gucef-mcp-profile-<name>` of namespace `gucef-mcp` and the one of the
   application: the next run makes new tokens
3. issues a server certificate from the lab CA for the Service (names: the cluster IP, `<service>.<namespace>.svc`,
   `<service>.<namespace>.svc.cluster.local`), renewed like those of the nodes
4. writes the Secret `gucef-mcp-profile-<name>` into the namespace of the application, with the keys `upstream-token`
   (what the application accepts from the gate), `caller-token`, `tls.crt`, `tls.key`, `ca.crt`, `allowed-hosts` (the names
   of the certificate, one per line) and `mcp-urls` (one line per profile node: its name and the HTTPS URL of its
   `gucef-mcp`, for the application as a client). The lab MCP token is never in it
5. has the DaemonSet `gucef-mcp-profiles` put `profile.json` (with the resolved `https://<cluster IP>:<port><path>` and the
   CA of `/var/lib/gucef-mcp/tls/ca.crt`), `upstream-token` and `caller-token` in `/var/lib/gucef-mcp/profiles/<name>/` of
   the profile nodes only (directories 0700, files 0600, owned like `/var/lib/gucef-mcp`)

The profile nodes are the nodes with the label `node-role.kubernetes.io/control-plane`, where the `gucef-mcp` the
applications of this lab call runs. `MCP_PROFILE_NODE_LABEL` in `llm/mcp/config.env` of the master names another node
label, as `key` (every node that has it) or `key=value`; a value that is no valid label falls back to the default.
`mcp-urls` lists exactly these nodes, and no node without the label has the tokens: the DaemonSet
`gucef-mcp-profiles-purge` runs on every other node, ephemeral ones included, and removes the profile directories made
there by an earlier delivery (those with the marker file below) within a minute. A node that gains or loses the label
follows by itself. When the profile Secrets cannot be listed, both DaemonSets stay as they are.

A ConfigMap that is deleted takes both Secrets and the directories on the nodes with it. Only what this mechanism made is
ever removed: its Secrets carry the label `gucef.org/mcp-profile-managed: "true"`, its directories on the nodes a marker file
`.gucef-mcp-managed`; a profile directory placed by hand is left alone.

Trust: creating a ConfigMap with that label needs cluster-admin-level rights in this lab, and the label is the approval of
the profile. A profile can reach only a Service of its own namespace, and only works where that Service accepts the issued
`upstream-token`. The caller token of a profile can call `run_agent_task` for that profile only. The tokens exist in the two
Secrets and in the files of the profile nodes, nowhere else; everyone who can read Secrets of namespace `gucef-mcp` or is
root on a profile node can read them.

The one manual step for the owner: update the GUCEF checkout on the master that `gucef-mcp-cluster.service` runs from, then
`sudo llm/mcp/install.sh` on each node for the new service build (it also creates `/var/lib/gucef-mcp/profiles`). The timer
does the rest, the move of the profiles to the profile nodes included.

### Files-only profiles and sources

A profile without `service`, `port`, `path` and `tools` names `sources` only: git repositories of the profile nodes that
a task gets a copy of, and no MCP server (see "Sources of a task" in
[tools/gucefMcpLocalLlm/README.md](../../../../tools/gucefMcpLocalLlm/README.md#sources-of-a-task)). It gets no server
certificate, and the Secret of its application holds `caller-token`, `ca.crt` and `mcp-urls` only. The chat hub
declares one, `chat-tasks` in namespace `matrix`, for `MATRIX_TASK_USERS` ([../../matrix/README.md](../../matrix/README.md)):

```json
{ "name": "chat-tasks", "sources": [ "gucef" ], "timeLimitSeconds": 1800, "maxTurns": 60 }
```

A source name means nothing until the gateway machine maps it to a repository, in `config.env` of this directory:

```bash
MCP_TASK_SOURCES="gucef=/absolute/path/to/repository"   # name=path pairs, separated by spaces
```

`install.sh` writes them to `/var/lib/gucef-mcp/task-sources.json` (service user only) and starts the service with
`--sources-file`; it checks that the service user can read each repository. Without `MCP_TASK_SOURCES` an existing
`task-sources.json` stays as it is, for a revision or paths other than the defaults. A task copies the committed files
of `HEAD`, never the working tree; what it changes is kept as a patch in
`/var/lib/gucef-mcp/logs/commands/agent-reviews/` and applied nowhere. To take a change: read the patch, then
`git apply <patch>` in the repository.

Tests (a stand-in `kubectl`, a throwaway CA, no cluster): `python3 -B -m unittest discover -s infra/k3s/llm/mcp -p 'test_*.py' -v`.

## Claude Code on another machine

`gucefLabLink` does this by itself on the machines of the lab: see [../../lablink/README.md](../../lablink/README.md).
By hand: copy `/var/lib/gucef-mcp/tls/ca.crt` and the lab token from a node. Node.js, and so Claude Code, takes additional
trusted authorities from `NODE_EXTRA_CA_CERTS`, which has to be set before `claude` starts (in the shell profile):

```bash
export NODE_EXTRA_CA_CERTS=$HOME/.config/gucef-mcp-ca.crt
claude mcp add --transport http worker-llm https://<node>:8791/mcp --scope user \
    --header "Authorization: Bearer <token>"
```

On Windows: `setx NODE_EXTRA_CA_CERTS C:\Users\<you>\.config\gucef-mcp-ca.crt`, then a new terminal.

## Operations

```bash
systemctl status gucef-mcp
journalctl -u gucef-mcp -f
sudo systemctl restart gucef-mcp
ls -l /opt/gucef-mcp            # installed versions, current -> the one in use
```

The ports must be reachable from the client machines: 8791/tcp (HTTPS). The local port listens on 127.0.0.1 only.
