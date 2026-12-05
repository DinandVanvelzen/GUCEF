"""
The part of trueforge-agent.sh outside the sandbox: it runs one task with TrueForge in a container, with the sandbox of
../sandbox/sandbox.py.

Usage: host.py -C <dir> <task>                   run a task
       host.py -C <dir> --question <question>    answer a question about the files, which cannot be changed
       host.py -C <dir> --run <command>          run a shell command in the sandbox
       host.py --check                           whether tasks can run: one line, exit 0 when they can
Environment: see trueforge-agent.sh
"""

import os
import sys

sys.dont_write_bytecode = True      # nothing is written into the installation or the checkout
sys.path.append(os.path.join(os.path.dirname(os.path.realpath(__file__)), "..", "sandbox"))
import mcpgate                      # noqa: E402
import sandbox                      # noqa: E402

AGENT = sandbox.Agent("trueforge", "TrueForge", "TRUEFORGE", ("/agent-home", "/opt/trueforge", "/data", "/workspace"),
                      questions=True)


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
    sys.exit(sandbox.main(AGENT, sys.argv[1:], environment, gate=task_gate))
