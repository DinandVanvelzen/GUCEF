"""
Tests of the provisioning of MCP agent profiles (profiles.sh, profiles.py and what cluster.sh does with them), with a
stand-in `kubectl` on the PATH that keeps its objects in a directory and records every call. A throwaway CA is made with
the openssl command. Nothing talks to a cluster; cluster.sh itself is not run, its DaemonSet text is rendered and read.

Run: python3 -B -m unittest discover -s infra/k3s/llm/mcp -p 'test_*.py' -v
"""

import base64
import json
import os
import re
import shutil
import stat
import subprocess
import sys
import tempfile
import unittest

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.realpath(__file__))
PROFILES_SH = os.path.join(HERE, "profiles.sh")
CLUSTER_SH = os.path.join(HERE, "cluster.sh")

LAB_TOKEN = "lab-token-that-must-never-reach-an-application-0123456789"
MANAGED = "gucef.org/mcp-profile-managed"
MCP_NODES = ("k3smaster https://172.16.1.10:8791/mcp\nworker https://172.16.1.11:8791/mcp\n"
             "spot https://172.16.1.12:8791/mcp\n")
CONTROL_PLANE_URLS = "k3smaster https://172.16.1.10:8791/mcp\n"
NODES = [{"metadata": {"name": "k3smaster", "labels": {"node-role.kubernetes.io/control-plane": "true",
                                                       "kubernetes.io/hostname": "k3smaster"}}},
         {"metadata": {"name": "worker", "labels": {"kubernetes.io/hostname": "worker", "gucef.org/mcp-profiles": "yes"}}},
         {"metadata": {"name": "spot", "labels": {"gucef.org/node-lifecycle": "ephemeral", "gucef.org/mcp-profiles": "no"}}}]

KUBECTL_STUB = r'''#!/usr/bin/env python3
import base64, json, os, sys

directory = os.environ["KUBECTL_STUB_DIR"]
argv = sys.argv[1:]
if argv[:1] == ["--kubeconfig"]:
    argv = argv[2:]
with open(os.path.join(directory, "calls.jsonl"), "a") as stream:
    stream.write(json.dumps(argv) + "\n")
state_path = os.path.join(directory, "state.json")
with open(state_path) as stream:
    state = json.load(stream)


def value(flag):
    return argv[argv.index(flag) + 1] if flag in argv else None


def selected(items, namespace, selector):
    result = []
    for item in items:
        meta = item["metadata"]
        if namespace and meta.get("namespace") != namespace:
            continue
        if selector:
            key, _, wanted = selector.partition("=")
            if (meta.get("labels") or {}).get(key) != wanted:
                continue
        result.append(item)
    return result


def save():
    with open(state_path, "w") as stream:
        json.dump(state, stream)


verb = argv[0]
if verb == "get":
    kind = argv[1]
    collection = {"configmap": "configmaps", "svc": "services", "secret": "secrets", "nodes": "nodes"}[kind]
    namespace = None if "-A" in argv else value("-n")
    items = selected(state[collection], namespace, value("-l"))
    output = value("-o")
    if output == "json":
        print(json.dumps({"items": items}))
    elif output.startswith("custom-columns"):
        for item in items:
            meta = item["metadata"]
            print(("%s " % meta["namespace"] if "NS:" in output else "") + meta["name"])
    elif output.startswith("jsonpath"):
        for item in items:
            meta = item["metadata"]
            if kind == "svc":
                print("%s/%s %s" % (meta["namespace"], meta["name"], item["spec"]["clusterIP"]))
            else:
                print("%s/%s %s" % (meta["namespace"], meta["name"], meta["resourceVersion"]))
    else:
        sys.exit(1)
elif verb == "apply":
    manifest = json.load(sys.stdin)
    assert manifest["kind"] == "Secret"
    meta = manifest["metadata"]
    old = [s for s in state["secrets"] if s["metadata"]["namespace"] == meta["namespace"] and s["metadata"]["name"] == meta["name"]]
    version = 1
    if old:
        previous = json.loads(json.dumps(old[0]))
        version = int(previous["metadata"]["resourceVersion"])
        previous["metadata"].pop("resourceVersion")
        if previous != manifest:
            version += 1
        state["secrets"].remove(old[0])
    meta["resourceVersion"] = str(version)
    state["secrets"].append(manifest)
    save()
elif verb == "delete":
    assert argv[1] == "secret"
    name, namespace = argv[2], value("-n")
    state["secrets"] = [s for s in state["secrets"] if not (s["metadata"]["namespace"] == namespace and s["metadata"]["name"] == name)]
    save()
else:
    sys.stderr.write("unsupported: %s\n" % " ".join(argv))
    sys.exit(1)
'''


def b64(text):
    return base64.b64encode(text.encode()).decode()


def run(*arguments, **options):
    return subprocess.run(list(arguments), stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          **options)


def profile_text(name="research", service="research-mcp", port=47203, **extra):
    document = {"name": name, "service": service, "port": port, "path": "/mcp",
                "tools": {"get_status": {"maxCalls": 3}, "add_note": {"maxCalls": 10}},
                "maxCalls": 80, "timeLimitSeconds": 2400, "maxTurns": 80}
    document.update(extra)
    return json.dumps(document)


def configmap(namespace, name, text, version="10"):
    return {"metadata": {"namespace": namespace, "name": name, "resourceVersion": version,
                         "labels": {"gucef.org/mcp-profile": "true"}}, "data": {"profile.json": text}}


def service(namespace, name, address="10.43.0.10", port=47203):
    return {"metadata": {"namespace": namespace, "name": name, "resourceVersion": "5"},
            "spec": {"clusterIP": address, "ports": [{"port": port}]}}


def plain_secret(namespace, name, data=None):
    return {"apiVersion": "v1", "kind": "Secret", "metadata": {"namespace": namespace, "name": name, "resourceVersion": "3"},
            "data": dict((k, b64(v)) for k, v in (data or {"x": "y"}).items())}


class ProfileProvisioning(unittest.TestCase):
    def setUp(self):
        self.root = tempfile.mkdtemp(prefix="mcp-profiles-test-")
        self.addCleanup(shutil.rmtree, self.root, True)
        self.stub = os.path.join(self.root, "stub")
        self.work = os.path.join(self.root, "work")
        os.makedirs(self.stub)
        os.makedirs(self.work)
        with open(os.path.join(self.stub, "kubectl"), "w") as stream:
            stream.write(KUBECTL_STUB)
        os.chmod(os.path.join(self.stub, "kubectl"), 0o755)
        run("openssl", "req", "-x509", "-newkey", "ec", "-pkeyopt", "ec_paramgen_curve:prime256v1", "-nodes",
            "-keyout", os.path.join(self.work, "ca.key"), "-out", os.path.join(self.work, "ca.crt"), "-days", "2",
            "-subj", "/CN=test CA", "-addext", "basicConstraints=critical,CA:TRUE",
            "-addext", "keyUsage=critical,keyCertSign,cRLSign", check=True)
        with open(os.path.join(self.work, "mcp-nodes"), "w") as stream:
            stream.write(MCP_NODES)
        self.state = {"configmaps": [], "services": [], "nodes": NODES,
                      "secrets": [plain_secret("gucef-mcp", "gucef-mcp-llm", {"mcp-token": LAB_TOKEN})]}
        self.save()

    # -- state of the stand-in cluster
    def save(self):
        with open(os.path.join(self.stub, "state.json"), "w") as stream:
            json.dump(self.state, stream)

    def load(self):
        with open(os.path.join(self.stub, "state.json")) as stream:
            self.state = json.load(stream)

    def calls(self):
        try:
            with open(os.path.join(self.stub, "calls.jsonl")) as stream:
                return [json.loads(line) for line in stream]
        except OSError:
            return []

    def secret(self, namespace, name):
        self.load()
        for item in self.state["secrets"]:
            if item["metadata"]["namespace"] == namespace and item["metadata"]["name"] == name:
                return item
        return None

    def secret_data(self, namespace, name):
        item = self.secret(namespace, name)
        return None if item is None else dict((k, base64.b64decode(v)) for k, v in item["data"].items())

    def secrets_of(self):
        self.load()
        return sorted((s["metadata"]["namespace"], s["metadata"]["name"]) for s in self.state["secrets"])

    # -- running the functions
    def environment(self, **extra):
        environment = dict(os.environ, PATH=self.stub + os.pathsep + os.environ["PATH"], KUBECTL_STUB_DIR=self.stub)
        environment.update(extra)
        return environment

    def shell(self, body, **extra):
        script = ('set -u\nexport WORK_DIR="%s" NAMESPACE=gucef-mcp\nKUBECTL="kubectl --kubeconfig /nonexistent"\n'
                  '. "%s"\n%s\n' % (self.work, PROFILES_SH, body))
        return run("bash", "-c", script, env=self.environment(**extra))

    def provision(self, **extra):
        before = len(self.calls())
        result = self.shell('mcp_profiles_provision; echo "status=$?"', **extra)
        output = result.stdout.decode()
        self.assertEqual(result.returncode, 0, output)
        self.last_calls = self.calls()[before:]
        self.last_output = output
        return output

    def changing_calls(self):
        return [c for c in self.last_calls if c[:1] in (["apply"], ["delete"])]

    def declare(self, namespace="app", name="research-mcp-profile", text=None, address="10.43.0.10", **kwargs):
        self.load()
        self.state["configmaps"].append(configmap(namespace, name, text or profile_text(), **kwargs))
        if not any(s["metadata"]["namespace"] == namespace and s["metadata"]["name"] == "research-mcp"
                   for s in self.state["services"]):
            self.state["services"].append(service(namespace, "research-mcp", address))
        self.save()

    def tokens(self):
        found = []
        for namespace, name in self.secrets_of():
            if name.startswith("gucef-mcp-profile-"):
                data = self.secret_data(namespace, name)
                found += [data["upstream-token"].decode(), data["caller-token"].decode()]
        return found

    # -- tests
    def test_valid_profile_is_provisioned(self):
        self.declare()
        output = self.provision()
        self.assertIn("status=0", output)
        mcp = self.secret_data("gucef-mcp", "gucef-mcp-profile-research")
        app = self.secret_data("app", "gucef-mcp-profile-research")
        self.assertEqual(sorted(mcp), ["caller-token", "profile.json", "san", "tls.crt", "tls.key", "upstream-token"])
        self.assertEqual(sorted(app), ["allowed-hosts", "ca.crt", "caller-token", "mcp-urls", "tls.crt", "tls.key",
                                       "upstream-token"])
        for key in ("upstream-token", "caller-token"):
            self.assertRegex(mcp[key].decode(), r"^[A-Za-z0-9_-]{43}$")
            self.assertEqual(mcp[key], app[key])
        self.assertNotEqual(mcp["upstream-token"], mcp["caller-token"])
        self.assertEqual(app["allowed-hosts"].decode().split(), ["10.43.0.10", "research-mcp.app.svc",
                                                                 "research-mcp.app.svc.cluster.local"])
        # only the nodes that get the profile files: the control-plane ones
        self.assertEqual(app["mcp-urls"].decode(), CONTROL_PLANE_URLS)
        with open(os.path.join(self.work, "ca.crt"), "rb") as stream:
            self.assertEqual(app["ca.crt"], stream.read())
        profile = json.loads(mcp["profile.json"])
        self.assertEqual(profile["upstream"], {"url": "https://10.43.0.10:47203/mcp",
                                               "caFile": "/var/lib/gucef-mcp/tls/ca.crt", "tokenFile": "upstream-token"})
        self.assertEqual([k for k in profile][:5], ["format", "version", "name", "upstream", "tools"])
        for key in ("service", "port", "path"):
            self.assertNotIn(key, profile)
        # the profile as the gate reads it, in a directory like the one of a node
        directory = os.path.join(self.root, "node", "research")
        os.makedirs(directory)
        with open(os.path.join(directory, "profile.json"), "wb") as stream:
            stream.write(mcp["profile.json"])
        gate = os.path.join(HERE, "..", "clients", "sandbox", "mcpgate.py")
        self.assertEqual(run(sys.executable, "-I", gate, "--check-profile", os.path.join(directory, "profile.json")).returncode, 0)
        # labels: both Secrets are marked as made by this mechanism
        for namespace in ("gucef-mcp", "app"):
            labels = self.secret(namespace, "gucef-mcp-profile-research")["metadata"]["labels"]
            self.assertEqual(labels[MANAGED], "true")
        # the lab token is nowhere in the application Secret
        self.assertNotIn(LAB_TOKEN.encode(), b"".join(app.values()))
        self.assertNotIn(LAB_TOKEN.encode(), b"".join(mcp.values()))

    def test_files_only_profile_has_no_service_and_no_certificate(self):
        text = json.dumps({"name": "chat-tasks", "sources": ["gucef"], "timeLimitSeconds": 1800, "maxTurns": 60})
        self.declare(namespace="matrix", name="chat-tasks-profile", text=text)
        output = self.provision()
        self.assertIn("status=0", output)
        mcp = self.secret_data("gucef-mcp", "gucef-mcp-profile-chat-tasks")
        app = self.secret_data("matrix", "gucef-mcp-profile-chat-tasks")
        self.assertEqual(sorted(mcp), ["caller-token", "profile.json", "upstream-token"])
        self.assertEqual(sorted(app), ["ca.crt", "caller-token", "mcp-urls"])
        self.assertEqual(mcp["caller-token"], app["caller-token"])
        self.assertEqual(app["mcp-urls"].decode(), CONTROL_PLANE_URLS)
        profile = json.loads(mcp["profile.json"])
        self.assertNotIn("upstream", profile)
        self.assertEqual(profile["sources"], ["gucef"])
        self.assertNotIn("certificate", output)
        directory = os.path.join(self.root, "node", "chat-tasks")
        os.makedirs(directory)
        with open(os.path.join(directory, "profile.json"), "wb") as stream:
            stream.write(mcp["profile.json"])
        gate = os.path.join(HERE, "..", "clients", "sandbox", "mcpgate.py")
        self.assertEqual(run(sys.executable, "-I", gate, "--check-profile", os.path.join(directory, "profile.json")).returncode, 0)
        # half a service is no files-only profile, and tools need a service
        for extra in ({"service": "research-mcp"}, {"tools": {"get_status": {"maxCalls": 1}}}):
            document = {"name": "half", "sources": ["gucef"]}
            document.update(extra)
            self.declare(namespace="matrix", name="half-%d" % len(self.state["configmaps"]), text=json.dumps(document))
        self.provision()
        self.assertIsNone(self.secret("gucef-mcp", "gucef-mcp-profile-half"))

    def test_certificate(self):
        self.declare()
        self.provision()
        app = self.secret_data("app", "gucef-mcp-profile-research")
        crt = os.path.join(self.root, "server.crt")
        with open(crt, "wb") as stream:
            stream.write(app["tls.crt"])
        text = run("openssl", "x509", "-in", crt, "-noout", "-text").stdout.decode()
        self.assertIn("IP Address:10.43.0.10", text)
        self.assertIn("DNS:research-mcp.app.svc", text)
        self.assertIn("DNS:research-mcp.app.svc.cluster.local", text)
        self.assertEqual(len(re.findall(r"DNS:", text)), 2)
        self.assertIn("TLS Web Server Authentication", text)
        self.assertIn("CA:FALSE", text)
        verified = run("openssl", "verify", "-CAfile", os.path.join(self.work, "ca.crt"), crt)
        self.assertEqual(verified.returncode, 0, verified.stdout.decode())
        key = os.path.join(self.root, "server.key")
        with open(key, "wb") as stream:
            stream.write(app["tls.key"])
        public_from_key = run("openssl", "pkey", "-in", key, "-pubout").stdout
        public_from_crt = run("openssl", "x509", "-in", crt, "-noout", "-pubkey").stdout
        self.assertEqual(public_from_key, public_from_crt)

    def test_work_files_are_private(self):
        self.declare()
        self.provision()
        directory = os.path.join(self.work, "profiles", "research")
        self.assertEqual(stat.S_IMODE(os.stat(directory).st_mode), 0o700)
        for entry in os.listdir(directory):
            self.assertEqual(stat.S_IMODE(os.stat(os.path.join(directory, entry)).st_mode) & 0o077, 0, entry)

    def test_second_run_changes_nothing(self):
        self.declare()
        self.provision()
        first = dict((key, self.secret_data(*key)) for key in self.secrets_of())
        versions = dict((key, self.secret(*key)["metadata"]["resourceVersion"]) for key in self.secrets_of())
        output = self.provision()
        self.assertEqual(self.changing_calls(), [], self.last_calls)
        self.assertNotIn("certificate", output)
        self.assertEqual(first, dict((key, self.secret_data(*key)) for key in self.secrets_of()))
        self.assertEqual(versions, dict((key, self.secret(*key)["metadata"]["resourceVersion"]) for key in self.secrets_of()))

    def test_tokens_survive_changes_and_renewal(self):
        self.declare()
        self.provision()
        before = self.secret_data("gucef-mcp", "gucef-mcp-profile-research")
        # a changed profile and a new cluster IP: the profile and the certificate follow, the tokens stay
        self.load()
        self.state["configmaps"][0] = configmap("app", "research-mcp-profile", profile_text(maxCalls=90), version="11")
        self.state["services"][0]["spec"]["clusterIP"] = "10.43.0.99"
        self.save()
        self.provision()
        after = self.secret_data("gucef-mcp", "gucef-mcp-profile-research")
        self.assertEqual(before["upstream-token"], after["upstream-token"])
        self.assertEqual(before["caller-token"], after["caller-token"])
        self.assertNotEqual(before["tls.crt"], after["tls.crt"])
        self.assertEqual(json.loads(after["profile.json"])["maxCalls"], 90)
        self.assertIn("10.43.0.99", json.loads(after["profile.json"])["upstream"]["url"])
        self.assertEqual(self.secret_data("app", "gucef-mcp-profile-research")["allowed-hosts"].decode().split()[0], "10.43.0.99")
        # a certificate that expires within the renewal time is made again
        self.provision()
        self.assertEqual(self.changing_calls(), [])
        self.provision(RENEW_SECONDS=str(10 ** 9))
        renewed = self.secret_data("gucef-mcp", "gucef-mcp-profile-research")
        self.assertNotEqual(after["tls.crt"], renewed["tls.crt"])
        self.assertEqual(before["caller-token"], renewed["caller-token"])

    def test_invalid_profiles_are_skipped(self):
        self.declare()
        cases = {
            "unknown-key": profile_text(name="unknown-key", surprise=1),
            "no-limit": profile_text(name="no-limit", tools={"get_status": {}}),
            "bad-json": "{not json",
            "bad-port": profile_text(name="bad-port", port=70000),
            "no-service": profile_text(name="no-service", service="missing"),
            "wrong-port": profile_text(name="wrong-port", port=1234),
            "has-upstream": profile_text(name="has-upstream", upstream={"url": "https://x"}),
            "Bad_Name": profile_text(name="Bad_Name"),
            "bad-path": profile_text(name="bad-path", path="mcp"),
        }
        self.load()
        for name, text in sorted(cases.items()):
            self.state["configmaps"].append(configmap("app", "cm-" + name.lower().replace("_", "-"), text))
        self.save()
        output = self.provision()
        self.assertEqual([s for s in self.secrets_of() if s[1].startswith("gucef-mcp-profile-")],
                         [("app", "gucef-mcp-profile-research"), ("gucef-mcp", "gucef-mcp-profile-research")])
        for name in ("unknown-key", "no-limit", "bad-json", "bad-port", "no-service", "wrong-port", "has-upstream",
                     "bad-path"):
            self.assertIn("app/cm-%s is skipped" % name, output)
        self.assertIn("app/cm-bad-name is skipped", output)
        self.assertRegex(output, r"cm-unknown-key is skipped: .*surprise")

    def test_service_of_another_namespace_is_refused(self):
        self.load()
        self.state["services"].append(service("other", "research-mcp"))
        self.state["configmaps"].append(configmap("app", "cm", profile_text()))
        self.save()
        output = self.provision()
        self.assertIn("there is no Service research-mcp in namespace app", output)
        self.assertEqual([s for s in self.secrets_of() if s[1].startswith("gucef-mcp-profile-")], [])

    def test_namespace_of_the_mcp_services_is_refused(self):
        self.load()
        self.state["services"].append(service("gucef-mcp", "research-mcp"))
        self.state["configmaps"].append(configmap("gucef-mcp", "cm", profile_text()))
        self.save()
        output = self.provision()
        self.assertIn("cannot be declared in namespace gucef-mcp", output)
        self.assertEqual([s for s in self.secrets_of() if s[1].startswith("gucef-mcp-profile-")], [])

    def test_name_is_owned_by_the_first_declaration(self):
        self.declare()
        self.provision()
        tokens = self.tokens()
        # the same name in another namespace, which sorts before the owner: the owner keeps it
        self.load()
        self.state["services"].append(service("aaa", "research-mcp"))
        self.state["configmaps"].append(configmap("aaa", "cm", profile_text()))
        self.save()
        output = self.provision()
        self.assertIn("aaa/cm is skipped: the profile name research belongs to app/research-mcp-profile", output)
        self.assertEqual(self.tokens(), tokens)
        self.assertIsNone(self.secret("aaa", "gucef-mcp-profile-research"))

    def test_secret_that_is_not_ours_is_not_touched(self):
        self.declare()
        self.load()
        self.state["secrets"].append(plain_secret("app", "gucef-mcp-profile-research", {"mine": "data"}))
        self.save()
        output = self.provision()
        self.assertIn("did not make", output)
        self.assertEqual(self.secret_data("app", "gucef-mcp-profile-research"), {"mine": b"data"})
        self.assertIsNone(self.secret("gucef-mcp", "gucef-mcp-profile-research"))
        self.assertEqual(self.changing_calls(), [])

    def test_removal_with_the_configmap_only_of_what_we_made(self):
        self.declare()
        self.declare(namespace="app2", name="second", text=profile_text(name="second"))
        self.load()
        # not made by this mechanism: no label, so never removed
        self.state["secrets"] += [plain_secret("app", "gucef-mcp-profile-orphan"),
                                  plain_secret("gucef-mcp", "gucef-mcp-profile-orphan"),
                                  plain_secret("app", "other-secret")]
        self.save()
        self.provision()
        self.assertIsNotNone(self.secret("app2", "gucef-mcp-profile-second"))
        self.load()
        self.state["configmaps"] = [c for c in self.state["configmaps"] if c["metadata"]["namespace"] != "app2"]
        self.save()
        output = self.provision()
        self.assertIsNone(self.secret("app2", "gucef-mcp-profile-second"))
        self.assertIsNone(self.secret("gucef-mcp", "gucef-mcp-profile-second"))
        self.assertIsNotNone(self.secret("app", "gucef-mcp-profile-research"))
        self.assertIsNotNone(self.secret("gucef-mcp", "gucef-mcp-profile-research"))
        for key in (("app", "gucef-mcp-profile-orphan"), ("gucef-mcp", "gucef-mcp-profile-orphan"), ("app", "other-secret"),
                    ("gucef-mcp", "gucef-mcp-llm")):
            self.assertIsNotNone(self.secret(*key), key)
        deletes = [c for c in self.last_calls if "delete" in c]
        self.assertEqual(len(deletes), 2, deletes)
        self.assertEqual(sorted(c[c.index("-n") + 1] for c in deletes), ["app2", "gucef-mcp"])
        self.assertIn("Removing Secret app2/gucef-mcp-profile-second", output)
        # all of them
        self.load()
        self.state["configmaps"] = []
        self.save()
        self.provision()
        self.assertEqual([s for s in self.secrets_of() if s[1].startswith("gucef-mcp-profile-") and "orphan" not in s[1]], [])

    def test_a_profile_that_became_invalid_keeps_its_secrets(self):
        self.declare()
        self.provision()
        tokens = self.tokens()
        self.load()
        self.state["configmaps"][0] = configmap("app", "research-mcp-profile", profile_text(surprise=1), version="12")
        self.save()
        output = self.provision()
        self.assertIn("is skipped", output)
        self.assertEqual(self.changing_calls(), [])
        self.assertEqual(self.tokens(), tokens)

    def test_name_taken_over_after_the_owner_is_gone_gets_new_tokens(self):
        self.declare()
        self.provision()
        tokens = self.tokens()
        self.load()
        self.state["configmaps"] = []
        self.state["services"].append(service("other", "research-mcp"))
        self.state["configmaps"].append(configmap("other", "cm", profile_text()))
        self.save()
        self.provision()
        self.assertIsNone(self.secret("app", "gucef-mcp-profile-research"))
        self.assertIsNotNone(self.secret("other", "gucef-mcp-profile-research"))
        self.assertTrue(set(tokens).isdisjoint(self.tokens()))

    def test_failing_cluster_changes_nothing(self):
        self.declare()
        self.provision()
        self.load()
        self.state["configmaps"] = []
        self.save()
        before = self.secrets_of()
        result = self.shell('KUBECTL="kubectl --bogus"; mcp_profiles_provision; echo "status=$?"')
        self.assertIn("status=1", result.stdout.decode())
        self.assertEqual(before, self.secrets_of())

    def test_no_secret_on_a_command_line_or_in_the_output(self):
        self.declare()
        self.declare(namespace="app2", name="second", text=profile_text(name="second"))
        output = self.provision()
        output += self.provision()
        secrets = self.tokens() + [LAB_TOKEN]
        for namespace, name in self.secrets_of():
            if name.startswith("gucef-mcp-profile-"):
                data = self.secret_data(namespace, name)
                secrets.append(data["tls.key"].decode().split("\n")[1])
        secrets = sorted(set(secrets))
        for call in self.calls():
            line = " ".join(call)
            for secret in secrets:
                self.assertNotIn(secret, line)
        for secret in secrets:
            self.assertNotIn(secret, output)
        self.assertTrue(self.calls())

    def test_fingerprint_follows_profiles_and_services(self):
        self.declare()
        first = self.shell("mcp_profiles_fingerprint").stdout
        self.assertIn(b"app/research-mcp-profile 10", first)
        self.assertEqual(first, self.shell("mcp_profiles_fingerprint").stdout)
        self.load()
        self.state["configmaps"][0]["metadata"]["resourceVersion"] = "11"
        self.save()
        second = self.shell("mcp_profiles_fingerprint").stdout
        self.assertNotEqual(first, second)
        self.state["services"][0]["spec"]["clusterIP"] = "10.43.0.11"
        self.save()
        self.assertNotEqual(second, self.shell("mcp_profiles_fingerprint").stdout)
        self.provision()
        self.assertIn(b"app/gucef-mcp-profile-research", self.shell("mcp_profiles_fingerprint").stdout)

    # -- the nodes that get the profiles
    def test_node_label_of_the_profile_nodes(self):
        self.declare()
        self.provision(MCP_PROFILES_NODE_LABEL="gucef.org/mcp-profiles=yes")
        self.assertEqual(self.secret_data("app", "gucef-mcp-profile-research")["mcp-urls"].decode(),
                         "worker https://172.16.1.11:8791/mcp\n")
        # a label key alone: every node that has it, whatever its value
        self.provision(MCP_PROFILES_NODE_LABEL="gucef.org/mcp-profiles")
        self.assertEqual(self.secret_data("app", "gucef-mcp-profile-research")["mcp-urls"].decode(),
                         "worker https://172.16.1.11:8791/mcp\nspot https://172.16.1.12:8791/mcp\n")
        # not a label: the default, the control-plane nodes
        output = self.provision(MCP_PROFILES_NODE_LABEL="bad label; rm -rf /")
        self.assertIn("is no node label", output)
        self.assertEqual(self.secret_data("app", "gucef-mcp-profile-research")["mcp-urls"].decode(), CONTROL_PLANE_URLS)
        # no node with the label: no URL at all rather than every node
        self.provision(MCP_PROFILES_NODE_LABEL="gucef.org/none")
        self.assertEqual(self.secret_data("app", "gucef-mcp-profile-research")["mcp-urls"].decode(), "")

    def test_nodes_that_cannot_be_listed_change_nothing(self):
        self.declare()
        self.provision()
        before = dict((key, self.secret_data(*key)) for key in self.secrets_of())
        self.load()
        del self.state["nodes"]
        self.state["configmaps"][0] = configmap("app", "research-mcp-profile", profile_text(maxCalls=90), version="11")
        self.save()
        result = self.shell('mcp_profiles_provision; echo "status=$?"')
        self.assertIn("status=1", result.stdout.decode())
        self.assertEqual(before, dict((key, self.secret_data(*key)) for key in self.secrets_of()))

    # -- the DaemonSets and what they do on a node
    def render_daemonset(self):
        """gucef-mcp-sync of cluster.sh, which runs on every node"""
        with open(CLUSTER_SH, encoding="utf-8") as stream:
            text = stream.read()
        start = text.index("cat <<EOF | ${KUBECTL} apply -f - > /dev/null\n") + len("cat <<EOF | ${KUBECTL} apply -f - > /dev/null\n")
        body = text[start:text.index("\nEOF\n", start)]
        script = ('NAMESPACE=gucef-mcp SYNC_IMAGE=busybox:1.36 TLS_SECRET=gucef-mcp-tls ENDPOINTS_CONFIGMAP=e '
                  'CATALOGUE_CONFIGMAP=c\nKUBECTL="kubectl --kubeconfig /nonexistent"\nWORK_DIR="%s"\n. "%s"\n'
                  'cat <<EOF\n%s\nEOF\n' % (self.work, PROFILES_SH, body))
        result = run("bash", "-c", script, env=self.environment())
        self.assertEqual(result.returncode, 0, result.stdout.decode())
        import yaml
        return yaml.safe_load(result.stdout.decode())

    def render_profile_daemonsets(self, **extra):
        """gucef-mcp-profiles and gucef-mcp-profiles-purge of profiles.sh, by name"""
        result = self.shell("SYNC_IMAGE=busybox:1.36\nmcp_profiles_daemonsets", **extra)
        self.assertEqual(result.returncode, 0, result.stdout.decode())
        import yaml
        documents = [d for d in yaml.safe_load_all(result.stdout.decode()) if d]
        return dict((d["metadata"]["name"], d) for d in documents)

    def test_sync_daemonset_carries_no_profile(self):
        self.declare()
        self.provision()
        pod = self.render_daemonset()["spec"]["template"]["spec"]
        self.assertEqual(pod["tolerations"], [{"operator": "Exists"}])
        self.assertNotIn("profiles", [v["name"] for v in pod["volumes"]])
        self.assertNotIn("profiles", [m["name"] for m in pod["containers"][0]["volumeMounts"]])
        self.assertNotIn("profile", pod["containers"][0]["command"][2])
        self.assertNotIn("gucef-mcp-profile-", json.dumps(pod))

    def test_profile_daemonsets_without_and_with_profiles(self):
        empty = self.render_profile_daemonsets()
        self.assertEqual(sorted(empty), ["gucef-mcp-profiles", "gucef-mcp-profiles-purge"])
        volumes = dict((v["name"], v) for v in empty["gucef-mcp-profiles"]["spec"]["template"]["spec"]["volumes"])
        self.assertEqual(volumes["profiles"], {"name": "profiles", "emptyDir": {}})
        self.declare()
        self.declare(namespace="app2", name="second", text=profile_text(name="second"))
        self.provision()
        full = self.render_profile_daemonsets()
        pod = full["gucef-mcp-profiles"]["spec"]["template"]["spec"]
        self.assertEqual(pod["affinity"]["nodeAffinity"]["requiredDuringSchedulingIgnoredDuringExecution"],
                         {"nodeSelectorTerms": [{"matchExpressions": [
                             {"key": "node-role.kubernetes.io/control-plane", "operator": "Exists"}]}]})
        self.assertEqual(pod["tolerations"], [{"operator": "Exists"}])
        self.assertFalse(pod["automountServiceAccountToken"])
        volumes = dict((v["name"], v) for v in pod["volumes"])
        sources = volumes["profiles"]["projected"]["sources"]
        self.assertEqual(sorted(s["secret"]["name"] for s in sources),
                         ["gucef-mcp-profile-research", "gucef-mcp-profile-second"])
        for source in sources:
            self.assertTrue(source["secret"]["optional"])
            name = source["secret"]["name"][len("gucef-mcp-profile-"):]
            self.assertEqual(sorted(i["path"] for i in source["secret"]["items"]),
                             sorted("%s/%s" % (name, f) for f in ("profile.json", "upstream-token", "caller-token")))
            self.assertEqual(sorted(i["key"] for i in source["secret"]["items"]), ["caller-token", "profile.json", "upstream-token"])
        container = pod["containers"][0]
        mount = [m for m in container["volumeMounts"] if m["name"] == "profiles"][0]
        self.assertEqual((mount["mountPath"], mount["readOnly"]), ("/profiles", True))
        script = container["command"][2]
        self.assertEqual(run("sh", "-n", "-c", script).returncode, 0)
        self.assertIn("sync_profiles", script.split("while true")[1])
        # the purge DaemonSet: every other node, ephemeral ones included, and no Secret at all
        purge = full["gucef-mcp-profiles-purge"]["spec"]["template"]["spec"]
        self.assertEqual(purge["affinity"]["nodeAffinity"]["requiredDuringSchedulingIgnoredDuringExecution"],
                         {"nodeSelectorTerms": [{"matchExpressions": [
                             {"key": "node-role.kubernetes.io/control-plane", "operator": "DoesNotExist"}]}]})
        self.assertEqual(purge["tolerations"], [{"operator": "Exists"}])
        self.assertEqual([v["name"] for v in purge["volumes"]], ["host"])
        self.assertEqual([m["name"] for m in purge["containers"][0]["volumeMounts"]], ["host"])
        self.assertNotIn("secret", json.dumps(purge))
        script = purge["containers"][0]["command"][2]
        self.assertEqual(run("sh", "-n", "-c", script).returncode, 0)
        loop = script.split("while true")[1]
        self.assertIn("purge_profiles", loop)
        self.assertNotIn("sync_profiles", loop)
        # a label with a value: In on the profile nodes, NotIn (also nodes without the label) on the others
        valued = self.render_profile_daemonsets(MCP_PROFILES_NODE_LABEL="gucef.org/mcp-profiles=yes")
        expressions = dict((name, valued[name]["spec"]["template"]["spec"]["affinity"]["nodeAffinity"]
                            ["requiredDuringSchedulingIgnoredDuringExecution"]["nodeSelectorTerms"][0]["matchExpressions"])
                           for name in valued)
        self.assertEqual(expressions["gucef-mcp-profiles"],
                         [{"key": "gucef.org/mcp-profiles", "operator": "In", "values": ["yes"]}])
        self.assertEqual(expressions["gucef-mcp-profiles-purge"],
                         [{"key": "gucef.org/mcp-profiles", "operator": "NotIn", "values": ["yes"]}])
        # the secrets of other applications' profiles are not listed when the listing fails
        failing = self.shell('KUBECTL="kubectl --bogus"; mcp_profiles_daemonsets; echo "status=$?"')
        self.assertIn("status=1", failing.stdout.decode())

    def test_node_files(self):
        self.declare()
        self.declare(namespace="app2", name="second", text=profile_text(name="second"))
        self.provision()
        daemonsets = self.render_profile_daemonsets()
        script = daemonsets["gucef-mcp-profiles"]["spec"]["template"]["spec"]["containers"][0]["command"][2]
        functions = script.split("while true")[0]
        src, dst = os.path.join(self.root, "profiles-src"), os.path.join(self.root, "state", "profiles")
        # the volume of the DaemonSet: names are links into ..data, as the kubelet makes them
        os.makedirs(os.path.join(src, "..data"))
        for name in ("research", "second"):
            data = self.secret_data("gucef-mcp", "gucef-mcp-profile-" + name)
            os.makedirs(os.path.join(src, "..data", name))
            for key in ("profile.json", "upstream-token", "caller-token"):
                with open(os.path.join(src, "..data", name, key), "wb") as stream:
                    stream.write(data[key])
            os.symlink(os.path.join("..data", name), os.path.join(src, name))
        os.makedirs(os.path.join(src, "incomplete"))
        with open(os.path.join(src, "incomplete", "profile.json"), "w") as stream:
            stream.write("{}")
        os.makedirs(os.path.join(dst, "by-hand"))
        with open(os.path.join(dst, "by-hand", "profile.json"), "w") as stream:
            stream.write("mine")
        os.makedirs(os.path.join(dst, "second"))            # the name of a profile, but not made by the DaemonSet
        os.makedirs(os.path.join(dst, "stale"))
        open(os.path.join(dst, "stale", ".gucef-mcp-managed"), "w").close()
        open(os.path.join(dst, "stale", "caller-token"), "w").close()

        def sync():
            result = run("busybox", "sh", "-c", 'owner="$(id -u):$(id -g)"\n%s\nsync_profiles' % functions,
                         env=dict(os.environ, SYNC_PROFILES_SRC=src, SYNC_PROFILES_DST=dst))
            self.assertEqual(result.returncode, 0, result.stdout.decode())

        def mode(*parts):
            return stat.S_IMODE(os.stat(os.path.join(dst, *parts)).st_mode)
        sync()
        self.assertEqual(mode(), 0o700)
        self.assertEqual(mode("research"), 0o700)
        for key in ("profile.json", "upstream-token", "caller-token"):
            self.assertEqual(mode("research", key), 0o600)
            with open(os.path.join(dst, "research", key), "rb") as stream, \
                    open(os.path.join(src, "research", key), "rb") as original:
                self.assertEqual(stream.read(), original.read())
        self.assertFalse(os.path.exists(os.path.join(dst, "incomplete")))
        self.assertFalse(os.path.exists(os.path.join(dst, "stale")))
        self.assertEqual(sorted(os.listdir(os.path.join(dst, "second"))), [])
        with open(os.path.join(dst, "by-hand", "profile.json")) as stream:
            self.assertEqual(stream.read(), "mine")
        stamps = dict((n, os.stat(os.path.join(dst, "research", n)).st_mtime_ns) for n in os.listdir(os.path.join(dst, "research")))
        sync()
        self.assertEqual(stamps, dict((n, os.stat(os.path.join(dst, "research", n)).st_mtime_ns)
                                      for n in os.listdir(os.path.join(dst, "research"))))
        # the Secret of a profile is gone: its directory goes, the others stay
        os.unlink(os.path.join(src, "research"))
        sync()
        self.assertFalse(os.path.exists(os.path.join(dst, "research")))
        self.assertTrue(os.path.exists(os.path.join(dst, "by-hand", "profile.json")))
        self.assertTrue(os.path.isdir(os.path.join(dst, "second")))

    def test_purge_on_other_nodes(self):
        self.declare()
        self.provision()
        daemonsets = self.render_profile_daemonsets()
        script = daemonsets["gucef-mcp-profiles-purge"]["spec"]["template"]["spec"]["containers"][0]["command"][2]
        functions = script.split("while true")[0]
        dst = os.path.join(self.root, "state", "profiles")

        def purge():
            result = run("busybox", "sh", "-c", 'owner="$(id -u):$(id -g)"\n%s\npurge_profiles' % functions,
                         env=dict(os.environ, SYNC_PROFILES_DST=dst))
            self.assertEqual(result.returncode, 0, result.stdout.decode())
        # a node that never had profiles: nothing is made
        purge()
        self.assertFalse(os.path.exists(dst))
        # a node with profiles of an earlier delivery to every node: they go, a directory placed by hand stays
        for name in ("research", "second"):
            os.makedirs(os.path.join(dst, name))
            open(os.path.join(dst, name, ".gucef-mcp-managed"), "w").close()
            for key in ("profile.json", "upstream-token", "caller-token"):
                with open(os.path.join(dst, name, key), "w") as stream:
                    stream.write("x")
        os.makedirs(os.path.join(dst, "by-hand"))
        with open(os.path.join(dst, "by-hand", "caller-token"), "w") as stream:
            stream.write("mine")
        purge()
        self.assertEqual(sorted(os.listdir(dst)), ["by-hand"])
        with open(os.path.join(dst, "by-hand", "caller-token")) as stream:
            self.assertEqual(stream.read(), "mine")
        purge()
        self.assertEqual(sorted(os.listdir(dst)), ["by-hand"])


if __name__ == "__main__":
    unittest.main()
