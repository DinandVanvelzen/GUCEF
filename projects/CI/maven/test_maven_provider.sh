#!/bin/bash
# Tests the 'maven' package provider of ProjectGenerator against a Maven repository of static files that runs on the
# loopback address (python3 http.server). The repository holds an .aar with a prefab package, the way Google Maven serves
# androidx.games:games-activity. It checks what a BinaryPackage definition does with it: update locks the exact version and
# the sha256 the repository publishes, the prefab part is unpacked for the ABIs of the feed only, the description for the
# build files is written (include dir, library dir with the ABI token, libraries, the Maven coordinate for Gradle), a package
# for android is left alone on a platform that is no target and its description comes from the lock, and a changed archive
# or a changed checksum is refused. No root and no network.
#
# usage: test_maven_provider.sh
# Environment:
#   PROJECTGENERATOR_DIR  a build dir with bin/ProjectGenerator and lib/ that has the ProjectGenMavenPackages plugin
#                         (default: GUCEF_HOME/common/bin/CBNINJA_ProjectGenerator)
#   unzip                 on the path (the provider unpacks with it)
#   KEEP_WORK=1           keeps the temporary dir, for a look at what a failed check left
set -u

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PACKAGES_SCRIPT="${HERE}/../scripts/gucef_packages.sh"
export PROJECTGENERATOR_DIR="${PROJECTGENERATOR_DIR:-${GUCEF_HOME:-${HERE}/../../..}/common/bin/CBNINJA_ProjectGenerator}"
for tool in unzip curl python3; do command -v "${tool}" >/dev/null || { echo "${tool} is missing"; exit 2; }; done
ls "${PROJECTGENERATOR_DIR}"/lib/libProjectGenMavenPackages*.so >/dev/null 2>&1 \
    || { echo "${PROJECTGENERATOR_DIR} has no ProjectGenMavenPackages plugin: set PROJECTGENERATOR_DIR"; exit 2; }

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
# The repository: org.example:native-lib 1.2.3 with a prefab package for three ABIs, and its sha256
# ---------------------------------------------------------------------------
REPO="${WORK}/repo"
ARTIFACT_DIR="${REPO}/org/example/native-lib/1.2.3"
ARTIFACT="${ARTIFACT_DIR}/native-lib-1.2.3.aar"
mkdir -p "${ARTIFACT_DIR}"
make_aar()
{
    # make_aar <marker text of the library>
    python3 -I - "${ARTIFACT}" "$1" <<'PY'
import sys, zipfile
path, marker = sys.argv[1], sys.argv[2]
with zipfile.ZipFile(path, "w") as z:
    z.writestr("AndroidManifest.xml", "<manifest/>")
    z.writestr("classes.jar", "java")
    z.writestr("prefab/prefab.json", '{"schema_version":2,"name":"native-lib","version":"1.2.3","dependencies":[]}')
    z.writestr("prefab/modules/native-lib/module.json", '{"export_libraries":[],"android":{}}')
    z.writestr("prefab/modules/native-lib/include/native/native.h", "/* header */")
    for abi in ("arm64-v8a", "x86_64", "armeabi-v7a"):
        z.writestr("prefab/modules/native-lib/libs/android.%s/abi.json" % abi,
                   '{"abi":"%s","api":26,"ndk":28,"stl":"c++_shared","static":true}' % abi)
        z.writestr("prefab/modules/native-lib/libs/android.%s/libnative-lib.a" % abi, "%s %s" % (marker, abi))
PY
    ( cd "${ARTIFACT_DIR}" && sha256sum native-lib-1.2.3.aar | cut -d' ' -f1 > native-lib-1.2.3.aar.sha256 )
}
make_aar original

SERVER_SCRIPT="${WORK}/serve.py"
cat > "${SERVER_SCRIPT}" <<'PY'
import functools, http.server, sys
root, port_file = sys.argv[1], sys.argv[2]
class Quiet(http.server.SimpleHTTPRequestHandler):
    def log_message(self, *args):
        pass
handler = functools.partial(Quiet, directory=root)
server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), handler)
open(port_file, "w").write(str(server.server_address[1]))
server.serve_forever()
PY
python3 -I "${SERVER_SCRIPT}" "${REPO}" "${WORK}/port" &
SERVER_PID=$!
for _ in $(seq 100); do [ -s "${WORK}/port" ] && break; sleep 0.1; done
export GUCEF_FEED_URL="http://127.0.0.1:$(cat "${WORK}/port")"

new_packages_dir()
{
    # new_packages_dir <name> <version attribute of the Package element> <feed attributes>
    local default_version='Version="1.2.3"'
    local version_attribute="${2-${default_version}}"
    PACKAGES_DIR="${WORK}/external-$1"
    rm -rf "${PACKAGES_DIR}"
    export PACKAGES_DIR
    mkdir -p "${PACKAGES_DIR}"
    cat > "${PACKAGES_DIR}/PackageFeeds.xml" <<XML
<PackageFeeds>
  <Feed Name="test" Type="maven" Url="\$ENVVAR:GUCEF_FEED_URL\$" ${3:-} />
</PackageFeeds>
XML
    cat > "${PACKAGES_DIR}/ModuleInfo.xml" <<XML
<root>
<ModuleInfoEntry>
    <Module Name="NativeLib" Type="BinaryPackage" Platform="android">
        <Package Feed="test" ExternalPackageName="org.example:native-lib" ${version_attribute} />
    </Module>
</ModuleInfoEntry>
</root>
XML
}

PACKAGE_DIR_NAME="org.example_native-lib"

# ---------------------------------------------------------------------------
# 1. Update for the platform of the package: locked, fetched, unpacked for the ABIs of the feed, described
# ---------------------------------------------------------------------------
new_packages_dir android
GUCEF_PACKAGE_PLATFORMS=android bash "${PACKAGES_SCRIPT}" update > "${WORK}/update.log" 2>&1
check "update succeeds" "[ \$? -eq 0 ]"
LOCK="${PACKAGES_DIR}/Packages.lock.xml"
PKG="${PACKAGES_DIR}/test/${PACKAGE_DIR_NAME}"
check "the lock pins the exact version and the sha256 the repository publishes" \
    "grep -q 'Name=\"org.example:native-lib\" Version=\"1.2.3\"' '${LOCK}' && grep -q 'Checksum=\"sha256:$(cut -d' ' -f1 "${ARTIFACT_DIR}/native-lib-1.2.3.aar.sha256")\"' '${LOCK}'"
check "the prefab part is unpacked, the Java part is not" \
    "[ -f '${PKG}/prefab/modules/native-lib/include/native/native.h' ] && [ ! -e '${PKG}/classes.jar' ]"
check "the libraries of the default ABIs are kept and the others dropped" \
    "[ -f '${PKG}/prefab/modules/native-lib/libs/android.arm64-v8a/libnative-lib.a' ] && [ -f '${PKG}/prefab/modules/native-lib/libs/android.x86_64/libnative-lib.a' ] && [ ! -e '${PKG}/prefab/modules/native-lib/libs/android.armeabi-v7a' ]"
DESCRIPTION="${PKG}/ModuleInfo.xml"
check "the package is described for android with its headers and the ABI token in the library dir" \
    "grep -q 'Platform=\"android\"' '${DESCRIPTION}' && grep -q 'prefab/modules/native-lib/include' '${DESCRIPTION}' && grep -q 'libs/android.#\$#TARGETABI#\$#' '${DESCRIPTION}'"
check "the library to link is named without prefix and extension, as a static library" \
    "grep -q 'Name=\"native-lib\" Type=\"StaticLibrary\"' '${DESCRIPTION}'"
check "the Maven coordinate for the Gradle project is in the description" \
    "grep -q 'Coordinate=\"org.example:native-lib:1.2.3\"' '${DESCRIPTION}'"
check "the lock holds the description" "grep -q 'Description=\"' '${LOCK}'"

# ---------------------------------------------------------------------------
# 2. Fetch for a platform that is no target: nothing is unpacked, the description comes from the lock
# ---------------------------------------------------------------------------
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/fetch-linux.log" 2>&1
check "fetch for the platform of this machine leaves the android package alone" \
    "[ \$? -eq 0 ] && [ ! -e '${PKG}/prefab' ] && [ -f '${DESCRIPTION}' ] && grep -q 'Coordinate=\"org.example:native-lib:1.2.3\"' '${DESCRIPTION}'"
GUCEF_PACKAGE_PLATFORMS=android bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/fetch-android.log" 2>&1
check "fetch for android unpacks it" "[ \$? -eq 0 ] && [ -f '${PKG}/prefab/modules/native-lib/libs/android.arm64-v8a/libnative-lib.a' ]"
GUCEF_PACKAGE_PLATFORMS=android bash "${PACKAGES_SCRIPT}" status > "${WORK}/status.log" 2>&1
check "status says it is fetched" "[ \$? -eq 0 ]"

# ---------------------------------------------------------------------------
# 3. The feed names the ABIs
# ---------------------------------------------------------------------------
new_packages_dir abis "" 'Abis="arm64-v8a"'
GUCEF_PACKAGE_PLATFORMS=android bash "${PACKAGES_SCRIPT}" update > "${WORK}/abis.log" 2>&1
check "a definition without a version is refused" "[ \$? -ne 0 ]"
new_packages_dir abis 'Version="1.2.3"' 'Abis="arm64-v8a"'
GUCEF_PACKAGE_PLATFORMS=android bash "${PACKAGES_SCRIPT}" update > "${WORK}/abis.log" 2>&1
check "only the ABI the feed names is kept" \
    "[ -f '${PACKAGES_DIR}/test/${PACKAGE_DIR_NAME}/prefab/modules/native-lib/libs/android.arm64-v8a/libnative-lib.a' ] && [ ! -e '${PACKAGES_DIR}/test/${PACKAGE_DIR_NAME}/prefab/modules/native-lib/libs/android.x86_64' ]"

# ---------------------------------------------------------------------------
# 4. A changed archive does not match the lock, and a repository without a checksum is locked with a warning
# ---------------------------------------------------------------------------
new_packages_dir changed
GUCEF_PACKAGE_PLATFORMS=android bash "${PACKAGES_SCRIPT}" update > "${WORK}/changed.log" 2>&1
check "update with the original archive succeeds" "[ \$? -eq 0 ]"
cp "${ARTIFACT}" "${WORK}/original.aar"
cp "${ARTIFACT_DIR}/native-lib-1.2.3.aar.sha256" "${WORK}/original.sha256"
make_aar replaced
cp "${WORK}/original.sha256" "${ARTIFACT_DIR}/native-lib-1.2.3.aar.sha256"
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
GUCEF_PACKAGE_PLATFORMS=android bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/changed-fetch.log" 2>&1
check "an archive that does not match the checksum of the lock is refused and not unpacked" \
    "[ \$? -ne 0 ] && [ ! -e '${PACKAGES_DIR}/test/${PACKAGE_DIR_NAME}/prefab' ]"
cp "${WORK}/original.aar" "${ARTIFACT}"
cp "${WORK}/original.sha256" "${ARTIFACT_DIR}/native-lib-1.2.3.aar.sha256"
rm -f "${ARTIFACT_DIR}/native-lib-1.2.3.aar.sha256"
new_packages_dir nochecksum
GUCEF_PACKAGE_PLATFORMS=android bash "${PACKAGES_SCRIPT}" update > "${WORK}/nochecksum.log" 2>&1
check "a repository without a published checksum is locked with the checksum of the file as it is" \
    "[ \$? -eq 0 ] && grep -q 'Checksum=\"sha256:$(sha256sum "${ARTIFACT}" | cut -d' ' -f1)\"' '${PACKAGES_DIR}/Packages.lock.xml'"

# ---------------------------------------------------------------------------
# 5. Processes that fetch into the same packages dir one after the other: both succeed and the package is whole
# ---------------------------------------------------------------------------
new_packages_dir concurrent
GUCEF_PACKAGE_PLATFORMS=android bash "${PACKAGES_SCRIPT}" update > "${WORK}/concurrent-update.log" 2>&1
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
GUCEF_PACKAGE_PLATFORMS=android bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/concurrent-1.log" 2>&1 &
first=$!
GUCEF_PACKAGE_PLATFORMS=android bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/concurrent-2.log" 2>&1 &
second=$!
wait "${first}"; code_first=$?
wait "${second}"; code_second=$?
check "two fetches at the same time both succeed" "[ ${code_first} -eq 0 ] && [ ${code_second} -eq 0 ]"
check "and what they fetched is whole" \
    "[ -f '${PACKAGES_DIR}/test/${PACKAGE_DIR_NAME}/prefab/modules/native-lib/libs/android.arm64-v8a/libnative-lib.a' ] && [ -f '${PACKAGES_DIR}/test/${PACKAGE_DIR_NAME}/ModuleInfo.xml' ]"

echo "${failures} failure(s)"
[ ${failures} -eq 0 ]
