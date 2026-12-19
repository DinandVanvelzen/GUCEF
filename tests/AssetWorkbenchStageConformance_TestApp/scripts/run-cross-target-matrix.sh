#!/usr/bin/env bash
#
# Runs the conformance test application over the render system pairs and display setups of the cross target suite, and checks that
# the conformance results of a cook target do not depend on whether the other line is loaded.
#
#   run-cross-target-matrix.sh <build-dir> [options]
#
#   <build-dir>            a build directory of AssetWorkbenchStageConformance_TestApp, with bin/ and lib/ built (plain ninja)
#   --modes <list>         comma separated: xvfb, headless (default: xvfb,headless)
#   --pairs <list>         comma separated "<Ogre 1.x renderer>+<OgreNext renderer>" such as "OpenGL+Vulkan", renderers OpenGL or
#                          Vulkan (default: OpenGL+OpenGL,Vulkan+OpenGL,Vulkan+Vulkan under xvfb; OpenGL+OpenGL headless)
#   --display <:n>         the X server of the xvfb mode; without it a private Xvfb is started and stopped again
#   --results <dir>        where the results of every run are kept (default: a new folder below $TMPDIR)
#   --no-independence      skip the check that the conformance results of a line do not depend on the other line being loaded
#   --only-independence    run only that check
#
# Ogre 1.x makes its headless surface with OpenGL only, so the headless runs ask for Ogre 1.x with OpenGL whatever the pair says.
# Exit status 0 when every run has 0 failures and a results file, and the independence check finds no difference.

set -u

usage()
{
    sed -n '2,19p' "$0" | sed 's/^# \{0,1\}//'
    exit 2
}

BUILD=""
MODES="xvfb,headless"
PAIRS=""
DISPLAY_ARG=""
RESULTS=""
INDEPENDENCE=1
MATRIX=1

while [ $# -gt 0 ]; do
    case "$1" in
        --modes) MODES="$2"; shift 2 ;;
        --pairs) PAIRS="$2"; shift 2 ;;
        --display) DISPLAY_ARG="$2"; shift 2 ;;
        --results) RESULTS="$2"; shift 2 ;;
        --no-independence) INDEPENDENCE=0; shift ;;
        --only-independence) MATRIX=0; shift ;;
        -h|--help) usage ;;
        -*) echo "unknown option $1" >&2; usage ;;
        *) BUILD="$1"; shift ;;
    esac
done
[ -n "$BUILD" ] || usage

APP="$BUILD/bin/AssetWorkbenchStageConformance_TestApp"
[ -x "$APP" ] || APP="$BUILD/bin/AssetWorkbenchStageConformance_TestApp_d"
if [ ! -x "$APP" ]; then
    echo "no test application in $BUILD/bin" >&2
    exit 2
fi
[ -n "$RESULTS" ] || RESULTS="$(mktemp -d "${TMPDIR:-/tmp}/ogn-cross-target.XXXXXX")"
mkdir -p "$RESULTS"
BASE_BOOTSTRAP="$BUILD/bin/AssetWorkbenchStageConformance_TestApp_bootstrap.ini"

XVFB_PID=""
cleanup()
{
    if [ -n "$XVFB_PID" ]; then
        kill "$XVFB_PID" 2>/dev/null
        wait "$XVFB_PID" 2>/dev/null
    fi
}
trap cleanup EXIT

# the X server of the xvfb mode: the one that was given, or a private one on a free display number
XDISPLAY="$DISPLAY_ARG"
start_xvfb()
{
    if [ -n "$XDISPLAY" ] || [ -n "$XVFB_PID" ]; then
        return 0
    fi
    local number=107
    while [ -e "/tmp/.X11-unix/X$number" ]; do number=$((number + 1)); done
    Xvfb ":$number" -screen 0 1920x1080x24 >/dev/null 2>&1 &
    XVFB_PID=$!
    XDISPLAY=":$number"
    local waited=0
    while [ ! -e "/tmp/.X11-unix/X$number" ] && [ $waited -lt 50 ]; do sleep 0.2; waited=$((waited + 1)); done
    [ -e "/tmp/.X11-unix/X$number" ]
}

FAILED=0

# one run of the application: run <name> <mode> <ogre renderer> <ogrenext renderer> <bootstrap file or empty> [more environment]
run_one()
{
    local name="$1" mode="$2" ogre="$3" next="$4" bootstrap="$5"
    shift 5
    local log="$RESULTS/$name.log"
    local envs=(env -u WAYLAND_DISPLAY -u EGL_PLATFORM -u XDG_SESSION_TYPE -u DISPLAY GUCEF_CONSOLE_LOGGER=none
                "GUCEF_TEST_OGRE_RENDERER=$ogre" "GUCEF_TEST_OGRENEXT_RENDERER=$next" "LD_LIBRARY_PATH=$BUILD/lib" "$@")
    if [ -n "$bootstrap" ]; then
        envs+=("GUCEF_TEST_BOOTSTRAP_FILE=$bootstrap")
    fi
    if [ "$mode" = "xvfb" ]; then
        envs+=("DISPLAY=$XDISPLAY" GUCEF_TEST_X11_WINDOWS=1)
    fi
    rm -f "$BUILD/bin/AssetWorkbenchStageConformance_TestApp_Results.xml"
    ( cd "$BUILD/bin" && timeout 1700 "${envs[@]}" "$APP" >"$log" 2>&1 )
    local code=$?
    local xml="$BUILD/bin/AssetWorkbenchStageConformance_TestApp_Results.xml"
    if [ ! -f "$xml" ]; then
        echo "FAIL  $name: no results file (exit code $code), see $log"
        FAILED=$((FAILED + 1))
        return 1
    fi
    cp "$xml" "$RESULTS/$name.xml"
    local summary
    summary="$(grep -m1 '<testsuites ' "$xml" | sed 's/.*tests="\([0-9]*\)" failures="\([0-9]*\)" skipped="\([0-9]*\)" errors="\([0-9]*\)".*/\1 \2 \3 \4/')"
    set -- $summary
    if [ "${2:-1}" != "0" ] || [ "${4:-1}" != "0" ] || [ "$code" != "0" ]; then
        echo "FAIL  $name: $1 cases, $2 failures, $3 skipped, $4 errors, exit code $code"
        FAILED=$((FAILED + 1))
        return 1
    fi
    echo "pass  $name: $1 cases, $2 failures, $3 skipped"
    return 0
}

# the status of every case of one suite: "suite|case|pass, skipped or failed"
statuses()
{
    awk -v suite="$2" '
        /<testcase / {
            if ( key != "" ) print key "|" status
            key = ""
            if ( index( $0, "classname=\"" suite "\"" ) > 0 ) {
                key = $0
                sub( /^ *<testcase name="/, "", key )
                sub( /" classname=.*$/, "", key )
                key = suite "|" key
                status = "pass"
            }
            next
        }
        key != "" && /<skipped/ { status = "skipped" }
        key != "" && /<(failure|error)/ { status = "failed" }
        END { if ( key != "" ) print key "|" status }
    ' "$1" | sort
}

if [ $MATRIX -eq 1 ]; then
    for mode in $(echo "$MODES" | tr ',' ' '); do
        if [ "$mode" = "xvfb" ]; then
            start_xvfb || { echo "FAIL  no X server for the xvfb runs"; FAILED=$((FAILED + 1)); continue; }
            pairs="${PAIRS:-OpenGL+OpenGL,Vulkan+OpenGL,Vulkan+Vulkan}"
        else
            pairs="${PAIRS:-OpenGL+OpenGL}"
        fi
        for pair in $(echo "$pairs" | tr ',' ' '); do
            ogre="${pair%%+*}"
            next="${pair##*+}"
            [ "$mode" = "headless" ] && ogre="OpenGL"
            run_one "$mode-$ogre-$next" "$mode" "$ogre" "$next" ""
        done
    done
fi

if [ $INDEPENDENCE -eq 1 ]; then
    # the bootstrap variants: the entries of the other line are not there, so that line is not loaded at all
    NEXT_ENTRIES='"Filename"="(pluginglueOGRENEXT|guidriverOgreNext|guidriverImGuiOgreNext|AssetWorkbenchStageOGRENEXT|OgreNext[A-Za-z0-9_]+)"|"GroupName"="ogrenext"'
    OGRE_ENTRIES='"Filename"="(pluginglueOGRE|guidriverOgre|guidriverImGuiOgre|AssetWorkbenchStageOGRE|OgreRenderSystem_[A-Za-z0-9]+|OgrePlugin_[A-Za-z0-9]+|OgreCodec_[A-Za-z0-9]+)"|"GroupName"="ogre"'
    drop_entries()
    {
        awk -v RS="" -v ORS="\n\n" -v drop="$2" '$0 !~ drop' "$1"
    }
    drop_entries "$BASE_BOOTSTRAP" "$NEXT_ENTRIES" > "$RESULTS/bootstrap_ogre_only.ini"
    drop_entries "$BASE_BOOTSTRAP" "$OGRE_ENTRIES" > "$RESULTS/bootstrap_ogrenext_only.ini"

    start_xvfb || { echo "FAIL  no X server for the independence runs"; FAILED=$((FAILED + 1)); }
    # the conformance suite of every loaded target, with both lines and with each line alone
    ONLY=GUCEF_TEST_ONLY_CONFORMANCE=1
    run_one "independence-both" xvfb OpenGL OpenGL "" "$ONLY"
    run_one "independence-ogre-only" xvfb OpenGL OpenGL "$RESULTS/bootstrap_ogre_only.ini" "$ONLY"
    run_one "independence-ogrenext-only" xvfb OpenGL OpenGL "$RESULTS/bootstrap_ogrenext_only.ini" "$ONLY"
    for line in ogre ogrenext; do
        alone="$RESULTS/independence-$line-only.xml"
        both="$RESULTS/independence-both.xml"
        [ -f "$alone" ] && [ -f "$both" ] || continue
        suite="AssetWorkbenchStage.Conformance.$line"
        statuses "$both" "$suite" > "$RESULTS/status-$line-both.txt"
        statuses "$alone" "$suite" > "$RESULTS/status-$line-alone.txt"
        count="$(wc -l < "$RESULTS/status-$line-both.txt")"
        if [ "$count" -eq 0 ]; then
            echo "FAIL  independence $line: the conformance suite of the line did not run with both lines loaded"
            FAILED=$((FAILED + 1))
        elif diff "$RESULTS/status-$line-both.txt" "$RESULTS/status-$line-alone.txt" >"$RESULTS/status-$line.diff"; then
            echo "pass  independence $line: the $count conformance cases of the line have the same results with and without the other line loaded"
        else
            echo "FAIL  independence $line: the conformance results differ with and without the other line loaded, see $RESULTS/status-$line.diff"
            FAILED=$((FAILED + 1))
        fi
    done
fi

echo "results of every run: $RESULTS"
if [ $FAILED -ne 0 ]; then
    echo "$FAILED runs or checks failed"
    exit 1
fi
echo "all runs passed"
exit 0
