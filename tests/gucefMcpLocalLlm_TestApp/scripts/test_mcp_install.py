"""
The install scripts of the two MCP servers (llm/mcp/install.sh, ci/mcp/install.sh and their uninstall.sh) on a fresh
machine, in a throwaway docker container without network: nothing of this machine is installed, started or changed.

The container gets the files of the repository a fresh clone would have (no config.env or other ignored file) and the
programs of a build. What it cannot have is stood in for: systemctl (starts the program of a unit as its user; the
sandboxing settings of a unit and path units are not emulated), cmake (hands out the built programs), claude, and docker
for TrueForge (its container only reports what the gate to the MCP servers offers). The scripts, the MCP servers, the CI
gateway and the gate are the real ones.

Usage: test_mcp_install.py [--work DIR] [--llm-build DIR] [--ci-build DIR] [--base-image IMAGE]
       test_mcp_install.py --from-source [--base-image IMAGE]
  --from-source            instead: a bare machine with network, on which the install scripts get the packages they
                           need, build the checkout with the real tools and run their tests. Takes long
  --llm-build, --ci-build  build directories of GUCEF_exe_gucefMcpLocalLlm and GUCEF_exe_gucefMcpCi, configured as the
                           install scripts do (-DCMAKE_BUILD_WITH_INSTALL_RPATH=ON -DCMAKE_INSTALL_RPATH=$ORIGIN/../lib).
                           Not given: built below --work (default: a directory in the temporary directory, kept)
  --base-image             an image with apt-get and a glibc that runs the builds; default ubuntu:<release of this machine>
Needs docker, git, and cmake, ninja and a compiler when it builds. The first run downloads packages for its image.
"""

import argparse
import glob
import hashlib
import json
import os
import pwd
import shlex
import shutil
import signal
import socket
import subprocess
import sys
import tempfile
import time

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.realpath(__file__))
ROOT = os.path.realpath(os.path.join(HERE, "..", "..", ".."))

DOCKERFILE = """ARG BASE
FROM ${BASE}
RUN apt-get update -q && DEBIAN_FRONTEND=noninteractive apt-get install -y -q --no-install-recommends \\
    python3 sudo curl openssl git binutils libssl3 libx11-dev ca-certificates hostname util-linux
"""

# a bare machine: what runs the stand-ins, and git, which a checkout came with
BARE_DOCKERFILE = """ARG BASE
FROM ${BASE}
RUN apt-get update -q && DEBIAN_FRONTEND=noninteractive apt-get install -y -q --no-install-recommends \\
    python3 sudo git ca-certificates hostname
"""

# ---------------------------------------------------------------------------
# Stand-ins, written into the container
# ---------------------------------------------------------------------------

SYSTEMCTL = r'''#!/usr/bin/env python3
import json, os, pwd, shlex, signal, subprocess, sys, time
UNITS, STATE = "/etc/systemd/system", "/var/lib/fake-systemd"
os.makedirs(STATE, exist_ok=True)
def load():
    try: return json.load(open(STATE + "/state.json"))
    except OSError: return {}
state = load()
def entry(name): return state.setdefault(name, {"enabled": False, "pid": 0, "starts": 0, "active": False})
def unit(name):
    values = {}
    for line in open(os.path.join(UNITS, name)):
        key, sep, value = line.strip().partition("=")
        if sep and not key.startswith("#"): values.setdefault(key, []).append(value)
    return values
def alive(pid):
    try: return open("/proc/%d/stat" % pid).read().split(") ")[1][0] != "Z"
    except (OSError, IndexError): return False
def active(name):
    e = entry(name)
    return alive(e["pid"]) if name.endswith(".service") and e["pid"] else e["active"]
def stop(name):
    e = entry(name)
    if e["pid"] and alive(e["pid"]):
        os.killpg(e["pid"], signal.SIGTERM)
        for _ in range(200):
            if not alive(e["pid"]): break
            time.sleep(0.1)
        else: os.killpg(e["pid"], signal.SIGKILL)
    e["pid"] = 0; e["active"] = False
def start(name):
    if not os.path.exists(os.path.join(UNITS, name)):
        print("Unit %s not found." % name, file=sys.stderr); sys.exit(5)
    e = entry(name)
    if not name.endswith(".service"): e["active"] = True; return
    if active(name): return
    u = unit(name)
    if any(not os.path.exists(p) for p in u.get("ConditionPathExists", [])): return
    user = pwd.getpwnam(u.get("User", ["root"])[0])
    env = {"PATH": "/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin", "HOME": user.pw_dir, "USER": user.pw_name}
    for item in u.get("Environment", []):
        k, _, v = item.partition("="); env[k] = v
    for directory in u.get("StateDirectory", []):
        path = "/var/lib/" + directory
        os.makedirs(path, exist_ok=True); os.chown(path, user.pw_uid, user.pw_gid)
        os.chmod(path, int(u.get("StateDirectoryMode", ["755"])[0], 8))
    command = shlex.split(u["ExecStart"][0])
    options = dict(env=env, cwd=u.get("WorkingDirectory", ["/"])[0])
    if user.pw_uid: options.update(user=user.pw_uid, group=user.pw_gid, extra_groups=[], umask=0o077)
    e["starts"] += 1
    if u.get("Type") == ["oneshot"]:
        subprocess.run(command, **options); return
    with open("/var/log/%s.log" % name, "a") as log:
        e["pid"] = subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=log, stderr=log, start_new_session=True, **options).pid
    time.sleep(0.3)
words = [a for a in sys.argv[1:] if not a.startswith("-")]
flags = [a for a in sys.argv[1:] if a.startswith("-")]
verb, names = words[0], words[1:]
code = 0
for name in names:
    if "." not in name: name += ".service"
    if verb == "start": start(name)
    elif verb == "restart": stop(name); start(name)
    elif verb == "try-restart":
        if active(name): stop(name); start(name)
    elif verb == "stop": stop(name)
    elif verb == "enable": entry(name)["enabled"] = True
    elif verb == "disable":
        entry(name)["enabled"] = False
        if "--now" in flags: stop(name)
    elif verb == "is-active": code = 0 if active(name) else 3
    elif verb == "is-enabled": code = 0 if entry(name)["enabled"] else 1
json.dump(state, open(STATE + "/state.json", "w"))
sys.exit(code)
'''

CMAKE = r'''#!/usr/bin/env python3
import shutil, sys
if "--build" in sys.argv:
    target = sys.argv[sys.argv.index("--build") + 1]
    source = "/build/ci" if "gucef-mcp-ci" in target else "/build/llm"
    for name in ("bin", "lib"):
        shutil.rmtree("%s/%s" % (target, name), ignore_errors=True)
        shutil.copytree("%s/%s" % (source, name), "%s/%s" % (target, name), symlinks=True)
'''

CLAUDE = r'''#!/usr/bin/env python3
import json, os, sys
path = os.path.expanduser("~/.claude.json")
try: data = json.load(open(path))
except OSError: data = {}
servers = data.setdefault("mcpServers", {})
args = sys.argv[2:]
verb, rest = args[0], args[1:]
if verb == "add":
    if "--" in rest:
        at = rest.index("--")
        servers[rest[at - 1]] = {"type": "stdio", "command": rest[at + 1], "args": rest[at + 2:]}
    else:
        name = rest[rest.index("--scope") - 2]
        servers[name] = {"type": "http", "url": rest[rest.index("--scope") - 1]}
elif verb == "remove":
    if servers.pop(rest[0], None) is None: sys.exit(1)
elif verb == "get":
    if rest[0] not in servers: sys.exit(1)
    print(json.dumps(servers[rest[0]]))
json.dump(data, open(path, "w"))
'''

DOCKER = r'''#!/usr/bin/env python3
import http.client, json, os, socket, socketserver, sys, threading, time
from http.server import BaseHTTPRequestHandler
if sys.argv[1] == "info": print('["name=seccomp"]'); sys.exit(0)
if sys.argv[1] != "run" or "--ui" not in sys.argv: sys.exit(0)
volumes = {}
for i, value in enumerate(sys.argv):
    if value == "--volume": parts = sys.argv[i + 1].split(":"); volumes[parts[1]] = parts[0]
class Handler(BaseHTTPRequestHandler):
    def log_message(self, *a): pass
    def do_GET(self):
        self.send_response(200); self.send_header("Content-Length", "2"); self.end_headers(); self.wfile.write(b"{}")
class Server(socketserver.ThreadingMixIn, socketserver.UnixStreamServer): daemon_threads = True
server = Server(os.path.join(volumes["/run/ui"], "ui.sock"), Handler)
threading.Thread(target=server.serve_forever, daemon=True).start()
def watch():
    gate = os.path.join(volumes["/run/llm"], "mcp.sock")
    while True:
        try:
            c = http.client.HTTPConnection("x", timeout=60); c.sock = socket.socket(socket.AF_UNIX); c.sock.connect(gate)
            c.request("GET", "/servers"); data = c.getresponse().read()
            open("/tmp/gate.new", "wb").write(data); os.replace("/tmp/gate.new", "/tmp/gate.json")
        except OSError as error:
            open("/tmp/gate.error", "w").write(str(error))
        time.sleep(1)
threading.Thread(target=watch, daemon=True).start()
sys.stdin.read()
'''


# ---------------------------------------------------------------------------
# Inside the container
# ---------------------------------------------------------------------------

class Machine:
    repo = "/repo"
    k3s = "/repo/infra/k3s"

    def __init__(self, built=True):
        stand_ins = [("systemctl", SYSTEMCTL), ("claude", CLAUDE)]
        if built:
            stand_ins += [("cmake", CMAKE), ("ninja", "#!/bin/sh\n"), ("g++", "#!/bin/sh\n")]
        for name, text in stand_ins:
            self.write("/usr/local/bin/" + name, text, 0o755)
        os.makedirs("/etc/systemd/system", exist_ok=True)
        subprocess.run(["useradd", "--create-home", "--shell", "/bin/bash", "alice"], check=True)
        subprocess.run(["chown", "-R", "alice:alice", self.k3s], check=True)
        if shutil.which("git"):
            subprocess.run(["git", "config", "--system", "--add", "safe.directory", "*"], check=True)

    @staticmethod
    def write(path, text, mode=0o644, owner=None):
        with open(path, "w") as stream:
            stream.write(text)
        os.chmod(path, mode)
        if owner:
            shutil.chown(path, owner, owner)

    def script(self, path, *arguments, expect=0, timeout=300):
        environment = {"PATH": "/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin", "HOME": "/root",
                       "SUDO_USER": "alice"}
        result = subprocess.run(["bash", os.path.join(self.k3s, path)] + list(arguments), env=environment,
                                capture_output=True, text=True, errors="replace", timeout=timeout,
                                stdin=subprocess.DEVNULL)
        output = result.stdout + result.stderr
        print("----- %s %s (exit %d)\n%s" % (path, " ".join(arguments), result.returncode, output), flush=True)
        if result.returncode != expect:
            for log in glob.glob("/var/log/gucef*.log") + glob.glob("/var/cache/gucef-mcp-ci/logs/*.log") + \
                    glob.glob("/var/lib/gucef-mcp/logs/*.log"):
                print("--- %s\n%s" % (log, open(log, errors="replace").read()[-3000:]))
        check(result.returncode == expect, "%s ends with %d" % (path, expect))
        check("DRY-RUN" not in output and "unbound variable" not in output and "command not found" not in output,
              "%s runs without shell errors" % path)
        return output

    @staticmethod
    def unit(name):
        try:
            with open("/var/lib/fake-systemd/state.json") as stream:
                return json.load(stream).get(name, {})
        except OSError:
            return {}

    @staticmethod
    def active(name):
        return subprocess.run(["systemctl", "is-active", "--quiet", name]).returncode == 0


def check(condition, what, detail=""):
    if not condition:
        raise AssertionError("%s %s" % (what, str(detail)[-3000:]))
    print("ok: " + what, flush=True)


def read(path):
    with open(path) as stream:
        return stream.read()


def mcp(url, token, method, params=None):
    import http.client
    from urllib.parse import urlsplit
    parts = urlsplit(url)
    connection = http.client.HTTPConnection(parts.hostname, parts.port, timeout=60)
    connection.request("POST", parts.path, json.dumps({"jsonrpc": "2.0", "id": 1, "method": method,
                                                       "params": params or {}}),
                       {"Content-Type": "application/json", "Accept": "application/json, text/event-stream",
                        "Authorization": "Bearer " + token, "MCP-Protocol-Version": "2025-11-25"})
    response = connection.getresponse()
    data = response.read().decode()
    connection.close()
    if data.startswith("event:") or data.startswith("data:"):
        data = data.split("data: ")[-1]
    return response.status, json.loads(data) if data else None


def gate_servers(wanted):
    """What the gate of the running UI offers, once it satisfies 'wanted'"""
    deadline = time.time() + 60
    servers = {}
    while time.time() < deadline:
        try:
            servers = {entry["name"]: entry for entry in json.loads(read("/tmp/gate.json"))["servers"]}
            if wanted(servers):
                return servers
        except (OSError, ValueError):
            pass
        time.sleep(1)
    return servers


def inside():
    machine = Machine()
    llm_config = Machine.k3s + "/llm/mcp/config.env"
    ci_config = Machine.k3s + "/ci/mcp/config.env"
    allowed = "/home/alice/work"
    subprocess.run(["sudo", "-u", "alice", "mkdir", "-p", allowed], check=True)

    print("##### a fresh machine: no k3s, no lablink, no docker, no CI")
    out = machine.script("ci/mcp/install.sh", "--skip-tests")
    check("Role: client" in out and "lablink is not installed here" in out, "the client role says what is missing")
    check(not os.path.exists("/etc/systemd/system/gucef-ci-mcp.service"), "no HTTP server where no UI is asked for")
    check(os.path.exists(ci_config), "config.env was made from the example")

    machine.write(llm_config, "MCP_TRUEFORGE=true\nMCP_TRUEFORGE_UI=true\n", owner="alice")
    out = machine.script("llm/mcp/install.sh", "--skip-tests")
    check("there is no docker" in out and "TrueForge UI is not installed" in out, "without docker it says so and goes on")
    check(machine.active("gucef-mcp.service") and "gucef-mcp answers on" in out, "gucef-mcp runs")

    print("##### docker arrives")
    machine.write("/usr/local/bin/docker", DOCKER, 0o755)
    out = machine.script("llm/mcp/install.sh", "--skip-tests")
    check(machine.active("gucef-trueforge.service"), "the UI service runs")
    check("MCP tools offered to TrueForge" in out and "ci/mcp/install.sh" in out,
          "the install says what TrueForge gets and how the CI tools come")
    servers = gate_servers(lambda s: s.get("llm", {}).get("tools"))
    check(servers["llm"]["tools"] == ["list_local_models", "local_llm_status"] and servers["ci"]["tools"] == [],
          "the gate offers the read-only tools of the running gucef-mcp, no CI tools yet", servers)

    print("##### this becomes the gateway node, before the certificates and the Forgejo token exist")
    machine.write("/etc/systemd/system/k3s.service", "[Service]\nExecStart=/bin/true\n")
    out = machine.script("ci/mcp/install.sh", "--skip-tests")
    check("Role: gateway" in out and "no Forgejo token" in out, "the gateway says that the Forgejo token is missing")
    check("no certificate authority of the lab yet" in out, "and that the authority is not there")
    check(machine.active("gucef-ci-mcp.service"), "the HTTP server runs: the UI is asked for")
    token = read("/var/lib/gucef-ci/local.token").strip()

    print("##### certificates and Forgejo token arrive")
    tls = "/var/lib/gucef-mcp/tls"
    os.makedirs(tls, exist_ok=True)
    work = tempfile.mkdtemp()
    for command in (
            "openssl req -x509 -newkey rsa:2048 -nodes -days 2 -subj /CN=test-ca -keyout ca.key -out ca.crt",
            "openssl req -newkey rsa:2048 -nodes -subj /CN=localhost -keyout tls.key -out tls.csr",
            "openssl x509 -req -days 2 -in tls.csr -CA ca.crt -CAkey ca.key -CAcreateserial -extfile ext -out tls.crt"):
        machine.write(work + "/ext", "subjectAltName=DNS:localhost,IP:127.0.0.1\nbasicConstraints=CA:FALSE\n")
        subprocess.run(command.split(), cwd=work, check=True, capture_output=True)
    for name in ("ca.crt", "tls.crt", "tls.key"):
        shutil.copy(os.path.join(work, name), tls)
    subprocess.run(["chown", "-R", "alice:alice", tls], check=True)
    os.chmod(tls, 0o700)
    # what gucef-ci-gateway-tls.path triggers
    subprocess.run(["systemctl", "start", "gucef-ci-gateway-tls.service"], check=True)
    check(read("/etc/gucef-ci/ca.crt") == read(tls + "/ca.crt"), "the certificate unit hands the authority to the client")
    machine.write("/var/lib/gucef-ci/forgejo.token", "a-forgejo-token-of-the-test\n", 0o600)
    out = machine.script("ci/mcp/install.sh", "--skip-tests")
    check(machine.active("gucef-ci-gateway.service") and "runs, answers on https://localhost:8792" in out, "the gateway runs")
    check("runs as alice on http://127.0.0.1:38791/mcp" in out and "offers no tools" not in out,
          "the HTTP server of the CI tools answers")
    check(read("/var/lib/gucef-ci/local.token").strip() == token, "the token of the node is kept")
    information = os.stat("/var/lib/gucef-ci/local-client.token")
    check(pwd.getpwuid(information.st_uid).pw_name == "alice" and information.st_mode & 0o777 == 0o600,
          "only the user can read its copy")
    http_token = read("/var/lib/gucef-ci-mcp/token").strip()
    status, answer = mcp("http://127.0.0.1:38791/mcp", http_token, "tools/list")
    check(status == 200 and len(answer["result"]["tools"]) == 12, "twelve CI tools over HTTP", answer)
    status, answer = mcp("http://127.0.0.1:38791/mcp", http_token, "tools/call",
                         {"name": "ci_resolve_repo", "arguments": {"remotes": ["https://example.invalid/a/b.git"]}})
    text = json.dumps(answer)
    check(status == 200 and "401" not in text and "cannot be reached" not in text and "refused" not in text.lower(),
          "a call goes through the gateway of this node with its token", text)
    registration = json.loads(read("/home/alice/.claude.json"))["mcpServers"]["ci"]
    check("https://localhost:8792" in registration["args"], "Claude Code is registered with the gateway of this node")
    messages = "".join(json.dumps(m) + "\n" for m in (
        {"jsonrpc": "2.0", "id": 1, "method": "initialize", "params": {"protocolVersion": "2025-11-25",
         "capabilities": {}, "clientInfo": {"name": "t", "version": "1"}}},
        {"jsonrpc": "2.0", "method": "notifications/initialized"},
        {"jsonrpc": "2.0", "id": 2, "method": "tools/list"}))
    stdio = subprocess.Popen(["sudo", "-u", "alice", "-H", registration["command"]] + registration["args"],
                             stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    stdio.stdin.write(messages)
    stdio.stdin.flush()
    lines = [stdio.stdout.readline(), stdio.stdout.readline()]
    stdio.stdin.close()
    stdio.wait(timeout=30)
    check("ci_submit" in lines[1] and "No CI is set up" not in lines[0], "the registered stdio server offers the CI tools",
          lines)
    servers = gate_servers(lambda s: len(s.get("ci", {}).get("tools", [])) == 7)
    check(len(servers["ci"]["tools"]) == 7 and servers["ci"]["approval"] == [],
          "the running UI gets the read-only CI tools without being restarted", servers)

    print("##### again: nothing changes")
    machine.script("llm/mcp/install.sh", "--skip-tests")
    machine.script("ci/mcp/install.sh", "--skip-tests")
    names = ("gucef-mcp.service", "gucef-trueforge.service", "gucef-ci-gateway.service", "gucef-ci-mcp.service")
    before = {name: (machine.unit(name)["pid"], machine.unit(name)["starts"]) for name in names}
    machine.script("llm/mcp/install.sh", "--skip-tests")
    machine.script("ci/mcp/install.sh", "--skip-tests")
    after = {name: (machine.unit(name)["pid"], machine.unit(name)["starts"]) for name in names}
    check(before == after, "no service is restarted by a run that changes nothing", (before, after))

    print("##### enabling tools, and wrong settings")
    machine.write(llm_config, "MCP_TRUEFORGE=true\nMCP_TRUEFORGE_UI=true\nMCP_TRUEFORGE_AGENT_MCP=true\n"
                  'MCP_TRUEFORGE_UI_MCP_DIRS=%s\nMCP_TRUEFORGE_UI_MCP_ENABLE="ci_submit switch_local_model"\n' % allowed,
                  owner="alice")
    out = machine.script("llm/mcp/install.sh", "--skip-tests")
    check("the UI has no login" in out and "this server cannot switch models" in out, "enabling is warned about")
    servers = gate_servers(lambda s: "ci_submit" in s.get("ci", {}).get("tools", []))
    check(servers["ci"]["approval"] == ["ci_submit"] and "ask_local_llm" not in servers["llm"]["approval"],
          "the enabled tool needs approval", servers)
    check("TRUEFORGE_MCP=true" in read("/opt/gucef-mcp/run.sh"), "delegated tasks are given the servers")
    for setting, message in (("MCP_TRUEFORGE_UI_MCP_ENABLE=everything", "unknown MCP tool(s) to enable"),
                             ("MCP_TRUEFORGE_UI_MCP_DIRS=/nonexistent", "not an existing directory"),
                             ("MCP_TRUEFORGE_UI_MCP_DIRS=/home", "holds a home directory")):
        machine.write(llm_config, "MCP_TRUEFORGE=true\nMCP_TRUEFORGE_UI=true\n%s\n" % setting, owner="alice")
        pid = machine.unit("gucef-trueforge.service")["pid"]
        out = machine.script("llm/mcp/install.sh", "--skip-tests", expect=1)
        check(message in out and "cannot start with these settings" in out and machine.active("gucef-mcp.service") and
              machine.unit("gucef-trueforge.service")["pid"] == pid, "%s is reported, the services stay" % setting)

    print("##### switched off again")
    machine.write(ci_config, "CI_LOCAL_TOKEN=false\nCI_HTTP=false\n", owner="alice")
    out = machine.script("ci/mcp/install.sh", "--skip-tests")
    check("CI_LOCAL_TOKEN is not true" in out, "it says what that means")
    check(not any(os.path.exists(path) for path in (
        "/var/lib/gucef-ci/local.token", "/var/lib/gucef-ci/local-client.token", "/etc/gucef-ci/mcp-http.env",
        "/etc/systemd/system/gucef-ci-mcp.service")) and not machine.active("gucef-ci-mcp.service"),
        "token and HTTP server are gone")
    machine.write(ci_config, "", owner="alice")
    machine.script("ci/mcp/install.sh", "--skip-tests")
    check(machine.active("gucef-ci-mcp.service") and os.path.exists("/var/lib/gucef-ci/local.token"), "and on again")

    print("##### removed")
    machine.script("ci/mcp/uninstall.sh", "--purge")
    machine.script("llm/mcp/uninstall.sh", "--purge")
    left = [path for pattern in ("/etc/systemd/system/gucef*", "/opt/gucef*", "/etc/gucef*", "/var/lib/gucef-ci*")
            for path in glob.glob(pattern)]
    check(not left, "nothing is left", left)
    check(not any(machine.active(name) for name in names), "no service runs")
    print("PASSED")


def from_source():
    machine = Machine(built=False)
    machine.write(Machine.k3s + "/ci/mcp/config.env", "CI_HTTP=true\n", owner="alice")
    out = machine.script("ci/mcp/install.sh", timeout=3600)
    check("Installing " in out and "Tests passed." in out, "a bare machine gets the packages, builds and tests gucefMcpCi")
    check(machine.active("gucef-ci-mcp.service") and "offers no tools yet" in out,
          "its HTTP server runs and says that no CI is set up")
    out = machine.script("llm/mcp/install.sh", timeout=3600)
    check("Tests passed." in out and machine.active("gucef-mcp.service"), "it builds, tests and runs gucef-mcp")
    print("PASSED")


# ---------------------------------------------------------------------------
# On the machine that runs the test
# ---------------------------------------------------------------------------

def run(command, **options):
    return subprocess.run(command, check=True, **options)


def build(work, target, targets):
    directory = os.path.join(work, target)
    jobs = str(min(6, os.cpu_count() or 1))
    run(["nice", "-n", "19", "cmake", "-G", "Ninja", "-S", os.path.join(ROOT, "projects/CMake/targets", target),
         "-B", directory, "-DCMAKE_BUILD_TYPE=Release", "-DBUILD_SHARED_LIBS=ON", "-DCMAKE_POLICY_VERSION_MINIMUM=3.5",
         "-DCMAKE_BUILD_WITH_INSTALL_RPATH=ON", "-DCMAKE_INSTALL_RPATH=$ORIGIN/../lib"], stdout=subprocess.DEVNULL)
    run(["nice", "-n", "19", "cmake", "--build", directory, "-j", jobs] + (["--target"] + targets if targets else []))
    return directory


def clone(destination):
    """The files a fresh clone has that the install scripts use: nothing git ignores"""
    listed = run(["git", "-C", ROOT, "ls-files", "-z", "--cached", "--others", "--exclude-standard", "--",
                  "infra/k3s", "tools/gucefMcpCi/README.md", "tools/gucefMcpLocalLlm/README.md",
                  "tools/gucefMcpLocalLlm/agent-conventions.md"],
                 capture_output=True).stdout.decode().split("\0")
    for name in filter(None, listed):
        source = os.path.join(ROOT, name)
        if os.path.isfile(source) and not os.path.islink(source):
            target = os.path.join(destination, name)
            os.makedirs(os.path.dirname(target), exist_ok=True)
            shutil.copy2(source, target)
    for name in ("gucefMcpCi", "gucefMcpCi_TestApp", "gucefMcpLocalLlm_TestApp", "gucefLabLink_TestApp"):
        os.makedirs(os.path.join(destination, "projects/CMake/targets/GUCEF_exe_" + name))
    os.makedirs(os.path.join(destination, "tests-install"))
    shutil.copy2(os.path.join(HERE, "test_mcp_install.py"), os.path.join(destination, "tests-install"))


def source_run(base):
    """The install scripts on a bare machine: the sources read-only, a copy of infra/k3s to write into"""
    image = "gucef-mcp-install-bare:" + hashlib.sha256((BARE_DOCKERFILE + base).encode()).hexdigest()[:12]
    make_image(image, BARE_DOCKERFILE, base)
    destination = tempfile.mkdtemp(prefix="gucef-clone-")
    try:
        os.chmod(destination, 0o755)
        clone(destination)
        volumes = ["--volume", destination + ":/repo:rw"]
        for name in sorted(os.listdir(ROOT)):
            if not name.startswith(".") and name not in ("infra", "common") and os.path.isdir(os.path.join(ROOT, name)):
                volumes += ["--volume", "%s:/repo/%s:ro" % (os.path.join(ROOT, name), name)]
        for name in sorted(os.listdir(os.path.join(ROOT, "common"))):
            if name != "bin":                           # what was built here
                volumes += ["--volume", "%s:/repo/common/%s:ro" % (os.path.join(ROOT, "common", name), name)]
        cpus = sorted(os.sched_getaffinity(0))[:4]      # ninja runs two jobs more than it has processors
        return container(image, ["--cpuset-cpus", ",".join(map(str, cpus)), "--cpu-shares", "128"] + volumes,
                         "--from-source-inside", destination, 7500)
    finally:
        shutil.rmtree(destination, ignore_errors=True)


def make_image(image, dockerfile, base):
    if subprocess.run(["docker", "image", "inspect", image], capture_output=True).returncode != 0:
        with tempfile.TemporaryDirectory() as context:
            with open(os.path.join(context, "Dockerfile"), "w") as stream:
                stream.write(dockerfile)
            run(["docker", "build", "--quiet", "--build-arg", "BASE=" + base, "--tag", image, context])


def container(image, arguments, mode, destination, timeout):
    name = "gucef-mcp-install-test-%d" % os.getpid()
    try:
        return subprocess.run(
            ["docker", "run", "--rm", "--init", "--name", name, "--hostname", "labbox", "--add-host", "labbox:127.0.0.1"] +
            arguments + [image, "python3", "-I", "/repo/tests-install/test_mcp_install.py", mode],
            timeout=timeout).returncode
    finally:
        subprocess.run(["docker", "rm", "--force", name], capture_output=True)
        # the container gave the copy to its own user
        subprocess.run(["docker", "run", "--rm", "--network", "none", "--volume", destination + ":/copy:rw", image,
                        "find", "/copy", "-mindepth", "1", "-delete"], capture_output=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--work", default=os.path.join(tempfile.gettempdir(), "gucef-mcp-install-test"))
    parser.add_argument("--llm-build")
    parser.add_argument("--ci-build")
    parser.add_argument("--base-image")
    parser.add_argument("--from-source", action="store_true")
    options = parser.parse_args()
    if shutil.which("docker") is None or subprocess.run(["docker", "info"], capture_output=True).returncode != 0:
        print("ERROR: this test runs the install scripts in a container: it needs docker, usable by this user.")
        return 1
    base = options.base_image
    if not base:
        release = dict(line.strip().split("=", 1) for line in open("/etc/os-release") if "=" in line)
        base = "%s:%s" % (release.get("ID", "ubuntu").strip('"'), release.get("VERSION_ID", "22.04").strip('"'))
    if options.from_source:
        return source_run(base)
    llm = options.llm_build or build(options.work, "GUCEF_exe_gucefMcpLocalLlm", None)
    ci = options.ci_build or build(options.work, "GUCEF_exe_gucefMcpCi",
                                   ["gucefMcpCi", "dstorepluginJSONPARSER", "codecspluginZLIB"])
    for directory, program in ((llm, "gucefMcpLocalLlm"), (ci, "gucefMcpCi")):
        header = subprocess.run(["objdump", "-p", os.path.join(directory, "bin", program)], capture_output=True,
                                text=True).stdout
        if "$ORIGIN/../lib" not in header:
            print("ERROR: %s/bin/%s is not there or not relocatable: see --help." % (directory, program))
            return 1
    image = "gucef-mcp-install-test:" + hashlib.sha256((DOCKERFILE + base).encode()).hexdigest()[:12]
    make_image(image, DOCKERFILE, base)
    destination = tempfile.mkdtemp(prefix="gucef-clone-")
    try:
        os.chmod(destination, 0o755)
        clone(destination)
        return container(image, ["--network", "none", "--volume", destination + ":/repo:rw",
                                 "--volume", os.path.abspath(llm) + ":/build/llm:ro",
                                 "--volume", os.path.abspath(ci) + ":/build/ci:ro"], "--inside", destination, 1200)
    finally:
        shutil.rmtree(destination, ignore_errors=True)


if __name__ == "__main__":
    if sys.argv[1:] in (["--inside"], ["--from-source-inside"]):
        inside() if sys.argv[1] == "--inside" else from_source()
        sys.exit(0)
    sys.exit(main())
