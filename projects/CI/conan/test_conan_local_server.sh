#!/bin/bash
# Tests the 'conan' package provider of ProjectGenerator against a Conan 2 server (conan_server) that runs on the loopback
# address of this machine. Two small packages are made with conan, uploaded, and listed in a package set by
# projects/CI/scripts/ci_package_set.py the way ci_conan.sh does it (the recipe and package revisions come from
# ci_conan_tools.py), then test_conan_provider.sh runs against them: update, fetch, status, and a tampered set is refused.
# No root. conan and conan_server come from the path, or are installed in a venv (projects/CI/packages/ensure_conan.sh;
# pypi.org is needed for that once).
#
# usage: test_conan_local_server.sh
# Environment:
#   PROJECTGENERATOR_DIR  a build dir with bin/ProjectGenerator and lib/ that has the ProjectGenConanPackages plugin
#                         (default: GUCEF_HOME/common/bin/CBNINJA_ProjectGenerator)
#   CONAN_VENV            where conan is installed when it is not on the path (default ~/.cache/gucef-ci/conan-venv)
#   KEEP_WORK=1           keeps the temporary dir
# Exit code 2: the test could not run (conan is not available).
set -u

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SCRIPTS="${HERE}/../scripts"
export PROJECTGENERATOR_DIR="${PROJECTGENERATOR_DIR:-${GUCEF_HOME:-${HERE}/../../..}/common/bin/CBNINJA_ProjectGenerator}"
ls "${PROJECTGENERATOR_DIR}"/lib/libProjectGenConanPackages*.so >/dev/null 2>&1 \
    || { echo "${PROJECTGENERATOR_DIR} has no ProjectGenConanPackages plugin: set PROJECTGENERATOR_DIR"; exit 2; }
source "${HERE}/../packages/ensure_conan.sh"
ensure_conan "${CONAN_VENV:-${HOME}/.cache/gucef-ci/conan-venv}" || { echo "test_conan_local_server: conan and conan_server are not available"; exit 2; }

WORK="$(mktemp -d)"
SERVER_PID=""
cleanup()
{
    [ -n "${SERVER_PID}" ] && kill "${SERVER_PID}" 2>/dev/null
    if [ -n "${KEEP_WORK:-}" ]; then echo "kept: ${WORK}"; else rm -rf "${WORK}"; fi
}
trap cleanup EXIT
failures=0
check()
{
    if eval "$2"; then echo "ok:     $1"; else echo "FAILED: $1"; failures=$((failures+1)); fi
}

# ---------------------------------------------------------------------------
# The server: its own dir, a free port and a user with a password made for this run
# ---------------------------------------------------------------------------
PORT="$(python3 -I -c 'import socket; s = socket.socket(); s.bind(("127.0.0.1", 0)); print(s.getsockname()[1])')"
PASSWORD="$(python3 -I -c 'import secrets; print(secrets.token_hex(12))')"
SERVER_DIR="${WORK}/server"
( timeout 10 conan_server -d "${SERVER_DIR}" > "${WORK}/server-init.log" 2>&1 || true )
[ -f "${SERVER_DIR}/server.conf" ] || { echo "conan_server wrote no server.conf"; cat "${WORK}/server-init.log"; exit 1; }
sed -i -e "s/^port: .*/port: ${PORT}/" -e "s/^host_name: .*/host_name: 127.0.0.1/" -e "s/^demo: demo\$/tester: ${PASSWORD}/" "${SERVER_DIR}/server.conf"
sed -i 's|^\[write_permissions\]$|[write_permissions]\n*/*@*/*: tester|' "${SERVER_DIR}/server.conf"
grep -q "^tester: " "${SERVER_DIR}/server.conf" || { echo "the user could not be set in server.conf"; exit 1; }
conan_server -d "${SERVER_DIR}" > "${WORK}/server.log" 2>&1 &
SERVER_PID=$!
for _ in $(seq 1 100); do curl -s -o /dev/null "http://127.0.0.1:${PORT}/v2/ping" && break; sleep 0.1; done
FEED_URL="http://127.0.0.1:${PORT}"
check "the Conan server answers" "curl -s -o /dev/null -w '%{http_code}' ${FEED_URL}/v2/ping | grep -q 200"

# ---------------------------------------------------------------------------
# Two packages that have the layout of the install tree of a GUCEF module
# ---------------------------------------------------------------------------
export CONAN_HOME="${WORK}/client"
export CONAN_NON_INTERACTIVE=1
conan profile detect --force > "${WORK}/profile.log" 2>&1 || { cat "${WORK}/profile.log"; exit 1; }
conan remote remove conancenter > /dev/null 2>&1
conan remote add local-test "${FEED_URL}" > /dev/null || exit 1
export CONAN_LOGIN_USERNAME_LOCAL_TEST="tester" CONAN_PASSWORD_LOCAL_TEST="${PASSWORD}"

VERSION="0.1.0+1700000000.gabcdef012345"
make_recipe()
{
    local dir="$1" name="$2" requires="$3"
    mkdir -p "${dir}"
    cat > "${dir}/conanfile.py" <<PY
from conan import ConanFile
from conan.tools.files import copy
import os


class Recipe(ConanFile):
    name = "${name}"
    package_type = "unknown"
    exports_sources = "tree/*"
    ${requires}

    def package(self):
        copy(self, "*", src=os.path.join(self.source_folder, "tree"), dst=self.package_folder)
PY
}
# gucefdemo: a library, its CMake package and its module definition; gucefheaders: what it needs
make_recipe "${WORK}/headers" gucefheaders ""
mkdir -p "${WORK}/headers/tree/lib/cmake/gucefHeaders" "${WORK}/headers/tree/share/gucef/modules/gucefHeaders"
echo '# CMake config of gucefHeaders' > "${WORK}/headers/tree/lib/cmake/gucefHeaders/gucefHeadersConfig.cmake"
echo '<ModuleInfoEntry><Module Name="gucefHeaders" Type="HeaderIncludeLocation" Platform="All" /></ModuleInfoEntry>' \
    > "${WORK}/headers/tree/share/gucef/modules/gucefHeaders/ModuleInfo.xml"
make_recipe "${WORK}/demo" gucefdemo "requires = 'gucefheaders/${VERSION}'"
mkdir -p "${WORK}/demo/tree/lib/cmake/gucefdemo" "${WORK}/demo/tree/share/gucef/modules/gucefdemo"
echo "demo library" > "${WORK}/demo/tree/lib/libgucefdemo.so.0.1"
echo '# CMake config of gucefdemo' > "${WORK}/demo/tree/lib/cmake/gucefdemo/gucefdemoConfig.cmake"
echo '<ModuleInfoEntry><Module Name="gucefdemo" Type="SharedLibrary" Platform="All" /></ModuleInfoEntry>' \
    > "${WORK}/demo/tree/share/gucef/modules/gucefdemo/ModuleInfo.xml"

: > "${WORK}/revisions.tsv"
: > "${WORK}/set.tsv"
for package in gucefheaders gucefdemo; do
    dir="${WORK}/demo"; [ "${package}" = "gucefheaders" ] && dir="${WORK}/headers"
    module="${package}"; [ "${package}" = "gucefheaders" ] && module="gucefHeaders"
    if conan create "${dir}" --version "${VERSION}" -r local-test -f json > "${WORK}/create-${package}.json" 2> "${WORK}/create-${package}.log"; then
        line="$(python3 -I "${SCRIPTS}/ci_conan_tools.py" binary --json "${WORK}/create-${package}.json" --name "${package}")"
        check "conan create reports ${package} with recipe revision, package id and package revision" \
            "[ \$(echo '${line}' | cut -f2-4 | tr -cd '\t' | wc -c) -eq 2 ] && [ -n \"\$(echo '${line}' | cut -f4)\" ]"
        reference="${package}/${VERSION}#$(echo "${line}" | cut -f2):$(echo "${line}" | cut -f3)#$(echo "${line}" | cut -f4)"
        check "${package} is uploaded to the server" "conan upload '${reference}' -r local-test -c > '${WORK}/upload-${package}.log' 2>&1"
        depends=""; [ "${package}" = "gucefdemo" ] && depends="gucefheaders"
        printf '%s\t%s\t%s\t%s\t%s\t%s\n' "${package}" "${VERSION}" "$(echo "${line}" | cut -f2)" "$(echo "${line}" | cut -f3)" "$(echo "${line}" | cut -f4)" "${depends}" >> "${WORK}/revisions.tsv"
        printf '%s\t%s\t%s\tfalse\n' "${package}" "${VERSION}" "${module}" >> "${WORK}/set.tsv"
    else
        tail -n 20 "${WORK}/create-${package}.log"
        check "conan create of ${package}" "false"
    fi
done
mkdir -p "${WORK}/sets/latest-conan"
python3 -I "${SCRIPTS}/ci_package_set.py" write-conan --revisions "${WORK}/revisions.tsv" --packages "${WORK}/set.tsv" \
    --snapshot 7 --revision abc123 --out "${WORK}/sets/latest-conan/set-conan.xml"
check "the package set names both packages with conan-prev checksums" "[ \$(grep -c 'conan-prev:' '${WORK}/sets/latest-conan/set-conan.xml') -eq 2 ]"

# ---------------------------------------------------------------------------
# The provider, against that server
# ---------------------------------------------------------------------------
export GUCEF_FEED_URL="${FEED_URL}"
export GUCEF_FEED_SET_URL="file://${WORK}/sets/{set}/set-conan.xml"
export GUCEF_FEED_USER="tester"
export GUCEF_FEED_TOKEN="${PASSWORD}"
export TEST_MODULE="gucefdemo"
bash "${HERE}/test_conan_provider.sh" 2>&1 | sed 's/^/    provider: /'
status=${PIPESTATUS[0]}
check "test_conan_provider.sh passes against the local server" "[ ${status} -eq 0 ]"

echo "${failures} failure(s)"
[ ${failures} -eq 0 ]
