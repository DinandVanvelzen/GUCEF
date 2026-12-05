#!/usr/bin/env python3
# ---------------------------------------------------------------------------
# The data side of the MCP agent profiles that llm/mcp/cluster.sh provisions
# (functions of profiles.sh). It reads files the shell made from kubectl output
# and writes files; it never talks to the cluster and never prints a token.
#
# An application declares a profile with a ConfigMap labelled
# gucef.org/mcp-profile=true, key profile.json: the keys of a profile file
# (clients/sandbox/mcpgate.py) except "upstream", plus "service" (a Service of
# the namespace of the ConfigMap), "port" (a port of that Service) and "path".
# A profile without "tools" has no Service either: it names "sources" only,
# copies of repositories the nodes configure (a files-only profile). It gets
# no server certificate, and its application Secret holds caller-token, ca.crt
# and mcp-urls only.
#
#   plan       validates every such ConfigMap and works out what to do. Per
#              accepted profile a directory OUT/<name> with profile.json (the
#              full profile, upstream filled in), upstream-token and
#              caller-token (those of the Secret of namespace gucef-mcp, new
#              ones only where there are none), san.want, hosts and, when there
#              are, tls.crt, tls.key and san of the Secret. OUT/actions holds
#              the lines "provision NAME" and "remove NAMESPACE SECRET"
#   manifests  once the certificates are in OUT/<name>: the Secrets to apply
#              (OUT/applies, lines "NAMESPACE FILE") and the files they are
#              made from, those that differ from what the cluster holds only.
#              mcp-urls lists only the nodes with the node label of the profile
#              nodes (--node-label "key" or "key=value"), the ones that get the
#              profiles
#
# Exit: 0 done; 1 the input cannot be used
# ---------------------------------------------------------------------------

import argparse
import base64
import ipaddress
import json
import os
import re
import secrets
import subprocess
import sys

PROFILE_LABEL = "gucef.org/mcp-profile"
MANAGED_LABEL = "gucef.org/mcp-profile-managed"
NAME_LABEL = "gucef.org/mcp-profile-name"
SOURCE_ANNOTATION = "gucef.org/mcp-profile-source"
SECRET_PREFIX = "gucef-mcp-profile-"
PROFILE_KEY = "profile.json"
FORMAT = "GUCEF.McpAgentProfile"
VERSION = 1
NAME_PATTERN = re.compile(r"^[a-z0-9]([a-z0-9-]{0,38}[a-z0-9])?\Z")
SERVICE_PATTERN = re.compile(r"^[a-z]([a-z0-9-]{0,61}[a-z0-9])?\Z")
PATH_PATTERN = re.compile(r"^/[A-Za-z0-9._~/%:@+-]{0,199}\Z")
CONFIGMAP_BYTES = 256 * 1024
CHECK_TIMEOUT = 30
MCP_KEYS = ("upstream-token", "caller-token", "tls.crt", "tls.key", "san", PROFILE_KEY)
APP_KEYS = ("upstream-token", "caller-token", "tls.crt", "tls.key", "ca.crt", "allowed-hosts", "mcp-urls")


def log(message):
    print(message.replace("\n", " ").replace("\r", " ")[:400])


def read_json(path):
    with open(path, "rb") as stream:
        return json.loads(stream.read().decode("utf-8") or "{}")


def read_names(path):
    """@return the set of (namespace, name) of the lines of the file"""
    names = set()
    try:
        with open(path, encoding="utf-8") as stream:
            for line in stream:
                parts = line.split()
                if len(parts) == 2:
                    names.add((parts[0], parts[1]))
    except OSError:
        pass
    return names


def write_private(path, data):
    if isinstance(data, str):
        data = data.encode("utf-8")
    descriptor = os.open(path, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
    with os.fdopen(descriptor, "wb") as stream:
        stream.write(data)


def read_private(path):
    try:
        with open(path, "rb") as stream:
            return stream.read()
    except OSError:
        return None


def no_duplicates(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError("the key %s is there twice" % json.dumps(key)[:64])
        result[key] = value
    return result


def managed_secrets(path):
    """@return {(namespace, name): {"labels", "annotations", "data": {key: bytes}}} of the Secrets this mechanism made"""
    result = {}
    for item in read_json(path).get("items", []):
        meta = item.get("metadata", {})
        labels = meta.get("labels") or {}
        if labels.get(MANAGED_LABEL) != "true":
            continue
        data = {}
        for key, value in (item.get("data") or {}).items():
            try:
                data[key] = base64.b64decode(value)
            except ValueError:
                pass
        result[(meta.get("namespace", ""), meta.get("name", ""))] = {
            "labels": labels, "annotations": meta.get("annotations") or {}, "data": data}
    return result


class Candidate:
    def __init__(self, item):
        meta = item.get("metadata", {})
        self.namespace = meta.get("namespace", "")
        self.config_map = meta.get("name", "")
        self.source = "%s/%s" % (self.namespace, self.config_map)
        self.document = None
        self.name = None
        self.problem = None
        text = (item.get("data") or {}).get(PROFILE_KEY)
        if not isinstance(text, str):
            self.problem = "the ConfigMap has no key %s" % PROFILE_KEY
            return
        if len(text.encode("utf-8")) > CONFIGMAP_BYTES:
            self.problem = "%s is larger than %d bytes" % (PROFILE_KEY, CONFIGMAP_BYTES)
            return
        try:
            document = json.loads(text, object_pairs_hook=no_duplicates)
        except (ValueError, RecursionError) as exc:
            self.problem = "%s is not valid JSON: %s" % (PROFILE_KEY, str(exc)[:120])
            return
        if not isinstance(document, dict):
            self.problem = "%s is not a JSON object" % PROFILE_KEY
            return
        self.document = document
        name = document.get("name")
        if isinstance(name, str) and NAME_PATTERN.match(name):
            self.name = name
        else:
            self.problem = "name is not a profile name of at most 40 characters (a-z, 0-9, -)"


def service_address(candidate, services):
    """@return (cluster IP, ports of the Service). Raises ValueError with the reason it cannot be used"""
    document = candidate.document
    service = document.get("service")
    if not isinstance(service, str) or not SERVICE_PATTERN.match(service):
        raise ValueError("service is not the name of a Service")
    port = document.get("port")
    if isinstance(port, bool) or not isinstance(port, int) or not 1 <= port <= 65535:
        raise ValueError("port is a whole number from 1 to 65535")
    path = document.get("path")
    if not isinstance(path, str) or not PATH_PATTERN.match(path):
        raise ValueError("path is not a URL path that starts with /")
    for item in services.get("items", []):
        meta = item.get("metadata", {})
        if meta.get("namespace") == candidate.namespace and meta.get("name") == service:
            spec = item.get("spec", {})
            address = spec.get("clusterIP", "")
            try:
                address = str(ipaddress.ip_address(address))
            except ValueError:
                raise ValueError("Service %s has no cluster IP" % service)
            ports = [entry.get("port") for entry in spec.get("ports", [])]
            if port not in ports:
                raise ValueError("Service %s has no port %d" % (service, port))
            return address
    raise ValueError("there is no Service %s in namespace %s" % (service, candidate.namespace))


def files_only(candidate):
    """A profile without tools, and so without a Service: the agent gets the copies of its sources only"""
    return not any(key in candidate.document for key in ("tools", "service", "port", "path"))


def full_profile(candidate, address, ca_file):
    document = candidate.document
    for key in ("format", "version"):
        expected = FORMAT if key == "format" else VERSION
        if key in document and (document[key] != expected or isinstance(document[key], bool)):
            raise ValueError("%s is not %s" % (key, expected))
    if "upstream" in document:
        raise ValueError("upstream is set by the provisioning, not by the ConfigMap")
    profile = {"format": FORMAT, "version": VERSION, "name": candidate.name}
    if address is not None:
        host = "[%s]" % address if ":" in address else address
        profile["upstream"] = {"url": "https://%s:%d%s" % (host, document["port"], document["path"]),
                               "caFile": ca_file, "tokenFile": "upstream-token"}
    for key, value in document.items():
        if key not in ("format", "version", "name", "service", "port", "path"):
            profile[key] = value
    return profile


def check_profile(mcpgate, path):
    """@return None when mcpgate.py accepts the profile file, else the reason"""
    try:
        result = subprocess.run([sys.executable, "-I", mcpgate, "--check-profile", path], stdin=subprocess.DEVNULL,
                                stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=CHECK_TIMEOUT)
    except (OSError, subprocess.SubprocessError) as exc:
        return "the profile check could not run: %s" % exc
    text = result.stdout.decode("utf-8", "replace").strip() or result.stderr.decode("utf-8", "replace").strip()
    if result.returncode == 0:
        return None
    return text.replace(path, "profile.json")[:300] or "invalid"


def plan(arguments):
    out = arguments.out
    namespace = arguments.namespace
    config_maps = read_json(arguments.configmaps)
    services = read_json(arguments.services)
    managed = managed_secrets(arguments.managed)
    existing_names = read_names(arguments.names)
    if not os.path.isfile(arguments.mcpgate):
        log("Profiles are not provisioned: %s is not there, which validates them." % arguments.mcpgate)
        return 1

    candidates = sorted((Candidate(item) for item in config_maps.get("items", [])), key=lambda c: c.source)
    by_source = dict((c.source, c) for c in candidates)
    actions = []

    # the Secrets of a profile whose ConfigMap is gone, or names another profile now, are removed
    owners = {}
    for (secret_namespace, secret_name), secret in sorted(managed.items()):
        if secret_namespace != namespace or not secret_name.startswith(SECRET_PREFIX):
            continue
        name = secret_name[len(SECRET_PREFIX):]
        source = by_source.get(secret["annotations"].get(SOURCE_ANNOTATION, ""))
        if source is None or (source.name is not None and source.name != name):
            log("Profile %s: its ConfigMap %s is gone, the Secrets are removed" %
                (name, secret["annotations"].get(SOURCE_ANNOTATION, "(unknown)")))
            continue
        owners[name] = source.source
    removed = set()
    for (secret_namespace, secret_name), secret in sorted(managed.items()):
        name = secret["labels"].get(NAME_LABEL, "")
        if secret_name != SECRET_PREFIX + name or not NAME_PATTERN.match(name):
            continue
        keep = name in owners and (secret_namespace == namespace or secret_namespace == by_source[owners[name]].namespace)
        if not keep:
            removed.add((secret_namespace, secret_name))
            actions.append("remove %s %s" % (secret_namespace, secret_name))

    claims = {}
    for candidate in candidates:
        if candidate.problem and candidate.name is None:
            log("Profile %s is skipped: %s" % (candidate.source, candidate.problem))
            continue
        claims.setdefault(candidate.name, []).append(candidate)

    for name, claimants in sorted(claims.items()):
        claimants.sort(key=lambda c: (c.source != owners.get(name), c.source))
        winner = claimants[0]
        for other in claimants[1:]:
            log("Profile %s is skipped: the profile name %s belongs to %s" % (other.source, name, winner.source))
        if winner.namespace == namespace:
            log("Profile %s is skipped: a profile cannot be declared in namespace %s" % (winner.source, namespace))
            continue
        mcp_key = (namespace, SECRET_PREFIX + name)
        app_key = (winner.namespace, SECRET_PREFIX + name)
        kept = dict((key, secret) for key, secret in managed.items() if key not in removed)
        if any(key in existing_names and key not in managed for key in (mcp_key, app_key)):
            log("Profile %s is skipped: a Secret %s exists that this mechanism did not make" %
                (winner.source, SECRET_PREFIX + name))
            continue
        try:
            address = None if files_only(winner) else service_address(winner, services)
            profile = full_profile(winner, address, arguments.ca_file)
        except ValueError as exc:
            log("Profile %s is skipped: %s" % (winner.source, exc))
            continue
        directory = os.path.join(out, name)
        os.makedirs(directory, mode=0o700, exist_ok=True)
        write_private(os.path.join(directory, PROFILE_KEY), json.dumps(profile, indent=2) + "\n")
        old = kept.get(mcp_key, {}).get("data", {})
        for token in ("upstream-token", "caller-token"):
            value = old.get(token, b"").strip()
            write_private(os.path.join(directory, token), value or secrets.token_urlsafe(32))
        reason = check_profile(arguments.mcpgate, os.path.join(directory, PROFILE_KEY))
        if reason is not None:
            log("Profile %s is skipped: %s" % (winner.source, reason))
            for entry in os.listdir(directory):
                os.remove(os.path.join(directory, entry))
            os.rmdir(directory)
            continue
        if address is not None:
            service = winner.document["service"]
            hosts = [address, "%s.%s.svc" % (service, winner.namespace), "%s.%s.svc.cluster.local" % (service, winner.namespace)]
            write_private(os.path.join(directory, "san.want"),
                          ",".join(("IP:" if index == 0 else "DNS:") + host for index, host in enumerate(hosts)) + "\n")
            write_private(os.path.join(directory, "hosts"), "\n".join(hosts) + "\n")
        write_private(os.path.join(directory, "source"), winner.source + "\n")
        write_private(os.path.join(directory, "namespace"), winner.namespace + "\n")
        for key in ("tls.crt", "tls.key", "san"):
            if key in old:
                write_private(os.path.join(directory, key), old[key])
        actions.append("provision %s" % name)
    write_private(os.path.join(out, "actions"), "".join(line + "\n" for line in actions))
    return 0


def secret_manifest(namespace, name, profile_name, source, data):
    return {"apiVersion": "v1", "kind": "Secret",
            "metadata": {"name": name, "namespace": namespace,
                         "labels": {MANAGED_LABEL: "true", NAME_LABEL: profile_name},
                         "annotations": {SOURCE_ANNOTATION: source}},
            "type": "Opaque",
            "data": dict((key, base64.b64encode(value).decode("ascii")) for key, value in sorted(data.items()))}


def differs(manifest, existing):
    if existing is None:
        return True
    metadata = manifest["metadata"]
    if any(existing["labels"].get(key) != value for key, value in metadata["labels"].items()):
        return True
    if any(existing["annotations"].get(key) != value for key, value in metadata["annotations"].items()):
        return True
    wanted = dict((key, base64.b64decode(value)) for key, value in manifest["data"].items())
    return wanted != existing["data"]


def node_has_label(node, label):
    key, separator, wanted = label.partition("=")
    labels = node.get("metadata", {}).get("labels") or {}
    if key not in labels:
        return False
    return not separator or labels[key] == wanted


def profile_node_urls(mcp_urls, nodes_path, label):
    """The lines "NODE URL" of mcp_urls whose node carries the label of the profile nodes"""
    if not label:
        raise ValueError("no node label of the profile nodes")
    nodes = read_json(nodes_path).get("items", [])
    names = set(node["metadata"]["name"] for node in nodes if node_has_label(node, label))
    lines = [line for line in mcp_urls.decode().splitlines(True) if line.split()[:1] and line.split()[0] in names]
    return "".join(lines).encode()


def manifests(arguments):
    out = arguments.out
    managed = managed_secrets(arguments.managed)
    ca_certificate = read_private(arguments.ca_crt)
    mcp_urls = profile_node_urls(read_private(arguments.mcp_urls) or b"", arguments.nodes, arguments.node_label)
    applies = []
    for line in (read_private(os.path.join(out, "actions")) or b"").decode().splitlines():
        parts = line.split()
        if len(parts) != 2 or parts[0] != "provision":
            continue
        name = parts[1]
        directory = os.path.join(out, name)
        # a files-only profile has no Service, so no certificate and no names of hosts
        with_service = os.path.exists(os.path.join(directory, "san.want"))
        keys = ["profile.json", "upstream-token", "caller-token", "source", "namespace"]
        if with_service:
            keys += ["tls.crt", "tls.key", "san", "hosts"]
        values = dict((key, read_private(os.path.join(directory, key))) for key in keys)
        if ca_certificate is None or any(not values[key] for key in values):
            log("Profile %s: the certificate is not there, its Secrets stay as they are" % name)
            continue
        source = values["source"].decode().strip()
        app_namespace = values["namespace"].decode().strip()
        secret_name = SECRET_PREFIX + name
        mcp_data = dict((key, values[key].strip() if key.endswith("token") else values[key]) for key in MCP_KEYS
                        if key in values)
        if with_service:
            app_data = {"upstream-token": mcp_data["upstream-token"], "caller-token": mcp_data["caller-token"],
                        "tls.crt": values["tls.crt"], "tls.key": values["tls.key"], "ca.crt": ca_certificate,
                        "allowed-hosts": values["hosts"], "mcp-urls": mcp_urls}
        else:
            app_data = {"caller-token": mcp_data["caller-token"], "ca.crt": ca_certificate, "mcp-urls": mcp_urls}
        for namespace, data in ((arguments.namespace, mcp_data), (app_namespace, app_data)):
            manifest = secret_manifest(namespace, secret_name, name, source, data)
            if differs(manifest, managed.get((namespace, secret_name))):
                path = os.path.join(directory, "secret-%s.json" % ("mcp" if namespace == arguments.namespace else "app"))
                write_private(path, json.dumps(manifest))
                applies.append("%s %s %s" % (name, namespace, path))
    write_private(os.path.join(out, "applies"), "".join(line + "\n" for line in applies))
    return 0


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__ and __doc__.split("\n")[0])
    commands = parser.add_subparsers(dest="command", required=True)
    plan_parser = commands.add_parser("plan")
    for option in ("configmaps", "services", "managed", "names", "namespace", "out", "mcpgate", "ca-file"):
        plan_parser.add_argument("--" + option, required=True)
    manifests_parser = commands.add_parser("manifests")
    for option in ("out", "managed", "namespace", "ca-crt", "mcp-urls", "nodes", "node-label"):
        manifests_parser.add_argument("--" + option, required=True)
    arguments = parser.parse_args(argv)
    try:
        if arguments.command == "plan":
            return plan(arguments)
        return manifests(arguments)
    except (OSError, ValueError) as exc:
        log("profiles.py: %s" % exc)
        return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
