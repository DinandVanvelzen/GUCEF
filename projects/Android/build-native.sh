#!/usr/bin/env bash
#
# Cross compiles a CMake target of the GUCEF tree for Android with the NDK, without Gradle.
#
#   build-native.sh <cmake target> [arm64-v8a|x86_64] [debug|release]
#
# The build folder is common/bin/android-<abi>-<type> and is reused between runs (incremental).
# The NDK is found through the environment file that install-android-sdk.sh writes
# ($HOME/Android/gucef-android.env, or the file named by GUCEF_ANDROID_ENV).
#
set -euo pipefail

if [ $# -lt 1 ]; then
  echo "usage: $0 <cmake target> [arm64-v8a|x86_64] [debug|release]" >&2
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
if [ -z "${ANDROID_NDK_ROOT:-}" ] && [ -z "${ANDROID_NDK_HOME:-}" ]; then
  echo "The Android NDK is not configured: run $HERE/install-android-sdk.sh first" >&2
  exit 1
fi

# The packages the modules depend on (GameActivity, see dependencies/external) are fetched as the lock file pins them
GUCEF_HOME="${GUCEF_HOME:-$ROOT}" "$ROOT/projects/CI/scripts/gucef_packages.sh" fetch

BUILD_DIR="$ROOT/common/bin/android-$ABI-$TYPE"
cmake -G Ninja -S "$ROOT" -B "$BUILD_DIR" \
  -DGUCEF_BUILD_TARGET="$TARGET" \
  -DCMAKE_TOOLCHAIN_FILE="$ROOT/projects/CMake/Android.cmake" \
  -DANDROID_ABI="$ABI" -DANDROID_PLATFORM=android-26 -DANDROID_STL=c++_shared \
  -DBUILD_SHARED_LIBS=ON -DCMAKE_BUILD_TYPE="$TYPE" -DCMAKE_POLICY_VERSION_MINIMUM=3.5
ninja -C "$BUILD_DIR"
echo "built $TARGET in $BUILD_DIR"
