#!/bin/bash
# Gets the published packages a repository builds against: one command for a fresh checkout and for CI.
# A repository that uses packages keeps a copy of this script in its tools/ directory.
#
# usage: gucef_packages.sh fetch              the packages the lock file pins (does nothing when they are there)
#        gucef_packages.sh update [set id]    moves the lock to the newest package set, or to the one given, and fetches
#        gucef_packages.sh status             what is locked and fetched
#
# The packages are managed by ProjectGenerator (packages=fetch|update|status) with its package provider plugins. This
# script finds or gets a ProjectGenerator, which cannot come from the mechanism it implements:
#   1. PROJECTGENERATOR_DIR, a build dir with bin/ProjectGenerator and lib/
#   2. the build of it in the GUCEF checkout (GUCEF_HOME/common/bin/CBNINJA_ProjectGenerator)
#   3. the tool packages the lock file pins, downloaded, checked and unpacked by this script
#   4. without a lock file: the tool packages of the newest package set of the feed
#   5. a build from the GUCEF checkout
#
# Layout, below <repository>/dependencies/external (PACKAGES_DIR overrides):
#   PackageFeeds.xml    the feeds and what the repository needs from them (committed)
#   Packages.lock.xml   the exact packages, with checksums (committed)
#   everything else     downloaded or generated (ignored by git)
#
# Environment:
#   PACKAGES_DIR          see above
#   PROJECTGENERATOR_DIR  see above
#   GUCEF_PACKAGE_PLATFORMS  platforms to fetch for, names or aliases separated by ';' (android64, mswin, all, ...). A package
#                         that a BinaryPackage definition names for platforms is only fetched when one of them is listed.
#                         Default: the platform of this machine
#   GUCEF_HOME            GUCEF checkout, only needed for 2 and 5
#   the variables PackageFeeds.xml refers to, such as the URL of a feed and the access token it names with TokenEnvVar
# Needs bash, python3, curl and dpkg-deb. No root.
set -eu

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
COMMAND="${1:-}"
SET_ID="${2:-}"
case "${COMMAND}" in
    fetch|update|status) ;;
    *) echo "usage: $(basename "$0") fetch|update [set id]|status" >&2; exit 2 ;;
esac

if [ -z "${PACKAGES_DIR:-}" ]; then
    dir="${SCRIPT_DIR}"
    while [ "${dir}" != "/" ] && [ ! -f "${dir}/dependencies/external/PackageFeeds.xml" ]; do
        dir="$(dirname "${dir}")"
    done
    PACKAGES_DIR="${dir%/}/dependencies/external"
fi
[ -f "${PACKAGES_DIR}/PackageFeeds.xml" ] || { echo "No PackageFeeds.xml in ${PACKAGES_DIR}" >&2; exit 1; }
PACKAGES_DIR="$(cd "${PACKAGES_DIR}" && pwd)"
TOOL_DIR="${PACKAGES_DIR}/.tool"
mkdir -p "${TOOL_DIR}/log"
# the crawl of ProjectGenerator skips dirs with this marker
echo '<ProjectGenPackageFeed Name=".tool" />' > "${TOOL_DIR}/ProjectGenPackageFeed.xml"

# has_tool <dir with bin/ and lib/>
has_tool()
{
    [ -x "$1/bin/ProjectGenerator" ] && ls "$1"/lib/libProjectGenDebianPackages*.so >/dev/null 2>&1
}

# tool_from_packages <lock file or '-' for the newest set>: downloads the tool packages, checks their checksums and
# unpacks them. Prints nothing on success; fails when the feed has none
tool_from_packages()
{
    PACKAGES_DIR="${PACKAGES_DIR}" TOOL_DIR="${TOOL_DIR}" python3 -I - "$1" <<'PY'
import hashlib, os, re, shutil, subprocess, sys, tempfile
import xml.etree.ElementTree as ET

packages_dir, tool_dir = os.environ["PACKAGES_DIR"], os.environ["TOOL_DIR"]
manifest = sys.argv[1]

def resolve(text):
    return re.sub(r"\$ENVVAR:([^$]+)\$", lambda m: os.environ.get(m.group(1), ""), text or "")

feeds = {f.get("Name"): f for f in ET.parse(os.path.join(packages_dir, "PackageFeeds.xml")).getroot().findall("Feed")
         if f.get("Type", "").lower() == "debian"}

def get(feed, url, destination):
    if url.startswith("file://") or "://" not in url:
        shutil.copyfile(url[7:] if url.startswith("file://") else url, destination)
        return
    command = ["curl", "--fail", "--silent", "--show-error", "--location", "--retry", "3", "--output", destination]
    token = os.environ.get(resolve(feed.get("TokenEnvVar")), "").strip() if feed.get("TokenEnvVar") else ""
    with tempfile.NamedTemporaryFile("w", delete=True) as header:   # only readable by this user
        if token:
            header.write("Authorization: token %s\n" % token)
            header.flush()
            command += ["--header", "@" + header.name]
        subprocess.run(command + [url], check=True)

tools = []   # (feed, package element)
if manifest == "-":
    for feed in feeds.values():
        if not feed.get("SetUrl"):
            continue
        url = resolve(feed.get("SetUrl")).replace("{set}", "latest-" + resolve(feed.get("Distribution")))
        path = os.path.join(tool_dir, "set.xml")
        get(feed, url, path)
        tools += [(feed, p) for p in ET.parse(path).getroot().findall("Package") if p.get("Tool") == "true"]
else:
    for locked in ET.parse(manifest).getroot().findall("Feed"):
        feed = feeds.get(locked.get("Name"))
        if feed is not None:
            tools += [(feed, p) for p in locked.findall("Package") if p.get("Tool") == "true"]
if not tools:
    sys.exit(3)

wanted = "\n".join(sorted(p.get("Checksum") for _, p in tools))
stamp = os.path.join(tool_dir, "unpacked")
if os.path.exists(stamp) and open(stamp).read() == wanted:
    sys.exit(0)
prefix = os.path.join(tool_dir, "prefix")
downloads = os.path.join(tool_dir, "downloads")
shutil.rmtree(prefix, ignore_errors=True)
if os.path.exists(stamp):
    os.remove(stamp)
os.makedirs(prefix)
os.makedirs(downloads, exist_ok=True)
for feed, package in tools:
    location = package.get("Location")
    if "://" not in location and not location.startswith("/"):
        location = resolve(feed.get("Url")).rstrip("/") + "/" + location
    destination = os.path.join(downloads, os.path.basename(location))
    get(feed, location, destination)
    with open(destination, "rb") as f:
        actual = "sha256:" + hashlib.sha256(f.read()).hexdigest()
    if actual != package.get("Checksum", "").lower():
        sys.exit("Checksum mismatch for %s: expected %s, got %s" % (package.get("Name"), package.get("Checksum"), actual))
    subprocess.run(["dpkg-deb", "-x", destination, prefix], check=True)
with open(stamp, "w") as f:
    f.write(wanted)
PY
}

PG=""
PG_LIBS=""
PG_PLUGIN_DIR=""     # where the provider plugins are
use_unpacked_tool()
{
    local root="${TOOL_DIR}/prefix/opt/gucef"
    PG="${root}/gucef-projectgenerator/bin/ProjectGenerator"
    PG_LIBS="${root}/lib:${root}/plugins"
    PG_PLUGIN_DIR="${root}/lib"
    [ -x "${PG}" ] || { echo "The tool packages hold no ProjectGenerator" >&2; exit 1; }
}
use_build()
{
    PG="$1/bin/ProjectGenerator"
    PG_LIBS="$1/lib"
    PG_PLUGIN_DIR="$1/lib"
}

LOCK="${PACKAGES_DIR}/Packages.lock.xml"
if [ -n "${PROJECTGENERATOR_DIR:-}" ]; then
    has_tool "${PROJECTGENERATOR_DIR}" || { echo "PROJECTGENERATOR_DIR=${PROJECTGENERATOR_DIR} has no ProjectGenerator with package support" >&2; exit 1; }
    use_build "${PROJECTGENERATOR_DIR}"
elif [ -n "${GUCEF_HOME:-}" ] && has_tool "${GUCEF_HOME}/common/bin/CBNINJA_ProjectGenerator"; then
    use_build "${GUCEF_HOME}/common/bin/CBNINJA_ProjectGenerator"
else
    source_of_tool="-"
    [ -f "${LOCK}" ] && source_of_tool="${LOCK}"
    result=0
    tool_from_packages "${source_of_tool}" || result=$?
    if [ ${result} -eq 0 ]; then
        use_unpacked_tool
    elif [ ${result} -eq 3 ] && [ -n "${GUCEF_HOME:-}" ] && [ -d "${GUCEF_HOME}/projects/CMake/targets/GUCEF_exe_ProjectGenerator" ]; then
        echo "The feed has no ProjectGenerator, building it from ${GUCEF_HOME}"
        cmake -G Ninja -S "${GUCEF_HOME}/projects/CMake/targets/GUCEF_exe_ProjectGenerator" -B "${TOOL_DIR}/build" \
              -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DCMAKE_POLICY_VERSION_MINIMUM=3.5 > "${TOOL_DIR}/log/build.log" 2>&1 \
            && cmake --build "${TOOL_DIR}/build" >> "${TOOL_DIR}/log/build.log" 2>&1 \
            || { tail -20 "${TOOL_DIR}/log/build.log" >&2; exit 1; }
        use_build "${TOOL_DIR}/build"
    else
        echo "No ProjectGenerator: set PROJECTGENERATOR_DIR, or GUCEF_HOME to a GUCEF checkout, or check the feed settings" >&2
        exit 1
    fi
fi

INI="${TOOL_DIR}/packages.ini"
cat > "${INI}" <<'EOF'
[Bootstrap\PluginGroup]
"GroupName"="bootstrap"
"LoadImmediately"="true"

[Bootstrap\PluginGroup\PluginMetaData]
"Description"="XML support"
"Path"="$MODULEDIR$"
"Filename"="dstorepluginPARSIFALXML"
"AltFilename"="dstorepluginPARSIFALXML_d"
"Type"="GucefDataStoreCodecPlugin"

[Bootstrap\Main\AppArgs]
"MinimalLogLevel"="25000"
EOF
# the providers list and unpack archives through these plugins
IFS=':' read -r -a lib_dirs <<< "${PG_LIBS}"
for entry in codecspluginZLIB:GucefStandardCodecPlugin codecspluginZSTD:GucefStandardCodecPlugin vfspluginLIBARCHIVE:GucefGenericPlugin; do
    for dir in "${lib_dirs[@]}"; do
        for name in "${entry%%:*}" "${entry%%:*}_d"; do
            [ -e "${dir}/lib${name}.so" ] || continue
            printf '\n[Bootstrap\\PluginGroup\\PluginMetaData]\n"Description"="Archive support"\n"Path"="%s"\n"Filename"="%s"\n"Type"="%s"\n' \
                "${dir}" "${name}" "${entry#*:}" >> "${INI}"
            break 2
        done
    done
done
# one entry per package provider plugin there is: a new provider needs no change here
for plugin in "${PG_PLUGIN_DIR}"/libProjectGen*Packages*.so; do
    [ -e "${plugin}" ] || continue
    name="$(basename "${plugin}" .so)"
    name="${name#lib}"
    printf '\n[Bootstrap\\PluginGroup\\PluginMetaData]\n"Description"="Package provider"\n"Path"="%s"\n"Filename"="%s"\n"Type"="GucefGenericPlugin"\n' \
        "${PG_PLUGIN_DIR}" "${name}" >> "${INI}"
done

PARAMS="*ConfigPath=${INI}*BootstrapConfigPath=${INI}*outputDir=${TOOL_DIR}/log*packagesDir=${PACKAGES_DIR}*packages=${COMMAND}"
[ -n "${SET_ID}" ] && PARAMS="${PARAMS}*packageSet=${SET_ID}"
# the platforms the packages are fetched for: those a package names that are not among them are left alone (default: this machine)
[ -n "${GUCEF_PACKAGE_PLATFORMS:-}" ] && PARAMS="${PARAMS}*packagePlatforms=${GUCEF_PACKAGE_PLATFORMS}"
LOG="${TOOL_DIR}/log/ProjectGenerator_Log.txt"
rm -f "${LOG}"
result=0
GUCEF_CONSOLE_LOGGER=none LD_LIBRARY_PATH="${PG_LIBS}" "${PG}" "${PARAMS}" > "${TOOL_DIR}/log/output.txt" 2>&1 || result=$?
if [ -f "${LOG}" ]; then
    # what the package logic says, without the time stamps
    grep -aE '\|(PackageManager|PackageProvider|DebianPackageProvider)|\|Feed "' "${LOG}" | sed 's/^.*|//' || true
fi
if [ ${result} -ne 0 ]; then
    echo "packages ${COMMAND} failed, see ${LOG}" >&2
fi
exit ${result}
