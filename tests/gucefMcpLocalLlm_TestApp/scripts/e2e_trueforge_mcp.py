"""
TrueForge in its real container against fake LLM and MCP servers: what the chat UI (trueforge-ui.sh) and a delegated task
(trueforge-agent.sh) get of the MCP servers of the host, whether approval gates the tools that change something, and what
the container can reach. A question of a delegated task (--question) has its directory read-only and the read tools only.
Run by gucefMcpLocalLlm_TestApp; needs docker and an image built from this checkout.

With the programs gucefMcpLocalLlm and gucefMcpCi, TrueForge is also run against those servers themselves, with the
fake LLM server and test tokens: its MCP client and their HTTP transport have to agree.

Usage: e2e_trueforge_mcp.py <llm/clients directory> <image> [<gucefMcpLocalLlm> [<gucefMcpCi>]]
<image> "build": the image of this checkout, built when missing as gucef-trueforge-agent-test:<hash of its inputs>,
which leaves the images the installed services use alone
"""

import atexit
import http.client
import json
import os
import shutil
import subprocess
import sys
import tempfile
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.realpath(__file__))
sys.path.append(HERE)
import test_mcpgate                                     # noqa: E402

LLM_KEY = "llm-key-that-stays-outside-5678"


class FakeLlm:
    """
    An OpenAI compatible server. A user message "CALL <tool> <json arguments>" is answered with a call of the offered tool
    whose name ends in <tool>; once its result is there, with the text "RESULT <result>"

    With script set to a list of steps, a user message starting "SCRIPT " is answered with the step for the number of tool
    results the request holds: {"tool": <name>, "arguments": <json>} calls a tool, {"answer": <text>} answers it, after
    waiting for its "wait" seconds
    """

    def __init__(self):
        self.offered = []
        self.script = None
        self.results = []
        fake = self

        class Handler(BaseHTTPRequestHandler):

            def log_message(self, *arguments):
                pass

            def send(self, body, kind="application/json"):
                self.send_response(200)
                self.send_header("Content-Type", kind)
                self.send_header("Content-Length", str(len(body)))
                self.end_headers()
                self.wfile.write(body)

            def do_GET(self):
                if self.path == "/health":
                    self.send(b'{"status":"ok"}')
                else:
                    self.send(b'{"model_alias":"fake-model","default_generation_settings":{"n_ctx":131072}}')

            def do_POST(self):
                request = json.loads(self.rfile.read(int(self.headers["Content-Length"])))
                messages = request["messages"]
                names = [tool["function"]["name"] for tool in request.get("tools", [])]
                last_user = max(index for index, message in enumerate(messages) if message["role"] == "user")
                asked = messages[last_user]["content"]
                if not isinstance(asked, str):
                    asked = " ".join(part.get("text", "") for part in asked)
                results = [message for message in messages[last_user:] if message["role"] == "tool"]
                delta = {"role": "assistant", "content": "nothing to do"}
                finish = "stop"
                if fake.script is not None and asked.startswith("SCRIPT "):
                    fake.offered = names
                    fake.results = [message["content"] for message in results]
                    step = fake.script[min(len(results), len(fake.script) - 1)]
                    if step.get("wait"):
                        time.sleep(step["wait"])
                    if "tool" in step:
                        delta = {"role": "assistant", "tool_calls": [{
                            "index": 0, "id": "call_%d" % len(messages), "type": "function",
                            "function": {"name": fake.named(step["tool"], names),
                                         "arguments": json.dumps(step.get("arguments", {}))}}]}
                        finish = "tool_calls"
                    else:
                        delta["content"] = step["answer"]
                elif "CALL " in asked:
                    fake.offered = names
                    _, tool, arguments = asked[asked.index("CALL "):].split(" ", 2)
                    matching = [name for name in names if name.endswith(tool)]
                    if results:
                        delta["content"] = "RESULT " + json.dumps(results[-1]["content"])
                    elif matching:
                        delta = {"role": "assistant", "tool_calls": [{
                            "index": 0, "id": "call_%d" % len(messages), "type": "function",
                            "function": {"name": matching[0], "arguments": arguments.strip()}}]}
                        finish = "tool_calls"
                    else:
                        delta["content"] = "NO TOOL " + tool
                chunk = {"id": "x", "object": "chat.completion.chunk", "created": 0, "model": "fake-model"}
                events = [dict(chunk, choices=[{"index": 0, "delta": delta, "finish_reason": None}]),
                          dict(chunk, choices=[{"index": 0, "delta": {}, "finish_reason": finish}])]
                body = "".join("data: %s\n\n" % json.dumps(event) for event in events) + "data: [DONE]\n\n"
                if request.get("stream"):
                    self.send(body.encode(), "text/event-stream")
                else:
                    self.send(json.dumps({"choices": [{"message": {"role": "assistant", "content": "answer of fake-model"},
                                                       "finish_reason": "stop"}]}).encode())

        self.server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        threading.Thread(target=self.server.serve_forever, daemon=True).start()
        self.url = "http://127.0.0.1:%d" % self.server.server_address[1]

    def named(self, tool, names):
        """The name of 'tool' among 'names': TrueForge knows a tool of a server under a name carrying the server"""
        for name in names:
            if name.endswith(tool):
                return name
        server = next((name[:name.rindex("__") + 2] for name in names if "__" in name), "")
        return server + tool


def free_port():
    import socket
    for port in range(38870, 38970):
        with socket.socket() as probe:
            try:
                probe.bind(("127.0.0.1", port))
                return port
            except OSError:
                continue
    raise RuntimeError("no free port")


def api(port, method, path, body=None):
    connection = http.client.HTTPConnection("127.0.0.1", port, timeout=60)
    try:
        connection.request(method, path, json.dumps(body) if body is not None else None,
                           {"Content-Type": "application/json"} if body is not None else {})
        response = connection.getresponse()
        data = response.read()
        if response.status >= 300:
            raise RuntimeError("%s %s: %d %s" % (method, path, response.status, data[:600]))
        return json.loads(data)
    finally:
        connection.close()


def turn(port, session, item):
    """Posts a turn. @return its events, up to its end or until it waits for a person"""
    connection = http.client.HTTPConnection("127.0.0.1", port, timeout=90)
    events = []
    try:
        connection.request("POST", "/api/v1/sessions/%s/turns" % session,
                           json.dumps({"input": [item], "stream": True}),
                           {"Content-Type": "application/json", "Accept": "text/event-stream"})
        response = connection.getresponse()
        if response.status >= 300:
            raise RuntimeError("turn: %d %s" % (response.status, response.read()[:600]))
        while True:
            line = response.readline()
            if not line:
                return events
            if line.startswith(b"data:"):
                try:
                    event = json.loads(line[5:])
                except ValueError:
                    continue
                events.append(event)
                if event.get("type") == "turn.done" or \
                        (event.get("type") == "turn.update" and event.get("state", {}).get("status") == "paused"):
                    return events
    finally:
        connection.close()


def decide(port, session, events, approval):
    """Answers the approval a turn waits for and follows it to its end. @return the events after the answer"""
    pending = next(event for event in events if event.get("type") == "tool.approval_required")
    identifier = next(event for event in events if event.get("type") == "turn.created")["turn_id"]
    answers = [{"type": "user.tool_approval", "thread_id": pending["thread_id"], "tool_call_id": call["id"],
                "approval": approval} for call in pending["tool_calls"]]
    path = "/api/v1/sessions/%s/turns/%s" % (session, identifier)
    api(port, "POST", path + "/events", {"events": answers})
    seen = [event["id"] for event in events if event.get("id")]
    connection = http.client.HTTPConnection("127.0.0.1", port, timeout=90)
    after = []
    try:
        connection.request("GET", path + "/subscribe?after_event_id=" + seen[-1],
                           headers={"Accept": "text/event-stream"})
        response = connection.getresponse()
        if response.status >= 300:
            raise RuntimeError("subscribe: %d %s" % (response.status, response.read()[:600]))
        while True:
            line = response.readline()
            if not line:
                break
            if line.startswith(b"data:"):
                event = json.loads(line[5:])
                after.append(event)
                if event.get("type") == "turn.done":
                    break
    finally:
        connection.close()
    # the stream may end before the turn does
    deadline = time.time() + 60
    while time.time() < deadline and not any(event.get("type") == "turn.done" for event in after):
        state = api(port, "GET", path)["data"]["state"]
        if state["status"] in ("done", "error", "cancelled"):
            after.append({"type": "turn.done", "state": state})
        else:
            time.sleep(0.5)
    return after


def check(condition, what, detail=""):
    if not condition:
        raise AssertionError("%s %s" % (what, str(detail)[:3000]))
    print("ok: " + what, flush=True)


def calls(fake, name):
    return [call for call in fake.calls() if call["name"] == name]


class Ui:
    """trueforge-ui.sh with its real container, until close()"""

    def __init__(self, clients, environment, directory, port):
        self.port = port
        self.container = "trueforge-ui-%d" % port
        self.log_path = os.path.join(directory, "ui-%d.log" % port)
        environment = dict(environment, TRUEFORGE_UI_PORT=str(port),
                           TRUEFORGE_UI_DATA_DIR=os.path.join(directory, "state-%d" % port))
        with open(self.log_path, "w") as log:
            self.process = subprocess.Popen(["bash", os.path.join(clients, "trueforge-ui.sh")], env=environment,
                                            stdout=log, stderr=subprocess.STDOUT)

    def log(self):
        with open(self.log_path) as stream:
            return stream.read()[-4000:]

    def wait_for_agents(self, names):
        deadline = time.time() + 150
        agents = {}
        while time.time() < deadline and self.process.poll() is None and not set(names) <= set(agents):
            time.sleep(1)
            try:
                agents = {agent["name"]: agent for agent in api(self.port, "GET", "/api/v1/agents")["data"]}
            except (OSError, RuntimeError, ValueError, http.client.HTTPException):
                pass
        check(set(names) <= set(agents), "the agents are made", self.log())

    def close(self):
        self.process.terminate()
        try:
            self.process.wait(timeout=60)
        except subprocess.TimeoutExpired:
            self.process.kill()
        subprocess.run(["docker", "rm", "--force", self.container], capture_output=True, timeout=30)


def real_servers(clients, common, directory, llm, programs):
    """TrueForge against the programs themselves"""
    allowed = os.path.join(directory, "real")
    os.makedirs(allowed)
    with open(os.path.join(allowed, "facts.txt"), "w") as stream:
        stream.write("a fact\n")
    processes = []
    ui = None
    environment = dict(common, TRUEFORGE_UI_MCP_DIRS=allowed)
    try:
        for server, program in zip(("llm", "ci"), programs):
            port = free_port()
            token_file = os.path.join(directory, "real-token-" + server)
            arguments = [program, "--listen", "127.0.0.1:%d" % port, "--token-file", token_file]
            if server == "llm":
                arguments += ["--endpoint", llm.url, "--log-dir", os.path.join(directory, "logs")]
            else:
                gateway_token = os.path.join(directory, "gateway-token")
                with open(os.open(gateway_token, os.O_WRONLY | os.O_CREAT, 0o600), "w") as stream:
                    stream.write("a-gateway-token-of-the-test\n")
                arguments += ["--mode", "proxy", "--gateway-url", "https://127.0.0.1:9", "--gateway-token-file",
                              gateway_token, "--lablink-ci-dir", "none", "--log-dir", os.path.join(directory, "ci-logs")]
            with open(os.path.join(directory, server + ".log"), "w") as log:
                processes.append(subprocess.Popen(arguments, stdout=log, stderr=log, stdin=subprocess.DEVNULL,
                                                  env=dict(os.environ, GUCEF_CONSOLE_LOGGER="stderr",
                                                           LOCAL_LLM_CATALOGUE_FILE="")))
            deadline = time.time() + 30
            while time.time() < deadline and not os.path.exists(token_file):
                time.sleep(0.2)
            prefix = "TRUEFORGE_UI_MCP_" + server.upper()
            environment[prefix + "_URL"] = "http://127.0.0.1:%d/mcp" % port
            environment[prefix + "_TOKEN_FILES"] = token_file
        ui = Ui(clients, environment, directory, free_port())
        ui.wait_for_agents(["local-operator"])
        listed = {name: sorted(tool["name"] for tool in
                               api(ui.port, "GET", "/api/v1/mcp-servers/gucef-%s/tools" % name)["data"])
                  for name, _ in zip(("llm", "ci"), programs)}
        check(listed["llm"] == ["ask_local_llm", "local_llm_status"],
              "TrueForge lists the read-only tools of gucefMcpLocalLlm itself", listed)
        if "ci" in listed:
            check(listed["ci"] == ["ci_artifacts", "ci_describe", "ci_images", "ci_job_details", "ci_release_status",
                                   "ci_report", "ci_resolve_repo", "ci_status"],
                  "TrueForge lists the read-only tools of gucefMcpCi itself", listed)
        session = api(ui.port, "POST", "/api/v1/sessions", {"agent": {"name": "local-operator"}})["data"]["id"]
        asked = [("local_llm_status", "{}", "fake-model"),
                 ("ask_local_llm", json.dumps({"question": "q", "paths": [os.path.join(allowed, "facts.txt")]}),
                  "answer of fake-model")]
        if "ci" in listed:
            asked.append(("ci_resolve_repo", '{"remotes":["https://example.invalid/a.git"]}', "gateway"))
        for name, arguments, expected in asked:
            events = turn(ui.port, session, {"type": "user.message", "content": "CALL %s %s" % (name, arguments)})
            text = json.dumps(events)
            check(events[-1]["state"]["status"] == "done" and "RESULT" in text and expected in text,
                  "%s of the real server through TrueForge" % name, text[-2500:])
    finally:
        if ui is not None:
            ui.close()
        for process in processes:
            process.terminate()
            try:
                process.wait(timeout=20)
            except subprocess.TimeoutExpired:
                process.kill()


def build_image(clients):
    """The image of this checkout under a tag of its own: trueforge-install.sh would also move :local"""
    tag = subprocess.run(["bash", os.path.join(clients, "trueforge-install.sh"), "--print-tag"], check=True,
                         capture_output=True, text=True, timeout=60).stdout.strip()
    tag = "gucef-trueforge-agent-test:" + tag.rsplit(":", 1)[1]
    if subprocess.run(["docker", "image", "inspect", tag], capture_output=True, timeout=60).returncode != 0:
        print("building " + tag, flush=True)
        subprocess.run(["docker", "build", "--quiet", "--tag", tag, os.path.join(clients, "trueforge")], check=True,
                       timeout=1800)
    return tag


def ask_question(clients, common, directory, llm):
    """
    A question about a directory (--question) with the real container: it is mounted read-only, the model is offered the
    read tools only, and the answer it gives stands after the line the caller of the script looks for
    """
    root = os.path.join(directory, "question")
    os.makedirs(root)
    with open(os.path.join(root, "notes.txt"), "w") as stream:
        stream.write("a fact\n")
    answered = "notes.txt:1 says: a fact"
    model_file = os.path.join(root, "note-of-the-model.txt")
    container_file = os.path.join(root, "note-of-the-container.txt")
    llm.script = [{"tool": "write_file", "arguments": {"path": os.path.basename(model_file),
                                                       "content": "what the model wanted to write"}},
                  {"tool": "read_file", "arguments": {"path": "notes.txt"}},
                  {"answer": answered, "wait": 15}]
    log_path = os.path.join(directory, "question.log")

    def logged():
        with open(log_path) as stream:
            return stream.read()

    environment = dict(common, TRUEFORGE_MCP="false", TRUEFORGE_QUESTION_TIME_LIMIT="180")
    with open(log_path, "w") as log:
        process = subprocess.Popen(["bash", os.path.join(clients, "trueforge-agent.sh"), "-C", root, "--question",
                                    "SCRIPT what do the notes say?"], env=environment, stdout=log,
                                   stderr=subprocess.STDOUT)
    container = ""
    try:
        deadline = time.time() + 150
        while time.time() < deadline and not container and process.poll() is None:
            time.sleep(1)
            # the container of this run only: its name holds the process id of the script, which execs into host.py
            listed = subprocess.run(["docker", "ps", "--filter", "name=^trueforge-agent-%d-" % process.pid,
                                     "--format", "{{.Names}}"], capture_output=True, text=True,
                                    timeout=30).stdout.split()
            container = listed[0] if listed else ""
        check(bool(container), "a question runs in a container of its own", logged())
        mounts = json.loads(subprocess.run(["docker", "inspect", "-f", "{{json .Mounts}}", container],
                                           capture_output=True, text=True, timeout=30).stdout or "[]")
        bound = [mount for mount in mounts if root in (mount.get("Source"), mount.get("Destination"))]
        check(bound and bound[0].get("RW") is False, "the directory of a question is mounted read-only", mounts)
        probe = ("const fs = require('fs'); try { fs.writeFileSync('%s', 'x'); console.log('wrote'); } "
                 "catch (e) { console.log('write: ' + e.code); process.exitCode = 3; }") % container_file
        refused = subprocess.run(["docker", "exec", container, "/opt/trueforge/node", "-e", probe],
                                 capture_output=True, text=True, timeout=60)
        check(refused.returncode != 0 and "EROFS" in refused.stdout + refused.stderr,
              "the container cannot write into the directory of a question", refused.stdout + refused.stderr)
        process.wait(timeout=300)
    finally:
        llm.script = None
        if process.poll() is None:
            process.kill()
            process.wait()
        if container:
            subprocess.run(["docker", "rm", "--force", container], capture_output=True, timeout=30)
    lines = logged().splitlines()
    check(process.returncode == 0 and lines.count("=== ANSWER ===") == 1, "a question ends with its answer", logged())
    said = "\n".join(lines[lines.index("=== ANSWER ===") + 1:])
    check(answered in said, "the answer of the model is what stands there", said)
    ran = [line for line in lines if line.startswith("> ")]
    check(any(line.startswith("> read_file") and line.endswith(": ok") for line in ran) and
          any("a fact" in str(result) for result in llm.results),
          "read_file reads a file of the directory and the model gets its content", (ran, llm.results))
    check(any("write_file" in str(result) for result in llm.results),
          "the model is told that write_file is not there", llm.results)
    check(not any(os.path.exists(path) for path in (model_file, container_file)),
          "nothing was written into the directory", os.listdir(root))
    offered = llm.offered
    check(all(any(name.endswith(tool) for name in offered) for tool in ("read_file", "glob", "grep")) and
          not any(word in name for name in offered for word in ("write_file", "edit_file", "bash")),
          "a question is offered read tools only", offered)


def run(clients, image, *programs):
    if image == "build":
        image = build_image(clients)
    test_mcpgate.mcpgate = test_mcpgate.load(os.path.join(clients, "sandbox", "mcpgate.py"))
    directory = os.path.realpath(tempfile.mkdtemp(prefix="tf-e2e-"))
    atexit.register(shutil.rmtree, directory, ignore_errors=True)       # however the test ends
    llm = FakeLlm()
    mcp_llm = test_mcpgate.FakeMcp("llm")
    mcp_ci = test_mcpgate.FakeMcp("ci", events=True)
    for fake in (mcp_llm, mcp_ci):
        for tool in fake.tools:
            tool["inputSchema"] = {"type": "object", "properties": tool["inputSchema"]["properties"]}
    allowed = os.path.join(directory, "repo")
    os.makedirs(allowed)
    token_file = os.path.join(directory, "token")
    with open(token_file, "w") as stream:
        stream.write(test_mcpgate.TOKEN + "\n")
    ci_env = os.path.join(directory, "mcp-http.env")
    with open(ci_env, "w") as stream:
        stream.write('CI_MCP_HTTP_URL="%s"\nCI_MCP_HTTP_TOKEN_FILE="%s"\n' % (mcp_ci.url, token_file))
    environment = {key: value for key, value in os.environ.items() if not key.startswith(("TRUEFORGE_", "LOCAL_"))}
    common = dict(environment, TRUEFORGE_IMAGE=image, TRUEFORGE_MEMORY="3g", TRUEFORGE_CPUS="2",
                  LOCAL_LLM_URL=llm.url, LOCAL_LLM_API_KEY=LLM_KEY)
    ui_environment = dict(common, TRUEFORGE_UI_MCP_LLM_URL=mcp_llm.url, TRUEFORGE_UI_MCP_LLM_TOKEN_FILES=token_file,
                          TRUEFORGE_UI_MCP_CI_ENV=ci_env, TRUEFORGE_UI_MCP_DIRS=allowed,
                          TRUEFORGE_UI_MCP_ENABLE="switch_local_model ci_cancel")
    ui = None
    try:
        ui = Ui(clients, ui_environment, directory, free_port())
        port = ui.port
        container = ui.container
        ui.wait_for_agents(["local-operator", "local-assistant"])

        listed = {name: sorted(tool["name"] for tool in api(port, "GET", "/api/v1/mcp-servers/%s/tools" % name)["data"])
                  for name in ("gucef-llm", "gucef-ci")}
        check(listed["gucef-llm"] == ["ask_local_llm", "list_local_models", "local_llm_status", "switch_local_model"],
              "TrueForge lists the exposed tools of the LLM server only", listed)
        check(listed["gucef-ci"] == ["ci_artifacts", "ci_cancel", "ci_describe", "ci_images", "ci_job_details",
                                     "ci_release_status", "ci_report", "ci_resolve_repo", "ci_status"],
              "TrueForge lists the exposed tools of the CI server only", listed)
        settings = json.dumps(api(port, "GET", "/api/v1/settings/mcp-servers"))
        check(test_mcpgate.TOKEN not in settings, "TrueForge has no token of the MCP servers", settings)

        session = api(port, "POST", "/api/v1/sessions", {"agent": {"name": "local-operator"}})["data"]["id"]

        def ask(text):
            return turn(port, session, {"type": "user.message", "content": text})

        def waiting(events):
            return [event for event in events if event.get("type") == "tool.approval_required"]

        events = ask("CALL local_llm_status {}")
        check(not waiting(events) and events[-1]["state"]["status"] == "done", "a read-only tool runs without approval",
              events[-4:])
        check(len(calls(mcp_llm, "local_llm_status")) == 1, "it reached the server", mcp_llm.requests)
        check(mcp_llm.headers[-1]["Authorization"] == "Bearer " + test_mcpgate.TOKEN, "with the token the host added")
        check(not any(name.endswith(("run_and_digest", "delegate_to_local_llm", "ci_deploy", "ci_submit",
                                     "brand_new_tool")) for name in llm.offered),
              "the model is not told about tools that are off", llm.offered)

        events = ask("CALL run_and_digest {}")
        check("NO TOOL run_and_digest" in json.dumps(events), "a tool that is off cannot be asked for", events[-3:])

        for fake, name, arguments in ((mcp_llm, "switch_local_model", '{"instance":"a","profile":"b"}'),
                                      (mcp_ci, "ci_cancel", '{"run_id":"7"}')):
            for decision in ("deny", "allow"):
                before = len(calls(fake, name))
                events = ask("CALL %s %s" % (name, arguments))
                pending = waiting(events)
                check(pending and events[-1]["state"]["status"] == "paused", "%s waits for approval" % name, events[-5:])
                time.sleep(2)
                check(len(calls(fake, name)) == before, "%s has not run while it waits" % name)
                approval = {"status": decision}
                events = decide(port, session, events, approval)
                check(events and events[-1]["state"]["status"] == "done", "the turn ends after %s" % decision, events[-4:])
                check(len(calls(fake, name)) == before + (1 if decision == "allow" else 0),
                      "%s %s" % (name, "runs once approved" if decision == "allow" else "does not run when denied"),
                      fake.calls())

        # agents someone makes: with the default approvals of TrueForge the marks the gate puts on the tools gate them;
        # approval is a setting of the agent, so one made without it calls whatever the gate offers
        for approvals, gated in ((None, True), ([], False)):
            entry = {"name": "gucef-ci", "enable_tools": ["@all"], "preload": True}
            if approvals is not None:
                entry["require_approval_for_tools"] = approvals
            session = api(port, "POST", "/api/v1/sessions", {"agent": {"spec": {
                "model": {"name": "local-llm/local"}, "mcp_servers": [entry],
                "config": {"iteration_limit": 5, "sandbox": {"enabled": False}}}}})["data"]["id"]
            before = len(calls(mcp_ci, "ci_cancel"))
            events = ask('CALL ci_cancel {"run_id":"8"}')
            check(bool(waiting(events)) == gated and len(calls(mcp_ci, "ci_cancel")) == before + (0 if gated else 1),
                  "an agent with %s approvals: %s" % ("default" if gated else "no",
                                                      "ci_cancel waits" if gated else "ci_cancel runs (not a boundary)"),
                  events[-4:])

        # what the container itself can do, whatever TrueForge is configured to do
        probe = """
const http = require('http'), net = require('net'), fs = require('fs');
const post = (body) => new Promise((resolve) => {
  const r = http.request({ socketPath: '/run/llm/mcp.sock', path: '/llm/mcp', method: 'POST',
    headers: { 'content-type': 'application/json', 'content-length': Buffer.byteLength(body) } }, (s) => {
    let d = ''; s.on('data', (c) => d += c); s.on('end', () => resolve(s.statusCode + ' ' + d)); });
  r.end(body); });
const connect = (host, port) => new Promise((resolve) => {
  const s = net.connect({ host, port }); s.setTimeout(3000, () => { s.destroy(); resolve('timeout'); });
  s.on('connect', () => { s.destroy(); resolve('connected'); }); s.on('error', (e) => resolve(e.code)); });
(async () => {
  console.log('hidden: ' + await post(JSON.stringify({ jsonrpc: '2.0', id: 1, method: 'tools/call',
    params: { name: 'run_and_digest', arguments: { command: 'make', working_dir: '/' } } })));
  console.log('outside: ' + await post(JSON.stringify({ jsonrpc: '2.0', id: 2, method: 'tools/call',
    params: { name: 'ask_local_llm', arguments: { question: 'q', paths: ['/etc/passwd'] } } })));
  console.log('network: ' + await connect('127.0.0.1', MCP_PORT) + ' ' + await connect('192.0.2.1', 80));
  console.log('interfaces: ' + Object.keys(require('os').networkInterfaces()).join(','));
  console.log('environment: ' + JSON.stringify(process.env));
})();
""".replace("MCP_PORT", str(mcp_llm.server.server_address[1]))
        result = subprocess.run(["docker", "exec", container, "/opt/trueforge/node", "-e", probe],
                                capture_output=True, text=True, timeout=60)
        out = result.stdout + result.stderr
        check("hidden: 200" in out and "is not offered to TrueForge" in out and "outside: 200" in out and
              "not below an allowed directory" in out, "the host refuses hidden tools and paths from the container", out)
        check("network: ECONNREFUSED ENETUNREACH" in out and "interfaces: lo\n" in out,
              "the container has no network and cannot reach the servers of the host", out)
        inspect = subprocess.run(["docker", "inspect", container], capture_output=True, text=True, timeout=30).stdout
        found = subprocess.run(["docker", "exec", container, "grep", "-r", "-a", "-l", "-e", test_mcpgate.TOKEN,
                                "-e", LLM_KEY, "/data", "/workspace", "/agent-home", "/run/llm"],
                               capture_output=True, text=True, timeout=60).stdout
        for secret in (test_mcpgate.TOKEN, LLM_KEY):
            check(secret not in out and secret not in inspect and not found,
                  "no token or key in the environment or files of the container", found)
        check(calls(mcp_llm, "run_and_digest") == [] and calls(mcp_llm, "ask_local_llm") == [],
              "nothing refused reached the server")
    finally:
        if ui is not None:
            ui.close()

    # a delegated task: read-only tools, on its directory, and never a tool that delegates
    task_environment = dict(common, TRUEFORGE_MCP="true", TRUEFORGE_MCP_LLM_URL=mcp_llm.url,
                            TRUEFORGE_MCP_LLM_TOKEN_FILES=token_file, TRUEFORGE_MCP_CI_ENV=ci_env,
                            TRUEFORGE_MCP_ENABLE="delegate_to_local_llm switch_local_model",
                            TRUEFORGE_TIME_LIMIT="120")
    for tool, expected in (("local_llm_status", "RESULT"), ("delegate_to_local_llm", "NO TOOL"),
                           ("switch_local_model", "NO TOOL")):
        before = len(mcp_llm.calls())
        result = subprocess.run(["bash", os.path.join(clients, "trueforge-agent.sh"), "-C", allowed,
                                 "CALL %s {}" % tool], env=task_environment, capture_output=True, text=True,
                                timeout=180)
        check(result.returncode == 0 and expected in result.stdout and
              len(mcp_llm.calls()) == before + (1 if expected == "RESULT" else 0),
              "a delegated task and %s: %s" % (tool, expected), result.stdout + result.stderr)
    offered = llm.offered
    check(any(name.endswith("ci_status") for name in offered) and
          not any(name.endswith(("delegate_to_local_llm", "delegate_batch", "run_and_digest", "ci_submit",
                                 "switch_local_model")) for name in offered),
          "a delegated task is offered read-only tools only", offered)
    ask_question(clients, common, directory, llm)
    if programs:
        real_servers(clients, common, directory, llm, programs)
    print("PASSED")


if __name__ == "__main__":
    if not 3 <= len(sys.argv) <= 5:
        sys.exit(__doc__)
    run(*sys.argv[1:])
