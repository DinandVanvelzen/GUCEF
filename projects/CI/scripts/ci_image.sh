#!/bin/bash
# Builds and pushes the container images a CI run decided on (ci_plan.py). An image needs only the packages of its own
# program: one that cannot be built does not hold back the others. Runs on the image runner (label of
# cihelpergen:Matrix:ImageRunnerLabel), the only runner with an image builder. images.json says how an image is made
# (kind, see ci_image_plan.py):
#   deb         nothing is compiled: the image installs the Debian package of its program, with the GUCEF packages it
#               depends on, that ci_deb.sh uploaded earlier in the run (infra/k3s/gucef_service/scripts/build_image.sh --deb)
#   source      compiled in the development image, <registry>/github-gucef-dev-base-deb-amd64:latest (build_image.sh)
#   dockerfile  a Dockerfile of its own
# Every image is pushed as sha-<first 12 characters of the commit> with the label org.gucef.commit, and
#   - from a published branch also as candidate and latest, to the image registry of the cluster (CI_IMAGE_REGISTRY), or to
#     the container registry of the CI server when none is set. latest and candidate stay where they are when they are from
#     a newer commit
#   - from any other ref (a scratch snapshot) also as scratch-<run id>, to the container registry of the CI server
# Environment:
#   CI_IMAGES            comma separated image names of images.json, 'all' for every image; empty: nothing to do
#   CI_RUN_ID            id of the CI run: tag scratch-<run id> and the report package version <run id>-images
#   CI_SHA               commit of the run (default GITHUB_SHA)
#   CI_REF               ref of the run, for example refs/heads/scratch/box-20261122T120000Z-abc1234 (default GITHUB_REF)
#   CI_PUSH_BRANCHES     comma separated published branches (default master,main), the same list the planner uses
#   CI_IMAGE_REGISTRY    host:port/path the images of published branches go to (repository variable, set by
#                        infra/k3s/registry/install.sh), plain HTTP
#   CI_IMAGE_REGISTRY_USER, CI_IMAGE_REGISTRY_TOKEN (or CI_IMAGE_REGISTRY_TOKEN_FILE)   its login
#   CI_SERVER_URL        URL of the CI server; its host and port are the registry host when CI_REGISTRY_HOST is empty
#   CI_REGISTRY_HOST     host:port of the container registry of the CI server (default: from CI_SERVER_URL)
#   CI_REGISTRY_OWNER    owner of the packages of published branches, and of their images without CI_IMAGE_REGISTRY
#                        (default ci)
#   CI_SCRATCH_OWNER     owner the images of every other ref are pushed under, whose packages are deleted after a day
#                        (infra/k3s/forgejo/package-retention); empty: CI_REGISTRY_OWNER
#   CI_REGISTRY_USER     registry user of the token (default ci-bot)
#   CI_REGISTRY_TOKEN    token of that user with write access to the packages of the owner (repository secret
#                        CI_REGISTRY_TOKEN), or CI_REGISTRY_TOKEN_FILE: a file holding it. The tokens reach build_image.sh only
#                        as REGISTRY_USER and REGISTRY_TOKEN_FILE (a file of this script, mode 0600, removed at the end)
# Optional:
#   CI_PROJECT_DIR       root of the project the images are of, when that is a subdir of the repository (GITHUB_WORKSPACE)
#   CI_MATRIX_DIR        directory with images.json (default projects/CI/matrix)
#   CI_PACKAGE_MANIFEST  the packages of each program, the output 'manifest' of the packages job (ci_deb.sh)
#   CI_PACKAGE_BLOCKED   the failed tests that concern each program, its output 'blocked'. An image whose program is not
#                        in the manifest for that reason gets the status 'blocked'
#   CI_PUBLISH_FAILED_TESTS  true when the run publishes despite failed tests; the report says so
#   CI_DEB_DISTRIBUTION  distribution of the apt feed the packages are in, the Debian release of the images
#                        (default bookworm). The packages are downloaded from the owner of the ref, with CI_REGISTRY_TOKEN,
#                        from CI_SERVER_URL
#   CI_IMAGE_REPORT_DIR  root of the reports (default ci-report): <root>/images/images.json and <name>.log.gz
#   CI_REPORT_UPLOAD_URL base URL of a Forgejo generic package registry, for example
#                        http://forgejo:3000/api/packages/<owner>/generic; with CI_REPORT_TOKEN (or a file named by
#                        CI_REPORT_TOKEN_FILE) the report and the logs are uploaded as package ci-reports, version
#                        <run id>-images. Upload failures are warnings.
#   CI_BUILD_IMAGE_SCRIPT for tests only: the script called instead of infra/k3s/gucef_service/scripts/build_image.sh
# registryName of images.json must be the last part of IMAGE_NAME in the service file. The image is pushed as
# <registryName>-<format>-cxx<NN>-<arch> (ci_image_plan.py).
# The host needs bash (the workflow step installs it when missing), python3, git and rsync (build_image.sh), curl (the
# report upload) and gzip; the ones missing are installed with apk or apt-get when the job runs as root or has
# password-less sudo. The builder client buildctl comes with the image runner; without it the script stops with a message.
# A failed image does not stop the others. The report images.json lists every image with its tag, extra tags, digest,
# status (ok, failed or blocked), the failed tests that concern it and the tail of its log. The script exits non-zero
# when any image was not pushed. Tokens are never printed; the output
# of build_image.sh is filtered for the registry token before it reaches the job log and the stored log.

set -u
REPO_ROOT="${CI_PROJECT_DIR:-${GITHUB_WORKSPACE:-$(pwd)}}"
cd "${REPO_ROOT}" || exit 1
SCRIPTS_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPTS_DIR}/ci_names.sh"
MATRIX_DIR="${CI_MATRIX_DIR:-projects/CI/matrix}"
BUILD_IMAGE_SCRIPT="${CI_BUILD_IMAGE_SCRIPT:-${SCRIPTS_DIR}/../../../infra/k3s/gucef_service/scripts/build_image.sh}"
LOG_TAIL_LINES=200

RUN_ID="${CI_RUN_ID:-local}"
COMMIT="${CI_SHA:-${GITHUB_SHA:-}}"
REF="${CI_REF:-${GITHUB_REF:-}}"
REGISTRY_USER_NAME="${CI_REGISTRY_USER:-ci-bot}"
REGISTRY_OWNER="${CI_REGISTRY_OWNER:-ci}"

REPORT_ROOT="${CI_IMAGE_REPORT_DIR:-ci-report}"
case "${REPORT_ROOT}" in /*) ;; *) REPORT_ROOT="${REPO_ROOT}/${REPORT_ROOT}" ;; esac
REPORT_DIR="${REPORT_ROOT}/images"
WORK_DIR="${REPORT_DIR}/work"
rm -rf "${REPORT_DIR}"
mkdir -p "${WORK_DIR}" || { echo "Cannot create the report directory ${REPORT_DIR}"; exit 1; }
: > "${WORK_DIR}/images.tsv"

# The registry token file lives outside the workspace and the report, owner only, and is removed on exit
SECRET_DIR="$(umask 077 && mktemp -d "${RUNNER_TEMP:-${TMPDIR:-/tmp}}/ci-image.XXXXXX")" || { echo "Cannot create a temporary directory"; exit 1; }
trap 'rm -rf "${SECRET_DIR}"' EXIT

if [ -z "${CI_IMAGES:-}" ] || [ -z "$(echo "${CI_IMAGES}" | tr -d ', ')" ]; then
    echo "No images requested (CI_IMAGES is empty)"
    exit 0
fi

# ---------------------------------------------------------------------------
# Tools of the host
# ---------------------------------------------------------------------------
ensure_tools()
{
    local need="" tool SUDO=""
    for tool in python3 git rsync curl gzip; do
        command -v "${tool}" >/dev/null || need="${need} ${tool}"
    done
    [ -n "${need}" ] || return 0
    if [ "$(id -u)" -ne 0 ]; then
        if command -v sudo >/dev/null && sudo -n true 2>/dev/null; then
            SUDO="sudo"
        else
            echo "WARNING: missing:${need}; not root and no password-less sudo, nothing is installed"
            return 0
        fi
    fi
    echo "Installing:${need}"
    if command -v apk >/dev/null; then
        ${SUDO} apk add --no-cache ${need} >/dev/null || echo "WARNING: apk could not install${need}"
    elif command -v apt-get >/dev/null; then
        { ${SUDO} apt-get update -qq && ${SUDO} apt-get install -y -qq ${need} >/dev/null; } || echo "WARNING: apt-get could not install${need}"
    else
        echo "WARNING: missing:${need}; the host has neither apk nor apt-get"
    fi
}
ensure_tools
command -v python3 >/dev/null || { echo "python3 is missing on the image runner: cannot read images.json or write the report"; exit 1; }

# Forget the tokens in this process: the registry token goes to a file, the report token stays only for the upload
TOKEN_FILE=""
if [ -n "${CI_REGISTRY_TOKEN:-}" ]; then
    TOKEN_FILE="${SECRET_DIR}/registry-token"
    ( umask 077 && printf '%s' "${CI_REGISTRY_TOKEN}" > "${TOKEN_FILE}" )
elif [ -n "${CI_REGISTRY_TOKEN_FILE:-}" ] && [ -r "${CI_REGISTRY_TOKEN_FILE}" ]; then
    TOKEN_FILE="${SECRET_DIR}/registry-token"
    ( umask 077 && tr -d '\r\n' < "${CI_REGISTRY_TOKEN_FILE}" > "${TOKEN_FILE}" )
fi
unset CI_REGISTRY_TOKEN
# the login of the image registry
IMAGE_TOKEN_FILE=""
if [ -n "${CI_IMAGE_REGISTRY_TOKEN:-}" ]; then
    IMAGE_TOKEN_FILE="${SECRET_DIR}/image-registry-token"
    ( umask 077 && printf '%s' "${CI_IMAGE_REGISTRY_TOKEN}" > "${IMAGE_TOKEN_FILE}" )
elif [ -n "${CI_IMAGE_REGISTRY_TOKEN_FILE:-}" ] && [ -r "${CI_IMAGE_REGISTRY_TOKEN_FILE}" ]; then
    IMAGE_TOKEN_FILE="${SECRET_DIR}/image-registry-token"
    ( umask 077 && tr -d '\r\n' < "${CI_IMAGE_REGISTRY_TOKEN_FILE}" > "${IMAGE_TOKEN_FILE}" )
fi
unset CI_IMAGE_REGISTRY_TOKEN
REPORT_TOKEN="${CI_REPORT_TOKEN:-}"
if [ -z "${REPORT_TOKEN}" ] && [ -n "${CI_REPORT_TOKEN_FILE:-}" ] && [ -r "${CI_REPORT_TOKEN_FILE}" ]; then
    REPORT_TOKEN="$(tr -d '\r\n' < "${CI_REPORT_TOKEN_FILE}")"
fi
unset CI_REPORT_TOKEN

# ---------------------------------------------------------------------------
# Tags
# ---------------------------------------------------------------------------
SCRATCH=true
BRANCH=""
case "${REF}" in refs/heads/*) BRANCH="${REF#refs/heads/}" ;; esac
PUSH_BRANCHES="${CI_PUSH_BRANCHES:-}"
[ -n "$(echo "${PUSH_BRANCHES}" | tr -d ', ')" ] || PUSH_BRANCHES="master,main"
if [ -n "${BRANCH}" ]; then
    IFS=',' read -r -a published <<< "${PUSH_BRANCHES}"
    for b in "${published[@]}"; do
        b="$(echo "${b}" | tr -d '[:space:]')"
        [ -n "${b}" ] && [ "${b}" = "${BRANCH}" ] && SCRATCH=false
    done
fi

TAG=""
ALSO_TAGS=()
PRECONDITION=""
if ! [[ "${COMMIT}" =~ ^[0-9a-f]{12,64}$ ]]; then
    PRECONDITION="the commit '${COMMIT}' (CI_SHA) is not a commit hash"
else
    TAG="sha-${COMMIT:0:12}"
fi
if ${SCRATCH}; then
    if [[ "${RUN_ID}" =~ ^[A-Za-z0-9_][A-Za-z0-9_.-]{0,100}$ ]]; then
        ALSO_TAGS+=( "scratch-${RUN_ID}" )
    else
        PRECONDITION="${PRECONDITION:-the run id '${RUN_ID}' (CI_RUN_ID) cannot be part of a tag}"
    fi
else
    ALSO_TAGS+=( "candidate" "latest" )
fi
ALSO_TAGS_TEXT="$(IFS=','; echo "${ALSO_TAGS[*]:-}")"
# those of the image at hand
IMAGE_TAGS=( "${ALSO_TAGS[@]}" )

# ---------------------------------------------------------------------------
# Registry
# ---------------------------------------------------------------------------
REGISTRY_HOST="${CI_REGISTRY_HOST:-}"
if [ -z "${REGISTRY_HOST}" ]; then
    REGISTRY_HOST="${CI_SERVER_URL:-}"
    REGISTRY_HOST="${REGISTRY_HOST#*://}"
    REGISTRY_HOST="${REGISTRY_HOST%%/*}"
    REGISTRY_HOST="${REGISTRY_HOST##*@}"
fi
if ! [[ "${REGISTRY_HOST}" =~ ^[A-Za-z0-9.-]+(:[0-9]+)?$ ]]; then
    PRECONDITION="${PRECONDITION:-no valid registry host (CI_REGISTRY_HOST '${CI_REGISTRY_HOST:-}', CI_SERVER_URL '${CI_SERVER_URL:-}')}"
fi
if ! [[ "${REGISTRY_OWNER}" =~ ^[A-Za-z0-9][A-Za-z0-9._-]*$ ]]; then
    PRECONDITION="${PRECONDITION:-the registry owner '${REGISTRY_OWNER}' (CI_REGISTRY_OWNER) is not valid}"
fi
# an image reference is lower case; Forgejo takes an owner name in either
REGISTRY_OWNER="${REGISTRY_OWNER,,}"
if ${SCRATCH} && [ -n "${CI_SCRATCH_OWNER:-}" ]; then
    REGISTRY_OWNER="${CI_SCRATCH_OWNER,,}"
    [[ "${REGISTRY_OWNER}" =~ ^[A-Za-z0-9][A-Za-z0-9._-]*$ ]] || PRECONDITION="${PRECONDITION:-the scratch owner '${REGISTRY_OWNER}' (CI_SCRATCH_OWNER) is not valid}"
fi
REGISTRY="${REGISTRY_HOST}/${REGISTRY_OWNER}"
PUSH_USER="${REGISTRY_USER_NAME}"
PUSH_TOKEN_FILE="${TOKEN_FILE}"
PUSH_TOKEN_NAME="CI_REGISTRY_TOKEN"
if ! ${SCRATCH} && [ -n "${CI_IMAGE_REGISTRY:-}" ]; then
    REGISTRY="${CI_IMAGE_REGISTRY%/}"
    PUSH_USER="${CI_IMAGE_REGISTRY_USER:-push}"
    PUSH_TOKEN_FILE="${IMAGE_TOKEN_FILE}"
    PUSH_TOKEN_NAME="CI_IMAGE_REGISTRY_TOKEN"
    [[ "${REGISTRY}" =~ ^[a-z0-9.-]+(:[0-9]+)?(/[a-z0-9._-]+)+$ ]] || PRECONDITION="${PRECONDITION:-the image registry '${REGISTRY}' (CI_IMAGE_REGISTRY) is not host:port/path}"
fi
DISTRIBUTION="${CI_DEB_DISTRIBUTION:-bookworm}"
SERVER_URL="${CI_SERVER_URL:-http://${REGISTRY_HOST}}"
[ -n "${PUSH_TOKEN_FILE}" ] || PRECONDITION="${PRECONDITION:-${PUSH_TOKEN_NAME} is not set: nothing can be pushed (repository secret ${PUSH_TOKEN_NAME})}"

echo "Images: ${CI_IMAGES}"
echo "Commit ${COMMIT}, ref ${REF}, scratch=${SCRATCH}, run ${RUN_ID}"
echo "Registry ${REGISTRY} as ${PUSH_USER}, tag ${TAG:-<none>}, also ${ALSO_TAGS_TEXT:-<none>}"

# ---------------------------------------------------------------------------
# report and upload
# ---------------------------------------------------------------------------
export REPORT_DIR WORK_DIR RUN_ID COMMIT REF SCRATCH LOG_TAIL_LINES

write_report()
{
    python3 - <<'PY'
import json, os

env = os.environ
work = env["WORK_DIR"]

def tail(path, lines):
    try:
        with open(path, encoding="utf-8", errors="replace") as f:
            return "".join(f.readlines()[-lines:])
    except OSError:
        return ""

images = []
with open(os.path.join(work, "images.tsv"), encoding="utf-8") as f:
    for line in f:
        parts = line.rstrip("\n").split("\t")
        if len(parts) < 7:
            continue
        name, registry_name, tag, also, digest, status, secs = parts[:7]
        blocked_by = parts[7] if len(parts) > 7 else ""
        images.append({"blockedBy": [t for t in blocked_by.split(",") if t], "name": name, "registryName": registry_name, "tag": tag,
                       "alsoTags": [t for t in also.split(",") if t], "digest": digest, "status": status,
                       "seconds": int(secs), "logTail": tail(os.path.join(work, name + ".log"), int(env["LOG_TAIL_LINES"]))})

ok = bool(images) and all(i["status"] == "ok" for i in images)
report = {"schema": 1, "run": env.get("RUN_ID", ""), "commit": env.get("COMMIT", ""), "ref": env.get("REF", ""),
          "scratch": env.get("SCRATCH", "true") == "true", "status": "ok" if ok else "failed",
          "publishFailedTests": env.get("CI_PUBLISH_FAILED_TESTS", "") in ("true", "1"), "images": images}
with open(os.path.join(env["REPORT_DIR"], "images.json"), "w", encoding="utf-8") as f:
    json.dump(report, f, indent=2)
    f.write("\n")
PY
}

# Copies stdin to stdout line by line with the registry tokens replaced by '***', in case a tool prints one
redact_stream()
{
    REDACT_TOKEN_FILES="${TOKEN_FILE}:${IMAGE_TOKEN_FILE}" python3 -u -c '
import os, sys
secrets = []
for path in os.environ["REDACT_TOKEN_FILES"].split(":"):
    if path:
        with open(path, "rb") as f:
            secrets.append(f.read().strip())
out = sys.stdout.buffer
for line in sys.stdin.buffer:
    for secret in secrets:
        if len(secret) >= 4:
            line = line.replace(secret, b"***")
    out.write(line)
    out.flush()
'
}

# Replaces the token values in a log file by '***', in case a tool printed one
redact_log()
{
    REDACT_FILE="$1" REDACT_TOKEN_FILES="${TOKEN_FILE}:${IMAGE_TOKEN_FILE}" REDACT_REPORT_TOKEN="${REPORT_TOKEN}" python3 - <<'PY'
import os
path = os.environ["REDACT_FILE"]
secrets = [os.environ.get("REDACT_REPORT_TOKEN", "")]
for token_file in os.environ["REDACT_TOKEN_FILES"].split(":"):
    try:
        with open(token_file, encoding="utf-8", errors="replace") as f:
            secrets.append(f.read().strip())
    except OSError:
        pass
secrets = [s for s in secrets if len(s) >= 4]
if secrets:
    with open(path, encoding="utf-8", errors="replace") as f:
        text = f.read()
    changed = text
    for s in secrets:
        changed = changed.replace(s, "***")
    if changed != text:
        with open(path, "w", encoding="utf-8") as f:
            f.write(changed)
PY
}

# The report and the logs, as package ci-reports, version <run id>-images
upload_report()
{
    ci_upload_report "${CI_REPORT_UPLOAD_URL:-}" "${REPORT_TOKEN}" "${RUN_ID}-images" "${SECRET_DIR}" \
        "${REPORT_DIR}/images.json" "${REPORT_DIR}"/*.log.gz
}

# Writes the report, uploads it and exits: 0 when every image was pushed, 1 otherwise
finish()
{
    write_report || echo "WARNING: writing images.json failed"
    echo "Report: ${REPORT_DIR}/images.json"
    upload_report
    local failed
    failed="$(awk -F'\t' '$6 != "ok" { printf " %s", $1 }' "${WORK_DIR}/images.tsv")"
    if [ -n "${failed}" ] || [ ! -s "${WORK_DIR}/images.tsv" ]; then
        echo "Images: FAILED:${failed:- none built}"
        exit 1
    fi
    echo "Images: all pushed"
    exit 0
}

# Records one image: name registryName status seconds digest [failed tests]; the log is ${WORK_DIR}/<name>.log
record()
{
    local name="$1" registry_name="$2" status="$3" secs="$4" digest="$5" blocked_by="${6:-}"
    local log="${WORK_DIR}/${name}.log"
    touch "${log}"
    redact_log "${log}"
    gzip -c "${log}" > "${REPORT_DIR}/${name}.log.gz"
    printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "${name}" "${registry_name}" "${TAG}" "$(IFS=','; echo "${IMAGE_TAGS[*]:-}")" "${digest}" "${status}" "${secs}" "${blocked_by}" \
        >> "${WORK_DIR}/images.tsv"
}

# ---------------------------------------------------------------------------
# The images to build
# ---------------------------------------------------------------------------
SELECTION="${WORK_DIR}/selection.tsv"
CI_MATRIX_DIR="${MATRIX_DIR}" python3 -I - "${SCRIPTS_DIR}" > "${SELECTION}" <<'PY'
import json, os, sys
sys.path.insert(0, sys.argv[1])
import ci_image_plan as plan
try:
    words = [w.strip() for w in os.environ["CI_IMAGES"].split(",") if w.strip()]
    images = plan.select_images(plan.load_images(os.environ["CI_MATRIX_DIR"]), words)
except (OSError, ValueError) as error:
    sys.exit("ERROR: %s" % error)
for image in images:
    print("\t".join([image["name"], image["kind"], image.get("serviceEnv", "-"), image["repository"], image["builder"], image["registryName"], json.dumps(image)]))
PY
rc=$?
if [ ${rc} -ne 0 ]; then
    echo "Images: nothing built (images.json or CI_IMAGES rejected, see above)"
    finish
fi

mapfile -t ENTRIES < "${SELECTION}"

# Preconditions that fail every image alike
if [ -z "${PRECONDITION}" ]; then
    for entry in "${ENTRIES[@]}"; do
        IFS=$'\t' read -r name kind service_env registry_name builder plain_name entry_json <<< "${entry}"
        if [ "${builder}" = "buildkit" ] && ! command -v buildctl >/dev/null; then
            PRECONDITION="buildctl is not installed on this runner: images are built only on the image runner, whose init container provides the builder client (runner label of cihelpergen:Matrix:ImageRunnerLabel)"
            break
        fi
    done
fi
[ -f "${BUILD_IMAGE_SCRIPT}" ] || PRECONDITION="${PRECONDITION:-the image build script ${BUILD_IMAGE_SCRIPT} does not exist}"
if [ -n "${PRECONDITION}" ]; then
    echo "ERROR: ${PRECONDITION}"
    for entry in "${ENTRIES[@]}"; do
        IFS=$'\t' read -r name kind service_env registry_name builder plain_name entry_json <<< "${entry}"
        echo "Not built: ${PRECONDITION}" > "${WORK_DIR}/${name}.log"
        record "${name}" "${registry_name}" "failed" 0 ""
    done
    finish
fi

# package_entry <variable> <package>: the list a JSON object of the packages job holds for the package, comma separated
package_entry()
{
    VALUE="${!1:-}" python3 -I -c 'import json, os, sys
try:
    print(",".join(json.loads(os.environ["VALUE"] or "{}").get(sys.argv[1], [])))
except ValueError:
    pass' "$2"
}

# ---------------------------------------------------------------------------
# download_packages <package> <directory>: the packages the manifest of the packages job lists for the program
# ---------------------------------------------------------------------------
download_packages()
{
    FEED="${SERVER_URL%/}/api/packages/${REGISTRY_OWNER}/debian/pool/${DISTRIBUTION}/main" TOKEN_FILE="${TOKEN_FILE}" \
    MANIFEST="${CI_PACKAGE_MANIFEST:-}" python3 -I - "$1" "$2" <<'PY'
import json, os, re, sys, urllib.error, urllib.parse, urllib.request

package, directory = sys.argv[1:3]
try:
    packages = json.loads(os.environ["MANIFEST"] or "{}")[package]
except (ValueError, KeyError):
    sys.exit("the packages job reported no packages for %s (CI_PACKAGE_MANIFEST)" % package)
with open(os.environ["TOKEN_FILE"], encoding="utf-8") as f:
    headers = {"Authorization": "token " + f.read().strip()}
os.makedirs(directory, exist_ok=True)
for entry in packages:
    if not re.match(r"^[a-z0-9][a-z0-9+.-]+_[A-Za-z0-9.+~-]+$", entry):
        sys.exit("'%s' of the manifest is not <package>_<version>" % entry)
    name = entry + "_amd64.deb"
    url = os.environ["FEED"] + "/" + urllib.parse.quote(name, safe="~")
    try:
        with urllib.request.urlopen(urllib.request.Request(url, headers=headers), timeout=900) as response:
            data = response.read()
    except urllib.error.URLError as e:
        sys.exit("%s: %s" % (url, e))
    with open(os.path.join(directory, name), "wb") as f:
        f.write(data)
print("%s: %d packages downloaded" % (package, len(packages)))
PY
}

# ---------------------------------------------------------------------------
# build_dockerfile <images.json entry> <repository> <digest file>: builds an image of the kind 'dockerfile' and pushes it
# as ${TAG} and IMAGE_TAGS
# ---------------------------------------------------------------------------
build_dockerfile()
{
    ENTRY="$1" REPOSITORY="$2" DIGEST_OUT="$3" PUSH_USER="${PUSH_USER}" PUSH_TOKEN_FILE="${PUSH_TOKEN_FILE}" \
    TAGS="${TAG} ${IMAGE_TAGS[*]:-}" COMMIT="${COMMIT}" WORK="${SECRET_DIR}" python3 -I - <<'PY'
import base64, hashlib, json, os, re, subprocess, sys, urllib.error, urllib.request

env = os.environ
entry, repository = json.loads(env["ENTRY"]), env["REPOSITORY"]
host, _, path = repository.partition("/")
with open(env["PUSH_TOKEN_FILE"], encoding="utf-8") as f:
    auth = base64.b64encode(("%s:%s" % (env["PUSH_USER"], f.read().strip())).encode()).decode()
docker_config = os.path.join(env["WORK"], "dockerfile-auth")
os.makedirs(docker_config, mode=0o700, exist_ok=True)
with open(os.open(os.path.join(docker_config, "config.json"), os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600), "w") as f:
    json.dump({"auths": {host: {"auth": auth}}}, f)
metadata = os.path.join(env["WORK"], "dockerfile-metadata.json")

def build(source, build_args, names):
    command = ["buildctl", "build", "--progress=plain", "--frontend", "dockerfile.v0"] + source
    for key, value in sorted(build_args.items()):
        command += ["--opt", "build-arg:%s=%s" % (key, value)]
    command += ["--opt", "label:org.gucef.commit=" + env["COMMIT"], "--opt", "label:org.opencontainers.image.revision=" + env["COMMIT"],
                "--output", 'type=image,"name=%s",push=true,registry.insecure=true' % ",".join(names), "--metadata-file", metadata]
    print(" ".join(command), flush=True)
    if subprocess.run(command, env=dict(env, DOCKER_CONFIG=docker_config)).returncode != 0:
        sys.exit("the build failed")

def exists(name, tag):
    request = urllib.request.Request("http://%s/v2/%s/manifests/%s" % (host, name, tag), method="HEAD",
                                     headers={"Authorization": "Basic " + auth, "Accept": "application/vnd.oci.image.manifest.v1+json, application/vnd.oci.image.index.v1+json"})
    try:
        urllib.request.urlopen(request, timeout=30).close()
        return True
    except (urllib.error.URLError, OSError):
        return False

build_args = dict(entry.get("buildArgs", {}))
base = entry.get("base")
if base:
    # its tag names what it is made of: it is built once
    tag = hashlib.sha256(json.dumps(base, sort_keys=True).encode()).hexdigest()[:16]
    # web-deb-amd64 has the base web-base-deb-amd64
    base_path = re.sub(r"(-(deb|rpm)(-cxx[0-9]+)?-(amd64|arm64))$", r"-base\1", path)
    build_args["BASE"] = "%s/%s:%s" % (host, base_path, tag)
    if exists(base_path, tag):
        print("the base %s is in the registry" % build_args["BASE"])
    else:
        build(["--opt", "context=" + base["gitContext"], "--opt", "filename=" + base["dockerfile"]], base.get("buildArgs", {}), [build_args["BASE"]])
folder, name = os.path.split(entry["dockerfile"])
build(["--local", "context=" + entry["context"], "--local", "dockerfile=" + (folder or "."), "--opt", "filename=" + name],
      build_args, ["%s:%s" % (repository, tag) for tag in env["TAGS"].split()])
with open(metadata, encoding="utf-8") as f:
    digest = json.load(f)["containerimage.digest"]
with open(env["DIGEST_OUT"], "w", encoding="utf-8") as f:
    f.write(digest + "\n")
PY
}

# ---------------------------------------------------------------------------
# Build and push, one image after the other
# ---------------------------------------------------------------------------
for entry in "${ENTRIES[@]}"; do
    IFS=$'\t' read -r name kind service_env registry_name builder plain_name entry_json <<< "${entry}"
    log="${WORK_DIR}/${name}.log"
    digest_file="${WORK_DIR}/${name}.digest"
    : > "${log}"
    rm -f "${digest_file}"
    start=${SECONDS}
    echo "::group::${name}"
    rc=0
    image_name=""
    blocked_by=""
    held=false
    IMAGE_TAGS=( "${ALSO_TAGS[@]}" )
    if ! ${SCRATCH} && [ -n "${CI_IMAGE_REGISTRY:-}" ] && CI_IMAGE_REGISTRY_USER="${PUSH_USER}" CI_IMAGE_REGISTRY_TOKEN_FILE="${IMAGE_TOKEN_FILE}" \
        CI_MATRIX_DIR="${MATRIX_DIR}" python3 "${SCRIPTS_DIR}/ci_image_plan.py" --latest-is-newer "${name}" "${COMMIT}" 2>/dev/null; then
        echo "latest of ${name} is from a newer commit and stays" | tee -a "${log}"
        IMAGE_TAGS=()
    fi
    if [ "${kind}" = "dockerfile" ]; then
        :
    elif [ ! -f "${service_env}" ]; then
        echo "The service file ${service_env} of ${name} does not exist" | tee -a "${log}"
        rc=2
    else
        image_name="$(sed -n 's/^IMAGE_NAME=//p' "${service_env}" | tail -n 1 | tr -d '\r' | sed -e 's/^"\(.*\)"$/\1/' -e "s/^'\(.*\)'$/\1/")"
        if [ "${image_name##*/}" != "${plain_name}" ]; then
            echo "registryName '${plain_name}' of ${name} does not match IMAGE_NAME '${image_name}' of ${service_env}: build_image.sh pushes the last part of IMAGE_NAME" | tee -a "${log}"
            rc=2
        fi
    fi
    if [ ${rc} -eq 0 ] && [ "${kind}" = "deb" ]; then
        read -r target _ <<< "$(ci_env_value "${service_env}" IMAGE_TARGETS)"
        package="$(ci_package_name "${target}")"
        debs="${SECRET_DIR}/debs-${name}"
        blocked_by="$(package_entry CI_PACKAGE_BLOCKED "${package}")"
        if [ -n "${blocked_by}" ] && [ -z "$(package_entry CI_PACKAGE_MANIFEST "${package}")" ]; then
            echo "${name} is held back, these tests failed: ${blocked_by}" | tee -a "${log}"
            held=true
            rc=4
        else
            download_packages "${package}" "${debs}" 2>&1 | tee -a "${log}"
            rc=${PIPESTATUS[0]}
            [ ${rc} -eq 0 ] || echo "The packages of ${name} could not be downloaded. The packages job of the run uploads them" | tee -a "${log}"
        fi
    fi
    if [ ${rc} -eq 0 ] && [ "${kind}" = "dockerfile" ]; then
        build_dockerfile "${entry_json}" "${REGISTRY}/${registry_name}" "${digest_file}" < /dev/null 2>&1 | redact_stream | tee -a "${log}"
        rc=${PIPESTATUS[0]}
    elif [ ${rc} -eq 0 ]; then
        args=( --env "${service_env}" --builder "${builder}" --registry "${REGISTRY}" --image-name "${registry_name}" --push --tag "${TAG}" --label "org.gucef.commit=${COMMIT}" )
        for t in "${IMAGE_TAGS[@]}"; do
            args+=( --also-tag "${t}" )
        done
        args+=( --digest-file "${digest_file}" )
        if [ "${kind}" = "deb" ]; then
            # the package of the program first, then its dependencies
            for file in "${debs}/${package}_"*.deb "${debs}/"*.deb; do
                [[ " ${args[*]} " == *" ${file} "* ]] || args+=( --deb "${file}" )
            done
            args+=( --release "${DISTRIBUTION}" )
        else
            args+=( --dev-image "${REGISTRY}/github-gucef-dev-base-deb-amd64:latest" )
        fi
        echo "=== ${name}: build_image.sh ${args[*]}" | tee -a "${log}"
        # The child sees the registry token only as a file, the report token not at all
        (
            unset CI_REPORT_TOKEN CI_REPORT_TOKEN_FILE CI_REGISTRY_TOKEN_FILE CI_IMAGE_REGISTRY_TOKEN_FILE
            export REGISTRY_USER="${PUSH_USER}" REGISTRY_TOKEN_FILE="${PUSH_TOKEN_FILE}"
            bash "${BUILD_IMAGE_SCRIPT}" "${args[@]}"
        ) < /dev/null 2>&1 | redact_stream | tee -a "${log}"
        rc=${PIPESTATUS[0]}
    fi
    digest=""
    if [ ${rc} -eq 0 ]; then
        digest="$(head -n 1 "${digest_file}" 2>/dev/null | tr -d '[:space:]')"
        if ! [[ "${digest}" =~ ^sha256:[0-9a-f]{64}$ ]]; then
            echo "build_image.sh succeeded but wrote no valid digest to ${digest_file} ('${digest}')" | tee -a "${log}"
            digest=""
            rc=3
        fi
    fi
    echo "::endgroup::"
    status="ok"
    if ${held}; then
        status="blocked"
    elif [ ${rc} -ne 0 ]; then
        status="failed"
        echo "${name}: FAILED (exit code ${rc})" | tee -a "${log}"
    else
        echo "${name}: pushed ${REGISTRY}/${registry_name}:${TAG} ${digest}"
    fi
    record "${name}" "${registry_name}" "${status}" "$((SECONDS - start))" "${digest}" "${blocked_by}"
done
finish
