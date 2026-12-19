#!/bin/bash
# Tests the 'debian' package provider of ProjectGenerator against an apt repository made here with dpkg-deb and
# dpkg-scanpackages, packages laid out as ci_deb.sh makes them: a runtime package with a library, its -dev package with the
# headers, the CMake config package and the module definition, and the package of the build files. The repository is read
# from a local dir and over http from a local server, and through a package set manifest made by ci_package_set.py. Checks
# update, fetch and status, and that a tampered package is refused. No root, no network.
#
# usage: test_deb_provider.sh
# Environment:
#   PROJECTGENERATOR_DIR  a build dir with bin/ProjectGenerator and lib/ that has the ProjectGenDebianPackages plugin
#                         (default: GUCEF_HOME/common/bin/CBNINJA_ProjectGenerator)
#   KEEP_WORK=1           keeps the temporary dir
# Needs dpkg-deb, dpkg-scanpackages, dpkg, curl and python3.
set -u

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SCRIPTS="${HERE}/../scripts"
export PROJECTGENERATOR_DIR="${PROJECTGENERATOR_DIR:-${GUCEF_HOME:-${HERE}/../../..}/common/bin/CBNINJA_ProjectGenerator}"
for tool in dpkg-deb dpkg-scanpackages dpkg curl python3; do
    command -v "${tool}" >/dev/null || { echo "test_deb_provider: ${tool} is not installed, the test cannot run"; exit 2; }
done
ls "${PROJECTGENERATOR_DIR}"/lib/libProjectGenDebianPackages*.so >/dev/null 2>&1 \
    || { echo "${PROJECTGENERATOR_DIR} has no ProjectGenDebianPackages plugin: set PROJECTGENERATOR_DIR"; exit 2; }

WORK="$(mktemp -d)"
# the package trees below are made under a set-group-ID directory, as under /tmp of a CI job container
chmod g+s "${WORK}"
REPO_ROOT="$(cd "${HERE}/../../.." && pwd)"
source "${SCRIPTS}/ci_package_common.sh"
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
# The packages and the apt repository
# ---------------------------------------------------------------------------
VERSION="0.1.0+1700000000.gabcdef012345"
DIST="testdist"
ARCH="amd64"
REPO="${WORK}/repo"
mkdir -p "${REPO}/pool" "${REPO}/dists/${DIST}/main/binary-${ARCH}"

# make_deb <name> <tree> <depends> <provides> <modules>
make_deb()
{
    local name="$1" tree="$2" depends="$3" provides="$4" modules="$5"
    mkdir -p "${tree}/DEBIAN"
    {
        echo "Package: ${name}"
        echo "Version: ${VERSION}"
        echo "Architecture: ${ARCH}"
        echo "Maintainer: GUCEF test <test@example.invalid>"
        echo "Description: test package ${name}"
        [ -n "${depends}" ] && echo "Depends: ${depends}"
        [ -n "${provides}" ] && echo "Provides: ${provides}"
        [ -n "${modules}" ] && echo "Gucef-Modules: ${modules}"
    } > "${tree}/DEBIAN/control"
    ci_deb_tree_modes "${tree}"
    dpkg-deb --root-owner-group -Zgzip --build "${tree}" "${REPO}/pool/${name}_${VERSION}_${ARCH}.deb" > /dev/null
}

RUNTIME="${WORK}/tree-runtime"
mkdir -p "${RUNTIME}/opt/gucef/lib"
echo "demo library" > "${RUNTIME}/opt/gucef/lib/libgucefdemo.so.0.1"
ln -s libgucefdemo.so.0.1 "${RUNTIME}/opt/gucef/lib/libgucefdemo.so.0"
ln -s libgucefdemo.so.0.1 "${RUNTIME}/opt/gucef/lib/libgucefdemo.so"
DEVEL="${WORK}/tree-devel"
mkdir -p "${DEVEL}/opt/gucef/include/gucefdemo" "${DEVEL}/opt/gucef/lib/cmake/gucefdemo" \
         "${DEVEL}/opt/gucef/share/gucef/modules/gucefdemo" "${DEVEL}/usr/lib/debug/.build-id/ab"
echo 'int gucef_demo_value( void );' > "${DEVEL}/opt/gucef/include/gucefdemo/gucefdemo.h"
echo '# CMake config of gucefdemo' > "${DEVEL}/opt/gucef/lib/cmake/gucefdemo/gucefdemoConfig.cmake"
echo '<ModuleInfoEntry><Module Name="gucefdemo" Type="SharedLibrary" Platform="All" /></ModuleInfoEntry>' \
    > "${DEVEL}/opt/gucef/share/gucef/modules/gucefdemo/ModuleInfo.xml"
echo "debug symbols" > "${DEVEL}/usr/lib/debug/.build-id/ab/cdef.debug"
FILES="${WORK}/tree-files"
mkdir -p "${FILES}/opt/gucef/share/gucef/projects/CMake"
echo '# build files' > "${FILES}/opt/gucef/share/gucef/projects/CMake/GUCEFBuildSetup.cmake"

make_deb gucefdemo "${RUNTIME}" "libc6" "gucefdemo-abi-1234abcd" "gucefdemo" || exit 1
make_deb gucefdemo-dev "${DEVEL}" "gucefdemo (= ${VERSION}), gucef-cmake-dev" "" "gucefdemo" || exit 1
make_deb gucef-cmake-dev "${FILES}" "" "" "" || exit 1
( cd "${REPO}" && dpkg-scanpackages --multiversion pool /dev/null > "dists/${DIST}/main/binary-${ARCH}/Packages" 2> "${WORK}/scan.log" ) || { cat "${WORK}/scan.log"; exit 1; }
check "the index lists the three packages with checksums and module names" \
    "[ \$(grep -c '^SHA256:' '${REPO}/dists/${DIST}/main/binary-${ARCH}/Packages') -eq 3 ] && [ \$(grep -c '^Gucef-Modules: gucefdemo' '${REPO}/dists/${DIST}/main/binary-${ARCH}/Packages') -eq 2 ]"

# the package set of what was made, as ci_deb.sh writes it
{
    printf 'gucefdemo\t%s\tgucefdemo\tfalse\n' "${VERSION}"
    printf 'gucefdemo-dev\t%s\tgucefdemo\tfalse\n' "${VERSION}"
    printf 'gucef-cmake-dev\t%s\t\tfalse\n' "${VERSION}"
} > "${WORK}/set.tsv"
mkdir -p "${WORK}/sets/latest-${DIST}" "${WORK}/sets/42"
python3 -I "${SCRIPTS}/ci_package_set.py" write --index "${REPO}/dists/${DIST}/main/binary-${ARCH}/Packages" --packages "${WORK}/set.tsv" \
    --snapshot 42 --revision abc123 --distribution "${DIST}" --out "${WORK}/sets/latest-${DIST}/set.xml"
cp "${WORK}/sets/latest-${DIST}/set.xml" "${WORK}/sets/42/set.xml"
check "the package set lists the checksums" "[ \$(grep -c 'Checksum=\"sha256:' '${WORK}/sets/latest-${DIST}/set.xml') -eq 3 ]"

# ---------------------------------------------------------------------------
# The provider: from a local dir, over http, and from the package set
# ---------------------------------------------------------------------------
# run_feed <name> <feed attributes> [command] [set id]: a fresh packages dir with one feed requiring the module gucefdemo
run_feed()
{
    local name="$1" attributes="$2"
    export PACKAGES_DIR="${WORK}/${name}"
    rm -rf "${PACKAGES_DIR}"
    mkdir -p "${PACKAGES_DIR}"
    cat > "${PACKAGES_DIR}/PackageFeeds.xml" <<XML
<PackageFeeds>
  <Feed Name="test" Type="debian" SourceRootVariable="GUCEF_SOURCE_DIR" Distribution="${DIST}" Component="main" Architecture="${ARCH}" ${attributes}>
    <Require Module="gucefdemo" />
  </Feed>
</PackageFeeds>
XML
    bash "${SCRIPTS}/gucef_packages.sh" "${3:-update}" ${4:-} > "${WORK}/${name}.log" 2>&1
}
unpacked_ok()
{
    [ -e "$(find "${PACKAGES_DIR}/test" -name libgucefdemo.so.0.1 | head -n 1)" ] &&
    [ -f "$(find "${PACKAGES_DIR}/test" -path '*include/gucefdemo/gucefdemo.h' | head -n 1)" ] &&
    [ -n "$(find "${PACKAGES_DIR}/test" -name '*.debug' | head -n 1)" ] &&
    [ -f "$(find "${PACKAGES_DIR}/test" -name GUCEFBuildSetup.cmake | head -n 1)" ]
}

run_feed local "Url=\"${REPO}\""
check "update from a repository in a local dir succeeds" "[ \$? -eq 0 ]"
check "the packages the module needs are unpacked: library, headers, debug symbols and, as a dependency, the build files" "unpacked_ok"
check "the lock file pins the packages with sha256 checksums" "grep -q 'sha256:' '${PACKAGES_DIR}/Packages.lock.xml' && grep -q 'gucefdemo-dev' '${PACKAGES_DIR}/Packages.lock.xml'"
check "Packages.cmake is written" "[ -f '${PACKAGES_DIR}/Packages.cmake' ]"
check "status reports it fetched" "bash '${SCRIPTS}/gucef_packages.sh' status 2>&1 | grep -q 'fetched'"

rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
bash "${SCRIPTS}/gucef_packages.sh" fetch > "${WORK}/fetch.log" 2>&1
check "fetch restores what the lock file pins" "[ \$? -eq 0 ] && unpacked_ok"

# a package that does not match the checksum in the lock file is refused
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
cp -a "${REPO}" "${WORK}/repo-good"
printf 'tampered' >> "${REPO}/pool/gucefdemo_${VERSION}_${ARCH}.deb"
bash "${SCRIPTS}/gucef_packages.sh" fetch > "${WORK}/tampered.log" 2>&1
check "fetch refuses a package whose checksum does not match" "[ \$? -ne 0 ] && grep -qi 'checksum' '${WORK}/tampered.log' && [ -z \"\$(find '${PACKAGES_DIR}/test' -name libgucefdemo.so.0.1 2>/dev/null | head -n 1)\" ]"
rm -rf "${REPO}" && mv "${WORK}/repo-good" "${REPO}"

PORT="$(python3 -I -c 'import socket; s = socket.socket(); s.bind(("127.0.0.1", 0)); print(s.getsockname()[1])')"
( cd "${REPO}" && exec python3 -I -m http.server "${PORT}" --bind 127.0.0.1 > "${WORK}/http.log" 2>&1 ) &
SERVER_PID=$!
for _ in $(seq 1 50); do curl -s -o /dev/null "http://127.0.0.1:${PORT}/dists/${DIST}/main/binary-${ARCH}/Packages" && break; sleep 0.1; done
run_feed http "Url=\"http://127.0.0.1:${PORT}\""
check "update from a repository over http succeeds and unpacks" "[ \$? -eq 0 ] && unpacked_ok"

mkdir -p "${WORK}/sets-served"
cp -a "${WORK}/sets/." "${WORK}/sets-served/"
run_feed set "Url=\"http://127.0.0.1:${PORT}\" SetUrl=\"file://${WORK}/sets-served/{set}/set.xml\""
check "update from the package set succeeds and unpacks" "[ \$? -eq 0 ] && unpacked_ok"
check "the lock file names the snapshot of the package set" "grep -q '42' '${PACKAGES_DIR}/Packages.lock.xml'"

echo "${failures} failure(s)"
[ ${failures} -eq 0 ]
