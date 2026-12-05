#!/usr/bin/env python3
# ---------------------------------------------------------------------------
# Writes the model catalogue of the LLM servers of namespace llm: per instance
# (deployment llama-server*) what it serves, the model profiles and which fit
# its node (llm/setup.sh --list-models --json), which profiles count as
# downloaded, and the token rates llm/benchmark.sh measured on it. Only reads
# the cluster; llm/mcp/cluster.sh publishes the file, which the MCP services of
# the nodes read (list_local_models, switch_local_model).
#
# A profile counts as downloaded on an instance when it was seen served and
# ready there, or was measured there, with the engine that would serve it, and
# since its model storage was made. The history of what was served is carried
# from one catalogue to the next.
#
# Usage: catalogue.py --llm-dir DIR --out FILE [--kubeconfig PATH]
#                     [--namespace gucef-mcp]
# Exit:  0 written; 3 written, but an instance could not be listed for a reason
#        that may pass; 1 nothing written.
# ---------------------------------------------------------------------------

import argparse
import datetime
import json
import os
import re
import subprocess
import sys

LLM_NAMESPACE = "llm"
MAIN_INSTANCE = "llama-server"
BENCHMARKS_CONFIGMAP = "llm-benchmarks"
CATALOGUE_CONFIGMAP = "gucef-mcp-catalogue"
CATALOGUE_KEY = "model-catalogue.json"
SWITCH_LABEL = "gucef.org/mcp-switch"
KUBECTL_TIMEOUT = 60
LISTING_TIMEOUT = 180


class Failure(Exception):
    pass


def run(args, env=None, timeout=KUBECTL_TIMEOUT):
    try:
        return subprocess.run(args, env=env, timeout=timeout, stdin=subprocess.DEVNULL,
                              stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True)
    except (OSError, subprocess.TimeoutExpired) as error:
        raise Failure("%s: %s" % (args[0], error))


class Cluster:
    def __init__(self, kubeconfig):
        self.base = ["kubectl", "--kubeconfig", kubeconfig]

    def get(self, *args):
        """The objects; an object that does not exist gives None. Any other failure raises"""
        result = run(self.base + ["get"] + list(args) + ["--ignore-not-found", "-o", "json"])
        if result.returncode != 0:
            raise Failure("kubectl get %s: %s" % (" ".join(args), result.stderr.strip()))
        if not result.stdout.strip():
            return None
        try:
            return json.loads(result.stdout)
        except ValueError:
            raise Failure("kubectl get %s: the output is not JSON" % " ".join(args))

    def items(self, *args):
        found = self.get(*args)
        return found.get("items", []) if found else []


def setting(llm_dir, files, name):
    """The value of a setting of the env files setup.sh reads, later files override"""
    paths = [os.path.join(llm_dir, f) for f in files]
    script = 'unset %s; for f in "$@"; do [ -f "$f" ] && . "$f" > /dev/null 2>&1; done; printf %%s "${%s}"' % (name, name)
    return run(["bash", "-c", script, "bash"] + paths).stdout


def basalt_only(llm_dir, profile):
    for directory in ("models.local", "models"):
        path = os.path.join(llm_dir, directory, profile + ".profile")
        if os.path.isfile(path):
            with open(path, errors="replace") as f:
                return re.search(r'^PROFILE_ENGINES=["\']?basalt["\']?\s*$', f.read(), re.MULTILINE) is not None
    return False


def node_address(node):
    for address in node.get("status", {}).get("addresses", []):
        if address.get("type") == "InternalIP":
            return address.get("address", "")
    return ""


def node_ready(node):
    return any(c.get("type") == "Ready" and c.get("status") == "True"
               for c in node.get("status", {}).get("conditions", []))


def hostname_of(node):
    return node["metadata"].get("labels", {}).get("kubernetes.io/hostname", node["metadata"]["name"])


def server_url(service, deployment, node):
    """As the endpoints file of cluster.sh has it"""
    if not service:
        return ""
    ports = service["spec"].get("ports", [])
    if not ports:
        return ""
    if service["spec"].get("type") == "LoadBalancer":
        ingress = service.get("status", {}).get("loadBalancer", {}).get("ingress", [])
        if ingress and ingress[0].get("ip"):
            return "http://%s:%d" % (ingress[0]["ip"], ports[0]["port"])
        return ""
    for container in deployment["spec"]["template"]["spec"].get("containers", []):
        for port in container.get("ports", []):
            if port.get("hostPort") and node and node_address(node):
                return "http://%s:%d" % (node_address(node), port["hostPort"])
    return ""


def model_argument(deployment):
    """The model alias llama-server is started with"""
    for container in deployment["spec"]["template"]["spec"].get("containers", []):
        args = container.get("args", [])
        if "--alias" in args[:-1]:
            return args[args.index("--alias") + 1]
    return ""


def storage_of(deployment, claims, node_name):
    """What holds the model files, as (identity, since when)"""
    for volume in deployment["spec"]["template"]["spec"].get("volumes", []):
        if volume.get("name") != "models":
            continue
        if "persistentVolumeClaim" in volume:
            claim = claims.get(volume["persistentVolumeClaim"].get("claimName"))
            if claim:
                return "pvc:" + claim["metadata"].get("uid", ""), claim["metadata"].get("creationTimestamp", "")
        if "hostPath" in volume:
            return "dir:%s:%s" % (node_name, volume["hostPath"].get("path", "")), ""
    return "", ""


def serves_ready(deployment):
    """Whether the pod of the present specification is ready: its model is loaded, so it is downloaded"""
    status = deployment.get("status", {})
    return (status.get("observedGeneration", 0) >= deployment["metadata"].get("generation", 0)
            and status.get("updatedReplicas", 0) >= 1 and status.get("readyReplicas", 0) >= 1
            and status.get("unavailableReplicas", 0) == 0)


def list_models(llm_dir, kubeconfig, instance_args):
    """@return (listing, error, whether the error may pass)"""
    env = dict(os.environ, KUBECONFIG_PATH=kubeconfig)
    try:
        result = run(["bash", os.path.join(llm_dir, "setup.sh"), "--list-models", "--json"] + instance_args,
                     env=env, timeout=LISTING_TIMEOUT)
    except Failure as error:
        return None, str(error), True
    lines = [line for line in result.stdout.splitlines() if line.startswith("{")]
    if result.returncode == 0 and lines:
        try:
            return json.loads(lines[-1]), "", False
        except ValueError:
            return None, "setup.sh --list-models --json did not print JSON", False
    output = (result.stderr + result.stdout).strip()
    last = output.splitlines()[-1] if output else "no output"
    return None, "setup.sh --list-models --json failed: " + last, "Unknown option" not in output


def benchmark_records(configmap):
    records = []
    for key, value in sorted(((configmap or {}).get("data") or {}).items()):
        try:
            record = json.loads(value)
            if all(isinstance(record[name], str) for name in ("date", "node", "instance", "engine")):
                records.append(record)
                continue
        except (ValueError, KeyError, TypeError):
            pass
        sys.stderr.write("WARNING: benchmark record %s cannot be read\n" % key)
    return records


def previous_catalogue(configmap):
    try:
        return json.loads(configmap["data"][CATALOGUE_KEY])
    except (ValueError, KeyError, TypeError):
        return {}


def describe_instance(options, cluster_objects, previous, records, deployment, now):
    """@return (instance entry, served history of the instance, whether the listing may succeed later)"""
    nodes, services, claims = cluster_objects
    name = deployment["metadata"]["name"]
    annotations = deployment["metadata"].get("annotations") or {}
    hostname = deployment["spec"]["template"]["spec"].get("nodeSelector", {}).get("kubernetes.io/hostname", "")
    node = next((n for n in nodes if hostname_of(n) == hostname), None)
    node_name = node["metadata"]["name"] if node else hostname
    suffix = name[len(MAIN_INSTANCE) + 1:]

    # as model.sh names it: the main instance by nothing, others by instance and node
    instance_args = ["--instance", suffix, "--node", node_name] if suffix else []
    listing, error, retry = list_models(options.llm_dir, options.kubeconfig, instance_args)

    active_profile = annotations.get("gucef.org/llm-profile", "")
    # a deployment without the annotation is one of llama.cpp
    active_engine = annotations.get("gucef.org/llm-engine") or "llama.cpp"
    storage, storage_since = storage_of(deployment, claims, node_name)
    old_served = previous.get("served", {}).get(name, {})
    served = dict(old_served.get("profiles", {})) if old_served.get("storage") == storage else {}
    if active_profile and serves_ready(deployment):
        served["%s|%s" % (active_profile, active_engine)] = now

    measurements = [r for r in records if r["instance"] == name and r["node"] == node_name]

    entry = {
        "instance": name,
        "node": node_name,
        "nodeReady": node_ready(node) if node else False,
        "url": server_url(services.get(name), deployment, node),
        "replicas": deployment["spec"].get("replicas", 0),
        "readyReplicas": deployment.get("status", {}).get("readyReplicas", 0),
        "activeProfile": active_profile,
        "activeEngine": active_engine,
        "activeModel": annotations.get("gucef.org/llm-model") or model_argument(deployment),
        "gpus": 0, "vramMiB": 0, "memoryLimitMiB": 0,
        "listingError": error,
        "switchBlocker": "",
        "profiles": [],
        "measurements": measurements,
    }

    if listing is None:
        # what the last listing found stays, marked by the error
        old = next((i for i in previous.get("instances", []) if i.get("instance") == name), {})
        if old.get("node") == node_name:
            for field in ("gpus", "vramMiB", "memoryLimitMiB", "profiles"):
                entry[field] = old.get(field, entry[field])
        if not entry["profiles"]:
            entry["switchBlocker"] = "its model profiles could not be listed"
    else:
        for field in ("gpus", "vramMiB", "memoryLimitMiB"):
            entry[field] = listing.get(field, 0)
        listed_node = listing.get("node", "")
        if listed_node != node_name:
            entry["switchBlocker"] = ("setup.sh would deploy it on node %s, not on node %s where it runs: switch it by hand"
                                      % (listed_node, node_name))
        choice = annotations.get("gucef.org/llm-engine-choice", "")
        if not choice:
            files = ["config.env"] + (["config.%s.env" % suffix] if suffix else [])
            choice = setting(options.llm_dir, files, "LLM_ENGINE")
        for profile in listing.get("profiles", []):
            profile = dict(profile)
            if choice in ("llama.cpp", "basalt"):
                profile["engine"] = "basalt" if basalt_only(options.llm_dir, profile["name"]) else choice
            entry["profiles"].append(profile)

    for profile in entry["profiles"]:
        key = "%s|%s" % (profile["name"], profile.get("engine", ""))
        evidence = ""
        if key in served:
            evidence = "served " + served[key]
        else:
            dates = [r["date"] for r in measurements
                     if r.get("profile") == profile["name"] and r["engine"] == profile.get("engine") and r["date"] >= storage_since]
            if dates:
                evidence = "measured " + max(dates)
        profile["downloaded"] = bool(evidence)
        profile["downloadedEvidence"] = evidence

    return entry, {"storage": storage, "profiles": served}, retry


def main():
    parser = argparse.ArgumentParser(description="Writes the model catalogue of the LLM servers.")
    parser.add_argument("--llm-dir", required=True)
    parser.add_argument("--out", required=True)
    parser.add_argument("--kubeconfig", default=os.environ.get("KUBECONFIG_PATH", "/etc/rancher/k3s/k3s.yaml"))
    parser.add_argument("--namespace", default="gucef-mcp", help="where the previous catalogue is published")
    options = parser.parse_args()

    cluster = Cluster(options.kubeconfig)
    now = datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")
    try:
        nodes = cluster.items("nodes")
        deployments = cluster.items("deployments", "-n", LLM_NAMESPACE)
        services = {s["metadata"]["name"]: s for s in cluster.items("services", "-n", LLM_NAMESPACE)}
        claims = {c["metadata"]["name"]: c for c in cluster.items("persistentvolumeclaims", "-n", LLM_NAMESPACE)}
        records = benchmark_records(cluster.get("configmap", BENCHMARKS_CONFIGMAP, "-n", LLM_NAMESPACE))
        previous = previous_catalogue(cluster.get("configmap", CATALOGUE_CONFIGMAP, "-n", options.namespace))

        catalogue = {
            "version": 1,
            "generated": now,
            "namespace": LLM_NAMESPACE,
            "switchNodes": sorted(n["metadata"]["name"] for n in nodes
                                  if n["metadata"].get("labels", {}).get(SWITCH_LABEL) == "true"),
            "instances": [],
            "served": dict(previous.get("served", {})),
        }
        incomplete = False
        for deployment in sorted(deployments, key=lambda d: d["metadata"]["name"]):
            name = deployment["metadata"]["name"]
            if name != MAIN_INSTANCE and not name.startswith(MAIN_INSTANCE + "-"):
                continue
            entry, served, retry = describe_instance(options, (nodes, services, claims), previous, records, deployment, now)
            catalogue["instances"].append(entry)
            catalogue["served"][name] = served
            if entry["listingError"]:
                sys.stderr.write("WARNING: %s: %s\n" % (name, entry["listingError"]))
                incomplete = incomplete or retry

        temporary = options.out + ".tmp"
        with open(temporary, "w") as f:
            json.dump(catalogue, f, indent=1, sort_keys=True)
            f.write("\n")
        os.replace(temporary, options.out)
    except (Failure, OSError) as error:
        sys.stderr.write("ERROR: no model catalogue: %s\n" % error)
        return 1
    return 3 if incomplete else 0


if __name__ == "__main__":
    sys.exit(main())
