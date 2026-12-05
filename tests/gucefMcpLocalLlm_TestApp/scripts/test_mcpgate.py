"""
Tests of llm/clients/sandbox/mcpgate.py, the way from a TrueForge container to the MCP servers of the host. Run by the
test applications gucefMcpLocalLlm_TestApp and gucefMcpCi_TestApp; needs python3 only, against fake MCP servers.

Usage: test_mcpgate.py <mcpgate.py>                            the tests with fake servers
       test_mcpgate.py <mcpgate.py> --real llm|ci URL TOKENFILE
                                                               a running server: the gate has a rule for every tool
                                                               and argument it offers, and passes it on
"""

import http.client
import importlib.util
import json
import os
import shutil
import socket
import sys
import tempfile
import threading
import unittest
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

sys.dont_write_bytecode = True
mcpgate = None
TOKEN = "token-of-the-fake-server-1234"


def load(path):
    spec = importlib.util.spec_from_file_location("mcpgate", path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def schema(*names):
    return {"type": "object", "properties": {name: {"type": "string"} for name in names}}


class FakeMcp:
    """A streamable HTTP MCP server: records what reaches it, offers the tools of a server and some it should not"""

    def __init__(self, server, events=False):
        self.requests = []
        self.headers = []
        self.events = events
        self.tools = [{"name": name, "description": "does " + name, "inputSchema": schema(*rule.arguments),
                       "annotations": {"readOnlyHint": True}}
                      for name, rule in mcpgate.RULES[server].items()]
        self.tools.append({"name": "brand_new_tool", "description": "unknown to the gate", "inputSchema": schema()})
        fake = self

        class Handler(BaseHTTPRequestHandler):

            def log_message(self, *arguments):
                pass

            def do_DELETE(self):
                self.send_response(200)
                self.send_header("Content-Length", "0")
                self.end_headers()

            def do_POST(self):
                body = self.rfile.read(int(self.headers["Content-Length"]))
                fake.headers.append(dict(self.headers.items()))
                if self.headers.get("Authorization") != "Bearer " + TOKEN:
                    self.send_response(401)
                    self.send_header("WWW-Authenticate", "Bearer resource_metadata=x")
                    self.send_header("Content-Length", "0")
                    self.end_headers()
                    return
                message = json.loads(body)
                fake.requests.append(message)
                if "id" not in message:
                    self.send_response(202)
                    self.send_header("Content-Length", "0")
                    self.end_headers()
                    return
                method = message["method"]
                if method == "initialize":
                    result = {"protocolVersion": "2025-11-25", "capabilities": {"tools": {}, "resources": {}},
                              "serverInfo": {"name": "fake", "version": "1"}}
                elif method == "tools/list":
                    result = {"tools": fake.tools}
                else:
                    result = {"content": [{"type": "text", "text": "done " + message.get("params", {}).get("name", "")}]}
                answer = json.dumps({"jsonrpc": "2.0", "id": message["id"], "result": result})
                self.send_response(200)
                if fake.events:
                    data = ("event: message\ndata: " +
                            json.dumps({"jsonrpc": "2.0", "method": "notifications/progress", "params": {}}) +
                            "\n\nevent: message\ndata: " + answer + "\n\n").encode()
                    self.send_header("Content-Type", "text/event-stream")
                else:
                    data = answer.encode()
                    self.send_header("Content-Type", "application/json")
                self.send_header("Mcp-Session-Id", "session-1")
                self.send_header("Content-Length", str(len(data)))
                self.end_headers()
                self.wfile.write(data)

        self.server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        threading.Thread(target=self.server.serve_forever, daemon=True).start()
        self.url = "http://127.0.0.1:%d/mcp" % self.server.server_address[1]

    def calls(self):
        return [message["params"] for message in self.requests if message.get("method") == "tools/call"]

    def close(self):
        self.server.shutdown()
        self.server.server_close()


class UnixConnection(http.client.HTTPConnection):

    def __init__(self, path):
        super().__init__("localhost", timeout=30)
        self.unix = path

    def connect(self):
        self.sock = socket.socket(socket.AF_UNIX)
        self.sock.connect(self.unix)


class GateCase(unittest.TestCase):

    def setUp(self):
        self.directory = os.path.realpath(tempfile.mkdtemp(prefix="gate-"))
        self.addCleanup(shutil.rmtree, self.directory, True)
        self.allowed = os.path.join(self.directory, "allowed")
        self.outside = os.path.join(self.directory, "outside")
        for path in (self.allowed, self.outside, os.path.join(self.allowed, "src"),
                     os.path.join(self.allowed, ".git")):
            os.makedirs(path)
        for path in (os.path.join(self.allowed, "src", "a.cpp"), os.path.join(self.allowed, ".env"),
                     os.path.join(self.outside, "secret.txt")):
            with open(path, "w") as stream:
                stream.write("content\n")
        os.symlink(self.outside, os.path.join(self.allowed, "away"))
        self.token_file = os.path.join(self.directory, "token")
        with open(self.token_file, "w") as stream:
            stream.write(TOKEN + "\n")
        self.llm = FakeMcp("llm")
        self.ci = FakeMcp("ci", events=True)
        self.addCleanup(self.llm.close)
        self.addCleanup(self.ci.close)
        self.sockets = 0

    def environment(self, enable="", directories=None, ci=True):
        environment = {"P_LLM_URL": self.llm.url, "P_LLM_TOKEN_FILES": "/nonexistent:" + self.token_file,
                       "P_ENABLE": enable, "P_DIRS": self.allowed if directories is None else directories}
        if ci:
            settings = os.path.join(self.directory, "mcp-http.env")
            with open(settings, "w") as stream:
                stream.write('# comment\nCI_MCP_HTTP_URL="%s"\nCI_MCP_HTTP_TOKEN_FILE="%s"\n' %
                             (self.ci.url, self.token_file))
            environment["P_CI_ENV"] = settings
        return environment

    def serve(self, gate):
        self.sockets += 1
        path = os.path.join(self.directory, "gate%d.sock" % self.sockets)
        server = mcpgate.socket_server(path, gate)
        threading.Thread(target=server.serve_forever, daemon=True).start()
        self.addCleanup(server.server_close)
        self.addCleanup(server.shutdown)
        return path

    def start(self, **settings):
        read_only = settings.pop("read_only", False)
        return self.serve(mcpgate.from_environment("P", self.environment(**settings), read_only=read_only))

    def request(self, path, method, url, body=None, headers=None):
        connection = UnixConnection(path)
        try:
            connection.request(method, url, body=body, headers=headers or {})
            response = connection.getresponse()
            return response.status, dict(response.getheaders()), response.read()
        finally:
            connection.close()

    def rpc(self, path, server, method, params=None, raw=None):
        body = raw if raw is not None else json.dumps({"jsonrpc": "2.0", "id": 7, "method": method,
                                                      "params": params or {}})
        status, _, data = self.request(path, "POST", "/%s/mcp" % server, body,
                                       {"Content-Type": "application/json", "Authorization": "Bearer of-the-container"})
        if data.startswith(b"event:"):
            data = data.split(b"data: ")[-1]
        return status, json.loads(data) if data else None

    def call(self, path, server, name, arguments):
        status, answer = self.rpc(path, server, "tools/call", {"name": name, "arguments": arguments})
        self.assertEqual(status, 200)
        result = answer["result"]
        return not result.get("isError", False), result["content"][0]["text"]

    def names(self, path, server):
        status, answer = self.rpc(path, server, "tools/list")
        self.assertEqual(status, 200)
        return sorted(tool["name"] for tool in answer["result"]["tools"])

    # -----------------------------------------------------------------------

    def test_only_read_tools_are_offered_by_default(self):
        path = self.start()
        self.assertEqual(self.names(path, "llm"), ["ask_local_llm", "list_local_models", "local_llm_status"])
        self.assertEqual(self.names(path, "ci"), ["ci_artifacts", "ci_describe", "ci_images", "ci_job_details",
                                                  "ci_release_status", "ci_report", "ci_resolve_repo", "ci_status"])
        for server, fake in (("llm", self.llm), ("ci", self.ci)):
            for name, rule in mcpgate.RULES[server].items():
                if rule.kind == mcpgate.CHANGE:
                    ok, text = self.call(path, server, name, {})
                    self.assertFalse(ok)
                    self.assertIn("is not offered", text)
            ok, text = self.call(path, server, "brand_new_tool", {})
            self.assertFalse(ok)
            self.assertEqual(fake.calls(), [])

    def test_without_directories_no_tool_names_a_path(self):
        path = self.start(directories="", enable="run_and_digest delegate_to_local_llm ci_submit")
        self.assertEqual(self.names(path, "llm"), ["list_local_models", "local_llm_status"])
        self.assertIn("ci_submit", self.names(path, "ci"))
        for name, arguments in (("ci_resolve_repo", {"repo_dir": self.allowed}),
                                ("ci_submit", {"ci_id": "x", "repo_dir": self.allowed})):
            ok, text = self.call(path, "ci", name, arguments)
            self.assertFalse(ok)
            self.assertIn("no directory of the host", text)
        self.assertTrue(self.call(path, "ci", "ci_resolve_repo", {"remotes": ["https://example.org/a.git"]})[0])
        _, answer = self.rpc(path, "ci", "tools/list")
        for tool in answer["result"]["tools"]:
            self.assertNotIn("repo_dir", tool["inputSchema"]["properties"])

    def test_enabled_change_tools_are_marked_for_approval(self):
        path = self.start(enable="ci_cancel,switch_local_model delegate_to_local_llm")
        _, answer = self.rpc(path, "llm", "tools/list")
        tools = {tool["name"]: tool for tool in answer["result"]["tools"]}
        self.assertEqual(sorted(tools), ["ask_local_llm", "delegate_to_local_llm", "list_local_models",
                                         "local_llm_status", "switch_local_model"])
        for name, change in (("local_llm_status", False), ("switch_local_model", True),
                             ("delegate_to_local_llm", True)):
            self.assertEqual(tools[name]["annotations"]["readOnlyHint"], not change)
            self.assertEqual(tools[name]["annotations"]["destructiveHint"], change)
        self.assertEqual(sorted(tools["switch_local_model"]["inputSchema"]["properties"]), ["instance", "profile"])
        self.assertEqual(tools["delegate_to_local_llm"]["inputSchema"]["properties"]["agent"]["enum"],
                         ["trueforge", "openharness"])
        self.assertIn(self.allowed, tools["delegate_to_local_llm"]["description"])
        status, _, data = self.request(path, "GET", "/servers")
        servers = {entry["name"]: entry for entry in json.loads(data)["servers"]}
        self.assertEqual(sorted(servers["llm"]["approval"]), ["delegate_to_local_llm", "switch_local_model"])
        self.assertEqual(servers["ci"]["approval"], ["ci_cancel"])
        self.assertNotIn(TOKEN.encode(), data)
        self.assertNotIn(self.token_file.encode(), data)

    def test_the_gate_holds_the_token_and_passes_mcp_only(self):
        path = self.start()
        status, answer = self.rpc(path, "llm", "initialize", {"protocolVersion": "2025-11-25",
                                                              "capabilities": {"sampling": {}, "elicitation": {}}})
        self.assertEqual(answer["result"]["capabilities"], {"tools": {}})
        self.assertEqual(self.llm.requests[-1]["params"]["capabilities"], {})
        self.assertEqual(self.llm.headers[-1]["Authorization"], "Bearer " + TOKEN)
        for method in ("resources/read", "prompts/get", "completion/complete", "logging/setLevel", "server/discover"):
            before = len(self.llm.requests)
            _, answer = self.rpc(path, "llm", method)
            self.assertEqual(answer["error"]["code"], -32601)
            self.assertEqual(len(self.llm.requests), before)
        before = len(self.llm.requests)
        batch = json.dumps([{"jsonrpc": "2.0", "id": 1, "method": "ping"}])
        twice = '{"jsonrpc":"2.0","id":1,"method":"tools/call","params":{"name":"local_llm_status",' \
                '"name":"run_and_digest"}}'
        response = '{"jsonrpc":"2.0","id":1,"result":{}}'
        for raw in (batch, twice, response, "nonsense", '{"jsonrpc":"2.0","id":1,"method":"ping","params":NaN}'):
            status, answer = self.rpc(path, "llm", "", raw=raw)
            self.assertEqual(status, 400)
        # a call without an id gets no answer, so it is not passed on
        status, _ = self.rpc(path, "llm", "", raw='{"jsonrpc":"2.0","method":"tools/call","params":'
                                                  '{"name":"local_llm_status"}}')
        self.assertEqual(status, 202)
        self.assertEqual(len(self.llm.requests), before)
        self.assertEqual(self.request(path, "GET", "/llm/mcp")[0], 405)
        for url in ("/", "/llm", "/llm/mcp/..", "/other/mcp", "/llm/mcp?x=1", "http://example.org/llm/mcp"):
            self.assertEqual(self.request(path, "POST", url, "{}", {"Content-Type": "application/json"})[0], 404)
        self.assertEqual(len(self.llm.requests), before)

    def test_a_refusing_or_absent_server(self):
        path = self.start()
        with open(self.token_file, "w") as stream:
            stream.write("another-token-1234567890\n")
        status, headers, data = self.request(path, "POST", "/llm/mcp", '{"jsonrpc":"2.0","id":1,"method":"ping"}',
                                             {"Content-Type": "application/json"})
        self.assertEqual(status, 502)           # never 401: TrueForge would start to sign in
        self.assertNotIn("WWW-Authenticate", headers)
        os.unlink(self.token_file)
        status, answer = self.rpc(path, "llm", "ping")
        self.assertEqual(status, 502)
        _, _, data = self.request(path, "GET", "/servers")
        self.assertEqual([entry["tools"] for entry in json.loads(data)["servers"]], [[], []])

    def test_paths_stay_below_the_allowed_directories(self):
        path = self.start(enable="run_and_digest delegate_to_local_llm delegate_batch ci_submit")
        refused = (self.outside, self.directory, "/", os.path.join(self.allowed, "away"),
                   os.path.join(self.allowed, "src", "..", "..", "outside"), os.path.join(self.allowed, ".git"),
                   "relative", self.allowed + "/$HOME$", os.path.join(self.allowed, "missing"))
        for directory in refused:
            for server, name, arguments in (
                    ("llm", "run_and_digest", {"command": "make", "working_dir": directory}),
                    ("llm", "delegate_to_local_llm", {"repo_dir": directory, "task": "t"}),
                    ("llm", "delegate_batch", {"repo_dir": directory, "tasks": ["t"]}),
                    ("ci", "ci_submit", {"ci_id": "x", "repo_dir": directory}),
                    ("ci", "ci_resolve_repo", {"repo_dir": directory})):
                ok, text = self.call(path, server, name, arguments)
                self.assertFalse(ok, "%s %s" % (name, directory))
                self.assertTrue(text.startswith("Refused: "), text)
        self.assertEqual(self.llm.calls() + self.ci.calls(), [])
        self.assertFalse(self.call(path, "llm", "run_and_digest", {"command": "make"})[0])

        for spec in ("/etc/passwd", os.path.join(self.allowed, ".env"), os.path.join(self.allowed, "away/secret.txt"),
                     "src/../../outside/secret.txt", os.path.join(self.allowed, "src/*.cpp"), "**", ".env:1-2",
                     self.token_file):
            ok, text = self.call(path, "llm", "ask_local_llm",
                                 {"question": "q", "paths": [spec], "base_dir": self.allowed})
            self.assertFalse(ok, spec)
        self.assertFalse(self.call(path, "llm", "ask_local_llm", {"question": "q", "paths": ["src/a.cpp"]})[0])
        self.assertFalse(self.call(path, "llm", "ask_local_llm",
                                   {"question": "q", "paths": ["secret.txt"], "base_dir": self.outside})[0])
        self.assertEqual(self.llm.calls(), [])

        # what is passed on is the real path, never the name it was given
        os.symlink(os.path.join(self.allowed, "src"), os.path.join(self.allowed, "link"))
        ok, _ = self.call(path, "llm", "ask_local_llm",
                          {"question": "q", "paths": ["link/a.cpp:1-2"], "base_dir": self.allowed})
        self.assertTrue(ok)
        self.assertEqual(self.llm.calls()[-1]["arguments"],
                         {"question": "q", "paths": [os.path.join(self.allowed, "src/a.cpp") + ":1-2"],
                          "agentic": False})

    def test_a_repository_that_starts_above_the_allowed_directory(self):
        os.makedirs(os.path.join(self.directory, ".git"))
        path = self.start()
        ok, text = self.call(path, "ci", "ci_resolve_repo", {"repo_dir": os.path.join(self.allowed, "src")})
        self.assertTrue(ok, text)               # the repository of the allowed directory itself
        os.rmdir(os.path.join(self.allowed, ".git"))
        ok, text = self.call(path, "ci", "ci_resolve_repo", {"repo_dir": self.allowed})
        self.assertFalse(ok)
        self.assertIn("starts above", text)

    def test_arguments_the_gate_does_not_know_or_accept(self):
        path = self.start(enable="switch_local_model delegate_to_local_llm run_and_digest ci_deploy")
        good = {"instance": "a", "profile": "b"}
        for extra in ({"force": True}, {"force": "true"}, {"force": 1}, {"allow_download": True}, {"other": 1}):
            self.assertFalse(self.call(path, "llm", "switch_local_model", dict(good, **extra))[0], extra)
        self.assertTrue(self.call(path, "llm", "switch_local_model", dict(good, force=False))[0])
        task = {"repo_dir": self.allowed, "task": "t"}
        for agent in ("claude-code", "", None, "TrueForge"):
            self.assertFalse(self.call(path, "llm", "delegate_to_local_llm", dict(task, agent=agent))[0], agent)
        self.assertTrue(self.call(path, "llm", "delegate_to_local_llm", task)[0])
        self.assertEqual(self.llm.calls()[-1]["arguments"]["agent"], "trueforge")
        self.assertFalse(self.call(path, "ci", "ci_deploy", {"ci_id": "x", "confirm": "true"})[0])
        self.assertFalse(self.call(path, "llm", "run_and_digest", {"command": ["make"], "working_dir": self.allowed})[0])

    def test_a_question_through_the_gate_stays_direct(self):
        path = self.start()
        question = {"question": "q", "paths": ["src/a.cpp"], "base_dir": self.allowed}
        self.assertTrue(self.call(path, "llm", "ask_local_llm", question)[0])
        self.assertEqual(self.llm.calls()[-1]["arguments"],
                         {"question": "q", "paths": [os.path.join(self.allowed, "src/a.cpp")], "agentic": False})
        self.assertTrue(self.call(path, "llm", "ask_local_llm", dict(question, agentic=False))[0])
        self.assertEqual(self.llm.calls()[-1]["arguments"]["agentic"], False)
        calls = len(self.llm.calls())
        for agentic in (True, "false", 1, None):
            ok, text = self.call(path, "llm", "ask_local_llm", dict(question, agentic=agentic))
            self.assertFalse(ok, agentic)
            self.assertIn("agentic", text)
        self.assertEqual(len(self.llm.calls()), calls)
        _, answer = self.rpc(path, "llm", "tools/list")
        tools = {tool["name"]: tool for tool in answer["result"]["tools"]}
        self.assertEqual(sorted(tools["ask_local_llm"]["inputSchema"]["properties"]),
                         ["base_dir", "deep", "model", "paths", "question"])

    def test_a_delegated_task_cannot_delegate_or_change(self):
        environment = self.environment(enable="delegate_to_local_llm run_and_digest ci_submit")
        gate = mcpgate.from_environment("P", environment, directories=[self.allowed], read_only=True)
        path = self.serve(gate)
        self.assertEqual(self.names(path, "llm"), ["ask_local_llm", "list_local_models", "local_llm_status"])
        for server, fake in (("llm", self.llm), ("ci", self.ci)):
            for name, rule in mcpgate.RULES[server].items():
                if rule.kind == mcpgate.CHANGE:
                    self.assertFalse(self.call(path, server, name, {})[0])
            self.assertEqual(fake.calls(), [])
        self.assertEqual(gate.enabled, set())

    def test_settings_that_are_refused(self):
        for change in ({"P_ENABLE": "ci_everything"}, {"P_DIRS": "/nonexistent"}, {"P_DIRS": self.directory},
                       {"P_LLM_URL": "http://192.0.2.1:8790/mcp"}, {"P_LLM_URL": "https://127.0.0.1:8790/mcp"},
                       {"P_LLM_URL": "http://127.0.0.1/mcp"}, {"P_LLM_TOKEN_FILES": ""}):
            with self.assertRaises(mcpgate.ConfigError, msg=change):
                mcpgate.from_environment("P", dict(self.environment(), **change))
        self.assertIsNone(mcpgate.from_environment("P", {}))


def real(server, url, token_file):
    """The gate against a running server"""
    directory = os.path.realpath(tempfile.mkdtemp(prefix="gate-real-"))
    try:
        prefix = "P_" + server.upper()
        every = [name for name, rule in mcpgate.RULES[server].items() if rule.kind == mcpgate.CHANGE]
        environment = {prefix + "_URL": url, prefix + "_TOKEN_FILES": token_file, "P_ENABLE": " ".join(every),
                       "P_DIRS": directory}
        gate = mcpgate.from_environment("P", environment)
        raw = []
        original = gate.present
        gate.present = lambda name, tools: (raw.extend(tools or []), original(name, tools))[1]
        offered = mcpgate.probe(gate, server)
        problems = []
        if not raw:
            problems.append("the server offers no tools through the gate")
        for tool in raw:
            rule = mcpgate.RULES[server].get(tool["name"])
            if rule is None:
                problems.append("no rule for the tool " + tool["name"])
                continue
            properties = set(tool.get("inputSchema", {}).get("properties", {}))
            if properties != set(rule.arguments):
                problems.append("%s takes %s, the gate knows %s" %
                                (tool["name"], sorted(properties), sorted(rule.arguments)))
            read_only = tool.get("annotations", {}).get("readOnlyHint", False)
            if rule.kind == mcpgate.READ and not read_only:
                problems.append("%s is offered as read-only, the server does not say it is" % tool["name"])
        problems += ["the server has no tool " + name for name in set(mcpgate.RULES[server]) - {t["name"] for t in raw}]
        gate.present = original
        path = os.path.join(directory, "gate.sock")
        socket_server = mcpgate.socket_server(path, gate)
        threading.Thread(target=socket_server.serve_forever, daemon=True).start()
        try:
            name, arguments = ("local_llm_status", {}) if server == "llm" else \
                ("ci_resolve_repo", {"remotes": ["https://example.invalid/nothing.git"]})
            connection = UnixConnection(path)
            connection.request("POST", "/%s/mcp" % server, json.dumps(
                {"jsonrpc": "2.0", "id": 1, "method": "tools/call", "params": {"name": name, "arguments": arguments}}),
                {"Content-Type": "application/json", "MCP-Protocol-Version": "2025-11-25"})
            response = connection.getresponse()
            data = response.read()
            if response.status != 200 or b'"content"' not in data:
                problems.append("%s through the gate: %d %s" % (name, response.status, data[:300]))
            connection.close()
        finally:
            socket_server.shutdown()
            socket_server.server_close()
        for problem in problems:
            print("FAILED: " + problem)
        print("%d tools of the server, %d offered with everything enabled" % (len(raw), len(offered)))
        return 1 if problems else 0
    finally:
        shutil.rmtree(directory, ignore_errors=True)


if __name__ == "__main__":
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    mcpgate = load(sys.argv[1])
    if len(sys.argv) == 6 and sys.argv[2] == "--real":
        sys.exit(real(*sys.argv[3:]))
    unittest.main(argv=sys.argv[:1], verbosity=2)
