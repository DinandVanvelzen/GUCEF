#!/bin/bash
# Runs the tests of every package provider plugin of ProjectGenerator (debian, conan, rpm, nuget, cargo, maven) against a package
# server that runs on this machine: each test makes packages, serves them (a static http server, or conan_server) and runs
# update, fetch and status through projects/CI/scripts/gucef_packages.sh. No package is published. No
# root, apart from installing with apt what is missing: cpio for the rpm test, and cmake and ninja-build where
# ProjectGenerator has to be built (Debian based CI images).
#
# usage: test_all_providers.sh [provider...]       (default: all of them)
# Environment:
#   PROJECTGENERATOR_DIR   a build dir with bin/ProjectGenerator and lib/ that has the six plugins
#                          (default: GUCEF_HOME/common/bin/CBNINJA_ProjectGenerator, built here when it is missing or lacks a plugin)
#   GUCEF_HOME             the repository root (default: found from this script)
#   PACKAGE_TESTS_NO_BUILD=1   never build ProjectGenerator
#   PACKAGE_TESTS_STRICT=1     a test that cannot run (a missing tool) counts as a failure
#   PACKAGE_TESTS_TIMEOUT      seconds a test may take (default 1200)
#   CONAN_VENV             where conan and conan_server are installed when they are not on the path
#                          (default ~/.cache/gucef-ci/conan-venv)
#   PACKAGE_TESTS_LOG_DIR  where the log of each test goes (default: a temporary dir, printed at the end)
#   CI_REPORT_UPLOAD_URL   with CI_REPORT_TOKEN: report.json, with the providers as its products, and the logs are uploaded as
#                          package ci-reports, version <CI_RUN_ID>-package-providers, like the reports of ci_cell.sh. Upload
#                          failures are warnings
# Tests that cannot run because a tool is missing report that and are skipped, unless PACKAGE_TESTS_STRICT=1:
#   debian  dpkg-deb, dpkg-scanpackages, dpkg, curl, python3
#   conan   conan and conan_server (installed in a venv with pip from pypi.org when missing), curl, python3
#   rpm     rpmbuild, rpm, rpm2cpio, cpio, gcc, readelf, objcopy, strip, curl, python3
#   nuget   unzip, curl, python3
#   cargo   tar, curl, python3
#   maven   unzip, curl, python3
# Exit code: 0 when every test that ran passed, 1 when one failed.
set -u

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CI_DIR="$(cd "${HERE}/.." && pwd)"
GUCEF_HOME="${GUCEF_HOME:-$(cd "${HERE}/../../.." && pwd)}"
export GUCEF_HOME
export PROJECTGENERATOR_DIR="${PROJECTGENERATOR_DIR:-${GUCEF_HOME}/common/bin/CBNINJA_ProjectGenerator}"
TIMEOUT="${PACKAGE_TESTS_TIMEOUT:-1200}"
LOG_DIR="${PACKAGE_TESTS_LOG_DIR:-$(mktemp -d)}"
mkdir -p "${LOG_DIR}"
source "${CI_DIR}/scripts/ci_names.sh"

# record <product> <ok|failed> <phase> <exit code> <seconds> <log>: a line of the report
RECORDS="${LOG_DIR}/records.tsv"
: > "${RECORDS}"
record()
{
    printf '%s\t%s\t%s\t%s\t%s\t%s\n' "$@" >> "${RECORDS}"
}

# Runs when the script ends, however it ends
upload_report()
{
    local code="$1" name rest
    { [ -n "${CI_REPORT_UPLOAD_URL:-}" ] && [ -n "${CI_REPORT_TOKEN:-}" ] && command -v python3 >/dev/null; } || return 0
    while IFS=$'\t' read -r name rest; do
        gzip -c "${rest##*$'\t'}" > "${LOG_DIR}/${name}.log.gz"
    done < "${RECORDS}"
    # the secret is not for the interpreter
    CI_REPORT_TOKEN="" python3 -I - "${RECORDS}" "${LOG_DIR}/report.json" "${code}" "${SECONDS}" <<'PY' || { echo "WARNING: no report was written"; return 0; }
import json, os, sys

records, target, code, seconds = sys.argv[1:5]
products = []
with open(records, encoding="utf-8") as f:
    for line in f:
        name, status, phase, rc, secs, log = line.rstrip("\n").split("\t")
        with open(log, encoding="utf-8", errors="replace") as l:
            tail = "".join(l.readlines()[-200:])
        products.append({"name": name, "status": status, "phase": phase, "exitCode": int(rc), "seconds": int(secs),
                         "logFile": name + ".log.gz", "logTail": tail})
env = os.environ
report = {"schema": 1, "cell": "package-providers", "platform": "linux64", "compiler": "gcc", "cppStandard": "", "buildType": "debug",
          "mode": "test", "runId": env.get("CI_RUN_ID", ""), "commit": env.get("GITHUB_SHA", ""), "ref": env.get("GITHUB_REF", ""),
          "workspace": env.get("GITHUB_WORKSPACE", ""), "status": "ok" if code == "0" else "failed", "started": "",
          "seconds": int(seconds), "products": products}
with open(target, "w", encoding="utf-8") as f:
    json.dump(report, f, indent=2)
    f.write("\n")
PY
    ci_upload_report "${CI_REPORT_UPLOAD_URL}" "${CI_REPORT_TOKEN}" "${CI_RUN_ID:-local}-package-providers" "${LOG_DIR}" \
        "${LOG_DIR}/report.json" "${LOG_DIR}"/*.log.gz
}
trap 'upload_report $?' EXIT

declare -A SCRIPT=(
    [debian]="${CI_DIR}/deb/test_deb_provider.sh"
    [conan]="${CI_DIR}/conan/test_conan_local_server.sh"
    [rpm]="${CI_DIR}/rpm/test_rpm_provider.sh"
    [nuget]="${CI_DIR}/nuget/test_nuget_provider.sh"
    [cargo]="${CI_DIR}/cargo/test_cargo_provider.sh"
    [maven]="${CI_DIR}/maven/test_maven_provider.sh"
)
ALL="debian conan rpm nuget cargo maven"
SELECTED="${*:-${ALL}}"
SELECTED=" ${SELECTED} "
SELECTED="${SELECTED// deb / debian }"
for provider in ${SELECTED}; do
    [ -n "${SCRIPT[${provider}]:-}" ] || { echo "unknown provider '${provider}', known: ${ALL}"; exit 2; }
done

# ---------------------------------------------------------------------------
# ProjectGenerator with the plugins of the providers
# ---------------------------------------------------------------------------
tool_ready()
{
    [ -x "${PROJECTGENERATOR_DIR}/bin/ProjectGenerator" ] || return 1
    for plugin in Debian Conan Rpm NuGet Cargo Maven; do
        ls "${PROJECTGENERATOR_DIR}"/lib/libProjectGen${plugin}Packages*.so >/dev/null 2>&1 || return 1
    done
}
# apt_install [package...]: installs what a test needs and the image lacks
apt_install()
{
    [ $# -gt 0 ] || return 0
    echo "Installing: $*"
    local SUDO=""
    [ "$(id -u)" -ne 0 ] && SUDO="sudo -n"
    ${SUDO} apt-get update -qq && ${SUDO} apt-get install -y -qq "$@" >/dev/null || { echo "Could not install $*"; exit 1; }
}
case "${SELECTED}" in
    *" rpm "*) if ! command -v cpio >/dev/null && command -v apt-get >/dev/null; then apt_install cpio; fi ;;
esac
if ! tool_ready; then
    if [ -n "${PACKAGE_TESTS_NO_BUILD:-}" ]; then
        echo "${PROJECTGENERATOR_DIR} has no ProjectGenerator with the six package plugins and PACKAGE_TESTS_NO_BUILD is set"
        exit 1
    fi
    need=""
    command -v cmake >/dev/null || need="${need} cmake"
    command -v ninja >/dev/null || need="${need} ninja-build"
    apt_install ${need}
    echo "Building ProjectGenerator in ${PROJECTGENERATOR_DIR}"
    cmake -G Ninja -S "${GUCEF_HOME}/projects/CMake/targets/GUCEF_exe_ProjectGenerator" -B "${PROJECTGENERATOR_DIR}" \
        -DCMAKE_BUILD_TYPE=debug -DBUILD_SHARED_LIBS=ON -DCMAKE_POLICY_VERSION_MINIMUM=3.5 > "${LOG_DIR}/build-configure.log" 2>&1 \
        && ninja -C "${PROJECTGENERATOR_DIR}" > "${LOG_DIR}/build.log" 2>&1 \
        || { echo "The build of ProjectGenerator failed, see ${LOG_DIR}/build-configure.log and build.log"
             tail -n 30 "${LOG_DIR}/build-configure.log" "${LOG_DIR}/build.log" 2>/dev/null
             cat "${LOG_DIR}/build.log" >> "${LOG_DIR}/build-configure.log" 2>/dev/null
             record ProjectGenerator failed build 1 "${SECONDS}" "${LOG_DIR}/build-configure.log"
             exit 1; }
    tool_ready || { echo "ProjectGenerator was built but lacks a package plugin"; exit 1; }
fi

# ---------------------------------------------------------------------------
# The tests
# ---------------------------------------------------------------------------
declare -A RESULT
failed=0
skipped=0
for provider in ${SELECTED}; do
    echo "::group::${provider}"
    log="${LOG_DIR}/${provider}.log"
    start="${SECONDS}"
    timeout "${TIMEOUT}" bash "${SCRIPT[${provider}]}" > "${log}" 2>&1
    code=$?
    cat "${log}"
    echo "::endgroup::"
    seconds=$((SECONDS - start))
    case "${code}" in
        0)   RESULT[${provider}]="passed (${seconds}s)" ;;
        2)   if [ -n "${PACKAGE_TESTS_STRICT:-}" ]; then
                 RESULT[${provider}]="FAILED, could not run: $(head -n 1 "${log}")"; failed=$((failed+1))
             else
                 RESULT[${provider}]="SKIPPED, could not run: $(head -n 1 "${log}")"; skipped=$((skipped+1))
             fi ;;
        124) RESULT[${provider}]="FAILED, no result in ${TIMEOUT}s"; failed=$((failed+1)) ;;
        *)   RESULT[${provider}]="FAILED (exit ${code}, ${seconds}s)"; failed=$((failed+1)) ;;
    esac
    case "${RESULT[${provider}]}" in
        FAILED*) record "${provider}" failed test "${code}" "${seconds}" "${log}" ;;
        *)       record "${provider}" ok test "${code}" "${seconds}" "${log}" ;;
    esac
done

echo
echo "Package provider tests, against package servers on this machine:"
for provider in ${SELECTED}; do
    printf '  %-8s %s\n' "${provider}" "${RESULT[${provider}]}"
done
echo "logs: ${LOG_DIR}"
[ "${skipped}" -eq 0 ] || echo "${skipped} test(s) skipped: a provider that was skipped was not tested here"
[ "${failed}" -eq 0 ]
