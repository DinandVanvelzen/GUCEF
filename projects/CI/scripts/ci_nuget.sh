#!/bin/bash
# Builds executable targets (projects/CMake/targets/GUCEF_exe_*) and uploads NuGet packages to a NuGet v3 feed, by default
# the NuGet registry of Forgejo (/api/packages/<owner>/nuget). It is the NuGet counterpart of ci_deb.sh and follows the same
# rules: the same plan (ci_package_plan.py), the same tests gate (ci_package_common.sh), the same report
# (ci_package_report.py), the same owners and retention. The packages are native packages as NuGet lays them out:
#   <module>        runtimes/<rid>/native/lib<module>.so*, plugins in runtimes/<rid>/native/plugins, the binaries stripped
#                   of their debug symbols. It depends on the runtime packages of the modules it links
#   <module>.dev    build/native/include/<module>, build/native/lib/cmake/<module> (the CMake package of the module),
#                   build/native/lib/lib<module>.a of a static library, build/native/share/gucef/modules/<module> (the module
#                   definition for ProjectGenerator) and the data files, and debug/<rid>/.build-id/ with the split debug
#                   symbols of the binary. It depends on the runtime package of the same version and on the .dev packages
#                   of the modules its CMake package needs
#   <module>.dev    of a module without binary (static library, header location): the same, without runtime package
#   gucef-cmake-dev  build/native/share/gucef/projects/CMake and common/include: the build files the CMake packages need
#   <module>.<version>.snupkg  only when the build made .pdb files (a Windows build): the symbol package, pushed to the
#                   symbol endpoint of the feed. A build with ELF binaries has none: a symbol package holds portable PDB
#                   files, and the split ELF symbols are in the .dev package
# Names preserve module casing (gucefCORE: gucefCORE, non-gucef/gup modules get gucef-<module>), a package id is that name or that name with .dev. Programs
# are no packages. A package version is 0.1.<commit time> of the last commit that changed what the package is made of
# (NuGet drops build metadata from versions, so the commit time is the patch number); a scratch run gives every package the
# version 0.0.0-scratch<run>.g<commit>. Only packages (by id and version) the feed lacks are made and uploaded.
# The feed is used with ProjectGenerator as <Feed Type="nuget" Url="<service index>" SetUrl="<set url>/{set}/set-nuget.xml" />.
# A run of a published branch in which everything was made and every test passed records its packages as a package set
# (ci_nuget_tools.py write-set): in the generic registry as gucef-set/<run id>/set-nuget.xml and, when it has every package
# the latest one has, as gucef-set/latest-nuget/set-nuget.xml.
# Environment:
#   CI_PACKAGES          comma separated programs or targets, 'all': the targets whose modules are packaged (as ci_deb.sh)
#   CI_IMAGES            images of images.json, their targets are packaged too
#   CI_PACKAGE_OWNER     owner of the packages of published branches (Forgejo registry)
#   CI_SCRATCH_OWNER     owner of the packages of every other ref (default ci-scratch)
#   CI_PACKAGE_TOKEN     token that may write packages of that owner, or CI_PACKAGE_TOKEN_FILE: a file holding it. It is
#                        sent in the headers X-NuGet-ApiKey and Authorization, from a file, never on a command line
#   CI_SERVER_URL        URL of the Forgejo server
#   CI_REF, CI_SHA, CI_RUN_ID   ref, commit and id of the run
#   CI_PUSH_BRANCHES     comma separated published branches (default master,main)
# Any other NuGet v3 server can be the feed:
#   NUGET_FEED_URL       service index URL of the feed of published branches (default: the Forgejo registry of CI_PACKAGE_OWNER)
#   NUGET_FEED_SCRATCH_URL  service index URL of the feed of every other ref (default: the registry of CI_SCRATCH_OWNER)
#   NUGET_FEED_PUSH_URL  where packages are pushed (default: the service index URL without /index.json). Symbol packages go
#                        to <push url>/symbolpackage
#   NUGET_FEED_TOKEN, NUGET_FEED_TOKEN_FILE   the token of the feed (default CI_PACKAGE_TOKEN)
#   NUGET_FEED_SET_URL   base URL of the generic registry for the package sets (default: that of the Forgejo owner)
# Optional:
#   CI_NUGET_RID         the runtime identifier of the packages (default linux-x64, linux-arm64 from the machine type)
#   CI_PUBLISH_FAILED_TESTS  true: publish even what a failed test would hold back (default false)
#   CI_REPORT_UPLOAD_URL, CI_REPORT_TOKEN (or CI_REPORT_TOKEN_FILE)   where the report goes, as in ci_deb.sh
#   CI_REPORT_DIR        root of the reports (default ci-report): <root>/nuget-packages/report.json
#   CI_MATRIX_DIR, CI_TARGET_LIST_DIR   as in ci_deb.sh
#   CI_NUGET_BUILD_ROOT  where the targets are built (default common/bin/nuget)
#   CI_NUGET_DRY_RUN=1   makes the packages and uploads nothing; the feed is only read
#   CI_NUGET_KEEP_DIR    keeps every package that is made there as flat/<id>/<version>/<id>.<version>.nupkg, which is the
#                        layout of the flat container of a feed, and writes the package set as sets/latest-nuget/set-nuget.xml
#   CI_NUGET_SKIP_TESTS=1  only with a dry run or CI_NUGET_KEEP_DIR: makes the packages without running tests
# Writes manifest={} and blocked=<JSON: for each program a failed test concerns, those tests> to GITHUB_OUTPUT. A target that
# fails does not stop the others; the exit code is non-zero when any build, upload or test failed.

set -u
REPO_ROOT="${GITHUB_WORKSPACE:-$(pwd)}"
cd "${REPO_ROOT}" || exit 1
SCRIPTS_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPTS_DIR}/ci_names.sh"
source "${SCRIPTS_DIR}/ci_package_common.sh"
MATRIX_DIR="${CI_MATRIX_DIR:-projects/CI/matrix}"
TARGET_LIST_DIR="${CI_TARGET_LIST_DIR:-projects/CI/targets/linux64}"
STAGE_SCRIPT="${REPO_ROOT}/infra/k3s/gucef_service/scripts/stage_install.sh"
TOOLS="${SCRIPTS_DIR}/ci_nuget_tools.py"
DRY_RUN="${CI_NUGET_DRY_RUN:-}"
SKIP_TESTS="${CI_NUGET_SKIP_TESTS:-}"

wanted="$(echo "${CI_PACKAGES:-},${CI_IMAGES:-}" | tr -d ', ')"
[ -n "${wanted}" ] || { echo "No packages requested"; exit 0; }

TOKEN="$(ci_read_secret "${NUGET_FEED_TOKEN:-${CI_PACKAGE_TOKEN:-}}" "${NUGET_FEED_TOKEN_FILE:-${CI_PACKAGE_TOKEN_FILE:-}}")"
unset NUGET_FEED_TOKEN NUGET_FEED_TOKEN_FILE CI_PACKAGE_TOKEN CI_PACKAGE_TOKEN_FILE
REPORT_TOKEN="$(ci_read_secret "${CI_REPORT_TOKEN:-}" "${CI_REPORT_TOKEN_FILE:-}")"
unset CI_REPORT_TOKEN CI_REPORT_TOKEN_FILE
PUBLISH_FAILED=false
case "${CI_PUBLISH_FAILED_TESTS:-}" in true|1) PUBLISH_FAILED=true ;; esac
REPORT_ROOT="${CI_REPORT_DIR:-ci-report}"
case "${REPORT_ROOT}" in /*) ;; *) REPORT_ROOT="${REPO_ROOT}/${REPORT_ROOT}" ;; esac
if [ -z "${DRY_RUN}" ] && [ -z "${TOKEN}" ]; then
    echo "NuGet packages: skipped, no token (CI_PACKAGE_TOKEN or NUGET_FEED_TOKEN; infra/k3s/forgejo/setup.sh sets the secret)"
    exit 0
fi

need=""
command -v cmake >/dev/null || need="${need} cmake"
command -v ninja >/dev/null || need="${need} ninja-build"
command -v patchelf >/dev/null || need="${need} patchelf"
command -v objcopy >/dev/null || need="${need} binutils"
command -v ccache >/dev/null || need="${need} ccache"
command -v python3 >/dev/null || need="${need} python3"
command -v curl >/dev/null || need="${need} curl"
if [ -n "${need}" ]; then
    echo "Installing:${need}"
    SUDO=""
    [ "$(id -u)" -eq 0 ] || SUDO="sudo -n"
    ${SUDO} apt-get update -qq && ${SUDO} apt-get install -y -qq ${need} >/dev/null || echo "WARNING: could not install${need}"
fi
for tool in cmake ninja patchelf objcopy readelf python3 curl; do
    command -v "${tool}" >/dev/null || { echo "NuGet packages: ${tool} is not installed"; exit 1; }
done
LAUNCHER=()
if command -v ccache >/dev/null; then
    LAUNCHER=( -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache )
fi

# ---------------------------------------------------------------------------
# The targets, the feed and the versions
# ---------------------------------------------------------------------------
SELECTION="$(CI_PACKAGES="${CI_PACKAGES:-}" CI_IMAGES="${CI_IMAGES:-}" python3 -I "${SCRIPTS_DIR}/ci_select_targets.py" "${MATRIX_DIR}/images.json" "${TARGET_LIST_DIR}")" || exit 1
[ -n "${SELECTION}" ] || { echo "NuGet packages: nothing selected"; exit 0; }

SCRATCH=false
REF="${CI_REF:-${GITHUB_REF:-}}"
SERVER="${CI_SERVER_URL:-}"
if ci_scratch_ref "${REF}"; then
    SCRATCH=true
    OWNER="${CI_SCRATCH_OWNER:-ci-scratch}"
    FEED_URL="${NUGET_FEED_SCRATCH_URL:-}"
else
    OWNER="${CI_PACKAGE_OWNER:-}"
    FEED_URL="${NUGET_FEED_URL:-}"
fi
if [ -z "${FEED_URL}" ]; then
    [[ "${OWNER}" =~ ^[A-Za-z0-9][A-Za-z0-9._-]*$ ]] || { echo "NuGet packages: no valid package owner '${OWNER}'"; exit 1; }
    FEED_URL="${SERVER%/}/api/packages/${OWNER}/nuget/index.json"
fi
PUSH_URL="${NUGET_FEED_PUSH_URL:-${FEED_URL%/index.json}}"
SET_URL=""
if [ -n "${NUGET_FEED_SET_URL:-}" ]; then
    SET_URL="${NUGET_FEED_SET_URL%/}/gucef-set"
elif [ -n "${SERVER}" ] && [ -n "${CI_PACKAGE_OWNER:-}" ] && ! ${SCRATCH}; then
    SET_URL="${SERVER%/}/api/packages/${CI_PACKAGE_OWNER}/generic/gucef-set"
fi
RID="${CI_NUGET_RID:-}"
if [ -z "${RID}" ]; then
    case "$(uname -m)" in
        aarch64|arm64) RID="linux-arm64" ;;
        *) RID="linux-x64" ;;
    esac
fi
RUN_VERSION=""
if ${SCRATCH}; then
    RUN_VERSION="$(ci_package_version "${REF}" "${CI_RUN_ID:-0}" "${CI_SHA:-${GITHUB_SHA:-}}" | tr '~' '-')"
elif [ "$(git -c safe.directory='*' rev-parse --is-shallow-repository 2>/dev/null)" = "true" ]; then
    echo "NuGet packages: the checkout is shallow: versions need the whole history (fetch-depth: 0)"
    exit 1
fi
COMMIT="${CI_SHA:-${GITHUB_SHA:-$(git -c safe.directory='*' rev-parse HEAD 2>/dev/null)}}"
BUILD_ROOT="${CI_NUGET_BUILD_ROOT:-common/bin/nuget}"
case "${BUILD_ROOT}" in /*) ;; *) BUILD_ROOT="${REPO_ROOT}/${BUILD_ROOT}" ;; esac

WORK="$(umask 077 && mktemp -d "${RUNNER_TEMP:-${TMPDIR:-/tmp}}/ci-nuget.XXXXXX")" || exit 1
trap 'rm -rf "${WORK}"' EXIT
# the token goes to curl from a file that only this user reads
( umask 077 && printf 'X-NuGet-ApiKey: %s\nAuthorization: token %s\n' "${TOKEN}" "${TOKEN}" > "${WORK}/header" )
unset TOKEN

declare -A HAVE=() STATUS=() VERSIONS=() BLOCKED=() MODULE_OF=() SOURCE_VERSION=() KIND=() HASH_OF=() DEPENDS_OF=()
PLANNED=()
BUILD_FILES_PACKAGE="gucef-cmake-dev"
BUILD_ARGS=( -DCMAKE_BUILD_TYPE=RelWithDebInfo -DBUILD_SHARED_LIBS=ON -DCMAKE_POLICY_VERSION_MINIMUM=3.5
             -DCMAKE_EXE_LINKER_FLAGS=-Wl,--build-id -DCMAKE_SHARED_LINKER_FLAGS=-Wl,--build-id
             -DCMAKE_MODULE_LINKER_FLAGS=-Wl,--build-id -DGUCEF_EXPORT_TARGET_PACKAGES=ON )

is_elf() { [ -f "$1" ] && [ ! -L "$1" ] && [ "$(head -c 4 "$1" | od -An -tx1 | tr -d ' \n')" = "7f454c46" ]; }

# stem_of <file>: libgucefCORE.so.0.1.0.0 gives gucefCORE
stem_of()
{
    local name="${1##*/}"
    name="${name#lib}"
    echo "${name%%.so*}"
}

# lowercase <text>
lowercase() { echo "$1" | tr 'A-Z' 'a-z'; }

# the service index of the feed: where the flat container is
if curl -sf --max-time 120 -H @"${WORK}/header" -o "${WORK}/index.json" "${FEED_URL}"; then
    FLAT_URL="$(python3 -I "${TOOLS}" resource --file "${WORK}/index.json" --type PackageBaseAddress/3.0.0)" || FLAT_URL=""
else
    FLAT_URL=""
    echo "WARNING: the service index ${FEED_URL} could not be read: every selected target is built"
fi

# read_plan <target>: sets PLANNED to the packages of the target, the program first, with their versions and kinds
read_plan()
{
    local target module version interface kind package
    PLANNED=()
    while IFS=$'\t' read -r plan_target module version interface kind; do
        [ "${plan_target}" = "$1" ] || continue
        # programs are no packages
        [ "${kind}" = "program" ] && continue
        package="$(ci_cased_package_name "${module}")"
        KIND["${package}"]="${kind}"
        SOURCE_VERSION["${package}"]="0.1.${version%%.g*}"
        SOURCE_VERSION["${package}.dev"]="0.1.${version%%.g*}"
        MODULE_OF["${package}"]="${module}"
        MODULE_OF["${package}.dev"]="${module}"
        case "${kind}" in
            static|headers) PLANNED+=( "${package}.dev" ) ;;
            *) PLANNED+=( "${package}" "${package}.dev" ) ;;
        esac
    done <<< "${PLAN}"
    if [ ${#PLANNED[@]} -gt 0 ]; then
        SOURCE_VERSION["${BUILD_FILES_PACKAGE}"]="${BUILD_FILES_VERSION}"
        MODULE_OF["${BUILD_FILES_PACKAGE}"]=""
        PLANNED+=( "${BUILD_FILES_PACKAGE}" )
    fi
}

# version_of <package>
version_of()
{
    if ${SCRATCH}; then echo "${RUN_VERSION}"; else echo "${SOURCE_VERSION[$1]:-}"; fi
}

# have <package>: the feed or this run has the package in the version wanted
have() { [ -n "${HAVE[$1_$(version_of "$1")]:-}" ]; }

# range_of <package>: the version range a dependency on the package is written with
range_of()
{
    if ${SCRATCH}; then echo "[${RUN_VERSION}]"; else echo "0.1.0"; fi
}

# split_debug <tree> <debug tree>: moves the debug symbols of the binaries of a tree into the debug tree, by build id
split_debug()
{
    local tree="$1" debug="$2" file id
    while IFS= read -r -d '' file; do
        is_elf "${file}" || continue
        id="$(readelf -n "${file}" 2>/dev/null | sed -n 's/.*Build ID: *\([0-9a-f]*\).*/\1/p' | head -n 1)"
        if [ -z "${id}" ]; then
            echo "WARNING: ${file##*/} has no build id, its debug symbols stay in it"
            continue
        fi
        mkdir -p "${debug}/debug/${RID}/.build-id/${id:0:2}"
        objcopy --only-keep-debug --compress-debug-sections "${file}" "${debug}/debug/${RID}/.build-id/${id:0:2}/${id:2}.debug" || return 1
        strip --strip-unneeded "${file}" || return 1
    done < <(find "${tree}" -type f -print0)
}

# cmake_dependencies <config file>: the modules a CMake config package looks for
cmake_dependencies()
{
    sed -n 's/^find_dependency(\([A-Za-z0-9_.+-]*\).*/\1/p' "$1"
}

# linked_packages <stage> <own package> <elf>...: the packages of the modules the files link
linked_packages()
{
    local stage="$1" own="$2" file needed package
    shift 2
    for file in "$@"; do
        for needed in $(readelf -d "${file}" 2>/dev/null | sed -n 's/.*(NEEDED).*\[\(.*\)\]/\1/p'); do
            [ -e "${stage}/lib/${needed}" ] || [ -e "${stage}/plugins/${needed}" ] || continue
            package="$(ci_cased_package_name "$(stem_of "${needed}")")"
            [ "${package}" = "${own}" ] || echo "${package}"
        done
    done | sort -u
}

# pack_package <package> <tree> <description> <dependency id>...: makes the package of the tree, and its symbol package when the
# tree has .pdb files, and pushes them
pack_package()
{
    local package="$1" tree="$2" description="$3" version dependency_args=() dependency nupkg result
    shift 3
    version="$(version_of "${package}")"
    [ -n "${version}" ] || { echo "${package}: Project.xml does not list it for this target (regenerate the project files)"; return 1; }
    if have "${package}"; then
        rm -rf "${tree}"
        return 0
    fi
    local depends=""
    for dependency in "$@"; do
        [ -n "${dependency}" ] || continue
        dependency_args+=( --dependency "${dependency%%=*}:${dependency#*=}" )
        depends="${depends:+${depends},}${dependency%%=*}"
    done
    nupkg="${WORK}/${package}.${version}.nupkg"
    result="$(python3 -I "${TOOLS}" pack --id "${package}" --version "${version}" --tree "${tree}" --out "${nupkg}" \
              --description "${description}" --commit "${COMMIT}" "${dependency_args[@]}")" || { echo "${package}: packing failed"; return 1; }
    HASH_OF["${package}_${version}"]="$(echo "${result}" | python3 -I -c 'import json,sys; print(json.load(sys.stdin)["sha256"])')"
    DEPENDS_OF["${package}_${version}"]="${depends}"
    local symbols="${WORK}/${package}.${version}.snupkg"
    if python3 -I "${TOOLS}" pack --id "${package}" --version "${version}" --tree "${tree}" --out "${symbols}" --symbols \
            --description "${description}" --commit "${COMMIT}" > /dev/null; then
        :
    else
        rm -f "${symbols}"
    fi
    rm -rf "${tree}"
    publish "${package}" "${version}" "${nupkg}" "${symbols}" || return 1
    HAVE["${package}_${version}"]=1
}

# publish <package> <version> <nupkg> <snupkg>: uploads the package, and its symbol package when there is one
publish()
{
    local package="$1" version="$2" nupkg="$3" symbols="$4" code location
    if [ -n "${BLOCKED[${package}]:-}" ]; then
        if ! ${PUBLISH_FAILED}; then
            echo "${package}: held back, failed: ${BLOCKED[${package}]}"
            STATUS["${package}"]=blocked
            rm -f "${nupkg}" "${symbols}"
            return 0
        fi
        echo "${package}: published although these tests failed: ${BLOCKED[${package}]}"
    fi
    if [ -n "${CI_NUGET_KEEP_DIR:-}" ]; then
        location="${CI_NUGET_KEEP_DIR}/flat/$(lowercase "${package}")/$(lowercase "${version}")"
        mkdir -p "${location}" && cp "${nupkg}" "${location}/$(lowercase "${package}").$(lowercase "${version}").nupkg"
        [ -f "${symbols}" ] && cp "${symbols}" "${location}/"
    fi
    STATUS["${package}"]=published
    if [ -n "${DRY_RUN}" ]; then
        echo "${package}: made ${package} ${version} ($(du -h "${nupkg}" | cut -f1)), not uploaded (dry run)"
    else
        code="$(curl -s -o "${WORK}/response" -w '%{http_code}' --max-time 900 -H @"${WORK}/header" -X PUT --upload-file "${nupkg}" "${PUSH_URL}")"
        case "${code}" in
            200|201|202) echo "${package}: uploaded ${version} to ${OWNER}" ;;
            409) echo "${package}: unchanged, ${OWNER} has this version"; STATUS["${package}"]=unchanged ;;
            *) STATUS["${package}"]=missing; echo "${package}: upload failed (HTTP ${code}): $(head -c 300 "${WORK}/response")"; rm -f "${nupkg}" "${symbols}"; return 1 ;;
        esac
        if [ -f "${symbols}" ] && [ "${STATUS[${package}]}" = "published" ]; then
            code="$(curl -s -o "${WORK}/response" -w '%{http_code}' --max-time 900 -H @"${WORK}/header" -X PUT --upload-file "${symbols}" "${PUSH_URL}/symbolpackage")"
            case "${code}" in
                200|201|202|409) ;;
                *) echo "${package}: the symbol package was refused (HTTP ${code}): $(head -c 300 "${WORK}/response")" ;;
            esac
        fi
    fi
    rm -f "${nupkg}" "${symbols}"
}

# make_dev <module> <runtime package or ''> <development tree> <debug tree> [plugin]: the .dev package of a module, from what
# 'cmake --install' put into the development tree
make_dev()
{
    local module="$1" runtime="$2" devstage="$3" debug="$4" plugin="${5:-}" package dev tree share config dependency dependencies=()
    package="$(ci_cased_package_name "${module}")"
    dev="${package}.dev"
    if have "${dev}"; then
        return 0
    fi
    tree="${WORK}/tree-${dev}"
    share="${tree}/build/native/share/gucef"
    mkdir -p "${tree}/build/native"
    if [ -n "${debug}" ] && [ -d "${debug}/debug" ]; then
        cp -a "${debug}/debug" "${tree}/" || return 1
    fi
    config="${devstage}/lib/cmake/${module}/${module}Config.cmake"
    dependencies+=( "${BUILD_FILES_PACKAGE}=$(range_of "${BUILD_FILES_PACKAGE}")" )
    [ -n "${runtime}" ] && dependencies+=( "${runtime}=[$(version_of "${runtime}")]" )
    if [ -f "${config}" ]; then
        mkdir -p "${tree}/build/native/lib/cmake" "${share}/modules/${module}"
        cp -a "${devstage}/lib/cmake/${module}" "${tree}/build/native/lib/cmake/" || return 1
        if [ -n "${plugin}" ]; then
            # the binary of a plugin is in plugins/
            sed -i "s#/lib/lib${module}\.so#/plugins/lib${module}.so#g" "${tree}/build/native/lib/cmake/${module}/"*.cmake || return 1
        fi
        if [ -d "${devstage}/include/${module}" ]; then
            mkdir -p "${tree}/build/native/include"
            cp -a "${devstage}/include/${module}" "${tree}/build/native/include/" || return 1
        fi
        if [ -f "${devstage}/lib/lib${module}.a" ]; then
            cp -a "${devstage}/lib/lib${module}.a" "${tree}/build/native/lib/" || return 1
        fi
        if [ -d "${devstage}/share/gucef/data/${module}" ]; then
            mkdir -p "${share}/data"
            cp -a "${devstage}/share/gucef/data/${module}" "${share}/data/" || return 1
        fi
        python3 -I "${REPO_ROOT}/projects/CI/scripts/ci_package_plan.py" --repo "${REPO_ROOT}" --descriptor "${module}" \
            > "${share}/modules/${module}/ModuleInfo.xml" || return 1
        for dependency in $(cmake_dependencies "${config}" | sort -u); do
            dependencies+=( "$(ci_cased_package_name "${dependency}").dev=$(range_of "${dependency}")" )
        done
    elif [ -z "${runtime}" ]; then
        echo "${dev}: the build installed no CMake package for ${module}"
        return 1
    fi
    pack_package "${dev}" "${tree}" "GUCEF ${module}: headers, CMake package and debug symbols" "${dependencies[@]}"
}

# make_build_files: the package with the build files the CMake packages need
make_build_files()
{
    local tree root
    if have "${BUILD_FILES_PACKAGE}"; then
        return 0
    fi
    tree="${WORK}/tree-${BUILD_FILES_PACKAGE}"
    root="${tree}/build/native/share/gucef"
    mkdir -p "${root}/projects/CMake" "${root}/common/test"
    cp -a projects/CMake/*.cmake projects/CMake/Utils projects/CMake/Templates projects/CMake/ProjectGenTemplates "${root}/projects/CMake/" || return 1
    cp -a common/include "${root}/common/" || return 1
    cp -a common/test/include "${root}/common/test/" || return 1
    pack_package "${BUILD_FILES_PACKAGE}" "${tree}" "GUCEF build files"
}

# make_module <stage> <lib|plugins> <stem> <development tree>: the package of a library or plugin and its .dev package
make_module()
{
    local stage="$1" dir="$2" stem="$3" devstage="$4" package tree debug file files=() plugin="" target linked dependencies=() dependency
    package="$(ci_cased_package_name "${stem}")"
    if have "${package}" && have "${package}.dev"; then
        return 0
    fi
    [ "${dir}" = "plugins" ] && plugin=plugin
    tree="${WORK}/tree-${package}"
    debug="${WORK}/debug-${package}"
    target="${tree}/runtimes/${RID}/native"
    [ -n "${plugin}" ] && target="${target}/plugins"
    mkdir -p "${target}" "${debug}"
    for file in "${stage}/${dir}/lib${stem}.so" "${stage}/${dir}/lib${stem}.so."*; do
        [ -e "${file}" ] || [ -L "${file}" ] || continue
        cp -a "${file}" "${target}/"
    done
    for file in "${target}/"*; do
        is_elf "${file}" && files+=( "${file}" )
    done
    split_debug "${tree}" "${debug}" || return 1
    linked="$(linked_packages "${stage}" "${package}" "${files[@]}")"
    for dependency in ${linked}; do
        dependencies+=( "${dependency}=$(range_of "${dependency}")" )
    done
    pack_package "${package}" "${tree}" "GUCEF module ${stem}" "${dependencies[@]}" || return 1
    make_dev "${stem}" "${package}" "${devstage}" "${debug}" ${plugin} || return 1
    rm -rf "${debug}"
}

# install_header_modules <development tree> <log>: header locations are not part of the build of a target, they are
# installed through their module root
install_header_modules()
{
    local devstage="$1" log="$2" config dependency build more=true
    while ${more}; do
        more=false
        for config in "${devstage}/lib/cmake/"*/*Config.cmake; do
            [ -f "${config}" ] || continue
            for dependency in $(cmake_dependencies "${config}"); do
                [ -d "${devstage}/lib/cmake/${dependency}" ] && continue
                [ -d "projects/CMake/modules/${dependency}" ] || continue
                build="${BUILD_ROOT}/module-${dependency}"
                cmake -S "projects/CMake/modules/${dependency}" -B "${build}" -G Ninja "${BUILD_ARGS[@]}" -DCMAKE_PREFIX_PATH="${devstage}" "${LAUNCHER[@]}" >> "${log}" 2>&1 \
                    && ninja -C "${build}" >> "${log}" 2>&1 \
                    && cmake --install "${build}" --prefix "${devstage}" >> "${log}" 2>&1 \
                    || return 1
                rm -rf "${build}"
                [ -d "${devstage}/lib/cmake/${dependency}" ] || return 1
                more=true
            done
        done
    done
}

# make_target <target>: builds the target and makes the packages of its modules and plugins and of its static libraries and
# header locations. The program itself is no package
make_target()
{
    local target="$1" program package build stage devstage file dir planned
    program="${target#GUCEF_exe_}"
    package="$(ci_cased_package_name "${target}")"
    build="${BUILD_ROOT}/${target}"
    stage="${WORK}/stage-${package}"
    devstage="${WORK}/devstage-${package}"

    cmake -S "projects/CMake/targets/${target}" -B "${build}" -G Ninja "${BUILD_ARGS[@]}" "${LAUNCHER[@]}" > "${WORK}/${package}.log" 2>&1 \
        && ninja -C "${build}" >> "${WORK}/${package}.log" 2>&1 \
        && cmake --install "${build}" --prefix "${devstage}" >> "${WORK}/${package}.log" 2>&1 \
        && install_header_modules "${devstage}" "${WORK}/${package}.log" \
        || { tail -n 40 "${WORK}/${package}.log"; echo "${package}: the build of ${target} failed"; return 1; }
    bash "${STAGE_SCRIPT}" "${stage}" --program "${program}" "${build}" >> "${WORK}/${package}.log" 2>&1 \
        || { tail -n 40 "${WORK}/${package}.log"; echo "${package}: staging failed"; return 1; }
    rm -rf "${build}"

    for dir in lib plugins; do
        for file in "${stage}/${dir}/"lib*.so*; do
            [ -e "${file}" ] || continue
            [ "${dir}" = "lib" ] && [ -e "${stage}/plugins/${file##*/}" ] && continue
            make_module "${stage}" "${dir}" "$(stem_of "${file}")" "${devstage}" || return 1
        done
    done
    # static libraries and header locations: a .dev package only
    for planned in "${!KIND[@]}"; do
        case "${KIND[${planned}]}" in
            static|headers) make_dev "${MODULE_OF[${planned}]}" "" "${devstage}" "" || return 1 ;;
        esac
    done
    make_build_files || return 1
    rm -rf "${stage}" "${devstage}"
}

echo "NuGet packages for ${OWNER} at ${FEED_URL}$(${SCRATCH} && echo ", scratch version ${RUN_VERSION}")"

# what each selected target consists of
PLAN_ARGS=( --also projects/CI/scripts/ci_nuget.sh --also projects/CI/scripts/ci_nuget_tools.py --also projects/CI/scripts/ci_names.sh
            --also projects/CMake/GUCEFBuildSetup.cmake --also projects/CMake/ConfigureBuild.cmake
            --also projects/CMake/Utils/GUCEFConfigTargets.cmake --also projects/CI/scripts/ci_package_plan.py
            --also infra/k3s/gucef_service/scripts/stage_install.sh )
while read -r target service; do
    PLAN_ARGS+=( --target "${target}" )
done <<< "${SELECTION}"
PLAN="$(python3 -I "${SCRIPTS_DIR}/ci_package_plan.py" --repo "${REPO_ROOT}" "${PLAN_ARGS[@]}")" \
    || { echo "NuGet packages: the packages could not be determined"; exit 1; }
BUILD_FILES_VERSION="$(git -c safe.directory='*' log -1 --format='%ct' -- ':(glob)projects/CMake/*.cmake' \
    projects/CMake/Utils projects/CMake/Templates projects/CMake/ProjectGenTemplates common/include common/test/include projects/CI/scripts/ci_nuget.sh)"
[ -n "${BUILD_FILES_VERSION}" ] || { echo "NuGet packages: no commit touches the build files"; exit 1; }
BUILD_FILES_VERSION="0.1.${BUILD_FILES_VERSION}"

# what the feed holds. A dry run compares with nothing and so builds everything
feed_versions()
{
    local package="$1" code
    [ -n "${FLAT_URL}" ] || return 0
    code="$(curl -s -o "${WORK}/versions.json" -w '%{http_code}' --max-time 120 -H @"${WORK}/header" "${FLAT_URL%/}/$(lowercase "${package}")/index.json")"
    case "${code}" in
        200) python3 -I "${TOOLS}" versions --file "${WORK}/versions.json" ;;
        404) ;;
        *) echo "WARNING: the versions of ${package} could not be read (HTTP ${code}): it is built" >&2 ;;
    esac
}

declare -A SEEN=()
while read -r target service; do
    read_plan "${target}"
    for planned in "${PLANNED[@]}"; do
        [ -n "${SEEN[${planned}]:-}" ] && continue
        SEEN["${planned}"]=1
        VERSIONS["${planned}"]="$(version_of "${planned}")"
        if [ -z "${DRY_RUN}" ]; then
            while read -r found; do
                [ -n "${found}" ] && HAVE["${planned}_${found}"]=1
            done < <(feed_versions "${planned}")
        fi
        if [ -n "${HAVE[${planned}_${VERSIONS[${planned}]}]:-}" ]; then
            STATUS["${planned}"]=unchanged
        else
            STATUS["${planned}"]=missing
        fi
    done
done <<< "${SELECTION}"

# the packages of the run, as the package set lists them: package, version, module, whether it is a tool (never for NuGet)
: > "${WORK}/set.tsv"
for planned in "${!STATUS[@]}"; do
    printf '%s\t%s\t%s\t%s\n' "${planned}" "${VERSIONS[${planned}]}" "${MODULE_OF[${planned}]}" false >> "${WORK}/set.tsv"
done
sort -u "${WORK}/set.tsv" -o "${WORK}/set.tsv"

SET_SCRIPT="${SCRIPTS_DIR}/ci_package_set.py"
HAVE_LATEST_SET=false
if [ -n "${SET_URL}" ] && [ -z "${DRY_RUN}" ] && ! ${SCRATCH}; then
    code="$(curl -s -o "${WORK}/latest.xml" -w '%{http_code}' --max-time 120 -H @"${WORK}/header" "${SET_URL}/latest-nuget/set-nuget.xml")"
    [ "${code}" = "200" ] && HAVE_LATEST_SET=true
fi

publish_list=""
for planned in "${!STATUS[@]}"; do
    [ "${STATUS[${planned}]}" = "missing" ] && [ -n "${MODULE_OF[${planned}]}" ] && publish_list="${publish_list:+${publish_list},}${MODULE_OF[${planned}]}"
done
# packages the feed holds that no package set vouches for yet are tested too before they become part of one
if [ -z "${DRY_RUN}" ] && ! ${SCRATCH} && [ -n "${SET_URL}" ]; then
    if ${HAVE_LATEST_SET}; then
        unvetted="$(python3 -I "${SET_SCRIPT}" has "${WORK}/latest.xml" "${WORK}/set.tsv")" || exit 1
    else
        unvetted="$(cut -f3 "${WORK}/set.tsv" | sed '/^$/d' | sort -u)"
    fi
    for module in ${unvetted}; do
        publish_list="${publish_list:+${publish_list},}${module}"
    done
fi

TESTS_FAILED=false
rm -rf "${REPORT_ROOT}/nuget-packages"
if [ -n "${publish_list}" ] && ! { [ -n "${SKIP_TESTS}" ] && { [ -n "${DRY_RUN}" ] || [ -n "${CI_NUGET_KEEP_DIR:-}" ]; }; }; then
    ci_package_tests "${publish_list}" nuget-packages
    case $? in
        2) echo "NuGet packages: the tests could not be determined"; exit 1 ;;
        3) echo "NuGet packages: the test results could not be evaluated, nothing is published"; exit 1 ;;
    esac
    while IFS=$'\t' read -r module failed_tests; do
        [ -n "${module}" ] || continue
        BLOCKED["$(ci_cased_package_name "${module}")"]="${failed_tests}"
        BLOCKED["$(ci_cased_package_name "${module}").dev"]="${failed_tests}"
        TESTS_FAILED=true
    done <<< "${GATE}"
fi

# ---------------------------------------------------------------------------
# Build and publish, one target after the other
# ---------------------------------------------------------------------------
FAILED=""
HELD=""
: > "${WORK}/programs.tsv"
while read -r target service; do
    package="$(ci_cased_package_name "${target}")"
    read_plan "${target}"
    if [ ${#PLANNED[@]} -eq 0 ]; then
        echo "${package}: its packages could not be determined"
        FAILED="${FAILED} ${package}"
        printf '%s\t%s\t%s\t%s\t%s\n' "${target}" "${package}" "failed" "" "" >> "${WORK}/programs.tsv"
        continue
    fi
    missing=()
    unblocked=0
    held_by=""
    for planned in "${PLANNED[@]}"; do
        if [ -z "${HAVE[${planned}_$(version_of "${planned}")]:-}" ]; then
            missing+=( "${planned}" )
            [ -z "${BLOCKED[${planned}]:-}" ] && unblocked=$((unblocked + 1))
        fi
        [ -n "${BLOCKED[${planned}]:-}" ] && held_by="${held_by},${BLOCKED[${planned}]}"
    done
    held_by="$(echo "${held_by}" | tr ',' '\n' | sed '/^$/d' | sort -u | tr '\n' ',' | sed 's/,$//')"
    ok=true
    if [ ${#missing[@]} -eq 0 ]; then
        [ -n "${held_by}" ] || echo "${package}: not built, ${OWNER} has all its ${#PLANNED[@]} packages"
    elif [ ${unblocked} -eq 0 ] && ! ${PUBLISH_FAILED}; then
        for planned in "${missing[@]}"; do
            STATUS["${planned}"]=blocked
        done
    else
        echo "::group::${package}: ${#missing[@]} of ${#PLANNED[@]} packages to make: ${missing[*]}"
        make_target "${target}" || ok=false
        if ${ok}; then
            for planned in "${missing[@]}"; do
                [ -n "${HAVE[${planned}_$(version_of "${planned}")]:-}" ] && continue
                echo "${planned}: Project.xml lists it for ${target}, but the build did not make it"
                ok=false
            done
        fi
        echo "::endgroup::"
    fi
    if ! ${ok}; then
        FAILED="${FAILED} ${package}"
        status=failed
    elif [ -n "${held_by}" ] && ! ${PUBLISH_FAILED}; then
        echo "${package}: held back, failed: ${held_by}"
        status=blocked
    else
        status=unchanged
        [ ${#missing[@]} -gt 0 ] && status=published
    fi
    [ -n "${held_by}" ] && HELD="${HELD:+${HELD},}\"${package}\":[\"${held_by//,/\",\"}\"]"
    printf '%s\t%s\t%s\t%s\t%s\n' "${target}" "${package}" "${status}" "${held_by}" "" >> "${WORK}/programs.tsv"
done <<< "${SELECTION}"

if [ -n "${GITHUB_OUTPUT:-}" ]; then
    echo "manifest={}" >> "${GITHUB_OUTPUT}"
    echo "blocked={${HELD}}" >> "${GITHUB_OUTPUT}"
fi

# ---------------------------------------------------------------------------
# The report: that of the tests, with what was published or held back
# ---------------------------------------------------------------------------
: > "${WORK}/packages.tsv"
for planned in "${!STATUS[@]}"; do
    status="${STATUS[${planned}]}"
    [ "${status}" = "missing" ] && status=failed
    reasons=""
    [ "${status}" = "unchanged" ] || reasons="${BLOCKED[${planned}]:-}"
    printf '%s\t%s\t%s\t%s\t%s\n' "${planned}" "${MODULE_OF[${planned}]}" "${VERSIONS[${planned}]}" "${status}" "${reasons}" >> "${WORK}/packages.tsv"
done
mkdir -p "${REPORT_ROOT}/nuget-packages"
OWNER="${OWNER}" DISTRIBUTION="nuget" ARCH="${RID}" \
SCRATCH="${SCRATCH}" PUBLISH_FAILED="${PUBLISH_FAILED}" CELL=nuget-packages FEED=nuget \
JOB_FAILED="$([ -n "${FAILED}" ] || ${TESTS_FAILED} && echo true || echo false)" \
RUN_ID="${CI_RUN_ID:-}" COMMIT="${COMMIT}" REF="${REF}" \
python3 -I "${SCRIPTS_DIR}/ci_package_report.py" "${REPORT_ROOT}/nuget-packages/report.json" "${WORK}/packages.tsv" "${WORK}/programs.tsv"
ci_upload_report "${CI_REPORT_UPLOAD_URL:-}" "${REPORT_TOKEN}" "${CI_RUN_ID:-local}-nuget-packages" "${WORK}" \
    "${REPORT_ROOT}/nuget-packages/report.json" "${REPORT_ROOT}/nuget-packages/"*.log.gz

if [ -z "${DRY_RUN}" ]; then
    echo "nuget source: dotnet nuget add source ${FEED_URL}   (ProjectGenerator: <Feed Type=\"nuget\" Url=\"${FEED_URL}\" />)"
fi
if ${TESTS_FAILED}; then
    if ${PUBLISH_FAILED}; then
        echo "NuGet packages: tests failed; published anyway (CI_PUBLISH_FAILED_TESTS)"
    else
        echo "NuGet packages: tests failed; what depends on them was held back"
    fi
fi
[ -n "${FAILED}" ] && echo "NuGet packages: FAILED:${FAILED}"
if [ -n "${FAILED}" ] || ${TESTS_FAILED}; then
    exit 1
fi

# ---------------------------------------------------------------------------
# The package set: only of a run in which everything was made and every test passed
# ---------------------------------------------------------------------------
if ${PUBLISH_FAILED} || { ${SCRATCH} && [ -z "${CI_NUGET_KEEP_DIR:-}" ]; }; then
    echo "NuGet packages: done"
    exit 0
fi
# the checksums of the packages: those this run made, and for the others the file of the feed
: > "${WORK}/hashes.tsv"
while IFS=$'\t' read -r package version _ _; do
    entry="${package}_${version}"
    if [ -z "${HASH_OF[${entry}]:-}" ]; then
        location="$(lowercase "${package}")/$(lowercase "${version}")/$(lowercase "${package}").$(lowercase "${version}").nupkg"
        if [ -n "${FLAT_URL}" ] && curl -sf --max-time 900 -H @"${WORK}/header" -o "${WORK}/fetched.nupkg" "${FLAT_URL%/}/${location}"; then
            HASH_OF["${entry}"]="$(sha256sum "${WORK}/fetched.nupkg" | cut -d' ' -f1)"
            DEPENDS_OF["${entry}"]="$(python3 -I "${TOOLS}" dependencies --file "${WORK}/fetched.nupkg")"
            rm -f "${WORK}/fetched.nupkg"
        fi
    fi
    printf '%s\t%s\t%s\t%s\n' "${package}" "${version}" "${HASH_OF[${entry}]:-}" "${DEPENDS_OF[${entry}]:-}" >> "${WORK}/hashes.tsv"
done < "${WORK}/set.tsv"
SNAPSHOT="${CI_RUN_ID:-local}"
python3 -I "${TOOLS}" write-set --packages "${WORK}/set.tsv" --hashes "${WORK}/hashes.tsv" --snapshot "${SNAPSHOT}" \
    --revision "${COMMIT}" --out "${WORK}/set-nuget.xml" || exit 1
if [ -n "${CI_NUGET_KEEP_DIR:-}" ]; then
    mkdir -p "${CI_NUGET_KEEP_DIR}/sets/latest-nuget"
    cp "${WORK}/set-nuget.xml" "${CI_NUGET_KEEP_DIR}/sets/latest-nuget/set-nuget.xml"
    echo "Package set: ${CI_NUGET_KEEP_DIR}/sets/latest-nuget/set-nuget.xml"
fi
if [ -n "${SET_URL}" ] && [ -z "${DRY_RUN}" ] && ! ${SCRATCH}; then
    upload_set()
    {
        local code
        code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 120 -H @"${WORK}/header" -X PUT --upload-file "$1" "${SET_URL}/$2/set-nuget.xml")"
        if [ "${code}" = "409" ]; then
            curl -s -o /dev/null --max-time 60 -H @"${WORK}/header" -X DELETE "${SET_URL}/$2/set-nuget.xml"
            code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 120 -H @"${WORK}/header" -X PUT --upload-file "$1" "${SET_URL}/$2/set-nuget.xml")"
        fi
        [ "${code}" = "201" ] || [ "${code}" = "200" ] || { echo "Package set: upload of $2 failed (HTTP ${code})"; return 1; }
    }
    upload_set "${WORK}/set-nuget.xml" "${SNAPSHOT}" || exit 1
    echo "Package set: published ${SNAPSHOT}"
    if ! ${HAVE_LATEST_SET} || python3 -I "${SET_SCRIPT}" covers "${WORK}/set-nuget.xml" "${WORK}/latest.xml"; then
        upload_set "${WORK}/set-nuget.xml" "latest-nuget" || exit 1
        echo "Package set: it is the latest"
    else
        echo "Package set: the latest one is left as it is, this run did not cover all its packages"
    fi
fi
echo "NuGet packages: done"
