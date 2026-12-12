#!/bin/bash
# Tests the 'conan' package provider of ProjectGenerator against a Conan remote that holds packages made by
# projects/CI/scripts/ci_conan.sh: update, fetch, status, and that a tampered package set is refused.
#
# usage: test_conan_provider.sh
# Environment:
#   PROJECTGENERATOR_DIR  a build dir with bin/ProjectGenerator and lib/ that has the ProjectGenConanPackages plugin
#   GUCEF_FEED_URL        the Conan remote
#   GUCEF_FEED_SET_URL    where the package sets are, for example file:///dir/{set}/set-conan.xml
#   GUCEF_FEED_USER, GUCEF_FEED_TOKEN   credentials of the remote, when it needs them
#   TEST_MODULE           the module to fetch (default gucefMT)
#   conan                 Conan 2 on the path
set -u

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PACKAGES_SCRIPT="${HERE}/../scripts/gucef_packages.sh"
MODULE="${TEST_MODULE:-gucefMT}"
: "${PROJECTGENERATOR_DIR:?set PROJECTGENERATOR_DIR}" "${GUCEF_FEED_URL:?set GUCEF_FEED_URL}" "${GUCEF_FEED_SET_URL:?set GUCEF_FEED_SET_URL}"

WORK="$(mktemp -d)"
trap 'rm -rf "${WORK}"' EXIT
export PACKAGES_DIR="${WORK}/external"
mkdir -p "${PACKAGES_DIR}"
cat > "${PACKAGES_DIR}/PackageFeeds.xml" <<XML
<PackageFeeds>
  <Feed Name="test" Type="conan" SourceRootVariable="GUCEF_SOURCE_DIR" Remote="test-feed"
        Url="\$ENVVAR:GUCEF_FEED_URL\$" SetUrl="\$ENVVAR:GUCEF_FEED_SET_URL\$"
        User="\$ENVVAR:GUCEF_FEED_USER\$" TokenEnvVar="GUCEF_FEED_TOKEN">
    <Require Module="${MODULE}" />
  </Feed>
</PackageFeeds>
XML

failures=0
check()
{
    if eval "$2"; then echo "ok:     $1"; else echo "FAILED: $1"; failures=$((failures+1)); fi
}

bash "${PACKAGES_SCRIPT}" update > "${WORK}/update.log" 2>&1
check "update succeeds" "[ \$? -eq 0 ]"
check "the lock file pins packages with conan checksums" "grep -q 'conan-prev:' '${PACKAGES_DIR}/Packages.lock.xml'"
check "the module and what it needs are unpacked" "[ -d '${PACKAGES_DIR}/test/prefix/conan/share/gucef/modules/${MODULE}' ] && [ -d '${PACKAGES_DIR}/test/prefix/conan/lib/cmake' ]"
check "gucefHeaders came along as dependency" "[ -d '${PACKAGES_DIR}/test/prefix/conan/share/gucef/modules/gucefHeaders' ]"
check "Packages.cmake points at the prefix" "grep -q 'prefix/conan' '${PACKAGES_DIR}/Packages.cmake'"
check "status reports it fetched" "bash '${PACKAGES_SCRIPT}' status 2>&1 | grep -q 'fetched'"

# fetch gets back what is removed
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/fetch.log" 2>&1
check "fetch restores what the lock file pins" "[ \$? -eq 0 ] && [ -d '${PACKAGES_DIR}/test/prefix/conan/lib/cmake' ]"

# a lock file with another package revision is refused: the checksum names the revision that has to be in the archive
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
sed -i 's/conan-prev:\([0-9a-f]\{6\}\)/conan-prev:ffffff/' "${PACKAGES_DIR}/Packages.lock.xml"
bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/tampered.log" 2>&1
check "fetch refuses a package whose checksum does not belong to its location" "[ \$? -ne 0 ] && [ ! -d '${PACKAGES_DIR}/test/prefix/conan/lib/cmake' ]"

echo "${failures} failure(s)"
[ ${failures} -eq 0 ]
