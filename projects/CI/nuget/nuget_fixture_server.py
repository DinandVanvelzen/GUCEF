#!/usr/bin/env python3
# A small NuGet v3 server for tests: the service index, the flat container (PackageBaseAddress), the registration resource, a
# push endpoint and the package set manifest, over plain HTTP on 127.0.0.1. It serves what is in ROOT:
#   ROOT/flat/<id>/<version>/<id>.<version>.nupkg   the packages, as ci_nuget.sh keeps them with CI_NUGET_KEEP_DIR
#   ROOT/sets/<set>/set-nuget.xml                   the package sets
# Packages that are pushed to /v3/push are stored in the same layout. With --token every request but the service index needs
# the header 'Authorization: token <token>' (or X-NuGet-Apikey for a push), the way Forgejo takes tokens.
#
# usage: nuget_fixture_server.py --root DIR [--port N] [--port-file FILE] [--token T] [--registration-hash]
#   --port-file   the port the server listens on is written there when it is ready; without --port a free one is used
#   --registration-hash  the registration resource gives the sha512 package hash, as nuget.org does, and Forgejo does not
import argparse
import base64
import hashlib
import http.server
import json
import os
import re
import sys
import threading
import zipfile
import xml.etree.ElementTree as ET


def nuspec_of(path):
    with zipfile.ZipFile(path) as archive:
        name = [n for n in archive.namelist() if n.endswith(".nuspec") and "/" not in n][0]
        return ET.fromstring(archive.read(name))


def local(tag):
    return tag.rsplit("}", 1)[-1]


class Feed:
    def __init__(self, root, base, registration_hash):
        self.root, self.base, self.registration_hash = root, base, registration_hash

    def packages(self):
        """{lower id: {version: path}}"""
        found = {}
        flat = os.path.join(self.root, "flat")
        for package_id in sorted(os.listdir(flat)) if os.path.isdir(flat) else []:
            for version in sorted(os.listdir(os.path.join(flat, package_id))):
                directory = os.path.join(flat, package_id, version)
                for name in os.listdir(directory):
                    if name.endswith(".nupkg"):
                        found.setdefault(package_id, {})[version] = os.path.join(directory, name)
        return found

    def service_index(self):
        return {"version": "3.0.0", "resources": [
            {"@id": self.base + "/v3/flat/", "@type": "PackageBaseAddress/3.0.0"},
            {"@id": self.base + "/v3/registration/", "@type": "RegistrationsBaseUrl/3.6.0"},
            {"@id": self.base + "/v3/push", "@type": "PackagePublish/2.0.0"}]}

    def registration(self, package_id):
        versions = self.packages().get(package_id)
        if not versions:
            return None
        items = []
        for version, path in sorted(versions.items()):
            spec = nuspec_of(path)
            metadata = [e for e in spec if local(e.tag) == "metadata"][0]
            fields = {local(e.tag): e for e in metadata}
            groups = []
            if "dependencies" in fields:
                groups.append({"dependencies": [{"id": d.get("id"), "range": d.get("version", "")} for d in fields["dependencies"]]})
            entry = {"id": fields["id"].text, "version": fields["version"].text, "listed": True, "dependencyGroups": groups}
            if self.registration_hash:
                with open(path, "rb") as f:
                    entry["packageHash"] = base64.b64encode(hashlib.sha512(f.read()).digest()).decode("ascii")
                entry["packageHashAlgorithm"] = "SHA512"
            items.append({"catalogEntry": entry,
                          "packageContent": "%s/v3/flat/%s/%s/%s" % (self.base, package_id, version, os.path.basename(path))})
        return {"count": 1, "items": [{"count": len(items), "items": items}]}


def handler_for(feed, token):
    class Handler(http.server.BaseHTTPRequestHandler):
        def log_message(self, *args):
            pass

        def authorized(self):
            if not token:
                return True
            return self.headers.get("Authorization") == "token " + token or self.headers.get("X-NuGet-ApiKey") == token

        def send_bytes(self, code, data, content_type="application/json"):
            self.send_response(code)
            self.send_header("Content-Type", content_type)
            self.send_header("Content-Length", str(len(data)))
            self.end_headers()
            self.wfile.write(data)

        def send_json(self, code, value):
            self.send_bytes(code, json.dumps(value).encode("utf-8"))

        def do_GET(self):
            path = self.path.split("?")[0]
            if path == "/v3/index.json":
                return self.send_json(200, feed.service_index())
            if not self.authorized():
                return self.send_bytes(401, b"{}")
            match = re.fullmatch(r"/v3/flat/([^/]+)/index\.json", path)
            if match:
                versions = sorted(feed.packages().get(match.group(1), {}))
                return self.send_json(200, {"versions": versions}) if versions else self.send_bytes(404, b"{}")
            match = re.fullmatch(r"/v3/flat/([^/]+)/([^/]+)/([^/]+\.nupkg)", path)
            if match:
                package = feed.packages().get(match.group(1), {}).get(match.group(2))
                if package:
                    with open(package, "rb") as f:
                        return self.send_bytes(200, f.read(), "application/octet-stream")
                return self.send_bytes(404, b"{}")
            match = re.fullmatch(r"/v3/registration/([^/]+)/index\.json", path)
            if match:
                registration = feed.registration(match.group(1))
                return self.send_json(200, registration) if registration else self.send_bytes(404, b"{}")
            match = re.fullmatch(r"/sets/([^/]+)/(set-nuget\.xml)", path)
            if match and os.path.isfile(os.path.join(feed.root, "sets", match.group(1), match.group(2))):
                with open(os.path.join(feed.root, "sets", match.group(1), match.group(2)), "rb") as f:
                    return self.send_bytes(200, f.read(), "application/xml")
            return self.send_bytes(404, b"{}")

        def do_PUT(self):
            if not self.authorized():
                return self.send_bytes(401, b"{}")
            data = self.rfile.read(int(self.headers.get("Content-Length", "0")))
            if self.path not in ("/v3/push", "/v3/push/symbolpackage"):
                return self.send_bytes(404, b"{}")
            directory = os.path.join(feed.root, "pushed")
            os.makedirs(directory, exist_ok=True)
            if self.path.endswith("symbolpackage"):
                with open(os.path.join(directory, "symbols-%d.snupkg" % len(os.listdir(directory))), "wb") as f:
                    f.write(data)
                return self.send_bytes(201, b"{}")
            temporary = os.path.join(directory, "incoming.nupkg")
            with open(temporary, "wb") as f:
                f.write(data)
            try:
                metadata = [e for e in nuspec_of(temporary) if local(e.tag) == "metadata"][0]
                fields = {local(e.tag): e.text for e in metadata}
            except (zipfile.BadZipFile, IndexError, KeyError):
                os.remove(temporary)
                return self.send_bytes(400, b"{}")
            package_id, version = fields["id"].lower(), fields["version"].lower()
            if version in feed.packages().get(package_id, {}):
                os.remove(temporary)
                return self.send_bytes(409, b"{}")
            target = os.path.join(feed.root, "flat", package_id, version)
            os.makedirs(target, exist_ok=True)
            os.replace(temporary, os.path.join(target, "%s.%s.nupkg" % (package_id, version)))
            return self.send_bytes(201, b"{}")

    return Handler


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", required=True)
    parser.add_argument("--port", type=int, default=0)
    parser.add_argument("--port-file")
    parser.add_argument("--token", default="")
    parser.add_argument("--registration-hash", action="store_true")
    args = parser.parse_args()
    token = args.token or os.environ.get("NUGET_FIXTURE_TOKEN", "")
    server = http.server.ThreadingHTTPServer(("127.0.0.1", args.port), None)
    port = server.server_address[1]
    server.RequestHandlerClass = handler_for(Feed(args.root, "http://127.0.0.1:%d" % port, args.registration_hash), token)
    if args.port_file:
        with open(args.port_file + ".tmp", "w") as f:
            f.write(str(port))
        os.replace(args.port_file + ".tmp", args.port_file)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    main()
