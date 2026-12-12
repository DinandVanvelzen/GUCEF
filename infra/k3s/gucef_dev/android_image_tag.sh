#!/bin/bash
# Prints the tag of the Android job image (github_gucef_android_image.dockerfile): the first 12 characters of the SHA-256 of
# what the image is made of, the dockerfile, projects/Android/install-android-sdk.sh and projects/Android/versions.properties.
# A change of the SDK, NDK or Gradle versions gives another tag, so that the registry holds an image per toolchain and the
# scripts that build the image (infra/k3s/forgejo/registry/push-base-image.sh --android) and select it
# (infra/k3s/forgejo/runner/setup.sh) agree on which image is current without a manual step.
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ANDROID_DIR="$(cd "${HERE}/../../.." && pwd)/projects/Android"
cat "${HERE}/github_gucef_android_image.dockerfile" "${ANDROID_DIR}/install-android-sdk.sh" "${ANDROID_DIR}/versions.properties" \
    | sha256sum | cut -c1-12
