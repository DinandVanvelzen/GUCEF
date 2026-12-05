#!/bin/bash
# ---------------------------------------------------------------------------
# Measures the token rates of a running LLM server instance and records them.
#
# It sends one completion with a prompt of a few thousand tokens that the
# server has not seen, after a short one to warm up, and takes the rates from
# the "timings" of the response (llama-server and Basalt report them): prompt
# reading and generation in tokens per second. The record (date, node,
# instance, profile, engine, model, token counts, engine build) goes to the
# ConfigMap llm-benchmarks of namespace llm, one per node, instance, profile and
# engine, the newest wins. The MCP services show them (mcp/README.md).
#
# Usage: ./benchmark.sh [--node NODE] [--instance NAME] [options]
#   --node, --instance   the instance, as for setup.sh; neither: llama-server
#   --url URL            the address of the server, when it is not the one of
#                        its service
#   --prompt-tokens N    approximate size of the prompt; default 4000
#   --max-tokens N       tokens to generate; default 256
#   --force              measure although request slots are busy or cannot be
#                        asked about (other work lowers the rates)
#   --dry-run            measure and print, record nothing
# The API key, when the server requires one, is LLM_API_KEY of config.env (and
# config.<instance>.env). Needs kubectl access to the cluster and python3.
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"

ARG_NODE=""
ARG_INSTANCE=""
URL=""
PROMPT_TOKENS=4000
MAX_TOKENS=256
FORCE=false
DRY_RUN=false
while [ $# -gt 0 ]; do
    case "$1" in
        --node) ARG_NODE="$2"; shift ;;
        --instance) ARG_INSTANCE="$2"; shift ;;
        --url) URL="$2"; shift ;;
        --prompt-tokens) PROMPT_TOKENS="$2"; shift ;;
        --max-tokens) MAX_TOKENS="$2"; shift ;;
        --force) FORCE=true ;;
        --dry-run) DRY_RUN=true ;;
        *) echo "Unknown option: $1"; exit 1 ;;
    esac
    shift
done
INSTANCE="${ARG_INSTANCE:-${ARG_NODE}}"
if [ -n "${INSTANCE}" ] && [[ ! "${INSTANCE}" =~ ^[a-z0-9]([a-z0-9-]{0,40}[a-z0-9])?$ ]]; then
    echo "ERROR: instance name '${INSTANCE}' must be lower case letters, digits and '-'. Use --instance."
    exit 1
fi
if [[ ! "${PROMPT_TOKENS}" =~ ^[0-9]+$ ]] || [[ ! "${MAX_TOKENS}" =~ ^[0-9]+$ ]]; then
    echo "ERROR: --prompt-tokens and --max-tokens take a number."
    exit 1
fi
if ! command -v python3 > /dev/null 2>&1; then
    echo "ERROR: python3 is needed."
    exit 1
fi

# the settings are read in a subshell: only the key is taken from them
LLM_API_KEY="$(
    [ -f "${SCRIPT_DIR}/config.env" ] && . "${SCRIPT_DIR}/config.env" > /dev/null
    [ -n "${INSTANCE}" ] && [ -f "${SCRIPT_DIR}/config.${INSTANCE}.env" ] && . "${SCRIPT_DIR}/config.${INSTANCE}.env" > /dev/null
    printf '%s' "${LLM_API_KEY}"
)"

# the key goes in the environment, not on a command line others can see
export LLM_API_KEY KUBECONFIG_PATH
exec python3 -I - "llama-server${INSTANCE:+-${INSTANCE}}" "${ARG_NODE}" "${URL}" "${PROMPT_TOKENS}" "${MAX_TOKENS}" "${FORCE}" "${DRY_RUN}" <<'PYEOF'
import datetime, json, os, random, re, subprocess, sys, urllib.error, urllib.request

NAMESPACE = "llm"
CONFIGMAP = "llm-benchmarks"
name, wanted_node, url, prompt_tokens, max_tokens, force, dry_run = sys.argv[1:8]
force, dry_run = force == "true", dry_run == "true"


def fail(message):
    print("ERROR: " + message)
    sys.exit(1)


def kubectl(*args):
    result = subprocess.run(["kubectl", "--kubeconfig", os.environ["KUBECONFIG_PATH"]] + list(args),
                            stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True, timeout=60)
    if result.returncode != 0:
        fail("kubectl %s: %s" % (" ".join(args[:3]), result.stderr.strip()))
    return result.stdout


def get(*args):
    output = kubectl("get", *(list(args) + ["--ignore-not-found", "-o", "json"]))
    return json.loads(output) if output.strip() else None


def deployment_state():
    deployment = get("deployment", name, "-n", NAMESPACE)
    if deployment is None:
        fail("there is no instance %s in namespace %s." % (name, NAMESPACE))
    return deployment


def identity(deployment):
    annotations = deployment["metadata"].get("annotations") or {}
    return (annotations.get("gucef.org/llm-profile", ""), annotations.get("gucef.org/llm-engine", ""),
            annotations.get("gucef.org/llm-model", ""), deployment["metadata"].get("generation", 0))


def http(path, body=None, timeout=30):
    headers = {"Content-Type": "application/json"}
    if os.environ.get("LLM_API_KEY"):
        headers["Authorization"] = "Bearer " + os.environ["LLM_API_KEY"]
    request = urllib.request.Request(url + path, data=None if body is None else json.dumps(body).encode(), headers=headers)
    with urllib.request.urlopen(request, timeout=timeout) as response:
        return json.loads(response.read().decode())


def busy_slots():
    """@return (busy, total), None when the server does not say"""
    try:
        slots = http("/slots")
        if isinstance(slots, list) and slots:
            return sum(1 for s in slots if s.get("is_processing", True)), len(slots)
    except (OSError, ValueError, AttributeError):
        pass
    return None


deployment = deployment_state()
before = identity(deployment)
if deployment.get("status", {}).get("readyReplicas", 0) < 1:
    fail("%s is not ready; nothing to measure." % name)
hostname = deployment["spec"]["template"]["spec"].get("nodeSelector", {}).get("kubernetes.io/hostname", "")
nodes = get("nodes")["items"]
node = next((n for n in nodes if n["metadata"].get("labels", {}).get("kubernetes.io/hostname", n["metadata"]["name"]) == hostname), None)
if node is None:
    fail("the node of %s cannot be told." % name)
node_name = node["metadata"]["name"]
if wanted_node and wanted_node != node_name:
    fail("%s runs on node %s, not on %s." % (name, node_name, wanted_node))

if not url:
    service = get("service", name, "-n", NAMESPACE)
    if service and service["spec"].get("type") == "LoadBalancer":
        ingress = service.get("status", {}).get("loadBalancer", {}).get("ingress", [])
        if ingress and ingress[0].get("ip"):
            url = "http://%s:%d" % (ingress[0]["ip"], service["spec"]["ports"][0]["port"])
    else:
        addresses = [a["address"] for a in node["status"].get("addresses", []) if a["type"] == "InternalIP"]
        ports = [p["hostPort"] for c in deployment["spec"]["template"]["spec"]["containers"]
                 for p in c.get("ports", []) if p.get("hostPort")]
        if addresses and ports:
            url = "http://%s:%d" % (addresses[0], ports[0])
    if not url:
        fail("the address of %s cannot be told: pass --url." % name)
url = url.rstrip("/")

try:
    props = http("/props")
except (OSError, ValueError) as error:
    fail("%s does not answer: %s" % (url, error))
model = props.get("model_alias") or before[2]
build = props.get("build_info") or ""

busy = busy_slots()
if not force:
    if busy is None:
        fail("whether %s is busy cannot be told (/slots). --force measures anyway." % name)
    if busy[0] > 0:
        fail("%s is busy: %d of %d request slots are processing. Try later, or --force." % (name, busy[0], busy[1]))


def completion(prompt, tokens):
    body = {"model": model, "max_tokens": tokens, "temperature": 0.2, "cache_prompt": False,
            "chat_template_kwargs": {"enable_thinking": False},
            "messages": [{"role": "user", "content": prompt}]}
    try:
        return http("/v1/chat/completions", body, timeout=3600)
    except urllib.error.HTTPError as error:
        fail("the completion failed: HTTP status %d %s" % (error.code, error.read().decode(errors="replace")[:300]))
    except (OSError, ValueError) as error:
        fail("the completion failed: %s" % error)


def make_prompt(tokens):
    # a fresh random start and random figures: nothing of it is in the prompt cache of the server
    rng = random.SystemRandom()
    words = ["amber", "river", "engine", "signal", "garden", "copper", "window", "harbor", "meadow", "lantern",
             "falcon", "granite", "orchard", "compass", "thunder", "violet"]
    lines = ["Inventory report %08x. Read it, then describe it at length." % rng.getrandbits(32)]
    # a line is about 20 tokens
    for number in range(1, max(1, tokens // 20) + 1):
        lines.append("Item %d: the %s %s near the %s holds %d units of %s." %
                     (number, rng.choice(words), rng.choice(words), rng.choice(words), rng.randint(10, 9999), rng.choice(words)))
    lines.append("Summarise the report item by item, in as much detail as you can.")
    return "\n".join(lines)


print("Measuring %s on node %s (%s, model %s, profile %s, engine %s)" %
      (name, node_name, url, model, before[0] or "none", before[1] or "unknown"))
completion(make_prompt(100), 8)
response = completion(make_prompt(int(prompt_tokens)), int(max_tokens))
timings = response.get("timings") or {}
try:
    record = {
        "date": datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "node": node_name,
        "instance": name,
        "profile": before[0],
        "engine": before[1] or "llama.cpp",
        "model": model,
        "build": build,
        "promptTokens": int(timings.get("prompt_n") or (response.get("usage") or {}).get("prompt_tokens", 0)),
        "generatedTokens": int(timings.get("predicted_n") or (response.get("usage") or {}).get("completion_tokens", 0)),
        "promptPerSecond": round(float(timings["prompt_per_second"]), 2),
        "generationPerSecond": round(float(timings["predicted_per_second"]), 2),
    }
except (KeyError, TypeError, ValueError):
    fail("the response has no usable timings (prompt_per_second, predicted_per_second): " + json.dumps(timings)[:300])

print("  prompt:     %6d tokens, %8.1f tok/s" % (record["promptTokens"], record["promptPerSecond"]))
print("  generation: %6d tokens, %8.1f tok/s" % (record["generatedTokens"], record["generationPerSecond"]))
if record["promptTokens"] < int(prompt_tokens) // 2:
    fail("the server read only %d prompt tokens (a cached prompt?): not recorded." % record["promptTokens"])

after = busy_slots()
if after is not None and after[0] > 0:
    print("WARNING: other requests are running on the server; they lower the rates.")
if identity(deployment_state()) != before:
    fail("%s was changed while measuring: not recorded." % name)
if dry_run:
    print(json.dumps(record, sort_keys=True))
    sys.exit(0)

key = re.sub(r"[^A-Za-z0-9._-]", "-", "%s_%s_%s_%s" % (node_name, name, record["profile"] or "none", record["engine"]))
if get("configmap", CONFIGMAP, "-n", NAMESPACE) is None:
    kubectl("create", "configmap", CONFIGMAP, "-n", NAMESPACE)
# a merge patch: the records of other combinations stay
kubectl("patch", "configmap", CONFIGMAP, "-n", NAMESPACE, "--type", "merge", "-p",
        json.dumps({"data": {key: json.dumps(record, sort_keys=True)}}))
print("Recorded in ConfigMap %s/%s as %s." % (NAMESPACE, CONFIGMAP, key))
PYEOF
