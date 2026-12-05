#!/bin/bash
# Sets up the writable CI scratch repository on Forgejo, or prunes old scratch branches from it.
# Idempotent: what exists is left alone.
#
# Usage:
#   ./scratch-repo.sh [--dry-run] [--seed <git url or local repository>] [--report-token] [--gateway-token FILE]
#                     [--registry-token FILE] [--rotate]
#   ./scratch-repo.sh [--dry-run] --prune [DAYS]
#
# Setup creates, when missing:
#   - the bot user FORGEJO_CI_BOT_USER (default ci-bot). Its random password is stored as FORGEJO_CI_BOT_PASSWORD in
#     secrets.env and in ~/.config/gucef-k3s/forgejo-secrets.env, the same places as the other Forgejo passwords.
#   - the owner FORGEJO_CI_OWNER (default ci) as a private organization, unless a user or organization of that name exists.
#   - the private repository FORGEJO_CI_OWNER/FORGEJO_CI_REPO (default ci/GUCEF), a normal writable repository next to
#     the pull mirror of the published repository.
#   - Actions enabled on it, and the bot user as collaborator with write access.
#   - its default branch scratch-home, which holds no workflows: it builds what is submitted and nothing on a schedule.
#   - the bot user as collaborator with read access of the mirror, when there is one: FORGEJO_CI_MIRROR, default the
#     pull mirror of that name in repos.conf.
#   - the team publishers of the owner (permission write, all repositories, units repo.code, repo.releases,
#     repo.packages) with the bot user as member: Forgejo gives the packages of an organization (the container images)
#     to its team members only. When that fails it is a warning, repeated by the token options below.
# --seed <source>   pushes all branches and tags of the source (a git URL, or a local repository) into the scratch
#                   repository, once: only while it is empty. Actions are off during the push, so the push to the
#                   default branch starts no CI run.
# --report-token    gives the bot user a new access token for the package registry (scope write:package, older
#                   tokens of this script are deleted) and stores it as the Actions secrets CI_REPORT_TOKEN and
#                   CI_REGISTRY_TOKEN of the scratch repository (one token, two names): the matrix cells upload their
#                   reports with it to the packages of the bot user, the image job pushes the images with it. The mirror
#                   gets it as CI_REPORT_TOKEN. Done without the option when one of them has no CI_REPORT_TOKEN.
# --gateway-token FILE  gives the bot user an access token for the CI gateway (gucefMcpCi --mode gateway) and writes it
#                   to FILE, mode 0600, in a directory that exists. Scopes: write:repository (push and delete scratch
#                   branches, dispatch and cancel runs), read:package and write:package (read and delete the report
#                   packages of the bot user). Nothing is done when FILE exists and is not empty.
# --registry-token FILE  gives the bot user an access token with the single scope read:package and writes it to FILE,
#                   mode 0600, in a directory that exists: the pull token of the nodes for the container registry
#                   (registry/setup-node.sh --token-file FILE). Nothing is done when FILE exists and is not empty.
# --rotate          with --gateway-token or --registry-token: also when FILE exists, a new token is made and written, and
#                   then the earlier tokens of that option (named ci-gateway-* or ci-registry-*) are deleted. Without it
#                   earlier ones stay valid. A rotated registry token must be written to every node again
#                   (registry/setup-node.sh), or the nodes can no longer pull.
# --prune [DAYS]    deletes branches scratch/* whose head commit is older than DAYS days (default FORGEJO_CI_PRUNE_DAYS,
#                   else 14).
# --dry-run         prints the planned API calls and git commands and changes nothing: no cluster, no token, no network.
#
# Settings (config.env): FORGEJO_CI_OWNER, FORGEJO_CI_REPO, FORGEJO_CI_MIRROR, FORGEJO_CI_BOT_USER, FORGEJO_CI_BOT_EMAIL,
# FORGEJO_CI_PRUNE_DAYS, FORGEJO_HTTP_PORT, FORGEJO_ADMIN_USER. Needs kubectl access to the cluster, curl, git, python3.
# Passwords and tokens are never printed and never passed on a command line.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# Request bodies are piped into req, which must set CODE and BODY in this shell: run the last command of a
# pipeline in the current shell (pipes, so a body with a password never lands in a temporary file)
shopt -s lastpipe
source "${SCRIPT_DIR}/lib.sh"
fj_default_kubeconfig
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="forgejo"
RELEASE="forgejo"
SECRETS_FILE="${SCRIPT_DIR}/secrets.env"
SECRETS_COPY="${HOME}/.config/gucef-k3s/forgejo-secrets.env"

DRY_RUN=false
SEED=""
REPORT_TOKEN=false
GATEWAY_TOKEN_FILE=""
REGISTRY_TOKEN_FILE=""
ROTATE=false
PRUNE=false
PRUNE_DAYS=""
usage()
{
    echo "Usage: $0 [--dry-run] [--seed <git url or local repository>] [--report-token] [--gateway-token FILE] [--registry-token FILE] [--rotate]"
    echo "       $0 [--dry-run] --prune [DAYS]"
    exit 2
}
while [ $# -gt 0 ]; do
    case "$1" in
        --dry-run) DRY_RUN=true ;;
        --seed) [ -n "$2" ] || usage; SEED="$2"; shift ;;
        --report-token) REPORT_TOKEN=true ;;
        --gateway-token) [ -n "$2" ] || usage; GATEWAY_TOKEN_FILE="$2"; shift ;;
        --registry-token) [ -n "$2" ] || usage; REGISTRY_TOKEN_FILE="$2"; shift ;;
        --rotate) ROTATE=true ;;
        --prune)
            PRUNE=true
            if [[ "$2" =~ ^[0-9]+$ ]]; then PRUNE_DAYS="$2"; shift; fi
            ;;
        -h|--help) usage ;;
        *) echo "Unknown argument: $1"; usage ;;
    esac
    shift
done
if ${PRUNE} && { [ -n "${SEED}" ] || ${REPORT_TOKEN} || [ -n "${GATEWAY_TOKEN_FILE}" ] || [ -n "${REGISTRY_TOKEN_FILE}" ]; }; then
    echo "--prune cannot be combined with --seed, --report-token, --gateway-token or --registry-token"
    usage
fi
if ${ROTATE} && [ -z "${GATEWAY_TOKEN_FILE}" ] && [ -z "${REGISTRY_TOKEN_FILE}" ]; then
    echo "--rotate needs --gateway-token FILE or --registry-token FILE"
    usage
fi
if [ -n "${GATEWAY_TOKEN_FILE}" ] && [ -n "${REGISTRY_TOKEN_FILE}" ] && [ "${GATEWAY_TOKEN_FILE}" = "${REGISTRY_TOKEN_FILE}" ]; then
    echo "--gateway-token and --registry-token need two different files"
    usage
fi
for TOKEN_FILE in "${GATEWAY_TOKEN_FILE}" "${REGISTRY_TOKEN_FILE}"; do
    if [ -n "${TOKEN_FILE}" ] && [ ! -d "$(dirname "${TOKEN_FILE}")" ]; then
        echo "The directory of ${TOKEN_FILE} does not exist."
        exit 1
    fi
done

set -a
[ -f "${SCRIPT_DIR}/config.env" ] && source <(sed 's/\r//' "${SCRIPT_DIR}/config.env")
[ -f "${SECRETS_FILE}" ] && source <(sed 's/\r//' "${SECRETS_FILE}")
set +a
# Without secrets.env the bot password lives in the user-profile copy only
if [ -z "${FORGEJO_CI_BOT_PASSWORD:-}" ] && [ -f "${SECRETS_COPY}" ]; then
    FORGEJO_CI_BOT_PASSWORD=$(sed -n 's/\r$//; s/^FORGEJO_CI_BOT_PASSWORD=//p' "${SECRETS_COPY}" | tail -n 1)
fi
FORGEJO_HTTP_PORT="${FORGEJO_HTTP_PORT:-32001}"
ADMIN_USER="${FORGEJO_ADMIN_USER:-forgejo-admin}"
CI_OWNER="${FORGEJO_CI_OWNER:-ci}"
CI_REPO="${FORGEJO_CI_REPO:-GUCEF}"
BOT_USER="${FORGEJO_CI_BOT_USER:-ci-bot}"
BOT_EMAIL="${FORGEJO_CI_BOT_EMAIL:-${BOT_USER}@localhost.localdomain}"
PRUNE_DAYS="${PRUNE_DAYS:-${FORGEJO_CI_PRUNE_DAYS:-14}}"
REPO_PATH="${CI_OWNER}/${CI_REPO}"
# the replica of the published repository (sync-repos.sh), which the self hosted runners build: the one repos.conf pulls
MIRROR_PATH="${FORGEJO_CI_MIRROR:-}"
if [ -z "${MIRROR_PATH}" ] && [ -f "${SCRIPT_DIR}/repos.conf" ]; then
    MIRROR_PATH=$(sed 's/\r//' "${SCRIPT_DIR}/repos.conf" | awk -v repo="${CI_REPO}" '$1 !~ /^#/ && $2 == repo && $3 == "pull" { print $1 "/" $2; exit }')
fi
MIRROR_PATH="${MIRROR_PATH:-${ADMIN_USER}/${CI_REPO}}"

for tool in curl git python3; do
    command -v "${tool}" >/dev/null 2>&1 || fj_fail "${tool} is not installed."
done

# Private working directory: header files with credentials, the seed clone. Removed on exit.
WORK="$(mktemp -d "${TMPDIR:-/var/tmp}/scratch-repo.XXXXXX")" || fj_fail "Cannot create a temporary directory."
chmod 700 "${WORK}"
ADMIN_HEADER="${WORK}/admin.header"
BOT_HEADER="${WORK}/bot.header"
PF_PID=""
ADMIN_TOKEN_NAME="scratch-repo-$(date +%s)"
cleanup()
{
    # The admin token of this run is deleted again (needs the admin password, basic auth only)
    if ! ${DRY_RUN} && [ -f "${ADMIN_HEADER}" ] && [ -n "${API:-}" ]; then
        fj_delete_admin_token "${API}" "${ADMIN_TOKEN_NAME}"
    fi
    [ -n "${PF_PID}" ] && kill "${PF_PID}" 2>/dev/null
    rm -rf "${WORK}"
}
trap cleanup EXIT

random_password()
{
    openssl rand -base64 64 | tr -dc 'A-Za-z0-9' | head -c 32
}

# ---------------------------------------------------------------------------
# API helpers. req METHOD PATH [HEADER_FILE] [DESCRIPTION]: the request body, if any, comes from stdin.
# Sets CODE (HTTP status) and BODY (response file). In dry-run mode the call is printed and CODE is 000.
# ---------------------------------------------------------------------------
RESP="${WORK}/response.json"
req()
{
    local method="$1" path="$2" header="${3:-${ADMIN_HEADER}}" description="${4:-}"
    BODY="${RESP}"
    : > "${RESP}"
    if ${DRY_RUN}; then
        printf 'DRY-RUN: %-6s /api/v1%s%s\n' "${method}" "${path}" "${description:+   (${description})}"
        # The body is consumed unseen: it can hold a password or a token
        [ "${method}" = "GET" ] || [ "${method}" = "DELETE" ] || cat > /dev/null
        CODE="000"
        return 0
    fi
    if [ "${method}" = "GET" ] || [ "${method}" = "DELETE" ]; then
        CODE=$(curl -s -o "${RESP}" -w '%{http_code}' -H @"${header}" -X "${method}" "${API}${path}" < /dev/null)
    else
        CODE=$(curl -s -o "${RESP}" -w '%{http_code}' -H @"${header}" -H "Content-Type: application/json" \
                    -X "${method}" --data-binary @- "${API}${path}")
    fi
}
# Body helpers: JSON built with python3 from arguments that hold no secrets, or from the environment for secrets
json_body()
{
    python3 -c 'import json,sys; a=sys.argv[1:]; print(json.dumps({a[i]: json.loads(a[i+1]) for i in range(0, len(a), 2)}))' "$@"
}
json_field()
{
    python3 -c 'import json,sys
try:
    v = json.load(open(sys.argv[1]))
    for k in sys.argv[2:]:
        v = v[k]
    print(json.dumps(v) if isinstance(v, (dict, list, bool)) or v is None else v)
except Exception:
    pass' "${BODY}" "$@"
}
expect()
{
    local what="$1"; shift
    ${DRY_RUN} && return 0
    local c
    for c in "$@"; do [ "${CODE}" = "${c}" ] && return 0; done
    fj_fail "${what} returned HTTP ${CODE}." "$(head -c 300 "${BODY}" 2>/dev/null)"
}

# ---------------------------------------------------------------------------
# Connection: admin token and a port-forward, as sync-repos.sh
# ---------------------------------------------------------------------------
LOCAL_PORT=13002
API="http://127.0.0.1:${LOCAL_PORT}/api/v1"
GIT_BASE="http://127.0.0.1:${LOCAL_PORT}"
if ${DRY_RUN}; then
    echo "DRY-RUN: no cluster access. Planned for ${REPO_PATH} (bot ${BOT_USER}) through a port-forward to svc/${RELEASE}-http:${FORGEJO_HTTP_PORT}:"
    echo "DRY-RUN: forgejo admin user generate-access-token --username ${ADMIN_USER} --token-name ${ADMIN_TOKEN_NAME} --scopes all (in the forgejo pod)"
else
    ${KC} -n ${NAMESPACE} get deploy ${RELEASE} >/dev/null 2>&1 || fj_fail "Forgejo is not installed." "Run ./setup.sh first."
    ADMIN_TOKEN=$(${KC} -n ${NAMESPACE} exec deploy/${RELEASE} -c forgejo -- forgejo admin user generate-access-token \
        --username "${ADMIN_USER}" --token-name "${ADMIN_TOKEN_NAME}" --scopes all --raw 2>/dev/null | tail -n 1 | tr -d '\r\n ')
    [ -n "${ADMIN_TOKEN}" ] || fj_fail "Could not generate an admin API token."
    ( umask 077 && printf 'Authorization: token %s\n' "${ADMIN_TOKEN}" > "${ADMIN_HEADER}" )
    ${KC} -n ${NAMESPACE} port-forward svc/${RELEASE}-http ${LOCAL_PORT}:${FORGEJO_HTTP_PORT} >/dev/null 2>&1 &
    PF_PID=$!
    for _ in $(seq 1 20); do
        curl -s -o /dev/null "${API}/version" && break
        sleep 1
    done
    curl -s -o /dev/null "${API}/version" || fj_fail "The port-forward to Forgejo did not come up."
fi

# ---------------------------------------------------------------------------
# Prune mode
# ---------------------------------------------------------------------------
if ${PRUNE}; then
    echo "Pruning scratch/* branches of ${REPO_PATH} older than ${PRUNE_DAYS} days"
    CUTOFF=$(( $(date +%s) - PRUNE_DAYS * 86400 ))
    : > "${WORK}/prune.txt"
    PAGE=1
    while :; do
        req GET "/repos/${REPO_PATH}/branches?page=${PAGE}&limit=50" "" "list branches, page by page"
        ${DRY_RUN} && break
        expect "Listing the branches" 200
        COUNT=$(python3 -c 'import json,sys; print(len(json.load(open(sys.argv[1]))))' "${BODY}")
        python3 - "${BODY}" "${CUTOFF}" >> "${WORK}/prune.txt" <<'PY'
import json, sys
from datetime import datetime
cutoff = int(sys.argv[2])
for b in json.load(open(sys.argv[1])):
    name = b.get("name", "")
    stamp = (b.get("commit") or {}).get("timestamp", "")
    if not name.startswith("scratch/") or not stamp:
        continue
    try:
        when = datetime.fromisoformat(stamp.replace("Z", "+00:00")).timestamp()
    except ValueError:
        continue
    if when < cutoff:
        print(name)
PY
        [ "${COUNT}" -lt 50 ] && break
        PAGE=$((PAGE + 1))
    done
    if ${DRY_RUN}; then
        echo "DRY-RUN: DELETE /api/v1/repos/${REPO_PATH}/branches/<name>   (each scratch/* branch whose head commit is older than ${PRUNE_DAYS} days)"
        exit 0
    fi
    DELETED=0; FAILED=0
    while read -r BRANCH; do
        [ -n "${BRANCH}" ] || continue
        ENCODED=$(python3 -c 'import sys,urllib.parse; print(urllib.parse.quote(sys.argv[1], safe="/"))' "${BRANCH}")
        req DELETE "/repos/${REPO_PATH}/branches/${ENCODED}"
        if [ "${CODE}" = "204" ]; then
            echo "  deleted ${BRANCH}"; DELETED=$((DELETED + 1))
        else
            echo "  deleting ${BRANCH} failed (HTTP ${CODE})"; FAILED=1
        fi
    done < "${WORK}/prune.txt"
    echo "Pruned ${DELETED} branch(es)."
    exit ${FAILED}
fi

# ---------------------------------------------------------------------------
# Bot user
# ---------------------------------------------------------------------------
store_bot_password()
{
    # Appends the password to secrets.env and to the user-profile copy, keeping both owner-only.
    # A missing secrets.env is not created: create-sealed-secret.sh would take it for a complete one.
    local file
    for file in "${SECRETS_FILE}" "${SECRETS_COPY}"; do
        if [ "${file}" = "${SECRETS_FILE}" ] && [ ! -f "${file}" ]; then
            echo "Note: ${SECRETS_FILE} does not exist, the bot password is stored in ${SECRETS_COPY} only"
            continue
        fi
        if [ "${file}" = "${SECRETS_COPY}" ]; then
            mkdir -p "$(dirname "${file}")" && chmod 700 "$(dirname "${file}")"
        fi
        ( umask 077 && touch "${file}" )
        if grep -q '^FORGEJO_CI_BOT_PASSWORD=' "${file}" 2>/dev/null; then
            sed -i "s|^FORGEJO_CI_BOT_PASSWORD=.*|FORGEJO_CI_BOT_PASSWORD=${FORGEJO_CI_BOT_PASSWORD}|" "${file}"
        else
            printf '\n# Password of the Forgejo CI bot user %s (scratch-repo.sh)\nFORGEJO_CI_BOT_PASSWORD=%s\n' \
                "${BOT_USER}" "${FORGEJO_CI_BOT_PASSWORD}" >> "${file}"
        fi
        chmod 600 "${file}"
    done
}

req GET "/users/${BOT_USER}" "" "does the bot user exist?"
if [ "${CODE}" = "200" ]; then
    echo "User ${BOT_USER}: exists"
    if [ -z "${FORGEJO_CI_BOT_PASSWORD}" ]; then
        # The password is not stored here: set a new one so this machine can act as the bot
        FORGEJO_CI_BOT_PASSWORD=$(random_password)
        store_bot_password
        P="${FORGEJO_CI_BOT_PASSWORD}" python3 -c 'import json,os,sys; print(json.dumps({"login_name": sys.argv[1], "source_id": 0, "password": os.environ["P"], "must_change_password": False}))' \
            "${BOT_USER}" | req PATCH "/admin/users/${BOT_USER}"
        expect "Setting the password of ${BOT_USER}" 200
        echo "User ${BOT_USER}: no stored password, a new one was set and stored as FORGEJO_CI_BOT_PASSWORD"
    fi
elif [ "${CODE}" = "404" ] || ${DRY_RUN}; then
    if ${DRY_RUN}; then
        echo "DRY-RUN: generate a random password, store FORGEJO_CI_BOT_PASSWORD in ${SECRETS_FILE} and ${SECRETS_COPY} (only when not stored yet)"
    elif [ -z "${FORGEJO_CI_BOT_PASSWORD}" ]; then
        FORGEJO_CI_BOT_PASSWORD=$(random_password)
        store_bot_password
    fi
    P="${FORGEJO_CI_BOT_PASSWORD}" python3 -c 'import json,os,sys; print(json.dumps({"username": sys.argv[1], "email": sys.argv[2], "password": os.environ.get("P", ""), "must_change_password": False, "send_notify": False, "visibility": "private"}))' \
        "${BOT_USER}" "${BOT_EMAIL}" | req POST "/admin/users" "" "create user ${BOT_USER}, body with the password from stdin"
    expect "Creating user ${BOT_USER}" 201
    ${DRY_RUN} || echo "User ${BOT_USER}: created, password stored as FORGEJO_CI_BOT_PASSWORD"
else
    fj_fail "Looking up user ${BOT_USER} returned HTTP ${CODE}."
fi
if ! ${DRY_RUN}; then
    ( umask 077 && printf 'Authorization: Basic %s\n' "$(printf '%s:%s' "${BOT_USER}" "${FORGEJO_CI_BOT_PASSWORD}" | base64 -w0)" > "${BOT_HEADER}" )
fi

# ---------------------------------------------------------------------------
# Owner and repository
# ---------------------------------------------------------------------------
OWNER_IS_ORG=true
req GET "/users/${CI_OWNER}" "" "does the owner exist (user or organization)?"
if [ "${CODE}" = "200" ]; then
    req GET "/orgs/${CI_OWNER}"
    [ "${CODE}" = "200" ] || OWNER_IS_ORG=false
    echo "Owner ${CI_OWNER}: exists ($(${OWNER_IS_ORG} && echo organization || echo user))"
elif [ "${CODE}" = "404" ] || ${DRY_RUN}; then
    json_body username "\"${CI_OWNER}\"" visibility '"private"' | req POST "/orgs" "" "create organization ${CI_OWNER}, private, when missing"
    expect "Creating organization ${CI_OWNER}" 201
    ${DRY_RUN} || echo "Owner ${CI_OWNER}: organization created (private)"
else
    fj_fail "Looking up ${CI_OWNER} returned HTTP ${CODE}."
fi

REPO_EMPTY=true
req GET "/repos/${REPO_PATH}" "" "does the scratch repository exist?"
if [ "${CODE}" = "200" ]; then
    [ "$(json_field mirror)" = "true" ] && fj_fail "${REPO_PATH} is a mirror and refuses pushes." \
        "Use another FORGEJO_CI_OWNER/FORGEJO_CI_REPO for the scratch repository; the mirror stays as it is."
    [ "$(json_field empty)" = "true" ] || REPO_EMPTY=false
    echo "Repository ${REPO_PATH}: exists$(${REPO_EMPTY} && echo ', empty')"
elif [ "${CODE}" = "404" ] || ${DRY_RUN}; then
    BODY_JSON=$(json_body name "\"${CI_REPO}\"" private true auto_init false \
                description '"CI scratch repository: snapshots on scratch/* branches, built by workflow_dispatch"')
    if ${OWNER_IS_ORG}; then
        echo "${BODY_JSON}" | req POST "/orgs/${CI_OWNER}/repos" "" "create repository ${CI_REPO}, private, empty"
    else
        echo "${BODY_JSON}" | req POST "/admin/users/${CI_OWNER}/repos" "" "create repository ${CI_REPO}, private, empty"
    fi
    expect "Creating repository ${REPO_PATH}" 201
    ${DRY_RUN} || echo "Repository ${REPO_PATH}: created (private)"
else
    fj_fail "Looking up ${REPO_PATH} returned HTTP ${CODE}."
fi

# ---------------------------------------------------------------------------
# Seeding (once, while empty). Actions are off during the push.
# ---------------------------------------------------------------------------
set_actions()
{
    json_body has_actions "$1" | req PATCH "/repos/${REPO_PATH}" "" "has_actions=$1"
    expect "Setting has_actions=$1 on ${REPO_PATH}" 200
}
if [ -n "${SEED}" ]; then
    if ! ${REPO_EMPTY}; then
        echo "Seed: ${REPO_PATH} is not empty, seeding skipped (it is done once)"
    else
        if git -C "${SEED}" rev-parse --git-dir >/dev/null 2>&1; then
            SOURCE_DIR="$(cd "${SEED}" && pwd)"
            CLONE_CMD=""
        else
            SOURCE_DIR="${WORK}/seed.git"
            CLONE_CMD="git clone --mirror --quiet ${SEED} ${SOURCE_DIR}"
        fi
        set_actions false
        if ${DRY_RUN}; then
            [ -n "${CLONE_CMD}" ] && echo "DRY-RUN: ${CLONE_CMD}"
            echo "DRY-RUN: git -C ${SOURCE_DIR} push ${GIT_BASE}/${REPO_PATH}.git 'refs/heads/*:refs/heads/*' 'refs/tags/*:refs/tags/*'   (admin token in an http.extraHeader from the environment)"
            echo "DRY-RUN: PATCH  /api/v1/repos/${REPO_PATH}   (default_branch master or main, whichever was pushed)"
        else
            if [ -n "${CLONE_CMD}" ]; then
                echo "Seed: cloning ${SEED}"
                git clone --mirror --quiet "${SEED}" "${SOURCE_DIR}" || fj_fail "Cloning ${SEED} failed."
            fi
            echo "Seed: pushing all branches and tags of ${SEED} to ${REPO_PATH}"
            # The credential reaches git through the environment, not the command line or a remote URL
            if ! GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0="http.extraHeader" \
                 GIT_CONFIG_VALUE_0="Authorization: Basic $(printf '%s:%s' "${ADMIN_USER}" "${ADMIN_TOKEN}" | base64 -w0)" \
                 git -C "${SOURCE_DIR}" push --quiet "${GIT_BASE}/${REPO_PATH}.git" 'refs/heads/*:refs/heads/*' 'refs/tags/*:refs/tags/*'; then
                set_actions true
                fj_fail "Pushing the seed to ${REPO_PATH} failed."
            fi
            for DEFAULT in master main; do
                if git -C "${SOURCE_DIR}" show-ref --verify --quiet "refs/heads/${DEFAULT}"; then
                    json_body default_branch "\"${DEFAULT}\"" | req PATCH "/repos/${REPO_PATH}"
                    expect "Setting the default branch of ${REPO_PATH}" 200
                    break
                fi
            done
            echo "Seed: done"
        fi
    fi
elif ${REPO_EMPTY} && ! ${DRY_RUN}; then
    echo "Seed: ${REPO_PATH} is empty. Run again with --seed <git url or local repository> to fill it."
fi

set_actions true
${DRY_RUN} || echo "Repository ${REPO_PATH}: Actions enabled"

# The scratch repository builds what is submitted to it and nothing by itself. Forgejo takes the schedules of a repository
# from its default branch, so that is one without workflows. The other branches stay as they are
HOME_BRANCH="scratch-home"
home_readme()
{
    printf '%s\n' "# CI scratch repository" "" \
        "Unpublished work is pushed here as branches scratch/* and built on request. Nothing is built by itself." \
        "The published code is in ${MIRROR_PATH}."
}
req GET "/repos/${REPO_PATH}" "" "which is the default branch?"
if ${DRY_RUN}; then
    echo "DRY-RUN: git push of a branch ${HOME_BRANCH} that holds a README only, when ${REPO_PATH} has branches but not that one"
    json_body default_branch "\"${HOME_BRANCH}\"" | req PATCH "/repos/${REPO_PATH}" "" "default_branch=${HOME_BRANCH}: no scheduled runs"
elif [ "$(json_field empty)" != "true" ] && [ "$(json_field default_branch)" != "${HOME_BRANCH}" ]; then
    req GET "/repos/${REPO_PATH}/branches/${HOME_BRANCH}"
    if [ "${CODE}" = "404" ]; then
        HOME_DIR="${WORK}/home"
        git init --quiet "${HOME_DIR}" || fj_fail "git init failed."
        home_readme > "${HOME_DIR}/README.md"
        git -C "${HOME_DIR}" add README.md &&
            git -C "${HOME_DIR}" -c user.name="${BOT_USER}" -c user.email="${BOT_EMAIL}" -c commit.gpgsign=false commit --quiet -m "Scratch repository: its default branch" ||
            fj_fail "Making the branch ${HOME_BRANCH} failed."
        GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0="http.extraHeader" \
            GIT_CONFIG_VALUE_0="Authorization: Basic $(printf '%s:%s' "${ADMIN_USER}" "${ADMIN_TOKEN}" | base64 -w0)" \
            git -C "${HOME_DIR}" push --quiet "${GIT_BASE}/${REPO_PATH}.git" "HEAD:refs/heads/${HOME_BRANCH}" ||
            fj_fail "Pushing the branch ${HOME_BRANCH} to ${REPO_PATH} failed."
    else
        expect "Looking up the branch ${HOME_BRANCH}" 200
    fi
    json_body default_branch "\"${HOME_BRANCH}\"" | req PATCH "/repos/${REPO_PATH}"
    expect "Setting the default branch of ${REPO_PATH}" 200
    echo "Repository ${REPO_PATH}: default branch ${HOME_BRANCH}, so nothing runs on a schedule"
fi

# its README names the replica, wherever repos.conf has it
if ! ${DRY_RUN}; then
    req GET "/repos/${REPO_PATH}/contents/README.md?ref=${HOME_BRANCH}"
    if [ "${CODE}" = "200" ]; then
        README_WANTED=$(home_readme | base64 -w0)
        if [ "$(json_field content | tr -d '\r\n')" != "${README_WANTED}" ]; then
            README_SHA=$(json_field sha)
            json_body content "\"${README_WANTED}\"" sha "\"${README_SHA}\"" branch "\"${HOME_BRANCH}\"" \
                      message '"Scratch repository: where the published code is"' \
                | req PUT "/repos/${REPO_PATH}/contents/README.md"
            expect "Updating the README of ${HOME_BRANCH}" 200
            echo "Repository ${REPO_PATH}: README of ${HOME_BRANCH} updated"
        fi
    fi
fi

json_body permission '"write"' | req PUT "/repos/${REPO_PATH}/collaborators/${BOT_USER}" "" "${BOT_USER} collaborator with write access"
expect "Adding ${BOT_USER} as collaborator" 204
${DRY_RUN} || echo "Repository ${REPO_PATH}: ${BOT_USER} has write access"

# the bot reads the runs of the replica, so the CI tools can say how the published code builds
HAS_MIRROR=false
req GET "/repos/${MIRROR_PATH}" "" "does the replica of the published repository exist?"
if ${DRY_RUN} || { [ "${CODE}" = "200" ] && [ "$(json_field mirror)" = "true" ]; }; then
    HAS_MIRROR=true
    json_body permission '"read"' | req PUT "/repos/${MIRROR_PATH}/collaborators/${BOT_USER}" "" "${BOT_USER} collaborator with read access"
    expect "Adding ${BOT_USER} to ${MIRROR_PATH}" 204
    ${DRY_RUN} || echo "Repository ${MIRROR_PATH}: ${BOT_USER} has read access"
else
    echo "Note: there is no mirror ${MIRROR_PATH} (sync-repos.sh makes it); FORGEJO_CI_MIRROR names another one."
fi

# ---------------------------------------------------------------------------
# Publishers team: Forgejo derives the package rights of an organization from team membership (a repository collaborator
# gets none), so the bot user is a member of the team publishers of the owner: write on code, releases and packages
# of every repository of the owner, which covers pushing and pulling the container images of the owner.
# ---------------------------------------------------------------------------
TEAM_NAME="publishers"
TEAM_UNITS='["repo.code", "repo.releases", "repo.packages"]'
TEAM_MEMBER=false
TEAM_PROBLEM=""
if ! ${OWNER_IS_ORG}; then
    TEAM_PROBLEM="the owner ${CI_OWNER} is a user, not an organization: it has no teams"
else
    TEAM_ID=""
    req GET "/orgs/${CI_OWNER}/teams/search?q=${TEAM_NAME}&limit=50" "" "does the team ${TEAM_NAME} of ${CI_OWNER} exist?"
    if ${DRY_RUN}; then
        json_body name "\"${TEAM_NAME}\"" description '"CI bot: pushes and pulls the packages (container images) of the organization"' \
                  permission '"write"' includes_all_repositories true can_create_org_repo false units "${TEAM_UNITS}" \
            | req POST "/orgs/${CI_OWNER}/teams" "" "create team ${TEAM_NAME} when missing: permission write, all repositories, units repo.code, repo.releases, repo.packages"
        echo "DRY-RUN: PUT    /api/v1/teams/<id of ${TEAM_NAME}>/members/${BOT_USER}   (${BOT_USER} member of ${TEAM_NAME})"
    elif [ "${CODE}" = "200" ]; then
        # the search matches parts of names: the team of exactly this name, and whether it may write packages
        TEAM_INFO=$(python3 -c '
import json, sys
for t in (json.load(open(sys.argv[1])) or {}).get("data") or []:
    if t.get("name") == sys.argv[2]:
        units = t.get("units_map") or {}
        level = units.get("repo.packages")
        if level is None:
            level = t.get("permission", "none") if "repo.packages" in (t.get("units") or []) else "none"
        print(t.get("id"), level)
        break' "${BODY}" "${TEAM_NAME}")
        TEAM_ID="${TEAM_INFO%% *}"
        if [ -n "${TEAM_ID}" ]; then
            echo "Team ${CI_OWNER}/${TEAM_NAME}: exists"
            case "${TEAM_INFO#* }" in
                write|admin|owner) ;;
                *) echo "WARNING: the team ${CI_OWNER}/${TEAM_NAME} exists without write access to packages (${TEAM_INFO#* }); it is left as it is. Give it write on repo.packages in the organization settings." ;;
            esac
        else
            json_body name "\"${TEAM_NAME}\"" description '"CI bot: pushes and pulls the packages (container images) of the organization"' \
                      permission '"write"' includes_all_repositories true can_create_org_repo false units "${TEAM_UNITS}" \
                | req POST "/orgs/${CI_OWNER}/teams"
            if [ "${CODE}" = "201" ]; then
                TEAM_ID="$(json_field id)"
                echo "Team ${CI_OWNER}/${TEAM_NAME}: created (write on code, releases and packages of all repositories)"
            else
                TEAM_PROBLEM="creating the team ${CI_OWNER}/${TEAM_NAME} returned HTTP ${CODE}: $(head -c 200 "${BODY}" 2>/dev/null)"
            fi
        fi
    else
        TEAM_PROBLEM="searching the teams of ${CI_OWNER} returned HTTP ${CODE}"
    fi
    if [ -n "${TEAM_ID}" ]; then
        req PUT "/teams/${TEAM_ID}/members/${BOT_USER}" < /dev/null
        if [ "${CODE}" = "204" ]; then
            TEAM_MEMBER=true
            echo "Team ${CI_OWNER}/${TEAM_NAME}: ${BOT_USER} is a member"
        else
            TEAM_PROBLEM="adding ${BOT_USER} to the team ${CI_OWNER}/${TEAM_NAME} returned HTTP ${CODE}"
        fi
    fi
fi
if ! ${DRY_RUN} && ! ${TEAM_MEMBER}; then
    echo "WARNING: ${BOT_USER} is not in the team ${TEAM_NAME} of ${CI_OWNER} (${TEAM_PROBLEM}). Its tokens cannot push or pull the packages (container images) of ${CI_OWNER}."
fi
# team_warning <what>: the warning of a token option when the membership is not established
team_warning()
{
    ${DRY_RUN} && return 0
    ${TEAM_MEMBER} && return 0
    echo "WARNING: $1 of ${BOT_USER} cannot reach the packages of ${CI_OWNER}: ${BOT_USER} is not in the team ${TEAM_NAME} (see above). Fix the team membership and run this script again; the token itself stays valid."
}

# ---------------------------------------------------------------------------
# Report token: a package token of the bot user as Actions secret CI_REPORT_TOKEN
# ---------------------------------------------------------------------------
# without being asked for: only when a repository that builds has none, so a run that changes nothing keeps the token
if ! ${REPORT_TOKEN} && ! ${DRY_RUN}; then
    BUILDING="${REPO_PATH}"
    ${HAS_MIRROR} && BUILDING="${BUILDING} ${MIRROR_PATH}"
    for BUILDS in ${BUILDING}; do
        req GET "/repos/${BUILDS}/actions/secrets?limit=50"
        if [ "${CODE}" != "200" ]; then
            echo "WARNING: the Actions secrets of ${BUILDS} cannot be listed (HTTP ${CODE}); --report-token sets them."
        elif ! grep -q '"CI_REPORT_TOKEN"' "${BODY}"; then
            echo "Repository ${BUILDS}: no report token yet"
            REPORT_TOKEN=true
        fi
    done
fi
if ${REPORT_TOKEN}; then
    req GET "/users/${BOT_USER}/tokens" "${BOT_HEADER}" "as ${BOT_USER} (basic auth): list its tokens"
    expect "Listing the tokens of ${BOT_USER}" 200
    if ${DRY_RUN}; then
        echo "DRY-RUN: DELETE /api/v1/users/${BOT_USER}/tokens/<id>   (as ${BOT_USER}: each earlier token named ci-report-*)"
    else
        for TOKEN_ID in $(python3 -c 'import json,sys; print(" ".join(str(t["id"]) for t in json.load(open(sys.argv[1])) if t.get("name","").startswith("ci-report-")))' "${BODY}"); do
            req DELETE "/users/${BOT_USER}/tokens/${TOKEN_ID}" "${BOT_HEADER}"
            expect "Deleting an earlier report token" 204
        done
    fi
    json_body name "\"ci-report-$(date +%s)\"" scopes '["write:package"]' \
        | req POST "/users/${BOT_USER}/tokens" "${BOT_HEADER}" "as ${BOT_USER}: new token, scope write:package"
    expect "Creating the report token" 201
    # one token under two secret names: CI_REPORT_TOKEN (report upload) and CI_REGISTRY_TOKEN (image push)
    if ${DRY_RUN}; then
        echo "DRY-RUN: PUT    /api/v1/repos/${REPO_PATH}/actions/secrets/CI_REPORT_TOKEN   (body with the new token from stdin)"
        echo "DRY-RUN: PUT    /api/v1/repos/${REPO_PATH}/actions/secrets/CI_REGISTRY_TOKEN   (the same token, body from stdin)"
        echo "DRY-RUN: PUT    /api/v1/repos/${MIRROR_PATH}/actions/secrets/CI_REPORT_TOKEN   (the same token, body from stdin)"
    else
        REPORT_TOKEN_VALUE="$(json_field sha1)"
        [ -n "${REPORT_TOKEN_VALUE}" ] || fj_fail "The new report token was not in the response."
        for SECRET_NAME in CI_REPORT_TOKEN CI_REGISTRY_TOKEN; do
            T="${REPORT_TOKEN_VALUE}" python3 -c 'import json,os; print(json.dumps({"data": os.environ["T"]}))' \
                | req PUT "/repos/${REPO_PATH}/actions/secrets/${SECRET_NAME}"
            expect "Storing the Actions secret ${SECRET_NAME}" 201 204
        done
        if ${HAS_MIRROR}; then
            # the replica publishes its reports the same way, so a failed build can be explained
            T="${REPORT_TOKEN_VALUE}" python3 -c 'import json,os; print(json.dumps({"data": os.environ["T"]}))' \
                | req PUT "/repos/${MIRROR_PATH}/actions/secrets/CI_REPORT_TOKEN"
            expect "Storing the Actions secret CI_REPORT_TOKEN of ${MIRROR_PATH}" 201 204
            echo "Repository ${MIRROR_PATH}: Actions secret CI_REPORT_TOKEN set"
        fi
        unset REPORT_TOKEN_VALUE
        : > "${RESP}"
        echo "Repository ${REPO_PATH}: Actions secrets CI_REPORT_TOKEN and CI_REGISTRY_TOKEN set (package token of ${BOT_USER})"
    fi
    team_warning "the token CI_REGISTRY_TOKEN (image push)"
fi

# ---------------------------------------------------------------------------
# Token files: an access token of the bot user in a file of mode 0600, never printed. The new token is stored before
# earlier ones are deleted, so the user of the file always has a valid one.
# issue_token_file FILE NAME_PREFIX SCOPES_JSON SCOPES_TEXT KIND LABEL
# ---------------------------------------------------------------------------
issue_token_file()
{
    local file="$1" prefix="$2" scopes="$3" scopes_text="$4" kind="$5" label="$6" earlier="" value token_id
    if [ -s "${file}" ] && ! ${ROTATE}; then
        echo "${label}: ${file} exists, kept (--rotate makes a new one)"
        return 0
    fi
    req GET "/users/${BOT_USER}/tokens?limit=50" "${BOT_HEADER}" "as ${BOT_USER} (basic auth): list its tokens"
    expect "Listing the tokens of ${BOT_USER}" 200
    if ! ${DRY_RUN}; then
        earlier=$(python3 -c 'import json,sys; print(" ".join(str(t["id"]) for t in json.load(open(sys.argv[1])) if t.get("name","").startswith(sys.argv[2])))' "${BODY}" "${prefix}")
    fi
    json_body name "\"${prefix}$(date +%s)\"" scopes "${scopes}" \
        | req POST "/users/${BOT_USER}/tokens" "${BOT_HEADER}" "as ${BOT_USER}: new token, scopes ${scopes_text}"
    expect "Creating the ${kind} token" 201
    if ${DRY_RUN}; then
        echo "DRY-RUN: write the new token to ${file} (umask 077, install -m 600; it is never printed)"
        ${ROTATE} && echo "DRY-RUN: DELETE /api/v1/users/${BOT_USER}/tokens/<id>   (as ${BOT_USER}: each earlier token named ${prefix}*, after the new one is stored)"
        return 0
    fi
    value="$(json_field sha1)"
    [ -n "${value}" ] || fj_fail "The new ${kind} token was not in the response."
    ( umask 077 && printf '%s\n' "${value}" > "${WORK}/${kind}.token" )
    value=""
    : > "${RESP}"
    ( umask 077 && install -m 600 "${WORK}/${kind}.token" "${file}" ) || fj_fail "Writing ${file} failed."
    rm -f "${WORK}/${kind}.token"
    echo "${label}: written to ${file} (mode 0600; scopes ${scopes_text})"
    if ${ROTATE}; then
        for token_id in ${earlier}; do
            req DELETE "/users/${BOT_USER}/tokens/${token_id}" "${BOT_HEADER}"
            expect "Deleting an earlier ${kind} token" 204
        done
        [ -n "${earlier}" ] && echo "${label}: the earlier ${kind} tokens of ${BOT_USER} are deleted"
    elif [ -n "${earlier}" ]; then
        echo "${label}: $(echo "${earlier}" | wc -w) earlier ${kind} token(s) of ${BOT_USER} stay valid; --rotate deletes them"
    fi
    return 0
}

# Gateway token: for the CI gateway (gucefMcpCi --mode gateway)
GATEWAY_TOKEN_SCOPES='["write:repository", "read:package", "write:package"]'
if [ -n "${GATEWAY_TOKEN_FILE}" ]; then
    issue_token_file "${GATEWAY_TOKEN_FILE}" "ci-gateway-" "${GATEWAY_TOKEN_SCOPES}" \
        "write:repository, read:package, write:package" "gateway" "Gateway token"
    team_warning "the gateway token"
fi

# Registry token: the pull token of the nodes for the container registry (registry/setup-node.sh --token-file)
REGISTRY_TOKEN_SCOPES='["read:package"]'
if [ -n "${REGISTRY_TOKEN_FILE}" ]; then
    issue_token_file "${REGISTRY_TOKEN_FILE}" "ci-registry-" "${REGISTRY_TOKEN_SCOPES}" "read:package" "registry" "Registry token"
    team_warning "the registry token (pulls of the nodes)"
fi

echo
echo "Scratch repository: ${REPO_PATH}   bot user: ${BOT_USER}   reports: packages of ${BOT_USER}, package ci-reports"
${DRY_RUN} && echo "Dry run: nothing was changed."
exit 0
