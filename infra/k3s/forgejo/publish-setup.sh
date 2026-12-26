#!/bin/bash
# Sets up where CI publishes its artifacts (Debian packages, RPM packages, Conan packages and container images) in the package registry of
# Forgejo. The owners, the teams and the tokens serve every package type; the Conan registry of an owner is
# <Forgejo>/api/packages/<owner>/conan, the RPM registry <Forgejo>/api/packages/<owner>/rpm[/<group>]:
#   - published branches: the owner of the mirror in repos.conf. Only the mirror gets the upload token, of the user
#     ci-publish, so a scratch build cannot write there.
#   - scratch builds: the private organization <CI owner>-scratch, written by the CI bot. A CronJob deletes its packages
#     after FORGEJO_CI_SCRATCH_RETENTION_HOURS (default 24).
# Run after sync-repos.sh and scratch-repo.sh (./setup.sh runs all three). Idempotent: tokens are made only when missing.
# The container images of the published branches go to the image registry of the cluster (../registry) when it is installed:
# the variables CI_IMAGE_REGISTRY and CI_IMAGE_REGISTRY_USER and the secret CI_IMAGE_REGISTRY_TOKEN of the mirror and of the
# repositories in FORGEJO_CI_IMAGE_REPOS. Without it they go to the container registry of Forgejo.
# Usage: ./publish-setup.sh [--image-registry]
#   --image-registry  only the settings of the image registry (../registry/install.sh runs this)

IMAGE_REGISTRY_ONLY=false
case "${1:-}" in
    --image-registry) IMAGE_REGISTRY_ONLY=true ;;
    "") ;;
    *) echo "Usage: $0 [--image-registry]" >&2; exit 2 ;;
esac
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/lib.sh"
fail() { fj_fail "$@"; }
source "${SCRIPT_DIR}/../common/registry.sh"
fj_default_kubeconfig
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="forgejo"
RELEASE="forgejo"

set -a
[ -f "${SCRIPT_DIR}/config.env" ] && source <(sed 's/\r//' "${SCRIPT_DIR}/config.env")
set +a
FORGEJO_HTTP_PORT="${FORGEJO_HTTP_PORT:-32001}"
ADMIN_USER="${FORGEJO_ADMIN_USER:-forgejo-admin}"
CI_OWNER="${FORGEJO_CI_OWNER:-ci}"
CI_REPO="${FORGEJO_CI_REPO:-GUCEF}"
BOT_USER="${FORGEJO_CI_BOT_USER:-ci-bot}"
PUBLISH_USER="${FORGEJO_CI_PUBLISH_USER:-ci-publish}"
SCRATCH_OWNER="${CI_OWNER}-scratch"
RETENTION_HOURS="${FORGEJO_CI_SCRATCH_RETENTION_HOURS:-24}"
[[ "${RETENTION_HOURS}" =~ ^[0-9]+$ ]] || fj_fail "FORGEJO_CI_SCRATCH_RETENTION_HOURS is not a number of hours."

MIRROR_PATH="${FORGEJO_CI_MIRROR:-}"
if [ -z "${MIRROR_PATH}" ] && [ -f "${SCRIPT_DIR}/repos.conf" ]; then
    MIRROR_PATH=$(sed 's/\r//' "${SCRIPT_DIR}/repos.conf" | awk -v repo="${CI_REPO}" '$1 !~ /^#/ && $2 == repo && $3 == "pull" { print $1 "/" $2; exit }')
fi

${KC} -n ${NAMESPACE} get deploy ${RELEASE} >/dev/null 2>&1 || fj_fail "Forgejo is not installed." "Run ./setup.sh."
fj() { ${KC} -n ${NAMESPACE} exec deploy/${RELEASE} -c forgejo -- forgejo "$@"; }
new_token() { fj admin user generate-access-token --username "$1" --token-name "$2-$(date +%s)" --scopes "$3" --raw 2>/dev/null | tail -n 1 | tr -d '\r\n '; }

WORK="$(mktemp -d)" || exit 1
# a free local port, chosen by kubectl: it prints "Forwarding from 127.0.0.1:<port> -> ..."
${KC} -n ${NAMESPACE} port-forward --address 127.0.0.1 svc/${RELEASE}-http :${FORGEJO_HTTP_PORT} > "${WORK}/port-forward.log" 2>&1 &
PF_PID=$!
API=""
trap '[ -z "${API}" ] || [ -z "${TOKEN_NAME:-}" ] || fj_delete_admin_token "${API}" "${TOKEN_NAME}"; kill ${PF_PID} 2>/dev/null; rm -rf "${WORK}"' EXIT
LOCAL_PORT=""
for _ in $(seq 1 40); do
    LOCAL_PORT=$(sed -nE 's/^Forwarding from 127\.0\.0\.1:([0-9]+) .*/\1/p' "${WORK}/port-forward.log" | head -n 1)
    [ -n "${LOCAL_PORT}" ] || ! kill -0 ${PF_PID} 2>/dev/null || { sleep 0.5; continue; }
    break
done
[ -n "${LOCAL_PORT}" ] || fj_fail "The port forward to Forgejo did not start." "$(head -c 300 "${WORK}/port-forward.log")"
API="http://127.0.0.1:${LOCAL_PORT}/api/v1"
for _ in $(seq 1 20); do
    curl -s -o /dev/null "${API}/version" && break
    sleep 1
done
# the admin token of this run, once its deletion at exit can reach the API
TOKEN_NAME="publish-setup-$(date +%s)"
TOKEN=$(fj admin user generate-access-token --username "${ADMIN_USER}" --token-name "${TOKEN_NAME}" --scopes all --raw 2>/dev/null | tail -n 1 | tr -d '\r\n ')
[ -n "${TOKEN}" ] || fj_fail "Could not generate an admin API token."
( umask 077 && printf 'Authorization: token %s\n' "${TOKEN}" > "${WORK}/header" )

# req METHOD PATH [JSON]: sets CODE; the response is in ${WORK}/body. The JSON goes to curl on stdin.
req()
{
    if [ -n "${3:-}" ]; then
        CODE=$(printf '%s' "$3" | curl -s -o "${WORK}/body" -w '%{http_code}' -H @"${WORK}/header" -H "Content-Type: application/json" -X "$1" --data-binary @- "${API}$2")
    else
        CODE=$(curl -s -o "${WORK}/body" -w '%{http_code}' -H @"${WORK}/header" -X "$1" "${API}$2")
    fi
}
expect() { case " $2 " in *" ${CODE} "*) ;; *) fj_fail "$1 failed (HTTP ${CODE})." "$(head -c 300 "${WORK}/body")" ;; esac; }

ensure_user()
{
    req GET "/users/$1"
    [ "${CODE}" = "200" ] && return
    local pass
    pass="$(openssl rand -base64 48 | tr -dc 'A-Za-z0-9' | head -c 32)Aa1!"
    req POST "/admin/users" "{\"username\":\"$1\",\"email\":\"$1@localhost.localdomain\",\"password\":\"${pass}\",\"must_change_password\":false}"
    expect "Creating the user $1" 201
    echo "User $1: created"
}

# ensure_team ORG TEAM read|write MEMBER: a team that has this right on the packages of the organization
ensure_team()
{
    local id
    req GET "/orgs/$1/teams?limit=50"
    expect "Listing the teams of $1" 200
    id=$(python3 -I -c 'import json,sys; print(next((t["id"] for t in json.load(open(sys.argv[1])) if t["name"] == sys.argv[2]), ""))' "${WORK}/body" "$2")
    if [ -z "${id}" ]; then
        req POST "/orgs/$1/teams" "{\"name\":\"$2\",\"permission\":\"$3\",\"units\":[\"repo.packages\"],\"includes_all_repositories\":false}"
        expect "Creating the team $2 of $1" 201
        id=$(python3 -I -c 'import json,sys; print(json.load(open(sys.argv[1]))["id"])' "${WORK}/body")
        echo "Team $1/$2: created ($3 on packages)"
    fi
    req PUT "/teams/${id}/members/$4"
    expect "Adding $4 to the team $2 of $1" 204
}

# has_secret REPO NAME
has_secret()
{
    req GET "/repos/$1/actions/secrets?limit=50"
    expect "Listing the secrets of $1" 200
    grep -q "\"$2\"" "${WORK}/body"
}

set_secret()
{
    req PUT "/repos/$1/actions/secrets/$2" "{\"data\":\"$3\"}"
    expect "Setting the secret $2 of $1" "201 204"
}

set_variable()
{
    req POST "/repos/$1/actions/variables/$2" "{\"value\":\"$3\"}"
    case "${CODE}" in
        201|204) ;;
        *) req PUT "/repos/$1/actions/variables/$2" "{\"value\":\"$3\"}"
           expect "Setting the variable $2 of $1" "201 204" ;;
    esac
}

# ---------------------------------------------------------------------------
# The image registry of the cluster
# ---------------------------------------------------------------------------
# The jobs reach it by the name of its service: the runner pod of the image builds resolves the names of the cluster only
image_registry_settings()
{
    local repo port prefix password
    port="$(registry_value "${REGISTRY_KIT_DIR}/installed.env" REGISTRY_PORT)"
    prefix="$(registry_value "${REGISTRY_KIT_DIR}/installed.env" REGISTRY_PREFIX)"
    password="$(registry_value "${REGISTRY_KIT_DIR}/secrets.env" REGISTRY_PUSH_PASSWORD)"
    [ -n "${port}" ] && [ -n "${prefix}" ] && [ -n "${password}" ] || fj_fail "The image registry is not installed." "Run ../registry/install.sh."
    [ -n "${MIRROR_PATH}${FORGEJO_CI_IMAGE_REPOS:-}" ] || echo "No mirror of ${CI_REPO} in repos.conf and no FORGEJO_CI_IMAGE_REPOS: no repository pushes to the image registry."
    for repo in ${MIRROR_PATH} ${FORGEJO_CI_IMAGE_REPOS:-}; do
        [[ "${repo}" =~ ^[A-Za-z0-9._-]+/[A-Za-z0-9._-]+$ ]] || fj_fail "FORGEJO_CI_IMAGE_REPOS: '${repo}' is not <owner>/<repository>."
        req GET "/repos/${repo}"
        expect "Looking up the repository ${repo}" 200
        set_variable "${repo}" CI_IMAGE_REGISTRY "registry.registry.svc.cluster.local:${port}/${prefix}"
        set_variable "${repo}" CI_IMAGE_REGISTRY_USER push
        set_secret "${repo}" CI_IMAGE_REGISTRY_TOKEN "${password}"
        echo "Images of ${repo} go to the image registry of the cluster"
    done
}
if ${IMAGE_REGISTRY_ONLY}; then
    image_registry_settings
    exit 0
fi

# ---------------------------------------------------------------------------
# Scratch packages
# ---------------------------------------------------------------------------
req GET "/users/${BOT_USER}"
[ "${CODE}" = "200" ] || fj_fail "The CI bot ${BOT_USER} does not exist." "Run ./scratch-repo.sh first."
req GET "/orgs/${SCRATCH_OWNER}"
if [ "${CODE}" != "200" ]; then
    req POST "/orgs" "{\"username\":\"${SCRATCH_OWNER}\",\"visibility\":\"private\"}"
    expect "Creating the organization ${SCRATCH_OWNER}" 201
    echo "Organization ${SCRATCH_OWNER}: created (private)"
fi
ensure_team "${SCRATCH_OWNER}" publishers write "${BOT_USER}"
echo "Scratch builds publish to ${SCRATCH_OWNER}"

if ! ${KC} -n ${NAMESPACE} get secret package-retention-token >/dev/null 2>&1; then
    VALUE=$(new_token "${BOT_USER}" package-retention write:package)
    [ -n "${VALUE}" ] || fj_fail "Could not make the token of the retention job."
    printf '%s' "${VALUE}" | ${KC} -n ${NAMESPACE} create secret generic package-retention-token --from-file=token=/dev/stdin >/dev/null || exit 1
fi
${KC} -n ${NAMESPACE} create configmap package-retention --from-file=purge.py="${SCRIPT_DIR}/package-retention/purge.py" \
    --dry-run=client -o yaml | ${KC} apply -f - >/dev/null || exit 1
sed -e "s/__HTTP_PORT__/${FORGEJO_HTTP_PORT}/" -e "s/__SCRATCH_OWNER__/${SCRATCH_OWNER}/" -e "s/__MAX_AGE_HOURS__/${RETENTION_HOURS}/" \
    "${SCRIPT_DIR}/package-retention/cronjob.yaml.tmpl" | ${KC} apply -f - >/dev/null || exit 1
echo "Packages of ${SCRATCH_OWNER} (Debian, RPM, Conan and generic ones) are deleted after ${RETENTION_HOURS} hours"
echo "Conan registry of the scratch builds: http://<forgejo>:${FORGEJO_HTTP_PORT}/api/packages/${SCRATCH_OWNER}/conan"
echo "RPM registry of the scratch builds: http://<forgejo>:${FORGEJO_HTTP_PORT}/api/packages/${SCRATCH_OWNER}/rpm"

# ---------------------------------------------------------------------------
# Published packages
# ---------------------------------------------------------------------------
if [ -z "${MIRROR_PATH}" ]; then
    echo "No mirror of ${CI_REPO} in repos.conf: nothing is published outside the scratch builds."
    exit 0
fi
MIRROR_OWNER="${MIRROR_PATH%%/*}"
req GET "/repos/${MIRROR_PATH}"
expect "Looking up the mirror ${MIRROR_PATH} (sync-repos.sh makes it)" 200
req GET "/orgs/${MIRROR_OWNER}"
if [ "${CODE}" != "200" ]; then
    echo "WARNING: ${MIRROR_OWNER} is not an organization, so no other user can publish its packages. Mark the mirror public in repos.conf under an organization."
    exit 0
fi
ensure_user "${PUBLISH_USER}"
ensure_team "${MIRROR_OWNER}" package-publishers write "${PUBLISH_USER}"
if ! has_secret "${MIRROR_PATH}" CI_REGISTRY_TOKEN; then
    VALUE=$(new_token "${PUBLISH_USER}" ci-registry write:package)
    [ -n "${VALUE}" ] || fj_fail "Could not make the token of ${PUBLISH_USER}."
    set_secret "${MIRROR_PATH}" CI_REGISTRY_TOKEN "${VALUE}"
    echo "Repository ${MIRROR_PATH}: secret CI_REGISTRY_TOKEN set (package token of ${PUBLISH_USER})"
fi
set_variable "${MIRROR_PATH}" CI_REGISTRY_USER "${PUBLISH_USER}"
set_variable "${MIRROR_PATH}" CI_PUBLISH_PACKAGES "${FORGEJO_CI_PUBLISH_PACKAGES:-all}"
set_variable "${MIRROR_PATH}" CI_PUBLISH_FAILED_TESTS "${FORGEJO_CI_PUBLISH_FAILED_TESTS:-false}"
echo "Builds of ${MIRROR_PATH} publish to ${MIRROR_OWNER}"
echo "Conan registry of ${MIRROR_OWNER}: http://<forgejo>:${FORGEJO_HTTP_PORT}/api/packages/${MIRROR_OWNER}/conan (user ${PUBLISH_USER}, the token is the secret CI_REGISTRY_TOKEN)"
echo "RPM registry of ${MIRROR_OWNER}: http://<forgejo>:${FORGEJO_HTTP_PORT}/api/packages/${MIRROR_OWNER}/rpm (the same token)"
! registry_installed || image_registry_settings
