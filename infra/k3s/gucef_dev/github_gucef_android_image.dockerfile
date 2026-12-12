# syntax=docker/dockerfile:1

# --------------------------------------------------------------------
# The job image of the Android runner label gucef-android (infra/k3s/forgejo/runner/setup.sh): the GUCEF development
# image plus a JDK and the Android SDK, NDK, CMake and Gradle at the versions of projects/Android/versions.properties.
# The SDK is installed by projects/Android/install-android-sdk.sh, the same script a workstation uses.
#
# Built by infra/k3s/forgejo/registry/push-base-image.sh --android --build, which passes the named build context
# 'android' (projects/Android) and NDK_VERSION:
#   docker build -f github_gucef_android_image.dockerfile --build-context android=<repo>/projects/Android \
#       --build-arg NDK_VERSION=<ndkVersion> . -t vanvelzen/github-gucef-android:<tag of android_image_tag.sh>
# --------------------------------------------------------------------

ARG BASE_IMAGE=vanvelzen/github-gucef-dev-base:latest
FROM ${BASE_IMAGE}

RUN apt-get update \
 && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends openjdk-17-jdk-headless unzip \
 && rm -rf /var/lib/apt/lists/*

ARG NDK_VERSION
RUN test -n "${NDK_VERSION}" || { echo "build argument NDK_VERSION is required (ndkVersion of versions.properties)"; exit 1; }

COPY --from=android install-android-sdk.sh versions.properties /opt/android/tool/
RUN HOME=/opt/android ANDROID_HOME=/opt/android/sdk GUCEF_GRADLE_DIR=/opt/android/gradle \
        bash /opt/android/tool/install-android-sdk.sh \
 && test -d "/opt/android/sdk/ndk/${NDK_VERSION}"

# What the Android scripts and the CMake toolchain file of GUCEF read: the environment file of the install script, the
# SDK and the NDK
ENV GUCEF_ANDROID_ENV=/opt/android/Android/gucef-android.env \
    ANDROID_HOME=/opt/android/sdk \
    ANDROID_NDK_ROOT=/opt/android/sdk/ndk/${NDK_VERSION} \
    PATH=/opt/android/sdk/platform-tools:${PATH}
