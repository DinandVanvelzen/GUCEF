#!/bin/bash
# Tests the 'nuget' package provider of ProjectGenerator against a local NuGet v3 server (nuget_fixture_server.py) that holds
# packages made by projects/CI/scripts/ci_nuget_tools.py, and the push of such a package the way ci_nuget.sh does it. It needs
# no root and no network: update, fetch and status through gucef_packages.sh with a feed of registration resources and with a
# package set manifest, the checks on the access token, on the checksums and on an archive that wants to leave its dir.
#
# usage: test_nuget_provider.sh
# Environment:
#   PROJECTGENERATOR_DIR  a build dir with bin/ProjectGenerator and lib/ that has the ProjectGenNuGetPackages plugin
#   unzip                 on the path (the provider unpacks with it)
#   KEEP_WORK=1           keeps the temporary dir, for a look at what a failed check left
set -u

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PACKAGES_SCRIPT="${HERE}/../scripts/gucef_packages.sh"
TOOLS="${HERE}/../scripts/ci_nuget_tools.py"
: "${PROJECTGENERATOR_DIR:?set PROJECTGENERATOR_DIR}"
for tool in unzip curl python3; do
    command -v "${tool}" >/dev/null || { echo "test_nuget_provider: ${tool} is not installed, the test cannot run"; exit 2; }
done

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
# The packages of the feed: gucefMT, and gucefCORE which links it, each with a .dev package
# ---------------------------------------------------------------------------
FEED="${WORK}/feed"
make_package()
{
    # make_package <id> <version> <tree> [<dependency>...]
    local id="$1" version="$2" tree="$3" nupkg lower_id
    shift 3
    local args=()
    for dependency in "$@"; do args+=( --dependency "${dependency}" ); done
    lower_id="$(echo "${id}" | tr 'A-Z' 'a-z')"
    nupkg="${FEED}/flat/${lower_id}/${version}/${lower_id}.${version}.nupkg"
    python3 -I "${TOOLS}" pack --id "${id}" --version "${version}" --tree "${tree}" --out "${nupkg}" --commit 0123abcd "${args[@]}" > /dev/null
}

for module in gucefMT gucefCORE; do
    lower_module="$(echo "${module}" | tr 'A-Z' 'a-z')"
    for version in 0.1.100 0.1.200; do
        runtime="${WORK}/trees/${module}-${version}"
        mkdir -p "${runtime}/runtimes/linux-x64/native" "${runtime}/runtimes/win-x64/native"
        echo "binary ${module} ${version}" > "${runtime}/runtimes/linux-x64/native/lib${module}.so.0.1.0.0"
        ln -s "lib${module}.so.0.1.0.0" "${runtime}/runtimes/linux-x64/native/lib${module}.so.0"
        ln -s "lib${module}.so.0" "${runtime}/runtimes/linux-x64/native/lib${module}.so"
        echo "windows" > "${runtime}/runtimes/win-x64/native/${module}.dll"
        dependencies=()
        [ "${module}" = "gucefCORE" ] && dependencies+=( "gucefMT:0.1.0" )
        make_package "${module}" "${version}" "${runtime}" "${dependencies[@]}"

        dev="${WORK}/trees/${module}-dev-${version}"
        mkdir -p "${dev}/build/native/include/${module}" "${dev}/build/native/lib/cmake/${module}" \
                 "${dev}/build/native/share/gucef/modules/${module}" "${dev}/debug/linux-x64/.build-id/ab"
        echo "/* ${module} */" > "${dev}/build/native/include/${module}/${module}.h"
        echo "# ${module} config" > "${dev}/build/native/lib/cmake/${module}/${module}Config.cmake"
        printf '<ModuleInfoEntry>\n<Module Name="%s" Type="SharedLibrary" Platform="All" />\n</ModuleInfoEntry>\n' "${module}" \
            > "${dev}/build/native/share/gucef/modules/${module}/ModuleInfo.xml"
        echo "symbols" > "${dev}/debug/linux-x64/.build-id/ab/${lower_module}.debug"
        dev_dependencies=( "${module}:[${version}]" )
        [ "${module}" = "gucefCORE" ] && dev_dependencies+=( "gucefMT.dev:0.1.0" )
        make_package "${module}.dev" "${version}" "${dev}" "${dev_dependencies[@]}"
    done
done
# a version with a pre-release label, which the feed has but a lock does not take
scratch="${WORK}/trees/scratch"
mkdir -p "${scratch}/runtimes/linux-x64/native"
echo "scratch" > "${scratch}/runtimes/linux-x64/native/libgucefMT.so.0.1.0.0"
make_package gucefMT 0.0.0-scratch9.gabc "${scratch}"

# ---------------------------------------------------------------------------
# The package set of the feed, and the server
# ---------------------------------------------------------------------------
: > "${WORK}/set.tsv"
: > "${WORK}/hashes.tsv"
for id in gucefMT gucefMT.dev gucefCORE gucefCORE.dev; do
    lower_id="$(echo "${id}" | tr 'A-Z' 'a-z')"
    module_name="gucefMT"
    case "${id}" in gucefCORE*) module_name="gucefCORE" ;; esac
    printf '%s\t0.1.200\t%s\tfalse\n' "${id}" "${module_name}" >> "${WORK}/set.tsv"
    dependencies=""
    case "${id}" in
        gucefCORE) dependencies="gucefMT" ;;
        gucefMT.dev) dependencies="gucefMT" ;;
        gucefCORE.dev) dependencies="gucefCORE,gucefMT.dev" ;;
    esac
    printf '%s\t0.1.200\t%s\t%s\n' "${id}" "$(sha256sum "${FEED}/flat/${lower_id}/0.1.200/${lower_id}.0.1.200.nupkg" | cut -d' ' -f1)" "${dependencies}" >> "${WORK}/hashes.tsv"
done
mkdir -p "${FEED}/sets/latest-nuget" "${FEED}/sets/7"
python3 -I "${TOOLS}" write-set --packages "${WORK}/set.tsv" --hashes "${WORK}/hashes.tsv" --snapshot 7 --revision 0123abcd --out "${FEED}/sets/7/set-nuget.xml" || exit 1
cp "${FEED}/sets/7/set-nuget.xml" "${FEED}/sets/latest-nuget/set-nuget.xml"

TOKEN="test-token-$$"
start_server()
{
    [ -n "${SERVER_PID}" ] && { kill "${SERVER_PID}" 2>/dev/null; wait "${SERVER_PID}" 2>/dev/null; }
    rm -f "${WORK}/port"
    python3 -I "${HERE}/nuget_fixture_server.py" --root "${FEED}" --token "${TOKEN}" --port-file "${WORK}/port" "$@" &
    SERVER_PID=$!
    for _ in $(seq 100); do [ -s "${WORK}/port" ] && break; sleep 0.1; done
    PORT="$(cat "${WORK}/port")"
    export GUCEF_FEED_URL="http://127.0.0.1:${PORT}/v3/index.json"
    export GUCEF_FEED_SET_URL="http://127.0.0.1:${PORT}/sets/{set}/set-nuget.xml"
}

write_feeds()
{
    # write_feeds <extra feed attributes>
    mkdir -p "${PACKAGES_DIR}"
    cat > "${PACKAGES_DIR}/PackageFeeds.xml" <<XML
<PackageFeeds>
  <Feed Name="test" Type="nuget" SourceRootVariable="GUCEF_SOURCE_DIR" RuntimeId="linux-x64"
        Url="\$ENVVAR:GUCEF_FEED_URL\$" $1 TokenEnvVar="GUCEF_FEED_TOKEN">
    <Require Module="gucefCORE" />
  </Feed>
</PackageFeeds>
XML
}

new_packages_dir()
{
    PACKAGES_DIR="${WORK}/external-$1"
    rm -rf "${PACKAGES_DIR}"
    export PACKAGES_DIR
    write_feeds "$2"
}

prefix_ok()
{
    local prefix="${PACKAGES_DIR}/test/prefix/nuget"
    [ -f "${prefix}/lib/libgucefCORE.so.0.1.0.0" ] && [ -L "${prefix}/lib/libgucefCORE.so" ] && [ -f "${prefix}/lib/libgucefMT.so.0.1.0.0" ] \
        && [ ! -e "${prefix}/lib/gucefCORE.dll" ] && [ -f "${prefix}/include/gucefCORE/gucefCORE.h" ] \
        && [ -f "${prefix}/lib/cmake/gucefCORE/gucefCOREConfig.cmake" ] && [ -f "${prefix}/share/gucef/modules/gucefCORE/ModuleInfo.xml" ] \
        && [ -f "${prefix}/debug/.build-id/ab/gucefcore.debug" ] && grep -q 'binary gucefCORE 0.1.200' "${prefix}/lib/libgucefCORE.so.0.1.0.0"
}

# ---------------------------------------------------------------------------
# 1. A feed with registration resources, the sha256 of the files go into the lock
# ---------------------------------------------------------------------------
start_server
new_packages_dir registration ""
unset GUCEF_FEED_TOKEN
bash "${PACKAGES_SCRIPT}" update > "${WORK}/no-token.log" 2>&1
check "update without the access token fails" "[ \$? -ne 0 ]"

export GUCEF_FEED_TOKEN="${TOKEN}"
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.lock.xml"
bash "${PACKAGES_SCRIPT}" update > "${WORK}/update.log" 2>&1
check "update succeeds" "[ \$? -eq 0 ]"
check "the lock pins the newest stable version of the module, its dev package and the dependencies" \
      "grep -q 'Name=\"gucefCORE\" Version=\"0.1.200\"' '${PACKAGES_DIR}/Packages.lock.xml' && grep -q 'Name=\"gucefCORE.dev\" Version=\"0.1.200\"' '${PACKAGES_DIR}/Packages.lock.xml' && grep -q 'Name=\"gucefMT\" Version=\"0.1.200\"' '${PACKAGES_DIR}/Packages.lock.xml' && ! grep -q 'scratch' '${PACKAGES_DIR}/Packages.lock.xml'"
check "the feed gave no hash, so the lock has sha256 checksums" "grep -q 'sha256:' '${PACKAGES_DIR}/Packages.lock.xml' && ! grep -q 'sha512:' '${PACKAGES_DIR}/Packages.lock.xml'"
check "the packages are mapped to include, lib, share and debug dirs of the prefix" "prefix_ok"
check "Packages.cmake points at the prefix" "grep -q 'test/prefix/nuget' '${PACKAGES_DIR}/Packages.cmake'"
check "status reports it fetched" "bash '${PACKAGES_SCRIPT}' status 2>&1 | grep -q 'fetched'"

rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/fetch.log" 2>&1
check "fetch restores what the lock file pins" "[ \$? -eq 0 ] && prefix_ok"

# a package that is not what the lock says is refused
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
sed -i 's/sha256:\([0-9a-f]\{6\}\)/sha256:ffffff/' "${PACKAGES_DIR}/Packages.lock.xml"
bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/tampered.log" 2>&1
check "fetch refuses a package whose checksum differs from the lock" "[ \$? -ne 0 ] && [ ! -e '${PACKAGES_DIR}/test/prefix/nuget/lib/libgucefCORE.so.0.1.0.0' ]"

# ---------------------------------------------------------------------------
# 2. A feed whose registration resource gives the sha512 hash of each package, as nuget.org does
# ---------------------------------------------------------------------------
start_server --registration-hash
new_packages_dir hash ""
bash "${PACKAGES_SCRIPT}" update > "${WORK}/hash.log" 2>&1
check "update with a feed that gives hashes succeeds" "[ \$? -eq 0 ] && prefix_ok"
check "the lock has the sha512 of the registration resource" "grep -q 'sha512:' '${PACKAGES_DIR}/Packages.lock.xml'"
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
sed -i 's/sha512:\([0-9a-f]\{6\}\)/sha512:ffffff/' "${PACKAGES_DIR}/Packages.lock.xml"
bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/hash-tampered.log" 2>&1
check "fetch refuses a package whose sha512 differs from the lock" "[ \$? -ne 0 ]"

# ---------------------------------------------------------------------------
# 3. A package set manifest names the packages
# ---------------------------------------------------------------------------
start_server
new_packages_dir set 'SetUrl="$ENVVAR:GUCEF_FEED_SET_URL$"'
bash "${PACKAGES_SCRIPT}" update > "${WORK}/set.log" 2>&1
check "update from the package set succeeds" "[ \$? -eq 0 ] && prefix_ok"
check "the lock records the snapshot of the set" "grep -q 'Snapshot=\"7\"' '${PACKAGES_DIR}/Packages.lock.xml'"
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/set-fetch.log" 2>&1
check "fetch from the lock of a set works" "[ \$? -eq 0 ] && prefix_ok"

# ---------------------------------------------------------------------------
# 4. A BinaryPackage definition pins the exact version of a package, and its headers and import libraries are described
# ---------------------------------------------------------------------------
dxlike="${WORK}/trees/dxlike"
mkdir -p "${dxlike}/build/native/include" "${dxlike}/build/native/release/lib/x86" "${dxlike}/build/native/release/lib/x64" "${dxlike}/build/native/debug/lib/x64"
echo "/* header */" > "${dxlike}/build/native/include/dxlike.h"
echo "import library" > "${dxlike}/build/native/release/lib/x86/dxfoo.lib"
echo "import library" > "${dxlike}/build/native/release/lib/x64/dxfoo.lib"
echo "import library" > "${dxlike}/build/native/release/lib/x64/dxbar.lib"
echo "import library" > "${dxlike}/build/native/debug/lib/x64/dxfood.lib"
make_package dxlike 1.0.0 "${dxlike}"
make_package dxlike 2.0.0 "${dxlike}"
start_server
new_packages_dir definition ""
cat > "${PACKAGES_DIR}/PackageFeeds.xml" <<XML
<PackageFeeds>
  <Feed Name="test" Type="nuget" Url="\$ENVVAR:GUCEF_FEED_URL\$" TokenEnvVar="GUCEF_FEED_TOKEN" />
</PackageFeeds>
XML
cat > "${PACKAGES_DIR}/ModuleInfo.xml" <<XML
<root>
<ModuleInfoEntry>
    <Module Name="DxLike" Type="BinaryPackage" Platform="mswin">
        <Package Feed="test" ExternalPackageName="dxlike" Version="1.0.0" />
    </Module>
</ModuleInfoEntry>
</root>
XML
bash "${PACKAGES_SCRIPT}" update > "${WORK}/definition.log" 2>&1
check "update with a definition succeeds" "[ \$? -eq 0 ]"
check "the lock pins the version of the definition, not the newest" "grep -q 'Name=\"dxlike\" Version=\"1.0.0\"' '${PACKAGES_DIR}/Packages.lock.xml' && ! grep -q 'Version=\"2.0.0\"' '${PACKAGES_DIR}/Packages.lock.xml'"
DESCRIPTION="${PACKAGES_DIR}/test/dxlike/ModuleInfo.xml"
check "the package is described for win32 and win64 with its headers" "grep -q 'Platform=\"win32\"' '${DESCRIPTION}' && grep -q 'Platform=\"win64\"' '${DESCRIPTION}' && grep -q 'nuget-packages/dxlike/1.0.0/build/native/include' '${DESCRIPTION}'"
check "the import libraries are those of the architecture of the platform, in the release configuration" "grep -q 'release/lib/x86\"' '${DESCRIPTION}' && grep -q 'release/lib/x64\"' '${DESCRIPTION}' && grep -q 'Name=\"dxfoo\"' '${DESCRIPTION}' && grep -q 'Name=\"dxbar\"' '${DESCRIPTION}' && ! grep -q 'dxfood' '${DESCRIPTION}'"
check "a package for mswin is not unpacked on a platform that is no target, and the lock holds its description" "[ ! -e '${PACKAGES_DIR}/test/dxlike/nuget-packages' ] && grep -q 'Description=\"' '${PACKAGES_DIR}/Packages.lock.xml'"
rm -rf "${PACKAGES_DIR}/test" "${PACKAGES_DIR}/Packages.cmake"
bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/definition-fetch.log" 2>&1
check "fetch without the platform of the package leaves it alone and writes its description from the lock" "[ \$? -eq 0 ] && [ -f '${DESCRIPTION}' ] && [ ! -e '${PACKAGES_DIR}/test/dxlike/nuget-packages' ]"
GUCEF_PACKAGE_PLATFORMS=mswin bash "${PACKAGES_SCRIPT}" fetch > "${WORK}/definition-fetch-mswin.log" 2>&1
check "fetch for the platform of the package restores it" "[ \$? -eq 0 ] && [ -f '${DESCRIPTION}' ] && [ -f '${PACKAGES_DIR}/test/dxlike/nuget-packages/dxlike/1.0.0/build/native/include/dxlike.h' ]"

# ---------------------------------------------------------------------------
# 5. An archive that wants to write outside the dir of its package is refused, and nothing is written
# ---------------------------------------------------------------------------
python3 -I - "${FEED}" <<'PY'
import os, sys, zipfile
feed = sys.argv[1]
target = os.path.join(feed, "flat", "evil", "1.0.0")
os.makedirs(target)
with zipfile.ZipFile(os.path.join(target, "evil.1.0.0.nupkg"), "w") as z:
    z.writestr("evil.nuspec", '<package xmlns="http://schemas.microsoft.com/packaging/2013/05/nuspec.xsd"><metadata><id>evil</id><version>1.0.0</version></metadata></package>')
    z.writestr("../../../escaped.txt", "x")
PY
start_server
new_packages_dir evil ""
sed -i 's#<Require Module="gucefCORE" />#<Require Package="evil" />#' "${PACKAGES_DIR}/PackageFeeds.xml"
bash "${PACKAGES_SCRIPT}" update > "${WORK}/evil.log" 2>&1
check "a package with an entry outside its dir is refused" "[ \$? -ne 0 ] && [ ! -e '${PACKAGES_DIR}/escaped.txt' ] && [ ! -e '${PACKAGES_DIR}/../escaped.txt' ] && [ ! -e '${PACKAGES_DIR}/../../escaped.txt' ]"
check "and it says why" "grep -aq 'leaves the dir it is unpacked into' '${PACKAGES_DIR}/.tool/log/ProjectGenerator_Log.txt'"

# ---------------------------------------------------------------------------
# 6. The push of ci_nuget.sh: the token travels in a header file, a version is pushed once
# ---------------------------------------------------------------------------
( umask 077 && printf 'X-NuGet-ApiKey: %s\nAuthorization: token %s\n' "${TOKEN}" "${TOKEN}" > "${WORK}/header" )
( umask 077 && printf 'X-NuGet-ApiKey: wrong\n' > "${WORK}/wrong-header" )
push_tree="${WORK}/trees/pushed"
mkdir -p "${push_tree}/runtimes/linux-x64/native"
echo "binary" > "${push_tree}/runtimes/linux-x64/native/libpushed.so.0"
python3 -I "${TOOLS}" pack --id pushed --version 0.1.300 --tree "${push_tree}" --out "${WORK}/pushed.0.1.300.nupkg" --dependency gucefmt:0.1.0 > /dev/null
push()
{
    curl -s -o /dev/null -w '%{http_code}' -H @"$1" -X PUT --upload-file "${WORK}/pushed.0.1.300.nupkg" "http://127.0.0.1:${PORT}/v3/push"
}
check "a push with another token is refused" "[ \"\$(push '${WORK}/wrong-header')\" = 401 ]"
check "a push is accepted" "[ \"\$(push '${WORK}/header')\" = 201 ]"
check "the package is in the feed" "[ -f '${FEED}/flat/pushed/0.1.300/pushed.0.1.300.nupkg' ]"
check "the same version is not accepted twice" "[ \"\$(push '${WORK}/header')\" = 409 ]"
check "the nuspec of a package lists its dependencies" "[ \"\$(python3 -I '${TOOLS}' dependencies --file '${WORK}/pushed.0.1.300.nupkg')\" = gucefmt ]"
check "a version suffix of the package plan becomes a NuGet version" "[ \"\$(python3 -I '${TOOLS}' version --suffix 1730000000.gabc123def456)\" = 0.1.1730000000 ]"
no_symbols="$(python3 -I "${TOOLS}" pack --id pushed --version 0.1.300 --tree "${push_tree}" --out "${WORK}/pushed.snupkg" --symbols > /dev/null; echo $?)"
check "an ELF only tree has no symbol package" "[ '${no_symbols}' = 3 ] && [ ! -e '${WORK}/pushed.snupkg' ]"
pdb_tree="${WORK}/trees/pdb"
mkdir -p "${pdb_tree}/runtimes/win-x64/native"
echo "pdb" > "${pdb_tree}/runtimes/win-x64/native/pushed.pdb"
echo "dll" > "${pdb_tree}/runtimes/win-x64/native/pushed.dll"
python3 -I "${TOOLS}" pack --id pushed --version 0.1.300 --tree "${pdb_tree}" --out "${WORK}/pushed.0.1.300.snupkg" --symbols > /dev/null
check "a tree with .pdb files has a symbol package that holds only those" "unzip -Z1 '${WORK}/pushed.0.1.300.snupkg' | grep -q 'pushed.pdb' && ! unzip -Z1 '${WORK}/pushed.0.1.300.snupkg' | grep -q 'pushed.dll'"
check "the symbol package is accepted at the symbol endpoint" "[ \"\$(curl -s -o /dev/null -w '%{http_code}' -H @'${WORK}/header' -X PUT --upload-file '${WORK}/pushed.0.1.300.snupkg' 'http://127.0.0.1:${PORT}/v3/push/symbolpackage')\" = 201 ]"
check "a package is the same bytes when packed twice" "python3 -I '${TOOLS}' pack --id pushed --version 0.1.300 --tree '${push_tree}' --dependency gucefmt:0.1.0 --out '${WORK}/again.nupkg' > /dev/null && cmp -s '${WORK}/again.nupkg' '${WORK}/pushed.0.1.300.nupkg'"

echo "${failures} failure(s)"
[ ${failures} -eq 0 ]
