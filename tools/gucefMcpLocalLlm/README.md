# gucefMcpLocalLlm

An MCP server built on GUCEF's MCP framework. It lets Claude Code hand work to local LLM servers (llama.cpp
`llama-server`, or any other OpenAI-compatible server), which saves Anthropic tokens. On the nodes of the k3s home
lab it runs as the systemd service `gucef-mcp`, which every Claude session of the node uses over HTTP and sessions
on other machines over HTTPS: see [infra/k3s/llm/mcp/README.md](../../infra/k3s/llm/mcp/README.md). Every tool
call of Claude re-reads the whole conversation, so the tools are built to do a whole job per call:


| Tool | What it does |
|---|---|
| `delegate_to_local_llm(repo_dir, task, verify?, scope?, max_attempts?, model?, agent?)` | Runs a coding [agent](#agents) on `repo_dir` and returns [what changed](#changes): done or failed, the checks, the changed files, flags, the last words of the agent, and the diff when it has at most `--max-diff-lines` lines |
| `delegate_batch(repo_dir, tasks[], scope?, max_parallel?, model?, agent?)` | Runs several such tasks in one call, in parallel on all free LLM servers, and returns per task how it ended and its last words, then the combined change and its flags |
| `run_and_digest(command, working_dir, timeout_seconds?)` | Runs an allowed build or test command (not through a shell) and returns the distinct errors and warnings with `file:line`, failed targets, failed tests and the test summary. Recognises GCC, Clang, MSVC, linkers, CMake, ninja, make, CTest, the GUCEF test framework and exceptions; when it recognises nothing in a failure, the local LLM explains the end of the output. The full output is kept in a log file. Only offered with `--allow-command` |
| `ask_local_llm(question, paths?, base_dir?, agentic?, deep?, model?)` | Answers a question about the code. `agentic` left out (the `--agentic-default` applies) or true: a sandboxed agent whose check reports `question mode` (`trueforge`) searches `base_dir` read-only and answers; `paths` are optional hints where to start. `agentic: false`: the model gets the files of `paths` (`path:START-END` for a line range) directly and answers with `file:line` citations, for a few named files and faster; `deep` (think first) applies only there. The last line says how it was handled: `(agent trueforge, read-only, 13 tool calls, 33s)` or `(direct, 1 file, 2550 lines, 12s)` |
| `local_llm_status()` | Reports every configured LLM server: reachable, model, context size, idle request slots; the models that are reachable; the agents, the default one, and whether `trueforge` and `openharness` are ready; with `--profiles-dir` the profiles, valid or invalid with the reason; the [agent runs and their queue](#concurrency); and with `--catalogue-file` the measured token rates of what they run |
| `list_local_models()` | Per LLM server instance of the model catalogue: node, GPUs and VRAM, model and engine loaded (per catalogue and as the server answers now), the model profiles that fit it and why others do not, whether their files are downloaded, measured token rates with their date, and whether it can be switched from this server. Only offered with `--catalogue-file` |
| `switch_local_model(instance, profile, force?, allow_download?)` | Changes the model profile an instance serves by running `--switch-command` and waits until it is ready. Without a switch command it says which MCP service can. Only offered with `--catalogue-file` |
| `run_agent_task(profile, task, agent?, model?, time_limit_seconds?)` | Runs one task of TrueForge in an empty scratch directory with the MCP tools of a [profile](#agent-tasks-with-a-profile) and returns its report, the calls per tool and how it ended. Only offered with `--profiles-dir` and `--trueforge-script` |

## Changes

The result of `delegate_to_local_llm`:

```
done|failed  agent=trueforge  attempts=2  time=6m40s  ended by: <what ended it>
server: <url>, <model>
VERIFY: <command> -> ok (<test summary>) ; ...        or the findings of the command that fails
CHANGES: 3 files, +142 -9
  <file> +a -b
FLAGS: none | <one line per kind>
AGENT SAYS (14 tool calls, 1 failed):
  <at most 8 lines>
diff: ...                                            when it is short
```

- **The change** is measured against the state of `repo_dir` before the run: the files are written as a tree object
  through an index file of the server's own, so a tree with uncommitted changes and untracked files shows only what the
  task changed, and no ref, file or index of the repository is touched. Files git ignores and new files in
  `common/bin/SANDBOX_*` are no part of it.
- **`verify`** (up to 8 shell commands) runs after the agent in the sandbox of TrueForge (`trueforge-agent.sh --run`: no
  network, only the directory), never on the machine itself; it needs TrueForge installed with
  `TRUEFORGE_ALLOW_SHELL=true`, whichever agent does the task. The commands run in order up to the first that fails; the
  agent then gets its errors and runs again, until the checks pass, `max_attempts` (default 2, at most 5) is reached or
  they fail the same way twice. The full output of a failing command is kept in `--log-dir`.
- **`scope`** lists globs of the files the task may change (`*` within a directory, `**` across directories).
- **Flags** are computed from the change without a model: files outside `scope`, generated build files edited,
  assertion or `try`/`catch` lines removed from test code, build files or scripts changed, more than 50 lines deleted in
  a file.
- **`--conventions FILE`** puts the text of a file before every task: [agent-conventions.md](agent-conventions.md) holds
  the coding conventions of this repository.
- **`ended by`** is `success`, `turn limit`, `time limit`, `repeated failure`, `attempt limit`, `security check` (the
  `SECURITY:` lines say what the sandbox set aside), `cancelled`, `no slot` or the exit code of the agent.

## Questions

`ask_local_llm` without `agentic` follows `--agentic-default`. With a true default and no ready agent, or with no
`base_dir`, such a call goes direct on `paths` and the result says why; `agentic: true` is then an error. A failed
agent run is an error and is not repeated directly. Name a repository or a subdirectory as `base_dir`, never a parent
of one: it includes the files git ignores, local configuration with credentials included.

## Concurrency

An LLM server takes `--agent-sessions` agent runs (questions and delegated tasks alike, of all clients) at the same
time, or one per request slot when it has more. Further ones wait in a queue, first come first served: a call only takes
longer, reports `waiting for the slot: position P of Q in the queue` as progress and can be cancelled. It is given up on
only when the queue does not move for three times `--timeout`. Direct questions are not held back.

Runs beyond the request slots of a server take turns on it. Without a conversation cache on the server, each turn reads
the whole prompt of its run again.

`local_llm_status` reports the limit, the runs under way and request slots per server, and who waits for how long.

## Tasks

A 2026-07-28 client that declares the extension `io.modelcontextprotocol/tasks` gets a task as the answer of
`delegate_to_local_llm`, `delegate_batch`, `run_agent_task` and `ask_local_llm` with an agent, and goes on with other work:

- `tasks/get` reports `working`, with what the run does as status message (also `waiting for the slot: another agent is
  running`), then `completed` with the result of the call, `cancelled` or `failed`. The suggested poll interval is 5 s.
- `tasks/cancel` stops the agent and its container.
- Outcomes are kept for 24 hours in `tasks/` under `--log-dir`, also over a restart of the server. A run the server was
  stopped during is `failed`. Servers that run at the same time need a `--log-dir` of their own to keep their tasks.
- At most 32 tasks run or wait for a slot at a time.

Every other client, 2025-11-25 ones included, waits for the result of its call.

## Agents

| `agent` | Runs | Can |
|---|---|---|
| `trueforge` | [TrueForge](https://github.com/truefoundry/trueforge) in a container that sees only `repo_dir` and has no network besides the LLM server, one task as a session of its API: `--trueforge-script`, [trueforge-agent.sh](../../infra/k3s/llm/README.md#trueforge-against-the-local-model-in-a-container-clientstrueforge-agentsh) | read and edit files; run shell commands in the container when `TRUEFORGE_ALLOW_SHELL=true` is in the environment of the server |
| `claude-code` | Claude Code headless against the local server, on the machine itself: `--agent-script`, `local-agent.sh` (`local-agent.ps1` on Windows) | read and edit files |
| `openharness` | [OpenHarness](https://github.com/HKUDS/OpenHarness) in a container as above: `--openharness-script`, [openharness-agent.sh](../../infra/k3s/llm/README.md#openharness-against-the-local-model-in-a-container-clientsopenharness-agentsh) | read and edit files; run shell commands in the container when `OPENHARNESS_ALLOW_SHELL=true` is in the environment of the server |

A call without `agent` runs the default one: `--default-agent` when that agent is installed, else the first installed
one in the order of the table, so TrueForge wherever its script is given. `trueforge` and `openharness` are offered with
their script only. The tool descriptions say which agent is the default and what each may do. Whether an agent may run
commands is a setting of the server, never of a call; the `--allow-command` patterns of `run_and_digest` do not apply
inside a container. All agents get the same handling: the server pool (`--min-context` included), failover of a task that
changed nothing, cancellation, the timeout (which also limits a container) and the change in the result. Exit code 4 of
a sandboxed agent means that something appeared in the directory which had to be renamed (the `SECURITY` lines of the
result); such a task is not started again.

## Agent tasks with a profile

`run_agent_task` runs one task, given to TrueForge as it is (at most 32 KiB), with the MCP tools of a profile: the tools
of one MCP server, each with a call limit, reached only through the gate of the sandbox. A profile is server
configuration, `<--profiles-dir>/<name>/profile.json`; a call names it and cannot add servers, tools or arguments. The
format and its rules are those of `infra/k3s/llm/clients/sandbox/mcpgate.py`. The server reads of it: `name` (the name
of its directory), `timeLimitSeconds` (default 1800), `maxReportBytes` (default 65536), `agent` and `model` (empty: the
server's choice). It checks the whole profile with `mcpgate.py --check-profile` when that is in `sandbox/` next to the
TrueForge script; a profile it refuses is unavailable. Profile names are letters, digits, `.`, `_` and `-`, not starting
with `.`.

A profile may name `sources` instead of, or besides, an MCP server: names of git repositories of this machine, which
the operator maps in the sources file (`--sources-file`, see [sources](#sources-of-a-task)). A profile with sources and
no server (files only) gives the agent no tools besides its files.

A run:

1. The profile is resolved and the caller checked; a profile that cannot be used ends the call as `unavailable` with
   `profile unavailable: <reason>`.
2. A scratch directory `<--log-dir>/agent-tasks/<task id>/work` is made for the owner only, with a copy of each source
   of the profile in `work/<source>` ([sources](#sources-of-a-task)); a source that cannot be copied ends the call as
   `unavailable`. The task text starts with a note that names the copies and their commits.
3. The run waits for a slot of an LLM server as `delegate_to_local_llm` does ([concurrency](#concurrency)).
4. `trueforge-agent.sh -C <work> --profile <name> --task-file <task id dir>/task` runs with `LOCAL_LLM_PROFILES_DIR` set
   to `--profiles-dir` and `TRUEFORGE_TIME_LIMIT` and `TRUEFORGE_CALL_TIMEOUT` set to the time limit: `time_limit_seconds`,
   at most and by default that of the profile. The task is in that file (owner only, 0600) and removed after the run: it
   is never an argument or a variable of a process, which other users of the machine could read. The script is stopped
   120 s past the time limit when it did not end by itself.
5. The report is `report.md` of the scratch directory when the script ended by itself and the file is a regular file of
   UTF-8 text, else the final answer of the agent; either is cut at `maxReportBytes` before a UTF-8 sequence that would
   not fit. The `MCP CALLS:` line of the script gives the calls per tool and the refused ones.
6. What the run changed in the copies of the sources is kept as a patch per source ([sources](#sources-of-a-task)).
   The scratch directory is removed; `run.log` (the output of the script, never the task text) stays in the task
   directory. The newest 50 task directories are kept, and scratch directories left by a stop of the server are removed.

When the LLM server goes away, the run starts again on another server only when no tool call went through the gate,
since the MCP server of the profile may have acted.

The result has a text block and structured content:

| Member | |
|---|---|
| `outcome` | `done`, `failed`, `turn_limit`, `time_limit`, `call_limit` (a call was refused at a limit of the profile), `cancelled`, `no_slot` or `unavailable`; the last two are transient. Every outcome but `done` is an error (`isError`) |
| `endedBy` | what ended the run, one line |
| `agent`, `model` | the agent and the model of the LLM server |
| `durationMs` | the time of the call |
| `toolCalls`, `refusedCalls` | the calls the gate passed per tool, and those it refused |
| `report`, `reportSource`, `reportTruncated` | the report, `file`, `answer` or `none`, and whether it was cut |
| `changes` | per source of the profile: `source`, `commit`, `files`, `added`, `deleted`, `binaryFiles`, `patch` (the file name of the patch, empty when nothing changed or it was not kept) and `note` |

### Sources of a task

The sources file is a JSON file of the operator, never of a caller or a profile:

```json
{ "format": "GUCEF.AgentTaskSources", "version": 1,
  "sources": [ { "name": "gucef", "repo": "/absolute/path/to/repository", "revision": "HEAD", "paths": [ "platform/gucefCORE" ], "maxMiB": 1024 } ] }
```

`revision` (default `HEAD`), `paths` (default: all) and `maxMiB` (default 1024) may be left out; an unknown key or a
relative path makes the whole file invalid. It is read at every task.

- The copy holds the committed files of the revision only (`git archive`): never the working tree, files git ignores
  or `.git`. A revision larger than `maxMiB` is refused.
- Before and after the run the copy is written as a tree into a repository of the task directory (`states.git`), which
  the agent never sees, with no configuration of the system or the user and without hooks, so no filter, hook or diff
  driver the agent wrote is run by git (a `.gitattributes` of the agent can only change line ending conversion). The diff of the two trees (`--binary --full-index`) is the change.
- A change is kept, readable by the owner only, as `<--log-dir>/agent-reviews/<task id>-<source>.patch` (at most
  64 MiB), with a header that names the task, the profile, the source and its commit. It is applied nowhere: the
  operator reviews it and applies it in the repository with `git apply <file>`.
- The result line `CHANGES <source> (commit <id>): N files, +a -d` names the patch; `changes` in the structured content
  has the numbers.

With `--token-set-dir` an HTTP client may present the caller token of a profile, `<dir>/<name>/caller-token`, besides
the token of `--token-file`. Its principal is `bearer:profile/<name>`: it sees and calls `run_agent_task` only, for the
profile `<name>` only, no prompts and no resources, and runs one task at a time (a second call ends as `no_slot`). The
token files are read again when they change. The token of `--token-file` keeps every tool.

## Models

The model catalogue is a JSON file that [infra/k3s/llm/mcp](../../infra/k3s/llm/mcp/README.md#models-catalogue-token-rates-switching)
(`catalogue.py`) writes for the k3s lab and delivers to every node; there token rates are measured with
`llm/benchmark.sh`. `switch_local_model` passes only an instance and a fitting profile the catalogue lists to
`bash <switch command> use <profile> [--instance <suffix> --node <node>]` (the instance and node for instances other
than `llama-server`), without a shell command line. It refuses without `force` a server that is busy, cannot be asked
whether it is, or is switched off; without `allow_download` a profile not known to be downloaded; and a second switch
while one runs. The result shows the end of the output of the command; the whole output is a file in the log
directory.

`delegate_to_local_llm` takes an optional `model` as well. A GPU holds one model, so different machines usually
serve different models. Each server reports its model name (`LLM_MODEL_ALIAS`); a call that names a model goes only to
servers running it (the name is matched without case) and is refused, with the models that are reachable, when none
is. A call without a model goes to any server, preferring the `--model` one when that is reachable. Requests and the
delegated agent use the model name of the server they go to. The always visible instructions of the MCP server list
the models reachable when it started; `local_llm_status` lists them at any time.

None of the servers needs to be on the machine the MCP server runs on. Without any server only `run_and_digest` and
`local_llm_status` are offered, and the two model tools with a catalogue.

The order of preference of the LLM servers that run the model:

1. servers on the machine the MCP server runs on: it recognises its own addresses, so these are available for as
   long as it runs. That includes the server of an ephemeral node when Claude Code runs on that node.
2. the other `--endpoint` servers, in the order given
3. `--ephemeral-endpoint` servers of other machines: used when the others are busy or down

Each task goes to the first server that is reachable, has a context of at least 100000 tokens and has an idle
request slot that no other task of the MCP server occupies; when all are busy it goes to the first usable one, which
queues it. Several tasks run at the same time on different servers. Cancelling a call stops what it started.

A server that does not answer is not checked again for 30 seconds, so a machine that is off costs no time; once it is
on again it is used. When a server goes away during work, `ask_local_llm` and the failure explanation of
`run_and_digest` move to the next server; a delegated task that changed nothing yet starts again on the next server,
otherwise its result says the server went away.

The same registration works on every machine. For a cluster server node `<node-ip>` and an ephemeral workstation
`<workstation>`: on the workstation its own server comes first, elsewhere it is used after the cluster.

On a machine that is not a node of the cluster it can run as the stdio server of one Claude session. Build (from
the root of a GUCEF checkout; builds the tool, the libraries it needs and its tests):

```bash
cmake -S projects/CMake/targets/GUCEF_exe_gucefMcpLocalLlm_TestApp -B build/gucefMcpLocalLlm -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/gucefMcpLocalLlm
# tests; those that need an LLM server and the agent are skipped without them. LOCAL_OPENHARNESS_SCRIPT and
# LOCAL_TRUEFORGE_SCRIPT enable the tests of the sandboxed agents (and of trueforge-ui.sh) with stand-ins for docker; with
# OPENHARNESS_TEST_IMAGE and TRUEFORGE_TEST_IMAGE, images their install scripts built, real containers run against a
# stand-in LLM server
LOCAL_LLM_URL=http://<node-ip>:8080 LOCAL_AGENT_SCRIPT=$PWD/infra/k3s/llm/clients/local-agent.sh \
    LOCAL_OPENHARNESS_SCRIPT=$PWD/infra/k3s/llm/clients/openharness-agent.sh \
    LOCAL_TRUEFORGE_SCRIPT=$PWD/infra/k3s/llm/clients/trueforge-agent.sh \
    build/gucefMcpLocalLlm/bin/gucefMcpLocalLlm_TestApp
```

Register with Claude Code for all projects (`--endpoint`, `--ephemeral-endpoint` and `--allow-command` repeatable):

```bash
claude mcp add local-llm --scope user -- <build>/bin/gucefMcpLocalLlm \
    --endpoint http://<node-ip>:8080 --ephemeral-endpoint http://<workstation>:8080 \
    --agent-script <gucef>/infra/k3s/llm/clients/local-agent.sh \
    --allow-command "cmake --build *" --allow-command "ctest *" --allow-command "ninja *"
```

| Option | Environment | Default |
|---|---|---|
| `--endpoint URL` | `LOCAL_LLM_URLS` (comma separated), `LOCAL_LLM_URL` | none |
| `--ephemeral-endpoint URL` | `LOCAL_LLM_EPHEMERAL_URLS` (comma separated) | none |
| `--agent-script PATH` | `LOCAL_AGENT_SCRIPT` | `local-agent.sh` / `local-agent.ps1` next to the executable |
| `--openharness-script PATH` | `LOCAL_OPENHARNESS_SCRIPT` | none: no agent `openharness`. `openharness-agent.sh` reads its settings (`OPENHARNESS_*`) from the environment |
| `--trueforge-script PATH` | `LOCAL_TRUEFORGE_SCRIPT` | none: no agent `trueforge`. `trueforge-agent.sh` reads its settings (`TRUEFORGE_*`) from the environment |
| `--default-agent NAME` | `LOCAL_AGENT_DEFAULT` | the first installed one of `trueforge`, `claude-code`, `openharness` |
| `--agentic-default true\|false` | `LOCAL_LLM_AGENTIC_DEFAULT` | true: `ask_local_llm` without `agentic` uses the agent |
| `--agent-sessions N` | `LOCAL_LLM_AGENT_SESSIONS` | 2: agent runs per LLM server at the same time ([concurrency](#concurrency)) |
| `--model NAME` | `LOCAL_LLM_MODEL` | none: any model; preferred for calls that name no model |
| `--timeout SECONDS` | `LOCAL_LLM_TIMEOUT` | 900, per delegated task |
| `--min-context N` | | 100000 |
| `--conventions FILE` | `LOCAL_LLM_CONVENTIONS` | none: tasks go as given |
| `--max-diff-lines N` | | 150; 0: no diff in the result |
| `--allow-command PATTERN` | | none; `*` and `?` are wildcards matched against the whole command line |
| `--command-timeout SECONDS` | | 3600 |
| `--log-dir PATH` | | `gucefMcpLocalLlm` in the temporary directory |
| `--log-file PATH` | | log to standard error only |
| `--catalogue-file PATH` | `LOCAL_LLM_CATALOGUE_FILE` | none: no model tools |
| `--switch-command PATH` | `LOCAL_LLM_SWITCH_COMMAND` | none: this server does not switch models. `llm/model.sh`; needs `--catalogue-file` |
| `--switch-timeout SECONDS` | | 7800 |
| `--endpoints-file PATH` | `LOCAL_LLM_ENDPOINTS_FILE` | none; more servers, one URL per line (`ephemeral URL` for one that is not always on), read again when the file changes |
| `--listen ADDR:PORT` | | none: stdio. HTTP (streamable HTTP, `/mcp`) for any number of clients, loopback addresses only |
| `--listen-tls ADDR:PORT` | | none. HTTPS for clients on other machines, with `--tls-cert` and `--tls-key` (PEM; read again when they change) |
| `--token-file PATH` | | required with `--listen` and `--listen-tls`: the bearer token clients send, made for the owner when missing |
| `--allowed-host NAME` | | names clients of `--listen-tls` use for the machine (Host); `localhost` and `127.0.0.1` always |
| `--token-set-dir PATH` | `LOCAL_LLM_TOKEN_SET_DIR` | none. The caller tokens of the [profiles](#agent-tasks-with-a-profile), `<name>/caller-token` |
| `--profiles-dir PATH` | `LOCAL_LLM_PROFILES_DIR` | none: no `run_agent_task`. The [profiles](#agent-tasks-with-a-profile), `<name>/profile.json` |
| `--sources-file PATH` | `LOCAL_LLM_SOURCES_FILE` | none: a profile with sources is unavailable. The [sources](#sources-of-a-task) profiles may name |
| | `LOCAL_LLM_API_KEY` | API key for the LLM servers, when they require one |

`run_and_digest` runs a command without a shell: pipes, redirection and `;` are passed to the program as arguments.
A pattern such as `cmake --build *` therefore only ever runs `cmake`. The delegated agent `claude-code` can read and
edit files only. Optionally add to a user-level `CLAUDE.md`:

```markdown
## Local LLM tools
- Review what delegate_to_local_llm and delegate_batch changed before continuing; fix or revert mistakes.
- Build and test with run_and_digest; grep its log file for details instead of running the command again.
```

