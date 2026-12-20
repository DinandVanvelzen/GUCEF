#!/bin/bash
# Builds executable targets (projects/CMake/targets/GUCEF_exe_*) and uploads RPM packages to the RPM registry of
# Forgejo (/api/packages/<owner>/rpm). It is the RPM counterpart of ci_deb.sh and follows the same rules; the package
# names preserve module casing (gucefCORE, gucefCORE-devel, gucef-dstorepluginJSONPARSER), with the same contents and layout.
# Each module is a package of its own, and dnf brings a program what it needs through its dependencies:
#   a library        <module>: /opt/gucef/lib/lib<module>.so*
#   a plugin         <plugin>: /opt/gucef/plugins/lib<plugin>.so*
#   a program        <program>: /opt/gucef/<program>/ with bin/, config/, data/ and plugins/ (links to its plugins), and a
#                    link /usr/bin/<program>. It requires the libraries it links, every plugin its target builds,
#                    and the extra programs of its service file (each a program package)
# The libraries and plugins require the modules they link and, through the soname dependencies rpm adds for binaries, the
# libraries of the distribution.
# Every package has a -devel package of the same version beside it, for building against and for debugging:
#   <module>-devel   the headers (/opt/gucef/include/<module>), the CMake config package (/opt/gucef/lib/cmake/<module>),
#                    the module definition for ProjectGenerator (/opt/gucef/share/gucef/modules/<module>), the data
#                    files, and the debug symbols of the binary (/usr/lib/debug/.build-id)
#   <program>-devel  the debug symbols of the program
# Static libraries and header locations have a -devel package only. gucef-cmake-devel holds the build files the CMake
# packages need (/opt/gucef/share/gucef). The binaries are built once, as RelWithDebInfo, and stripped of the symbols.
# A package provides gucef-module(<module>) for the module it is made of, which is how a feed without a package set tells
# ProjectGenerator which modules a package has.
# The version of a package is the version of ci_package_plan.py and its release is 1.
# A run of a published branch in which every test passed publishes a package set: the list of all packages of the run
# with their versions and checksums (ci_rpm_repo.py write-set), in the generic registry as gucef-set/<run id>/set-rpm.xml and,
# when it has every package the latest one has, as gucef-set/latest-<group>/set-rpm.xml. Builds that use published
# packages take them from such a set.
# Which packages a target consists of and their versions come from Project.xml and the history (ci_package_plan.py),
# before anything is compiled: a package of a published branch has the version of the last commit that changed what it is
# made of, 0.1.0+<commit time>.g<commit>. A target is built only when the feed lacks one of its packages, and only the
# packages the feed lacks are uploaded. A package requires a library by name and by interface
# (<library>-abi-<fingerprint of its headers>, which the library package provides): a change that keeps the headers
# replaces only the package of the library. In a scratch run every package has the version of the run, since the scratch
# packages are deleted by age.
# Tests gate the publication. Before anything is uploaded, the tests of the modules that are about to be published, and
# of the modules that depend on them, are built and run (ci_cell.sh, RelWithDebInfo as the packages are). So are those of
# packages the feed holds but the latest package set does not. A failed test of a
# module holds back that module and everything that depends on it; unrelated packages and programs are published.
# CI_PUBLISH_FAILED_TESTS publishes them anyway. A package held back is missing from the feed, so the next run tests it
# again.
# A run of a published branch uploads to the owner of the repository; a run of any other ref (a scratch snapshot) uploads
# to the scratch owner, whose packages are deleted after a day (infra/k3s/forgejo/package-retention).
# Environment:
#   CI_PACKAGES          comma separated programs or targets, 'all': every executable target of the platform that is not
#                        a test application
#   CI_IMAGES            images of images.json that the run builds afterwards: their targets are packaged too
#   CI_PACKAGE_OWNER     owner of the packages of published branches
#   CI_SCRATCH_OWNER     owner of the packages of every other ref (default ci-scratch)
#   CI_PACKAGE_TOKEN     token that may write packages of that owner, or CI_PACKAGE_TOKEN_FILE: a file holding it.
#                        Without one nothing is built
#   CI_SERVER_URL        URL of the Forgejo server
#   CI_REF, CI_SHA, CI_RUN_ID   ref, commit and id of the run
#   CI_PUSH_BRANCHES     comma separated published branches (default master,main)
# Optional:
#   CI_RPM_GROUP         group of the RPM registry: the repository is <registry>/<group>, its metadata <registry>/<group>/repodata
#                        (default: none, the repository of the owner)
#   CI_PUBLISH_FAILED_TESTS  true: publish even what a failed test would hold back (default false)
#   CI_REPORT_UPLOAD_URL, CI_REPORT_TOKEN (or CI_REPORT_TOKEN_FILE)   where the report goes, as in ci_cell.sh: the test
#                        results and what was published or held back, package ci-reports, version <run id>-rpm-packages
#   CI_REPORT_DIR        root of the reports (default ci-report): <root>/rpm-packages/report.json
#   CI_MATRIX_DIR        directory with images.json (default projects/CI/matrix)
#   CI_TARGET_LIST_DIR   directory with one folder per target of the platform (default projects/CI/targets/linux64)
#   CI_RPM_BUILD_ROOT    where the targets are built, one directory each, removed again (default common/bin/rpm)
#   CI_RPM_DRY_RUN=1     builds the packages and uploads nothing
#   CI_RPM_KEEP_DIR      keeps a copy of every package that is made there. A dry run also writes the repository metadata
#                        (repodata/) and the package set (sets/latest-<group>/set-rpm.xml) there, which makes it a package feed a
#                        build can use
#   CI_RPM_SKIP_TESTS=1  only with a dry run: builds the packages without running tests
# Writes group=<name>, manifest=<JSON: for each program of CI_IMAGES, the packages (<name>_<version>-<release>) it needs>
# and blocked=<JSON: for each program a failed test concerns, those tests; such a program is in the manifest only when
# it was published anyway> to GITHUB_OUTPUT. A target that fails does not stop
# the others; the exit code is non-zero when any build, upload or test failed.

set -u
REPO_ROOT="${GITHUB_WORKSPACE:-$(pwd)}"
cd "${REPO_ROOT}" || exit 1
SCRIPTS_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPTS_DIR}/ci_names.sh"
source "$(dirname "${BASH_SOURCE[0]}")/ci_package_common.sh"
source "$(dirname "${BASH_SOURCE[0]}")/ci_rpm_pack.sh"
MATRIX_DIR="${CI_MATRIX_DIR:-projects/CI/matrix}"
TARGET_LIST_DIR="${CI_TARGET_LIST_DIR:-projects/CI/targets/linux64}"
STAGE_SCRIPT="${REPO_ROOT}/infra/k3s/gucef_service/scripts/stage_install.sh"
DRY_RUN="${CI_RPM_DRY_RUN:-}"

GROUP="${CI_RPM_GROUP:-}"
[[ "${GROUP}" =~ ^[A-Za-z0-9._-]*$ ]] || { echo "RPM packages: no valid group '${GROUP}'"; exit 1; }
# names the series of the package sets
DISTRIBUTION="${GROUP:-rpm}"
RELEASE=1
[ -n "${GITHUB_OUTPUT:-}" ] && echo "group=${GROUP}" >> "${GITHUB_OUTPUT}"

wanted="$(echo "${CI_PACKAGES:-},${CI_IMAGES:-}" | tr -d ', ')"
[ -n "${wanted}" ] || { echo "No packages requested"; exit 0; }

TOKEN="$(ci_read_secret "${CI_PACKAGE_TOKEN:-}" "${CI_PACKAGE_TOKEN_FILE:-}")"
unset CI_PACKAGE_TOKEN CI_PACKAGE_TOKEN_FILE
REPORT_TOKEN="$(ci_read_secret "${CI_REPORT_TOKEN:-}" "${CI_REPORT_TOKEN_FILE:-}")"
unset CI_REPORT_TOKEN CI_REPORT_TOKEN_FILE
PUBLISH_FAILED=false
case "${CI_PUBLISH_FAILED_TESTS:-}" in true|1) PUBLISH_FAILED=true ;; esac
REPORT_ROOT="${CI_REPORT_DIR:-ci-report}"
case "${REPORT_ROOT}" in /*) ;; *) REPORT_ROOT="${REPO_ROOT}/${REPORT_ROOT}" ;; esac
if [ -z "${DRY_RUN}" ] && [ -z "${TOKEN}" ]; then
    echo "RPM packages: skipped, CI_PACKAGE_TOKEN is not set (infra/k3s/forgejo/setup.sh sets the secret)"
    exit 0
fi

need=""
command -v cmake >/dev/null || need="${need} cmake"
command -v ninja >/dev/null || need="${need} ninja-build"
command -v patchelf >/dev/null || need="${need} patchelf"
command -v objcopy >/dev/null || need="${need} binutils"
command -v rpmbuild >/dev/null || need="${need} rpm"
command -v ccache >/dev/null || need="${need} ccache"
command -v python3 >/dev/null || need="${need} python3"
if [ -n "${need}" ]; then
    echo "Installing:${need}"
    SUDO=""
    [ "$(id -u)" -eq 0 ] || SUDO="sudo -n"
    ${SUDO} apt-get update -qq && ${SUDO} apt-get install -y -qq ${need} >/dev/null || echo "WARNING: could not install${need}"
fi
for tool in cmake ninja patchelf rpmbuild objcopy readelf python3 curl; do
    command -v "${tool}" >/dev/null || { echo "RPM packages: ${tool} is not installed"; exit 1; }
done
# the targets share most of their libraries: ccache compiles each source once
LAUNCHER=()
if command -v ccache >/dev/null; then
    LAUNCHER=( -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache )
fi

# ---------------------------------------------------------------------------
# The targets: those of CI_PACKAGES and those behind CI_IMAGES. One line each: target, service file or '-'
# ---------------------------------------------------------------------------
SELECTION="$(CI_PACKAGES="${CI_PACKAGES:-}" CI_IMAGES="${CI_IMAGES:-}" python3 -I "$(dirname "${BASH_SOURCE[0]}")/ci_select_targets.py" "${MATRIX_DIR}/images.json" "${TARGET_LIST_DIR}")" || exit 1
[ -n "${SELECTION}" ] || { echo "RPM packages: nothing selected"; exit 0; }

SCRATCH=false
REF="${CI_REF:-${GITHUB_REF:-}}"
if ci_scratch_ref "${REF}"; then
    SCRATCH=true
    OWNER="${CI_SCRATCH_OWNER:-ci-scratch}"
else
    OWNER="${CI_PACKAGE_OWNER:-}"
fi
RUN_VERSION="$(ci_package_version "${REF}" "${CI_RUN_ID:-0}" "${CI_SHA:-${GITHUB_SHA:-}}")"
if ! ${SCRATCH} && [ "$(git -c safe.directory='*' rev-parse --is-shallow-repository 2>/dev/null)" = "true" ]; then
    echo "RPM packages: the checkout is shallow: versions need the whole history (fetch-depth: 0)"
    exit 1
fi
[[ "${OWNER}" =~ ^[A-Za-z0-9][A-Za-z0-9._-]*$ ]] || { echo "RPM packages: no valid package owner '${OWNER}'"; exit 1; }
SERVER="${CI_SERVER_URL:-}"
REPO_URL="${SERVER%/}/api/packages/${OWNER}/rpm${GROUP:+/${GROUP}}"
UPLOAD_URL="${REPO_URL}/upload"
ARCH="$(uname -m)"
BUILD_ROOT="${CI_RPM_BUILD_ROOT:-common/bin/rpm}"
case "${BUILD_ROOT}" in /*) ;; *) BUILD_ROOT="${REPO_ROOT}/${BUILD_ROOT}" ;; esac

WORK="$(umask 077 && mktemp -d "${RUNNER_TEMP:-${TMPDIR:-/tmp}}/ci-rpm.XXXXXX")" || exit 1
trap 'rm -rf "${WORK}"' EXIT
( umask 077 && printf 'Authorization: token %s\n' "${TOKEN}" > "${WORK}/header" )

# Every module (library or plugin) and every program is a package of its own; a package names the ones it needs as its
# dependencies. A module that several programs of a run use is packaged once.
# the packages there are, as <name>_<version>: those the feed holds and those this run makes
declare -A HAVE=()
# of every package of the selected targets: missing, unchanged, published or blocked; the version; the failed tests that
# hold it back; and the module it is made of
declare -A STATUS=() VERSIONS=() BLOCKED=() MODULE_OF=()
# of every module and program of the target at hand, by package name: ci_package_plan.py
declare -A SOURCE_VERSION=() INTERFACE=() KIND=()
PREFIX="/opt/gucef"
# The binaries find each other where they are installed, and also when the packages are unpacked somewhere else
RPATH='$ORIGIN:$ORIGIN/../lib:$ORIGIN/../plugins:$ORIGIN/../../lib:$ORIGIN/../../plugins:'"${PREFIX}/lib:${PREFIX}/plugins"
BUILD_FILES_PACKAGE="gucef-cmake-devel"
# split debug symbols are found by build id
BUILD_ARGS=( -DCMAKE_BUILD_TYPE=RelWithDebInfo -DBUILD_SHARED_LIBS=ON -DCMAKE_POLICY_VERSION_MINIMUM=3.5
             -DCMAKE_EXE_LINKER_FLAGS=-Wl,--build-id -DCMAKE_SHARED_LINKER_FLAGS=-Wl,--build-id
             -DCMAKE_MODULE_LINKER_FLAGS=-Wl,--build-id -DGUCEF_EXPORT_TARGET_PACKAGES=ON )

is_elf() { rpm_is_elf "$@"; }

# stem_of <file>: libgucefCORE.so.0.1.0.0 gives gucefCORE
stem_of()
{
    local name="${1##*/}"
    name="${name#lib}"
    echo "${name%%.so*}"
}

# module_depends <stage> <own package> <elf>...: the packages of the modules the files link
module_depends()
{
    local stage="$1" own="$2" file needed package
    shift 2
    for file in "$@"; do
        for needed in $(patchelf --print-needed "${file}"); do
            [ -e "${stage}/lib/${needed}" ] || [ -e "${stage}/plugins/${needed}" ] || continue
            package="$(ci_cased_package_name "$(stem_of "${needed}")")"
            [ "${package}" = "${own}" ] || echo "${package}"
        done
    done
}

# read_plan <target>: sets PLANNED to the packages of the target, the program first, and their versions and interfaces
read_plan()
{
    local target module version interface kind package
    PLANNED=()
    SOURCE_VERSION=()
    INTERFACE=()
    KIND=()
    while IFS=$'\t' read -r target module version interface kind; do
        [ "${target}" = "$1" ] || continue
        package="$(ci_cased_package_name "${module}")"
        KIND["${package}"]="${kind}"
        INTERFACE["${package}"]="${interface}"
        SOURCE_VERSION["${package}"]="0.1.0+${version}"
        SOURCE_VERSION["${package}-devel"]="0.1.0+${version}"
        case "${kind}" in
            static|headers) PLANNED+=( "${package}-devel" ) ;;
            *) PLANNED+=( "${package}" "${package}-devel" ) ;;
        esac
    done <<< "${PLAN}"
    if [ ${#PLANNED[@]} -gt 0 ]; then
        SOURCE_VERSION["${BUILD_FILES_PACKAGE}"]="${BUILD_FILES_VERSION}"
        PLANNED+=( "${BUILD_FILES_PACKAGE}" )
    fi
}

# have <package>: the feed or this run has the package in the version wanted
have()
{
    [ -n "${HAVE[$1_$(version_of "$1")-${RELEASE}]:-}" ]
}

# version_of <package>
version_of()
{
    if ${SCRATCH}; then
        echo "${RUN_VERSION}"
    else
        echo "${SOURCE_VERSION[$1]:-}"
    fi
}

# build_rpm <stage> <package> <tree> <description> <dependency packages, one per line> [<packages it links>]: makes the package
# and uploads it. A library it links is required with the interface it has in this build. The libraries of the distribution
# the binaries need are added by rpm as soname dependencies
build_rpm()
{
    local tree="$3" description="$4" modules="$5" linked="${6:-}" package="$2" requires="" module
    local version
    version="$(version_of "${package}")"
    [ -n "${version}" ] || { echo "${package}: Project.xml does not list it for this target (regenerate the project files)"; return 1; }
    if [ -n "${HAVE[${package}_${version}-${RELEASE}]:-}" ]; then
        rm -rf "${tree}"
        return 0
    fi
    for module in $(echo "${modules}" | sort -u); do
        requires="${requires}${module}"$'\n'
    done
    for module in $(echo "${linked}" | sort -u); do
        requires="${requires}${module}-abi-${INTERFACE[${module}]}"$'\n'
    done
    local provides=""
    [ -n "${INTERFACE[${package}]:-}" ] && provides="${package}-abi-${INTERFACE[${package}]}"$'\n'
    pack_rpm "${package}" "${version}" "${tree}" "${requires}" "${provides}" "${description}"
}

# pack_rpm <package> <version> <tree> <requires> <provides> <description>: makes the package and uploads it. The module the
# package is made of is a capability of it, gucef-module(<module>)
pack_rpm()
{
    local package="$1" version="$2" tree="$3" requires="$4" provides="$5" description="$6" module arch="${ARCH}"
    module="${MODULE_OF[${package}]:-}"
    [ -n "${module}" ] && provides="${provides}gucef-module(${module})"$'\n'
    [ "${package}" = "${BUILD_FILES_PACKAGE}" ] && arch=noarch
    rpm_pack "${WORK}/rpms" "${package}" "${version}" "${RELEASE}" "${arch}" "${tree}" "${description}" "${requires}" "${provides}" "${WORK}" || return 1
    rm -rf "${tree}"
    publish "${package}" "${WORK}/rpms/${package}-${version}-${RELEASE}.${arch}.rpm" "${version}" || return 1
    HAVE["${package}_${version}-${RELEASE}"]=1
}

# publish <package> <rpm> <version>
publish()
{
    local package="$1" rpm="$2" version="$3" code
    if [ -n "${BLOCKED[${package}]:-}" ]; then
        if ! ${PUBLISH_FAILED}; then
            echo "${package}: held back, failed: ${BLOCKED[${package}]}"
            STATUS["${package}"]=blocked
            rm -f "${rpm}"
            return 0
        fi
        echo "${package}: published although these tests failed: ${BLOCKED[${package}]}"
    fi
    [ -n "${CI_RPM_KEEP_DIR:-}" ] && mkdir -p "${CI_RPM_KEEP_DIR}" && cp "${rpm}" "${CI_RPM_KEEP_DIR}/"
    STATUS["${package}"]=published
    if [ -n "${DRY_RUN}" ]; then
        echo "${package}: made $(basename "${rpm}") ($(du -h "${rpm}" | cut -f1)), not uploaded (dry run)"
    else
        code="$(curl -s -o "${WORK}/response" -w '%{http_code}' --max-time 900 -H @"${WORK}/header" --upload-file "${rpm}" "${UPLOAD_URL}")"
        case "${code}" in
            201) echo "${package}: uploaded ${version} to ${OWNER}" ;;
            409) echo "${package}: unchanged, ${OWNER} has this version"; STATUS["${package}"]=unchanged ;;
            *) STATUS["${package}"]=missing; echo "${package}: upload failed (HTTP ${code}): $(head -c 300 "${WORK}/response")"; rm -f "${rpm}"; return 1 ;;
        esac
    fi
    rm -f "${rpm}"
}

# split_debug <tree> <debug tree>: moves the debug symbols of the binaries of a package into the debug tree
split_debug() { rpm_split_debug "$@"; }

# cmake_dependencies <config file>: the modules a CMake config package looks for
cmake_dependencies()
{
    sed -n 's/^find_dependency(\([A-Za-z0-9_.+-]*\).*/\1/p' "$1"
}

# make_dev <module> <runtime package or ''> <development tree> <debug tree> [plugin]: the -devel package of a module, from
# what 'cmake --install' put into the development tree
make_dev()
{
    local module="$1" runtime="$2" devstage="$3" debug="$4" plugin="${5:-}" package dev version tree share depends dependency config
    package="$(ci_cased_package_name "${module}")"
    dev="${package}-devel"
    version="$(version_of "${dev}")"
    [ -n "${version}" ] || { echo "${dev}: Project.xml does not list it for this target (regenerate the project files)"; return 1; }
    if have "${dev}"; then
        return 0
    fi
    tree="${WORK}/tree-${dev}"
    share="${tree}${PREFIX}/share/gucef"
    mkdir -p "${tree}${PREFIX}"
    if [ -n "${debug}" ] && [ -d "${debug}/usr" ]; then
        cp -a "${debug}/usr" "${tree}/" || return 1
    fi
    config="${devstage}/lib/cmake/${module}/${module}Config.cmake"
    depends="${BUILD_FILES_PACKAGE}"$'\n'
    [ -n "${runtime}" ] && depends="${runtime} = $(version_of "${runtime}")-${RELEASE}"$'\n'"${depends}"
    if [ -f "${config}" ]; then
        mkdir -p "${tree}${PREFIX}/lib/cmake" "${share}/modules/${module}"
        cp -a "${devstage}/lib/cmake/${module}" "${tree}${PREFIX}/lib/cmake/" || return 1
        if [ -n "${plugin}" ]; then
            # the binary of a plugin is in plugins/
            sed -i "s#/lib/lib${module}\.so#/plugins/lib${module}.so#g" "${tree}${PREFIX}/lib/cmake/${module}/"*.cmake || return 1
        fi
        if [ -d "${devstage}/include/${module}" ]; then
            mkdir -p "${tree}${PREFIX}/include"
            cp -a "${devstage}/include/${module}" "${tree}${PREFIX}/include/" || return 1
        fi
        if [ -f "${devstage}/lib/lib${module}.a" ]; then
            cp -a "${devstage}/lib/lib${module}.a" "${tree}${PREFIX}/lib/" || return 1
        fi
        if [ -d "${devstage}/share/gucef/data/${module}" ]; then
            mkdir -p "${share}/data"
            cp -a "${devstage}/share/gucef/data/${module}" "${share}/data/" || return 1
        fi
        python3 -I "${REPO_ROOT}/projects/CI/scripts/ci_package_plan.py" --repo "${REPO_ROOT}" --descriptor "${module}" \
            > "${share}/modules/${module}/ModuleInfo.xml" || return 1
        for dependency in $(cmake_dependencies "${config}" | sort -u); do
            depends="${depends}$(ci_cased_package_name "${dependency}")-devel"$'\n'
        done
    elif [ -z "${runtime}" ]; then
        echo "${dev}: the build installed no CMake package for ${module}"
        return 1
    fi
    pack_rpm "${dev}" "${version}" "${tree}" "${depends}" "" "GUCEF ${module}: headers, CMake package and debug symbols"
}

# make_build_files: the package with the build files the CMake packages need
make_build_files()
{
    local tree root
    if have "${BUILD_FILES_PACKAGE}"; then
        return 0
    fi
    tree="${WORK}/tree-${BUILD_FILES_PACKAGE}"
    root="${tree}${PREFIX}/share/gucef"
    mkdir -p "${root}/projects/CMake" "${root}/common/test"
    cp -a projects/CMake/*.cmake projects/CMake/Utils projects/CMake/Templates projects/CMake/ProjectGenTemplates "${root}/projects/CMake/" || return 1
    cp -a common/include "${root}/common/" || return 1
    cp -a common/test/include "${root}/common/test/" || return 1
    pack_rpm "${BUILD_FILES_PACKAGE}" "$(version_of "${BUILD_FILES_PACKAGE}")" "${tree}" "" "" "GUCEF build files"
}

# make_module <stage> <lib|plugins> <stem> <development tree>: the package of a library or plugin and its -devel package
make_module()
{
    local stage="$1" dir="$2" stem="$3" devstage="$4" package tree debug file files=() plugin=""
    package="$(ci_cased_package_name "${stem}")"
    if have "${package}" && have "${package}-devel"; then
        return 0
    fi
    [ "${dir}" = "plugins" ] && plugin=plugin
    tree="${WORK}/tree-${package}"
    debug="${WORK}/debug-${package}"
    mkdir -p "${tree}${PREFIX}/${dir}" "${debug}"
    for file in "${stage}/${dir}/lib${stem}.so" "${stage}/${dir}/lib${stem}.so."*; do
        [ -e "${file}" ] || [ -L "${file}" ] || continue
        cp -a "${file}" "${tree}${PREFIX}/${dir}/"
    done
    for file in "${tree}${PREFIX}/${dir}/"*; do
        if is_elf "${file}"; then
            patchelf --set-rpath "${RPATH}" "${file}" || return 1
            files+=( "${file}" )
        fi
    done
    split_debug "${tree}" "${debug}" || return 1
    local linked
    linked="$(module_depends "${stage}" "${package}" "${files[@]}")"
    build_rpm "${stage}" "${package}" "${tree}" "GUCEF module ${stem}" "${linked}" "${linked}" || return 1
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

# make_program <target> <service file or ->: the packages of the modules and plugins the target built, of the extra
# programs of its service file, and of the program itself
make_program()
{
    local target="$1" service="$2" program package build stage devstage debug tree root file name dir extra extra_name extra_package planned
    local stage_args extras=() modules="" files=()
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

    # a program that has a container image is staged as its service file says
    stage_args=( --program "${program}" --plugin-links bin )
    if [ "${service}" != "-" ]; then
        local bootstrap
        bootstrap="$(ci_env_value "${service}" BOOTSTRAP_INI)"
        [ -n "${bootstrap}" ] && stage_args+=( --bootstrap "$(dirname "${service}")/${bootstrap}" )
        for extra in $(ci_env_value "${service}" EXTRA_PROGRAMS); do
            extras+=( "${extra}" )
            stage_args+=( --extra-program "${extra%%=*}=${REPO_ROOT}/${extra#*=}" )
        done
    fi
    bash "${STAGE_SCRIPT}" "${stage}" "${stage_args[@]}" "${build}" || { echo "${package}: staging failed"; return 1; }
    rm -rf "${build}"

    for dir in lib plugins; do
        for file in "${stage}/${dir}/"lib*.so*; do
            # a link of --plugin-links into plugins/ is not a module of its own
            [ -e "${file}" ] || continue
            [ "${dir}" = "lib" ] && [ -e "${stage}/plugins/${file##*/}" ] && continue
            make_module "${stage}" "${dir}" "$(stem_of "${file}")" "${devstage}" || return 1
        done
    done

    # static libraries and header locations: a -devel package only
    for planned in "${!KIND[@]}"; do
        case "${KIND[${planned}]}" in
            static|headers) make_dev "${MODULE_OF[${planned}-devel]}" "" "${devstage}" "" || return 1 ;;
        esac
    done
    make_build_files || return 1

    for extra in "${extras[@]}"; do
        extra_name="${extra%%=*}"
        extra_package="$(ci_cased_package_name "${extra_name}")"
        if ! have "${extra_package}" || ! have "${extra_package}-devel"; then
            tree="${WORK}/tree-${extra_package}"
            debug="${WORK}/debug-${extra_package}"
            root="${tree}${PREFIX}/${extra_package}"
            mkdir -p "${root}/bin" "${root}/licences" "${tree}/usr/bin"
            cp -a "${stage}/bin/${extra_name}" "${root}/bin/" || return 1
            cp -a "${stage}/licences/$(basename "${extra#*=}")" "${root}/licences/" || return 1
            patchelf --set-rpath "${RPATH}" "${root}/bin/${extra_name}" || return 1
            split_debug "${root}/bin" "${debug}" || return 1
            ln -s "${PREFIX}/${extra_package}/bin/${extra_name}" "${tree}/usr/bin/${extra_package}"
            local extra_linked
            extra_linked="$(module_depends "${stage}" "${extra_package}" "${root}/bin/${extra_name}")"
            build_rpm "${stage}" "${extra_package}" "${tree}" "${extra_name} of GUCEF" "${extra_linked}" "${extra_linked}" || return 1
            make_dev "${extra_name}" "${extra_package}" "${devstage}" "${debug}" || return 1
            rm -rf "${debug}"
        fi
        modules="${modules}${extra_package}"$'\n'
    done

    # the program: its own files, links to its plugins and extra programs, and the dependencies that bring them
    tree="${WORK}/tree-${package}"
    root="${tree}${PREFIX}/${package}"
    mkdir -p "${root}/plugins" "${tree}/usr/bin"
    cp -a "${stage}/bin" "${stage}/config" "${stage}/data" "${root}/" || return 1
    for file in "${stage}/plugins/"*; do
        [ -e "${file}" ] || continue
        # relative, so that it also works when the packages are unpacked somewhere else
        ln -s "../../plugins/${file##*/}" "${root}/plugins/${file##*/}" || return 1
        modules="${modules}$(ci_cased_package_name "$(stem_of "${file}")")"$'\n'
    done
    for extra in "${extras[@]}"; do
        extra_name="${extra%%=*}"
        ln -sf "../../$(ci_cased_package_name "${extra_name}")/bin/${extra_name}" "${root}/bin/${extra_name}" || return 1
    done
    for file in "${root}/bin/"*; do
        if is_elf "${file}"; then
            patchelf --set-rpath "${RPATH}" "${file}" || return 1
            files+=( "${file}" )
        fi
    done
    ln -s "${PREFIX}/${package}/bin/${program}" "${tree}/usr/bin/${package}" || return 1
    debug="${WORK}/debug-${package}"
    mkdir -p "${debug}"
    split_debug "${root}/bin" "${debug}" || return 1
    local linked
    linked="$(module_depends "${stage}" "${package}" "${files[@]}")"
    modules="${modules}${linked}"
    build_rpm "${stage}" "${package}" "${tree}" "${program} of GUCEF" "${modules}" "${linked}" || return 1
    make_dev "${program}" "${package}" "${devstage}" "${debug}" || return 1
    rm -rf "${stage}" "${devstage}" "${debug}"
}

echo "RPM packages for ${OWNER}, distribution ${DISTRIBUTION}$(${SCRATCH} && echo ", scratch version ${RUN_VERSION}")"

# what each selected target consists of
PLAN_ARGS=( --also projects/CI/scripts/ci_rpm.sh --also projects/CI/scripts/ci_names.sh
            --also projects/CMake/GUCEFBuildSetup.cmake --also projects/CMake/ConfigureBuild.cmake
            --also projects/CMake/Utils/GUCEFConfigTargets.cmake --also projects/CI/scripts/ci_package_plan.py
            --also infra/k3s/gucef_service/scripts/stage_install.sh )
while read -r target service; do
    # the service file and the bootstrap file go into the package of the program
    if [ "${service}" != "-" ]; then
        PLAN_ARGS+=( --target "${target}=$(dirname "${service}")" )
    else
        PLAN_ARGS+=( --target "${target}" )
    fi
done <<< "${SELECTION}"
PLAN="$(python3 -I "$(dirname "${BASH_SOURCE[0]}")/ci_package_plan.py" --repo "${REPO_ROOT}" "${PLAN_ARGS[@]}")" \
    || { echo "RPM packages: the packages could not be determined"; exit 1; }
BUILD_FILES_VERSION="$(git -c safe.directory='*' log -1 --format='0.1.0+%ct.g%h' --abbrev=12 -- ':(glob)projects/CMake/*.cmake' \
    projects/CMake/Utils projects/CMake/Templates projects/CMake/ProjectGenTemplates common/include common/test/include projects/CI/scripts/ci_rpm.sh)"
[ -n "${BUILD_FILES_VERSION}" ] || { echo "RPM packages: no commit touches the build files"; exit 1; }

# what the feed holds. A dry run compares with nothing and so builds everything
if [ -z "${DRY_RUN}" ]; then
    python3 -I "${SCRIPTS_DIR}/ci_rpm_repo.py" index "${REPO_URL}" --header-file "${WORK}/header" --save "${WORK}/primary.xml" > "${WORK}/index" 2> "${WORK}/index.err"
    case $? in
        0) while read -r entry; do HAVE["${entry}"]=1; done < "${WORK}/index" ;;
        4) echo "The feed has no packages yet" ;;
        *) echo "WARNING: the package list of the feed could not be read ($(head -c 300 "${WORK}/index.err")): every selected target is built" ;;
    esac
fi

# ---------------------------------------------------------------------------
# What is about to be published, and the tests of it
# ---------------------------------------------------------------------------
while IFS=$'\t' read -r _ module _ _ _; do
    [ -n "${module}" ] || continue
    MODULE_OF["$(ci_cased_package_name "${module}")"]="${module}"
    MODULE_OF["$(ci_cased_package_name "${module}")-devel"]="${module}"
done <<< "${PLAN}"
MODULE_OF["${BUILD_FILES_PACKAGE}"]=""
while read -r target service; do
    read_plan "${target}"
    for planned in "${PLANNED[@]}"; do
        VERSIONS["${planned}"]="$(version_of "${planned}")"
        if [ -n "${HAVE[${planned}_${VERSIONS[${planned}]}-${RELEASE}]:-}" ]; then
            STATUS["${planned}"]=unchanged
        else
            STATUS["${planned}"]=missing
        fi
    done
done <<< "${SELECTION}"

# the packages of the run, as the package set lists them: package, version, module, whether it is part of the tools a
# build needs before it can use packages (ProjectGenerator and what it runs with)
: > "${WORK}/set.tsv"
while read -r target service; do
    read_plan "${target}"
    for planned in "${PLANNED[@]}"; do
        tool=false
        [ "${target}" = "GUCEF_exe_ProjectGenerator" ] && [ "${planned%-devel}" = "${planned}" ] && tool=true
        printf '%s\t%s\t%s\t%s\n' "${planned}" "$(version_of "${planned}")-${RELEASE}" "${MODULE_OF[${planned}]}" "${tool}" >> "${WORK}/set.tsv"
    done
done <<< "${SELECTION}"
# a package which is a tool for one target is one
awk -F'\t' 'NR == FNR { if ($4 == "true") tool[$1] = 1; next } { OFS = "\t"; if ($1 in tool) $4 = "true"; print }' \
    "${WORK}/set.tsv" "${WORK}/set.tsv" | sort -u > "${WORK}/set.sorted" && mv "${WORK}/set.sorted" "${WORK}/set.tsv"

SET_SCRIPT="${REPO_ROOT}/projects/CI/scripts/ci_package_set.py"
SET_URL="${SERVER%/}/api/packages/${OWNER}/generic/gucef-set"
HAVE_LATEST_SET=false
if [ -z "${DRY_RUN}" ] && ! ${SCRATCH}; then
    code="$(curl -s -o "${WORK}/latest.xml" -w '%{http_code}' --max-time 120 -H @"${WORK}/header" "${SET_URL}/latest-${DISTRIBUTION}/set-rpm.xml")"
    [ "${code}" = "200" ] && HAVE_LATEST_SET=true
fi

publish_list=""
for planned in "${!STATUS[@]}"; do
    [ "${STATUS[${planned}]}" = "missing" ] && [ -n "${MODULE_OF[${planned}]}" ] && publish_list="${publish_list:+${publish_list},}${MODULE_OF[${planned}]}"
done
# packages the feed holds that no package set vouches for yet are tested too before they become part of one
if [ -z "${DRY_RUN}" ] && ! ${SCRATCH}; then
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
rm -rf "${REPORT_ROOT}/rpm-packages"
if [ -n "${publish_list}" ] && ! { [ -n "${DRY_RUN}" ] && [ -n "${CI_RPM_SKIP_TESTS:-}" ]; }; then
    ci_package_tests "${publish_list}" rpm-packages
    case $? in
        2) echo "RPM packages: the tests could not be determined"; exit 1 ;;
        3) echo "RPM packages: the test results could not be evaluated, nothing is published"; exit 1 ;;
    esac
    while IFS=$'\t' read -r module failed_tests; do
        [ -n "${module}" ] || continue
        BLOCKED["$(ci_cased_package_name "${module}")"]="${failed_tests}"
        BLOCKED["$(ci_cased_package_name "${module}")-devel"]="${failed_tests}"
        TESTS_FAILED=true
    done <<< "${GATE}"
fi

# ---------------------------------------------------------------------------
# Build and publish, one program after the other
# ---------------------------------------------------------------------------
FAILED=""
MANIFEST=""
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
    words=""
    held_by=""
    for planned in "${PLANNED[@]}"; do
        entry="${planned}_$(version_of "${planned}")-${RELEASE}"
        if [ -z "${HAVE[${entry}]:-}" ]; then
            missing+=( "${planned}" )
            [ -z "${BLOCKED[${planned}]:-}" ] && unblocked=$((unblocked + 1))
        fi
        [ -n "${BLOCKED[${planned}]:-}" ] && held_by="${held_by},${BLOCKED[${planned}]}"
        # an image installs the runtime packages
        [ "${planned%-devel}" = "${planned}" ] && words="${words:+${words},}\"${entry}\""
    done
    held_by="$(echo "${held_by}" | tr ',' '\n' | sed '/^$/d' | sort -u | tr '\n' ',' | sed 's/,$//')"
    ok=true
    if [ ${#missing[@]} -eq 0 ]; then
        [ -n "${held_by}" ] || echo "${package}: not built, ${OWNER} has all its ${#PLANNED[@]} packages"
    elif [ ${unblocked} -eq 0 ] && ! ${PUBLISH_FAILED}; then
        # all it would make is held back: nothing to build
        for planned in "${missing[@]}"; do
            STATUS["${planned}"]=blocked
        done
    else
        echo "::group::${package}: ${#missing[@]} of ${#PLANNED[@]} packages to make: ${missing[*]}"
        make_program "${target}" "${service}" || ok=false
        if ${ok}; then
            for planned in "${missing[@]}"; do
                [ -n "${HAVE[${planned}_$(version_of "${planned}")-${RELEASE}]:-}" ] && continue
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
        # the program first, then what it needs: the list the image job installs
        [ "${service}" != "-" ] && MANIFEST="${MANIFEST:+${MANIFEST},}\"${package}\":[${words}]"
    fi
    [ -n "${held_by}" ] && HELD="${HELD:+${HELD},}\"${package}\":[\"${held_by//,/\",\"}\"]"
    printf '%s\t%s\t%s\t%s\t%s\n' "${target}" "${package}" "${status}" "${held_by}" "${words}" >> "${WORK}/programs.tsv"
done <<< "${SELECTION}"

if [ -n "${GITHUB_OUTPUT:-}" ]; then
    echo "manifest={${MANIFEST}}" >> "${GITHUB_OUTPUT}"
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
    # a package the feed had already is neither held back nor published despite a test
    [ "${status}" = "unchanged" ] || reasons="${BLOCKED[${planned}]:-}"
    printf '%s\t%s\t%s\t%s\t%s\n' "${planned}" "${MODULE_OF[${planned}]}" "${VERSIONS[${planned}]}" "${status}" "${reasons}" >> "${WORK}/packages.tsv"
done
mkdir -p "${REPORT_ROOT}/rpm-packages"
OWNER="${OWNER}" DISTRIBUTION="${DISTRIBUTION}" ARCH="${ARCH}" SCRATCH="${SCRATCH}" PUBLISH_FAILED="${PUBLISH_FAILED}" CELL=rpm-packages FEED=rpm \
JOB_FAILED="$([ -n "${FAILED}" ] || ${TESTS_FAILED} && echo true || echo false)" \
RUN_ID="${CI_RUN_ID:-}" COMMIT="${CI_SHA:-${GITHUB_SHA:-}}" REF="${REF}" \
python3 -I "${SCRIPTS_DIR}/ci_package_report.py" "${REPORT_ROOT}/rpm-packages/report.json" "${WORK}/packages.tsv" "${WORK}/programs.tsv"
ci_upload_report "${CI_REPORT_UPLOAD_URL:-}" "${REPORT_TOKEN}" "${CI_RUN_ID:-local}-rpm-packages" "${WORK}" \
    "${REPORT_ROOT}/rpm-packages/report.json" "${REPORT_ROOT}/rpm-packages/"*.log.gz

if [ -z "${DRY_RUN}" ]; then
    echo "dnf repository: dnf config-manager addrepo --from-repofile=${REPO_URL}.repo"
    echo "its key:        ${SERVER%/}/api/packages/${OWNER}/rpm/repository.key"
fi
if ${TESTS_FAILED}; then
    if ${PUBLISH_FAILED}; then
        echo "RPM packages: tests failed; published anyway (CI_PUBLISH_FAILED_TESTS)"
    else
        echo "RPM packages: tests failed; what depends on them was held back"
    fi
fi
if [ -n "${FAILED}" ]; then
    echo "RPM packages: FAILED:${FAILED}"
fi
if [ -n "${FAILED}" ] || ${TESTS_FAILED}; then
    exit 1
fi

# ---------------------------------------------------------------------------
# The package set: only of a run in which everything was built and every test passed
# ---------------------------------------------------------------------------
write_set()
{
    local primary="$1" out="$2"
    python3 -I "${SCRIPTS_DIR}/ci_rpm_repo.py" write-set --primary "${primary}" --packages "${WORK}/set.tsv" --snapshot "${CI_RUN_ID:-local}" \
        --revision "${CI_SHA:-${GITHUB_SHA:-$(git -c safe.directory='*' rev-parse HEAD)}}" --distribution "${DISTRIBUTION}" --out "${out}"
}

# upload_set <file> <version>
upload_set()
{
    local code
    code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 120 -H @"${WORK}/header" -X PUT --upload-file "$1" "${SET_URL}/$2/set-rpm.xml")"
    if [ "${code}" = "409" ]; then
        curl -s -o /dev/null --max-time 60 -H @"${WORK}/header" -X DELETE "${SET_URL}/$2/set-rpm.xml"
        code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 120 -H @"${WORK}/header" -X PUT --upload-file "$1" "${SET_URL}/$2/set-rpm.xml")"
    fi
    [ "${code}" = "201" ] || [ "${code}" = "200" ] || { echo "Package set: upload of $2 failed (HTTP ${code})"; return 1; }
}

if [ -n "${DRY_RUN}" ]; then
    if [ -n "${CI_RPM_KEEP_DIR:-}" ]; then
        python3 -I "${SCRIPTS_DIR}/ci_rpm_repo.py" make-repo "${CI_RPM_KEEP_DIR}" || exit 1
        python3 -I "${SCRIPTS_DIR}/ci_rpm_repo.py" index "${CI_RPM_KEEP_DIR}" --save "${WORK}/primary.xml" > /dev/null || exit 1
        mkdir -p "${CI_RPM_KEEP_DIR}/sets/latest-${DISTRIBUTION}"
        write_set "${WORK}/primary.xml" "${CI_RPM_KEEP_DIR}/sets/latest-${DISTRIBUTION}/set-rpm.xml" || exit 1
        echo "Package set: ${CI_RPM_KEEP_DIR}/sets/latest-${DISTRIBUTION}/set-rpm.xml"
    fi
elif ! ${SCRATCH} && ! ${PUBLISH_FAILED}; then
    python3 -I "${SCRIPTS_DIR}/ci_rpm_repo.py" index "${REPO_URL}" --header-file "${WORK}/header" --save "${WORK}/primary.xml" > /dev/null \
        || { echo "Package set: the package list of the feed could not be read"; exit 1; }
    write_set "${WORK}/primary.xml" "${WORK}/set.xml" || exit 1
    upload_set "${WORK}/set.xml" "${CI_RUN_ID:-0}" || exit 1
    echo "Package set: published ${CI_RUN_ID:-0}"
    if ! ${HAVE_LATEST_SET} || python3 -I "${SET_SCRIPT}" covers "${WORK}/set.xml" "${WORK}/latest.xml"; then
        upload_set "${WORK}/set.xml" "latest-${DISTRIBUTION}" || exit 1
        echo "Package set: it is the latest of ${DISTRIBUTION}"
    else
        echo "Package set: the latest one is left as it is, this run did not cover all its packages"
    fi
fi
echo "RPM packages: done"
