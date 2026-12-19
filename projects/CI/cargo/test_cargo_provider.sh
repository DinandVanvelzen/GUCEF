#!/bin/bash
# Tests the 'cargo' package provider of ProjectGenerator against a registry of static files with the sparse layout, served
# by python3 -m http.server on the loopback address. The registry holds crates made by projects/CI/scripts/ci_cargo_tools.py
# the way ci_cargo.sh makes them. It checks: the crate layout, the registry files, the publish request, update, fetch,
# status, and that a changed crate and a changed checksum are refused. No root, no network, no Rust toolchain.
#
# usage: test_cargo_provider.sh
# Environment:
#   PROJECTGENERATOR_DIR  a build dir with bin/ProjectGenerator and lib/ that has the ProjectGenCargoPackages plugin
#                         (default: GUCEF_HOME/common/bin/CBNINJA_ProjectGenerator)
#   TEST_PORT             port of the registry (default 38765), TEST_API_PORT the one of the publish API (default 38766)
set -u

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SCRIPTS="${HERE}/../scripts"
TOOLS="${SCRIPTS}/ci_cargo_tools.py"
PACKAGES_SCRIPT="${SCRIPTS}/gucef_packages.sh"
PORT="${TEST_PORT:-38765}"
API_PORT="${TEST_API_PORT:-38766}"
export PROJECTGENERATOR_DIR="${PROJECTGENERATOR_DIR:-${GUCEF_HOME:-${HERE}/../../..}/common/bin/CBNINJA_ProjectGenerator}"
for tool in tar curl python3; do
    command -v "${tool}" >/dev/null || { echo "test_cargo_provider: ${tool} is not installed, the test cannot run"; exit 2; }
done
ls "${PROJECTGENERATOR_DIR}"/lib/libProjectGenCargoPackages*.so >/dev/null 2>&1 \
    || { echo "${PROJECTGENERATOR_DIR} has no ProjectGenCargoPackages plugin: set PROJECTGENERATOR_DIR"; exit 2; }

WORK="$(mktemp -d)"
SERVERS=()
cleanup()
{
    for pid in "${SERVERS[@]}"; do kill "${pid}" 2>/dev/null; done
    rm -rf "${WORK}"
}
trap cleanup EXIT

failures=0
check()
{
    if eval "$2"; then echo "ok:     $1"; else echo "FAILED: $1"; failures=$((failures+1)); fi
}

# ---------------------------------------------------------------------------
# Two crates: the build files and a shared library with a CMake package
# ---------------------------------------------------------------------------
mkdir -p "${WORK}/tree-demo/include/gucefDemo" "${WORK}/tree-demo/lib/cmake/gucefDemo" "${WORK}/tree-demo/share/gucef/modules/gucefDemo" \
         "${WORK}/tree-files/share/gucef/projects/CMake"
echo '/* header */' > "${WORK}/tree-demo/include/gucefDemo/demo.h"
echo 'not a library' > "${WORK}/tree-demo/lib/libgucefDemo.so.0.1.0"
ln -s libgucefDemo.so.0.1.0 "${WORK}/tree-demo/lib/libgucefDemo.so"
echo '# cmake package' > "${WORK}/tree-demo/lib/cmake/gucefDemo/gucefDemoConfig.cmake"
echo '<ModuleInfoEntry><Module Name="gucefDemo" Type="SharedLibrary" Platform="All" /></ModuleInfoEntry>' > "${WORK}/tree-demo/share/gucef/modules/gucefDemo/ModuleInfo.xml"
echo '# build files' > "${WORK}/tree-files/share/gucef/projects/CMake/GUCEFBuildSetup.cmake"

python3 -I "${TOOLS}" crate --tree "${WORK}/tree-files" --name gucef-cmake-dev --version 0.1.1700000000 --module gucef-cmake-dev \
    --kind files --out "${WORK}/crates" --revision abcdef0 > /dev/null
python3 -I "${TOOLS}" crate --tree "${WORK}/tree-demo" --name gucefdemo --version 0.1.1700000001 --module gucefDemo --kind shared \
    --out "${WORK}/crates" --revision abcdef0 --lib-names gucefDemo --requires gucef-cmake-dev=0.1.1700000000 > /dev/null
check "a crate is made" "[ -f '${WORK}/crates/gucefdemo-0.1.1700000001.crate' ]"
check "the crate has the layout of an install tree below name-version/" \
    "tar -tzf '${WORK}/crates/gucefdemo-0.1.1700000001.crate' | grep -qx 'gucefdemo-0.1.1700000001/lib/cmake/gucefDemo/gucefDemoConfig.cmake' &&
     tar -tzf '${WORK}/crates/gucefdemo-0.1.1700000001.crate' | grep -qx 'gucefdemo-0.1.1700000001/Cargo.toml'"
check "the manifest lists the dirs it carries in include and has the gucef metadata" \
    "tar -xzOf '${WORK}/crates/gucefdemo-0.1.1700000001.crate' gucefdemo-0.1.1700000001/Cargo.toml | grep -q 'include = .*\"lib/\*\*\"' &&
     tar -xzOf '${WORK}/crates/gucefdemo-0.1.1700000001.crate' gucefdemo-0.1.1700000001/Cargo.toml | grep -q 'cmake-prefix = '"
python3 -I "${TOOLS}" crate --tree "${WORK}/tree-demo" --name gucefdemo --version 0.1.1700000001 --module gucefDemo --kind shared \
    --out "${WORK}/crates-again" --revision abcdef0 --lib-names gucefDemo --requires gucef-cmake-dev=0.1.1700000000 > /dev/null
check "the same tree gives the same crate" "cmp -s '${WORK}/crates/gucefdemo-0.1.1700000001.crate' '${WORK}/crates-again/gucefdemo-0.1.1700000001.crate'"

# ---------------------------------------------------------------------------
# The publish request, against a server that checks the body
# ---------------------------------------------------------------------------
cat > "${WORK}/api_server.py" <<'PY'
import http.server, json, struct, sys
seen = set()
class Handler(http.server.BaseHTTPRequestHandler):
    def do_PUT(self):
        body = self.rfile.read(int(self.headers["Content-Length"]))
        ok = self.path == "/api/v1/crates/new" and self.headers.get("Authorization") == "token secret-test-token"
        if ok:
            size, = struct.unpack("<I", body[:4])
            meta = json.loads(body[4:4 + size])
            crate_size, = struct.unpack("<I", body[4 + size:8 + size])
            ok = len(body) == 8 + size + crate_size and meta["name"] and meta["vers"] and body[8 + size:10 + size] == b"\x1f\x8b"
        key = body[:200]
        if not ok:
            self.send_response(401)
        elif key in seen:
            self.send_response(409)
        else:
            seen.add(key)
            self.send_response(200)
        self.send_header("Content-Length", "0")
        self.end_headers()
    def log_message(self, *args):
        pass
http.server.HTTPServer(("127.0.0.1", int(sys.argv[1])), Handler).serve_forever()
PY
python3 -I "${WORK}/api_server.py" "${API_PORT}" &
SERVERS+=( $! )
printf 'Authorization: token secret-test-token\n' > "${WORK}/header"
sleep 1
python3 -I "${TOOLS}" publish --crates "${WORK}/crates" --api "http://127.0.0.1:${API_PORT}" --header-file "${WORK}/header" > "${WORK}/publish.log"
check "every crate is published with the token as header" "[ \$? -eq 0 ] && [ \$(grep -c 'published' '${WORK}/publish.log') -eq 2 ]"
python3 -I "${TOOLS}" publish --crates "${WORK}/crates" --api "http://127.0.0.1:${API_PORT}" --header-file "${WORK}/header" > "${WORK}/publish2.log"
check "publishing a version again is reported as existing" "[ \$(grep -c 'exists' '${WORK}/publish2.log') -eq 2 ]"
python3 -I "${TOOLS}" publish --crates "${WORK}/crates" --api "http://127.0.0.1:${API_PORT}" > "${WORK}/publish3.log" 2>&1
check "publishing without the token fails" "[ \$? -ne 0 ]"

# ---------------------------------------------------------------------------
# The registry of static files, served over http
# ---------------------------------------------------------------------------
python3 -I "${TOOLS}" registry --crates "${WORK}/crates" --out "${WORK}/registry" --dl "http://127.0.0.1:${PORT}"
check "the registry has config.json, index files by prefix and the crates" \
    "[ -f '${WORK}/registry/config.json' ] && [ -f '${WORK}/registry/gu/ce/gucefdemo' ] && [ -f '${WORK}/registry/gu/ce/gucef-cmake-dev' ] && [ -f '${WORK}/registry/crates/gucefdemo-0.1.1700000001.crate' ]"
check "the index line has the checksum of the crate" \
    "grep -q \"\$(sha256sum '${WORK}/registry/crates/gucefdemo-0.1.1700000001.crate' | cut -d' ' -f1)\" '${WORK}/registry/gu/ce/gucefdemo'"
( cd "${WORK}/registry" && exec python3 -I -m http.server "${PORT}" --bind 127.0.0.1 > "${WORK}/http.log" 2>&1 ) &
SERVERS+=( $! )
sleep 1
python3 -I "${TOOLS}" have --index "http://127.0.0.1:${PORT}" --name gucefdemo --version 0.1.1700000001
check "the index of the registry has the version" "[ \$? -eq 0 ]"
python3 -I "${TOOLS}" have --index "http://127.0.0.1:${PORT}" --name gucefdemo --version 0.1.1
check "and not a version it lacks" "[ \$? -eq 1 ]"

# ---------------------------------------------------------------------------
# ProjectGenerator takes the crates through the cargo provider
# ---------------------------------------------------------------------------
export PACKAGES_DIR="${WORK}/external"
mkdir -p "${PACKAGES_DIR}"
cat > "${PACKAGES_DIR}/PackageFeeds.xml" <<XML
<PackageFeeds>
  <Feed Name="test" Type="cargo" SourceRootVariable="GUCEF_SOURCE_DIR" Url="sparse+http://127.0.0.1:${PORT}">
    <Require Module="gucefDemo" />
  </Feed>
</PackageFeeds>
XML

bash "${PACKAGES_SCRIPT}" update > "${WORK}/update.log" 2>&1
check "update succeeds" "[ \$? -eq 0 ]"
check "the lock file pins the crates with sha256 checksums and the module" \
    "grep -q 'Name=\"gucefdemo\" Version=\"0.1.1700000001\".*Checksum=\"sha256:[0-9a-f]\{64\}\".*Modules=\"gucefDemo\"' '${PACKAGES_DIR}/Packages.lock.xml' &&
     grep -q 'Name=\"gucef-cmake-dev\"' '${PACKAGES_DIR}/Packages.lock.xml'"
check "the crates are unpacked, each in its own folder" \
    "[ -f '${PACKAGES_DIR}/test/prefix/gucefdemo-0.1.1700000001/lib/cmake/gucefDemo/gucefDemoConfig.cmake' ] && [ -f '${PACKAGES_DIR}/test/prefix/gucef-cmake-dev-0.1.1700000000/Cargo.toml' ]"
check "the module definition came along for the generator" "[ -f '${PACKAGES_DIR}/test/modules/gucefDemo/ModuleInfo.xml' ]"
check "Packages.cmake points at the unpacked crate" "grep -q 'gucefdemo-0.1.1700000001' '${PACKAGES_DIR}/Packages.cmake'"
check "status reports it fetched" "bash '${PACKAGES_SCRIPT}' status 2>&1 | grep -q 'fetched'"
check "the registry was read as the sparse protocol says" "grep -q 'GET /config.json' '${WORK}/http.log' && grep -q 'GET /gu/ce/gucefdemo' '${WORK}/http.log'"

# fetch gets back what is removed
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/fetch.log" 2>&1
check "fetch restores what the lock file pins" "[ \$? -eq 0 ] && [ -f '${PACKAGES_DIR}/test/prefix/gucefdemo-0.1.1700000001/Cargo.toml' ]"

# a crate that is not the one that was locked is refused
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
cp "${WORK}/registry/crates/gucefdemo-0.1.1700000001.crate" "${WORK}/original.crate"
printf 'tampered' >> "${WORK}/registry/crates/gucefdemo-0.1.1700000001.crate"
bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/tampered.log" 2>&1
check "fetch refuses a crate whose checksum is not the locked one" "[ \$? -ne 0 ] && [ ! -d '${PACKAGES_DIR}/test/prefix/gucefdemo-0.1.1700000001' ] && grep -qi 'checksum' '${WORK}/tampered.log'"
cp "${WORK}/original.crate" "${WORK}/registry/crates/gucefdemo-0.1.1700000001.crate"

# a lock file with another checksum is refused as well
sed -i 's/sha256:[0-9a-f]\{6\}/sha256:ffffff/' "${PACKAGES_DIR}/Packages.lock.xml"
bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/lock.log" 2>&1
check "fetch refuses a lock with another checksum" "[ \$? -ne 0 ] && [ ! -d '${PACKAGES_DIR}/test/prefix/gucefdemo-0.1.1700000001' ]"

echo "${failures} failure(s)"
[ ${failures} -eq 0 ]
