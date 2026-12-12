#!/bin/bash
# Tests the 'rpm' package provider of ProjectGenerator against a static RPM repository made from rpm files that the packing
# code of projects/CI/scripts/ci_rpm.sh makes (ci_rpm_pack.sh): a runtime package with a shared library, its -devel package
# with the headers, a CMake config package and the split debug symbols, and the package of the build files. The repository
# metadata is written by projects/CI/scripts/ci_rpm_repo.py (createrepo_c is not needed). The repository is read from a local
# dir and over http from a local server. Checks update, fetch, status, the package set, and that a tampered package is refused.
#
# usage: test_rpm_provider.sh
# Environment:
#   PROJECTGENERATOR_DIR  a build dir with bin/ProjectGenerator and lib/ that has the ProjectGenRpmPackages plugin
# Needs rpmbuild, rpm, rpm2cpio, cpio, gcc, readelf, objcopy, curl and python3. No root.
set -u

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SCRIPTS="${HERE}/../scripts"
: "${PROJECTGENERATOR_DIR:?set PROJECTGENERATOR_DIR}"
for tool in rpmbuild rpm rpm2cpio cpio gcc readelf objcopy strip curl python3; do
    command -v "${tool}" >/dev/null || { echo "test_rpm_provider: ${tool} is not installed, the test cannot run"; exit 2; }
done
source "${SCRIPTS}/ci_rpm_pack.sh"

WORK="$(mktemp -d)"
SERVER_PID=""
trap '[ -n "${SERVER_PID}" ] && kill "${SERVER_PID}" 2>/dev/null; rm -rf "${WORK}"' EXIT
failures=0
check()
{
    if eval "$2"; then echo "ok:     $1"; else echo "FAILED: $1"; failures=$((failures+1)); fi
}

# ---------------------------------------------------------------------------
# The packages
# ---------------------------------------------------------------------------
VERSION="0.1.0+1700000000.gabcdef012345"
RELEASE=1
REPO="${WORK}/repo"
mkdir -p "${REPO}"
cat > "${WORK}/demo.c" <<'C'
#include <stdio.h>
int gucef_demo_value( void ) { return puts( "demo" ); }
C
RUNTIME="${WORK}/tree-runtime"
mkdir -p "${RUNTIME}/opt/gucef/lib"
gcc -shared -fPIC -g -Wl,--build-id -Wl,-soname,libgucefdemo.so.0 -o "${RUNTIME}/opt/gucef/lib/libgucefdemo.so.0.1" "${WORK}/demo.c" || exit 1
ln -s libgucefdemo.so.0.1 "${RUNTIME}/opt/gucef/lib/libgucefdemo.so.0"
ln -s libgucefdemo.so.0.1 "${RUNTIME}/opt/gucef/lib/libgucefdemo.so"
rpm_split_debug "${RUNTIME}" "${WORK}/debug" || exit 1

DEVEL="${WORK}/tree-devel"
mkdir -p "${DEVEL}/opt/gucef/include/gucefdemo" "${DEVEL}/opt/gucef/lib/cmake/gucefdemo" "${DEVEL}/opt/gucef/share/gucef/modules/gucefdemo"
cp -a "${WORK}/debug/usr" "${DEVEL}/"
echo 'int gucef_demo_value( void );' > "${DEVEL}/opt/gucef/include/gucefdemo/gucefdemo.h"
echo '# CMake config of gucefdemo' > "${DEVEL}/opt/gucef/lib/cmake/gucefdemo/gucefdemoConfig.cmake"
echo '<ModuleInfoEntry><Module Name="gucefdemo" Type="SharedLibrary" Platform="All" /></ModuleInfoEntry>' \
    > "${DEVEL}/opt/gucef/share/gucef/modules/gucefdemo/ModuleInfo.xml"

FILES="${WORK}/tree-files"
mkdir -p "${FILES}/opt/gucef/share/gucef/projects/CMake"
echo '# build files' > "${FILES}/opt/gucef/share/gucef/projects/CMake/GUCEFBuildSetup.cmake"

rpm_pack "${REPO}" gucefdemo "${VERSION}" "${RELEASE}" "$(uname -m)" "${RUNTIME}" "GUCEF module gucefdemo" "" \
    $'gucefdemo-abi-1234abcd\ngucef-module(gucefdemo)' "${WORK}" || exit 1
rpm_pack "${REPO}" gucefdemo-devel "${VERSION}" "${RELEASE}" "$(uname -m)" "${DEVEL}" "GUCEF gucefdemo: headers, CMake package and debug symbols" \
    "gucefdemo = ${VERSION}-${RELEASE}"$'\n'"gucef-cmake-devel" 'gucef-module(gucefdemo)' "${WORK}" || exit 1
rpm_pack "${REPO}" gucef-cmake-devel "${VERSION}" "${RELEASE}" noarch "${FILES}" "GUCEF build files" "" "" "${WORK}" || exit 1
python3 -I "${SCRIPTS}/ci_rpm_repo.py" make-repo "${REPO}" || exit 1

check "the runtime package requires the soname of the libc by rpm" "rpm -qp --requires '${REPO}/gucefdemo-${VERSION}-${RELEASE}.$(uname -m).rpm' | grep -q 'libc.so.6'"
check "the runtime package provides its soname and its module" "rpm -qp --provides '${REPO}/gucefdemo-${VERSION}-${RELEASE}.$(uname -m).rpm' | grep -q 'libgucefdemo.so.0' && rpm -qp --provides '${REPO}/gucefdemo-${VERSION}-${RELEASE}.$(uname -m).rpm' | grep -q 'gucef-module(gucefdemo)'"
check "the library of the runtime package is stripped, the symbols are in the -devel package" "! readelf -S '${RUNTIME}/opt/gucef/lib/libgucefdemo.so.0.1' | grep -q debug_info && rpm2cpio '${REPO}/gucefdemo-devel-${VERSION}-${RELEASE}.$(uname -m).rpm' | cpio -t 2>/dev/null | grep -q 'usr/lib/debug/.build-id/.*\.debug'"
check "the repository index lists the three packages" "[ \$(python3 -I '${SCRIPTS}/ci_rpm_repo.py' index '${REPO}' | wc -l) -eq 3 ]"

# the set of what was made, as ci_rpm.sh writes it
{
    printf 'gucefdemo\t%s-%s\tgucefdemo\tfalse\n' "${VERSION}" "${RELEASE}"
    printf 'gucefdemo-devel\t%s-%s\tgucefdemo\tfalse\n' "${VERSION}" "${RELEASE}"
    printf 'gucef-cmake-devel\t%s-%s\t\tfalse\n' "${VERSION}" "${RELEASE}"
} > "${WORK}/set.tsv"
python3 -I "${SCRIPTS}/ci_rpm_repo.py" index "${REPO}" --save "${WORK}/primary.xml" > /dev/null
mkdir -p "${WORK}/sets/latest-rpm" "${WORK}/sets/42"
python3 -I "${SCRIPTS}/ci_rpm_repo.py" write-set --primary "${WORK}/primary.xml" --packages "${WORK}/set.tsv" --snapshot 42 --revision abc123 \
    --distribution rpm --out "${WORK}/sets/latest-rpm/set-rpm.xml"
check "the package set lists the checksums" "[ \$(grep -c 'Checksum=\"sha256:' '${WORK}/sets/latest-rpm/set-rpm.xml') -eq 3 ]"
cp "${WORK}/sets/latest-rpm/set-rpm.xml" "${WORK}/sets/42/set-rpm.xml"
check "a package set of packages the repository lacks is refused" "! python3 -I '${SCRIPTS}/ci_rpm_repo.py' write-set --primary '${WORK}/primary.xml' --packages <(printf 'nothere\\t1-1\\tx\\tfalse\\n') --snapshot 1 --revision a --distribution rpm --out '${WORK}/none.xml' 2>/dev/null"

# ---------------------------------------------------------------------------
# The provider: from a local dir, then over http, then from the package set
# ---------------------------------------------------------------------------
# run_feed <name> <feed attributes> <command> [set id]: a fresh packages dir with one feed requiring the module gucefdemo
run_feed()
{
    local name="$1" attributes="$2"
    export PACKAGES_DIR="${WORK}/${name}"
    rm -rf "${PACKAGES_DIR}"
    mkdir -p "${PACKAGES_DIR}"
    cat > "${PACKAGES_DIR}/PackageFeeds.xml" <<XML
<PackageFeeds>
  <Feed Name="test" Type="rpm" SourceRootVariable="GUCEF_SOURCE_DIR" ${attributes}>
    <Require Module="gucefdemo" />
  </Feed>
</PackageFeeds>
XML
    bash "${SCRIPTS}/gucef_packages.sh" "${3:-update}" ${4:-} > "${WORK}/${name}.log" 2>&1
}
export PROJECTGENERATOR_DIR

run_feed local "Url=\"${REPO}\""
check "update from a repository in a local dir succeeds" "[ \$? -eq 0 ]"
unpacked_ok()
{
    [ -e "$(find "${PACKAGES_DIR}/test" -name libgucefdemo.so.0.1 | head -n 1)" ] &&
    [ -f "$(find "${PACKAGES_DIR}/test" -path '*include/gucefdemo/gucefdemo.h' | head -n 1)" ] &&
    [ -n "$(find "${PACKAGES_DIR}/test" -name '*.debug' | head -n 1)" ] &&
    [ -f "$(find "${PACKAGES_DIR}/test" -name GUCEFBuildSetup.cmake | head -n 1)" ]
}
check "the packages the module needs are unpacked: library, headers, debug symbols and, as a dependency, the build files" "unpacked_ok"
check "the lock file pins the packages with sha256 checksums" "grep -q 'sha256:' '${PACKAGES_DIR}/Packages.lock.xml' && grep -q 'gucefdemo-devel' '${PACKAGES_DIR}/Packages.lock.xml'"
check "Packages.cmake is written" "[ -f '${PACKAGES_DIR}/Packages.cmake' ]"
check "status reports it fetched" "bash '${SCRIPTS}/gucef_packages.sh' status 2>&1 | grep -q 'fetched'"

rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
bash "${SCRIPTS}/gucef_packages.sh" fetch > "${WORK}/fetch.log" 2>&1
check "fetch restores what the lock file pins" "[ \$? -eq 0 ] && unpacked_ok"

# a package that does not match the checksum in the lock file is refused
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
cp -a "${REPO}" "${WORK}/repo-good"
printf 'tampered' >> "${REPO}/gucefdemo-${VERSION}-${RELEASE}.$(uname -m).rpm"
bash "${SCRIPTS}/gucef_packages.sh" fetch > "${WORK}/tampered.log" 2>&1
check "fetch refuses a package whose checksum does not match" "[ \$? -ne 0 ] && grep -qi 'checksum' '${WORK}/tampered.log' && [ -z \"\$(find '${PACKAGES_DIR}/test' -name libgucefdemo.so.0.1 2>/dev/null | head -n 1)\" ]"
rm -rf "${REPO}" && mv "${WORK}/repo-good" "${REPO}"

# the same repository over http
PORT="$(python3 -I -c 'import socket; s = socket.socket(); s.bind(("127.0.0.1", 0)); print(s.getsockname()[1])')"
( cd "${REPO}" && exec python3 -I -m http.server "${PORT}" --bind 127.0.0.1 > "${WORK}/http.log" 2>&1 ) &
SERVER_PID=$!
for _ in $(seq 1 50); do curl -s -o /dev/null "http://127.0.0.1:${PORT}/repodata/repomd.xml" && break; sleep 0.1; done
run_feed http "Url=\"http://127.0.0.1:${PORT}\""
check "update from a repository over http succeeds and unpacks" "[ \$? -eq 0 ] && unpacked_ok"

# a package set in front of the repository
mkdir -p "${WORK}/sets-served"
cp -a "${WORK}/sets/." "${WORK}/sets-served/"
run_feed set "Url=\"http://127.0.0.1:${PORT}\" SetUrl=\"file://${WORK}/sets-served/{set}/set-rpm.xml\" Distribution=\"rpm\""
check "update from the package set succeeds and unpacks" "[ \$? -eq 0 ] && unpacked_ok"
check "the lock file names the snapshot of the package set" "grep -q '42' '${PACKAGES_DIR}/Packages.lock.xml'"

echo "${failures} failure(s)"
[ ${failures} -eq 0 ]
