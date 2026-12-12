#!/bin/bash
# Builds the Android applications of the generated Gradle projects (projects/Android/gradle/<target>, see the
# androidgradle generator of ProjectGenerator) and uploads them to the generic package registry of Forgejo. It is the
# Android counterpart of ci_deb.sh and ci_cargo.sh and takes the same selection and the same variables.
#   - Each application gives, for the release and the debug variant, two files with every ABI of
#     projects/Android/versions.properties in them:
#       *.apk   installs by side-loading (adb install, or from a file on the device)
#       *.aab   the Android App Bundle, the upload format of Google Play (release variant, signed with the release key)
#     Both go to the generic package <package>-android, version <version>. <package> is named as ci_deb.sh names the
#     package of the target (GUCEF_exe_gucefANDROIDGLUE_SmokeApp gives gucefandroidglue-smokeapp). The files of the
#     debug variant (debuggable, unoptimised native code, always signed with the debug key) are <package>-<version>-debug.*,
#     those of the optimised variants <package>-<version>-release[-debugkey].* (native libraries stripped) and
#     <package>-<version>-relWithDebInfo[-debugkey].* (the native libraries keep their symbols, for crash analysis)
#   - The key: a run of a published branch with the signing secrets signs with that key. Any other run, and a run without
#     the secrets, signs with the debug key of the SDK; the files then have '-debugkey' in their name. Such a file
#     installs by side-loading, a store rejects it. The keystore is written to a file that only the job can read, for the
#     duration of the build.
#   - A run of a published branch publishes to the owner of the repository; a run of any other ref to the scratch owner,
#     whose packages are deleted after a day (infra/k3s/forgejo/package-retention).
# The job needs the Android SDK, the NDK and Gradle of projects/Android/install-android-sdk.sh (the environment file of that
# script, or the file named by GUCEF_ANDROID_ENV) and the build tools of the native build (cmake, ninja).
# Environment:
#   CI_PACKAGES          comma separated programs or executable targets, 'all': the applications that are built
#                        (CI_IMAGES is not read: an image holds no Android application)
#   CI_PACKAGE_OWNER     owner of the packages of published branches
#   CI_SCRATCH_OWNER     owner of the packages of every other ref (default ci-scratch)
#   CI_PACKAGE_TOKEN     token that may write packages of that owner, or CI_PACKAGE_TOKEN_FILE: a file holding it
#   CI_SERVER_URL        URL of the Forgejo server
#   CI_REF, CI_SHA, CI_RUN_ID   ref, commit and id of the run
#   CI_PUSH_BRANCHES     comma separated published branches (default master,main)
#   ANDROID_KEYSTORE_BASE64    the keystore file, base64 encoded
#   ANDROID_KEYSTORE_PASSWORD, ANDROID_KEY_ALIAS, ANDROID_KEY_PASSWORD (default: the keystore password)
# Optional:
#   CI_REPORT_UPLOAD_URL, CI_REPORT_TOKEN (or CI_REPORT_TOKEN_FILE)   where the report goes, as in ci_deb.sh
#   CI_REPORT_DIR        root of the reports (default ci-report): <root>/android-packages/report.json
#   CI_ANDROID_GRADLE_DIR  the dir with the Gradle projects (default projects/Android/gradle)
#   CI_ANDROID_OUT_DIR   where the files are collected (default common/bin/android-artifacts)
#   CI_ANDROID_BUILD_TYPES  the variants that are built, comma separated (default release,relWithDebInfo,debug)
#   CI_ANDROID_DRY_RUN=1 builds and uploads nothing: the files are only collected
# Writes manifest={} and blocked={} to GITHUB_OUTPUT. An application that fails does not stop the others; the exit code is
# non-zero when any build or upload failed.

set -u
REPO_ROOT="${GITHUB_WORKSPACE:-$(pwd)}"
cd "${REPO_ROOT}" || exit 1
SCRIPTS_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPTS_DIR}/ci_names.sh"
source "${SCRIPTS_DIR}/ci_package_common.sh"
GRADLE_DIR="${CI_ANDROID_GRADLE_DIR:-projects/Android/gradle}"
OUT_DIR="${CI_ANDROID_OUT_DIR:-common/bin/android-artifacts}"
DRY_RUN="${CI_ANDROID_DRY_RUN:-}"
BUILD_APK="${SCRIPTS_DIR}/../../Android/build-apk.sh"

wanted="$(echo "${CI_PACKAGES:-}" | tr -d ' ')"
IFS=',' read -r -a BUILD_TYPES <<< "$(echo "${CI_ANDROID_BUILD_TYPES:-release,relWithDebInfo,debug}" | tr -d ' ')"
for build_type in "${BUILD_TYPES[@]}"; do
    case "${build_type}" in release|relWithDebInfo|debug) ;; *) echo "CI_ANDROID_BUILD_TYPES lists release, relWithDebInfo and debug, not '${build_type}'"; exit 2 ;; esac
done
[ -n "${wanted}" ] || { echo "No packages requested"; exit 0; }

TOKEN="$(ci_read_secret "${CI_PACKAGE_TOKEN:-}" "${CI_PACKAGE_TOKEN_FILE:-}")"
unset CI_PACKAGE_TOKEN CI_PACKAGE_TOKEN_FILE
REPORT_TOKEN="$(ci_read_secret "${CI_REPORT_TOKEN:-}" "${CI_REPORT_TOKEN_FILE:-}")"
unset CI_REPORT_TOKEN CI_REPORT_TOKEN_FILE
KEYSTORE_BASE64="${ANDROID_KEYSTORE_BASE64:-}"
KEYSTORE_PASSWORD="${ANDROID_KEYSTORE_PASSWORD:-}"
KEY_ALIAS="${ANDROID_KEY_ALIAS:-}"
KEY_PASSWORD="${ANDROID_KEY_PASSWORD:-}"
unset ANDROID_KEYSTORE_BASE64 ANDROID_KEYSTORE_PASSWORD ANDROID_KEY_ALIAS ANDROID_KEY_PASSWORD

REPORT_ROOT="${CI_REPORT_DIR:-ci-report}"
case "${REPORT_ROOT}" in /*) ;; *) REPORT_ROOT="${REPO_ROOT}/${REPORT_ROOT}" ;; esac
case "${OUT_DIR}" in /*) ;; *) OUT_DIR="${REPO_ROOT}/${OUT_DIR}" ;; esac

if [ -z "${DRY_RUN}" ] && [ -z "${TOKEN}" ]; then
    echo "Android packages: skipped, no token (CI_PACKAGE_TOKEN; infra/k3s/forgejo/setup.sh sets the secret)"
    exit 0
fi

# ---------------------------------------------------------------------------
# The applications: the Gradle projects that the request names
# ---------------------------------------------------------------------------
declare -a APPS=()
for dir in "${GRADLE_DIR}"/*/; do
    [ -f "${dir}build.gradle.kts" ] || continue
    target="$(basename "${dir}")"
    short="${target#"${CI_TARGET_PREFIX}"}"
    selected=false
    IFS=',' read -r -a requested <<< "${wanted}"
    for entry in "${requested[@]}"; do
        if [ "${entry}" = "all" ] || [ "${entry,,}" = "${target,,}" ] || [ "${entry,,}" = "${short,,}" ]; then
            selected=true
            break
        fi
    done
    ${selected} && APPS+=("${target}")
done
if [ "${#APPS[@]}" -eq 0 ]; then
    echo "Android packages: no Android application among the requested packages (${wanted})"
    exit 0
fi
echo "Android applications: ${APPS[*]}"

# the native code of the apps builds against the GameActivity package, which is not in git
if [ -z "${DRY_RUN}" ]; then
    ci_fetch_packages "${REPO_ROOT}" android64 || { echo "The packages of the platform could not be fetched"; exit 1; }
fi

SCRATCH=false
REF="${CI_REF:-${GITHUB_REF:-}}"
if ci_scratch_ref "${REF}"; then
    SCRATCH=true
    OWNER="${CI_SCRATCH_OWNER:-ci-scratch}"
else
    OWNER="${CI_PACKAGE_OWNER:-}"
fi
if [ -z "${DRY_RUN}" ]; then
    [[ "${OWNER}" =~ ^[A-Za-z0-9][A-Za-z0-9._-]*$ ]] || { echo "Android packages: no valid package owner '${OWNER}'"; exit 1; }
fi
SERVER="${CI_SERVER_URL:-}"
UPLOAD_BASE="${SERVER%/}/api/packages/${OWNER}/generic"
RUN="$(echo "${CI_RUN_ID:-}" | tr -cd '0-9')"
COMMIT="$(echo "${CI_SHA:-${GITHUB_SHA:-}}" | tr -cd '0-9a-f' | cut -c1-12)"
if ${SCRATCH}; then
    VERSION="0.0.0-scratch${RUN:-0}.g${COMMIT:-unknown}"
else
    VERSION="0.1.0-${RUN:-0}.g${COMMIT:-unknown}"
fi

WORK="$(mktemp -d)"
trap 'rm -rf "${WORK}"' EXIT
mkdir -p "${OUT_DIR}" "${REPORT_ROOT}/android-packages" || exit 1

# ---------------------------------------------------------------------------
# The key: the secrets of a published branch, else the debug key of the SDK
# ---------------------------------------------------------------------------
KEY_KIND="debugkey"
if ! ${SCRATCH} && [ -n "${KEYSTORE_BASE64}" ] && [ -n "${KEYSTORE_PASSWORD}" ] && [ -n "${KEY_ALIAS}" ]; then
    if ( umask 077 && printf '%s' "${KEYSTORE_BASE64}" | base64 -d > "${WORK}/release.keystore" ) && [ -s "${WORK}/release.keystore" ]; then
        export GUCEF_ANDROID_KEYSTORE="${WORK}/release.keystore"
        export GUCEF_ANDROID_KEYSTORE_PASSWORD="${KEYSTORE_PASSWORD}"
        export GUCEF_ANDROID_KEY_ALIAS="${KEY_ALIAS}"
        export GUCEF_ANDROID_KEY_PASSWORD="${KEY_PASSWORD:-${KEYSTORE_PASSWORD}}"
        KEY_KIND="release"
    else
        echo "WARNING: the keystore secret could not be decoded, the debug key is used"
    fi
fi
unset KEYSTORE_BASE64 KEYSTORE_PASSWORD KEY_ALIAS KEY_PASSWORD
echo "Android packages: version ${VERSION}, signed with the ${KEY_KIND} key, to ${OWNER:-<dry run>}"
SUFFIX=""
[ "${KEY_KIND}" = "release" ] || SUFFIX="-debugkey"

# ---------------------------------------------------------------------------
# Build, collect, upload
# ---------------------------------------------------------------------------
FAILED=""
: > "${WORK}/packages.tsv"
for target in "${APPS[@]}"; do
    package="$(ci_package_name "${target}")"
    for build_type in "${BUILD_TYPES[@]}"; do
        log="${REPORT_ROOT}/android-packages/${target}-${build_type}.log"
        echo "== ${target} (${package}), ${build_type}"
        status=failed
        # the debug variant is always signed with the debug key of the SDK: the name says so for the other variants only
        name="${package}-${VERSION}-${build_type}"
        [ "${build_type}" = "debug" ] || name="${name}${SUFFIX}"
        bash "${BUILD_APK}" "${GRADLE_DIR}/${target}" "${build_type}" --bundle 2>&1 | tee "${log}"
        if [ "${PIPESTATUS[0]}" -eq 0 ]; then
            apk="$(tail -n 1 "${log}")"
            aab="$(sed -n 's/^AAB //p' "${log}" | tail -n 1)"
            if [ -f "${apk}" ] && [ -f "${aab}" ]; then
                dest="${OUT_DIR}/${package}"
                mkdir -p "${dest}"
                cp -f "${apk}" "${dest}/${name}.apk"
                cp -f "${aab}" "${dest}/${name}.aab"
                status=built
                if [ -n "${DRY_RUN}" ]; then
                    echo "${target}: ${build_type} built, dry run: ${dest}"
                elif ci_upload_generic "${target} ${build_type}" "${UPLOAD_BASE}" "${TOKEN}" "${package}-android" "${VERSION}" "${WORK}" \
                        "${dest}/${name}.apk" "${dest}/${name}.aab"; then
                    status=published
                fi
            else
                echo "${target}: the ${build_type} build did not produce an APK and an AAB"
            fi
        else
            echo "${target}: the ${build_type} build failed, see the log"
        fi
        [ "${status}" = "failed" ] && FAILED="${FAILED} ${target}(${build_type})"
        [ "${status}" = "built" ] && [ -z "${DRY_RUN}" ] && FAILED="${FAILED} ${target}(${build_type})"
        printf '%s\t%s\t%s\t%s\t\n' "${package}-android" "${target}" "${VERSION}-${build_type}$([ "${build_type}" = "debug" ] || echo "${SUFFIX}")" "${status}" >> "${WORK}/packages.tsv"
        gzip -f "${log}" 2>/dev/null
    done
done

if [ -n "${GITHUB_OUTPUT:-}" ]; then
    echo "manifest={}" >> "${GITHUB_OUTPUT}"
    echo "blocked={}" >> "${GITHUB_OUTPUT}"
fi

# ---------------------------------------------------------------------------
# The report
# ---------------------------------------------------------------------------
: > "${WORK}/programs.tsv"
REPORT="${REPORT_ROOT}/android-packages/report.json"
RUN_ID="${CI_RUN_ID:-}" COMMIT="${CI_SHA:-${GITHUB_SHA:-}}" REF="${REF}" python3 -I - "${REPORT}" <<'EOF'
import json, os, sys
report = {"schema": 1, "cell": "android-packages", "platform": "android64", "compiler": "clang", "cppStandard": "",
          "buildType": "Release", "mode": "build", "runId": os.environ["RUN_ID"], "commit": os.environ["COMMIT"],
          "ref": os.environ["REF"], "products": []}
with open(sys.argv[1], "w", encoding="utf-8") as f:
    json.dump(report, f, indent=2)
    f.write("\n")
EOF
OWNER="${OWNER}" DISTRIBUTION="android" ARCH="multi" SCRATCH="${SCRATCH}" PUBLISH_FAILED=false \
CELL=android-packages FEED=generic JOB_FAILED="$([ -n "${FAILED}" ] && echo true || echo false)" \
RUN_ID="${CI_RUN_ID:-}" COMMIT="${CI_SHA:-${GITHUB_SHA:-}}" REF="${REF}" \
python3 -I "${SCRIPTS_DIR}/ci_package_report.py" "${REPORT}" "${WORK}/packages.tsv" "${WORK}/programs.tsv"
ci_upload_report "${CI_REPORT_UPLOAD_URL:-}" "${REPORT_TOKEN}" "${CI_RUN_ID:-local}-android-packages" "${WORK}" \
    "${REPORT}" "${REPORT_ROOT}/android-packages/"*.log.gz

if [ -n "${FAILED}" ]; then
    echo "Android packages: failed:${FAILED}"
    exit 1
fi
echo "Android packages: done"
