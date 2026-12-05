# Making an application's MCP server available to TrueForge agent tasks

Notes for whoever writes the cluster scripting that connects an MCP server to the TrueForge harness of `infra/k3s/llm`.

Nothing here belongs in an MCP server's code. A server serves MCP over the framework's transports and knows nothing about the
harness. Everything harness specific is configuration and scripting under `infra/`.

The authoritative sources, which win over this summary:

| Subject | File |
|---|---|
| Profile format and gate behaviour | header of `../k3s/llm/clients/sandbox/mcpgate.py` |
| Cluster provisioning of profiles | `../k3s/llm/mcp/README.md` |
| `run_agent_task` | `../../tools/gucefMcpLocalLlm/README.md`, "Agent tasks with a profile" |

## How a task reaches an application

```
caller -> gucefMcpLocalLlm run_agent_task(profile, task)
            -> trueforge-agent.sh, agent in a container without network
                 -> mcpgate (outside the container, over a unix socket)
                      -> HTTPS -> the application's MCP server
```

* `delegate_to_local_llm` takes no application MCP server. Its tasks can be offered the local LLM and CI servers only.
  An application's tools are reached through a **profile** and `run_agent_task`.
* `run_agent_task` is offered by a `gucefMcpLocalLlm` that was started with `--profiles-dir`.
* A call names a profile. It cannot add servers, tools or arguments.

## What the gate needs from the server

| Need | Detail |
|---|---|
| Transport | Streamable HTTP over TLS 1.2 or later. A profile's upstream is HTTPS only |
| Trust | the certificate must verify against the `caFile` of the profile, and only that |
| Authentication | a bearer token, read by the gate from a file in the profile directory at every use |
| Protocol revision | the gate speaks `2025-11-25`: `initialize`, `notifications/initialized`, `Mcp-Session-Id` when given, `tools/list` with cursor, `tools/call`, `ping`. **The server must have that revision enabled** |
| Methods | only those above are forwarded. Prompts and resources do not reach the agent |

Guidance the server offers as MCP prompts therefore does not arrive. Put what the agent needs into the profile's
`instructions` or into the task.

## What a profile is

A permission list, not a description of the server. The gate asks the server for `tools/list` itself and shows the agent the
named tools as the server describes them.

```json
{ "format": "GUCEF.McpAgentProfile", "version": 1, "name": "<name>",
  "upstream": { "url": "https://HOST:PORT/mcp", "caFile": "/absolute/ca.crt", "tokenFile": "upstream-token" },
  "tools": { "<tool>": { "maxCalls": 10 } },
  "maxCalls": 60, "maxArgumentBytes": 8192, "maxResultBytes": 262144, "maxReportBytes": 65536,
  "timeLimitSeconds": 1800, "maxTurns": 60, "agent": "", "model": "", "instructions": "" }
```

* Which tools, and how often, is a person's decision. Write it by hand.
* A tool that is not named is not offered. The profile is the operator's approval: its tools need no further approval.
* Argument names outside the tool's input schema are dropped. A result over `maxResultBytes` becomes an error result.
* `mcpgate.py --check-profile FILE` validates a file.

## In the cluster

Do not write `upstream` by hand. The application declares a ConfigMap labelled `gucef.org/mcp-profile: "true"` in its own
namespace, with the profile keys except `upstream`, plus `service`, `port` and `path`. Provisioning checks it, makes the
tokens, issues a server certificate from the lab CA and writes a Secret into the application's namespace:

| Secret key | Use by the application's server |
|---|---|
| `tls.crt`, `tls.key` | certificate chain and key of its HTTPS transport |
| `upstream-token` | the bearer token it accepts from the gate |
| `allowed-hosts` | host names to accept, one per line |
| `caller-token`, `mcp-urls`, `ca.crt` | only for an application that itself calls `run_agent_task` as a client |

So what an application's deployment has to supply is: a Service in its namespace, a server configured from that Secret, and
the ConfigMap. The README named above has the name rules, the checks, token rotation, removal and the one manual step on the
master.

## To check before relying on it

* That an application's headless server runs in a pod with everything its tools need (for tools that render, an offscreen
  graphics context).
* That the tool list of the server fits the context of the model chosen for the task; name only the tools the task needs.
* That long operations fit the time and call limits: polling for a job counts against `maxCalls`.
