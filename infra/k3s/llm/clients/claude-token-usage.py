#!/usr/bin/env python3
"""Totals of where Claude Code tokens go, from the transcripts of this machine. Python 3.8+, nothing to install.

    python claude-token-usage.py [--days 60 | --since YYYY-MM-DD] [--out claude-usage-<machine>.json] [FOLDER...]
    python claude-token-usage.py --compare BEFORE.json AFTER.json

The result holds numbers and tool and program names only: no conversation text, file names, paths or project names
(projects are numbered); unknown MCP server names are folded into "mcp (other)". Default folder: ~/.claude/projects

--since YYYY-MM-DD selects files modified since that date instead of the --days window (the two are alternatives).
The "turn activity" section classifies every Claude turn by its first tool call (explore, build, edit, delegate,
subagent, prose, other) with turns, held tokens and cost units; "local model turns" counts turns of non-Claude
models; "delegation" lists calls and result chars of each mcp__local-llm__* tool.
--compare reads two result files (no transcripts) and prints per-turn cost units, turns per session, explore and
build turn shares, subagent cost share and delegation calls for both files with the change in percent.
"""
import argparse, collections, json, os, platform, re, sys, time

KEYS = ("input_tokens", "cache_creation_input_tokens", "cache_read_input_tokens", "output_tokens")
PROGRAMS = set("git cmake ctest ninja make msbuild dotnet python python3 pip node npm npx cargo go grep rg find ls cat sed awk "
               "head tail docker kubectl helm curl gh ssh powershell pwsh cmd tasklist where dir type echo cd mkdir rm cp mv".split())
EXPLORE_TOOLS = ("Read", "Grep", "Glob")
EXPLORE_PROGRAMS = set("grep rg find ls cat sed head tail awk git".split())
EDIT_TOOLS = ("Edit", "Write", "MultiEdit")
SUBAGENT_TOOLS = ("Agent", "Task", "SendMessage", "TaskStop")
BUILD_COMMAND = re.compile(r"cmake|ninja|\bmake\b|ctest|msbuild|_TestApp|ProjectGenerator")
LOCAL_LLM = "mcp__local-llm__"


def size(value):
    if isinstance(value, str):
        return len(value)
    if isinstance(value, list):
        return sum(size(v.get("text", "") if isinstance(v, dict) else v) for v in value)
    return len(json.dumps(value)) if value is not None else 0


def program(command):
    for part in re.split(r"&&|\|\||;|\n", command or ""):
        words = [w for w in part.strip().split() if "=" not in w]
        if words and words[0] not in ("cd", "set", "export"):
            name = re.split(r"[\\/]", words[0])[-1].lower()
            if name.endswith(".exe"):
                name = name[:-4]
            return name if name in PROGRAMS else "other"
    return "other"


def cost_units(found):
    creation = found.get("cache_creation")
    if isinstance(creation, dict):
        written = (creation.get("ephemeral_1h_input_tokens") or 0) * 2 + (creation.get("ephemeral_5m_input_tokens") or 0) * 1.25
    else:
        written = (found.get("cache_creation_input_tokens") or 0) * 1.25
    return ((found.get("input_tokens") or 0) + written
            + (found.get("cache_read_input_tokens") or 0) * 0.1 + (found.get("output_tokens") or 0) * 5)


def turn_class(blocks):
    if not blocks:
        return "prose"
    tool = blocks[0].get("name", "?")
    if tool in ("Bash", "PowerShell"):
        command = (blocks[0].get("input") or {}).get("command") or ""
        if BUILD_COMMAND.search(command):
            return "build"
        return "explore" if program(command) in EXPLORE_PROGRAMS else "other"
    if tool in EXPLORE_TOOLS:
        return "explore"
    if tool in EDIT_TOOLS:
        return "edit"
    if tool.startswith(LOCAL_LLM):
        return "delegate"
    if tool in SUBAGENT_TOOLS:
        return "subagent"
    return "other"


def compare(before, after):
    tables = []
    for path in (before, after):
        with open(path, encoding="utf-8") as source:
            tables.append(json.load(source))

    def metrics(data):
        sessions = data.get("sessions") or 0
        activity = data.get("turn activity") or {}
        turns = sum(counts.get("turns", 0) for counts in activity.values())            # Claude turns only
        cost = sum(counts.get("cost units", 0) for counts in activity.values())
        subagent = sum(counts.get("subagent cost units", 0) for counts in activity.values())
        calls = sum(counts.get("calls", 0) for counts in (data.get("delegation") or {}).values())

        def share(name):
            return (activity.get(name, {}).get("turns", 0) / turns) if turns else 0.0

        percent = lambda value: "%.1f%%" % (100 * value)
        return [("cost units per turn", (cost / turns if turns else 0.0), lambda v: "%.0f" % v),
                ("Claude turns per session", (turns / sessions if sessions else 0.0), lambda v: "%.2f" % v),
                ("explore turn share", share("explore"), percent),
                ("build turn share", share("build"), percent),
                ("subagent cost share", (subagent / cost if cost else 0.0), percent),
                ("delegation calls", calls, lambda v: "%d" % v)]

    left, right = metrics(tables[0]), metrics(tables[1])
    print("%-26s %16s %16s %10s" % ("metric", os.path.basename(before)[:16], os.path.basename(after)[:16], "change"))
    for (name, first, fmt), (_, second, _) in zip(left, right):
        change = "n/a" if not first else "%+.1f%%" % (100 * (second - first) / first)
        print("%-26s %16s %16s %10s" % (name, fmt(first), fmt(second), change))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("folders", nargs="*", default=[os.path.join(os.path.expanduser("~"), ".claude", "projects")])
    when = parser.add_mutually_exclusive_group()
    when.add_argument("--days", type=int, default=60, help="count files modified in the last DAYS days (default)")
    when.add_argument("--since", metavar="YYYY-MM-DD", help="count files modified since this date, instead of --days")
    parser.add_argument("--compare", nargs=2, metavar=("BEFORE.json", "AFTER.json"),
                        help="print a comparison table of two result files; reads no transcripts")
    parser.add_argument("--out", default="claude-usage-%s.json" % re.sub(r"[^A-Za-z0-9]", "-", platform.node() or "machine"))
    args = parser.parse_args()
    if args.compare:
        compare(*args.compare)
        return
    if args.since:
        try:
            cutoff = time.mktime(time.strptime(args.since, "%Y-%m-%d"))
        except ValueError:
            parser.error("--since must be a date like YYYY-MM-DD")
    else:
        cutoff = time.time() - args.days * 86400
    usage = collections.defaultdict(lambda: collections.Counter())      # (main|subagent, model)
    tools = collections.defaultdict(lambda: collections.Counter())
    programs = collections.defaultdict(lambda: collections.Counter())
    context = collections.Counter()
    activity = collections.defaultdict(collections.Counter)             # turn class
    projects, sessions, text = {}, [], collections.Counter()
    for folder in args.folders:
        for directory, subdirectories, files in os.walk(folder):        # sorted so project numbers are stable
            subdirectories.sort()
            for name in sorted(files):
                path = os.path.join(directory, name)
                if not name.endswith(".jsonl") or os.path.getmtime(path) < cutoff:
                    continue
                top = os.path.relpath(path, folder).split(os.sep)[0]
                project = projects.setdefault(top, "project%d" % (len(projects) + 1))
                seen, calls, session = set(), {}, collections.Counter()
                counted, first_block = {}, {}                           # message.id -> turn data / first tool_use block
                side = "subagent" if ("subagents" in path or name.startswith("agent-")) else "main"
                with open(path, encoding="utf-8", errors="replace") as lines:
                    for line in lines:
                        try:
                            entry = json.loads(line)
                        except ValueError:
                            continue
                        message = entry.get("message") if isinstance(entry, dict) else None
                        if not isinstance(message, dict):
                            continue
                        who = "subagent" if entry.get("isSidechain") else side
                        found = message.get("usage")
                        ident = message.get("id") or entry.get("requestId")
                        if found and ident not in seen:
                            seen.add(ident)
                            key = "%s %s" % (who, message.get("model", "?"))
                            usage[key]["turns"] += 1
                            for k in KEYS:
                                usage[key][k] += found.get(k) or 0
                                session[k] += found.get(k) or 0
                            session["turns"] += 1
                            held = sum(found.get(k) or 0 for k in KEYS[:3])
                            bucket = "<50k" if held < 50000 else "50-100k" if held < 100000 else "100-200k" if held < 200000 else "200k+"
                            context[bucket + " turns"] += 1
                            context[bucket + " tokens"] += held
                            counted[ident] = (who, held, cost_units(found), str(message.get("model", "?")))
                        content = message.get("content")
                        if isinstance(content, str):
                            text["user and system text chars"] += len(content)
                            continue
                        for block in content or []:
                            if not isinstance(block, dict):
                                continue
                            kind = block.get("type")
                            if kind == "tool_use":
                                tool = block.get("name", "?")
                                prog = program(block.get("input", {}).get("command")) if tool in ("Bash", "PowerShell") else None
                                calls[block.get("id")] = (tool, prog)
                                tools[tool]["calls"] += 1
                                tools[tool]["input_chars"] += size(block.get("input"))
                                if prog:
                                    programs[prog]["calls"] += 1
                                first_block.setdefault(ident, [block])
                            elif kind == "tool_result":
                                tool, prog = calls.get(block.get("tool_use_id"), ("unknown", None))
                                length = size(block.get("content"))
                                tools[tool]["result_chars"] += length
                                tools[tool]["results over 10k chars"] += length > 10000
                                if block.get("is_error"):
                                    tools[tool]["errors"] += 1
                                if prog:
                                    programs[prog]["result_chars"] += length
                            elif kind == "text":
                                text[("assistant" if message.get("role") == "assistant" else "user") + " text chars"] += len(block.get("text", ""))
                # several lines share one message.id: usage counted once above, tool_use blocks collected across all of them
                for ident, (who, held, units, model) in counted.items():
                    if not model.startswith("claude"):
                        continue
                    counts = activity[turn_class(first_block.get(ident, []))]
                    counts["turns"] += 1
                    counts["held tokens"] += held
                    counts["cost units"] += units
                    counts[who + " cost units"] += units
                if session["turns"]:
                    sessions.append(dict(session, project=project, kind=side))
    # server names of connected tools may name private things: keep the tool name only for this repository's servers
    def public(tool):
        if tool.startswith("mcp__") and not tool.startswith(("mcp__local-llm__", "mcp__ci__", "mcp__vs-mcp-server__")):
            return "mcp (other)"
        return tool
    merged = collections.defaultdict(collections.Counter)
    for tool, counts in tools.items():
        merged[public(tool)].update(counts)
    local, local_models = collections.Counter(), collections.defaultdict(collections.Counter)
    for key, counts in usage.items():
        model = key.split(" ", 1)[1] if " " in key else "?"
        if model.startswith("claude"):
            continue
        local["turns"] += counts["turns"]
        for k in KEYS:
            local[k] += counts[k]
        local_models[model].update(counts)
    delegation = {tool: {"calls": counts["calls"], "result chars": counts["result_chars"]}
                  for tool, counts in merged.items() if tool.startswith(LOCAL_LLM)}
    sessions.sort(key=lambda s: (-s.get("cache_read_input_tokens", 0), s["project"], s["kind"],
                                 -s.get("turns", 0), -s.get("input_tokens", 0), -s.get("output_tokens", 0)))
    result = {"system": platform.system(), "projects": len(projects), "sessions": len(sessions),
              "usage": usage, "turn activity": activity,
              "local model turns": dict(local, models=local_models),
              "delegation": delegation,
              "context held per turn": context, "tools": merged, "shell programs": programs,
              "text": text, "largest sessions": sessions[:15]}
    if args.since:
        result["since"] = args.since
    else:
        result["days"] = args.days
    with open(args.out, "w", encoding="utf-8") as target:
        json.dump(result, target, indent=1, sort_keys=True)
    total = collections.Counter()
    for counts in usage.values():
        total.update(counts)
    claude_turns = sum(counts["turns"] for counts in activity.values())
    print("%d sessions, %d claude turns, %d local model turns; input %d, cache write %d, cache read %d, output %d tokens"
          % ((len(sessions), claude_turns, local["turns"]) + tuple(total[k] for k in KEYS)))
    print("written: " + os.path.abspath(args.out))


if __name__ == "__main__":
    main()
