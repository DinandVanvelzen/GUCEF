"""
The part of trueforge-ui.sh outside the sandbox: it runs the TrueForge chat UI and API, in their local mode, in a
container, and serves them on this machine.

TrueForge has NO LOGIN in local mode: whoever reaches the address it is served on is its administrator, every user of
this machine included. It is served on the loopback interface unless the operator says otherwise twice.

The container has no network (unless TRUEFORGE_UI_NETWORK=bridge) and sees nothing of this machine but its own data and
scratch workspace directory. Its requests to the local LLM go through a unix socket that this script serves, which adds
the API key. The MCP servers of this machine, when configured, are reached the same way through the gate of
../sandbox/mcpgate.py, which adds their tokens and decides which tools there are. The UI comes out through another unix socket; this script passes HTTP requests to it after checking the
Host and Origin they name, so that a web page in a browser of this machine cannot use it.

Usage: ui.py             serve until stopped
       ui.py --check     whether it can run: one line, exit 0 when it can
Environment: see trueforge-ui.sh
"""

import http.client
import ipaddress
import os
import secrets
import shutil
import socket
import socketserver
import stat
import subprocess
import sys
import threading
import time
from http.server import BaseHTTPRequestHandler
from urllib.parse import urlsplit

sys.dont_write_bytecode = True      # nothing is written into the installation or the checkout
for directory in (os.path.join("..", "sandbox"), "."):
    sys.path.append(os.path.normpath(os.path.join(os.path.dirname(os.path.realpath(__file__)), directory)))
import mcpgate                      # noqa: E402
import sandbox                      # noqa: E402
from host import AGENT, allowed_directory      # noqa: E402

DEFAULT_PORT = 38790                # TrueForge's own default, 8790, is that of the MCP service gucef-mcp
SERVER_CACHE_SECONDS = 10
STOP_SECONDS = 15
HOP_HEADERS = ("connection", "keep-alive", "proxy-authenticate", "proxy-authorization", "te", "trailer",
               "transfer-encoding", "upgrade")
# what the UI loads comes from the UI itself: nothing it names elsewhere (fonts, logos, anything that reports) is fetched
CONTENT_POLICY = "default-src 'self' 'unsafe-inline' 'unsafe-eval' data: blob:; frame-ancestors 'self'"


class Settings:

    def __init__(self):
        self.bind = AGENT.setting("UI_BIND", "127.0.0.1")
        self.port = AGENT.number("UI_PORT", DEFAULT_PORT)
        self.network = AGENT.setting("UI_NETWORK", "none")
        self.shell = os.environ.get("TRUEFORGE_UI_ALLOW_SHELL", "").lower() == "true"
        if self.network not in ("none", "bridge"):
            raise sandbox.Refusal("TRUEFORGE_UI_NETWORK is none or bridge, not %s" % self.network)
        if self.shell and self.network != "none":
            raise sandbox.Refusal("the shell tool of the UI runs only without network: unset TRUEFORGE_UI_ALLOW_SHELL "
                                  "or TRUEFORGE_UI_NETWORK")
        if not 0 < self.port < 65536:
            raise sandbox.Refusal("TRUEFORGE_UI_PORT is not a port: %d" % self.port)
        self.loopback = is_loopback(self.bind)
        if not self.loopback and os.environ.get("TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN", "").lower() != "true":
            raise sandbox.Refusal("TrueForge has no login: it is not served on %s, which other machines may reach. Set "
                                  "TRUEFORGE_UI_EXPOSE_WITHOUT_LOGIN=true as well to give whoever reaches it full "
                                  "control of it" % self.bind)
        names = ["localhost", "127.0.0.1", "[::1]"]
        if not self.loopback and self.bind not in ("0.0.0.0", "::"):
            names.append("[%s]" % self.bind if ":" in self.bind else self.bind)
        names += [name.strip() for name in os.environ.get("TRUEFORGE_UI_ALLOWED_HOSTS", "").split(",") if name.strip()]
        self.hosts = {"%s:%d" % (name.lower(), self.port) for name in names}
        if self.port == 80:
            self.hosts |= {name.lower() for name in names}
        state = os.environ.get("XDG_STATE_HOME") or os.path.join(os.path.expanduser("~"), ".local", "state")
        self.directory = os.path.abspath(AGENT.setting("UI_DATA_DIR", os.path.join(state, "gucef-trueforge")))
        if ":" in self.directory:
            raise sandbox.Refusal("a path with ':' cannot be mounted: %s" % self.directory)
        try:
            # a shell in the container reaches TrueForge and with it every approval: nothing that changes anything then
            self.gate = mcpgate.from_environment("TRUEFORGE_UI_MCP", read_only=self.shell,
                                                 check_directory=allowed_directory)
        except mcpgate.ConfigError as exc:
            raise sandbox.Refusal(str(exc))

    def describe_mcp(self):
        if self.gate is None:
            return ["MCP servers of this machine: none offered to TrueForge."]
        return ["MCP tools offered to TrueForge: %s." % self.gate.summary()] + \
               ["WARNING: %s." % note for note in self.gate.notes] + \
               (["WARNING: tools that change something are offered, and the UI has no login: whoever reaches it can use "
                 "them, approvals included."] if self.gate.enabled else [])


def is_loopback(address):
    if address == "localhost":
        return True
    try:
        return ipaddress.ip_address(address).is_loopback
    except ValueError:
        return False


class Servers:
    """The LLM server in use: LOCAL_LLM_URL, else the first of the endpoints file that answers, else the local one"""

    def __init__(self):
        self.api_key = os.environ.get("LOCAL_LLM_API_KEY", "")
        self.lock = threading.Lock()
        self.chosen = None
        self.checked = 0.0

    def candidates(self):
        url = os.environ.get("LOCAL_LLM_URL")
        if url:
            return [url]
        urls = []
        try:
            with open(os.environ.get("LOCAL_LLM_ENDPOINTS_FILE") or os.devnull) as file:
                for line in file:
                    words = line.split()
                    if words and not words[0].startswith("#"):
                        urls.append(words[1] if words[0] == "ephemeral" and len(words) > 1 else words[0])
        except OSError:
            pass
        return urls or ["http://localhost:%s" % (os.environ.get("LLM_PORT") or "8080")]

    def current(self):
        with self.lock:
            if self.chosen is None or time.monotonic() - self.checked > SERVER_CACHE_SECONDS:
                first = None
                chosen = None
                for url in self.candidates():
                    try:
                        server = sandbox.LlmServer(url, self.api_key)
                    except (sandbox.Refusal, ValueError):
                        continue
                    first = first or server
                    if server.get_json("/health") is not None:
                        chosen = server
                        break
                self.chosen = chosen or first or sandbox.LlmServer("http://localhost:8080", self.api_key)
                self.checked = time.monotonic()
            return self.chosen

    def describe(self):
        """What the container learns about the model: its name and context size, nothing else"""
        server = self.current()
        if server.get_json("/health") is None:
            with self.lock:
                self.chosen = None
            return {}
        model, context = sandbox.describe_model(server)
        return {"model": model, "context": context}


class UnixConnection(http.client.HTTPConnection):
    """
    To the socket the container made. The container controls what is at that path: it is opened without following links,
    must be a socket, and is connected through that very file, so it cannot lead to another socket of this machine
    """

    def __init__(self, path):
        super().__init__("localhost")
        self.path_ = path

    def connect(self):
        descriptor = os.open(self.path_, os.O_PATH | os.O_NOFOLLOW)
        try:
            if not stat.S_ISSOCK(os.fstat(descriptor).st_mode):
                raise OSError("not a socket")
            self.sock = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
            self.sock.connect("/proc/self/fd/%d" % descriptor)
        finally:
            os.close(descriptor)


def front_server(settings, socket_path):

    class Handler(BaseHTTPRequestHandler):
        protocol_version = "HTTP/1.1"

        def log_message(self, *arguments):
            pass

        def refuse(self, status, message):
            body = (message + "\n").encode()
            self.close_connection = True
            self.send_response(status)
            self.send_header("Content-Type", "text/plain; charset=utf-8")
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Connection", "close")
            self.end_headers()
            if self.command != "HEAD":
                self.wfile.write(body)

        def pass_on(self):
            self.close_connection = True
            hosts = self.headers.get_all("Host") or []
            if len(hosts) != 1 or hosts[0].lower() not in settings.hosts:
                self.refuse(403, "this name of the server is not allowed (TRUEFORGE_UI_ALLOWED_HOSTS)")
                return
            for origin in self.headers.get_all("Origin") or []:
                if urlsplit(origin).netloc.lower() not in settings.hosts:
                    self.refuse(403, "requests of other sites are refused")
                    return
            length = self.headers.get("Content-Length", "0")
            if self.headers.get("Transfer-Encoding") or not length.isdigit() or int(length) > sandbox.MAX_REQUEST_BYTES:
                self.refuse(411, "a request needs a Content-Length within the limit")
                return
            body = self.rfile.read(int(length))
            headers = {key: value for key, value in self.headers.items()
                       if key.lower() not in HOP_HEADERS + ("content-length",)}
            headers["Content-Length"] = str(len(body))
            headers["Connection"] = "close"
            connection = UnixConnection(socket_path)
            try:
                try:
                    connection.request(self.command, self.path, body=body, headers=headers)
                    response = connection.getresponse()
                except (OSError, http.client.HTTPException):
                    self.refuse(502, "TrueForge does not answer (yet)")
                    return
                self.send_response_only(response.status)
                for key, value in response.getheaders():
                    if key.lower() not in HOP_HEADERS + ("content-security-policy",):
                        self.send_header(key, value)
                self.send_header("Content-Security-Policy", CONTENT_POLICY)
                self.send_header("Referrer-Policy", "no-referrer")
                self.send_header("Connection", "close")
                self.end_headers()
                while self.command != "HEAD":
                    data = response.read1(65536)
                    if not data:
                        break
                    self.wfile.write(data)
                    self.wfile.flush()
            finally:
                connection.close()

        do_GET = do_HEAD = do_POST = do_PUT = do_PATCH = do_DELETE = pass_on

    class Server(socketserver.ThreadingTCPServer):
        daemon_threads = True
        allow_reuse_address = True
        address_family = socket.AF_INET6 if ":" in settings.bind else socket.AF_INET

        def handle_error(self, request, client_address):
            pass                                    # the browser went away

    try:
        return Server((settings.bind, settings.port), Handler)
    except OSError as exc:
        raise sandbox.Refusal("cannot listen on %s port %d: %s" % (settings.bind, settings.port, exc.strerror))


def private_directory(path):
    os.makedirs(path, mode=0o700, exist_ok=True)
    if os.path.islink(path) or os.stat(path).st_uid != os.getuid():
        raise sandbox.Refusal("%s is not a directory of this user" % path)
    return path


def stop_container(name, process):
    """Lets TrueForge close its database, which closing standard input asks for, before it is killed"""
    try:
        process.stdin.close()
        process.wait(timeout=STOP_SECONDS)
    except (OSError, subprocess.TimeoutExpired):
        sandbox.docker(AGENT, "kill", name, timeout=10)
        process.kill()
        process.wait()
    sandbox.docker(AGENT, "rm", "--force", name, timeout=10)


def serve():
    settings = Settings()
    security_options = sandbox.check_runtime(AGENT)
    private_directory(settings.directory)
    data = private_directory(os.path.join(settings.directory, "data"))
    workspace = private_directory(os.path.join(settings.directory, "workspace"))
    servers = Servers()

    llm_dir = sandbox.socket_directory("tf-llm-")
    ui_dir = sandbox.socket_directory("tf-ui-")
    name = "trueforge-ui-%d" % settings.port
    front = None
    llm = None
    mcp = None
    process = None
    try:
        # the port first: a UI that runs already on it keeps its container
        front = front_server(settings, os.path.join(ui_dir, "ui.sock"))
        sandbox.docker(AGENT, "rm", "--force", name, timeout=30)
        llm = sandbox.socket_server(os.path.join(llm_dir, "llm.sock"), None, 3600,
                                    rewrite=lambda body: (servers.current(), body), answers={"/model": servers.describe})
        threading.Thread(target=llm.serve_forever, daemon=True).start()
        if settings.gate is not None:
            mcp = mcpgate.socket_server(os.path.join(llm_dir, "mcp.sock"), settings.gate,
                                        log=lambda line: print(line, flush=True))
            threading.Thread(target=mcp.serve_forever, daemon=True).start()

        arguments = sandbox.container_arguments(AGENT, name, security_options, "org.gucef.trueforge-ui=true")
        arguments += ["--network", settings.network,
                      "--volume", data + ":/data:rw", "--volume", workspace + ":/workspace:rw",
                      "--volume", llm_dir + ":/run/llm:ro", "--volume", ui_dir + ":/run/ui:rw", "--workdir", "/workspace"]
        environment = {"HOME": "/agent-home", "TF_SOCKET": "/run/llm/llm.sock", "TF_UI_SOCKET": "/run/ui/ui.sock",
                       "TF_UI_PORT": str(settings.port), "TF_ALLOW_SHELL": "true" if settings.shell else "false",
                       "TF_MAX_TOKENS": str(AGENT.number("MAX_TOKENS", 0) or ""), "TF_WATCH_STDIN": "true"}
        if mcp is not None:
            environment["TF_MCP_SOCKET"] = "/run/llm/mcp.sock"
        for key, value in environment.items():
            arguments += ["--env", "%s=%s" % (key, value)]
        arguments += [AGENT.image(), "--ui"]

        sys.stdout.flush()
        process = subprocess.Popen([AGENT.docker_command()] + arguments, stdin=subprocess.PIPE)
        threading.Thread(target=front.serve_forever, daemon=True).start()
        address = "[%s]" % settings.bind if ":" in settings.bind else settings.bind
        print("TrueForge UI: http://%s:%d/   data and workspace: %s" % (address, settings.port, settings.directory))
        print("It has NO LOGIN: whoever reaches this address controls it, every user of this machine included.")
        if not settings.loopback:
            print("WARNING: it is served on %s, which other machines may reach. Anyone who does is its administrator." %
                  settings.bind)
        print("Network of the container: %s. Shell tool: %s." %
              ("none" if settings.network == "none" else "bridge (it can reach other hosts)",
               "enabled" if settings.shell else "disabled"))
        for line in settings.describe_mcp():
            print(line)
        sys.stdout.flush()
        code = process.wait()
        return code if code else sandbox.EXIT_FAILED        # it ends only when something is wrong
    finally:
        for number in (sandbox.signal.SIGTERM, sandbox.signal.SIGINT, sandbox.signal.SIGHUP):
            sandbox.signal.signal(number, sandbox.signal.SIG_IGN)
        if process is not None:
            stop_container(name, process)
        if front is not None:
            if process is not None:
                front.shutdown()
            front.server_close()
        for server in (llm, mcp):
            if server is not None:
                server.shutdown()
                server.server_close()
        shutil.rmtree(llm_dir, ignore_errors=True)
        shutil.rmtree(ui_dir, ignore_errors=True)


def main(arguments):
    try:
        if arguments == ["--check"]:
            settings = Settings()
            sandbox.check_runtime(AGENT)
            print("ready: image %s, %s port %d, network %s, shell %s" %
                  (AGENT.image(), settings.bind, settings.port, settings.network,
                   "enabled" if settings.shell else "disabled"))
            for line in settings.describe_mcp():
                print(line)
            return 0
        if arguments:
            print("usage: ui.py [--check]")
            return sandbox.EXIT_FAILED
        sandbox.catch_stop_signals()
        return serve()
    except sandbox.Refusal as exc:
        print("ERROR: %s" % exc)
        return sandbox.EXIT_FAILED
    except sandbox.Stopped:
        print("Stopped.")
        return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
