#!/bin/bash
# One fixed set of GUCEF module packages, published to a local feed of each type, and one consumer built against each feed.
# The packages are those of the target CROSS_TARGET (default GUCEF_exe_FileDiff: a small program, so the package set is
# gucefCORE, gucefMT, the common headers and the build files), made by the script of each feed type (ci_deb.sh, ci_conan.sh, ci_rpm.sh, ci_nuget.sh, ci_cargo.sh) in the mode that
# keeps them in a local dir, without tests and without upload. The consumer (projects/CI/packages/consumer) is a scratch copy
# of a target with one small module that uses gucefCORE. It is built with GUCEF_DEPENDENCIES=PACKAGES against the packages
# that gucef_packages.sh fetched from the feed, runs, and prints the GUCEF libraries it has loaded. The test asserts that
# every feed leads to the same libraries, and that they include gucefCORE and gucefMT.
# No root, no secret, nothing leaves this machine. Each feed makes the packages again (a full build of the target: minutes).
#
# usage: test_cross_provider.sh [debian|conan|rpm|nuget|cargo]...      (default: all of them)
# Environment:
#   CROSS_TARGET           the executable target whose modules are the package set (default GUCEF_exe_FileDiff)
#   PROJECTGENERATOR_DIR   as in test_all_providers.sh
#   CROSS_WORK             where the feeds, builds and consumers go (default: a temporary dir, removed at the end unless KEEP_WORK=1)
#   CONAN_VENV             as in test_all_providers.sh; also where patchelf comes from when it is not installed
#   PACKAGE_TESTS_STRICT=1 a feed that cannot be made (a missing tool) counts as a failure
# Needs, besides what the scripts of the feed types need: cmake, ninja, patchelf (installed with pip into the venv when
# missing), git with the history of the repository. Exit code 0: every feed that could be made led to the same libraries.
set -u

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CI_DIR="$(cd "${HERE}/.." && pwd)"
GUCEF_HOME="${GUCEF_HOME:-$(cd "${HERE}/../../.." && pwd)}"
export GUCEF_HOME
export PROJECTGENERATOR_DIR="${PROJECTGENERATOR_DIR:-${GUCEF_HOME}/common/bin/CBNINJA_ProjectGenerator}"
TARGET="${CROSS_TARGET:-GUCEF_exe_FileDiff}"
WORK="${CROSS_WORK:-$(mktemp -d)}"
mkdir -p "${WORK}"
SERVER_PIDS=()
cleanup()
{
    local pid
    for pid in "${SERVER_PIDS[@]}"; do kill "${pid}" 2>/dev/null; done
    if [ -n "${KEEP_WORK:-}" ]; then echo "kept: ${WORK}"; else rm -rf "${WORK}"; fi
}
trap cleanup EXIT

ALL="debian conan rpm nuget cargo"
SELECTED=" ${*:-${ALL}} "
SELECTED="${SELECTED// deb / debian }"
for provider in ${SELECTED}; do
    case " ${ALL} " in *" ${provider} "*) ;; *) echo "unknown provider '${provider}', known: ${ALL}"; exit 2 ;; esac
done

for tool in cmake ninja python3 curl git; do
    command -v "${tool}" >/dev/null || { echo "test_cross_provider: ${tool} is not installed, the test cannot run"; exit 2; }
done
source "${HERE}/ensure_conan.sh"
VENV="${CONAN_VENV:-${HOME}/.cache/gucef-ci/conan-venv}"
if ! command -v patchelf >/dev/null 2>&1; then
    # the patchelf wheel of pypi.org carries the program; conan comes with the same venv
    ensure_conan "${VENV}" > /dev/null 2>&1 || true
    [ -x "${VENV}/bin/python" ] && "${VENV}/bin/python" -m pip install -q patchelf > /dev/null 2>&1 || true
    [ -x "${VENV}/bin/patchelf" ] && export PATH="${VENV}/bin:${PATH}"
fi
command -v patchelf >/dev/null 2>&1 || { echo "test_cross_provider: patchelf is not installed and could not be installed"; exit 2; }

port_free()
{
    python3 -I -c 'import socket; s = socket.socket(); s.bind(("127.0.0.1", 0)); print(s.getsockname()[1])'
}

# the environment every script of a feed type gets: what a run of a published branch would have, with no server to upload to
common_env()
{
    local provider="$1"
    export CI_PACKAGE_OWNER=local CI_SERVER_URL=http://127.0.0.1:1 CI_PACKAGES="${TARGET}" CI_REF=refs/heads/master
    export CI_SHA="$(git -C "${GUCEF_HOME}" rev-parse HEAD)" CI_RUN_ID=1 CI_REPORT_DIR="${WORK}/report-${provider}"
    unset CI_PACKAGE_TOKEN CI_REPORT_TOKEN CI_REPORT_UPLOAD_URL CI_IMAGES CI_PUBLISH_FAILED_TESTS
}

# make_feed_<provider>: makes the packages in ${WORK}/feed-<provider> and sets FEED_ATTRIBUTES to the attributes of the
# Feed element that reads them. Returns 2 when the feed cannot be made on this machine
make_feed_debian()
{
    local keep="${WORK}/feed-debian" dist
    for tool in dpkg-deb dpkg-shlibdeps objcopy readelf; do command -v "${tool}" >/dev/null || { echo "${tool} is not installed"; return 2; }; done
    dist="$(. /etc/os-release 2>/dev/null && echo "${VERSION_CODENAME:-}")"
    dist="${dist:-stable}"
    mkdir -p "${keep}"
    ( common_env debian; cd "${GUCEF_HOME}" && CI_DEB_DRY_RUN=1 CI_DEB_SKIP_TESTS=1 CI_DEB_KEEP_DIR="${keep}" CI_DEB_DISTRIBUTION="${dist}" \
        CI_DEB_BUILD_ROOT="${WORK}/build-debian" bash projects/CI/scripts/ci_deb.sh ) > "${WORK}/make-debian.log" 2>&1 || return 1
    FEED_TYPE=debian
    FEED_ATTRIBUTES="Distribution=\"${dist}\" Url=\"${keep}\" SetUrl=\"file://${keep}/sets/{set}/set.xml\""
}

make_feed_rpm()
{
    local keep="${WORK}/feed-rpm"
    for tool in rpmbuild rpm rpm2cpio cpio objcopy readelf; do command -v "${tool}" >/dev/null || { echo "${tool} is not installed"; return 2; }; done
    mkdir -p "${keep}"
    ( common_env rpm; cd "${GUCEF_HOME}" && CI_RPM_DRY_RUN=1 CI_RPM_SKIP_TESTS=1 CI_RPM_KEEP_DIR="${keep}" CI_RPM_BUILD_ROOT="${WORK}/build-rpm" \
        bash projects/CI/scripts/ci_rpm.sh ) > "${WORK}/make-rpm.log" 2>&1 || return 1
    FEED_TYPE=rpm
    FEED_ATTRIBUTES="Url=\"${keep}\" SetUrl=\"file://${keep}/sets/{set}/set-rpm.xml\" Distribution=\"rpm\""
}

make_feed_nuget()
{
    local keep="${WORK}/feed-nuget" port
    command -v unzip >/dev/null || { echo "unzip is not installed"; return 2; }
    mkdir -p "${keep}"
    ( common_env nuget; cd "${GUCEF_HOME}" && CI_NUGET_DRY_RUN=1 CI_NUGET_SKIP_TESTS=1 CI_NUGET_KEEP_DIR="${keep}" CI_NUGET_BUILD_ROOT="${WORK}/build-nuget" \
        bash projects/CI/scripts/ci_nuget.sh ) > "${WORK}/make-nuget.log" 2>&1 || return 1
    # the packages are served the way a NuGet v3 feed serves them
    python3 -I "${CI_DIR}/nuget/nuget_fixture_server.py" --root "${keep}" --port-file "${WORK}/nuget.port" > "${WORK}/nuget-server.log" 2>&1 &
    SERVER_PIDS+=( $! )
    for _ in $(seq 1 100); do [ -s "${WORK}/nuget.port" ] && break; sleep 0.1; done
    port="$(cat "${WORK}/nuget.port" 2>/dev/null)"
    [ -n "${port}" ] || { echo "the NuGet server did not start"; return 1; }
    FEED_TYPE=nuget
    FEED_ATTRIBUTES="RuntimeId=\"linux-x64\" Url=\"http://127.0.0.1:${port}/v3/index.json\" SetUrl=\"file://${keep}/sets/{set}/set-nuget.xml\""
}

make_feed_cargo()
{
    local keep="${WORK}/feed-cargo"
    command -v tar >/dev/null || { echo "tar is not installed"; return 2; }
    mkdir -p "${keep}"
    ( common_env cargo; cd "${GUCEF_HOME}" && CI_CARGO_DRY_RUN=1 CI_CARGO_SKIP_TESTS=1 CI_CARGO_KEEP_DIR="${keep}" CI_CARGO_BUILD_ROOT="${WORK}/build-cargo" \
        bash projects/CI/scripts/ci_cargo.sh ) > "${WORK}/make-cargo.log" 2>&1 || return 1
    FEED_TYPE=cargo
    FEED_ATTRIBUTES="Url=\"${keep}\" SetUrl=\"file://${keep}/sets/{set}/set-cargo.xml\""
}

make_feed_conan()
{
    local keep="${WORK}/feed-conan" port password
    ensure_conan "${VENV}" || return 2
    mkdir -p "${keep}"
    port="$(port_free)"
    password="$(python3 -I -c 'import secrets; print(secrets.token_hex(12))')"
    ( timeout 10 conan_server -d "${WORK}/conan-server" > "${WORK}/conan-server-init.log" 2>&1 || true )
    [ -f "${WORK}/conan-server/server.conf" ] || return 1
    sed -i -e "s/^port: .*/port: ${port}/" -e "s/^host_name: .*/host_name: 127.0.0.1/" -e "s/^demo: demo\$/ci: ${password}/" \
        -e 's|^\[write_permissions\]$|[write_permissions]\n*/*@*/*: ci|' "${WORK}/conan-server/server.conf"
    conan_server -d "${WORK}/conan-server" > "${WORK}/conan-server.log" 2>&1 &
    SERVER_PIDS+=( $! )
    for _ in $(seq 1 100); do curl -s -o /dev/null "http://127.0.0.1:${port}/v2/ping" && break; sleep 0.1; done
    ( common_env conan; cd "${GUCEF_HOME}" && CI_SERVER_URL= CONAN_FEED_URL="http://127.0.0.1:${port}" CONAN_FEED_USER=ci CONAN_FEED_TOKEN="${password}" \
        CI_PACKAGE_TOKEN="${password}" CI_CONAN_HOME="${WORK}/conan-client" CI_CONAN_SKIP_TESTS=1 CI_CONAN_KEEP_DIR="${keep}" \
        CI_CONAN_BUILD_ROOT="${WORK}/build-conan" bash projects/CI/scripts/ci_conan.sh ) > "${WORK}/make-conan.log" 2>&1 || return 1
    FEED_TYPE=conan
    FEED_ATTRIBUTES="Url=\"http://127.0.0.1:${port}\" SetUrl=\"file://${keep}/sets/{set}/set-conan.xml\" Remote=\"cross-feed\""
}

# consume <provider>: fetches the packages, builds the consumer against them, runs it. Writes ${WORK}/libs-<provider>.txt
consume()
{
    local provider="$1" dir="${WORK}/consume-$1" packages build
    packages="${dir}/external"
    rm -rf "${dir}"
    mkdir -p "${packages}"
    cat > "${packages}/PackageFeeds.xml" <<XML
<PackageFeeds>
  <Feed Name="cross" Type="${FEED_TYPE}" SourceRootVariable="GUCEF_SOURCE_DIR" ${FEED_ATTRIBUTES}>
    <Require Module="gucefCORE" />
  </Feed>
</PackageFeeds>
XML
    PACKAGES_DIR="${packages}" bash "${CI_DIR}/scripts/gucef_packages.sh" update > "${dir}/update.log" 2>&1 || { tail -n 20 "${dir}/update.log"; return 1; }
    [ -f "${packages}/Packages.cmake" ] || { echo "no Packages.cmake after update"; return 1; }
    cp -a "${HERE}/consumer" "${dir}/source"
    build="${dir}/build"
    cmake -G Ninja -S "${dir}/source" -B "${build}" -DPACKAGES_CMAKE="${packages}/Packages.cmake" -DCMAKE_BUILD_TYPE=RelWithDebInfo \
        -DBUILD_SHARED_LIBS=ON -DCMAKE_POLICY_VERSION_MINIMUM=3.5 > "${dir}/configure.log" 2>&1 || { tail -n 30 "${dir}/configure.log"; return 1; }
    ninja -C "${build}" > "${dir}/build.log" 2>&1 || { tail -n 30 "${dir}/build.log"; return 1; }
    "${build}/bin/pkgconsumer" > "${WORK}/libs-${provider}.txt" 2> "${dir}/run.log" || { cat "${dir}/run.log"; return 1; }
    return 0
}

declare -A RESULT
failed=0
skipped=0
made=()
for provider in ${SELECTED}; do
    echo "::group::${provider}"
    FEED_TYPE=""
    FEED_ATTRIBUTES=""
    start="${SECONDS}"
    # not in a command substitution: the feed functions set variables and start servers of this shell
    "make_feed_${provider}" > "${WORK}/step-${provider}.out" 2>&1
    code=$?
    if [ "${code}" -eq 0 ]; then
        consume "${provider}" > "${WORK}/step-${provider}.out" 2>&1
        code=$?
    fi
    reason="$(tr '\n' ' ' < "${WORK}/step-${provider}.out")"
    cat "${WORK}/step-${provider}.out"
    echo "::endgroup::"
    seconds=$((SECONDS - start))
    case "${code}" in
        0) RESULT[${provider}]="consumer built and run ($(wc -l < "${WORK}/libs-${provider}.txt") GUCEF libraries loaded, ${seconds}s)"; made+=( "${provider}" ) ;;
        2) if [ -n "${PACKAGE_TESTS_STRICT:-}" ]; then RESULT[${provider}]="FAILED, could not run: ${reason}"; failed=$((failed+1))
           else RESULT[${provider}]="SKIPPED, could not run: ${reason}"; skipped=$((skipped+1)); fi ;;
        *) RESULT[${provider}]="FAILED (see ${WORK}/make-${provider}.log and consume-${provider}); KEEP_WORK=1 keeps it"; failed=$((failed+1)) ;;
    esac
done

echo
echo "Cross provider consumption of ${TARGET}:"
for provider in ${SELECTED}; do
    printf '  %-8s %s\n' "${provider}" "${RESULT[${provider}]}"
done

# the same libraries, whatever the feed
if [ "${#made[@]}" -gt 0 ]; then
    first="${made[0]}"
    grep -q '^loaded: libgucefCORE$' "${WORK}/libs-${first}.txt" && grep -q '^loaded: libgucefMT$' "${WORK}/libs-${first}.txt" \
        || { echo "FAILED: the consumer of ${first} has not loaded gucefCORE and gucefMT:"; cat "${WORK}/libs-${first}.txt"; failed=$((failed+1)); }
    for provider in "${made[@]:1}"; do
        if ! diff -u "${WORK}/libs-${first}.txt" "${WORK}/libs-${provider}.txt"; then
            echo "FAILED: the libraries loaded with ${provider} differ from those loaded with ${first}"
            failed=$((failed+1))
        fi
    done
    [ "${failed}" -eq 0 ] && echo "The same ${#made[@]} feed(s) gave the same libraries: $(tr '\n' ' ' < "${WORK}/libs-${first}.txt")"
fi
[ "${skipped}" -eq 0 ] || echo "${skipped} feed(s) skipped: not tested here"
[ "${failed}" -eq 0 ]
