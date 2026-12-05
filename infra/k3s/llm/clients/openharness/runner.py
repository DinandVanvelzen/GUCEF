"""
Runs one task with OpenHarness inside the sandbox container of openharness-agent.sh.

The container has no network. The LLM server is reached through the unix socket OH_SOCKET, which host.py serves
outside the container; here it appears as a port on the loopback interface. OpenHarness gets only the tools of
ALLOWED_TOOLS (plus the shell when OH_ALLOW_SHELL is true): in print mode it approves every tool call by itself,
and its --allowed-tools and --disallowed-tools options do not apply there, so tools that must not run are not
registered at all.

OpenHarness exits with 0 after a failed request or at its turn limit, so its stream-json events decide the exit code:
0 done, 1 failed, 2 turn limit, 124 time limit, 130 the caller went away.

Environment: OH_SOCKET, OH_MODEL, OH_CONTEXT (tokens, optional), OH_ALLOW_SHELL, OH_MAX_TURNS, OH_MAX_TOKENS
(optional), OH_TIME_LIMIT (seconds), OH_UMASK (octal), OH_WATCH_STDIN (true: end when standard input closes).
Argument: the task.
"""

import json
import os
import shlex
import signal
import socket
import subprocess
import sys
import threading

ALLOWED_TOOLS = ["read_file", "write_file", "edit_file", "glob", "grep"]
SHELL_TOOL = "bash"
LINE_CHARS = 160
FINAL_CHARS = 4000

SANDBOX_NOTE = ("\n\nYou work in a sandbox without network access. Only the working directory can be changed, and its "
                ".git is read-only: do not commit. {shell}End with a short summary of what you changed{verified}.")


def env_true(name):
    return os.environ.get(name, "").lower() == "true"


def short(text, limit=LINE_CHARS):
    text = " ".join(str(text).split())
    return text if len(text) <= limit else text[:limit] + "..."


# ---------------------------------------------------------------------------
# The LLM server: a loopback port that leads to the unix socket
# ---------------------------------------------------------------------------

def pump(source, target):
    try:
        while True:
            data = source.recv(65536)
            if not data:
                break
            target.sendall(data)
    except OSError:
        pass
    try:
        target.shutdown(socket.SHUT_WR)
    except OSError:
        pass


def forward(client, path):
    upstream = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    try:
        upstream.connect(path)
    except OSError as exc:
        print("sandbox: the LLM socket cannot be reached: %s" % exc, flush=True)
        client.close()
        return
    back = threading.Thread(target=pump, args=(upstream, client), daemon=True)
    back.start()
    pump(client, upstream)
    back.join()
    client.close()
    upstream.close()


def serve_forwarder(path):
    listener = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    listener.bind(("127.0.0.1", 0))
    listener.listen(16)

    def accept():
        while True:
            client, _ = listener.accept()
            threading.Thread(target=forward, args=(client, path), daemon=True).start()

    threading.Thread(target=accept, daemon=True).start()
    return listener.getsockname()[1]


# ---------------------------------------------------------------------------
# The child: OpenHarness with the restricted tools
# ---------------------------------------------------------------------------

def run_openharness(port, task):
    import openharness.prompts.context as prompt_context
    import openharness.ui.runtime as runtime
    from openharness.tools.base import ToolRegistry, ToolResult

    def reporting_errors(execute):
        # OpenHarness ends the whole task when a tool raises, such as on a write to a read-only file
        async def run(arguments, context):
            try:
                return await execute(arguments, context)
            except Exception as exc:
                return ToolResult(output="%s: %s" % (type(exc).__name__, exc), is_error=True)
        return run

    allowed = list(ALLOWED_TOOLS) + ([SHELL_TOOL] if env_true("OH_ALLOW_SHELL") else [])
    full_registry = runtime.create_default_tool_registry

    def restricted_registry(mcp_manager=None):
        full = full_registry(None)
        registry = ToolRegistry()
        for tool in full.list_tools():
            if tool.name in allowed:
                tool.execute = reporting_errors(tool.execute)
                registry.register(tool)
        missing = set(allowed) - {tool.name for tool in registry.list_tools()}
        if missing:
            raise SystemExit("sandbox: OpenHarness has no tool(s) %s" % ", ".join(sorted(missing)))
        return registry

    runtime.create_default_tool_registry = restricted_registry
    # the prompt does not offer skills and subagents, whose tools are not there
    prompt_context._build_skills_section = lambda *args, **kwargs: None
    prompt_context._build_delegation_section = lambda: ""

    sys.argv = ["oh", "-p", task, "--output-format", "stream-json", "--api-format", "openai",
                "--base-url", "http://127.0.0.1:%d/v1" % port, "--model", os.environ.get("OH_MODEL") or "local",
                "--max-turns", os.environ.get("OH_MAX_TURNS") or "50", "--permission-mode", "full_auto"]
    from openharness.cli import app
    app()


# ---------------------------------------------------------------------------
# The parent: settings, the child and what it reports
# ---------------------------------------------------------------------------

def write_home(shell_path):
    home = os.environ["HOME"]
    config = os.path.join(home, ".openharness")
    os.makedirs(config, exist_ok=True)
    with open(os.path.join(config, "settings.json"), "w") as file:
        json.dump({"memory": {"enabled": False}, "allow_project_plugins": False}, file)
    # the shell tool starts login shells, which would replace the PATH of the image with the one of /etc/profile
    with open(os.path.join(home, ".profile"), "w") as file:
        file.write("export PATH=%s\n" % shlex.quote(shell_path))


class Report:
    """Turns the stream-json events into a few lines per tool call and the final answer"""

    def __init__(self):
        self.pending = []
        self.final = ""
        self.answered = False
        self.errors = []
        self.turn_limit = False
        self.tool_calls = 0

    def handle(self, line):
        try:
            event = json.loads(line)
            kind = event["type"]
        except (ValueError, KeyError, TypeError):
            if line.strip():
                print(short(line), flush=True)
            return
        if kind == "tool_started":
            self.answered = False
            self.pending.append((event.get("tool_name"), event.get("tool_input") or {}))
        elif kind == "tool_completed":
            self.tool_calls += 1
            name = event.get("tool_name")
            tool_input = {}
            for index, (pending_name, pending_input) in enumerate(self.pending):
                if pending_name == name:
                    tool_input = pending_input
                    del self.pending[index]
                    break
            what = tool_input.get("command") or tool_input.get("path") or tool_input.get("file_path") or \
                tool_input.get("pattern") or ""
            outcome = "ok"
            if event.get("is_error"):
                lines = [item for item in str(event.get("output", "")).splitlines() if item.strip()]
                outcome = "failed: " + short(lines[-1] if lines else "(no output)")
            print("> %s %s: %s" % (name, short(what), outcome), flush=True)
        elif kind == "assistant_complete":
            text = str(event.get("text", "")).strip()
            if text:
                self.final = text
                self.answered = True
        elif kind == "error":
            self.errors.append(short(event.get("message", ""), 500))
            self.answered = False
        elif kind == "system":
            message = str(event.get("message", ""))
            if "max_turns" in message:
                self.turn_limit = True
            print(short(message, 500), flush=True)
        elif kind == "status":
            print(short(event.get("message", "")), flush=True)

    def conclude(self, child_code):
        if self.final and (self.answered or self.turn_limit):
            text = self.final if len(self.final) <= FINAL_CHARS else self.final[:FINAL_CHARS] + "\n[...]"
            print("\n" + text, flush=True)
        if self.turn_limit:
            print("OpenHarness stopped at the turn limit before it was done (%d tool calls)." % self.tool_calls)
            return 2
        if child_code != 0 or not self.answered:
            reason = self.errors[-1] if self.errors else \
                ("it exited with %d" % child_code if child_code != 0 else "the model gave no final answer")
            print("OpenHarness failed: %s" % reason)
            return 1
        return 0


def main():
    if len(sys.argv) == 4 and sys.argv[1] == "--child":
        run_openharness(int(sys.argv[2]), sys.argv[3])
        return 0
    if len(sys.argv) == 2 and sys.argv[1] == "--selftest":
        import openharness.cli                      # noqa: F401
        import openharness.ui.runtime as runtime
        names = {tool.name for tool in runtime.create_default_tool_registry(None).list_tools()}
        missing = set(ALLOWED_TOOLS + [SHELL_TOOL]) - names
        if missing:
            print("OpenHarness has no tool(s) %s" % ", ".join(sorted(missing)))
            return 1
        return 0
    if len(sys.argv) != 2 or not sys.argv[1].strip():
        print("usage: runner.py <task>")
        return 1

    if os.environ.get("OH_UMASK"):
        os.umask(int(os.environ["OH_UMASK"], 8))     # files in the working directory as the user makes them
    task = sys.argv[1].strip()
    shell = env_true("OH_ALLOW_SHELL")
    if task.startswith("/"):
        task = "Task: " + task                      # OpenHarness would run it as one of its slash commands
    task += SANDBOX_NOTE.format(
        shell="You can run shell commands: build and test to check your work. " if shell else "You cannot run commands. ",
        verified=" and how you checked it" if shell else "")

    port = serve_forwarder(os.environ["OH_SOCKET"])
    write_home(os.environ.get("PATH", "/usr/local/bin:/usr/bin:/bin"))
    time_limit = int(os.environ.get("OH_TIME_LIMIT") or "1800")

    environment = dict(os.environ)
    environment["_TYPER_STANDARD_TRACEBACK"] = "1"
    environment["OPENAI_API_KEY"] = "local"         # the real key stays outside, host.py adds it
    environment["OPENHARNESS_TIMEOUT"] = str(time_limit)    # its default of 30 s is too short for a long local prompt
    if os.environ.get("OH_CONTEXT"):
        environment["OPENHARNESS_CONTEXT_WINDOW_TOKENS"] = os.environ["OH_CONTEXT"]
    if os.environ.get("OH_MAX_TOKENS"):
        environment["OPENHARNESS_MAX_TOKENS"] = os.environ["OH_MAX_TOKENS"]

    child = subprocess.Popen([sys.executable, "-I", os.path.abspath(__file__), "--child", str(port), task],
                             env=environment, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                             stderr=subprocess.PIPE, text=True, errors="replace", start_new_session=True)
    stopped = []

    def stop(code, why):
        if not stopped:
            stopped.append(code)
            print(why, flush=True)
        try:
            os.killpg(child.pid, signal.SIGKILL)
        except OSError:
            pass
        # a command of the shell tool may still hold the pipes; ending this process ends the container
        sys.stdout.flush()
        os._exit(stopped[0])

    signal.signal(signal.SIGTERM, lambda *args: stop(130, "Stopped."))
    timer = threading.Timer(time_limit, stop, (124, "Stopped at the time limit of %d s." % time_limit))
    timer.daemon = True
    timer.start()
    if env_true("OH_WATCH_STDIN"):
        def watch():
            while os.read(0, 4096):
                pass
            stop(130, "Stopped: the caller went away.")
        threading.Thread(target=watch, daemon=True).start()

    errors = []

    def drain():
        for line in child.stderr:
            errors.append(line.rstrip("\n"))
            del errors[:-20]

    drainer = threading.Thread(target=drain, daemon=True)
    drainer.start()
    report = Report()
    for line in child.stdout:
        report.handle(line.rstrip("\n"))
    code = child.wait()
    drainer.join(2)
    if code != 0 or report.errors or not report.answered:
        for line in errors:
            print(short(line, 500))
    return report.conclude(code)


if __name__ == "__main__":
    result = main()
    sys.stdout.flush()
    os._exit(result)
