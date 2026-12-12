#!/usr/bin/env bash
# Installs what is needed to build Android apps with GUCEF: the Android SDK (command line tools, platform, build tools,
# platform tools, NDK, CMake) and Gradle, at the versions of versions.properties. It detects what is there and only
# installs the rest, so it can be run again at any time.
#
# Usage: install-android-sdk.sh [--check]
#   --check   only report what is missing, install nothing
#
# Writes $HOME/Android/gucef-android.env (ANDROID_HOME, ANDROID_NDK_ROOT, GUCEF_GRADLE) which the other scripts of
# this directory source. Environment: ANDROID_HOME (default $HOME/Android/Sdk), GUCEF_GRADLE_DIR (default $HOME/Android/gradle).
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
VERSIONS="$HERE/versions.properties"
CHECK_ONLY=0
[ "${1:-}" = "--check" ] && CHECK_ONLY=1

prop() { grep -E "^$1=" "$VERSIONS" | head -1 | cut -d= -f2-; }

ANDROID_HOME="${ANDROID_HOME:-$HOME/Android/Sdk}"
GRADLE_BASE="${GUCEF_GRADLE_DIR:-$HOME/Android/gradle}"
ENV_FILE="$HOME/Android/gucef-android.env"
NDK_VERSION="$(prop ndkVersion)"
COMPILE_SDK="$(prop compileSdk)"
BUILD_TOOLS="$(prop buildToolsVersion)"
CMAKE_VERSION="$(prop cmakeVersion)"
CMDLINE_BUILD="$(prop cmdlineToolsBuild)"
CMDLINE_SHA1="$(prop cmdlineToolsSha1)"
GRADLE_VERSION="$(prop gradleVersion)"
GRADLE_SHA256="$(prop gradleSha256)"
GRADLE_HOME_DIR="$GRADLE_BASE/gradle-$GRADLE_VERSION"
SDKMANAGER="$ANDROID_HOME/cmdline-tools/latest/bin/sdkmanager"

missing=0
note_missing() { echo "missing: $1"; missing=1; }

# JDK 17 or newer
if command -v java >/dev/null 2>&1; then
    jv="$(java -version 2>&1 | head -1 | sed -E 's/.*version "([0-9]+).*/\1/')"
    if [ "${jv:-0}" -lt 17 ]; then echo "a JDK 17 or newer is needed, found $jv"; exit 1; fi
else
    echo "no java found: install a JDK 17 or newer"; exit 1
fi

[ -x "$SDKMANAGER" ] || note_missing "command line tools"
[ -d "$ANDROID_HOME/platform-tools" ] || note_missing "platform-tools"
[ -d "$ANDROID_HOME/platforms/android-$COMPILE_SDK.0" ] || [ -d "$ANDROID_HOME/platforms/android-$COMPILE_SDK" ] || note_missing "platform android-$COMPILE_SDK"
[ -d "$ANDROID_HOME/build-tools/$BUILD_TOOLS" ] || note_missing "build-tools $BUILD_TOOLS"
[ -d "$ANDROID_HOME/ndk/$NDK_VERSION" ] || note_missing "ndk $NDK_VERSION"
[ -d "$ANDROID_HOME/cmake/$CMAKE_VERSION" ] || note_missing "cmake $CMAKE_VERSION"
[ -x "$GRADLE_HOME_DIR/bin/gradle" ] || note_missing "gradle $GRADLE_VERSION"

if [ "$CHECK_ONLY" = "1" ]; then
    [ "$missing" = "0" ] && echo "everything is installed" || true
    exit "$missing"
fi

WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

if [ ! -x "$SDKMANAGER" ]; then
    echo "installing the command line tools ($CMDLINE_BUILD)"
    mkdir -p "$ANDROID_HOME/cmdline-tools"
    curl -fsSL -o "$WORK/cmdline.zip" "https://dl.google.com/android/repository/commandlinetools-linux-${CMDLINE_BUILD}_latest.zip"
    echo "$CMDLINE_SHA1  $WORK/cmdline.zip" | sha1sum -c -
    mkdir -p "$WORK/cmdline"
    unzip -q "$WORK/cmdline.zip" -d "$WORK/cmdline"
    rm -rf "$ANDROID_HOME/cmdline-tools/latest"
    mv "$WORK/cmdline/cmdline-tools" "$ANDROID_HOME/cmdline-tools/latest"
fi

packages=("platform-tools" "platforms;android-$COMPILE_SDK.0" "build-tools;$BUILD_TOOLS" "ndk;$NDK_VERSION" "cmake;$CMAKE_VERSION")
echo "accepting the licences of the Android SDK"
yes | "$SDKMANAGER" --sdk_root="$ANDROID_HOME" --licenses >/dev/null 2>&1 || true
echo "installing: ${packages[*]}"
"$SDKMANAGER" --sdk_root="$ANDROID_HOME" --install "${packages[@]}"

if [ ! -x "$GRADLE_HOME_DIR/bin/gradle" ]; then
    echo "installing gradle $GRADLE_VERSION"
    mkdir -p "$GRADLE_BASE"
    curl -fsSL -o "$WORK/gradle.zip" "https://services.gradle.org/distributions/gradle-$GRADLE_VERSION-bin.zip"
    echo "$GRADLE_SHA256  $WORK/gradle.zip" | sha256sum -c -
    unzip -q "$WORK/gradle.zip" -d "$GRADLE_BASE"
fi

mkdir -p "$(dirname "$ENV_FILE")"
cat > "$ENV_FILE" <<EOF
export ANDROID_HOME="$ANDROID_HOME"
export ANDROID_SDK_ROOT="$ANDROID_HOME"
export ANDROID_NDK_ROOT="$ANDROID_HOME/ndk/$NDK_VERSION"
export ANDROID_NDK_HOME="$ANDROID_HOME/ndk/$NDK_VERSION"
export GUCEF_GRADLE="$GRADLE_HOME_DIR/bin/gradle"
export PATH="$ANDROID_HOME/platform-tools:\$PATH"
EOF
echo "wrote $ENV_FILE"

# adb access to a device: only report, a udev rule needs root and is only needed when the device shows "no permissions"
if "$ANDROID_HOME/platform-tools/adb" devices 2>/dev/null | grep -q "no permissions"; then
    echo "a device is attached but adb has no permission to use it: add a udev rule for the vendor of the device, for example"
    echo "  echo 'SUBSYSTEM==\"usb\", ATTR{idVendor}==\"04e8\", MODE=\"0666\", GROUP=\"plugdev\"' | sudo tee /etc/udev/rules.d/51-android.rules"
    echo "  sudo udevadm control --reload-rules"
fi
echo "wireless debugging instead of a cable (Android 11 and newer): adb pair <host:port>, then adb connect <host:port>"
echo "done"
