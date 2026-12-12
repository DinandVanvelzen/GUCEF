#!/usr/bin/env bash
# Vendors the native part of androidx.games:games-activity (GameActivity, GameTextInput and the native app glue):
# the headers and the static library of each ABI, taken from the AAR on Google Maven.
#
# Usage: update.sh [version]     the version defaults to gamesActivityVersion of projects/Android/versions.properties
#
# The result is in include/ and lib/<abi>/, the version in VERSION. The archive is verified against
# gamesActivitySha256 of versions.properties when the version is the pinned one.
# The Java part (GameActivity.java) is not vendored: Gradle gets it as the Maven dependency
# androidx.games:games-activity.
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
VERSIONS="$HERE/../../../projects/Android/versions.properties"

prop() { sed -n "s/^$1=//p" "$VERSIONS" | head -n 1; }

PINNED="$(prop gamesActivityVersion)"
VERSION="${1:-$PINNED}"
ABIS="$(prop abis)"
URL="https://dl.google.com/android/maven2/androidx/games/games-activity/$VERSION/games-activity-$VERSION.aar"

WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

echo "Downloading $URL"
curl -sSfL -o "$WORK/games-activity.aar" "$URL"

if [ "$VERSION" = "$PINNED" ]; then
    EXPECTED="$(prop gamesActivitySha256)"
    ACTUAL="$(sha256sum "$WORK/games-activity.aar" | cut -d' ' -f1)"
    if [ -n "$EXPECTED" ] && [ "$EXPECTED" != "$ACTUAL" ]; then
        echo "Checksum of the archive differs: expected $EXPECTED, got $ACTUAL" >&2
        exit 1
    fi
else
    echo "Version $VERSION is not the pinned $PINNED: set gamesActivityVersion and gamesActivitySha256 in versions.properties to use it"
    echo "sha256: $(sha256sum "$WORK/games-activity.aar" | cut -d' ' -f1)"
fi

mkdir "$WORK/aar"
unzip -q "$WORK/games-activity.aar" -d "$WORK/aar"
PREFAB="$WORK/aar/prefab/modules/game-activity"

rm -rf "$HERE/include" "$HERE/lib"
mkdir -p "$HERE/include" "$HERE/lib"
cp -r "$PREFAB/include/." "$HERE/include/"
IFS=',' read -r -a ABI_LIST <<< "$ABIS"
for abi in "${ABI_LIST[@]}"; do
    mkdir -p "$HERE/lib/$abi"
    cp "$PREFAB/libs/android.$abi/libgame-activity.a" "$HERE/lib/$abi/"
done
echo "$VERSION" > "$HERE/VERSION"
echo "Vendored games-activity $VERSION for: $ABIS"
