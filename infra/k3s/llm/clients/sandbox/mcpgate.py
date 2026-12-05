"""
The way from a sandbox container of TrueForge to the MCP servers of this machine: gucefMcpLocalLlm ("llm") and
gucefMcpCi ("ci"), both over streamable HTTP on the loopback interface. The container has no network; the script outside
serves this gate on a unix socket. The gate

  - adds the bearer token of the server, which never enters the container,
  - forwards MCP only, to the one configured URL of each server: initialize, ping, tools/list, tools/call and the
    notifications that go with them,
  - decides what is offered: tools/list shows and tools/call accepts the exposed tools only, with the arguments the
    gate knows and the values it insists on for some of them. A tool it does not know is not offered,
  - restricts paths: the tools work on this machine, not in the container. Every directory or file an argument names has
    to be below one of the allowed directories after links are followed, without a hidden file or directory below it.

Tools are of two kinds. "read" tools are offered whenever their server is configured. "change" tools (they change
files, run commands, affect the CI, the cluster or the model server) are offered only when the operator names them, and
are marked destructive, so that TrueForge asks for approval before each call. That approval is a setting of TrueForge,
which whoever controls TrueForge can change or give; what this gate does not offer cannot be called through it.

Environment, with a prefix P (TRUEFORGE_UI_MCP for the chat UI, TRUEFORGE_MCP for a delegated task):
  P_LLM_URL, P_CI_URL                 http://127.0.0.1:PORT/mcp of the server; unset: not offered
  P_LLM_TOKEN_FILES, P_CI_TOKEN_FILES files with its bearer token, separated by ':', the first that can be read
  P_CI_ENV                            instead of P_CI_URL and P_CI_TOKEN_FILES: a file with the lines CI_MCP_HTTP_URL=
                                      and CI_MCP_HTTP_TOKEN_FILE= (ci/mcp/install.sh), read again at every use
  P_ENABLE                            change tools to offer, separated by spaces or commas (not for delegated tasks)
  P_DIRS                              allowed directories of this machine, separated by ':' (not for delegated tasks,
                                      which are allowed their working directory only)

A profile (Gate.from_profile) is the other kind of gate: the MCP tools of one application for an agent task, read from
<profiles>/<name>/profile.json:

  { "format": "GUCEF.McpAgentProfile", "version": 1, "name": "<name>",
    "upstream": { "url": "https://HOST:PORT/mcp", "caFile": "/absolute/ca.crt", "tokenFile": "upstream-token" },
    "tools": { "<tool>": { "maxCalls": 10 }, ... },
    "maxCalls": 60, "maxArgumentBytes": 8192, "maxResultBytes": 262144, "maxReportBytes": 65536,
    "timeLimitSeconds": 1800, "maxTurns": 60, "agent": "", "model": "", "instructions": "" }

"upstream" and "tools" go together and may be left out when the profile names "sources": [ "<source>", ... ], at most
8 names of copies of repositories ([a-z0-9][a-z0-9._-]*) that gucefMcpLocalLlm puts in the scratch directory of the
task from its own configuration (--sources-file); a profile names a source, never a path. A profile without upstream
gives the agent its files only, and maxCalls may be left out.

Its one server is named "profile"; llm and ci are not offered with it. The upstream is reached over HTTPS that trusts
caFile only, with the bearer token of tokenFile (a file in the profile directory, read at every use). tools/list shows
the tools of the upstream that "tools" names, as the upstream describes them; tools/call takes those only, with argument
names of the input schema of the tool (others are dropped) and values as given, at most maxCalls times per tool and in
total. Results larger than maxResultBytes are replaced by an error result. The tool list of the upstream is asked once,
at the probe before the agent starts, and kept for the run: tools/list and the list of servers answer from it. The requests
no call limit counts (initialize, ping, tools/list, the list of servers) are refused past MAX_UNCOUNTED_REQUESTS per run.
The profile is the approval of the operator:
its tools need no approval in the agent. Log lines name tools and sizes, never argument values.

Usage: mcpgate.py --serve SOCKET [PREFIX]    serve the gate on a unix socket until stopped (for the tests)
       mcpgate.py --check-profile FILE       "valid" or "invalid: <reason>"; exit 0 when valid
"""

import http.client
import json
import os
import re
import socketserver
import ssl
import sys
import threading
from http.server import BaseHTTPRequestHandler
from urllib.parse import urlsplit

READ = "read"
CHANGE = "change"

SERVERS = ("llm", "ci")
MAX_REQUEST_BYTES = 4 * 1024 * 1024
MAX_FILTERED_BYTES = 8 * 1024 * 1024
MAX_ASK_PATHS = 50
CALL_TIMEOUT = 24 * 3600
PROBE_TIMEOUT = 20
PROTOCOL_VERSION = "2025-11-25"
LOOPBACK_HOSTS = ("127.0.0.1", "localhost", "::1")
TOKEN = re.compile(r"^[A-Za-z0-9._~+/=-]{8,4096}\Z")
HEADER_VALUE = re.compile(r"^[\x21-\x7e]{1,512}\Z")
LINE_RANGE = re.compile(r"^(.{2,}?)(:[0-9]+-[0-9]*)$", re.DOTALL)
NOTIFICATIONS = ("notifications/initialized", "notifications/cancelled", "notifications/progress")
SANDBOXED_AGENTS = ("trueforge", "openharness")

PROFILE = "profile"
PROFILE_FORMAT = "GUCEF.McpAgentProfile"
PROFILE_VERSION = 1
PROFILE_FILE_BYTES = 256 * 1024
PROFILE_NAME = re.compile(r"^[A-Za-z0-9._-]{1,128}\Z")
TOOL_NAME = re.compile(r"^[A-Za-z0-9_.-]{1,128}\Z")
MAX_CALLS = 1000
MAX_INSTRUCTIONS_CHARS = 16384
# key: (minimum, maximum, default); None as default: required
PROFILE_NUMBERS = {
    "maxCalls": (1, MAX_CALLS, None),
    "maxArgumentBytes": (2, 1024 * 1024, 8192),
    "maxResultBytes": (64, 4 * 1024 * 1024, 262144),
    "maxReportBytes": (64, 1024 * 1024, 65536),
    "timeLimitSeconds": (1, 24 * 3600, 1800),
    "maxTurns": (1, 1024, 60),
}
PROFILE_TEXTS = {"agent": 64, "model": 256, "instructions": MAX_INSTRUCTIONS_CHARS}
# the sources of a profile: names of copies of repositories that the server running the task resolves from its own
# configuration (gucefMcpLocalLlm --sources-file); a profile names them, it never gives a path
SOURCE_NAME = re.compile(r"^[a-z0-9][a-z0-9._-]{0,63}\Z")
MAX_SOURCES = 8
TOO_LARGE = object()
# requests of a profile run that no call limit counts (initialize, ping, tools/list, the list of servers): at most this
# many per run, so an agent in a loop cannot keep the upstream busy with them
MAX_UNCOUNTED_REQUESTS = 200
UNCOUNTED_METHODS = ("initialize", "ping", "tools/list")


class Rule:
    """
    One tool: its kind, the arguments it may be given and the values the gate decides itself. Argument types: str, bool,
    int, list (of strings), dir (a directory), files (a list of files, path or path:START-END), false (only false),
    agent (a sandboxed coding agent)
    """

    def __init__(self, kind, arguments, needs_dirs=False, forced=None):
        self.kind = kind
        self.arguments = arguments
        self.needs_dirs = needs_dirs        # useless without an allowed directory: not offered then
        self.forced = dict(forced or {})    # arguments of type false the gate always sends, left out or not


RULES = {
    "llm": {
        "local_llm_status": Rule(READ, {}),
        "list_local_models": Rule(READ, {}),
        # an agent through the gate does not start another one: every question here goes direct
        "ask_local_llm": Rule(READ, {"question": "str", "paths": "files", "base_dir": "dir", "deep": "bool",
                                     "model": "str", "agentic": "false"},
                              needs_dirs=True, forced={"agentic": False}),
        "delegate_to_local_llm": Rule(CHANGE, {"repo_dir": "dir", "task": "str", "verify": "list", "scope": "list",
                                               "max_attempts": "int", "model": "str", "agent": "agent"},
                                      needs_dirs=True),
        "delegate_batch": Rule(CHANGE, {"repo_dir": "dir", "tasks": "list", "scope": "list", "max_parallel": "int",
                                        "model": "str", "agent": "agent"}, needs_dirs=True),
        "run_and_digest": Rule(CHANGE, {"command": "str", "working_dir": "dir", "timeout_seconds": "int"},
                               needs_dirs=True),
        # force and a download of hundreds of GB are not for a chat without a login
        "switch_local_model": Rule(CHANGE, {"instance": "str", "profile": "str", "force": "false",
                                            "allow_download": "false"}),
    },
    "ci": {
        "ci_resolve_repo": Rule(READ, {"repo_dir": "dir", "remotes": "list"}),
        "ci_describe": Rule(READ, {"ci_id": "str", "repo_dir": "dir"}),
        "ci_status": Rule(READ, {"run_id": "str", "ci_id": "str", "wait_seconds": "int"}),
        "ci_report": Rule(READ, {"run_id": "str"}),
        "ci_job_details": Rule(READ, {"run_id": "str", "job_id": "str", "product": "str", "part": "str",
                                      "limit": "int", "offset": "int"}),
        "ci_images": Rule(READ, {"run_id": "str"}),
        "ci_artifacts": Rule(READ, {"run_id": "str", "name": "str"}),
        # writes files on this machine: only into an allowed directory, never into the default one of the server
        "ci_fetch": Rule(CHANGE, {"run_id": "str", "names": "list", "with_dependencies": "bool", "dest_dir": "dir"},
                         needs_dirs=True),
        "ci_release_status": Rule(READ, {"ci_id": "str", "target": "str"}),
        "ci_submit": Rule(CHANGE, {"ci_id": "str", "repo_dir": "dir", "toolchains": "list", "cpp_standards": "list",
                                   "products": "list", "mode": "str", "include_uncommitted": "bool",
                                   "dry_run": "bool", "images": "list", "packages": "list",
                                   "publish_failed_tests": "bool", "commit": "str"}),
        "ci_cancel": Rule(CHANGE, {"run_id": "str"}),
        "ci_cleanup": Rule(CHANGE, {"ci_id": "str", "older_than_days": "int"}),
        "ci_deploy": Rule(CHANGE, {"ci_id": "str", "image": "str", "target": "str", "run_id": "str", "commit": "str",
                                   "confirm": "bool"}),
        "ci_rollback": Rule(CHANGE, {"ci_id": "str", "target": "str", "image": "str", "confirm": "bool"}),
    },
}


class ConfigError(Exception):
    pass


class Rejected(Exception):
    """A request the gate refuses; the message is for the model"""


class CallLimit(Rejected):
    """A call past a call limit of a profile"""

    def __init__(self):
        Rejected.__init__(self, "call limit")


def is_inside(path, parent):
    return path == parent or path.startswith(parent.rstrip("/") + "/")


# ---------------------------------------------------------------------------
# The configuration
# ---------------------------------------------------------------------------

class Upstream:

    def __init__(self, name, url, token_files, env_file):
        self.name = name
        self.url_ = url
        self.token_files_ = token_files
        self.env_file = env_file

    def problem(self):
        return "the MCP server %s is not set up on the host" % self.name

    def target(self):
        """
        @return (host, port, path, token, TLS context or None), None while the server is not set up or its token cannot
        be read
        """
        url = self.url_
        token_files = self.token_files_
        if self.env_file:
            values = read_settings(self.env_file)
            url = url or values.get("CI_MCP_HTTP_URL", "")
            if values.get("CI_MCP_HTTP_TOKEN_FILE"):
                token_files = token_files or [values["CI_MCP_HTTP_TOKEN_FILE"]]
        if not url:
            return None
        try:
            host, port, path = split_url(url)
        except ConfigError:
            return None
        for file in token_files:
            try:
                with open(file, "r", encoding="ascii") as stream:
                    token = stream.read(8192).strip()
            except (OSError, UnicodeError):
                continue
            if TOKEN.match(token):
                return host, port, path, token, None
        return None


class ProfileUpstream:
    """The application of a profile, over HTTPS that trusts the CA of the profile only"""

    def __init__(self, url, ca_file, token_file):
        self.name = PROFILE
        self.host, self.port, self.path = split_profile_url(url)
        self.ca_file = ca_file
        self.token_file = token_file
        self.problem_ = ""

    def problem(self):
        return self.problem_ or "the upstream of the profile is not set up"

    def context(self):
        context = ssl.create_default_context(ssl.Purpose.SERVER_AUTH, cafile=self.ca_file)
        context.minimum_version = ssl.TLSVersion.TLSv1_2
        context.check_hostname = True
        context.verify_mode = ssl.CERT_REQUIRED
        return context

    def target(self):
        """Token and CA are read at every use: a rotation takes effect without a restart"""
        try:
            with open(self.token_file, "r", encoding="ascii") as stream:
                token = stream.read(8192).strip()
        except (OSError, UnicodeError):
            self.problem_ = "the upstream token file of the profile cannot be read"
            return None
        if not TOKEN.match(token):
            self.problem_ = "the upstream token file of the profile does not hold a token"
            return None
        try:
            context = self.context()
        except (OSError, ssl.SSLError, ValueError):
            self.problem_ = "the CA file of the profile cannot be read: %s" % self.ca_file
            return None
        self.problem_ = ""
        return self.host, self.port, self.path, token, context


def split_url(url):
    """The token travels over plain HTTP: to this machine only"""
    try:
        parts = urlsplit(url)
        port = parts.port
    except ValueError:
        raise ConfigError("not a URL: %s" % url)
    if parts.scheme != "http" or parts.hostname not in LOOPBACK_HOSTS or not port or parts.username or parts.query:
        raise ConfigError("the URL of an MCP server of the gate is http://127.0.0.1:PORT/mcp, not %s" % url)
    return parts.hostname, port, parts.path or "/mcp"


def split_profile_url(url):
    """The upstream of a profile: HTTPS only, whatever the host"""
    try:
        parts = urlsplit(url)
        port = parts.port or 443
    except ValueError:
        raise ConfigError("upstream.url is not a URL")
    if parts.scheme != "https" or not parts.hostname or parts.username or parts.password or parts.query or \
            parts.fragment or has_special(url, " "):
        raise ConfigError("upstream.url is https://HOST:PORT/PATH without user, query or fragment")
    return parts.hostname, port, parts.path or "/"


def read_settings(path):
    """The NAME="value" lines of a file, which is not run as a script"""
    values = {}
    try:
        with open(path, "r", encoding="utf-8", errors="replace") as stream:
            for line in stream.read(65536).splitlines():
                name, separator, value = line.strip().partition("=")
                if separator and re.match(r"^[A-Z0-9_]+$", name):
                    values[name] = value.strip().strip('"').strip("'")
    except OSError:
        pass
    return values


def split_list(value, separators):
    return [item for item in re.split(separators, value or "") if item]


class Gate:

    def __init__(self, upstreams, enabled=(), directories=(), read_only=False, notes=()):
        """
        @param enabled      names of change tools to offer
        @param directories  allowed directories, real paths
        @param read_only    no change tool whatever 'enabled' says
        """
        self.upstreams = {upstream.name: upstream for upstream in upstreams}
        self.directories = list(directories)
        self.notes = list(notes)
        known = {name: rule for rules in RULES.values() for name, rule in rules.items()}
        unknown = sorted(set(enabled) - set(known))
        if unknown:
            raise ConfigError("unknown MCP tool(s) to enable: %s. Known tools that change something: %s" %
                              (" ".join(unknown), " ".join(sorted(n for n, r in known.items() if r.kind == CHANGE))))
        self.enabled = set()
        for name in sorted(set(enabled)):
            if known[name].kind == READ:
                continue
            if read_only:
                self.notes.append("%s is not offered: only read-only tools are here" % name)
            elif known[name].needs_dirs and not self.directories:
                self.notes.append("%s is not offered: no directory is allowed" % name)
            else:
                self.enabled.add(name)

    profile = None

    @staticmethod
    def from_profile(path):
        """
        @return the gate of the profile file 'path', None for a profile without upstream. Raises ConfigError with the
        reason it is not valid
        """
        profile = read_profile(path)
        return ProfileGate(profile) if profile.url else None

    def server_names(self):
        return [server for server in SERVERS if server in self.upstreams]

    def admit(self, server, name, arguments):
        """@return (arguments to forward, detail for the log line). Raises Rejected"""
        rule = self.offered(server).get(name) if isinstance(name, str) else None
        if rule is None:
            raise Rejected("the tool %s is not offered to TrueForge on this machine" % json.dumps(name))
        return self.check_arguments(name, rule, arguments), ""

    def reserve(self, server, name):
        """Counts a call that is passed on. Raises CallLimit"""

    def record_refusal(self, limit):
        pass

    def admit_uncounted(self, method):
        """Counts a request that no call limit counts (initialize, ping, tools/list, the list of servers). Raises
        Rejected when there were too many"""

    def remember_tools(self, server, tools):
        """Keeps the tools 'server' offered through the gate (as present() gave them) after a successful probe"""

    def remembered_tools(self, server):
        """@return the tools remember_tools() kept for 'server', a copy; None to ask the server"""
        return None

    def result_rewrite(self, server):
        """@return what rewrites the result of a tools/call, None to pass it on as it comes"""
        return None

    def offered(self, server):
        """@return {tool name: Rule} of what 'server' may offer through this gate"""
        if server not in self.upstreams:
            return {}
        return {name: rule for name, rule in RULES[server].items()
                if (rule.kind == READ or name in self.enabled) and (self.directories or not rule.needs_dirs)}

    def summary(self):
        if not self.upstreams:
            return "none"
        parts = []
        for server in SERVERS:
            if server in self.upstreams:
                offered = self.offered(server)
                read = sorted(name for name, rule in offered.items() if rule.kind == READ)
                change = sorted(name for name in offered if name in self.enabled)
                parts.append("%s: read-only %s; with approval %s" %
                             (server, " ".join(read) or "none", " ".join(change) or "none"))
        parts.append("allowed directories: %s" % (", ".join(self.directories) or "none"))
        return ". ".join(parts)

    # ---------------------------------------------------------------------------
    # Paths and arguments
    # ---------------------------------------------------------------------------

    def allowed_path(self, name, value):
        """@return the real path of 'value', which has to be below an allowed directory"""
        if not self.directories:
            raise Rejected("%s names a path of the host, and no directory of the host is allowed here" % name)
        if not isinstance(value, str) or not os.path.isabs(value) or has_special(value, "\\$"):
            raise Rejected("%s is an absolute path of the host without \\ or $" % name)
        real = os.path.realpath(value)
        if has_special(real, "\\$*?:"):
            raise Rejected("%s leads to a path with a character that is not accepted here" % name)
        for root in self.directories:
            if is_inside(real, root):
                if any(part.startswith(".") for part in real[len(root):].split("/") if part):
                    raise Rejected("%s: hidden files and directories are not accessible here" % name)
                return real
        raise Rejected("%s is not below an allowed directory of the host: %s" % (name, ", ".join(self.directories)))

    def allowed_directory(self, name, value):
        real = self.allowed_path(name, value)
        if not os.path.isdir(real):
            raise Rejected("%s is not an existing directory of the host" % name)
        # git works on the whole working tree a directory belongs to
        current = real
        while current != os.path.dirname(current):
            if os.path.lexists(os.path.join(current, ".git")):
                if not any(is_inside(current, root) for root in self.directories):
                    raise Rejected("%s belongs to a git working tree that starts above the allowed directories" % name)
                break
            current = os.path.dirname(current)
        return real

    def allowed_files(self, specs, base):
        if not isinstance(specs, list) or not 0 < len(specs) <= MAX_ASK_PATHS:
            raise Rejected("paths is a list of 1 to %d files" % MAX_ASK_PATHS)
        result = []
        for spec in specs:
            if not isinstance(spec, str) or not spec or has_special(spec, "*?"):
                raise Rejected("name each file in paths: wildcards are not accepted here")
            match = LINE_RANGE.match(spec)
            path, lines = (match.group(1), match.group(2)) if match else (spec, "")
            if not os.path.isabs(path):
                if base is None:
                    raise Rejected("a relative path needs base_dir")
                path = os.path.join(base, path)
            real = self.allowed_path("paths", path)
            if os.path.exists(real) and not os.path.isfile(real):
                raise Rejected("%s is not a file" % spec)
            result.append(real + lines)
        return result

    def check_arguments(self, tool, rule, arguments):
        """@return the arguments to forward. Raises Rejected"""
        if arguments is None:
            arguments = {}
        if not isinstance(arguments, dict):
            raise Rejected("the arguments are an object")
        unknown = sorted(set(arguments) - set(rule.arguments))
        if unknown:
            raise Rejected("%s does not take %s here" % (tool, ", ".join(map(repr, unknown))))
        checked = {}
        for name, value in arguments.items():
            kind = rule.arguments[name]
            if kind == "dir":
                if value == "":
                    continue
                checked[name] = self.allowed_directory(name, value)
            elif kind == "files":
                continue                    # below, once base_dir is known
            elif kind == "str" and isinstance(value, str) and "\0" not in value:
                checked[name] = value
            elif kind == "bool" and isinstance(value, bool):
                checked[name] = value
            elif kind == "int" and isinstance(value, int) and not isinstance(value, bool):
                checked[name] = value
            elif kind == "list" and isinstance(value, list) and \
                    all(isinstance(item, str) and "\0" not in item for item in value):
                checked[name] = value
            elif kind == "false" and value is False:
                checked[name] = value
            elif kind == "agent" and value in SANDBOXED_AGENTS:
                checked[name] = value
            elif kind == "false":
                if name in rule.forced:
                    raise Rejected("%s is always %s here" % (name, json.dumps(rule.forced[name])))
                raise Rejected("%s=true is not accepted here" % name)
            elif kind == "agent":
                raise Rejected("only an agent in a sandbox may be used here: %s" % " or ".join(SANDBOXED_AGENTS))
            else:
                raise Rejected("%s has the wrong type" % name)
        for name, kind in rule.arguments.items():
            if kind == "files" and name in arguments:
                checked[name] = self.allowed_files(arguments[name], checked.pop("base_dir", None))
            if kind == "agent" and name not in checked:
                checked[name] = SANDBOXED_AGENTS[0]     # never the default of the server, which may be unsandboxed
            if kind == "dir" and name in ("repo_dir", "working_dir", "dest_dir") and rule.needs_dirs and name not in checked:
                raise Rejected("%s is needed" % name)
        for name, value in rule.forced.items():      # the gate decides these, never the default of the server
            checked[name] = value
        return checked

    # ---------------------------------------------------------------------------
    # What tools/list and initialize answer
    # ---------------------------------------------------------------------------

    def present(self, server, tools):
        offered = self.offered(server)
        shown = []
        for tool in tools if isinstance(tools, list) else []:
            if not isinstance(tool, dict) or tool.get("name") not in offered:
                continue
            rule = offered[tool["name"]]
            tool = dict(tool)
            change = rule.kind == CHANGE
            annotations = dict(tool.get("annotations") or {})
            annotations.update({"readOnlyHint": not change, "destructiveHint": change})
            tool["annotations"] = annotations
            schema = json.loads(json.dumps(tool.get("inputSchema") or {"type": "object"}))
            properties = schema.get("properties")
            note = ""
            if isinstance(properties, dict):
                for name in list(properties):
                    kind = rule.arguments.get(name)
                    if kind is None or (kind == "dir" and not self.directories) or kind == "false":
                        del properties[name]
                    elif kind == "agent" and isinstance(properties[name], dict):
                        properties[name] = {"type": "string", "enum": list(SANDBOXED_AGENTS),
                                            "description": "The coding agent, in a sandbox; default trueforge"}
            if any(kind in ("dir", "files") for kind in rule.arguments.values()):
                if self.directories:
                    note = (" Paths are paths of the host machine, not of your workspace; accepted only below: %s. No "
                            "wildcards, no hidden files." % ", ".join(self.directories))
                else:
                    note = " No directory of the host is accessible here."
            tool["inputSchema"] = schema
            tool["description"] = str(tool.get("description", "")) + note
            shown.append(tool)
        return shown


def has_special(text, characters):
    return any(ord(c) < 32 or ord(c) == 127 or c in characters for c in text)


# ---------------------------------------------------------------------------
# Profiles
# ---------------------------------------------------------------------------

class Profile:

    def __init__(self, directory, values):
        self.directory = directory
        self.name = values["name"]
        upstream = values.get("upstream")
        self.url = upstream["url"] if upstream else None
        self.ca_file = upstream["caFile"] if upstream else None
        self.token_file = upstream["tokenFile"] if upstream else None
        self.tools = {name: entry["maxCalls"] for name, entry in values.get("tools", {}).items()}
        self.sources = list(values.get("sources", []))
        for key in PROFILE_NUMBERS:
            setattr(self, key, values[key])
        for key in PROFILE_TEXTS:
            setattr(self, key, values[key])


def profile_error(path, reason):
    return ConfigError("profile %s is not valid: %s" % (path, reason))


def check_keys(where, values, allowed, required):
    if not isinstance(values, dict):
        raise ValueError("%s is not an object" % where)
    unknown = sorted(set(values) - set(allowed))
    if unknown:
        raise ValueError("unknown key(s) in %s: %s" % (where, ", ".join(json.dumps(key)[:64] for key in unknown[:5])))
    missing = sorted(set(required) - set(values))
    if missing:
        raise ValueError("%s lacks %s" % (where, ", ".join(missing)))


def whole_number(where, value, minimum, maximum):
    if not isinstance(value, int) or isinstance(value, bool) or not minimum <= value <= maximum:
        raise ValueError("%s is a whole number from %d to %d" % (where, minimum, maximum))
    return value


def read_profile(path):
    """
    Strict: an unknown key, a tool without maxCalls, a limit out of range, a relative caFile or a token file outside the
    directory of the profile make the whole profile invalid. @return a Profile. Raises ConfigError with the reason
    """
    path = os.path.abspath(path)
    directory = os.path.dirname(path)
    try:
        with open(path, "rb") as stream:
            data = stream.read(PROFILE_FILE_BYTES + 1)
    except OSError as exc:
        raise profile_error(path, "cannot be read (%s)" % (exc.strerror or exc))
    if len(data) > PROFILE_FILE_BYTES:
        raise profile_error(path, "larger than %d bytes" % PROFILE_FILE_BYTES)
    try:
        values = parse_json(data)
        top = ["format", "version", "name", "upstream", "tools", "sources"] + list(PROFILE_NUMBERS) + list(PROFILE_TEXTS)
        check_keys("the profile", values, top, ["format", "version", "name"])
        if values["format"] != PROFILE_FORMAT:
            raise ValueError("format is not %s" % PROFILE_FORMAT)
        if values["version"] != PROFILE_VERSION or isinstance(values["version"], bool):
            raise ValueError("version %s is not supported (%d is)" % (json.dumps(values["version"])[:32],
                                                                      PROFILE_VERSION))
        name = values["name"]
        if not isinstance(name, str) or not PROFILE_NAME.match(name) or name in (".", ".."):
            raise ValueError("name is not a profile name ([A-Za-z0-9._-]+)")
        if name != os.path.basename(directory):
            raise ValueError("name %s is not the name of its directory" % name)

        sources = values.get("sources", [])
        if not isinstance(sources, list) or len(sources) > MAX_SOURCES or \
                any(not isinstance(source, str) or not SOURCE_NAME.match(source) for source in sources) or \
                len(set(sources)) != len(sources):
            raise ValueError("sources is a list of at most %d different source names ([a-z0-9][a-z0-9._-]*)" %
                             MAX_SOURCES)
        values["sources"] = sources
        # an upstream with its tools, sources, or both
        has_upstream = "upstream" in values
        if has_upstream != ("tools" in values):
            raise ValueError("upstream and tools go together: both or neither")
        if not has_upstream and not sources:
            raise ValueError("the profile has neither an upstream with tools nor sources")
        missing = [key for key, (_, _, default) in PROFILE_NUMBERS.items() if default is None and key not in values]
        if has_upstream and missing:
            raise ValueError("the profile lacks %s" % ", ".join(missing))

        if has_upstream:
            upstream = values["upstream"]
            check_keys("upstream", upstream, ("url", "caFile", "tokenFile"), ("url", "caFile", "tokenFile"))
            for key in ("url", "caFile", "tokenFile"):
                if not isinstance(upstream[key], str) or not upstream[key] or has_special(upstream[key], ""):
                    raise ValueError("upstream.%s is not a text" % key)
            split_profile_url(upstream["url"])
            if not os.path.isabs(upstream["caFile"]):
                raise ValueError("upstream.caFile is not an absolute path")
            real_directory = os.path.realpath(directory)
            token_file = os.path.realpath(os.path.join(directory, upstream["tokenFile"]))
            if token_file == real_directory or not is_inside(token_file, real_directory):
                raise ValueError("upstream.tokenFile is not a file in the directory of the profile")

            tools = values["tools"]
            if not isinstance(tools, dict) or not tools:
                raise ValueError("tools is an object that names at least one tool")
            for tool, entry in tools.items():
                if not TOOL_NAME.match(tool):
                    raise ValueError("tools: %s is not a tool name" % json.dumps(tool)[:64])
                check_keys("tools.%s" % tool, entry, ("maxCalls",), ("maxCalls",))
                whole_number("tools.%s.maxCalls" % tool, entry["maxCalls"], 1, MAX_CALLS)
            values["upstream"] = dict(upstream, caFile=os.path.normpath(upstream["caFile"]), tokenFile=token_file)

        for key, (minimum, maximum, default) in PROFILE_NUMBERS.items():
            # maxCalls means nothing without an upstream: the smallest value stands in
            values[key] = whole_number(key, values.get(key, minimum if default is None else default), minimum, maximum)
        for key, limit in PROFILE_TEXTS.items():
            text = values.get(key, "")
            if not isinstance(text, str) or len(text) > limit or "\0" in text:
                raise ValueError("%s is a text of at most %d characters" % (key, limit))
            values[key] = text
        if values["agent"] not in ("", "trueforge"):
            raise ValueError("agent is empty or trueforge")
    except ConfigError as exc:
        raise profile_error(path, str(exc))
    except (ValueError, UnicodeError, RecursionError, KeyError, TypeError) as exc:
        raise profile_error(path, str(exc) or "not a JSON object")
    return Profile(directory, values)


class ProfileTool:

    def __init__(self, names):
        self.names = names              # the argument names of its input schema


class ProfileGate(Gate):
    """The gate of a profile: one upstream, an allowlist of its tools, call limits and size limits"""

    def __init__(self, profile):
        Gate.__init__(self, [ProfileUpstream(profile.url, profile.ca_file, profile.token_file)])
        self.profile = profile
        self.lock = threading.Lock()
        self.schemas = {}               # tool name: ProfileTool, of the tools the upstream listed
        self.calls = {}
        self.refused = 0
        self.limit = False
        self.uncounted = 0
        self.tools = None               # the tools the upstream offered through the gate at the first successful probe

    def server_names(self):
        return [PROFILE]

    def offered(self, server):
        if server != PROFILE:
            return {}
        with self.lock:
            return dict(self.schemas)

    def summary(self):
        upstream = self.upstreams[PROFILE]
        tools = " ".join("%s (%d)" % (name, limit) for name, limit in sorted(self.profile.tools.items()))
        return "profile %s at %s:%d: %s; at most %d calls" % (self.profile.name, upstream.host, upstream.port, tools,
                                                              self.profile.maxCalls)

    def present(self, server, tools):
        """The tools of the upstream the profile names, as the upstream describes them"""
        if server != PROFILE:
            return []
        shown = []
        for tool in tools if isinstance(tools, list) else []:
            if not isinstance(tool, dict) or not isinstance(tool.get("name"), str) or \
                    tool["name"] not in self.profile.tools:
                continue
            schema = tool.get("inputSchema")
            properties = schema.get("properties") if isinstance(schema, dict) else None
            names = frozenset(properties) if isinstance(properties, dict) else frozenset()
            with self.lock:
                self.schemas[tool["name"]] = ProfileTool(names)
            shown.append(tool)
        return shown

    def admit(self, server, name, arguments):
        tool = self.offered(server).get(name) if isinstance(name, str) else None
        if tool is None:
            raise Rejected("the tool %s is not offered in this task" % json.dumps(name)[:100])
        if arguments is None:
            arguments = {}
        if not isinstance(arguments, dict):
            raise Rejected("the arguments are one JSON object")
        size = len(json.dumps(arguments, ensure_ascii=False).encode("utf-8"))
        if size > self.profile.maxArgumentBytes:
            raise Rejected("the arguments are %d bytes, more than the %d accepted here" %
                           (size, self.profile.maxArgumentBytes))
        kept = {key: value for key, value in arguments.items() if key in tool.names}
        dropped = len(arguments) - len(kept)
        detail = " (%d argument bytes%s)" % (size, ", %d unknown argument name(s) dropped" % dropped if dropped else "")
        return kept, detail

    def reserve(self, server, name):
        with self.lock:
            if self.calls.get(name, 0) >= self.profile.tools.get(name, 0) or \
                    sum(self.calls.values()) >= self.profile.maxCalls:
                raise CallLimit()
            self.calls[name] = self.calls.get(name, 0) + 1

    def record_refusal(self, limit):
        with self.lock:
            self.refused += 1
            self.limit = self.limit or limit

    def admit_uncounted(self, method):
        with self.lock:
            if self.uncounted >= MAX_UNCOUNTED_REQUESTS:
                raise Rejected("more than %d requests of %s in this task" % (MAX_UNCOUNTED_REQUESTS,
                                                                            "/".join(UNCOUNTED_METHODS)))
            self.uncounted += 1

    def remember_tools(self, server, tools):
        """The tool list of the upstream does not change during a run: it is asked once and kept"""
        if server != PROFILE or not tools:
            return
        with self.lock:
            if self.tools is None:
                self.tools = json.loads(json.dumps(tools))

    def remembered_tools(self, server):
        if server != PROFILE:
            return None
        with self.lock:
            return None if self.tools is None else json.loads(json.dumps(self.tools))

    def accounting(self):
        """@return {"calls": {tool: n}, "refused": n, "limit": whether a call was refused at a call limit}"""
        with self.lock:
            return {"calls": dict(sorted(self.calls.items())), "refused": self.refused, "limit": self.limit}

    def oversized(self):
        return {"isError": True, "content": [{"type": "text", "text": "Refused: the result is larger than the %d bytes "
                                              "accepted here" % self.profile.maxResultBytes}]}

    def result_rewrite(self, server):
        def check(server_, result):
            if len(json.dumps(result, ensure_ascii=False).encode("utf-8")) > self.profile.maxResultBytes:
                return self.oversized()
            return result
        return check


def from_environment(prefix, environ=None, directories=None, read_only=False, check_directory=None):
    """
    @return the gate the variables of 'prefix' describe, None when they name no server
    @param directories      the allowed directories, instead of P_DIRS
    @param check_directory  refuses directories that are too much to allow
    """
    environ = os.environ if environ is None else environ

    def value(name):
        return environ.get(prefix + "_" + name, "").strip()

    upstreams = []
    for server in SERVERS:
        url = value(server.upper() + "_URL")
        token_files = split_list(value(server.upper() + "_TOKEN_FILES"), ":")
        env_file = value("CI_ENV") if server == "ci" else ""
        if url:
            split_url(url)
            if not token_files and not env_file:
                raise ConfigError("%s_%s_URL needs %s_%s_TOKEN_FILES" % (prefix, server.upper(), prefix, server.upper()))
        if url or env_file:
            upstreams.append(Upstream(server, url, token_files, env_file))
    if not upstreams:
        return None
    allowed = []
    if directories is None:
        for directory in split_list(value("DIRS"), ":"):
            if not os.path.isabs(directory) or not os.path.isdir(directory):
                raise ConfigError("%s_DIRS: not an existing directory: %s" % (prefix, directory))
            real = check_directory(directory) if check_directory else os.path.realpath(directory)
            allowed.append(real)
    else:
        allowed = [os.path.realpath(directory) for directory in directories]
    # whoever may name files must not be able to name the tokens of the gate
    for upstream in upstreams:
        files = list(upstream.token_files_)
        if upstream.env_file:
            files.append(read_settings(upstream.env_file).get("CI_MCP_HTTP_TOKEN_FILE", ""))
        for file in filter(None, files):
            for directory in allowed:
                if is_inside(os.path.realpath(file), directory):
                    raise ConfigError("the allowed directory %s holds a token file of an MCP server" % directory)
    enable = split_list(value("ENABLE"), r"[\s,|]+") if not read_only or prefix == "TRUEFORGE_UI_MCP" else []
    return Gate(upstreams, enable, allowed, read_only)


# ---------------------------------------------------------------------------
# Talking to the servers
# ---------------------------------------------------------------------------

def parse_json(data):
    """Strict: a name that appears twice could be read differently by the server"""
    def unique(pairs):
        result = {}
        for key, value in pairs:
            if key in result:
                raise ValueError("a name appears twice")
            result[key] = value
        return result

    def refuse(_):
        raise ValueError("not a JSON number")

    return json.loads(data.decode("utf-8"), object_pairs_hook=unique, parse_constant=refuse)


def upstream_request(target, body, headers, timeout, method="POST"):
    host, port, path, token, context = target
    if context is None:
        connection = http.client.HTTPConnection(host, port, timeout=timeout)
    else:
        connection = http.client.HTTPSConnection(host, port, timeout=timeout, context=context)
    sent = {"Accept": "application/json, text/event-stream", "Authorization": "Bearer " + token}
    if body is not None:
        sent["Content-Type"] = "application/json"
    sent.update(headers)
    try:
        connection.request(method, path, body=body, headers=sent)
        return connection, connection.getresponse()
    except BaseException:
        connection.close()
        raise


def read_answer(response, identifier, too_large=None):
    """
    The JSON-RPC answer with 'identifier' in a JSON or event stream response. @return it, None when there is none,
    'too_large' when the response is larger than this gate reads
    """
    kind = (response.getheader("Content-Type") or "").split(";")[0].strip().lower()
    if kind != "text/event-stream":
        data = response.read(MAX_FILTERED_BYTES + 1)
        if len(data) > MAX_FILTERED_BYTES:
            return too_large
        try:
            answer = json.loads(data)
        except ValueError:
            return None
        return answer if isinstance(answer, dict) else None
    total = 0
    event = []
    while True:
        line = response.readline(MAX_FILTERED_BYTES)
        total += len(line)
        if total > MAX_FILTERED_BYTES:
            return too_large
        text = line.decode("utf-8", "replace").rstrip("\r\n")
        if text.startswith("data:"):
            event.append(text[5:].lstrip(" "))
        elif not text and event:
            try:
                answer = json.loads("\n".join(event))
            except ValueError:
                answer = None
            if isinstance(answer, dict) and answer.get("id") == identifier and \
                    ("result" in answer or "error" in answer):
                return answer
            event = []
        if not line:
            return None


def probe(gate, server):
    """@return the names of the tools 'server' offers through the gate now; empty when it cannot be reached"""
    return probe_result(gate, server)[0]


def probe_result(gate, server):
    """@return (names of the tools 'server' offers through the gate now, why there are none)"""
    upstream = gate.upstreams.get(server)
    target = upstream.target() if upstream else None
    if target is None:
        return [], upstream.problem() if upstream else "the MCP server %s is not configured" % server
    headers = {}
    status = []

    def call(identifier, method, params):
        message = {"jsonrpc": "2.0", "method": method, "params": params}
        if identifier is not None:
            message["id"] = identifier
        connection, response = upstream_request(target, json.dumps(message).encode(), headers, PROBE_TIMEOUT)
        try:
            if response.status >= 300:
                status.append(response.status)
                return None
            if response.getheader("Mcp-Session-Id"):
                headers["Mcp-Session-Id"] = response.getheader("Mcp-Session-Id")
            return read_answer(response, identifier) if identifier is not None else {}
        finally:
            connection.close()

    try:
        if call(1, "initialize", {"protocolVersion": PROTOCOL_VERSION, "capabilities": {},
                                  "clientInfo": {"name": "mcpgate", "version": "1"}}) is None:
            return [], "the MCP server %s did not accept initialize%s" % (
                server, " (HTTP status %d)" % status[-1] if status else "")
        headers["MCP-Protocol-Version"] = PROTOCOL_VERSION
        call(None, "notifications/initialized", {})
        tools = []
        cursor = None
        for page in range(20):
            answer = call(2 + page, "tools/list", {"cursor": cursor} if cursor else {})
            result = (answer or {}).get("result") or {}
            tools += gate.present(server, result.get("tools"))
            cursor = result.get("nextCursor")
            if not cursor:
                break
        if "Mcp-Session-Id" in headers:
            connection, _ = upstream_request(target, None, headers, PROBE_TIMEOUT, "DELETE")
            connection.close()
        names = [tool["name"] for tool in tools]
        if names:
            gate.remember_tools(server, tools)
        return names, "" if names else "the MCP server %s offers none of the tools of the gate" % server
    except ssl.SSLError as exc:
        return [], "the MCP server %s failed the TLS check: %s" % (server, getattr(exc, "reason", None) or exc)
    except (OSError, ValueError, KeyError, TypeError, http.client.HTTPException) as exc:
        return [], "the MCP server %s cannot be reached: %s" % (server, exc.__class__.__name__)


def describe(gate):
    """
    What the container learns, without any secret: the configured servers, for each the tools it offers now (none while
    it does not answer) and which of them need approval
    """
    servers = []
    for server in gate.server_names():
        tools = gate.remembered_tools(server)
        names = [tool["name"] for tool in tools] if tools is not None else probe(gate, server)
        entry = {"name": server, "tools": names, "approval": [name for name in names if name in gate.enabled]}
        if gate.profile is not None:
            entry["preapproved"] = True     # the profile is the approval of the operator
        servers.append(entry)
    return {"servers": servers}


# ---------------------------------------------------------------------------
# The unix socket the container talks to
# ---------------------------------------------------------------------------

class SocketServer(socketserver.ThreadingMixIn, socketserver.UnixStreamServer):
    daemon_threads = True

    def handle_error(self, request, client_address):
        pass                                        # the container went away in the middle of a response


def socket_server(path, gate, log=None):
    """@param log  called with one line for every tool call that is passed on or refused"""

    class Handler(BaseHTTPRequestHandler):

        def log_message(self, *arguments):
            pass

        def reply(self, status, content=None, headers=()):
            body = b"" if content is None else json.dumps(content).encode()
            self.send_response(status)
            if content is not None:
                self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(body)))
            for name, value in headers:
                self.send_header(name, value)
            self.end_headers()
            self.wfile.write(body)

        def rpc_error(self, identifier, code, message, status=200):
            self.reply(status, {"jsonrpc": "2.0", "id": identifier, "error": {"code": code, "message": message}})

        def server_of_path(self):
            parts = self.path.split("/")
            if len(parts) == 3 and not parts[0] and parts[2] == "mcp" and parts[1] in gate.upstreams:
                return parts[1]
            return None

        def forwarded_headers(self):
            headers = {}
            for name in ("Mcp-Session-Id", "MCP-Protocol-Version", "Last-Event-ID"):
                value = self.headers.get(name)
                if value and HEADER_VALUE.match(value):
                    headers[name] = value
            return headers

        def do_GET(self):
            if self.path == "/servers":
                try:
                    gate.admit_uncounted("servers")
                except Rejected as exc:
                    self.reply(429, {"error": str(exc)})
                    return
                self.reply(200, describe(gate))
            elif self.server_of_path():
                self.reply(405, headers=(("Allow", "POST, DELETE"),))     # no stream from the server to the client
            else:
                self.reply(404)

        def do_DELETE(self):
            server = self.server_of_path()
            target = gate.upstreams[server].target() if server else None
            if target is None or "Mcp-Session-Id" not in self.forwarded_headers():
                self.reply(404)
                return
            try:
                connection, response = upstream_request(target, None, self.forwarded_headers(), PROBE_TIMEOUT, "DELETE")
                connection.close()
                self.reply(response.status)
            except (OSError, http.client.HTTPException):
                self.reply(502)

        def do_POST(self):
            server = self.server_of_path()
            length = self.headers.get("Content-Length", "")
            if server is None:
                self.reply(404)
                return
            if self.headers.get("Transfer-Encoding") or not length.isdigit() or int(length) > MAX_REQUEST_BYTES:
                self.reply(411)
                return
            try:
                message = parse_json(self.rfile.read(int(length)))
                if not isinstance(message, dict) or message.get("jsonrpc") != "2.0":
                    raise ValueError("not one JSON-RPC message")
                method = message.get("method")
                identifier = message.get("id")
                params = message.get("params", {})
                if not isinstance(method, str) or not isinstance(params, dict) or \
                        not (identifier is None or isinstance(identifier, (str, int))):
                    raise ValueError("not a request or notification")
            except (ValueError, UnicodeError, RecursionError):
                self.rpc_error(None, -32600, "the gate passes single, well formed JSON-RPC requests only", 400)
                return

            if "id" not in message:
                if method not in NOTIFICATIONS:
                    self.reply(202)                 # dropped
                    return
                self.forward(server, message, None)
                return
            forwarded = {"jsonrpc": "2.0", "id": identifier, "method": method}
            if method in UNCOUNTED_METHODS:
                try:
                    gate.admit_uncounted(method)
                except Rejected as exc:
                    if log:
                        log("MCP %s: refused %s: %s" % (server, method, exc))
                    self.rpc_error(identifier, -32000, "Refused: %s" % exc)
                    return
            if method == "initialize":
                # no capabilities: the server never asks the container for anything
                forwarded["params"] = dict(params, capabilities={})
                self.forward(server, forwarded, self.initialized)
            elif method == "ping":
                forwarded["params"] = {}
                self.forward(server, forwarded, None)
            elif method == "tools/list":
                tools = gate.remembered_tools(server)
                if tools is not None:
                    # the list of the probe at the start: the upstream is asked once per run
                    self.reply(200, {"jsonrpc": "2.0", "id": identifier, "result": {"tools": tools}})
                    return
                forwarded["params"] = {key: value for key, value in params.items() if key in ("cursor", "_meta")}
                self.forward(server, forwarded, self.listed)
            elif method == "tools/call":
                name = params.get("name")
                try:
                    arguments, detail = gate.admit(server, name, params.get("arguments"))
                    forwarded["params"] = {"name": name, "arguments": arguments}
                    if isinstance(params.get("_meta"), dict):
                        forwarded["params"]["_meta"] = params["_meta"]
                    text = json.dumps(forwarded, ensure_ascii=False).encode("utf-8")
                    gate.reserve(server, name)
                except (Rejected, ValueError, UnicodeError) as exc:
                    gate.record_refusal(isinstance(exc, CallLimit))
                    if log:
                        log("MCP %s: refused %s: %s" % (server, json.dumps(name)[:100], exc))
                    self.reply(200, {"jsonrpc": "2.0", "id": identifier, "result": {
                        "isError": True, "content": [{"type": "text", "text": "Refused: %s" % exc}]}})
                    return
                if log:
                    log("MCP %s: call %s%s" % (server, name, detail))
                self.forward(server, forwarded, gate.result_rewrite(server), text)
            else:
                self.rpc_error(identifier, -32601, "the gate does not pass %s" % method[:100])

        def initialized(self, server, result):
            result["capabilities"] = {"tools": {}}
            return result

        def listed(self, server, result):
            result["tools"] = gate.present(server, result.get("tools"))
            return result

        def forward(self, server, message, rewrite, body=None):
            identifier = message.get("id")
            target = gate.upstreams[server].target()
            if target is None:
                self.rpc_error(identifier, -32000, "the MCP server %s is not set up on the host" % server, 502)
                return
            if body is None:
                body = json.dumps(message).encode()
            headers = self.forwarded_headers()
            if self.headers.get("Mcp-Method"):
                headers["Mcp-Method"] = message["method"]
                name = message.get("params", {}).get("name")
                if isinstance(name, str) and HEADER_VALUE.match(name):
                    headers["Mcp-Name"] = name
            timeout = CALL_TIMEOUT if message["method"] == "tools/call" else PROBE_TIMEOUT
            try:
                connection, response = upstream_request(target, body, headers, timeout)
            except (OSError, http.client.HTTPException):
                self.rpc_error(identifier, -32000, "the MCP server %s of the host does not answer" % server, 502)
                return
            try:
                session = response.getheader("Mcp-Session-Id")
                extra = (("Mcp-Session-Id", session),) if session else ()
                if response.status == 401 or response.status == 403:
                    # never the challenge of the server: the client must not start to sign in
                    self.rpc_error(identifier, -32000, "the MCP server %s refused the gate" % server, 502)
                    return
                if identifier is None or response.status >= 300:
                    self.reply(response.status, headers=extra)
                    return
                if rewrite is not None:
                    answer = read_answer(response, identifier, TOO_LARGE)
                    if answer is TOO_LARGE and message["method"] == "tools/call" and gate.profile is not None:
                        answer = {"jsonrpc": "2.0", "id": identifier, "result": gate.oversized()}
                        self.reply(response.status, answer, extra)
                        return
                    if answer is None or answer is TOO_LARGE:
                        self.rpc_error(identifier, -32000, "the MCP server %s gave no usable answer" % server, 502)
                        return
                    if isinstance(answer.get("result"), dict):
                        answer["result"] = rewrite(server, answer["result"])
                    self.reply(response.status, answer, extra)
                    return
                self.send_response(response.status)
                self.send_header("Content-Type", response.getheader("Content-Type", "application/json"))
                for name, value in extra:
                    self.send_header(name, value)
                self.end_headers()
                while True:
                    data = response.read1(65536)
                    if not data:
                        break
                    self.wfile.write(data)
                    self.wfile.flush()
            except (OSError, ValueError, http.client.HTTPException):
                self.close_connection = True
            finally:
                connection.close()

    server = SocketServer(path, Handler)
    os.chmod(path, 0o600)
    return server


def main(arguments):
    if len(arguments) == 2 and arguments[0] == "--check-profile":
        try:
            read_profile(arguments[1])
        except ConfigError as exc:
            print("invalid: %s" % exc)
            return 1
        print("valid")
        return 0
    if len(arguments) not in (2, 3) or arguments[0] != "--serve":
        print("usage: mcpgate.py --serve SOCKET [PREFIX] | --check-profile FILE")
        return 1
    try:
        gate = from_environment(arguments[2] if len(arguments) > 2 else "TRUEFORGE_UI_MCP")
        if gate is None:
            raise ConfigError("no MCP server is configured")
    except ConfigError as exc:
        print("ERROR: %s" % exc)
        return 1
    server = socket_server(arguments[1], gate, log=lambda line: print(line, flush=True))
    print("MCP gate: %s" % gate.summary(), flush=True)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
