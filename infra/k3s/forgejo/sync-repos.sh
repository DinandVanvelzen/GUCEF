#!/bin/bash
# Creates the repositories listed in repos.conf on Forgejo and starts a sync of the mirrors.
# Idempotent: repositories that already exist are left alone, mirrors are re-synced.
# A repository marked public is readable without signing in: its owner is made a public organization when missing, and a
# private repository of that name is made public. A mirror of the same source that the admin account holds is moved to the
# owner the list names, with its history.
# Usage: ./sync-repos.sh [--no-sync]

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/lib.sh"
fj_default_kubeconfig
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="forgejo"
RELEASE="forgejo"
CONF="${SCRIPT_DIR}/repos.conf"
DO_SYNC=true
[ "$1" = "--no-sync" ] && DO_SYNC=false

[ -f "${CONF}" ] || { echo "ERROR: ${CONF} not found. Copy repos.conf.example to repos.conf and edit it."; exit 1; }

set -a
[ -f "${SCRIPT_DIR}/config.env" ] && source <(sed 's/\r//' "${SCRIPT_DIR}/config.env")
[ -f "${SCRIPT_DIR}/secrets.env" ] && source <(sed 's/\r//' "${SCRIPT_DIR}/secrets.env")
set +a
FORGEJO_HTTP_PORT="${FORGEJO_HTTP_PORT:-32001}"
ADMIN_USER="${FORGEJO_ADMIN_USER:-forgejo-admin}"

fj() { ${KC} -n ${NAMESPACE} exec deploy/${RELEASE} -c forgejo -- forgejo "$@"; }

${KC} -n ${NAMESPACE} get deploy ${RELEASE} >/dev/null 2>&1 || { echo "ERROR: Forgejo is not installed. Run ./setup.sh first."; exit 1; }

TOKEN_NAME="sync-$(date +%s)"
TOKEN=$(fj admin user generate-access-token --username "${ADMIN_USER}" --token-name "${TOKEN_NAME}" --scopes all --raw 2>/dev/null | tail -n 1)
[ -n "${TOKEN}" ] || { echo "ERROR: could not generate an admin API token."; exit 1; }

LOCAL_PORT=13001
${KC} -n ${NAMESPACE} port-forward svc/${RELEASE}-http ${LOCAL_PORT}:${FORGEJO_HTTP_PORT} >/dev/null 2>&1 &
PF_PID=$!
trap 'fj_delete_admin_token "http://127.0.0.1:${LOCAL_PORT}/api/v1" "${TOKEN_NAME}"; kill ${PF_PID} 2>/dev/null' EXIT
for _ in $(seq 1 20); do
    curl -s -o /dev/null "http://127.0.0.1:${LOCAL_PORT}/api/v1/version" && break
    sleep 1
done
API="http://127.0.0.1:${LOCAL_PORT}/api/v1"
api() { curl -s -H "Authorization: token ${TOKEN}" -H "Content-Type: application/json" "$@"; }
code() { curl -s -o /dev/null -w '%{http_code}' -H "Authorization: token ${TOKEN}" -H "Content-Type: application/json" "$@"; }

FAIL=0
while read -r OWNER NAME MODE URL INTERVAL VISIBILITY; do
    case "${OWNER}" in ''|\#*) continue ;; esac
    [ -n "${NAME}" ] && [ -n "${MODE}" ] && [ -n "${URL}" ] || { echo "SKIP malformed line: ${OWNER} ${NAME}"; FAIL=1; continue; }
    INTERVAL="${INTERVAL:-10m}"
    case "${VISIBILITY:-private}" in
        private) PRIVATE=true ;;
        public)  PRIVATE=false ;;
        *) echo "SKIP ${OWNER}/${NAME}: ${VISIBILITY} is not private or public"; FAIL=1; continue ;;
    esac
    if ! ${PRIVATE} && [ "$(code "${API}/users/${OWNER}")" = "404" ]; then
        C=$(code -X POST -d "{\"username\":\"${OWNER}\",\"visibility\":\"public\"}" "${API}/orgs")
        [ "${C}" = "201" ] || { echo "${OWNER}: creating the organization failed (HTTP ${C})"; FAIL=1; continue; }
        echo "${OWNER}: public organization created"
    fi

    if [ "${MODE}" = "pull" ] && [ "${OWNER}" != "${ADMIN_USER}" ] && [ "$(code "${API}/repos/${OWNER}/${NAME}")" != "200" ] \
            && api "${API}/repos/${ADMIN_USER}/${NAME}" | python3 -I -c 'import json,sys
r = json.load(sys.stdin)
sys.exit(0 if r.get("mirror") and r.get("original_url","").rstrip("/") == sys.argv[1].rstrip("/") and r.get("owner",{}).get("login") == sys.argv[2] else 1)' "${URL}" "${ADMIN_USER}" 2>/dev/null; then
        C=$(code -X POST -d "{\"new_owner\":\"${OWNER}\"}" "${API}/repos/${ADMIN_USER}/${NAME}/transfer")
        [ "${C}" = "202" ] || { echo "${OWNER}/${NAME}: moving ${ADMIN_USER}/${NAME} failed (HTTP ${C})"; FAIL=1; continue; }
        echo "${OWNER}/${NAME}: moved here from ${ADMIN_USER}/${NAME}"
    fi

    if [ "$(code "${API}/repos/${OWNER}/${NAME}")" = "200" ]; then
        echo "${OWNER}/${NAME}: exists"
        if ! ${PRIVATE} && api "${API}/repos/${OWNER}/${NAME}" | grep -q '"private":true'; then
            C=$(code -X PATCH -d '{"private":false}' "${API}/repos/${OWNER}/${NAME}")
            echo "${OWNER}/${NAME}: made public (HTTP ${C})"
        fi
    else
        case "${MODE}" in
            pull)   MIRROR=true ;;
            import) MIRROR=false ;;
            push|bidirectional) echo "${OWNER}/${NAME}: mode ${MODE} is not implemented yet"; FAIL=1; continue ;;
            *) echo "${OWNER}/${NAME}: unknown mode ${MODE}"; FAIL=1; continue ;;
        esac
        BODY="{\"clone_addr\":\"${URL}\",\"repo_owner\":\"${OWNER}\",\"repo_name\":\"${NAME}\",\"service\":\"git\",\"mirror\":${MIRROR},\"mirror_interval\":\"${INTERVAL}\",\"private\":${PRIVATE}"
        [ -n "${GITHUB_TOKEN}" ] && [[ "${URL}" == https://github.com/* ]] && BODY="${BODY},\"auth_token\":\"${GITHUB_TOKEN}\""
        BODY="${BODY}}"
        C=$(code -X POST -d "${BODY}" "${API}/repos/migrate")
        if [ "${C}" = "201" ]; then
            echo "${OWNER}/${NAME}: created (${MODE} of ${URL})"
        else
            echo "${OWNER}/${NAME}: creating failed (HTTP ${C})"
            FAIL=1; continue
        fi
    fi

    if [ "${MODE}" = "pull" ] && ${DO_SYNC}; then
        C=$(code -X POST "${API}/repos/${OWNER}/${NAME}/mirror-sync")
        echo "${OWNER}/${NAME}: sync requested (HTTP ${C})"
    fi
done < <(sed 's/\r//' "${CONF}")

exit ${FAIL}
