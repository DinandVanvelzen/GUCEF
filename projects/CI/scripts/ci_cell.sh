#!/bin/bash
# Builds one matrix cell: every product in CELL_PRODUCTS with the cell's C++ standard, build type and toolchain.
# Environment: CELL_ID CELL_PLATFORM CELL_COMPILER CELL_CPP_STANDARD CELL_BUILD_TYPE CELL_CMAKE_ARGS CELL_PRODUCTS
# Optional:
#   CELL_MODE            'build' (default): configure and build; 'test': also run the built test applications
#   CELL_REPORT_DIR      root of the reports (default ci-report): <root>/<cell>/report.json and <product>.log.gz
#   CELL_TEST_TIMEOUT    seconds per test application (default 300)
#                        In test mode a cell of platform android64 runs each test application on the Android device that adb
#                        reaches (projects/Android/run-test-on-device.sh; ANDROID_SERIAL names the device when there are
#                        several): the runner needs the SDK environment file of projects/Android/install-android-sdk.sh and
#                        a device
#   GUCEF_TEST_SELECT    the test cases that run (common/test/include/gucef_test_framework.h); default functional,short:
#                        the performance and long running cases do not run in the matrix
#   CELL_BUILD_JOBS      parallel build jobs (default: that of ninja, and with make the number of processors)
#   CELL_CCACHE          0: compile without ccache. Else ccache is the compiler launcher when it is on the PATH (not with
#                        the msvc compiler, nor when CELL_CMAKE_ARGS names a launcher): a source file compiled before with
#                        the same flags comes from the cache of the runner (CCACHE_DIR, CCACHE_MAXSIZE default 10G)
#   CELL_BUILD_ROOT      build directories <root>/<cell>/<product> (default common/bin)
#   CELL_CLEAN_BUILDS    1: removes the build directory of a product once it is done
#   CELL_PRODUCT_TARGETS space separated <product>=<target>,<target>...: of such a product only these CMake targets are
#                        built, each one that can be (the build keeps going past a failed target), and in test mode
#                        only the test applications among them run, also when another one failed to build. A listed
#                        test application that was not built counts as failed
#   CI_MATRIX_DIR        directory with products.json and test-skip.txt (default projects/CI/matrix)
#   CI_RUN_ID            id of the CI run, part of the report package version
#   CI_REPORT_UPLOAD_URL base URL of a Forgejo generic package registry, for example
#                        http://forgejo:3000/api/packages/<owner>/generic; with CI_REPORT_TOKEN (or a file named by
#                        CI_REPORT_TOKEN_FILE) the report and the logs are uploaded as package ci-reports,
#                        version <run id>-<cell id>. Upload failures are warnings.
# Each product is a generated CMake project (projects/CMake/targets/<product>); a failed product does not stop the others.
# Test applications are the executables named *TestApp in the bin directory of the product's build; the ones listed in
# test-skip.txt are not run. Each runs in its own directory, where it writes <App>_Results.xml.
# The cell exits non-zero when any product failed.

set -u
# CI_PROJECT_DIR: the root of the project that is built, when that is a subdir of the repository (GITHUB_WORKSPACE)
REPO_ROOT="${CI_PROJECT_DIR:-${GITHUB_WORKSPACE:-$(pwd)}}"
cd "${REPO_ROOT}" || exit 1
source "$(dirname "${BASH_SOURCE[0]}")/ci_names.sh"
MATRIX_DIR="${CI_MATRIX_DIR:-projects/CI/matrix}"
PRODUCTS_FILE="${MATRIX_DIR}/products.json"
TEST_SKIP_FILE="${MATRIX_DIR}/test-skip.txt"

: "${CELL_ID:=local}" "${CELL_PLATFORM:=}" "${CELL_COMPILER:=}" "${CELL_CPP_STANDARD:=}" "${CELL_BUILD_TYPE:=Release}"
: "${CELL_CMAKE_ARGS:=}" "${CELL_PRODUCTS:=}"
CELL_MODE="${CELL_MODE:-build}"
case "${CELL_MODE}" in
    build|test) ;;
    *) echo "Unknown CELL_MODE '${CELL_MODE}', expected build or test"; exit 1 ;;
esac
TEST_TIMEOUT="${CELL_TEST_TIMEOUT:-300}"
export GUCEF_TEST_SELECT="${GUCEF_TEST_SELECT:-functional,short}"
LOG_TAIL_LINES=200
TEST_LOG_TAIL_LINES=50

REPORT_ROOT="${CELL_REPORT_DIR:-ci-report}"
case "${REPORT_ROOT}" in /*) ;; *) REPORT_ROOT="${REPO_ROOT}/${REPORT_ROOT}" ;; esac
REPORT_DIR="${REPORT_ROOT}/${CELL_ID}"
WORK_DIR="${REPORT_DIR}/work"
rm -rf "${REPORT_DIR}"
mkdir -p "${WORK_DIR}" || { echo "Cannot create the report directory ${REPORT_DIR}"; exit 1; }
CELL_STARTED_UTC="$(date -u +%Y-%m-%dT%H:%M:%SZ)"
CELL_START=${SECONDS}

echo "Cell ${CELL_ID}: platform=${CELL_PLATFORM} compiler=${CELL_COMPILER} c++${CELL_CPP_STANDARD} ${CELL_BUILD_TYPE} mode=${CELL_MODE}"
echo "Products: ${CELL_PRODUCTS}"

# macOS has GNU timeout as gtimeout only (Homebrew coreutils)
if [ "$(uname -s)" = "Darwin" ] && ! command -v timeout >/dev/null && command -v gtimeout >/dev/null; then
    timeout() { gtimeout "$@"; }
fi

# Debian based build images: install what the image lacks
need=""
command -v cmake >/dev/null || need="${need} cmake"
command -v ninja >/dev/null || need="${need} ninja-build"
[ "${CELL_COMPILER}" = "clang" ] && ! command -v clang++ >/dev/null && need="${need} clang"
# a runner that gives the job a cache folder (CCACHE_DIR) is one with a build cache: use it
[ "${CELL_CCACHE:-1}" != "0" ] && [ -n "${CCACHE_DIR:-}" ] && ! command -v ccache >/dev/null && need="${need} ccache"
if [ "$(uname -s)" = "Darwin" ]; then
    # no package installation on a macOS runner: bootstrap-tools.sh fetches what is not there, without administrator rights
    BOOTSTRAP="$(dirname "${BASH_SOURCE[0]}")/../../../infra/k3s/cluster-node-installation-media/macos/bootstrap-tools.sh"
    if [ -f "${BOOTSTRAP}" ]; then
        MAC_TOOLS="compiler cmake"
        [ "${CELL_CCACHE:-1}" != "0" ] && MAC_TOOLS="${MAC_TOOLS} ccache"
        TOOLS_PATH="$(bash "${BOOTSTRAP}" --print-path ${MAC_TOOLS})" || exit 1
        PATH="${TOOLS_PATH:+${TOOLS_PATH}:}${PATH}"
    fi
    command -v cmake >/dev/null || { echo "cmake is missing on this macOS runner"; exit 1; }
    need=""
fi
if [ -n "${need}" ]; then
    echo "Installing:${need}"
    SUDO=""; [ "$(id -u)" -ne 0 ] && SUDO="sudo"
    ${SUDO} apt-get update -qq && ${SUDO} apt-get install -y -qq ${need} >/dev/null || { echo "Could not install${need}"; exit 1; }
fi
# the system headers and libraries that modules of a Linux cell build against, each looked up by a header of the package
if [ "${CELL_PLATFORM}" = "linux64" ] && command -v dpkg >/dev/null; then
    missing=""
    for entry in X11/Xlib.h=libx11-dev X11/Xlib-xcb.h=libx11-xcb-dev X11/extensions/Xrandr.h=libxrandr-dev \
                 xcb/randr.h=libxcb-randr0-dev wayland-client.h=libwayland-dev EGL/egl.h=libegl-dev GL/gl.h=libgl-dev \
                 GL/glu.h=libglu1-mesa-dev GLES3/gl3.h=libgles-dev openssl/ssl.h=libssl-dev; do
        [ -e "/usr/include/${entry%%=*}" ] || missing="${missing} ${entry#*=}"
    done
    if [ -n "${missing}" ]; then
        echo "Installing:${missing}"
        SUDO=""; [ "$(id -u)" -ne 0 ] && SUDO="sudo"
        ${SUDO} apt-get update -qq && ${SUDO} apt-get install -y -qq ${missing} >/dev/null \
            || echo "WARNING: could not install${missing}: what builds against them fails"
    fi
fi
HAVE_PYTHON=false; command -v python3 >/dev/null && HAVE_PYTHON=true
HAVE_TIMEOUT=false; { command -v timeout >/dev/null || [ "$(type -t timeout)" = "function" ]; } && HAVE_TIMEOUT=true
${HAVE_PYTHON} || echo "python3 is missing: the report holds exit codes only, no failed test case names"

# the binary packages of the platform (not in git): the build files refer to them
ci_fetch_packages "${REPO_ROOT}" "${CELL_PLATFORM}" || { echo "The packages of the platform could not be fetched"; exit 1; }

COMPILER_ARGS=""
case "${CELL_COMPILER}" in
    gcc)   COMPILER_ARGS="-DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++" ;;
    clang) COMPILER_ARGS="-DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++" ;;
esac
EXTRA_ARGS="$(eval echo "${CELL_CMAKE_ARGS}")"
# a toolchain file given relative to the repository is looked up from the build directory by CMake: name it absolutely
EXTRA_ARGS="$(echo "${EXTRA_ARGS}" | sed "s#-DCMAKE_TOOLCHAIN_FILE=\([^/ ][^ ]*\)#-DCMAKE_TOOLCHAIN_FILE=${REPO_ROOT}/\1#g")"
# The test applications of an Android cell run on a device: the ABI the cell is built for names the libraries to push
DEVICE_ABI=""
if [ "${CELL_PLATFORM}" = "android64" ] && [ "${CELL_MODE}" = "test" ]; then
    DEVICE_ABI="$(echo "${EXTRA_ARGS}" | sed -n 's/.*-DANDROID_ABI=\([^ ]*\).*/\1/p')"
    DEVICE_ABI="${DEVICE_ABI:-arm64-v8a}"
fi
CCACHE_ARGS=""
if [ "${CELL_CCACHE:-1}" != "0" ] && [ "${CELL_COMPILER}" != "msvc" ] && command -v ccache >/dev/null \
        && [[ "${EXTRA_ARGS}" != *COMPILER_LAUNCHER* ]]; then
    CCACHE_ARGS="-DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache"
    # the checkout of a job is in a directory of its own: paths under it are made relative, so the next job hits the cache
    export CCACHE_BASEDIR="${CCACHE_BASEDIR:-${REPO_ROOT}}" CCACHE_NOHASHDIR="${CCACHE_NOHASHDIR:-true}"
    export CCACHE_MAXSIZE="${CCACHE_MAXSIZE:-10G}"
    # gucefCORE_CDateTime.h has __DATE__ and __TIME__ in default arguments, so nearly every source file has them: without
    # this ccache never finds such a file again. An object from the cache has the date and time of when it was compiled
    export CCACHE_SLOPPINESS="${CCACHE_SLOPPINESS:-time_macros}"
    ccache --zero-stats >/dev/null 2>&1
fi
GENERATOR=""; command -v ninja >/dev/null && GENERATOR="-G Ninja"
# without a number make starts every job at once and runs into the process limit of the user, ninja picks one itself
PARALLEL="--parallel"
if [ -n "${CELL_BUILD_JOBS:-}" ]; then
    PARALLEL="--parallel ${CELL_BUILD_JOBS}"
elif [ -z "${GENERATOR}" ]; then
    PARALLEL="--parallel $(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 4)"
fi
# the build goes on past a failed target: one run reports the errors of all of them
KEEP_GOING=( -- -k ); [ -n "${GENERATOR}" ] && KEEP_GOING=( -- -k 0 )
[ -z "${GENERATOR}" ] && [ "${CELL_COMPILER}" = "msvc" ] && KEEP_GOING=( -- )   # msbuild does so by itself
BUILD_ROOT="${CELL_BUILD_ROOT:-common/bin}"
case "${BUILD_ROOT}" in /*) ;; *) BUILD_ROOT="${REPO_ROOT}/${BUILD_ROOT}" ;; esac

# Test applications that are never run, one name per line, '#' starts a comment
SKIP_APPS=" "
if [ -f "${TEST_SKIP_FILE}" ]; then
    while read -r line; do
        line="${line%%#*}"; line="$(echo "${line}" | tr -d '[:space:]')"
        [ -n "${line}" ] && SKIP_APPS="${SKIP_APPS}${line} "
    done < <(sed 's/\r//' "${TEST_SKIP_FILE}")
fi

# Runs a command, shows its output and appends it to the log file given first; returns the command's exit code
run_logged()
{
    local log="$1"; shift
    "$@" 2>&1 | tee -a "${log}"
    return "${PIPESTATUS[0]}"
}

# targets_of <product>: the CMake targets CELL_PRODUCT_TARGETS lists for the product, space separated; empty: all
targets_of()
{
    local entry
    for entry in ${CELL_PRODUCT_TARGETS:-}; do
        if [ "${entry%%=*}" = "$1" ]; then
            echo "${entry#*=}" | tr ',' ' '
            return
        fi
    done
}

# explain_crash <exit code> <application> <directory> <build directory>: the end of the log files of a test application
# that a fault or the timeout ended goes to the end of its output: it names the test case. The application runs once more
# under gdb and the stacks of its threads follow, that of the fault last with its registers and instructions; one that
# timed out is interrupted for them after the timeout.
explain_crash()
{
    local hung=false gdb_pid waited
    case "$1" in 124|137) hung=true ;; 132|134|135|136|139) ;; *) return 0 ;; esac
    ( cd "$3" && for entry in *Log.txt; do
          [ -f "${entry}" ] && echo "=== the end of ${entry}" && tail -n 25 "${entry}" | cut -c1-300
      done ) >> "$3/output.log"
    if ! command -v gdb >/dev/null && command -v dpkg >/dev/null; then
        local sudo=""; [ "$(id -u)" -ne 0 ] && sudo="sudo"
        { ${sudo} apt-get update -qq && ${sudo} apt-get install -y -qq gdb; } >/dev/null 2>&1
    fi
    command -v gdb >/dev/null || return 0
    mkdir -p "$3/crash"
    if ${hung}; then
        echo "=== the stacks under gdb after ${TEST_TIMEOUT} s" >> "$3/output.log"
        ( cd "$3/crash" && export GUCEF_CONSOLE_LOGGER=none LD_LIBRARY_PATH="$4/lib:$4/bin${LD_LIBRARY_PATH:+:${LD_LIBRARY_PATH}}"
          gdb -batch -nx -ex "set pagination off" -ex "handle SIGPIPE nostop noprint" -ex run -ex "thread apply all bt 25" -ex kill "$2" > stacks.txt 2>&1 < /dev/null &
          gdb_pid=$!
          waited=0
          while [ ${waited} -lt "${TEST_TIMEOUT}" ] && kill -0 ${gdb_pid} 2>/dev/null; do sleep 1; waited=$((waited + 1)); done
          pkill -INT -P ${gdb_pid} 2>/dev/null       # stops the application, gdb goes on with the stacks
          waited=0
          while [ ${waited} -lt 60 ] && kill -0 ${gdb_pid} 2>/dev/null; do sleep 1; waited=$((waited + 1)); done
          pkill -KILL -P ${gdb_pid} 2>/dev/null; kill -KILL ${gdb_pid} 2>/dev/null
          awk '/received signal/{found=1} found' stacks.txt | cut -c1-300 | tail -n 400 ) >> "$3/output.log" 2>/dev/null
        rm -rf "$3/crash"
        return 0
    fi
    echo "=== the crash again under gdb" >> "$3/output.log"
    ( cd "$3/crash" && GUCEF_CONSOLE_LOGGER=none LD_LIBRARY_PATH="$4/lib:$4/bin${LD_LIBRARY_PATH:+:${LD_LIBRARY_PATH}}" \
          timeout --kill-after=10 "${TEST_TIMEOUT}" gdb -batch -nx -ex "set pagination off" -ex "handle SIGPIPE nostop noprint" \
          -ex run -ex "info sharedlibrary" -ex "thread apply all bt 12" -ex "bt 40" -ex "info registers" -ex "x/24i \$pc-48" "$2" ) < /dev/null 2>&1 \
        | grep -v "^\[New Thread\|^\[Thread .* exited" | awk '/received signal/{found=1} found' | cut -c1-300 | tail -n 400 >> "$3/output.log"
    rm -rf "$3/crash"
    return 0
}

# Runs the test applications of one product build, or when a list of targets is given only the test applications in
# it. Writes one line per application to <work>/<product>.tests: name, status, exit code, seconds, directory with its
# results (tab separated). Returns non-zero when any failed.
run_tests()
{
    local product="$1" build_abs="$2" log="$3" listed="${4:-}"
    local records="${WORK_DIR}/${product}.tests"
    local any_failed=0 exe app name dir start rc status ran=" " wanted
    : > "${records}"
    if [ ! -d "${build_abs}/bin" ] && [ -z "${listed}" ]; then
        echo "No bin directory in ${build_abs}: no test applications" | tee -a "${log}"
        return 0
    fi
    for exe in "${build_abs}"/bin/*TestApp "${build_abs}"/bin/*TestApp_d; do
        [ -f "${exe}" ] && [ -x "${exe}" ] || continue
        app="$(basename "${exe}")"
        name="${app%_d}"
        if [ -n "${listed}" ] && [[ " ${listed} " != *" ${name} "* ]]; then
            continue
        fi
        ran="${ran}${name} "
        if [[ "${SKIP_APPS}" == *" ${name} "* ]]; then
            echo "=== test ${app}: skipped (test-skip.txt)" | tee -a "${log}"
            printf '%s\t%s\t%s\t%s\t%s\n' "${app}" "skipped" "0" "0" "" >> "${records}"
            continue
        fi
        dir="${WORK_DIR}/${product}.tests.d/${app}"
        mkdir -p "${dir}"
        echo "=== test ${app}" | tee -a "${log}"
        start=${SECONDS}
        if [ -n "${DEVICE_ABI}" ]; then
            # cross compiled for Android: the application runs on the device that adb reaches (ANDROID_SERIAL names one)
            if ${HAVE_TIMEOUT}; then
                ( cd "${dir}" && GUCEF_ANDROID_BUILD_DIR="${build_abs}" timeout --kill-after=10 "${TEST_TIMEOUT}" \
                      bash "${REPO_ROOT}/projects/Android/run-test-on-device.sh" "${name}" "${DEVICE_ABI}" ) > "${dir}/output.log" 2>&1 < /dev/null
            else
                ( cd "${dir}" && GUCEF_ANDROID_BUILD_DIR="${build_abs}" \
                      bash "${REPO_ROOT}/projects/Android/run-test-on-device.sh" "${name}" "${DEVICE_ABI}" ) > "${dir}/output.log" 2>&1 < /dev/null
            fi
        elif ${HAVE_TIMEOUT}; then
            ( cd "${dir}" && GUCEF_CONSOLE_LOGGER=none LD_LIBRARY_PATH="${build_abs}/lib:${build_abs}/bin${LD_LIBRARY_PATH:+:${LD_LIBRARY_PATH}}" \
                  timeout --kill-after=10 "${TEST_TIMEOUT}" "${exe}" ) > "${dir}/output.log" 2>&1 < /dev/null
        else
            ( cd "${dir}" && GUCEF_CONSOLE_LOGGER=none LD_LIBRARY_PATH="${build_abs}/lib:${build_abs}/bin${LD_LIBRARY_PATH:+:${LD_LIBRARY_PATH}}" \
                  "${exe}" ) > "${dir}/output.log" 2>&1 < /dev/null
        fi
        rc=$?
        [ -z "${DEVICE_ABI}" ] && explain_crash ${rc} "${exe}" "${dir}" "${build_abs}"
        cat "${dir}/output.log" >> "${log}"
        tail -n 20 "${dir}/output.log"
        status="ok"
        [ ${rc} -ne 0 ] && status="failed"
        [ ${rc} -eq 124 ] || [ ${rc} -eq 137 ] && status="timeout"
        [ "${status}" = "ok" ] || any_failed=1
        echo "=== test ${app}: ${status} (exit code ${rc}, $((SECONDS - start)) s)" | tee -a "${log}"
        printf '%s\t%s\t%s\t%s\t%s\n' "${app}" "${status}" "${rc}" "$((SECONDS - start))" "${dir}" >> "${records}"
    done
    for wanted in ${listed}; do
        case "${wanted}" in *TestApp) ;; *) continue ;; esac
        [[ "${ran}" == *" ${wanted} "* ]] || [[ "${SKIP_APPS}" == *" ${wanted} "* ]] && continue
        echo "=== test ${wanted}: failed (not built)" | tee -a "${log}"
        printf '%s\t%s\t%s\t%s\t%s\n' "${wanted}" "failed" "127" "0" "" >> "${records}"
        any_failed=1
    done
    return ${any_failed}
}

ok=0; failed=""
for product in ${CELL_PRODUCTS}; do
    start=${SECONDS}
    log="${WORK_DIR}/${product}.log"
    : > "${log}"
    project="projects/CMake/targets/${product}"
    if [ -f "${PRODUCTS_FILE}" ] && ${HAVE_PYTHON}; then
        project="$(python3 -c "import json,sys; p=[x for x in json.load(open(sys.argv[1]))['products'] if x['name']==sys.argv[2]]; print(p[0]['project'] if p else '')" "${PRODUCTS_FILE}" "${product}")"
        [ -n "${project}" ] || project="projects/CMake/targets/${product}"
    fi
    build_dir="${BUILD_ROOT}/${CELL_ID}/${product}"
    phase="configure"
    echo "::group::${product}"
    if [ ! -f "${project}/CMakeLists.txt" ]; then
        echo "No generated CMake project at ${project} for product ${product}" | tee -a "${log}"
        rc=2
    else
        run_logged "${log}" cmake -S "${project}" -B "${build_dir}" ${GENERATOR} -DCMAKE_BUILD_TYPE="${CELL_BUILD_TYPE}" \
                   ${CELL_CPP_STANDARD:+-DCMAKE_CXX_STANDARD="${CELL_CPP_STANDARD}"} ${COMPILER_ARGS} ${CCACHE_ARGS} ${EXTRA_ARGS}
        rc=$?
        build_targets="$(targets_of "${product}")"
        if [ ${rc} -eq 0 ]; then
            phase="build"
            if [ -n "${build_targets}" ]; then
                run_logged "${log}" cmake --build "${build_dir}" ${PARALLEL} --target ${build_targets} "${KEEP_GOING[@]}"
            else
                run_logged "${log}" cmake --build "${build_dir}" ${PARALLEL} "${KEEP_GOING[@]}"
            fi
            rc=$?
        fi
        if [ "${CELL_MODE}" = "test" ] && { [ ${rc} -eq 0 ] || { [ "${phase}" = "build" ] && [ -n "${build_targets}" ]; }; }; then
            [ ${rc} -eq 0 ] && phase="test"
            run_tests "${product}" "${build_dir}" "${log}" "${build_targets}"
            test_rc=$?
            [ ${rc} -eq 0 ] && rc=${test_rc}
        fi
    fi
    echo "::endgroup::"
    [ "${CELL_CLEAN_BUILDS:-}" = "1" ] && rm -rf "${build_dir}"
    if [ ${rc} -eq 0 ]; then
        status="ok"; ok=$((ok + 1))
    else
        status="failed"; failed="${failed} ${product}"
        echo "${product}: FAILED in ${phase} (exit code ${rc})"
    fi
    gzip -c "${log}" > "${REPORT_DIR}/${product}.log.gz"
    tail -n "${LOG_TAIL_LINES}" "${log}" > "${WORK_DIR}/${product}.tail"
    printf '%s\t%s\t%s\t%s\t%s\t%s\n' "${product}" "${status}" "${phase}" "${rc}" "$((SECONDS - start))" "${product}.log.gz" \
        >> "${WORK_DIR}/products.tsv"
done
touch "${WORK_DIR}/products.tsv"

# ---------------------------------------------------------------------------
# report.json
# ---------------------------------------------------------------------------
CELL_STATUS="ok"; [ -n "${failed}" ] && CELL_STATUS="failed"
export CELL_ID CELL_PLATFORM CELL_COMPILER CELL_CPP_STANDARD CELL_BUILD_TYPE CELL_MODE CELL_STATUS CELL_STARTED_UTC
export CELL_SECONDS=$((SECONDS - CELL_START)) REPORT_DIR WORK_DIR LOG_TAIL_LINES TEST_LOG_TAIL_LINES REPO_ROOT

json_escape()
{
    # stdin to one JSON string body: escapes, control characters dropped, lines joined with \n
    LC_ALL=C sed -e 's/\\/\\\\/g' -e 's/"/\\"/g' -e 's/\t/\\t/g' -e 's/\r//g' | LC_ALL=C tr -d '\000-\010\013\014\016-\037\177-\377' \
        | awk 'NR > 1 { printf "\\n" } { printf "%s", $0 }'
}

write_report_without_python()
{
    local first=1 name status phase rc secs logfile
    {
        printf '{\n  "schema": 1,\n  "cell": "%s",\n  "platform": "%s",\n  "compiler": "%s",\n  "cppStandard": "%s",\n' \
            "${CELL_ID}" "${CELL_PLATFORM}" "${CELL_COMPILER}" "${CELL_CPP_STANDARD}"
        printf '  "buildType": "%s",\n  "mode": "%s",\n  "runId": "%s",\n  "commit": "%s",\n  "ref": "%s",\n' \
            "${CELL_BUILD_TYPE}" "${CELL_MODE}" "${CI_RUN_ID:-}" "${GITHUB_SHA:-}" "${GITHUB_REF:-}"
        printf '  "workspace": "%s",\n' "${REPO_ROOT}"
        printf '  "status": "%s",\n  "started": "%s",\n  "seconds": %s,\n  "products": [' \
            "${CELL_STATUS}" "${CELL_STARTED_UTC}" "${CELL_SECONDS}"
        while IFS=$'\t' read -r name status phase rc secs logfile; do
            [ ${first} -eq 1 ] || printf ','
            first=0
            printf '\n    { "name": "%s", "status": "%s", "phase": "%s", "exitCode": %s, "seconds": %s, "logFile": "%s", "logTail": "%s"' \
                "${name}" "${status}" "${phase}" "${rc}" "${secs}" "${logfile}" "$(json_escape < "${WORK_DIR}/${name}.tail")"
            if [ -f "${WORK_DIR}/${name}.tests" ]; then
                printf ', "tests": ['
                local tfirst=1 app tstatus trc tsecs tdir
                while IFS=$'\t' read -r app tstatus trc tsecs tdir; do
                    [ ${tfirst} -eq 1 ] || printf ', '
                    tfirst=0
                    printf '{ "name": "%s", "status": "%s", "exitCode": %s, "seconds": %s, "failedCases": [] }' \
                        "${app}" "${tstatus}" "${trc}" "${tsecs}"
                done < "${WORK_DIR}/${name}.tests"
                printf ']'
            fi
            printf ' }'
        done < "${WORK_DIR}/products.tsv"
        printf '\n  ]\n}\n'
    } > "${REPORT_DIR}/report.json"
}

write_report_with_python()
{
    python3 - <<'PY'
import json, os, xml.etree.ElementTree as ET

env = os.environ
work = env["WORK_DIR"]

def tail(path, lines):
    try:
        with open(path, encoding="utf-8", errors="replace") as f:
            return "".join(f.readlines()[-lines:])
    except OSError:
        return ""

def parse_results(directory):
    """Counts and failed cases of the GUCEF test framework results (JUnit style) in one test directory."""
    result = {"tests": None, "failures": None, "skipped": None, "failedCases": []}
    files = sorted(f for f in os.listdir(directory) if f.endswith("_Results.xml")) if directory and os.path.isdir(directory) else []
    for name in files:
        try:
            root = ET.parse(os.path.join(directory, name)).getroot()
        except (ET.ParseError, OSError):
            continue
        for key in ("tests", "failures", "skipped"):
            try:
                result[key] = (result[key] or 0) + int(root.get(key, "0"))
            except ValueError:
                pass
        for case in root.iter("testcase"):
            failures = case.findall("failure")
            if failures:
                first = failures[0]
                result["failedCases"].append({
                    "suite": case.get("classname", ""),
                    "name": case.get("name", ""),
                    "message": ((first.get("message") or "") + " " + (first.text or "")).strip()[:500],
                })
    result["resultsFile"] = files[0] if files else ""
    return result

products = []
with open(os.path.join(work, "products.tsv"), encoding="utf-8") as f:
    for line in f:
        parts = line.rstrip("\n").split("\t")
        if len(parts) < 6:
            continue
        name, status, phase, rc, secs, logfile = parts[:6]
        entry = {"name": name, "status": status, "phase": phase, "exitCode": int(rc), "seconds": int(secs),
                 "logFile": logfile, "logTail": tail(os.path.join(work, name + ".tail"), int(env["LOG_TAIL_LINES"]))}
        tests_file = os.path.join(work, name + ".tests")
        if os.path.isfile(tests_file):
            tests = []
            with open(tests_file, encoding="utf-8") as tf:
                for tline in tf:
                    t = tline.rstrip("\n").split("\t")
                    if len(t) < 5:
                        continue
                    app, tstatus, trc, tsecs, tdir = t[:5]
                    test = {"name": app, "status": tstatus, "exitCode": int(trc), "seconds": int(tsecs)}
                    if tstatus != "skipped":
                        test.update(parse_results(tdir))
                        # A run that exits 0 but records failed cases still failed
                        if test["status"] == "ok" and test["failedCases"]:
                            test["status"] = "failed"
                        if test["status"] != "ok":
                            test["logTail"] = tail(os.path.join(tdir, "output.log"), int(env["TEST_LOG_TAIL_LINES"]))
                    else:
                        test["failedCases"] = []
                    tests.append(test)
            entry["tests"] = tests
        products.append(entry)

report = {
    "schema": 1,
    "cell": env.get("CELL_ID", ""),
    "platform": env.get("CELL_PLATFORM", ""),
    "compiler": env.get("CELL_COMPILER", ""),
    "cppStandard": env.get("CELL_CPP_STANDARD", ""),
    "buildType": env.get("CELL_BUILD_TYPE", ""),
    "mode": env.get("CELL_MODE", ""),
    "runId": env.get("CI_RUN_ID", ""),
    "commit": env.get("GITHUB_SHA", ""),
    "ref": env.get("GITHUB_REF", ""),
    "workspace": env.get("REPO_ROOT", ""),
    "status": env.get("CELL_STATUS", ""),
    "started": env.get("CELL_STARTED_UTC", ""),
    "seconds": int(env.get("CELL_SECONDS", "0")),
    "products": products,
}
with open(os.path.join(env["REPORT_DIR"], "report.json"), "w", encoding="utf-8") as f:
    json.dump(report, f, indent=2)
    f.write("\n")
PY
}

if ${HAVE_PYTHON}; then
    write_report_with_python || { echo "WARNING: writing report.json with python3 failed, writing the plain report"; write_report_without_python; }
else
    write_report_without_python
fi
echo "Report: ${REPORT_DIR}/report.json"

# The report and the logs, as package ci-reports, version <run id>-<cell id>. A failed upload is no failed cell.
upload_token="${CI_REPORT_TOKEN:-}"
if [ -z "${upload_token}" ] && [ -n "${CI_REPORT_TOKEN_FILE:-}" ] && [ -r "${CI_REPORT_TOKEN_FILE}" ]; then
    upload_token="$(tr -d '\r\n' < "${CI_REPORT_TOKEN_FILE}")"
fi
ci_upload_report "${CI_REPORT_UPLOAD_URL:-}" "${upload_token}" "${CI_RUN_ID:-local}-${CELL_ID}" "${WORK_DIR}" \
    "${REPORT_DIR}/report.json" "${REPORT_DIR}"/*.log.gz

[ -n "${CCACHE_ARGS}" ] && ccache --show-stats
echo "Cell ${CELL_ID}: ${ok} built"
if [ -n "${failed}" ]; then
    echo "Cell ${CELL_ID}: FAILED:${failed}"
    exit 1
fi
exit 0
