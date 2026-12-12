#!/usr/bin/env python3
# Test of purge.py against a stand-in of the package API of Forgejo: expired scratch packages of every type, Conan packages
# with '+' in the version among them, are deleted; recent ones and those of another owner are not.
import datetime
import http.server
import json
import os
import subprocess
import sys
import threading
import urllib.parse

OLD = (datetime.datetime.now(datetime.timezone.utc) - datetime.timedelta(hours=30)).strftime("%Y-%m-%dT%H:%M:%SZ")
NEW = datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")
PACKAGES = [
    {"type": "conan", "name": "gucefcore", "version": "0.1.0+1796453758.gf7eb74f2e407", "created_at": OLD},
    {"type": "conan", "name": "gucefmt", "version": "0.0.0-scratch7.gabcdef012345", "created_at": NEW},
    {"type": "debian", "name": "gucefcore", "version": "0.1.0+7.gabc", "created_at": OLD},
]
deleted = []


class Handler(http.server.BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def do_GET(self):
        page = urllib.parse.parse_qs(urllib.parse.urlparse(self.path).query).get("page", ["1"])[0]
        body = json.dumps(PACKAGES if page == "1" else []).encode()
        self.send_response(200)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_DELETE(self):
        deleted.append(urllib.parse.unquote(self.path))
        self.send_response(204)
        self.end_headers()


def main():
    server = http.server.HTTPServer(("127.0.0.1", 0), Handler)
    threading.Thread(target=server.serve_forever, daemon=True).start()
    script = os.path.join(os.path.dirname(os.path.abspath(__file__)), "purge.py")
    env = dict(os.environ, FORGEJO_URL="http://127.0.0.1:%d" % server.server_port, TOKEN="x", MAX_AGE_HOURS="24")
    # an owner that is not a scratch owner is refused
    refused = subprocess.run([sys.executable, "-I", script], env=dict(env, SCRATCH_OWNER="ci"), stdout=subprocess.PIPE, universal_newlines=True)
    assert refused.returncode != 0 and not deleted, refused.stdout
    done = subprocess.run([sys.executable, "-I", script], env=dict(env, SCRATCH_OWNER="x-scratch"), stdout=subprocess.PIPE, universal_newlines=True)
    assert done.returncode == 0, done.stdout
    assert sorted(deleted) == ["/api/v1/packages/x-scratch/conan/gucefcore/0.1.0+1796453758.gf7eb74f2e407",
                               "/api/v1/packages/x-scratch/debian/gucefcore/0.1.0+7.gabc"], deleted
    print("purge: ok")


if __name__ == "__main__":
    main()
