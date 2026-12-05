"""
The part of trueforge-agent.sh outside the sandbox: it runs one task with TrueForge in a container, with the sandbox of
../sandbox/sandbox.py.

Usage: host.py -C <dir> <task>                   run a task
       host.py -C <dir> --profile <name> <task>  run a task with the MCP tools of a profile: <dir> is a scratch
                                                 directory, empty or with the copies of the sources of the profile; the
                                                 result goes to report.md there
       host.py -C <dir> --question <question>    answer a question about the files, which cannot be changed
       host.py -C <dir> --run <command>          run a shell command in the sandbox
       host.py --check                           whether tasks can run: one line, exit 0 when they can
Instead of <task>, <question> or <command>: --task-file <path>, a file of this user readable by nobody else (0600)
that holds it, so that it is not on a command line. The container gets the task, and the instructions of a profile,
as files of the private directory of the run, never as an argument or a variable.
Environment: see trueforge-agent.sh
"""

import json
import os
import re
import sys

sys.dont_write_bytecode = True      # nothing is written into the installation or the checkout
sys.path.append(os.path.join(os.path.dirname(os.path.realpath(__file__)), "..", "sandbox"))
import mcpgate                      # noqa: E402
import sandbox                      # noqa: E402

PROFILE_NAME = re.compile(r"^[A-Za-z0-9._-]{1,128}\Z")

AGENT = sandbox.Agent("trueforge", "TrueForge", "TRUEFORGE", ("/agent-home", "/opt/trueforge", "/data", "/workspace"),
                      questions=True, task_file=True)
INSTRUCTIONS_FILE = "instructions"


def allowed_directory(directory):
    """A directory of this machine the MCP tools of the chat UI may be told about: not one too much to hand over"""
    return sandbox.check_directory(sandbox.Agent("trueforge", "TrueForge", "TRUEFORGE", ()), directory)


def task_gate(root):
    """
    The MCP servers of a task (TRUEFORGE_MCP=true): read-only tools only, on the working directory only. Nothing that
    delegates, so a delegated task cannot delegate again, and nothing that needs an approval, which nobody can give
    """
    if os.environ.get("TRUEFORGE_MCP", "").lower() != "true":
        return None
    try:
        gate = mcpgate.from_environment("TRUEFORGE_MCP", directories=[root], read_only=True)
    except mcpgate.ConfigError as exc:
        raise sandbox.Refusal(str(exc))
    if gate is None:
        raise sandbox.Refusal("TRUEFORGE_MCP is true but names no server: TRUEFORGE_MCP_LLM_URL or TRUEFORGE_MCP_CI_ENV")
    return gate


def profile_path(name):
    """The profile file of 'name' below LOCAL_LLM_PROFILES_DIR. Raises mcpgate.ConfigError"""
    if not PROFILE_NAME.match(name) or name in (".", ".."):
        raise mcpgate.ConfigError("not a profile name: %s" % json.dumps(name)[:140])
    directory = os.environ.get("LOCAL_LLM_PROFILES_DIR", "")
    if not os.path.isabs(directory):
        raise mcpgate.ConfigError("LOCAL_LLM_PROFILES_DIR is not an absolute path")
    return os.path.join(directory, name, "profile.json")


def profile_gate(gate):
    """@return the 'gate' function of sandbox.run_task: the gate of the profile once its upstream offers tools"""

    def started(root):
        names, reason = mcpgate.probe_result(gate, mcpgate.PROFILE)
        if not names:
            raise sandbox.Unavailable("PROFILE UNAVAILABLE: %s" % reason)
        gate.started = True
        return gate

    return started


def task_environment(profile):
    """The variables of a task with a profile: no coding rules, no shell, the limits of the profile"""

    def variables(model, context, limit, umask, question=False):
        result = environment(model, context, limit, umask)
        result.update({"TF_MODE": "task", "TF_ALLOW_SHELL": "false", "TF_MAX_TURNS": str(profile.maxTurns),
                       "TF_PROFILE_TOOLS": "true" if profile.url else "false",
                       "TF_TASK_INSTRUCTIONS_FILE": "%s/%s" % (sandbox.RUN_DIR_IN_CONTAINER, INSTRUCTIONS_FILE),
                       "TF_FINAL_CHARS": str(profile.maxReportBytes)})
        return result

    return variables


def run_profile_task(arguments):
    """-C <dir> --profile <name> <task>, or --task-file <path> for <task>. @return the exit code"""
    try:
        arguments = sandbox.task_arguments(arguments)
    except sandbox.Refusal as exc:
        print("ERROR: %s" % exc)
        return sandbox.EXIT_FAILED
    if len(arguments) != 5 or not arguments[4].strip():
        print("usage: host.py -C <dir> --profile <name> <task>|--task-file <path>")
        return sandbox.EXIT_FAILED
    try:
        profile = mcpgate.read_profile(profile_path(arguments[3]))
    except mcpgate.ConfigError as exc:
        print("PROFILE UNAVAILABLE: %s" % exc, flush=True)
        return sandbox.EXIT_UNAVAILABLE
    # a profile without upstream gives the agent the files of its directory only
    gate = mcpgate.ProfileGate(profile) if profile.url else None
    # the time limit of the container: that of the profile, or the configured one when that is shorter
    configured = os.environ.get(AGENT.variable("TIME_LIMIT"), "")
    limit = profile.timeLimitSeconds
    if configured.isdigit() and int(configured) > 0:
        limit = min(limit, int(configured))
    os.environ[AGENT.variable("TIME_LIMIT")] = str(limit)
    if gate is not None:
        gate.started = False
    code = sandbox.main(AGENT, [arguments[0], arguments[1], arguments[4]], task_environment(profile),
                        gate=profile_gate(gate) if gate is not None else None,
                        files={INSTRUCTIONS_FILE: profile.instructions or ""})
    if gate is not None and gate.started:
        print("MCP CALLS: %s" % json.dumps(gate.accounting(), separators=(",", ":")), flush=True)
    return code


def environment(model, context, limit, umask, question=False):
    variables = {"HOME": "/agent-home", "TF_SOCKET": "/run/llm/llm.sock", "TF_MODEL": model,
            "TF_CONTEXT": str(context or ""), "TF_TIME_LIMIT": str(limit), "TF_WATCH_STDIN": "true",
            "TF_ALLOW_SHELL": "true" if AGENT.shell_allowed() else "false", "TF_UMASK": umask,
            "TF_MAX_TURNS": str(AGENT.number("MAX_TURNS", 50)),
            "TF_MAX_TOKENS": str(AGENT.number("MAX_TOKENS", 0) or "")}
    if question:
        variables.update({"TF_MODE": "question", "TF_ALLOW_SHELL": "false",
                          "TF_MAX_TURNS": str(AGENT.number("QUESTION_MAX_TURNS", 30))})
    return variables


if __name__ == "__main__":
    if len(sys.argv) > 3 and sys.argv[1] == "-C" and sys.argv[3] == "--profile":
        sys.exit(run_profile_task(sys.argv[1:]))
    sys.exit(sandbox.main(AGENT, sys.argv[1:], environment, gate=task_gate))
