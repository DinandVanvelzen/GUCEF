"""
The part of the coding agent clients (openharness-agent.sh, trueforge-agent.sh) outside their sandbox: the container
runtime, the checks of the working directory, the way to the LLM server and a task in a container.

The container sees the working directory (at the same path, read-write for a task, read-only for a question) and
nothing else of this machine. It has no
network: the only way out is a unix socket that the script outside serves, which passes chat completion requests to the
LLM server and adds the API key, so the key never enters the container. It runs as the invoking user, with a read-only
root file system, no capabilities and limits on memory, CPUs, processes and time.

What a program on this machine would later run or obey by itself is kept out of reach: every .git (and bare
repository), .claude, .vscode, .mcp.json, .envrc, .githooks, and the files and hook directories the git configuration
of the directory refers to, are mounted read-only. One that appears during the task is renamed afterwards and the task
fails. The other files the task wrote, build files and scripts included, are as untrusted as the model: review them
before running them.

The text of a task never is an argument or a variable of a process: with a task file (--task-file, a file of the
invoking user that nobody else can read) it does not reach the command line of this script, and for an agent that
reads its task from a file (Agent task_file) it reaches the container as a file of the private directory of the run,
mounted read-only, instead of as an argument of docker.
"""

import http.client
import json
import os
import pwd
import secrets
import shutil
import signal
import socketserver
import stat
import subprocess
import sys
import tempfile
import threading
from http.server import BaseHTTPRequestHandler
from urllib.parse import urlsplit

PROTECTED_NAMES = (".git", ".claude", ".vscode", ".mcp.json", ".envrc", ".githooks")
MAX_MOUNTS = 500
MAX_REQUEST_BYTES = 64 * 1024 * 1024
LLM_PATHS = ("/v1/chat/completions",)
MAX_TASK_FILE_BYTES = 1024 * 1024
RUN_DIR_IN_CONTAINER = "/run/llm"

EXIT_FAILED = 1
EXIT_UNAVAILABLE = 3
EXIT_QUARANTINED = 4


class Refusal(Exception):
    pass


class Unavailable(Refusal):
    """What the task needs outside the sandbox is not there now; the message is the whole line to print"""


class Agent:
    """What tells the agents apart outside their sandbox"""

    def __init__(self, name, title, prefix, reserved_paths, leftovers=(), questions=False, task_file=False):
        self.name = name                        # openharness: the image, the container and its label
        self.title = title                      # OpenHarness
        self.prefix = prefix                    # of its environment variables: OPENHARNESS
        self.reserved_paths = reserved_paths    # of the container, which a working directory cannot be
        self.leftovers = leftovers              # directories the agent makes in every directory, removed when empty
        self.questions = questions              # it has a question mode
        self.task_file = task_file              # its image takes --task-file <path> instead of the task

    def variable(self, suffix):
        return self.prefix + "_" + suffix

    def setting(self, suffix, default):
        return setting(self.variable(suffix), default)

    def number(self, suffix, default):
        return number(self.variable(suffix), default)

    def image(self):
        return self.setting("IMAGE", "gucef-%s-agent:local" % self.name)

    def docker_command(self):
        return self.setting("DOCKER", "docker")

    def shell_allowed(self):
        return os.environ.get(self.variable("ALLOW_SHELL"), "").lower() == "true"


def setting(name, default):
    return os.environ.get(name) or default


def number(name, default):
    value = setting(name, str(default))
    if not value.isdigit():
        raise Refusal("%s is not a number: %s" % (name, value))
    return int(value)


# ---------------------------------------------------------------------------
# The container runtime
# ---------------------------------------------------------------------------

def docker(agent, *arguments, timeout=30):
    try:
        return subprocess.run([agent.docker_command()] + list(arguments), stdin=subprocess.DEVNULL, capture_output=True,
                              text=True, errors="replace", timeout=timeout)
    except (OSError, subprocess.TimeoutExpired) as exc:
        return subprocess.CompletedProcess(arguments, 127, "", str(exc))


def check_runtime(agent):
    """@return the security options of the docker daemon. Raises Refusal when tasks cannot run"""
    if shutil.which(agent.docker_command()) is None:
        raise Refusal("there is no container runtime (%s): %s only runs inside a container" %
                      (agent.docker_command(), agent.title))
    info = docker(agent, "info", "--format", "{{json .SecurityOptions}}")
    if info.returncode != 0:
        lines = info.stderr.strip().splitlines()
        raise Refusal("docker cannot be used by this user: %s" % (lines[-1] if lines else "docker info failed"))
    if docker(agent, "image", "inspect", "--format", "{{.Id}}", agent.image()).returncode != 0:
        raise Refusal("the image %s is not there: run %s-install.sh" % (agent.image(), agent.name))
    return info.stdout


def user_arguments(security_options):
    # with a rootless daemon the root of the container is the invoking user
    if "name=rootless" in security_options:
        return ["--user", "0:0"]
    arguments = ["--user", "%d:%d" % (os.getuid(), os.getgid())]
    if "name=userns" in security_options:
        arguments.append("--userns=host")
    return arguments


# ---------------------------------------------------------------------------
# The working directory
# ---------------------------------------------------------------------------

def read_task_file(path):
    """
    The text of a task file: a regular file (no symbolic link) of the invoking user that nobody else can read or write,
    at most MAX_TASK_FILE_BYTES of UTF-8. Raises Refusal
    """
    try:
        descriptor = os.open(path, os.O_RDONLY | os.O_NOFOLLOW | os.O_NONBLOCK | getattr(os, "O_CLOEXEC", 0))
    except OSError as exc:
        raise Refusal("the task file cannot be opened: %s" % exc.strerror)
    try:
        status = os.fstat(descriptor)
        if not stat.S_ISREG(status.st_mode):
            raise Refusal("the task file is not a regular file")
        if status.st_uid != os.geteuid() or status.st_mode & 0o077:
            raise Refusal("the task file has to belong to this user and be readable by nobody else (mode 0600)")
        if status.st_size > MAX_TASK_FILE_BYTES:
            raise Refusal("the task file is larger than %d bytes" % MAX_TASK_FILE_BYTES)
        with os.fdopen(descriptor, "rb") as stream:
            descriptor = None
            data = stream.read(MAX_TASK_FILE_BYTES + 1)
    finally:
        if descriptor is not None:
            os.close(descriptor)
    if len(data) > MAX_TASK_FILE_BYTES:
        raise Refusal("the task file is larger than %d bytes" % MAX_TASK_FILE_BYTES)
    try:
        return data.decode("utf-8")
    except UnicodeDecodeError:
        raise Refusal("the task file is not UTF-8")


def task_arguments(arguments):
    """'arguments' with a trailing "--task-file PATH" replaced by the text of that file. Raises Refusal"""
    if len(arguments) >= 2 and arguments[-2] == "--task-file":
        return list(arguments[:-2]) + [read_task_file(arguments[-1])]
    return list(arguments)


def write_private_file(path, text):
    """A new file, for the invoking user only (0600); nothing that exists at the path is used"""
    descriptor = os.open(path, os.O_WRONLY | os.O_CREAT | os.O_EXCL | os.O_NOFOLLOW | getattr(os, "O_CLOEXEC", 0), 0o600)
    with os.fdopen(descriptor, "wb") as stream:
        stream.write(text.encode("utf-8"))


def is_inside(path, parent):
    return path == parent or path.startswith(parent.rstrip("/") + "/")


def check_directory(agent, directory):
    if not os.path.isdir(directory):
        raise Refusal("not a directory: %s" % directory)
    path = os.path.realpath(directory)
    if ":" in path:
        raise Refusal("a path with ':' cannot be mounted: %s" % path)
    if ".git" in path.split("/"):
        raise Refusal("%s is inside a git directory" % path)
    homes = {os.path.realpath(pwd.getpwuid(os.getuid()).pw_dir)}
    if os.environ.get("HOME"):
        homes.add(os.path.realpath(os.environ["HOME"]))
    for home in homes:
        if home != "/" and is_inside(home, path):
            raise Refusal("%s holds a home directory: name the repository to work in" % path)
        for private in (".ssh", ".gnupg", ".aws", ".kube", ".docker", ".config"):
            if is_inside(path, os.path.join(home, private)):
                raise Refusal("%s holds credentials or settings of the user" % path)
    if path in ("/", "/var", "/opt", "/tmp", "/home", "/root", "/srv", "/mnt", "/media"):
        raise Refusal("%s is too much to hand to the agent: name the repository to work in" % path)
    for system in ("/proc", "/sys", "/dev", "/boot", "/etc", "/usr", "/bin", "/sbin", "/lib", "/lib32", "/lib64",
                   "/run", "/var/run") + tuple(agent.reserved_paths):
        if is_inside(path, system):
            raise Refusal("%s is a system directory" % path)
    return path


def looks_like_git_directory(names):
    return "HEAD" in names and ("commondir" in names or
                                ("objects" in names and "refs" in names and names["objects"] and names["refs"]))


def out_of_reach(directory):
    try:
        return os.lstat(directory).st_uid != os.getuid() and not os.access(directory, os.W_OK)
    except OSError:
        return False


def scan(root):
    """
    @return (protected, outward, unreadable): protected maps the path of every protected entry to what identifies it,
    outward lists the symbolic links that lead out of the directory
    """
    protected = {}
    outward = set()
    unreadable = []
    pending = [root]

    def add(path, kind):
        target = os.readlink(path) if kind == "link" else None
        parent = os.lstat(os.path.dirname(path))
        protected[path] = (kind, target, parent.st_dev, parent.st_ino)

    while pending:
        directory = pending.pop()
        try:
            mode = os.lstat(directory).st_mode
            if mode & stat.S_IRWXU != stat.S_IRWXU and os.lstat(directory).st_uid == os.getuid():
                # a directory of this user that cannot be listed could hide anything from this scan
                os.chmod(directory, stat.S_IMODE(mode) | stat.S_IRWXU)
            with os.scandir(directory) as iterator:
                entries = list(iterator)
        except OSError as exc:
            # a directory of someone else that cannot be written is out of reach of the agent as well
            if not out_of_reach(directory):
                unreadable.append("%s (%s)" % (directory, exc.strerror))
            continue
        names = {entry.name: entry.is_dir(follow_symlinks=False) for entry in entries}
        if looks_like_git_directory(names):
            add(directory, "bare")
            if directory != root:
                continue
        for entry in entries:
            kind = "link" if entry.is_symlink() else "dir" if entry.is_dir(follow_symlinks=False) else "file"
            if entry.name in PROTECTED_NAMES:
                add(entry.path, kind)
                continue
            if kind == "dir":
                pending.append(entry.path)
            elif kind == "link" and not is_inside(os.path.realpath(entry.path), root):
                outward.add(entry.path)
    return protected, outward, unreadable


def git_references(root):
    """Files and directories inside 'root' that the git configuration in effect there refers to"""
    environment = dict(os.environ, GIT_OPTIONAL_LOCKS="0")
    try:
        listing = subprocess.run(["git", "-C", root, "config", "--list", "--show-origin", "--includes", "-z"],
                                 stdin=subprocess.DEVNULL, capture_output=True, timeout=30, env=environment)
        top = subprocess.run(["git", "-C", root, "rev-parse", "--show-toplevel"], stdin=subprocess.DEVNULL,
                             capture_output=True, text=True, timeout=30, env=environment)
    except (OSError, subprocess.TimeoutExpired):
        return set()
    worktree = top.stdout.strip() if top.returncode == 0 else root
    references = set()
    fields = listing.stdout.decode("utf-8", "replace").split("\0")
    for origin, item in zip(fields[0::2], fields[1::2]):
        key, _, value = item.partition("\n")
        origin_dir = worktree
        if origin.startswith("file:"):
            origin_file = os.path.join(worktree, origin[5:])
            if not os.path.isabs(origin[5:]):
                origin_file = os.path.join(root, origin[5:])
                if not os.path.exists(origin_file):
                    origin_file = os.path.join(worktree, origin[5:])
            origin_dir = os.path.dirname(origin_file)
            references.add(os.path.realpath(origin_file))
        if not value:
            continue
        if key == "core.hookspath":
            references.add(os.path.realpath(os.path.join(worktree, os.path.expanduser(value))))
        elif key == "include.path" or (key.startswith("includeif.") and key.endswith(".path")):
            references.add(os.path.realpath(os.path.join(origin_dir, os.path.expanduser(value))))
    git_dir = os.path.join(root, ".git")
    return {path for path in references if is_inside(path, root) and not is_inside(path, git_dir)}


class Guard:
    """The state of the working directory before the task, and what to check after it"""

    def __init__(self, root, leftovers=()):
        self.root = root
        self.leftovers = leftovers
        self.protected, self.outward, unreadable = scan(root)
        if unreadable:
            raise Refusal("cannot check %s for repositories: %s" % (root, unreadable[0]))
        if root in self.protected:
            raise Refusal("%s is a git directory itself" % root)
        mounts = set()
        for path, (kind, target, _, _) in self.protected.items():
            if kind == "link":
                if os.path.basename(path) == ".git":
                    raise Refusal("%s is a symbolic link, which cannot be protected" % path)
                resolved = os.path.realpath(path)
                if os.path.exists(resolved) and is_inside(resolved, root):
                    mounts.add(resolved)
            else:
                mounts.add(path)
        self.absent = set()
        for path in git_references(root):
            if path == root:
                raise Refusal("the git configuration makes the whole directory a hooks directory")
            if os.path.exists(path):
                mounts.add(path)
            else:
                self.absent.add(path)
        self.mounts = sorted(mounts)
        if len(self.mounts) > MAX_MOUNTS:
            raise Refusal("%d repositories and settings directories below %s: name a smaller directory" %
                          (len(self.mounts), root))
        if any(":" in path for path in self.mounts):
            raise Refusal("a protected path holds ':' and cannot be mounted")

    def verify(self, suffix):
        """Renames what appeared that may not. @return (messages, whether the directory is clean)"""
        # what the agent makes in every directory it works in, removed when nothing is in it
        for relative in self.leftovers:
            try:
                os.rmdir(os.path.join(self.root, relative))
            except OSError:
                pass
        messages = []
        clean = True
        protected, outward, unreadable = scan(self.root)
        found = [path for path, identity in protected.items() if self.protected.get(path) != identity]
        found += [path for path in self.absent if os.path.lexists(path)]
        for path in sorted(set(found)):
            clean = False
            victim = os.path.join(path, "HEAD") if protected.get(path, ("",))[0] == "bare" else path
            renamed = "%s.quarantined-%s" % (victim, suffix)
            if not os.path.lexists(victim):
                messages.append("SECURITY: %s appeared during the task and is gone again." % os.path.relpath(victim, self.root))
                continue
            try:
                os.rename(victim, renamed)
                messages.append("SECURITY: %s appeared during the task and was renamed to %s. Do not use it unread." %
                                (os.path.relpath(victim, self.root), os.path.basename(renamed)))
            except OSError as exc:
                messages.append("SECURITY: %s appeared during the task and could NOT be renamed (%s): remove it before "
                                "running git or an editor there." % (victim, exc.strerror))
        for path in sorted(set(self.protected) - set(protected)):
            clean = False
            messages.append("SECURITY: %s is not where it was before the task: check the directories around it." %
                            os.path.relpath(path, self.root))
        for item in unreadable:
            clean = False
            messages.append("SECURITY: %s cannot be checked." % item)
        added = sorted(outward - self.outward)
        if added:
            messages.append("WARNING: new symbolic links lead out of the directory: " +
                            ", ".join(os.path.relpath(path, self.root) for path in added[:5]) +
                            (" and %d more" % (len(added) - 5) if len(added) > 5 else ""))
        return messages, clean


# ---------------------------------------------------------------------------
# The LLM server
# ---------------------------------------------------------------------------

class LlmServer:

    def __init__(self, url, api_key):
        parts = urlsplit(url)
        if parts.scheme not in ("http", "https") or not parts.hostname:
            raise Refusal("LOCAL_LLM_URL is not an http or https URL: %s" % url)
        self.url = url
        self.secure = parts.scheme == "https"
        self.host = parts.hostname
        self.port = parts.port
        self.base = parts.path.rstrip("/")
        self.api_key = api_key

    def connect(self, timeout):
        kind = http.client.HTTPSConnection if self.secure else http.client.HTTPConnection
        return kind(self.host, self.port, timeout=timeout)

    def headers(self):
        return {"Authorization": "Bearer " + self.api_key} if self.api_key else {}

    def get_json(self, path):
        connection = self.connect(5)
        try:
            connection.request("GET", self.base + path, headers=self.headers())
            response = connection.getresponse()
            body = response.read(1024 * 1024)
            return json.loads(body) if response.status == 200 else None
        except (OSError, ValueError, http.client.HTTPException):
            return None
        finally:
            connection.close()


class SocketServer(socketserver.ThreadingMixIn, socketserver.UnixStreamServer):
    daemon_threads = True

    def handle_error(self, request, client_address):
        pass                                        # the agent went away in the middle of a response


def socket_server(path, llm, timeout, rewrite=None, answers=None):
    """
    The only way out of the sandbox: chat completion requests, passed on with the API key. 'rewrite' may change the body
    of a request; 'answers' maps the paths of GET requests the script outside answers itself to what returns them
    """

    class Handler(BaseHTTPRequestHandler):

        def log_message(self, *arguments):
            pass

        def refuse(self, status, message):
            body = json.dumps({"error": {"message": message}}).encode()
            self.send_response(status)
            self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def do_GET(self):
            answer = (answers or {}).get(self.path)
            if answer is None:
                self.refuse(403, "the sandbox only passes chat completions")
                return
            body = json.dumps(answer()).encode()
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def do_POST(self):
            length = self.headers.get("Content-Length", "")
            if self.path not in LLM_PATHS or not length.isdigit() or int(length) > MAX_REQUEST_BYTES:
                self.refuse(403, "the sandbox only passes chat completions")
                return
            content = self.rfile.read(int(length))
            server = llm
            if rewrite is not None:
                server, content = rewrite(content)
            headers = server.headers()
            headers["Content-Type"] = "application/json"
            connection = server.connect(timeout)
            try:
                try:
                    connection.request("POST", server.base + self.path, body=content, headers=headers)
                    response = connection.getresponse()
                except (OSError, http.client.HTTPException) as exc:
                    self.refuse(502, "the LLM server %s did not answer: %s" % (server.url, exc))
                    return
                self.send_response(response.status)
                self.send_header("Content-Type", response.getheader("Content-Type", "application/json"))
                self.end_headers()
                while True:
                    data = response.read1(65536)
                    if not data:
                        break
                    self.wfile.write(data)
                    self.wfile.flush()
            finally:
                connection.close()

    return SocketServer(path, Handler)


def describe_model(llm):
    """@return the model name and the context size per request the server reports; None for what it does not say"""
    props = llm.get_json("/props") or {}
    context = (props.get("default_generation_settings") or {}).get("n_ctx")
    return os.environ.get("LOCAL_LLM_MODEL") or props.get("model_alias") or "local", context


# ---------------------------------------------------------------------------
# A task
# ---------------------------------------------------------------------------

class Stopped(BaseException):
    pass


def container_arguments(agent, name, security_options, label):
    """The restrictions every container of the agents runs with"""
    cpus = min(agent.number("CPUS", 4) or 1, os.cpu_count() or 1)
    memory = agent.setting("MEMORY", "8g")
    return ["run", "--rm", "--interactive", "--init", "--pull", "never", "--name", name,
            "--label", label,
            "--read-only", "--cap-drop", "ALL", "--security-opt", "no-new-privileges",
            "--pids-limit", str(agent.number("PIDS", 1024)), "--memory", memory, "--memory-swap", memory,
            "--cpus", str(cpus),
            "--tmpfs", "/tmp:rw,exec,nosuid,nodev,mode=1777,size=" + agent.setting("TMP_SIZE", "2g"),
            "--tmpfs", "/agent-home:rw,exec,nosuid,nodev,mode=1777,size=1g"] + user_arguments(security_options)


def socket_directory(prefix):
    temporary = tempfile.gettempdir()
    # the path of a unix socket is short
    return tempfile.mkdtemp(prefix=prefix, dir=temporary if len(temporary) < 60 else "/tmp")


def run_container(agent, name, arguments, limit):
    """Runs the container and waits for it; stops it when this script is stopped. @return the exit code"""
    process = None
    code = EXIT_FAILED
    try:
        sys.stdout.flush()
        # standard input stays open for as long as this script lives: the container ends when it closes
        process = subprocess.Popen([agent.docker_command()] + arguments, stdin=subprocess.PIPE)
        code = process.wait(timeout=limit + 60 if limit else None)
    except subprocess.TimeoutExpired:
        print("Stopped at the time limit of %d s." % limit, flush=True)
        code = 124
    except Stopped:
        print("Stopped.", flush=True)
        code = 143
    finally:
        if process is not None and process.poll() is None:
            docker(agent, "kill", name, timeout=10)
            try:
                process.stdin.close()
                process.wait(timeout=2)
            except (OSError, subprocess.TimeoutExpired):
                process.kill()
                process.wait()
            docker(agent, "rm", "--force", name, timeout=10)
    return code


def run_task(agent, directory, task, environment, gate=None, question=False, files=None):
    """
    Runs 'task' on 'directory' in a container of the agent. 'environment(model, context, limit, umask)' gives the
    variables of the container, and is given question=True for a question. 'gate(root)' gives the MCP gate (mcpgate.py)
    of the task, or None for no MCP servers. A question gets the directory read-only: nothing in it can be written,
    so there is nothing to protect or to check afterwards. 'files' (name: text) are written to the private directory
    of the run, which the container sees read-only at RUN_DIR_IN_CONTAINER; an agent with task_file gets its task
    there too, as the file "task"
    """
    security_options = check_runtime(agent)
    root = check_directory(agent, directory)
    llm = LlmServer(setting("LOCAL_LLM_URL", "http://localhost:8080"), os.environ.get("LOCAL_LLM_API_KEY", ""))
    if llm.get_json("/health") is None:
        raise Refusal("local LLM server not reachable at %s" % llm.url)
    model, context = describe_model(llm)

    # the time limit of the container: the configured one, and a backstop for the timeout of the caller
    limit = agent.number("QUESTION_TIME_LIMIT", 300) if question else agent.number("TIME_LIMIT", 0)
    caller = agent.number("CALL_TIMEOUT", 0)
    if caller:
        limit = min(limit or caller + 30, caller + 30)
    limit = limit or 1800
    umask = os.umask(0)
    os.umask(umask)

    task_gate = gate(root) if gate is not None else None
    guard = None if question else Guard(root, agent.leftovers)
    identifier = secrets.token_hex(4)
    name = "%s-agent-%d-%s" % (agent.name, os.getpid(), identifier)
    socket_dir = socket_directory(agent.name[:2] + "-llm-")
    server = None
    mcp = None
    code = EXIT_FAILED
    try:
        private = dict(files or {})
        if agent.task_file:
            private["task"] = task
        for file_name, text in private.items():
            write_private_file(os.path.join(socket_dir, file_name), text)
        server = socket_server(os.path.join(socket_dir, "llm.sock"), llm, limit)
        threading.Thread(target=server.serve_forever, daemon=True).start()
        if task_gate is not None:
            import mcpgate                      # next to this file; only the agents with MCP servers need it
            mcp = mcpgate.socket_server(os.path.join(socket_dir, "mcp.sock"), task_gate,
                                        log=lambda line: print(line, flush=True))
            threading.Thread(target=mcp.serve_forever, daemon=True).start()
            print("MCP tools of the task: %s." % task_gate.summary())

        arguments = container_arguments(agent, name, security_options, "org.gucef.%s-agent=true" % agent.name)
        arguments += ["--network", "none", "--volume", "%s:%s:%s" % (root, root, "ro" if question else "rw")]
        for path in guard.mounts if guard else ():
            arguments += ["--volume", "%s:%s:ro" % (path, path)]
        arguments += ["--volume", "%s:%s:ro" % (socket_dir, RUN_DIR_IN_CONTAINER), "--workdir", root]
        extra = {"question": True} if question else {}
        variables = environment(model, context, limit, "%03o" % umask, **extra)
        if mcp is not None:
            variables["TF_MCP_SOCKET"] = "/run/llm/mcp.sock"
        for key, value in variables.items():
            arguments += ["--env", "%s=%s" % (key, value)]
        if agent.task_file:
            arguments += [agent.image(), "--task-file", RUN_DIR_IN_CONTAINER + "/task"]
        else:
            arguments += [agent.image(), task]
        code = run_container(agent, name, arguments, limit)
    finally:
        # in a process of its own: a caller that kills this one after a grace period does not stop the check
        if guard:
            code = verify_detached(guard, identifier, code)
        for each in (server, mcp):
            if each is not None:
                each.shutdown()
                each.server_close()
        shutil.rmtree(socket_dir, ignore_errors=True)
    return code


def run_command(agent, directory, command):
    """
    Runs the shell command 'command' on 'directory' in a container of the agent, without the agent and without a
    network: how a caller checks what a task wrote before anything of it runs on this machine. Only where the agent
    may run commands itself. @return the exit code of the command, or 4 when the directory needs a check
    """
    if not agent.shell_allowed():
        raise Refusal("%s may not run commands: %s_ALLOW_SHELL is not true" % (agent.title, agent.prefix))
    security_options = check_runtime(agent)
    root = check_directory(agent, directory)
    limit = agent.number("TIME_LIMIT", 0)
    caller = agent.number("CALL_TIMEOUT", 0)
    if caller:
        limit = min(limit or caller + 30, caller + 30)
    limit = limit or 1800
    umask = os.umask(0)
    os.umask(umask)

    guard = Guard(root, agent.leftovers)
    identifier = secrets.token_hex(4)
    name = "%s-agent-%d-%s" % (agent.name, os.getpid(), identifier)
    code = EXIT_FAILED
    try:
        arguments = container_arguments(agent, name, security_options, "org.gucef.%s-agent=true" % agent.name)
        arguments += ["--network", "none", "--volume", "%s:%s:rw" % (root, root)]
        for path in guard.mounts:
            arguments += ["--volume", "%s:%s:ro" % (path, path)]
        arguments += ["--workdir", root, "--env", "HOME=/agent-home",
                      # the limit holds inside the container too, should this script be killed
                      "--entrypoint", "timeout", agent.image(), "--kill-after=10", str(limit),
                      "bash", "-c", 'umask %03o; eval "$1"' % umask, "bash", command]
        code = run_container(agent, name, arguments, limit)
    finally:
        code = verify_detached(guard, identifier, code)
    return code


def verify_detached(guard, identifier, code):
    sys.stdout.flush()
    child = os.fork()
    if child == 0:
        result = EXIT_QUARANTINED
        try:
            os.setsid()
            for number_ in (signal.SIGTERM, signal.SIGINT, signal.SIGHUP):
                signal.signal(number_, signal.SIG_IGN)
            messages, clean = guard.verify(identifier)
            for message in messages:
                print(message, flush=True)
            result = code if clean or code == 143 else EXIT_QUARANTINED
        except BaseException as exc:                # whatever went wrong, the directory was not verified
            print("SECURITY: %s could not be checked after the task: %s" % (guard.root, exc), flush=True)
        finally:
            os._exit(result & 0xff)
    _, status = os.waitpid(child, 0)
    return os.WEXITSTATUS(status) if os.WIFEXITED(status) else EXIT_QUARANTINED


def stop_handler(signal_number, frame):
    signal.signal(signal.SIGTERM, signal.SIG_IGN)
    signal.signal(signal.SIGINT, signal.SIG_IGN)
    signal.signal(signal.SIGHUP, signal.SIG_IGN)
    raise Stopped()


def catch_stop_signals():
    for signal_number in (signal.SIGTERM, signal.SIGINT, signal.SIGHUP):
        signal.signal(signal_number, stop_handler)


def main(agent, arguments, environment, gate=None, files=None):
    """
    --check, or -C <dir> <task>, -C <dir> --run <command>, or -C <dir> --question <question> for an agent with a
    question mode. The task, command or question may be "--task-file <path>" instead (see read_task_file). 'files':
    see run_task
    """
    try:
        arguments = task_arguments(arguments)
        if arguments == ["--check"]:
            check_runtime(agent)
            print("ready: image %s, shell %s%s" % (agent.image(), "enabled" if agent.shell_allowed() else "disabled",
                                                   ", question mode" if agent.questions else ""))
            return 0
        if len(arguments) == 4 and arguments[0] == "-C" and arguments[2] == "--run" and arguments[3].strip():
            catch_stop_signals()
            return run_command(agent, arguments[1], arguments[3])
        question = agent.questions and len(arguments) == 4 and arguments[2] == "--question"
        if len(arguments) != (4 if question else 3) or arguments[0] != "-C" or not arguments[-1].strip():
            print("usage: host.py -C <dir> %s<task>" % ("[--question] " if agent.questions else ""))
            return EXIT_FAILED
        catch_stop_signals()
        return run_task(agent, arguments[1], arguments[-1], environment, gate, question, files)
    except Unavailable as exc:
        print(str(exc), flush=True)
        return EXIT_UNAVAILABLE
    except Refusal as exc:
        print("ERROR: %s" % exc)
        return EXIT_FAILED
    except Stopped:
        print("Stopped.")
        return 143
