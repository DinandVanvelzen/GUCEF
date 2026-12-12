#!/usr/bin/env bash
#
# Runs a GUCEF test application, cross compiled with build-native.sh, on the connected Android device with adb.
#
#   run-test-on-device.sh <test app target> [abi] [type]
#
# The bin and lib folders of the build and libc++_shared.so of the NDK are pushed to /data/local/tmp/gucef/<target>,
# the test app runs there, its *_Results.xml is pulled to the current directory and the exit code of the test app is
# the exit code of this script. GUCEF_ANDROID_BUILD_DIR names another build directory than the one of build-native.sh
# (the CI cells have their own); ANDROID_SERIAL selects the device when adb sees several.
#
set -euo pipefail

if [ $# -lt 1 ]; then
  echo "usage: $0 <test app target> [arm64-v8a|x86_64] [debug|release]" >&2
  exit 2
fi
TARGET="$1"
ABI="${2:-arm64-v8a}"
TYPE="${3:-debug}"

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
ENV_FILE="${GUCEF_ANDROID_ENV:-$HOME/Android/gucef-android.env}"
if [ -f "$ENV_FILE" ]; then
  # shellcheck disable=SC1090
  . "$ENV_FILE"
fi
NDK="${ANDROID_NDK_ROOT:-${ANDROID_NDK_HOME:-}}"
if [ -z "$NDK" ]; then
  echo "The Android NDK is not configured: run $HERE/install-android-sdk.sh first" >&2
  exit 1
fi
if ! command -v adb >/dev/null; then
  echo "adb is not on the PATH: source the environment file of install-android-sdk.sh" >&2
  exit 1
fi

BUILD_DIR="${GUCEF_ANDROID_BUILD_DIR:-$ROOT/common/bin/android-$ABI-$TYPE}"
APP="${TARGET#GUCEF_exe_}"
if [ ! -d "$BUILD_DIR/bin" ]; then
  echo "there is no build in $BUILD_DIR: run build-native.sh $TARGET $ABI $TYPE first" >&2
  exit 1
fi
if [ -z "$(adb devices | sed -n 's/^\(.*\)\tdevice$/\1/p' | head -1)" ]; then
  echo "adb sees no device: connect one (adb connect <host>:<port>) or enable USB debugging" >&2
  exit 1
fi
case "$ABI" in
  arm64-v8a) TRIPLE=aarch64-linux-android ;;
  x86_64) TRIPLE=x86_64-linux-android ;;
  *) echo "unknown ABI $ABI" >&2; exit 2 ;;
esac
STL="$(find "$NDK/toolchains/llvm/prebuilt" -path "*/sysroot/usr/lib/$TRIPLE/libc++_shared.so" | head -1)"
if [ -z "$STL" ]; then
  echo "libc++_shared.so of the NDK was not found for $ABI" >&2
  exit 1
fi

REMOTE="/data/local/tmp/gucef/$TARGET"
adb shell "rm -rf $REMOTE && mkdir -p $REMOTE"
adb push "$BUILD_DIR/bin/." "$REMOTE/" >/dev/null
if [ -d "$BUILD_DIR/lib" ]; then
  adb push "$BUILD_DIR/lib/." "$REMOTE/" >/dev/null
fi
adb push "$STL" "$REMOTE/" >/dev/null
adb shell "chmod 755 $REMOTE/$APP"

set +e
adb shell "cd $REMOTE && LD_LIBRARY_PATH=$REMOTE GUCEF_CONSOLE_LOGGER=none ./$APP; echo EXITCODE=\$?" | tee "$APP.device.log"
set -e
CODE="$(sed -n 's/.*EXITCODE=\([0-9]*\).*/\1/p' "$APP.device.log" | tail -1)"
adb pull "$REMOTE/${APP}_Results.xml" . >/dev/null 2>&1 || echo "no ${APP}_Results.xml on the device"
exit "${CODE:-1}"
