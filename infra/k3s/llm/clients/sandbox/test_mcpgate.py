"""
Tests of the profile gate of mcpgate.py and the profile task mode of trueforge/host.py, against an HTTPS MCP stub of the
upstream in this process. Certificates are made with the openssl command in a temporary directory. No container runs.

Run: python3 -B -m unittest discover -s infra/k3s/llm/clients/sandbox -p 'test_*.py' -v
(with node in PATH the approval entry of harness.mjs is checked too)
"""

import contextlib
import http.client
import io
import json
import os
import shutil
import signal
import socket
import ssl
import subprocess
import sys
import tempfile
import threading
import unittest
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.realpath(__file__))
TRUEFORGE = os.path.join(HERE, "..", "trueforge")
sys.path.insert(0, HERE)
sys.path.insert(0, TRUEFORGE)
import mcpgate          # noqa: E402
import sandbox         # noqa: E402

TOKEN = "upstream-test-token-0123456789abcdef"
SECRET_VALUE = "value-that-must-not-be-logged-7f3a"


# ---------------------------------------------------------------------------
# Certificates
# ---------------------------------------------------------------------------

def openssl(*arguments, cwd):
    subprocess.run(["openssl"] + list(arguments), cwd=cwd, check=True, stdin=subprocess.DEVNULL,
                   stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)


def make_ca(directory, name):
    openssl("req", "-x509", "-newkey", "ec", "-pkeyopt", "ec_paramgen_curve:prime256v1", "-nodes",
            "-keyout", name + ".key", "-out", name + ".crt", "-days", "2", "-subj", "/CN=" + name,
            "-addext", "basicConstraints=critical,CA:TRUE", "-addext", "keyUsage=critical,keyCertSign,cRLSign",
            cwd=directory)
    return os.path.join(directory, name + ".crt")


def make_server_certificate(directory, ca, name, alt_names):
    with open(os.path.join(directory, name + ".ext"), "w") as stream:
        stream.write("subjectAltName=%s\nbasicConstraints=critical,CA:FALSE\nkeyUsage=critical,digitalSignature\n"
                     "extendedKeyUsage=serverAuth\nsubjectKeyIdentifier=hash\nauthorityKeyIdentifier=keyid\n" % alt_names)
    openssl("req", "-newkey", "ec", "-pkeyopt", "ec_paramgen_curve:prime256v1", "-nodes", "-keyout", name + ".key",
            "-out", name + ".csr", "-subj", "/CN=" + name, cwd=directory)
    openssl("x509", "-req", "-in", name + ".csr", "-CA", ca + ".crt", "-CAkey", ca + ".key", "-CAcreateserial",
            "-out", name + ".crt", "-days", "2", "-extfile", name + ".ext", cwd=directory)
    return os.path.join(directory, name + ".crt"), os.path.join(directory, name + ".key")


# ---------------------------------------------------------------------------
# The upstream: an MCP stub over HTTPS
# ---------------------------------------------------------------------------

UPSTREAM_TOOLS = [
    {"name": "get_summary", "description": "A summary",
     "inputSchema": {"type": "object", "properties": {"account": {"type": "string"}, "detail": {"type": "boolean"}}},
     "annotations": {"readOnlyHint": True, "title": "Summary"}},
    {"name": "make_note", "description": "Adds a note",
     "inputSchema": {"type": "object", "properties": {"text": {"type": "string"}}},
     "annotations": {"readOnlyHint": False, "destructiveHint": False}},
    {"name": "big_result", "description": "A large result", "inputSchema": {"type": "object"}},
    {"name": "not_allowed", "description": "Not in any profile", "inputSchema": {"type": "object"}},
]


class Upstream:

    def __init__(self, certificate, key, tools=UPSTREAM_TOOLS):
        self.calls = []                 # (name, arguments) of the tools/call requests that arrived
        self.authorizations = set()
        self.methods = []
        upstream = self

        class Handler(BaseHTTPRequestHandler):

            def log_message(self, *arguments):
                pass

            def answer(self, status, content=None, headers=()):
                body = b"" if content is None else json.dumps(content).encode()
                self.send_response(status)
                if content is not None:
                    self.send_header("Content-Type", "application/json")
                self.send_header("Content-Length", str(len(body)))
                for name, value in headers:
                    self.send_header(name, value)
                self.end_headers()
                self.wfile.write(body)

            def do_DELETE(self):
                self.answer(200)

            def do_POST(self):
                upstream.authorizations.add(self.headers.get("Authorization", ""))
                if self.headers.get("Authorization") != "Bearer " + TOKEN:
                    self.answer(401)
                    return
                message = json.loads(self.rfile.read(int(self.headers["Content-Length"])))
                method = message.get("method")
                upstream.methods.append(method)
                if "id" not in message:
                    self.answer(202)
                    return
                reply = {"jsonrpc": "2.0", "id": message["id"]}
                if method == "initialize":
                    reply["result"] = {"protocolVersion": mcpgate.PROTOCOL_VERSION, "capabilities": {"tools": {}},
                                       "serverInfo": {"name": "stub", "version": "1"}}
                    self.answer(200, reply, (("Mcp-Session-Id", "stub-session"),))
                    return
                if method == "ping":
                    reply["result"] = {}
                elif method == "tools/list":
                    reply["result"] = {"tools": tools}
                elif method == "tools/call":
                    name = message["params"]["name"]
                    arguments = message["params"].get("arguments")
                    upstream.calls.append((name, arguments))
                    text = "x" * 5000 if name == "big_result" else json.dumps(arguments)
                    reply["result"] = {"content": [{"type": "text", "text": text}]}
                else:
                    reply["error"] = {"code": -32601, "message": "unknown method"}
                self.answer(200, reply)

        self.server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        self.server.daemon_threads = True
        if certificate:
            context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
            context.load_cert_chain(certificate, key)
            self.server.socket = context.wrap_socket(self.server.socket, server_side=True)
        self.port = self.server.server_address[1]
        self.thread = threading.Thread(target=self.server.serve_forever, daemon=True)
        self.thread.start()

    def close(self):
        self.server.shutdown()
        self.server.server_close()


# ---------------------------------------------------------------------------
# The client side of the gate: what the container sends over the unix socket
# ---------------------------------------------------------------------------

class UnixConnection(http.client.HTTPConnection):

    def __init__(self, path):
        http.client.HTTPConnection.__init__(self, "localhost", timeout=30)
        self.socket_path = path

    def connect(self):
        self.sock = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        self.sock.settimeout(30)
        self.sock.connect(self.socket_path)


class GateClient:

    def __init__(self, path):
        self.path = path
        self.session = None
        self.identifier = 0

    def request(self, method, url, content=None):
        connection = UnixConnection(self.path)
        try:
            body = None if content is None else json.dumps(content).encode()
            headers = {"Content-Type": "application/json"} if body is not None else {}
            if self.session:
                headers["Mcp-Session-Id"] = self.session
            connection.request(method, url, body=body, headers=headers)
            response = connection.getresponse()
            data = response.read()
            if response.getheader("Mcp-Session-Id"):
                self.session = response.getheader("Mcp-Session-Id")
            return response.status, (json.loads(data) if data else None)
        finally:
            connection.close()

    def rpc(self, method, params=None):
        self.identifier += 1
        status, answer = self.request("POST", "/profile/mcp", {"jsonrpc": "2.0", "id": self.identifier,
                                                              "method": method, "params": params or {}})
        return answer

    def call(self, name, arguments):
        return self.rpc("tools/call", {"name": name, "arguments": arguments})["result"]


def result_text(result):
    return "".join(part.get("text", "") for part in result.get("content", []))


# ---------------------------------------------------------------------------
# The tests
# ---------------------------------------------------------------------------

class ProfileTestBase(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        if shutil.which("openssl") is None:
            raise unittest.SkipTest("no openssl command")
        cls.pki = tempfile.mkdtemp(prefix="mcpgate-pki-")
        cls.ca = make_ca(cls.pki, "lab-ca")
        cls.other_ca = make_ca(cls.pki, "other-ca")
        certificate, key = make_server_certificate(cls.pki, "lab-ca", "upstream", "IP:127.0.0.1")
        cls.upstream = Upstream(certificate, key)

    @classmethod
    def tearDownClass(cls):
        cls.upstream.close()
        shutil.rmtree(cls.pki, ignore_errors=True)

    def setUp(self):
        self.upstream.calls.clear()
        directory = tempfile.gettempdir()
        self.work = tempfile.mkdtemp(prefix="mg-", dir=directory if len(directory) < 60 else "/tmp")
        self.profiles = os.path.join(self.work, "profiles")
        self.servers = []
        self.logs = []

    def tearDown(self):
        for server in self.servers:
            server.shutdown()
            server.server_close()
        shutil.rmtree(self.work, ignore_errors=True)

    def profile_values(self, name="research", **changes):
        values = {"format": "GUCEF.McpAgentProfile", "version": 1, "name": name,
                  "upstream": {"url": "https://127.0.0.1:%d/mcp" % self.upstream.port, "caFile": self.ca,
                               "tokenFile": "upstream-token"},
                  "tools": {"get_summary": {"maxCalls": 3}, "make_note": {"maxCalls": 2}, "big_result": {"maxCalls": 2},
                            "absent_upstream": {"maxCalls": 1}},
                  "maxCalls": 6, "maxArgumentBytes": 200, "maxResultBytes": 1024, "maxReportBytes": 4096,
                  "timeLimitSeconds": 600, "maxTurns": 12, "agent": "", "model": "", "instructions": "Be brief."}
        values.update(changes)
        return values

    def write_profile(self, values, name="research", text=None, token=TOKEN):
        directory = os.path.join(self.profiles, name)
        os.makedirs(directory, exist_ok=True)
        with open(os.path.join(directory, "upstream-token"), "w") as stream:
            stream.write(token + "\n")
        path = os.path.join(directory, "profile.json")
        with open(path, "w") as stream:
            stream.write(text if text is not None else json.dumps(values))
        return path

    def start_gate(self, gate):
        path = os.path.join(self.work, "mcp.sock")
        server = mcpgate.socket_server(path, gate, log=self.logs.append)
        threading.Thread(target=server.serve_forever, daemon=True).start()
        self.servers.append(server)
        client = GateClient(path)
        answer = client.rpc("initialize", {"protocolVersion": mcpgate.PROTOCOL_VERSION, "capabilities": {},
                                           "clientInfo": {"name": "test", "version": "1"}})
        self.assertIn("result", answer)
        return client

    def gate_and_client(self, **changes):
        gate = mcpgate.Gate.from_profile(self.write_profile(self.profile_values(**changes)))
        names, reason = mcpgate.probe_result(gate, mcpgate.PROFILE)
        self.assertTrue(names, reason)
        return gate, self.start_gate(gate)


class AllowlistTest(ProfileTestBase):

    def test_list_shows_allowlisted_upstream_tools_with_their_annotations(self):
        gate, client = self.gate_and_client()
        tools = client.rpc("tools/list")["result"]["tools"]
        self.assertEqual(sorted(tool["name"] for tool in tools), ["big_result", "get_summary", "make_note"])
        summary = [tool for tool in tools if tool["name"] == "get_summary"][0]
        self.assertEqual(summary["annotations"], {"readOnlyHint": True, "title": "Summary"})
        note = [tool for tool in tools if tool["name"] == "make_note"][0]
        self.assertEqual(note["annotations"], {"readOnlyHint": False, "destructiveHint": False})
        self.assertNotIn("annotations", [tool for tool in tools if tool["name"] == "big_result"][0])

    def test_call_of_a_tool_outside_the_allowlist_is_refused(self):
        gate, client = self.gate_and_client()
        for name in ("not_allowed", "absent_upstream", "local_llm_status"):
            result = client.call(name, {})
            self.assertTrue(result["isError"])
            self.assertTrue(result_text(result).startswith("Refused:"))
        self.assertEqual(self.upstream.calls, [])
        self.assertEqual(gate.accounting(), {"calls": {}, "refused": 3, "limit": False})

    def test_llm_and_ci_are_not_offered(self):
        gate, client = self.gate_and_client()
        self.assertEqual(list(gate.upstreams), ["profile"])
        self.assertEqual(client.request("POST", "/llm/mcp", {"jsonrpc": "2.0", "id": 1, "method": "ping"})[0], 404)
        self.assertEqual(client.request("POST", "/ci/mcp", {"jsonrpc": "2.0", "id": 1, "method": "ping"})[0], 404)
        self.assertEqual([entry["name"] for entry in mcpgate.describe(gate)["servers"]], ["profile"])

    def test_only_initialize_ping_list_and_call_pass(self):
        gate, client = self.gate_and_client()
        self.assertEqual(client.rpc("ping")["result"], {})
        for method in ("resources/list", "prompts/list", "resources/read", "completion/complete"):
            answer = client.rpc(method)
            self.assertEqual(answer["error"]["code"], -32601, method)
        self.assertNotIn("resources/list", self.upstream.methods)

    def test_upstream_gets_the_token_of_the_gate(self):
        self.upstream.authorizations.clear()
        gate, client = self.gate_and_client()
        client.call("get_summary", {})
        self.assertEqual(self.upstream.authorizations, {"Bearer " + TOKEN})


class UpstreamLoadTest(ProfileTestBase):
    """Requests no call limit counts: the tool list is asked once per run, and there is a cap on them"""

    def test_tool_list_is_asked_once(self):
        gate, client = self.gate_and_client()
        listed = self.upstream.methods.count("tools/list")
        for _ in range(5):
            tools = client.rpc("tools/list")["result"]["tools"]
            self.assertEqual(sorted(tool["name"] for tool in tools), ["big_result", "get_summary", "make_note"])
            self.assertEqual([entry["tools"] for entry in mcpgate.describe(gate)["servers"]],
                             [["get_summary", "make_note", "big_result"]])
            status, answer = client.request("GET", "/servers")
            self.assertEqual(status, 200)
        self.assertEqual(self.upstream.methods.count("tools/list"), listed)
        # the kept list is a copy: what a caller does with an answer does not change it
        tools[0]["name"] = "changed"
        self.assertNotIn("changed", [tool["name"] for tool in client.rpc("tools/list")["result"]["tools"]])
        # calls still go through and are counted
        self.assertFalse(client.call("get_summary", {}).get("isError"))
        self.assertEqual(gate.accounting()["calls"], {"get_summary": 1})

    def test_probe_without_tools_keeps_nothing(self):
        values = self.profile_values()
        values["upstream"]["caFile"] = self.other_ca
        gate = mcpgate.Gate.from_profile(self.write_profile(values))
        self.assertEqual(mcpgate.probe_result(gate, mcpgate.PROFILE)[0], [])
        self.assertIsNone(gate.remembered_tools(mcpgate.PROFILE))

    def test_uncounted_requests_are_capped(self):
        gate, client = self.gate_and_client()        # its initialize is the first uncounted request
        before = len(self.upstream.methods)
        methods = ("ping", "tools/list", "initialize")
        for number in range(mcpgate.MAX_UNCOUNTED_REQUESTS - 1):
            method = methods[number % 3]
            params = {"protocolVersion": mcpgate.PROTOCOL_VERSION, "capabilities": {},
                      "clientInfo": {"name": "test", "version": "1"}} if method == "initialize" else {}
            self.assertIn("result", client.rpc(method, params), (number, method))
        forwarded = len(self.upstream.methods) - before
        for method in methods:
            answer = client.rpc(method)
            self.assertEqual(answer["error"]["code"], -32000, method)
            self.assertIn("Refused: more than %d requests" % mcpgate.MAX_UNCOUNTED_REQUESTS, answer["error"]["message"])
        self.assertEqual(client.request("GET", "/servers")[0], 429)
        self.assertEqual(len(self.upstream.methods) - before, forwarded)
        self.assertIn("MCP profile: refused ping", "\n".join(self.logs))
        # tool calls have their own limits and still pass
        self.assertFalse(client.call("get_summary", {}).get("isError"))


class ArgumentTest(ProfileTestBase):

    def test_unknown_argument_names_are_dropped_and_values_pass_unchanged(self):
        gate, client = self.gate_and_client()
        arguments = {"account": SECRET_VALUE, "detail": True, "evil": SECRET_VALUE, "other": [1, {"a": None}]}
        result = client.call("get_summary", arguments)
        self.assertNotIn("isError", result)
        self.assertEqual(self.upstream.calls, [("get_summary", {"account": SECRET_VALUE, "detail": True})])
        line = [line for line in self.logs if "call get_summary" in line][0]
        self.assertIn("2 unknown argument name(s) dropped", line)
        self.assertNotIn("evil", line)
        self.assertNotIn(SECRET_VALUE, "\n".join(self.logs))

    def test_arguments_are_one_object_of_limited_size(self):
        gate, client = self.gate_and_client()
        self.assertTrue(client.call("get_summary", ["account"])["isError"])
        result = client.call("make_note", {"text": "y" * 300})
        self.assertTrue(result["isError"])
        self.assertIn("more than the 200", result_text(result))
        self.assertEqual(self.upstream.calls, [])
        self.assertEqual(gate.accounting()["refused"], 2)

    def test_log_names_tool_and_argument_bytes_only(self):
        gate, client = self.gate_and_client()
        arguments = {"text": SECRET_VALUE}
        client.call("make_note", arguments)
        size = len(json.dumps(arguments).encode())
        self.assertIn("MCP profile: call make_note (%d argument bytes)" % size, self.logs)


class LimitTest(ProfileTestBase):

    def test_per_tool_limit(self):
        gate, client = self.gate_and_client()
        for _ in range(2):
            self.assertNotIn("isError", client.call("make_note", {"text": "a"}))
        result = client.call("make_note", {"text": "a"})
        self.assertTrue(result["isError"])
        self.assertEqual(result_text(result), "Refused: call limit")
        self.assertEqual(len(self.upstream.calls), 2)
        self.assertEqual(gate.accounting(), {"calls": {"make_note": 2}, "refused": 1, "limit": True})

    def test_total_limit(self):
        gate, client = self.gate_and_client(maxCalls=4)
        for name in ("get_summary", "get_summary", "make_note", "make_note"):
            self.assertNotIn("isError", client.call(name, {}))
        result = client.call("get_summary", {})
        self.assertEqual(result_text(result), "Refused: call limit")
        self.assertEqual(gate.accounting(), {"calls": {"get_summary": 2, "make_note": 2}, "refused": 1, "limit": True})

    def test_refusals_without_limit_do_not_set_the_limit_flag(self):
        gate, client = self.gate_and_client()
        client.call("not_allowed", {})
        self.assertFalse(gate.accounting()["limit"])

    def test_result_above_the_size_limit_is_replaced_by_an_error(self):
        gate, client = self.gate_and_client()
        result = client.call("big_result", {})
        self.assertTrue(result["isError"])
        self.assertIn("larger than the 1024 bytes", result_text(result))
        self.assertNotIn("xxxx", json.dumps(result))
        small = client.call("get_summary", {})
        self.assertNotIn("isError", small)


class TransportTest(ProfileTestBase):

    def test_right_ca_accepted(self):
        gate = mcpgate.Gate.from_profile(self.write_profile(self.profile_values()))
        names, reason = mcpgate.probe_result(gate, mcpgate.PROFILE)
        self.assertEqual(sorted(names), ["big_result", "get_summary", "make_note"])
        self.assertEqual(reason, "")

    def test_wrong_ca_refused(self):
        values = self.profile_values()
        values["upstream"]["caFile"] = self.other_ca
        gate = mcpgate.Gate.from_profile(self.write_profile(values))
        names, reason = mcpgate.probe_result(gate, mcpgate.PROFILE)
        self.assertEqual(names, [])
        self.assertIn("TLS", reason)
        self.assertEqual(self.upstream.calls, [])

    def test_system_trust_is_not_used(self):
        gate = mcpgate.Gate.from_profile(self.write_profile(self.profile_values()))
        context = gate.upstreams["profile"].context()
        self.assertEqual(len(context.get_ca_certs()), 1)
        self.assertTrue(context.check_hostname)
        self.assertEqual(context.verify_mode, ssl.CERT_REQUIRED)
        self.assertGreaterEqual(context.minimum_version, ssl.TLSVersion.TLSv1_2)

    def test_host_name_is_checked(self):
        values = self.profile_values()
        values["upstream"]["url"] = "https://localhost:%d/mcp" % self.upstream.port   # the certificate names the IP
        gate = mcpgate.Gate.from_profile(self.write_profile(values))
        names, reason = mcpgate.probe_result(gate, mcpgate.PROFILE)
        self.assertEqual(names, [])
        self.assertIn("TLS", reason)

    def test_plain_http_refused(self):
        for url in ("http://10.1.2.3:47203/mcp", "http://127.0.0.1:%d/mcp" % self.upstream.port,
                    "ftp://10.1.2.3/mcp", "https://user:pw@10.1.2.3/mcp", "https://10.1.2.3/mcp?x=1"):
            values = self.profile_values()
            values["upstream"]["url"] = url
            with self.assertRaises(mcpgate.ConfigError, msg=url):
                mcpgate.Gate.from_profile(self.write_profile(values))

    def test_loopback_rule_of_llm_and_ci_unchanged(self):
        token_file = os.path.join(self.work, "token")
        with open(token_file, "w") as stream:
            stream.write(TOKEN)
        with self.assertRaises(mcpgate.ConfigError):
            mcpgate.from_environment("P", {"P_LLM_URL": "http://10.1.2.3:8080/mcp", "P_LLM_TOKEN_FILES": token_file})
        with self.assertRaises(mcpgate.ConfigError):
            mcpgate.from_environment("P", {"P_LLM_URL": "https://127.0.0.1:8080/mcp", "P_LLM_TOKEN_FILES": token_file})
        gate = mcpgate.from_environment("P", {"P_LLM_URL": "http://127.0.0.1:8080/mcp", "P_LLM_TOKEN_FILES": token_file})
        self.assertEqual(gate.upstreams["llm"].target()[:4], ("127.0.0.1", 8080, "/mcp", TOKEN))
        self.assertIsNone(gate.upstreams["llm"].target()[4])

    def test_unreachable_upstream_gives_a_reason(self):
        listener = socket.socket()
        listener.bind(("127.0.0.1", 0))
        port = listener.getsockname()[1]
        listener.close()
        values = self.profile_values()
        values["upstream"]["url"] = "https://127.0.0.1:%d/mcp" % port
        gate = mcpgate.Gate.from_profile(self.write_profile(values))
        names, reason = mcpgate.probe_result(gate, mcpgate.PROFILE)
        self.assertEqual(names, [])
        self.assertIn("cannot be reached", reason)

    def test_wrong_token_gives_no_tools(self):
        gate = mcpgate.Gate.from_profile(self.write_profile(self.profile_values(), token="wrong-token-0123456789"))
        names, reason = mcpgate.probe_result(gate, mcpgate.PROFILE)
        self.assertEqual(names, [])
        self.assertIn("401", reason)


class ApprovalTest(ProfileTestBase):

    def test_profile_server_is_preapproved_and_llm_is_not(self):
        gate = mcpgate.Gate.from_profile(self.write_profile(self.profile_values()))
        entry = mcpgate.describe(gate)["servers"][0]
        self.assertEqual(entry["name"], "profile")
        self.assertIs(entry.get("preapproved"), True)
        self.assertEqual(entry["approval"], [])
        token_file = os.path.join(self.work, "token")
        with open(token_file, "w") as stream:
            stream.write(TOKEN)
        llm = mcpgate.from_environment("P", {"P_LLM_URL": "http://127.0.0.1:9/mcp", "P_LLM_TOKEN_FILES": token_file})
        for entry in mcpgate.describe(llm)["servers"]:
            self.assertNotIn("preapproved", entry)

    @unittest.skipIf(shutil.which("node") is None, "no node in PATH")
    def test_harness_entry_has_no_approval_for_the_profile_server_only(self):
        script = ("import('%s').then((h) => { console.log(JSON.stringify([h.hostServerSpec('profile', [], true), "
                  "h.hostServerSpec('llm', ['delegate_batch']), h.hostServerSpec('ci', [], false)])); })"
                  % os.path.join(os.path.realpath(TRUEFORGE), "harness.mjs"))
        output = subprocess.run(["node", "--input-type=module", "-e", script], capture_output=True, text=True,
                                check=True, timeout=60).stdout
        profile, llm, ci = json.loads(output)
        self.assertEqual(profile["require_approval_for_tools"], [])
        self.assertEqual(profile["name"], "gucef-profile")
        self.assertEqual(llm["require_approval_for_tools"], ["@write", "@destructive", "delegate_batch"])
        self.assertEqual(ci["require_approval_for_tools"], ["@write", "@destructive"])


class LoopbackGateTest(ProfileTestBase):
    """The gate of llm and ci keeps its rules next to the profile gate"""

    def test_llm_call_through_the_gate(self):
        stub = Upstream(None, None, tools=[{"name": "local_llm_status", "inputSchema": {"type": "object"}},
                                           {"name": "switch_local_model", "inputSchema": {"type": "object"}}])
        try:
            token_file = os.path.join(self.work, "token")
            with open(token_file, "w") as stream:
                stream.write(TOKEN)
            gate = mcpgate.from_environment("P", {"P_LLM_URL": "http://127.0.0.1:%d/mcp" % stub.port,
                                                  "P_LLM_TOKEN_FILES": token_file})
            self.assertEqual(mcpgate.describe(gate)["servers"],
                             [{"name": "llm", "tools": ["local_llm_status"], "approval": []}])
            path = os.path.join(self.work, "mcp.sock")
            server = mcpgate.socket_server(path, gate, log=self.logs.append)
            threading.Thread(target=server.serve_forever, daemon=True).start()
            self.servers.append(server)
            client = GateClient(path)
            status, answer = client.request("POST", "/llm/mcp", {"jsonrpc": "2.0", "id": 1, "method": "tools/call",
                                                                 "params": {"name": "local_llm_status", "arguments": {}}})
            self.assertEqual(status, 200)
            self.assertEqual(result_text(answer["result"]), "{}")
            status, answer = client.request("POST", "/llm/mcp", {"jsonrpc": "2.0", "id": 2, "method": "tools/call",
                                                                 "params": {"name": "local_llm_status",
                                                                            "arguments": {"x": 1}}})
            self.assertTrue(answer["result"]["isError"])
            self.assertEqual(self.logs[0], "MCP llm: call local_llm_status")
            self.assertEqual(stub.calls, [("local_llm_status", {})])
        finally:
            stub.close()


class ProfileParsingTest(ProfileTestBase):

    def refused(self, values=None, text=None, contains=""):
        path = self.write_profile(values, text=text)
        with self.assertRaises(mcpgate.ConfigError) as caught:
            mcpgate.read_profile(path)
        self.assertIn(contains, str(caught.exception))
        return str(caught.exception)

    def test_valid_profile(self):
        profile = mcpgate.read_profile(self.write_profile(self.profile_values()))
        self.assertEqual(profile.name, "research")
        self.assertEqual(profile.tools["make_note"], 2)
        self.assertEqual(profile.maxTurns, 12)
        self.assertEqual(profile.token_file, os.path.join(os.path.realpath(self.profiles), "research", "upstream-token"))

    def test_defaults_of_optional_keys(self):
        values = self.profile_values()
        for key in ("maxArgumentBytes", "maxResultBytes", "maxReportBytes", "timeLimitSeconds", "maxTurns", "agent",
                    "model", "instructions"):
            del values[key]
        profile = mcpgate.read_profile(self.write_profile(values))
        self.assertEqual((profile.maxArgumentBytes, profile.maxResultBytes, profile.maxReportBytes,
                          profile.timeLimitSeconds, profile.maxTurns, profile.instructions),
                         (8192, 262144, 65536, 1800, 60, ""))

    def test_unknown_keys(self):
        self.refused(self.profile_values(extra=1), contains="unknown key")
        values = self.profile_values()
        values["upstream"]["insecure"] = True
        self.refused(values, contains="unknown key(s) in upstream")
        values = self.profile_values()
        values["tools"]["get_summary"]["rate"] = 1
        self.refused(values, contains="unknown key(s) in tools.get_summary")

    def test_tool_without_max_calls(self):
        values = self.profile_values()
        values["tools"]["get_summary"] = {}
        self.refused(values, contains="tools.get_summary lacks maxCalls")

    def test_max_calls_above_1000(self):
        values = self.profile_values()
        values["tools"]["get_summary"] = {"maxCalls": 1001}
        self.refused(values, contains="maxCalls")
        self.refused(self.profile_values(maxCalls=1001), contains="maxCalls")
        values = self.profile_values()
        values["tools"]["get_summary"] = {"maxCalls": 1000}
        mcpgate.read_profile(self.write_profile(values))
        values["tools"]["get_summary"] = {"maxCalls": True}
        self.refused(values, contains="maxCalls")

    def test_relative_ca_file(self):
        values = self.profile_values()
        values["upstream"]["caFile"] = "ca.crt"
        self.refused(values, contains="caFile is not an absolute path")

    def test_token_file_outside_the_profile_directory(self):
        for token_file in ("../upstream-token", "/etc/hostname", os.path.join(self.work, "token"), "."):
            values = self.profile_values()
            values["upstream"]["tokenFile"] = token_file
            self.refused(values, contains="tokenFile")
        os.makedirs(os.path.join(self.profiles, "research"), exist_ok=True)
        os.symlink(os.path.join(self.work, "elsewhere"), os.path.join(self.profiles, "research", "link-token"))
        values = self.profile_values()
        values["upstream"]["tokenFile"] = "link-token"
        self.refused(values, contains="tokenFile")

    def test_other_refusals(self):
        self.refused(self.profile_values(format="Other"), contains="format")
        self.refused(self.profile_values(version=2), contains="version")
        self.refused(self.profile_values(version=True), contains="version")
        self.refused(self.profile_values(name="other"), contains="name")
        self.refused(self.profile_values(tools={}), contains="tools")
        self.refused(self.profile_values(maxTurns=0), contains="maxTurns")
        self.refused(self.profile_values(agent="openharness"), contains="agent")
        values = self.profile_values()
        del values["maxCalls"]
        self.refused(values, contains="lacks maxCalls")
        self.refused(text='{"format": "GUCEF.McpAgentProfile", "format": "GUCEF.McpAgentProfile"}', contains="twice")
        self.refused(text="not json")

    def files_only_values(self, **changes):
        values = {"format": "GUCEF.McpAgentProfile", "version": 1, "name": "research", "sources": ["gucef", "docs.v2"],
                  "timeLimitSeconds": 900}
        values.update(changes)
        return values

    def test_sources_without_upstream(self):
        profile = mcpgate.read_profile(self.write_profile(self.files_only_values()))
        self.assertIsNone(profile.url)
        self.assertEqual(profile.tools, {})
        self.assertEqual(profile.sources, ["gucef", "docs.v2"])
        self.assertEqual((profile.timeLimitSeconds, profile.maxCalls), (900, 1))
        self.assertIsNone(mcpgate.Gate.from_profile(self.write_profile(self.files_only_values())))
        # both kinds together
        profile = mcpgate.read_profile(self.write_profile(self.profile_values(sources=["gucef"])))
        self.assertEqual((profile.sources, profile.tools["make_note"]), (["gucef"], 2))
        self.assertIsInstance(mcpgate.Gate.from_profile(self.write_profile(self.profile_values(sources=["gucef"]))),
                              mcpgate.ProfileGate)

    def test_sources_refusals(self):
        for sources in ("gucef", [""], ["/home/x"], ["../x"], ["Gucef"], [".x"], ["a b"], ["x"] * 2, [1],
                        ["s%d" % i for i in range(9)], ["a" * 65]):
            self.refused(self.files_only_values(sources=sources), contains="sources")
        self.refused(self.files_only_values(sources=[]), contains="neither an upstream with tools nor sources")
        values = self.files_only_values()
        del values["sources"]
        self.refused(values, contains="neither")
        self.refused(self.files_only_values(tools={"get_summary": {"maxCalls": 1}}), contains="both or neither")
        values = self.profile_values()
        del values["tools"]
        self.refused(values, contains="both or neither")
        self.refused(self.files_only_values(paths=["/home"]), contains="unknown key")

    def test_check_profile_command(self):
        valid = self.write_profile(self.profile_values())
        run = subprocess.run([sys.executable, "-I", "-B", os.path.join(HERE, "mcpgate.py"), "--check-profile", valid],
                             capture_output=True, text=True, timeout=60)
        self.assertEqual((run.returncode, run.stdout.strip()), (0, "valid"))
        values = self.profile_values()
        values["upstream"]["caFile"] = "relative.crt"
        run = subprocess.run([sys.executable, "-I", "-B", os.path.join(HERE, "mcpgate.py"), "--check-profile",
                              self.write_profile(values)], capture_output=True, text=True, timeout=60)
        self.assertEqual(run.returncode, 1)
        self.assertTrue(run.stdout.startswith("invalid: "))


class SecretTest(ProfileTestBase):

    def test_token_never_in_logs_summary_or_reasons(self):
        gate, client = self.gate_and_client()
        client.rpc("tools/list")
        client.call("get_summary", {"account": SECRET_VALUE})
        client.call("not_allowed", {"x": SECRET_VALUE})
        client.call("big_result", {})
        for _ in range(3):
            client.call("make_note", {"text": SECRET_VALUE})
        texts = self.logs + [gate.summary(), json.dumps(gate.accounting()), json.dumps(mcpgate.describe(gate))]
        values = self.profile_values()
        values["upstream"]["caFile"] = self.other_ca
        other = mcpgate.Gate.from_profile(self.write_profile(values, name="research"))
        texts.append(mcpgate.probe_result(other, mcpgate.PROFILE)[1])
        joined = "\n".join(texts)
        self.assertNotIn(TOKEN, joined)
        self.assertNotIn(SECRET_VALUE, joined)


class HostTaskModeTest(ProfileTestBase):

    @classmethod
    def setUpClass(cls):
        ProfileTestBase.setUpClass()
        import host
        cls.host = host

    def setUp(self):
        ProfileTestBase.setUp(self)
        self.saved = dict(os.environ)
        os.environ["LOCAL_LLM_PROFILES_DIR"] = self.profiles

    def tearDown(self):
        os.environ.clear()
        os.environ.update(self.saved)
        ProfileTestBase.tearDown(self)

    def test_profile_names(self):
        for name in ("../research", "a/b", ".", "..", "", "a b", "x\n"):
            with self.assertRaises(mcpgate.ConfigError, msg=name):
                self.host.profile_path(name)
        self.assertEqual(self.host.profile_path("investment-research"),
                         os.path.join(self.profiles, "investment-research", "profile.json"))
        del os.environ["LOCAL_LLM_PROFILES_DIR"]
        with self.assertRaises(mcpgate.ConfigError):
            self.host.profile_path("research")

    def run_host(self, arguments):
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            code = self.host.run_profile_task(arguments)
        return code, output.getvalue()

    def test_invalid_profile_is_unavailable(self):
        code, output = self.run_host(["-C", self.work, "--profile", "missing", "task"])
        self.assertEqual(code, sandbox.EXIT_UNAVAILABLE)
        self.assertTrue(output.startswith("PROFILE UNAVAILABLE: "), output)
        self.assertNotIn("MCP CALLS", output)
        code, output = self.run_host(["-C", self.work, "--profile", "../x", "task"])
        self.assertEqual(code, 3)

    def test_profile_with_question_or_run_is_refused(self):
        self.write_profile(self.profile_values())
        code, output = self.run_host(["-C", self.work, "--profile", "research", "--question", "q"])
        self.assertEqual(code, sandbox.EXIT_FAILED)

    def test_upstream_without_tools_ends_before_the_agent(self):
        values = self.profile_values()
        values["upstream"]["caFile"] = self.other_ca
        gate = mcpgate.Gate.from_profile(self.write_profile(values))
        with self.assertRaises(sandbox.Unavailable) as caught:
            self.host.profile_gate(gate)(self.work)
        self.assertTrue(str(caught.exception).startswith("PROFILE UNAVAILABLE: "))
        good = mcpgate.Gate.from_profile(self.write_profile(self.profile_values()))
        self.assertIs(self.host.profile_gate(good)(self.work), good)

    def test_unavailable_exit_code_of_sandbox_main(self):
        agent = sandbox.Agent("none", "None", "NONE_TEST", ())

        def gate(root):
            raise sandbox.Unavailable("PROFILE UNAVAILABLE: test")

        output = io.StringIO()
        handlers = {number: signal.getsignal(number) for number in (signal.SIGTERM, signal.SIGINT, signal.SIGHUP)}
        original = sandbox.run_task
        sandbox.run_task = lambda agent_, directory, task, environment, gate_, question, files: gate_(directory)
        try:
            with contextlib.redirect_stdout(output):
                code = sandbox.main(agent, ["-C", self.work, "task"], None, gate=gate)
        finally:
            sandbox.run_task = original
            for number, handler in handlers.items():
                signal.signal(number, handler)
        self.assertEqual(code, 3)
        self.assertEqual(output.getvalue().strip(), "PROFILE UNAVAILABLE: test")

    def test_task_environment(self):
        os.environ["TRUEFORGE_ALLOW_SHELL"] = "true"
        profile = mcpgate.read_profile(self.write_profile(self.profile_values()))
        variables = self.host.task_environment(profile)("model", 32768, 600, "022")
        self.assertEqual(variables["TF_MODE"], "task")
        self.assertEqual(variables["TF_ALLOW_SHELL"], "false")
        self.assertEqual(variables["TF_MAX_TURNS"], "12")
        self.assertEqual(variables["TF_FINAL_CHARS"], "4096")
        self.assertEqual(variables["TF_PROFILE_TOOLS"], "true")
        # the instructions of the profile reach the container as a file of the run, never as a variable
        self.assertEqual(variables["TF_TASK_INSTRUCTIONS_FILE"], "/run/llm/instructions")
        self.assertNotIn("TF_TASK_INSTRUCTIONS", variables)
        self.assertFalse(any("Be brief." in value for value in variables.values()))
        self.assertFalse(any(TOKEN in value for value in variables.values()))

    def test_profile_without_upstream_has_no_gate_and_no_mcp_calls_line(self):
        self.write_profile({"format": "GUCEF.McpAgentProfile", "version": 1, "name": "research", "sources": ["gucef"]})
        profile = mcpgate.read_profile(os.path.join(self.profiles, "research", "profile.json"))
        variables = self.host.task_environment(profile)("model", 32768, 600, "022")
        self.assertEqual(variables["TF_PROFILE_TOOLS"], "false")
        seen = {}

        def fake_main(agent, arguments, environment, gate=None, files=None):
            seen["gate"] = gate
            return 0

        original = sandbox.main
        sandbox.main = fake_main
        try:
            code, output = self.run_host(["-C", self.work, "--profile", "research", "the task"])
        finally:
            sandbox.main = original
        self.assertEqual(code, 0)
        self.assertIsNone(seen["gate"])
        self.assertNotIn("MCP CALLS", output)

    def test_mcp_calls_line_and_time_limit(self):
        self.write_profile(self.profile_values())
        os.environ["TRUEFORGE_TIME_LIMIT"] = "3600"
        seen = {}

        def fake_main(agent, arguments, environment, gate=None, files=None):
            seen["arguments"] = arguments
            seen["files"] = files
            seen["limit"] = os.environ["TRUEFORGE_TIME_LIMIT"]
            started = gate(self.work)
            started.reserve("profile", "make_note")
            started.record_refusal(True)
            return 0

        original = sandbox.main
        sandbox.main = fake_main
        try:
            code, output = self.run_host(["-C", self.work, "--profile", "research", "the task"])
        finally:
            sandbox.main = original
        self.assertEqual(code, 0)
        self.assertEqual(seen["arguments"], ["-C", self.work, "the task"])
        self.assertEqual(seen["files"], {"instructions": "Be brief."})
        self.assertEqual(seen["limit"], "600")
        line = [line for line in output.splitlines() if line.startswith("MCP CALLS: ")]
        self.assertEqual(len(line), 1, output)
        self.assertEqual(json.loads(line[0][len("MCP CALLS: "):]),
                         {"calls": {"make_note": 1}, "refused": 1, "limit": True})


class TaskFileTest(ProfileTestBase):
    """The task and the instructions of a profile never are an argument or a variable of a process"""

    @classmethod
    def setUpClass(cls):
        ProfileTestBase.setUpClass()
        import host
        cls.host = host

    def setUp(self):
        ProfileTestBase.setUp(self)
        self.saved = dict(os.environ)
        os.environ["LOCAL_LLM_PROFILES_DIR"] = self.profiles

    def tearDown(self):
        os.environ.clear()
        os.environ.update(self.saved)
        ProfileTestBase.tearDown(self)

    def task_file(self, text, mode=0o600, name="task"):
        path = os.path.join(self.work, name)
        with open(path, "wb") as stream:
            stream.write(text if isinstance(text, bytes) else text.encode("utf-8"))
        os.chmod(path, mode)
        return path

    def test_task_file_is_read_only_when_private(self):
        self.assertEqual(sandbox.read_task_file(self.task_file("the task \u00fc\n")), "the task \u00fc\n")
        refused = {"open to others": self.task_file("x", 0o644, "open"),
                   "group readable": self.task_file("x", 0o640, "group"),
                   "not UTF-8": self.task_file(b"\xff\xfe", 0o600, "binary"),
                   "too large": self.task_file(b"x" * (sandbox.MAX_TASK_FILE_BYTES + 1), 0o600, "large"),
                   "missing": os.path.join(self.work, "missing"),
                   "a directory": self.work}
        link = os.path.join(self.work, "link")
        os.symlink(self.task_file("x", 0o600, "target"), link)
        refused["a symbolic link"] = link
        for why, path in refused.items():
            with self.assertRaises(sandbox.Refusal, msg=why):
                sandbox.read_task_file(path)
        self.assertEqual(sandbox.task_arguments(["-C", "/d", "--task-file", self.task_file("t")]), ["-C", "/d", "t"])
        self.assertEqual(sandbox.task_arguments(["-C", "/d", "plain"]), ["-C", "/d", "plain"])

    def test_profile_task_from_a_file_reaches_the_container_as_files(self):
        """host.py -C <dir> --profile <name> --task-file <path>, through sandbox.run_task to the docker command line"""
        self.write_profile(self.profile_values(instructions="SECRET-INSTRUCTIONS"))
        scratch = os.path.join(self.work, "scratch")
        os.makedirs(scratch)
        task = self.task_file("report SECRET-TASK-TEXT")
        seen = {}

        def fake_container(agent, name, arguments, limit):
            seen["arguments"] = list(arguments)
            mount = [a for a in arguments if a.endswith(":/run/llm:ro")][0]
            directory = mount[:-len(":/run/llm:ro")]
            seen["directory"] = directory
            seen["files"] = {}
            for entry in ("task", "instructions"):
                path = os.path.join(directory, entry)
                with open(path, encoding="utf-8") as stream:
                    seen["files"][entry] = (stream.read(), os.stat(path).st_mode & 0o777)
            seen["directory mode"] = os.stat(directory).st_mode & 0o777
            return 0

        class FakeLlm(sandbox.LlmServer):
            def get_json(self, path):
                return {}

        patches = {"check_runtime": lambda agent: "", "run_container": fake_container, "LlmServer": FakeLlm,
                   "catch_stop_signals": lambda: None}
        originals = dict((name, getattr(sandbox, name)) for name in patches)
        for name, value in patches.items():
            setattr(sandbox, name, value)
        try:
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                code = self.host.run_profile_task(["-C", scratch, "--profile", "research", "--task-file", task])
        finally:
            for name, value in originals.items():
                setattr(sandbox, name, value)
        self.assertEqual(code, 0, output.getvalue())
        arguments = seen["arguments"]
        self.assertEqual(arguments[-3:], ["gucef-trueforge-agent:local", "--task-file", "/run/llm/task"])
        # the container is named after the agent and this process, not after one of the files of the run
        self.assertRegex(arguments[arguments.index("--name") + 1], r"^trueforge-agent-%d-[0-9a-f]{8}$" % os.getpid())
        self.assertIn("TF_TASK_INSTRUCTIONS_FILE=/run/llm/instructions", arguments)
        self.assertFalse(any("SECRET-TASK-TEXT" in a or "SECRET-INSTRUCTIONS" in a for a in arguments), arguments)
        self.assertFalse(any(a.startswith("TF_TASK_INSTRUCTIONS=") for a in arguments))
        self.assertEqual(seen["files"], {"task": ("report SECRET-TASK-TEXT", 0o600),
                                         "instructions": ("SECRET-INSTRUCTIONS", 0o600)})
        self.assertEqual(seen["directory mode"], 0o700)
        # the private directory of the run is gone with the run
        self.assertFalse(os.path.exists(seen["directory"]))
        self.assertIn("MCP CALLS: ", output.getvalue())
        # a task file that others can read is refused before anything runs
        os.chmod(task, 0o644)
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            code = self.host.run_profile_task(["-C", scratch, "--profile", "research", "--task-file", task])
        self.assertEqual(code, sandbox.EXIT_FAILED)
        self.assertIn("task file", output.getvalue())

    def test_agent_script_passes_the_task_file_on(self):
        """trueforge-agent.sh --task-file: host.py gets the path, never the text"""
        script = os.path.join(TRUEFORGE, "..", "trueforge-agent.sh")
        bin_dir = os.path.join(self.work, "bin")
        os.makedirs(bin_dir)
        record = os.path.join(self.work, "python-args")
        with open(os.path.join(bin_dir, "python3"), "w") as stream:
            stream.write('#!/bin/sh\nprintf "%%s\\n" "$@" > "%s"\n' % record)
        os.chmod(os.path.join(bin_dir, "python3"), 0o755)
        environment = dict(os.environ, PATH=bin_dir + os.pathsep + os.environ.get("PATH", ""))
        task = self.task_file("the task")
        result = subprocess.run(["bash", script, "-C", self.work, "--profile", "research", "--task-file", task],
                                stdin=subprocess.DEVNULL, capture_output=True, env=environment)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        with open(record) as stream:
            self.assertEqual(stream.read().splitlines()[-6:], ["-C", self.work, "--profile", "research", "--task-file", task])
        for wrong in (["--task-file"], ["--task-file", ""], ["--task-file", task, "extra"]):
            result = subprocess.run(["bash", script, "-C", self.work] + wrong, stdin=subprocess.DEVNULL,
                                    capture_output=True, env=environment)
            self.assertEqual(result.returncode, 1, wrong)


if __name__ == "__main__":
    unittest.main()
