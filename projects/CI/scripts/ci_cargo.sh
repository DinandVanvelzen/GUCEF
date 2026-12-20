#!/bin/bash
# Builds the modules and plugins of executable targets (projects/CMake/targets/GUCEF_exe_*) and publishes them as Cargo
# crates to a Cargo registry, by default the Cargo registry of Forgejo (/api/packages/<owner>/cargo). It is the Cargo
# counterpart of ci_conan.sh and ci_deb.sh, and follows the same rules (ci_package_common.sh, ci_package_plan.py,
# ci_select_targets.py and ci_package_report.py are shared with them):
#   - Every library, plugin, static library and header location of the selected targets is a crate that preserves module
#     casing (gucefCORE: gucefCORE; non-gucef/gup modules get gucef-<module>). Programs are no crates. gucef-cmake-dev holds the build files the CMake packages need
#     and every crate depends on it.
#   - A crate is the install tree of the CMake package of its module, built once as RelWithDebInfo and stripped of its
#     symbols:  include/<module>/, lib/lib<module>.so* or .a, lib/cmake/<module>/ (the CMake package), share/gucef/data/
#     and share/gucef/modules/<module>/ModuleInfo.xml (the definition for ProjectGenerator), plus the Cargo.toml with the
#     [package.metadata.gucef] table that ProjectGenCargoPackages reads, and an empty src/lib.rs. The manifest lists those
#     dirs in its 'include', which is what puts prebuilt files into a crate: cargo does not ship build output by itself.
#     A crate depends on the exact version of the crates of the modules its CMake package finds (find_dependency).
#   - Versions come from ci_package_plan.py: 0.1.<time of the last commit that changed what the crate is made of>; the
#     commit is the source-revision of the manifest. In a scratch run every crate has the version
#     0.0.0-scratch<run>.g<commit>. A registry holds a version once and ignores build metadata (+...), which is why the
#     version is not the 0.1.0+<time>.g<commit> of the other package feeds.
#   - Only crates (by name and version) the registry lacks are made and published. Tests gate the publication exactly as
#     in ci_deb.sh: the tests of what is about to be published and of what depends on it run first, and a failed test
#     holds back that module and its dependents. Crates are published in the order of their dependencies.
#   - A run of a published branch in which everything was made and every test passed records its crates as a package set
#     (ci_cargo_tools.py write-set), in the generic registry as gucef-set/<run id>/set-cargo.xml and, when it has every
#     package the latest one has, gucef-set/latest-cargo/set-cargo.xml. Feed type cargo of ProjectGenerator reads it.
# Limitations, see infra/k3s/forgejo/README.md: the registry has to accept crates of the size of the libraries (a crate
# is a gzip compressed tar archive, no debug symbols are included), binaries are Linux x86-64 builds only, and crates.io
# does not accept this kind of crate.
# A run of a published branch publishes to the owner of the repository; a run of any other ref publishes to the scratch
# owner, whose packages are deleted after a day (infra/k3s/forgejo/package-retention).
# Environment:
#   CI_PACKAGES          comma separated programs or targets, 'all': the targets whose modules are packaged (as ci_deb.sh)
#   CI_IMAGES            images of images.json, their targets are packaged too
#   CI_PACKAGE_OWNER     owner of the packages of published branches (Forgejo registry)
#   CI_SCRATCH_OWNER     owner of the packages of every other ref (default ci-scratch)
#   CI_PACKAGE_TOKEN     token that may write packages of that owner, or CI_PACKAGE_TOKEN_FILE: a file holding it
#   CI_SERVER_URL        URL of the Forgejo server
#   CI_REF, CI_SHA, CI_RUN_ID   ref, commit and id of the run
#   CI_PUSH_BRANCHES     comma separated published branches (default master,main)
# Any other registry with the sparse protocol and the publish API can be the feed:
#   CARGO_FEED_URL       URL of the registry of published branches: where config.json is (default: the Forgejo registry of
#                        CI_PACKAGE_OWNER)
#   CARGO_FEED_SCRATCH_URL  URL of the registry of every other ref (default: the Forgejo registry of CI_SCRATCH_OWNER)
#   CARGO_FEED_API_URL   base URL of the publish API when it is not the URL of the registry (default the same)
#   CARGO_FEED_TOKEN (or CARGO_FEED_TOKEN_FILE)  the token of the registry (default CI_PACKAGE_TOKEN), sent as the
#                        Authorization header 'token <value>' through a file, never on a command line
#   CARGO_FEED_SET_URL   base URL of the generic registry for the package sets (default: that of the Forgejo owner)
# Optional:
#   CI_PUBLISH_FAILED_TESTS  true: publish even what a failed test would hold back (default false)
#   CI_REPORT_UPLOAD_URL, CI_REPORT_TOKEN (or CI_REPORT_TOKEN_FILE)   where the report goes, as in ci_deb.sh
#   CI_REPORT_DIR        root of the reports (default ci-report): <root>/cargo-packages/report.json
#   CI_MATRIX_DIR, CI_TARGET_LIST_DIR   as in ci_deb.sh
#   CI_CARGO_BUILD_ROOT  where the targets are built (default common/bin/cargo)
#   CI_CARGO_DRY_RUN=1   makes the crates and publishes nothing; the registry is only read
#   CI_CARGO_KEEP_DIR    writes the crates there as a registry of static files (config.json, the index, crates/) and the
#                        package set as sets/latest-cargo/set-cargo.xml
#   CI_CARGO_KEEP_URL    where CI_CARGO_KEEP_DIR is served from (default file://<dir>): the dl of its config.json
#   CI_CARGO_SKIP_TESTS=1  only with a dry run or CI_CARGO_KEEP_DIR: makes the crates without running tests
# Writes manifest={} and blocked=<JSON: for each module a failed test concerns, those tests> to GITHUB_OUTPUT. A module that
# fails does not stop the others; the exit code is non-zero when any build, publication or test failed.

set -u
REPO_ROOT="${GITHUB_WORKSPACE:-$(pwd)}"
cd "${REPO_ROOT}" || exit 1
SCRIPTS_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPTS_DIR}/ci_names.sh"
source "${SCRIPTS_DIR}/ci_package_common.sh"
TOOLS="${SCRIPTS_DIR}/ci_cargo_tools.py"
MATRIX_DIR="${CI_MATRIX_DIR:-projects/CI/matrix}"
TARGET_LIST_DIR="${CI_TARGET_LIST_DIR:-projects/CI/targets/linux64}"
DRY_RUN="${CI_CARGO_DRY_RUN:-}"
SKIP_TESTS="${CI_CARGO_SKIP_TESTS:-}"
KEEP_DIR="${CI_CARGO_KEEP_DIR:-}"

wanted="$(echo "${CI_PACKAGES:-},${CI_IMAGES:-}" | tr -d ', ')"
[ -n "${wanted}" ] || { echo "No packages requested"; exit 0; }

TOKEN="$(ci_read_secret "${CARGO_FEED_TOKEN:-${CI_PACKAGE_TOKEN:-}}" "${CARGO_FEED_TOKEN_FILE:-${CI_PACKAGE_TOKEN_FILE:-}}")"
unset CARGO_FEED_TOKEN CARGO_FEED_TOKEN_FILE CI_PACKAGE_TOKEN CI_PACKAGE_TOKEN_FILE
REPORT_TOKEN="$(ci_read_secret "${CI_REPORT_TOKEN:-}" "${CI_REPORT_TOKEN_FILE:-}")"
unset CI_REPORT_TOKEN CI_REPORT_TOKEN_FILE
PUBLISH_FAILED=false
case "${CI_PUBLISH_FAILED_TESTS:-}" in true|1) PUBLISH_FAILED=true ;; esac
REPORT_ROOT="${CI_REPORT_DIR:-ci-report}"
case "${REPORT_ROOT}" in /*) ;; *) REPORT_ROOT="${REPO_ROOT}/${REPORT_ROOT}" ;; esac
if [ -z "${DRY_RUN}" ] && [ -z "${KEEP_DIR}" ] && [ -z "${TOKEN}" ]; then
    echo "Cargo packages: skipped, no token (CI_PACKAGE_TOKEN or CARGO_FEED_TOKEN; infra/k3s/forgejo/setup.sh sets the secret)"
    exit 0
fi

need=""
command -v cmake >/dev/null || need="${need} cmake"
command -v ninja >/dev/null || need="${need} ninja-build"
command -v objcopy >/dev/null || need="${need} binutils"
command -v ccache >/dev/null || need="${need} ccache"
command -v python3 >/dev/null || need="${need} python3"
if [ -n "${need}" ]; then
    echo "Installing:${need}"
    SUDO=""
    [ "$(id -u)" -eq 0 ] || SUDO="sudo -n"
    ${SUDO} apt-get update -qq && ${SUDO} apt-get install -y -qq ${need} >/dev/null || echo "WARNING: could not install${need}"
fi
for tool in cmake ninja strip python3 curl; do
    command -v "${tool}" >/dev/null || { echo "Cargo packages: ${tool} is not installed"; exit 1; }
done
LAUNCHER=()
if command -v ccache >/dev/null; then
    LAUNCHER=( -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache )
fi

# ---------------------------------------------------------------------------
# The targets, the registry and the versions
# ---------------------------------------------------------------------------
SELECTION="$(CI_PACKAGES="${CI_PACKAGES:-}" CI_IMAGES="${CI_IMAGES:-}" python3 -I "${SCRIPTS_DIR}/ci_select_targets.py" "${MATRIX_DIR}/images.json" "${TARGET_LIST_DIR}")" || exit 1
[ -n "${SELECTION}" ] || { echo "Cargo packages: nothing selected"; exit 0; }

SCRATCH=false
REF="${CI_REF:-${GITHUB_REF:-}}"
SERVER="${CI_SERVER_URL:-}"
if ci_scratch_ref "${REF}"; then
    SCRATCH=true
    OWNER="${CI_SCRATCH_OWNER:-ci-scratch}"
    FEED_URL="${CARGO_FEED_SCRATCH_URL:-}"
else
    OWNER="${CI_PACKAGE_OWNER:-}"
    FEED_URL="${CARGO_FEED_URL:-}"
fi
if [ -z "${FEED_URL}" ]; then
    [[ "${OWNER}" =~ ^[A-Za-z0-9][A-Za-z0-9._-]*$ ]] || { echo "Cargo packages: no valid package owner '${OWNER}'"; exit 1; }
    FEED_URL="${SERVER%/}/api/packages/${OWNER}/cargo"
fi
FEED_URL="${FEED_URL%/}"
API_URL="${CARGO_FEED_API_URL:-${FEED_URL}}"
SET_URL=""
if [ -n "${CARGO_FEED_SET_URL:-}" ]; then
    SET_URL="${CARGO_FEED_SET_URL%/}/gucef-set"
elif [ -n "${SERVER}" ] && [ -n "${CI_PACKAGE_OWNER:-}" ] && ! ${SCRATCH}; then
    SET_URL="${SERVER%/}/api/packages/${CI_PACKAGE_OWNER}/generic/gucef-set"
fi
RUN_VERSION=""
if ${SCRATCH}; then
    RUN_VERSION="$(ci_package_version "${REF}" "${CI_RUN_ID:-0}" "${CI_SHA:-${GITHUB_SHA:-}}" | tr '~' '-')"
elif [ "$(git -c safe.directory='*' rev-parse --is-shallow-repository 2>/dev/null)" = "true" ]; then
    echo "Cargo packages: the checkout is shallow: versions need the whole history (fetch-depth: 0)"
    exit 1
fi
BUILD_ROOT="${CI_CARGO_BUILD_ROOT:-common/bin/cargo}"
case "${BUILD_ROOT}" in /*) ;; *) BUILD_ROOT="${REPO_ROOT}/${BUILD_ROOT}" ;; esac
REVISION="${CI_SHA:-${GITHUB_SHA:-$(git -c safe.directory='*' rev-parse HEAD 2>/dev/null)}}"

WORK="$(umask 077 && mktemp -d "${RUNNER_TEMP:-${TMPDIR:-/tmp}}/ci-cargo.XXXXXX")" || exit 1
trap 'rm -rf "${WORK}"' EXIT
CRATES="${WORK}/crates"
mkdir -p "${CRATES}"
# the token goes to the registry as a header read from a file, never as an argument
( umask 077; : > "${WORK}/header"; [ -z "${TOKEN}" ] || printf 'Authorization: token %s\n' "${TOKEN}" > "${WORK}/header" )
unset TOKEN

BUILD_ARGS=( -DCMAKE_BUILD_TYPE=RelWithDebInfo -DBUILD_SHARED_LIBS=ON -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DGUCEF_EXPORT_TARGET_PACKAGES=ON )
BUILD_FILES_CRATE="gucef-cmake-dev"

echo "Cargo packages for ${OWNER} at ${FEED_URL}$(${SCRATCH} && echo ", scratch version ${RUN_VERSION}")"

# what each selected target consists of: the same plan as the Debian packages, with the files of this script as part of what
# a crate is made of
PLAN_ARGS=( --also projects/CI/scripts/ci_cargo.sh --also projects/CI/scripts/ci_cargo_tools.py --also projects/CI/scripts/ci_names.sh
            --also projects/CMake/GUCEFBuildSetup.cmake --also projects/CMake/ConfigureBuild.cmake
            --also projects/CMake/Utils/GUCEFConfigTargets.cmake --also projects/CI/scripts/ci_package_plan.py )
while read -r target service; do
    PLAN_ARGS+=( --target "${target}" )
done <<< "${SELECTION}"
PLAN="$(python3 -I "${SCRIPTS_DIR}/ci_package_plan.py" --repo "${REPO_ROOT}" "${PLAN_ARGS[@]}")" \
    || { echo "Cargo packages: the packages could not be determined"; exit 1; }

# the crates of the run: of every module, by module name. TARGET_OF lists the modules of each target
declare -A PKG_OF=() VERSION_OF=() KIND_OF=() REQUIRES_OF=() STATUS=() BLOCKED=() TARGET_MODULES=() DONE_OF=()
ORDER=()
while IFS=$'\t' read -r target module suffix _ kind; do
    [ -n "${module}" ] && [ "${kind}" != "program" ] || continue
    PKG_OF["${module}"]="$(ci_cased_package_name "${module}")"
    if ${SCRATCH}; then
        VERSION_OF["${module}"]="${RUN_VERSION}"
    else
        VERSION_OF["${module}"]="0.1.${suffix%%.g*}"
    fi
    KIND_OF["${module}"]="${kind}"
    case " ${TARGET_MODULES[${target}]:-} " in
        *" ${module} "*) ;;
        *) TARGET_MODULES["${target}"]="${TARGET_MODULES[${target}]:-} ${module}" ;;
    esac
done <<< "${PLAN}"
[ ${#PKG_OF[@]} -gt 0 ] || { echo "Cargo packages: the selected targets have no packages"; exit 1; }
if ${SCRATCH}; then
    BUILD_FILES_VERSION="${RUN_VERSION}"
else
    BUILD_FILES_VERSION="$(git -c safe.directory='*' log -1 --format='0.1.%ct' -- ':(glob)projects/CMake/*.cmake' \
        projects/CMake/Utils projects/CMake/Templates projects/CMake/ProjectGenTemplates common/include common/test/include projects/CI/scripts/ci_cargo.sh)"
    [ -n "${BUILD_FILES_VERSION}" ] || { echo "Cargo packages: no commit touches the build files"; exit 1; }
fi
PKG_OF["${BUILD_FILES_CRATE}"]="${BUILD_FILES_CRATE}"
VERSION_OF["${BUILD_FILES_CRATE}"]="${BUILD_FILES_VERSION}"
KIND_OF["${BUILD_FILES_CRATE}"]="files"

# cmake_dependencies <config file>: the modules a CMake config package looks for
cmake_dependencies()
{
    sed -n 's/^find_dependency(\([A-Za-z0-9_.+-]*\).*/\1/p' "$1"
}

# crate_has <module>: the registry has the crate in this version
crate_has()
{
    python3 -I "${TOOLS}" have --index "${FEED_URL}" --header-file "${WORK}/header" --name "${PKG_OF[$1]}" --version "${VERSION_OF[$1]}"
}

# ---------------------------------------------------------------------------
# What the registry holds, and the tests of what is about to be published
# ---------------------------------------------------------------------------
ORDER=( "${BUILD_FILES_CRATE}" )
for module in "${!PKG_OF[@]}"; do
    [ "${module}" = "${BUILD_FILES_CRATE}" ] || ORDER+=( "${module}" )
done
for module in "${ORDER[@]}"; do
    STATUS["${module}"]=missing
    if [ -z "${DRY_RUN}" ] && [ -z "${KEEP_DIR}" ]; then
        crate_has "${module}"
        case $? in
            0) STATUS["${module}"]=unchanged ;;
            2) echo "WARNING: the index of ${FEED_URL} could not be read: ${PKG_OF[${module}]} is taken to be missing" ;;
        esac
    fi
done

# the crates of the run as the package set lists them: crate, version, module, whether it is a tool (never for crates)
: > "${WORK}/set.tsv"
for module in "${ORDER[@]}"; do
    printf '%s\t%s\t%s\t%s\n' "${PKG_OF[${module}]}" "${VERSION_OF[${module}]}" "$([ "${module}" = "${BUILD_FILES_CRATE}" ] || echo "${module}")" false >> "${WORK}/set.tsv"
done

SET_SCRIPT="${SCRIPTS_DIR}/ci_package_set.py"
HAVE_LATEST_SET=false
if [ -n "${SET_URL}" ] && [ -z "${DRY_RUN}" ] && ! ${SCRATCH}; then
    code="$(curl -s -o "${WORK}/latest.xml" -w '%{http_code}' --max-time 120 -H @"${WORK}/header" "${SET_URL}/latest-cargo/set-cargo.xml")"
    [ "${code}" = "200" ] && HAVE_LATEST_SET=true
fi

publish_list=""
for module in "${ORDER[@]}"; do
    [ "${module}" = "${BUILD_FILES_CRATE}" ] && continue
    [ "${STATUS[${module}]}" = "missing" ] && publish_list="${publish_list:+${publish_list},}${module}"
done
# crates the registry holds that no package set vouches for yet are tested too before they become part of one
if [ -z "${DRY_RUN}" ] && [ -z "${KEEP_DIR}" ] && ! ${SCRATCH} && [ -n "${SET_URL}" ]; then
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
rm -rf "${REPORT_ROOT}/cargo-packages"
if [ -n "${publish_list}" ] && ! { [ -n "${SKIP_TESTS}" ] && { [ -n "${DRY_RUN}" ] || [ -n "${KEEP_DIR}" ]; }; }; then
    ci_package_tests "${publish_list}" cargo-packages
    case $? in
        2) echo "Cargo packages: the tests could not be determined"; exit 1 ;;
        3) echo "Cargo packages: the test results could not be evaluated, nothing is published"; exit 1 ;;
    esac
    while IFS=$'\t' read -r module failed_tests; do
        [ -n "${module}" ] || continue
        BLOCKED["${module}"]="${failed_tests}"
        TESTS_FAILED=true
    done <<< "${GATE}"
fi

# ---------------------------------------------------------------------------
# Build the targets that have a crate the registry lacks
# ---------------------------------------------------------------------------
# strip_binaries <tree>: removes the symbols of the binaries of a crate
strip_binaries()
{
    local file
    while IFS= read -r -d '' file; do
        if [ "$(head -c 4 "${file}" | od -An -tx1 | tr -d ' \n')" = "7f454c46" ]; then
            strip --strip-unneeded "${file}" || return 1
        fi
    done < <(find "$1" -type f ! -type l -print0)
    return 0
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

# make_crate <module> <development tree>: the crate of a module from what 'cmake --install' put into the tree. Sets REQUIRES_OF
make_crate()
{
    local module="$1" devstage="$2" crate version tree config dependency file requires="" kind lib_names=""
    crate="${PKG_OF[${module}]}"
    version="${VERSION_OF[${module}]}"
    tree="${WORK}/tree-${crate}"
    rm -rf "${tree}"
    mkdir -p "${tree}"
    config="${devstage}/lib/cmake/${module}/${module}Config.cmake"
    [ -f "${config}" ] || { echo "${crate}: the build installed no CMake package for ${module}"; return 1; }
    mkdir -p "${tree}/lib/cmake" "${tree}/share/gucef/modules/${module}"
    cp -a "${devstage}/lib/cmake/${module}" "${tree}/lib/cmake/" || return 1
    if [ -d "${devstage}/include/${module}" ]; then
        mkdir -p "${tree}/include"
        cp -a "${devstage}/include/${module}" "${tree}/include/" || return 1
    fi
    for file in "${devstage}/lib/lib${module}.so" "${devstage}/lib/lib${module}.so."* "${devstage}/lib/lib${module}.a"; do
        [ -e "${file}" ] || [ -L "${file}" ] || continue
        cp -a "${file}" "${tree}/lib/" || return 1
        lib_names="${module}"
    done
    if [ -d "${devstage}/share/gucef/data/${module}" ]; then
        mkdir -p "${tree}/share/gucef/data"
        cp -a "${devstage}/share/gucef/data/${module}" "${tree}/share/gucef/data/" || return 1
    fi
    python3 -I "${SCRIPTS_DIR}/ci_package_plan.py" --repo "${REPO_ROOT}" --descriptor "${module}" \
        > "${tree}/share/gucef/modules/${module}/ModuleInfo.xml" || return 1
    strip_binaries "${tree}" || return 1
    # the crates of the modules the CMake package finds, in the version of this run
    requires="${BUILD_FILES_CRATE}=${VERSION_OF[${BUILD_FILES_CRATE}]}"
    for dependency in $(cmake_dependencies "${config}" | sort -u); do
        [ "${dependency}" = "${module}" ] && continue
        if [ -z "${PKG_OF[${dependency}]:-}" ]; then
            # a package of the system, such as Threads, is no crate
            [ -d "projects/CMake/modules/${dependency}" ] || continue
            echo "${crate}: it needs ${dependency}, which no target of this run packages"
            return 1
        fi
        requires="${requires},${PKG_OF[${dependency}]}=${VERSION_OF[${dependency}]}"
        REQUIRES_OF["${module}"]="${REQUIRES_OF[${module}]:-}${REQUIRES_OF[${module}]:+ }${dependency}"
    done
    case "${KIND_OF[${module}]}" in
        static) kind=static ;;
        headers) kind=headers ;;
        *) kind=shared ;;
    esac
    python3 -I "${TOOLS}" crate --tree "${tree}" --name "${crate}" --version "${version}" --module "${module}" --kind "${kind}" \
        --out "${CRATES}" --requires "${requires}" --revision "${REVISION}" ${lib_names:+--lib-names "${lib_names}"} > /dev/null || return 1
    rm -rf "${tree}"
    DONE_OF["${module}"]=made
}

# make_build_files: the crate with the build files the CMake packages need
make_build_files()
{
    local tree root
    tree="${WORK}/tree-${BUILD_FILES_CRATE}"
    root="${tree}/share/gucef"
    rm -rf "${tree}"
    mkdir -p "${root}/projects/CMake" "${root}/common/test"
    cp -a projects/CMake/*.cmake projects/CMake/Utils projects/CMake/Templates projects/CMake/ProjectGenTemplates "${root}/projects/CMake/" || return 1
    cp -a common/include "${root}/common/" || return 1
    cp -a common/test/include "${root}/common/test/" || return 1
    python3 -I "${TOOLS}" crate --tree "${tree}" --name "${BUILD_FILES_CRATE}" --version "${VERSION_OF[${BUILD_FILES_CRATE}]}" \
        --module "${BUILD_FILES_CRATE}" --kind files --out "${CRATES}" --revision "${REVISION}" \
        --description "GUCEF build files" > /dev/null || return 1
    rm -rf "${tree}"
    DONE_OF["${BUILD_FILES_CRATE}"]=made
}

# make_target <target>: builds the target and makes the crates of its modules the registry lacks
make_target()
{
    local target="$1" build devstage module log
    build="${BUILD_ROOT}/${target}"
    devstage="${WORK}/devstage-${target}"
    log="${WORK}/${target}.log"
    cmake -S "projects/CMake/targets/${target}" -B "${build}" -G Ninja "${BUILD_ARGS[@]}" "${LAUNCHER[@]}" > "${log}" 2>&1 \
        && ninja -C "${build}" >> "${log}" 2>&1 \
        && cmake --install "${build}" --prefix "${devstage}" >> "${log}" 2>&1 \
        && install_header_modules "${devstage}" "${log}" \
        || { tail -n 40 "${log}"; echo "${target}: the build failed"; rm -rf "${build}" "${devstage}"; return 1; }
    rm -rf "${build}"
    local ok=true
    for module in ${TARGET_MODULES[${target}]}; do
        [ "${STATUS[${module}]}" = "missing" ] && [ -z "${DONE_OF[${module}]:-}" ] || continue
        [ -n "${BLOCKED[${module}]:-}" ] && ! ${PUBLISH_FAILED} && continue
        make_crate "${module}" "${devstage}" || { echo "${PKG_OF[${module}]}: the crate could not be made"; STATUS["${module}"]=failed; ok=false; }
    done
    rm -rf "${devstage}"
    ${ok}
}

FAILED=""
HELD=""
echo "::group::Building"
if [ "${STATUS[${BUILD_FILES_CRATE}]}" = "missing" ]; then
    make_build_files || { echo "${BUILD_FILES_CRATE}: the crate could not be made"; STATUS["${BUILD_FILES_CRATE}"]=failed; FAILED="${FAILED} ${BUILD_FILES_CRATE}"; }
fi
while read -r target service; do
    for module in ${TARGET_MODULES[${target}]:-}; do
        if [ "${STATUS[${module}]}" = "missing" ] && { [ -z "${BLOCKED[${module}]:-}" ] || ${PUBLISH_FAILED}; } && [ -z "${DONE_OF[${module}]:-}" ]; then
            make_target "${target}" || FAILED="${FAILED} ${target}"
            break
        fi
    done
done <<< "${SELECTION}"
echo "::endgroup::"

# ---------------------------------------------------------------------------
# Publish, in the order of the dependencies
# ---------------------------------------------------------------------------
declare -A VISITED=()
PUBLISH_ORDER=()
visit()
{
    local module="$1" required
    [ -n "${VISITED[${module}]:-}" ] && return
    VISITED["${module}"]=1
    for required in ${REQUIRES_OF[${module}]:-}; do
        visit "${required}"
    done
    PUBLISH_ORDER+=( "${module}" )
}
for module in "${ORDER[@]}"; do visit "${module}"; done

for module in "${PUBLISH_ORDER[@]}"; do
    [ "${STATUS[${module}]}" = "missing" ] || continue
    crate="${PKG_OF[${module}]}"
    version="${VERSION_OF[${module}]}"
    held_by="${BLOCKED[${module}]:-}"
    for required in ${REQUIRES_OF[${module}]:-}; do
        case "${STATUS[${required}]:-}" in
            failed) held_by="${held_by:+${held_by},}${required}"; STATUS["${module}"]=failed ;;
            blocked) held_by="${held_by:+${held_by},}${BLOCKED[${required}]:-${required}}" ;;
        esac
    done
    if [ "${STATUS[${module}]}" = "failed" ]; then
        echo "${crate}: not published, a crate it needs failed"
        FAILED="${FAILED} ${crate}"
        continue
    fi
    if [ -n "${held_by}" ] && ! ${PUBLISH_FAILED}; then
        echo "${crate}: held back, failed: ${held_by}"
        STATUS["${module}"]=blocked
        BLOCKED["${module}"]="${held_by}"
        HELD="${HELD:+${HELD},}\"${module}\":[\"${held_by//,/\",\"}\"]"
        continue
    fi
    [ -n "${held_by}" ] && echo "${crate}: published although these tests failed: ${held_by}"
    if [ -z "${DONE_OF[${module}]:-}" ]; then
        echo "${crate}: ${version} was not made"
        STATUS["${module}"]=failed
        FAILED="${FAILED} ${crate}"
        continue
    fi
    if [ -n "${DRY_RUN}" ]; then
        echo "${crate}: made ${version}, not published (dry run)"
        STATUS["${module}"]=published
    else
        result="$(python3 -I "${TOOLS}" publish --crates "${CRATES}" --api "${API_URL}" --header-file "${WORK}/header" --only "${crate}-${version}")"
        case "${result##*$'\t'}" in
            published) echo "${crate}: published ${version} to ${FEED_URL}"; STATUS["${module}"]=published ;;
            exists) echo "${crate}: unchanged, the registry has ${version}"; STATUS["${module}"]=unchanged ;;
            *) echo "${crate}: publication failed"; STATUS["${module}"]=failed; FAILED="${FAILED} ${crate}" ;;
        esac
    fi
done

if [ -n "${GITHUB_OUTPUT:-}" ]; then
    echo "manifest={}" >> "${GITHUB_OUTPUT}"
    echo "blocked={${HELD}}" >> "${GITHUB_OUTPUT}"
fi

# ---------------------------------------------------------------------------
# The report: that of the tests, with what was published or held back
# ---------------------------------------------------------------------------
: > "${WORK}/packages.tsv"
for module in "${ORDER[@]}"; do
    status="${STATUS[${module}]}"
    [ "${status}" = "missing" ] && status=failed
    reasons=""
    [ "${status}" = "unchanged" ] || reasons="${BLOCKED[${module}]:-}"
    printf '%s\t%s\t%s\t%s\t%s\n' "${PKG_OF[${module}]}" "$([ "${module}" = "${BUILD_FILES_CRATE}" ] || echo "${module}")" "${VERSION_OF[${module}]}" "${status}" "${reasons}" >> "${WORK}/packages.tsv"
done
: > "${WORK}/programs.tsv"
mkdir -p "${REPORT_ROOT}/cargo-packages"
OWNER="${OWNER}" DISTRIBUTION="cargo" ARCH="$(uname -m)" \
SCRATCH="${SCRATCH}" PUBLISH_FAILED="${PUBLISH_FAILED}" CELL=cargo-packages FEED=cargo \
JOB_FAILED="$([ -n "${FAILED}" ] || ${TESTS_FAILED} && echo true || echo false)" \
RUN_ID="${CI_RUN_ID:-}" COMMIT="${CI_SHA:-${GITHUB_SHA:-}}" REF="${REF}" \
python3 -I "${SCRIPTS_DIR}/ci_package_report.py" "${REPORT_ROOT}/cargo-packages/report.json" "${WORK}/packages.tsv" "${WORK}/programs.tsv"
ci_upload_report "${CI_REPORT_UPLOAD_URL:-}" "${REPORT_TOKEN}" "${CI_RUN_ID:-local}-cargo-packages" "${WORK}" \
    "${REPORT_ROOT}/cargo-packages/report.json" "${REPORT_ROOT}/cargo-packages/"*.log.gz

if [ -z "${DRY_RUN}" ]; then
    echo "cargo registry: [registries.gucef] index = \"sparse+${FEED_URL}/\" (.cargo/config.toml)"
fi
if ${TESTS_FAILED}; then
    if ${PUBLISH_FAILED}; then
        echo "Cargo packages: tests failed; published anyway (CI_PUBLISH_FAILED_TESTS)"
    else
        echo "Cargo packages: tests failed; what depends on them was held back"
    fi
fi
[ -n "${FAILED}" ] && echo "Cargo packages: FAILED:${FAILED}"
if [ -n "${FAILED}" ] || ${TESTS_FAILED}; then
    exit 1
fi

# ---------------------------------------------------------------------------
# The registry of static files and the package set: only of a run in which everything was made and every test passed
# ---------------------------------------------------------------------------
if ${PUBLISH_FAILED}; then
    echo "Cargo packages: done"
    exit 0
fi
if [ -n "${KEEP_DIR}" ]; then
    mkdir -p "${KEEP_DIR}" || exit 1
    python3 -I "${TOOLS}" registry --crates "${CRATES}" --out "${KEEP_DIR}" --dl "${CI_CARGO_KEEP_URL:-file://$(cd "${KEEP_DIR}" && pwd)}" || exit 1
    echo "Registry of static files: ${KEEP_DIR}"
fi
if [ -z "${KEEP_DIR}" ] && { ${SCRATCH} || [ -n "${DRY_RUN}" ]; }; then
    echo "Cargo packages: done"
    exit 0
fi
SNAPSHOT="${CI_RUN_ID:-local}"
python3 -I "${TOOLS}" write-set --crates "${CRATES}" --packages "${WORK}/set.tsv" --snapshot "${SNAPSHOT}" --revision "${REVISION}" \
    --index "${FEED_URL}" --header-file "${WORK}/header" --out "${WORK}/set-cargo.xml" || exit 1
if [ -n "${KEEP_DIR}" ]; then
    mkdir -p "${KEEP_DIR}/sets/latest-cargo"
    cp "${WORK}/set-cargo.xml" "${KEEP_DIR}/sets/latest-cargo/set-cargo.xml"
    echo "Package set: ${KEEP_DIR}/sets/latest-cargo/set-cargo.xml"
fi
if [ -n "${SET_URL}" ] && [ -z "${DRY_RUN}" ] && ! ${SCRATCH}; then
    upload_set()
    {
        local code
        code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 120 -H @"${WORK}/header" -X PUT --upload-file "$1" "${SET_URL}/$2/set-cargo.xml")"
        if [ "${code}" = "409" ]; then
            curl -s -o /dev/null --max-time 60 -H @"${WORK}/header" -X DELETE "${SET_URL}/$2/set-cargo.xml"
            code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 120 -H @"${WORK}/header" -X PUT --upload-file "$1" "${SET_URL}/$2/set-cargo.xml")"
        fi
        [ "${code}" = "201" ] || [ "${code}" = "200" ] || { echo "Package set: upload of $2 failed (HTTP ${code})"; return 1; }
    }
    upload_set "${WORK}/set-cargo.xml" "${SNAPSHOT}" || exit 1
    echo "Package set: published ${SNAPSHOT}"
    if ! ${HAVE_LATEST_SET} || python3 -I "${SET_SCRIPT}" covers "${WORK}/set-cargo.xml" "${WORK}/latest.xml"; then
        upload_set "${WORK}/set-cargo.xml" "latest-cargo" || exit 1
        echo "Package set: it is the latest"
    else
        echo "Package set: the latest one is left as it is, this run did not cover all its packages"
    fi
fi
echo "Cargo packages: done"
