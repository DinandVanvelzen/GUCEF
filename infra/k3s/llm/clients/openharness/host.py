"""
The part of openharness-agent.sh outside the sandbox: it runs one task with OpenHarness in a container, with the
sandbox of ../sandbox/sandbox.py.

Usage: host.py -C <dir> <task>     run a task
       host.py --check             whether tasks can run: one line, exit 0 when they can
Environment: see openharness-agent.sh
"""

import os
import sys

sys.dont_write_bytecode = True      # nothing is written into the installation or the checkout
sys.path.append(os.path.join(os.path.dirname(os.path.realpath(__file__)), "..", "sandbox"))
import sandbox                      # noqa: E402

AGENT = sandbox.Agent("openharness", "OpenHarness", "OPENHARNESS", ("/agent-home", "/opt/openharness"),
                      (os.path.join(".openharness", "plugins"), os.path.join(".openharness", "autopilot"), ".openharness"))


def environment(model, context, limit, umask):
    return {"HOME": "/agent-home", "OH_SOCKET": "/run/llm/llm.sock", "OH_MODEL": model,
            "OH_CONTEXT": str(context or ""), "OH_TIME_LIMIT": str(limit), "OH_WATCH_STDIN": "true",
            "OH_ALLOW_SHELL": "true" if AGENT.shell_allowed() else "false", "OH_UMASK": umask,
            "OH_MAX_TURNS": str(AGENT.number("MAX_TURNS", 50)),
            "OH_MAX_TOKENS": os.environ.get("OPENHARNESS_MAX_TOKENS", "")}


if __name__ == "__main__":
    sys.exit(sandbox.main(AGENT, sys.argv[1:], environment))
