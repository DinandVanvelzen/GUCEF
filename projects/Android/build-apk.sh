#!/usr/bin/env bash
#
# Builds the APK of a generated Gradle project (see the androidgradle generator of ProjectGenerator).
#
#   build-apk.sh <gradle project dir> [debug|release]
#
# The gradle project dir is one below projects/Android/gradle (of this repository or of a project built on GUCEF).
# The first build downloads the Gradle dependencies and compiles every module of the app for every ABI of
# versions.properties: run it in the background. The environment file of install-android-sdk.sh
# ($HOME/Android/gucef-android.env, or the file named by GUCEF_ANDROID_ENV) names the SDK, the NDK and Gradle.
# The path of the APK is printed on the last line.
#
set -euo pipefail

if [ $# -lt 1 ]; then
  echo "usage: $0 <gradle project dir> [debug|release]" >&2
  exit 2
fi
PROJECT_DIR="$(cd "$1" && pwd)"
TYPE="${2:-debug}"
case "$TYPE" in
  debug) TASK=assembleDebug ;;
  release) TASK=assembleRelease ;;
  *) echo "the build type is debug or release" >&2; exit 2 ;;
esac

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ENV_FILE="${GUCEF_ANDROID_ENV:-$HOME/Android/gucef-android.env}"
if [ -f "$ENV_FILE" ]; then
  # shellcheck disable=SC1090
  . "$ENV_FILE"
fi
if [ -z "${GUCEF_GRADLE:-}" ] || [ ! -x "$GUCEF_GRADLE" ]; then
  echo "Gradle is not configured: run $HERE/install-android-sdk.sh first" >&2
  exit 1
fi
if [ ! -f "$PROJECT_DIR/build.gradle.kts" ]; then
  echo "$PROJECT_DIR has no build.gradle.kts: generate the Gradle projects with ProjectGenerator first" >&2
  exit 1
fi

"$GUCEF_GRADLE" -p "$PROJECT_DIR" --console=plain "$TASK"

# The build directory is the one the generated build file sets
BUILD_REL="$(sed -n 's/^layout\.buildDirectory\.set(projectDir\.resolve("\(.*\)"))$/\1/p' "$PROJECT_DIR/build.gradle.kts" | head -1)"
BUILD_DIR="$(cd "$PROJECT_DIR" && cd "$BUILD_REL" && pwd)"
APK="$(find "$BUILD_DIR/outputs/apk/$TYPE" -name '*.apk' | head -1)"
if [ -z "$APK" ]; then
  echo "the build finished but there is no APK in $BUILD_DIR/outputs/apk/$TYPE" >&2
  exit 1
fi
echo "$APK"
