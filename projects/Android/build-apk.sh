#!/usr/bin/env bash
#
# Builds the APK of a generated Gradle project (see the androidgradle generator of ProjectGenerator).
#
#   build-apk.sh <gradle project dir> [debug|release|relWithDebInfo] [--bundle]
#
# The gradle project dir is one below projects/Android/gradle (of this repository or of a project built on GUCEF).
# The first build downloads the Gradle dependencies and compiles every module of the app for every ABI of
# versions.properties: run it in the background. The environment file of install-android-sdk.sh
# ($HOME/Android/gucef-android.env, or the file named by GUCEF_ANDROID_ENV) names the SDK, the NDK and Gradle.
# The build types are the variants of the PC builds: debug (debuggable, CMake Debug), release (CMake Release, stripped
# native libraries) and relWithDebInfo (as release, CMake RelWithDebInfo, native libraries keep their symbols).
# --bundle also builds the Android App Bundle (.aab, the upload format of Google Play), which holds every ABI.
# The APK holds every ABI too and installs by side-loading. A release build is signed with the key that the environment
# names, the debug key of the SDK when it names none (such a build is for side-loading, a store rejects it):
#   GUCEF_ANDROID_KEYSTORE            path of the keystore file
#   GUCEF_ANDROID_KEYSTORE_PASSWORD   its password
#   GUCEF_ANDROID_KEY_ALIAS           the key in it
#   GUCEF_ANDROID_KEY_PASSWORD        the password of the key (default: that of the keystore)
# The path of the AAB (with --bundle) is printed as 'AAB <path>', then the path of the APK on the last line.
#
set -euo pipefail

if [ $# -lt 1 ]; then
  echo "usage: $0 <gradle project dir> [debug|release|relWithDebInfo] [--bundle]" >&2
  exit 2
fi
PROJECT_DIR="$(cd "$1" && pwd)"
shift
TYPE=debug
BUNDLE=0
for ARG in "$@"; do
  case "$ARG" in
    debug|release|relWithDebInfo) TYPE="$ARG" ;;
    --bundle) BUNDLE=1 ;;
    *) echo "unknown argument $ARG: the build type is debug, release or relWithDebInfo, the option is --bundle" >&2; exit 2 ;;
  esac
done
# Gradle names the tasks after the build type: assembleRelWithDebInfo, bundleRelWithDebInfo
TASKS=("assemble${TYPE^}")
BUNDLE_TASK="bundle${TYPE^}"
[ "$BUNDLE" = 1 ] && TASKS+=("$BUNDLE_TASK")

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

# The packages of this GUCEF tree that the modules depend on (GameActivity, see dependencies/external) are fetched as the
# lock file pins them. A repository built on GUCEF fetches its own packages with its own tools/gucef_packages.sh
ROOT="$(cd "$HERE/../.." && pwd)"
GUCEF_HOME="${GUCEF_HOME:-$ROOT}" "$ROOT/projects/CI/scripts/gucef_packages.sh" fetch

"$GUCEF_GRADLE" -p "$PROJECT_DIR" --console=plain "${TASKS[@]}"

# The build directory is the one the generated build file sets
BUILD_REL="$(sed -n 's/^layout\.buildDirectory\.set(projectDir\.resolve("\(.*\)"))$/\1/p' "$PROJECT_DIR/build.gradle.kts" | head -1)"
BUILD_DIR="$(cd "$PROJECT_DIR" && cd "$BUILD_REL" && pwd)"
APK="$(find "$BUILD_DIR/outputs/apk/$TYPE" -name '*.apk' | head -1)"
if [ -z "$APK" ]; then
  echo "the build finished but there is no APK in $BUILD_DIR/outputs/apk/$TYPE" >&2
  exit 1
fi
if [ "$BUNDLE" = 1 ]; then
  AAB="$(find "$BUILD_DIR/outputs/bundle/$TYPE" -name '*.aab' | head -1)"
  if [ -z "$AAB" ]; then
    echo "the build finished but there is no AAB in $BUILD_DIR/outputs/bundle/$TYPE" >&2
    exit 1
  fi
  echo "AAB $AAB"
fi
echo "$APK"
