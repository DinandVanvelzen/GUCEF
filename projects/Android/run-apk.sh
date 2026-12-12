#!/usr/bin/env bash
#
# Installs the APK of a generated Gradle project on the connected Android device, starts it and follows its log.
#
#   run-apk.sh <gradle project dir> [debug|release|relWithDebInfo] [-- <arguments of the application>]
#
# The application id and the activity are read from the generated build.gradle.kts and AndroidManifest.xml. The
# arguments reach the application as argv (intent extra gucef.args). The APK must be built with build-apk.sh.
# Ctrl+C ends the log, not the application.
#
set -euo pipefail

if [ $# -lt 1 ]; then
  echo "usage: $0 <gradle project dir> [debug|release|relWithDebInfo] [-- <arguments of the application>]" >&2
  exit 2
fi
PROJECT_DIR="$(cd "$1" && pwd)"
shift
TYPE=debug
if [ $# -gt 0 ] && [ "$1" != "--" ]; then
  TYPE="$1"
  shift
fi
APP_ARGS=()
if [ $# -gt 0 ] && [ "$1" = "--" ]; then
  shift
  APP_ARGS=("$@")
fi

ENV_FILE="${GUCEF_ANDROID_ENV:-$HOME/Android/gucef-android.env}"
if [ -f "$ENV_FILE" ]; then
  # shellcheck disable=SC1090
  . "$ENV_FILE"
fi
if ! command -v adb >/dev/null; then
  echo "adb is not on the PATH: run install-android-sdk.sh and source the environment file it writes" >&2
  exit 1
fi

APP_ID="$(sed -n 's/^ *applicationId = "\(.*\)"$/\1/p' "$PROJECT_DIR/build.gradle.kts" | head -1)"
ACTIVITY="$(sed -n 's/.*<activity android:name="\([^"]*\)".*/\1/p' "$PROJECT_DIR/src/main/AndroidManifest.xml" | head -1)"
if [ -z "$APP_ID" ] || [ -z "$ACTIVITY" ]; then
  # the activity element can span lines
  ACTIVITY="${ACTIVITY:-$(tr '\n' ' ' < "$PROJECT_DIR/src/main/AndroidManifest.xml" | sed -n 's/.*<activity[^>]*android:name="\([^"]*\)".*/\1/p')}"
fi
if [ -z "$APP_ID" ] || [ -z "$ACTIVITY" ]; then
  echo "the application id or the activity was not found in $PROJECT_DIR" >&2
  exit 1
fi

BUILD_REL="$(sed -n 's/^layout\.buildDirectory\.set(projectDir\.resolve("\(.*\)"))$/\1/p' "$PROJECT_DIR/build.gradle.kts" | head -1)"
BUILD_DIR="$(cd "$PROJECT_DIR" && cd "$BUILD_REL" && pwd)"
APK="$(find "$BUILD_DIR/outputs/apk/$TYPE" -name '*.apk' 2>/dev/null | head -1)"
if [ -z "$APK" ]; then
  echo "there is no $TYPE APK: run build-apk.sh $PROJECT_DIR $TYPE first" >&2
  exit 1
fi

adb install -r "$APK"
adb shell am force-stop "$APP_ID"
adb logcat -c
START=(adb shell am start -n "$APP_ID/$ACTIVITY")
if [ ${#APP_ARGS[@]} -gt 0 ]; then
  JOINED=""
  for a in "${APP_ARGS[@]}"; do JOINED="${JOINED:+$JOINED,}$a"; done
  START+=(--esa gucef.args "$JOINED")
fi
"${START[@]}"

PID=""
for _ in $(seq 1 50); do
  PID="$(adb shell pidof -s "$APP_ID" | tr -d '\r' || true)"
  [ -n "$PID" ] && break
  sleep 0.2
done
if [ -z "$PID" ]; then
  echo "the application did not start; the log of the system follows" >&2
  adb logcat -d | tail -40
  exit 1
fi
adb logcat --pid="$PID"
