#!/bin/bash
# Builds executable targets (projects/CMake/targets/GUCEF_exe_*) and uploads Debian packages to the Debian registry of
# Forgejo. The container images are made from these packages (ci_image.sh), so a program is compiled once.
# Each module is a package of its own, and apt brings a program what it needs through its dependencies:
#   a library        <module>: /opt/gucef/lib/lib<module>.so*
#   a plugin         <plugin>: /opt/gucef/plugins/lib<plugin>.so*
#   a program        <program>: /opt/gucef/<program>/ with bin/, config/, data/ and plugins/ (links to its plugins), and a
#                    link /usr/bin/<program>. It depends on the libraries it links, on every plugin its target builds,
#                    and on the extra programs of its service file (each a program package)
# The libraries and plugins depend on the modules they link and on the libraries of the distribution.
# Every package has a -dev package of the same version beside it, for building against and for debugging:
#   <module>-dev     the headers (/opt/gucef/include/<module>), the CMake config package (/opt/gucef/lib/cmake/<module>),
#                    the module definition for ProjectGenerator (/opt/gucef/share/gucef/modules/<module>), the data
#                    files, and the debug symbols of the binary (/usr/lib/debug/.build-id)
#   <program>-dev    the debug symbols of the program
# Static libraries and header locations have a -dev package only. gucef-cmake-dev holds the build files the CMake
# packages need (/opt/gucef/share/gucef). The binaries are built once, as RelWithDebInfo, and stripped of the symbols.
# A run of a published branch in which every test passed publishes a package set: the list of all packages of the run
# with their versions and checksums (ci_package_set.py), in the generic registry as gucef-set/<run id>/set.xml and, when
# it has every package the latest one has, as gucef-set/latest-<distribution>/set.xml. Builds that use published
# packages take them from such a set.
# Which packages a target consists of and their versions come from Project.xml and the history (ci_package_plan.py),
# before anything is compiled: a package of a published branch has the version of the last commit that changed what it is
# made of, 0.1.0+<commit time>.g<commit>. A target is built only when the feed lacks one of its packages, and only the
# packages the feed lacks are uploaded. A package depends on a library by name and by interface
# (<library>-abi-<fingerprint of its headers>, which the library package Provides): a change that keeps the headers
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
#   CI_PUBLISH_FAILED_TESTS  true: publish even what a failed test would hold back (default false)
#   CI_REPORT_UPLOAD_URL, CI_REPORT_TOKEN (or CI_REPORT_TOKEN_FILE)   where the report goes, as in ci_cell.sh: the test
#                        results and what was published or held back, package ci-reports, version <run id>-packages
#   CI_REPORT_DIR        root of the reports (default ci-report): <root>/packages/report.json
#   CI_MATRIX_DIR        directory with images.json (default projects/CI/matrix)
#   CI_TARGET_LIST_DIR   directory with one folder per target of the platform (default projects/CI/targets/linux64)
#   CI_DEB_DISTRIBUTION  distribution of the apt feed (default: the codename of the build host)
#   CI_DEB_BUILD_ROOT    where the targets are built, one directory each, removed again (default common/bin/deb)
#   CI_DEB_DRY_RUN=1     builds the packages and uploads nothing
#   CI_DEB_KEEP_DIR      keeps a copy of every package that is made there. A dry run also writes the apt index and the
#                        package set there, which makes it a package feed a build can use
#   CI_DEB_SKIP_TESTS=1  only with a dry run: builds the packages without running tests
# Writes distribution=<name>, manifest=<JSON: for each program of CI_IMAGES, the packages (<name>_<version>) it needs>
# and blocked=<JSON: for each program a failed test concerns, those tests; such a program is in the manifest only when
# it was published anyway> to GITHUB_OUTPUT. A target that fails does not stop
# the others; the exit code is non-zero when any build, upload or test failed.

set -u
REPO_ROOT="${GITHUB_WORKSPACE:-$(pwd)}"
cd "${REPO_ROOT}" || exit 1
source "$(dirname "${BASH_SOURCE[0]}")/ci_names.sh"
MATRIX_DIR="${CI_MATRIX_DIR:-projects/CI/matrix}"
TARGET_LIST_DIR="${CI_TARGET_LIST_DIR:-projects/CI/targets/linux64}"
STAGE_SCRIPT="${REPO_ROOT}/infra/k3s/gucef_service/scripts/stage_install.sh"
DRY_RUN="${CI_DEB_DRY_RUN:-}"

DISTRIBUTION="${CI_DEB_DISTRIBUTION:-$(. /etc/os-release 2>/dev/null && echo "${VERSION_CODENAME:-}")}"
DISTRIBUTION="${DISTRIBUTION:-stable}"
[ -n "${GITHUB_OUTPUT:-}" ] && echo "distribution=${DISTRIBUTION}" >> "${GITHUB_OUTPUT}"

wanted="$(echo "${CI_PACKAGES:-},${CI_IMAGES:-}" | tr -d ', ')"
[ -n "${wanted}" ] || { echo "No packages requested"; exit 0; }

TOKEN="${CI_PACKAGE_TOKEN:-}"
if [ -z "${TOKEN}" ] && [ -n "${CI_PACKAGE_TOKEN_FILE:-}" ] && [ -r "${CI_PACKAGE_TOKEN_FILE}" ]; then
    TOKEN="$(tr -d '\r\n' < "${CI_PACKAGE_TOKEN_FILE}")"
fi
unset CI_PACKAGE_TOKEN CI_PACKAGE_TOKEN_FILE
REPORT_TOKEN="${CI_REPORT_TOKEN:-}"
if [ -z "${REPORT_TOKEN}" ] && [ -n "${CI_REPORT_TOKEN_FILE:-}" ] && [ -r "${CI_REPORT_TOKEN_FILE}" ]; then
    REPORT_TOKEN="$(tr -d '\r\n' < "${CI_REPORT_TOKEN_FILE}")"
fi
unset CI_REPORT_TOKEN CI_REPORT_TOKEN_FILE
PUBLISH_FAILED=false
case "${CI_PUBLISH_FAILED_TESTS:-}" in true|1) PUBLISH_FAILED=true ;; esac
REPORT_ROOT="${CI_REPORT_DIR:-ci-report}"
case "${REPORT_ROOT}" in /*) ;; *) REPORT_ROOT="${REPO_ROOT}/${REPORT_ROOT}" ;; esac
if [ -z "${DRY_RUN}" ] && [ -z "${TOKEN}" ]; then
    echo "Debian packages: skipped, CI_PACKAGE_TOKEN is not set (infra/k3s/forgejo/setup.sh sets the secret)"
    exit 0
fi

need=""
command -v cmake >/dev/null || need="${need} cmake"
command -v ninja >/dev/null || need="${need} ninja-build"
command -v patchelf >/dev/null || need="${need} patchelf"
command -v objcopy >/dev/null || need="${need} binutils"
command -v dpkg-shlibdeps >/dev/null || need="${need} dpkg-dev"
command -v ccache >/dev/null || need="${need} ccache"
command -v python3 >/dev/null || need="${need} python3"
if [ -n "${need}" ]; then
    echo "Installing:${need}"
    SUDO=""
    [ "$(id -u)" -eq 0 ] || SUDO="sudo -n"
    ${SUDO} apt-get update -qq && ${SUDO} apt-get install -y -qq ${need} >/dev/null || echo "WARNING: could not install${need}"
fi
for tool in cmake ninja patchelf dpkg-deb objcopy readelf python3; do
    command -v "${tool}" >/dev/null || { echo "Debian packages: ${tool} is not installed"; exit 1; }
done
# the targets share most of their libraries: ccache compiles each source once
LAUNCHER=()
if command -v ccache >/dev/null; then
    LAUNCHER=( -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache )
fi

# ---------------------------------------------------------------------------
# The targets: those of CI_PACKAGES and those behind CI_IMAGES. One line each: target, service file or '-'
# ---------------------------------------------------------------------------
SELECTION="$(CI_PACKAGES="${CI_PACKAGES:-}" CI_IMAGES="${CI_IMAGES:-}" python3 -I - "${MATRIX_DIR}/images.json" "${TARGET_LIST_DIR}" <<'PY'
import json, os, re, sys

images_file, list_dir = sys.argv[1:3]
targets = sorted(t for t in os.listdir(list_dir) if t.startswith("GUCEF_exe_"))
words = lambda name: [w.strip() for w in os.environ.get(name, "").split(",") if w.strip()]

def env_value(path, key):
    value = ""
    with open(path, encoding="utf-8") as f:
        for line in f:
            if line.startswith(key + "="):
                value = line[len(key) + 1:].strip().strip("\"'")
    return value

with open(images_file, encoding="utf-8") as f:
    images = json.load(f)["images"]
services = {}
for image in images:
    for target in env_value(image["serviceEnv"], "IMAGE_TARGETS").split():
        services[target] = (image["name"], image["serviceEnv"])

selected, unknown = [], []
for word in words("CI_PACKAGES"):
    if word == "all":
        selected += [t for t in targets if not re.search("test", t, re.I)]
        continue
    match = [t for t in targets if t == word or t == "GUCEF_exe_" + word]
    if match:
        selected += match
    else:
        unknown.append(word)
wanted_images = words("CI_IMAGES")
for target, (name, _) in services.items():
    if "all" in wanted_images or name in wanted_images:
        selected.append(target)
if unknown:
    print("ERROR: no executable target for: %s" % ", ".join(unknown), file=sys.stderr)
    sys.exit(1)
for target in dict.fromkeys(selected):
    print(target, services.get(target, ("", "-"))[1])
PY
)" || exit 1
[ -n "${SELECTION}" ] || { echo "Debian packages: nothing selected"; exit 0; }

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
    echo "Debian packages: the checkout is shallow: versions need the whole history (fetch-depth: 0)"
    exit 1
fi
[[ "${OWNER}" =~ ^[A-Za-z0-9][A-Za-z0-9._-]*$ ]] || { echo "Debian packages: no valid package owner '${OWNER}'"; exit 1; }
SERVER="${CI_SERVER_URL:-}"
UPLOAD_URL="${SERVER%/}/api/packages/${OWNER}/debian/pool/${DISTRIBUTION}/main/upload"
ARCH="$(dpkg --print-architecture)"
BUILD_ROOT="${CI_DEB_BUILD_ROOT:-common/bin/deb}"
case "${BUILD_ROOT}" in /*) ;; *) BUILD_ROOT="${REPO_ROOT}/${BUILD_ROOT}" ;; esac

WORK="$(umask 077 && mktemp -d "${RUNNER_TEMP:-${TMPDIR:-/tmp}}/ci-deb.XXXXXX")" || exit 1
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
BUILD_FILES_PACKAGE="gucef-cmake-dev"
# split debug symbols are found by build id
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

# module_depends <stage> <own package> <elf>...: the packages of the modules the files link
module_depends()
{
    local stage="$1" own="$2" file needed package
    shift 2
    for file in "$@"; do
        for needed in $(patchelf --print-needed "${file}"); do
            [ -e "${stage}/lib/${needed}" ] || [ -e "${stage}/plugins/${needed}" ] || continue
            package="$(ci_package_name "$(stem_of "${needed}")")"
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
        package="$(ci_package_name "${module}")"
        KIND["${package}"]="${kind}"
        INTERFACE["${package}"]="${interface}"
        SOURCE_VERSION["${package}"]="0.1.0+${version}"
        SOURCE_VERSION["${package}-dev"]="0.1.0+${version}"
        case "${kind}" in
            static|headers) PLANNED+=( "${package}-dev" ) ;;
            *) PLANNED+=( "${package}" "${package}-dev" ) ;;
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
    [ -n "${HAVE[$1_$(version_of "$1")]:-}" ]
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

# build_deb <stage> <package> <tree> <description> <dependency packages, one per line> [<packages it links>]: adds the
# libraries of the distribution the files need, makes the package and uploads it. A library it links is required with the
# interface it has in this build
build_deb()
{
    local stage="$1" package="$2" tree="$3" description="$4" modules="$5" linked="${6:-}" system="" depends="" module file elfs=()
    local version
    version="$(version_of "${package}")"
    [ -n "${version}" ] || { echo "${package}: Project.xml does not list it for this target (regenerate the project files)"; return 1; }
    if [ -n "${HAVE[${package}_${version}]:-}" ]; then
        rm -rf "${tree}"
        return 0
    fi
    while IFS= read -r -d '' file; do
        is_elf "${file}" && elfs+=( "${file}" )
    done < <(find "${tree}" -type f -print0)
    if [ ${#elfs[@]} -gt 0 ] && command -v dpkg-shlibdeps >/dev/null; then
        mkdir -p "${WORK}/shlibs-${package}/debian"
        printf 'Source: %s\n\nPackage: %s\nArchitecture: any\n' "${package}" "${package}" > "${WORK}/shlibs-${package}/debian/control"
        system="$(cd "${WORK}/shlibs-${package}" && dpkg-shlibdeps -O --ignore-missing-info -l"${stage}/lib" -l"${stage}/plugins" "${elfs[@]}" 2> "${WORK}/shlibs-${package}/log" \
                  | sed -n 's/^shlibs:Depends=//p')"
        rm -rf "${WORK}/shlibs-${package}"
    fi
    for module in $(echo "${modules}" | sort -u); do
        depends="${depends:+${depends}, }${module}"
    done
    for module in $(echo "${linked}" | sort -u); do
        depends="${depends:+${depends}, }${module}-abi-${INTERFACE[${module}]}"
    done
    [ -n "${system}" ] && depends="${depends:+${depends}, }${system}"
    local provides=""
    [ -n "${INTERFACE[${package}]:-}" ] && provides="${package}-abi-${INTERFACE[${package}]}"
    pack_deb "${package}" "${version}" "${tree}" "${depends}" "${provides}" "${description}"
}

# pack_deb <package> <version> <tree> <depends> <provides> <description>: makes the package and uploads it
pack_deb()
{
    local package="$1" version="$2" tree="$3" depends="$4" provides="$5" description="$6"
    mkdir -p "${tree}/DEBIAN"
    {
        echo "Package: ${package}"
        echo "Version: ${version}"
        echo "Architecture: ${ARCH}"
        echo "Maintainer: GUCEF CI"
        [ -n "${depends}" ] && echo "Depends: ${depends}"
        [ -n "${provides}" ] && echo "Provides: ${provides}"
        echo "Section: devel"
        echo "Priority: optional"
        echo "Description: ${description}"
    } > "${tree}/DEBIAN/control"
    find "${tree}" -type d -exec chmod 0755 {} +
    chmod 0644 "${tree}/DEBIAN/control"
    local deb="${WORK}/${package}_${version}_${ARCH}.deb"
    dpkg-deb --root-owner-group -Zgzip --build "${tree}" "${deb}" >/dev/null || return 1
    rm -rf "${tree}"
    publish "${package}" "${deb}" || return 1
    HAVE["${package}_${version}"]=1
}

publish()
{
    local package="$1" deb="$2" code
    if [ -n "${BLOCKED[${package}]:-}" ]; then
        if ! ${PUBLISH_FAILED}; then
            echo "${package}: held back, failed: ${BLOCKED[${package}]}"
            STATUS["${package}"]=blocked
            rm -f "${deb}"
            return 0
        fi
        echo "${package}: published although these tests failed: ${BLOCKED[${package}]}"
    fi
    [ -n "${CI_DEB_KEEP_DIR:-}" ] && mkdir -p "${CI_DEB_KEEP_DIR}" && cp "${deb}" "${CI_DEB_KEEP_DIR}/"
    # the entry of the package in an apt index, for the package set of a dry run
    { dpkg-deb -f "${deb}"; echo "Filename: $(basename "${deb}")"; echo "SHA256: $(sha256sum "${deb}" | cut -d' ' -f1)"; echo; } >> "${WORK}/made.index"
    STATUS["${package}"]=published
    if [ -n "${DRY_RUN}" ]; then
        echo "${package}: made $(basename "${deb}") ($(du -h "${deb}" | cut -f1)), not uploaded (dry run)"
    else
        code="$(curl -s -o "${WORK}/response" -w '%{http_code}' --max-time 900 -H @"${WORK}/header" --upload-file "${deb}" "${UPLOAD_URL}")"
        case "${code}" in
            201) echo "${package}: uploaded $(basename "${deb}" | cut -d_ -f2) to ${OWNER}" ;;
            409) echo "${package}: unchanged, ${OWNER} has this version"; STATUS["${package}"]=unchanged ;;
            *) STATUS["${package}"]=missing; echo "${package}: upload failed (HTTP ${code}): $(head -c 300 "${WORK}/response")"; rm -f "${deb}"; return 1 ;;
        esac
    fi
    rm -f "${deb}"
}

# split_debug <tree> <debug tree>: moves the debug symbols of the binaries of a package into the debug tree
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
        mkdir -p "${debug}/usr/lib/debug/.build-id/${id:0:2}"
        objcopy --only-keep-debug --compress-debug-sections "${file}" "${debug}/usr/lib/debug/.build-id/${id:0:2}/${id:2}.debug" || return 1
        strip --strip-unneeded "${file}" || return 1
    done < <(find "${tree}" -type f -print0)
}

# cmake_dependencies <config file>: the modules a CMake config package looks for
cmake_dependencies()
{
    sed -n 's/^find_dependency(\([A-Za-z0-9_.+-]*\).*/\1/p' "$1"
}

# make_dev <module> <runtime package or ''> <development tree> <debug tree> [plugin]: the -dev package of a module, from
# what 'cmake --install' put into the development tree
make_dev()
{
    local module="$1" runtime="$2" devstage="$3" debug="$4" plugin="${5:-}" package dev version tree share depends dependency config
    package="$(ci_package_name "${module}")"
    dev="${package}-dev"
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
    depends="${BUILD_FILES_PACKAGE}"
    [ -n "${runtime}" ] && depends="${runtime} (= $(version_of "${runtime}")), ${depends}"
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
            depends="${depends}, $(ci_package_name "${dependency}")-dev"
        done
    elif [ -z "${runtime}" ]; then
        echo "${dev}: the build installed no CMake package for ${module}"
        return 1
    fi
    pack_deb "${dev}" "${version}" "${tree}" "${depends}" "" "GUCEF ${module}: headers, CMake package and debug symbols"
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
    pack_deb "${BUILD_FILES_PACKAGE}" "$(version_of "${BUILD_FILES_PACKAGE}")" "${tree}" "" "" "GUCEF build files"
}

# make_module <stage> <lib|plugins> <stem> <development tree>: the package of a library or plugin and its -dev package
make_module()
{
    local stage="$1" dir="$2" stem="$3" devstage="$4" package tree debug file files=() plugin=""
    package="$(ci_package_name "${stem}")"
    if have "${package}" && have "${package}-dev"; then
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
    build_deb "${stage}" "${package}" "${tree}" "GUCEF module ${stem}" "${linked}" "${linked}" || return 1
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
                cmake -S "projects/CMake/modules/${dependency}" -B "${build}" -G Ninja "${BUILD_ARGS[@]}" "${LAUNCHER[@]}" >> "${log}" 2>&1 \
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
    package="$(ci_package_name "${target}")"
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

    # static libraries and header locations: a -dev package only
    for planned in "${!KIND[@]}"; do
        case "${KIND[${planned}]}" in
            static|headers) make_dev "${MODULE_OF[${planned}-dev]}" "" "${devstage}" "" || return 1 ;;
        esac
    done
    make_build_files || return 1

    for extra in "${extras[@]}"; do
        extra_name="${extra%%=*}"
        extra_package="$(ci_package_name "${extra_name}")"
        if ! have "${extra_package}" || ! have "${extra_package}-dev"; then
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
            build_deb "${stage}" "${extra_package}" "${tree}" "${extra_name} of GUCEF" "${extra_linked}" "${extra_linked}" || return 1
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
        modules="${modules}$(ci_package_name "$(stem_of "${file}")")"$'\n'
    done
    for extra in "${extras[@]}"; do
        extra_name="${extra%%=*}"
        ln -sf "../../$(ci_package_name "${extra_name}")/bin/${extra_name}" "${root}/bin/${extra_name}" || return 1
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
    build_deb "${stage}" "${package}" "${tree}" "${program} of GUCEF" "${modules}" "${linked}" || return 1
    make_dev "${program}" "${package}" "${devstage}" "${debug}" || return 1
    rm -rf "${stage}" "${devstage}" "${debug}"
}

echo "Debian packages for ${OWNER}, distribution ${DISTRIBUTION}$(${SCRATCH} && echo ", scratch version ${RUN_VERSION}")"

# what each selected target consists of
PLAN_ARGS=( --also projects/CI/scripts/ci_deb.sh --also projects/CI/scripts/ci_names.sh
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
    || { echo "Debian packages: the packages could not be determined"; exit 1; }
BUILD_FILES_VERSION="$(git -c safe.directory='*' log -1 --format='0.1.0+%ct.g%h' --abbrev=12 -- ':(glob)projects/CMake/*.cmake' \
    projects/CMake/Utils projects/CMake/Templates projects/CMake/ProjectGenTemplates common/include common/test/include projects/CI/scripts/ci_deb.sh)"
[ -n "${BUILD_FILES_VERSION}" ] || { echo "Debian packages: no commit touches the build files"; exit 1; }

# what the feed holds. A dry run compares with nothing and so builds everything
if [ -z "${DRY_RUN}" ]; then
    INDEX_URL="${SERVER%/}/api/packages/${OWNER}/debian/dists/${DISTRIBUTION}/main/binary-${ARCH}/Packages"
    code="$(curl -s -o "${WORK}/index" -w '%{http_code}' --max-time 120 -H @"${WORK}/header" "${INDEX_URL}")"
    case "${code}" in
        200) while read -r entry; do HAVE["${entry}"]=1; done < <(awk '$1 == "Package:" { p = $2 } $1 == "Version:" { v = $2 } /^$/ { if (p != "") print p "_" v; p = "" } END { if (p != "") print p "_" v }' "${WORK}/index") ;;
        404) echo "The feed has no packages yet" ;;
        *) echo "WARNING: the package list of the feed could not be read (HTTP ${code}): every selected target is built" ;;
    esac
fi

# ---------------------------------------------------------------------------
# What is about to be published, and the tests of it
# ---------------------------------------------------------------------------
while IFS=$'\t' read -r _ module _ _ _; do
    [ -n "${module}" ] || continue
    MODULE_OF["$(ci_package_name "${module}")"]="${module}"
    MODULE_OF["$(ci_package_name "${module}")-dev"]="${module}"
done <<< "${PLAN}"
MODULE_OF["${BUILD_FILES_PACKAGE}"]=""
while read -r target service; do
    read_plan "${target}"
    for planned in "${PLANNED[@]}"; do
        VERSIONS["${planned}"]="$(version_of "${planned}")"
        if [ -n "${HAVE[${planned}_${VERSIONS[${planned}]}]:-}" ]; then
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
        [ "${target}" = "GUCEF_exe_ProjectGenerator" ] && [ "${planned%-dev}" = "${planned}" ] && tool=true
        printf '%s\t%s\t%s\t%s\n' "${planned}" "$(version_of "${planned}")" "${MODULE_OF[${planned}]}" "${tool}" >> "${WORK}/set.tsv"
    done
done <<< "${SELECTION}"
# a package which is a tool for one target is one
awk -F'\t' 'NR == FNR { if ($4 == "true") tool[$1] = 1; next } { OFS = "\t"; if ($1 in tool) $4 = "true"; print }' \
    "${WORK}/set.tsv" "${WORK}/set.tsv" | sort -u > "${WORK}/set.sorted" && mv "${WORK}/set.sorted" "${WORK}/set.tsv"

SET_SCRIPT="${REPO_ROOT}/projects/CI/scripts/ci_package_set.py"
SET_URL="${SERVER%/}/api/packages/${OWNER}/generic/gucef-set"
HAVE_LATEST_SET=false
if [ -z "${DRY_RUN}" ] && ! ${SCRATCH}; then
    code="$(curl -s -o "${WORK}/latest.xml" -w '%{http_code}' --max-time 120 -H @"${WORK}/header" "${SET_URL}/latest-${DISTRIBUTION}/set.xml")"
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
rm -rf "${REPORT_ROOT}/packages"
if [ -n "${publish_list}" ] && ! { [ -n "${DRY_RUN}" ] && [ -n "${CI_DEB_SKIP_TESTS:-}" ]; }; then
    PLANNER="$(dirname "${BASH_SOURCE[0]}")/ci_package_plan.py"
    tests="$(python3 -I "${PLANNER}" --repo "${REPO_ROOT}" "${PLAN_ARGS[@]}" --tests --publish "${publish_list}")" \
        || { echo "Debian packages: the tests could not be determined"; exit 1; }
    if [ -z "${tests}" ]; then
        echo "No tests cover what is about to be published"
    else
        test_targets="$(echo "${tests}" | cut -f1 | tr '\n' ' ')"
        echo "Tests before publishing: ${test_targets}"
        # the test code gets neither of the tokens
        env GITHUB_WORKSPACE="${REPO_ROOT}" CI_REPORT_UPLOAD_URL= CELL_ID=packages CELL_MODE=test CELL_PLATFORM=linux64 \
            CELL_COMPILER=gcc CELL_CPP_STANDARD= CELL_BUILD_TYPE=RelWithDebInfo CELL_PRODUCTS="${test_targets}" \
            CELL_BUILD_ROOT="${BUILD_ROOT}/tests" CELL_CLEAN_BUILDS=1 CELL_REPORT_DIR="${REPORT_ROOT}" \
            CELL_CMAKE_ARGS="-DBUILD_SHARED_LIBS=ON -DCMAKE_POLICY_VERSION_MINIMUM=3.5 ${LAUNCHER[*]}" \
            bash "$(dirname "${BASH_SOURCE[0]}")/ci_cell.sh"
        gate="$(python3 -I "${PLANNER}" --repo "${REPO_ROOT}" "${PLAN_ARGS[@]}" --gate "${REPORT_ROOT}/packages/report.json" --publish "${publish_list}")" \
            || { echo "Debian packages: the test results could not be evaluated, nothing is published"; exit 1; }
        while IFS=$'\t' read -r module failed_tests; do
            [ -n "${module}" ] || continue
            BLOCKED["$(ci_package_name "${module}")"]="${failed_tests}"
            BLOCKED["$(ci_package_name "${module}")-dev"]="${failed_tests}"
            TESTS_FAILED=true
        done <<< "${gate}"
    fi
fi

# ---------------------------------------------------------------------------
# Build and publish, one program after the other
# ---------------------------------------------------------------------------
FAILED=""
MANIFEST=""
HELD=""
: > "${WORK}/programs.tsv"
while read -r target service; do
    package="$(ci_package_name "${target}")"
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
        entry="${planned}_$(version_of "${planned}")"
        if [ -z "${HAVE[${entry}]:-}" ]; then
            missing+=( "${planned}" )
            [ -z "${BLOCKED[${planned}]:-}" ] && unblocked=$((unblocked + 1))
        fi
        [ -n "${BLOCKED[${planned}]:-}" ] && held_by="${held_by},${BLOCKED[${planned}]}"
        # an image installs the runtime packages
        [ "${planned%-dev}" = "${planned}" ] && words="${words:+${words},}\"${entry}\""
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
mkdir -p "${REPORT_ROOT}/packages"
OWNER="${OWNER}" DISTRIBUTION="${DISTRIBUTION}" ARCH="${ARCH}" SCRATCH="${SCRATCH}" PUBLISH_FAILED="${PUBLISH_FAILED}" \
JOB_FAILED="$([ -n "${FAILED}" ] || ${TESTS_FAILED} && echo true || echo false)" \
RUN_ID="${CI_RUN_ID:-}" COMMIT="${CI_SHA:-${GITHUB_SHA:-}}" REF="${REF}" \
python3 -I - "${REPORT_ROOT}/packages/report.json" "${WORK}/packages.tsv" "${WORK}/programs.tsv" <<'PY'
import json, os, sys

path, packages_file, programs_file = sys.argv[1:4]
env = os.environ
try:
    with open(path, encoding="utf-8") as f:
        report = json.load(f)
except (OSError, ValueError):
    report = {"schema": 1, "cell": "packages", "platform": "linux64", "compiler": "gcc", "cppStandard": "",
              "buildType": "RelWithDebInfo", "mode": "test", "runId": env["RUN_ID"], "commit": env["COMMIT"], "ref": env["REF"],
              "products": []}

def rows(name):
    with open(name, encoding="utf-8") as f:
        return [line.rstrip("\n").split("\t") for line in f if line.strip()]

def listed(text):
    return [t for t in text.split(",") if t]

packages = [{"name": n, "module": m, "version": v, "status": s, "blockedBy": listed(b)}
            for n, m, v, s, b in sorted(rows(packages_file))]
def needed(words):
    # "name_version" of each package of a program, quoted and comma separated
    return [dict(zip(("name", "version"), entry.split("_", 1))) for entry in json.loads("[%s]" % words)]

programs = [{"name": t, "package": p, "status": s, "blockedBy": listed(b), "packages": needed(w)}
            for t, p, s, b, w in rows(programs_file)]
states = {e["status"] for e in packages + programs}
if "failed" in states:
    status = "failed"
elif "blocked" in states:
    status = "partial" if "published" in states else "blocked"
else:
    status = "ok"
report["status"] = "failed" if env["JOB_FAILED"] == "true" else "ok"
report["publish"] = {"owner": env["OWNER"], "distribution": env["DISTRIBUTION"], "arch": env["ARCH"], "scratch": env["SCRATCH"] == "true",
                     "publishFailedTests": env["PUBLISH_FAILED"] == "true", "status": status,
                     "packages": packages, "programs": programs}
with open(path, "w", encoding="utf-8") as f:
    json.dump(report, f, indent=2)
    f.write("\n")
PY
ci_upload_report "${CI_REPORT_UPLOAD_URL:-}" "${REPORT_TOKEN}" "${CI_RUN_ID:-local}-packages" "${WORK}" \
    "${REPORT_ROOT}/packages/report.json" "${REPORT_ROOT}/packages/"*.log.gz

if [ -z "${DRY_RUN}" ]; then
    echo "apt source: deb [signed-by=/etc/apt/keyrings/${OWNER}.asc] ${SERVER%/}/api/packages/${OWNER}/debian ${DISTRIBUTION} main"
    echo "its key:    ${SERVER%/}/api/packages/${OWNER}/debian/repository.key"
fi
if ${TESTS_FAILED}; then
    if ${PUBLISH_FAILED}; then
        echo "Debian packages: tests failed; published anyway (CI_PUBLISH_FAILED_TESTS)"
    else
        echo "Debian packages: tests failed; what depends on them was held back"
    fi
fi
if [ -n "${FAILED}" ]; then
    echo "Debian packages: FAILED:${FAILED}"
fi
if [ -n "${FAILED}" ] || ${TESTS_FAILED}; then
    exit 1
fi

# ---------------------------------------------------------------------------
# The package set: only of a run in which everything was built and every test passed
# ---------------------------------------------------------------------------
write_set()
{
    local index="$1" out="$2"
    python3 -I "${SET_SCRIPT}" write --index "${index}" --packages "${WORK}/set.tsv" --snapshot "${CI_RUN_ID:-local}" \
        --revision "${CI_SHA:-${GITHUB_SHA:-$(git -c safe.directory='*' rev-parse HEAD)}}" --distribution "${DISTRIBUTION}" --out "${out}"
}

# upload_set <file> <version>
upload_set()
{
    local code
    code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 120 -H @"${WORK}/header" -X PUT --upload-file "$1" "${SET_URL}/$2/set.xml")"
    if [ "${code}" = "409" ]; then
        curl -s -o /dev/null --max-time 60 -H @"${WORK}/header" -X DELETE "${SET_URL}/$2/set.xml"
        code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 120 -H @"${WORK}/header" -X PUT --upload-file "$1" "${SET_URL}/$2/set.xml")"
    fi
    [ "${code}" = "201" ] || [ "${code}" = "200" ] || { echo "Package set: upload of $2 failed (HTTP ${code})"; return 1; }
}

if [ -n "${DRY_RUN}" ]; then
    if [ -n "${CI_DEB_KEEP_DIR:-}" ]; then
        cp "${WORK}/made.index" "${CI_DEB_KEEP_DIR}/Packages"
        mkdir -p "${CI_DEB_KEEP_DIR}/sets/latest-${DISTRIBUTION}"
        write_set "${CI_DEB_KEEP_DIR}/Packages" "${CI_DEB_KEEP_DIR}/sets/latest-${DISTRIBUTION}/set.xml" || exit 1
        echo "Package set: ${CI_DEB_KEEP_DIR}/sets/latest-${DISTRIBUTION}/set.xml"
    fi
elif ! ${SCRATCH} && ! ${PUBLISH_FAILED}; then
    code="$(curl -s -o "${WORK}/index" -w '%{http_code}' --max-time 120 -H @"${WORK}/header" "${INDEX_URL}")"
    [ "${code}" = "200" ] || { echo "Package set: the package list of the feed could not be read (HTTP ${code})"; exit 1; }
    write_set "${WORK}/index" "${WORK}/set.xml" || exit 1
    upload_set "${WORK}/set.xml" "${CI_RUN_ID:-0}" || exit 1
    echo "Package set: published ${CI_RUN_ID:-0}"
    if ! ${HAVE_LATEST_SET} || python3 -I "${SET_SCRIPT}" covers "${WORK}/set.xml" "${WORK}/latest.xml"; then
        upload_set "${WORK}/set.xml" "latest-${DISTRIBUTION}" || exit 1
        echo "Package set: it is the latest of ${DISTRIBUTION}"
    else
        echo "Package set: the latest one is left as it is, this run did not cover all its packages"
    fi
fi
echo "Debian packages: done"
