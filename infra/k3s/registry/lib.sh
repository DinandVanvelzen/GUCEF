#!/bin/bash
# ---------------------------------------------------------------------------
# Settings and checks shared by install.sh, uninstall.sh, fill.sh and move.sh of the image registry. Sourced, not executed.
# ---------------------------------------------------------------------------

REGISTRY_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
K3S_DIR="$(cd "${REGISTRY_DIR}/.." && pwd)"
NAMESPACE="registry"
NETWORK_FSTYPES="cifs smb3 nfs nfs4"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "${2:-}" ] && echo "       $2" >&2
    exit 1
}

# shellcheck source=../common/image-import.sh
source "${K3S_DIR}/common/image-import.sh"
KC=(kubectl --kubeconfig "${KUBECONFIG_PATH:-${K3S_IMAGE_KUBECONFIG}}")

# A setting: of config.env, else the default
#   setting <key> <default>
setting()
{
    local value
    value="$(registry_value "${REGISTRY_DIR}/config.env" "$1")"
    printf '%s\n' "${value:-$2}"
}

# The folder container-registry on the redundant network share of this machine: the only mounted share with 'mirror' or
# 'raid' in its name. Prints nothing when there is none or more than one.
#   detect_share_dir [mount table]
detect_share_dir()
{
    local source point type rest found=()
    while read -r source point type rest; do
        [[ " ${NETWORK_FSTYPES} " == *" ${type} "* ]] || continue
        [[ "${source,,} ${point,,}" == *mirror* || "${source,,} ${point,,}" == *raid* ]] || continue
        found+=( "$(printf '%b' "${point//\\0/\\00}")" )
    done < "${1:-/proc/mounts}"
    [ ${#found[@]} -ne 1 ] || printf '%s/container-registry\n' "${found[0]}"
}

# The settings of the registry, checked
load_settings()
{
    local key
    REGISTRY_HOST="$(setting REGISTRY_HOST "$(registry_value "${K3S_DIR}/forgejo/config.env" FORGEJO_HOST)")"
    [ -n "${REGISTRY_HOST}" ] || REGISTRY_HOST="$("${KC[@]}" get nodes -o jsonpath='{.items[0].status.addresses[?(@.type=="InternalIP")].address}' 2>/dev/null)"
    REGISTRY_PORT="$(setting REGISTRY_PORT 30500)"
    REGISTRY_PREFIX="$(setting REGISTRY_PREFIX images)"
    REGISTRY_NODE="$(setting REGISTRY_NODE "$(hostname | tr '[:upper:]' '[:lower:]')")"
    REGISTRY_METADATA_CLASS="$(setting REGISTRY_METADATA_CLASS local-path)"
    REGISTRY_KEEP_COUNT="$(setting REGISTRY_KEEP_COUNT 10)"
    REGISTRY_KEEP_DAYS="$(setting REGISTRY_KEEP_DAYS 90)"
    REGISTRY_FOLLOW_LATEST="$(setting REGISTRY_FOLLOW_LATEST true)"
    REGISTRY_FOLLOW_SECONDS="$(setting REGISTRY_FOLLOW_SECONDS 120)"
    REGISTRY_SETUP_AGENTS="$(setting REGISTRY_SETUP_AGENTS true)"
    REGISTRY_SHARE_DIR="$(setting REGISTRY_SHARE_DIR "$(detect_share_dir)")"
    [[ "${REGISTRY_HOST}" =~ ^[a-z0-9]([a-z0-9.-]{0,252}[a-z0-9])?$ ]] || fail "REGISTRY_HOST '${REGISTRY_HOST}' is not a host name in lower case or an address."
    for key in REGISTRY_PORT REGISTRY_KEEP_COUNT REGISTRY_KEEP_DAYS REGISTRY_FOLLOW_SECONDS; do
        [[ "${!key}" =~ ^[1-9][0-9]{0,6}$ ]] || fail "${key} '${!key}' is not a number above 0."
    done
    [ "${REGISTRY_PORT}" -ge 30000 ] && [ "${REGISTRY_PORT}" -le 32767 ] || fail "REGISTRY_PORT ${REGISTRY_PORT} is not in 30000 to 32767."
    [[ "${REGISTRY_PREFIX}" =~ ^[a-z0-9]+([._-][a-z0-9]+)*$ ]] || fail "REGISTRY_PREFIX '${REGISTRY_PREFIX}' is not one part of an image name (lower case)."
    [[ "${REGISTRY_NODE}" =~ ^[a-z0-9]([a-z0-9.-]*[a-z0-9])?$ ]] || fail "REGISTRY_NODE '${REGISTRY_NODE}' is not a node name."
    [[ "${REGISTRY_METADATA_CLASS}" =~ ^[a-z0-9]([a-z0-9.-]*[a-z0-9])?$ ]] || fail "REGISTRY_METADATA_CLASS '${REGISTRY_METADATA_CLASS}' is not a storage class name."
    for key in REGISTRY_FOLLOW_LATEST REGISTRY_SETUP_AGENTS; do
        [ "${!key}" = "true" ] || [ "${!key}" = "false" ] || fail "${key} is true or false, not '${!key}'."
    done
    [ -n "${REGISTRY_SHARE_DIR}" ] || fail "Where do the images go? No single mounted network share has 'mirror' or 'raid' in its name." "Set REGISTRY_SHARE_DIR in ${REGISTRY_DIR}/config.env (config.env.example)."
    [[ "${REGISTRY_SHARE_DIR}" == /* && "${REGISTRY_SHARE_DIR}" != *[[:cntrl:]\"\\]* && "/${REGISTRY_SHARE_DIR}/" != */../* ]] || fail "REGISTRY_SHARE_DIR '${REGISTRY_SHARE_DIR}' is not an absolute path."
}

# Replaces ${KEY} of a template by the value of the shell variable KEY, for the keys given
#   render <template> <key>...
render()
{
    local text key
    text="$(cat "$1")"
    shift
    for key in "$@"; do
        text="${text//"\${${key}}"/"${!key}"}"
    done
    printf '%s\n' "${text}"
}

# All of the manifests, rendered. Expects the settings, REGISTRY_IMAGE, STORE_UID, STORE_GID and PASSWORDS_HASH.
render_manifests()
{
    local ZOT_CONFIG CONFIG_HASH KEEPER_PATCH_VERB="" REGISTRY_SHARE_DIR_YAML
    ZOT_CONFIG="$(render "${REGISTRY_DIR}/zot-config.json.tmpl" REGISTRY_PREFIX REGISTRY_PORT)"
    CONFIG_HASH="$(printf '%s\n' "${ZOT_CONFIG}" "${PASSWORDS_HASH}" | sha256sum | cut -c1-16)"
    ZOT_CONFIG="$(sed 's/^/    /' <<< "${ZOT_CONFIG}")"
    REGISTRY_SHARE_DIR_YAML="\"${REGISTRY_SHARE_DIR}\""
    [ "${REGISTRY_FOLLOW_LATEST}" != "true" ] || KEEPER_PATCH_VERB=', "patch"'
    render "${REGISTRY_DIR}/registry.yaml.tmpl" ZOT_CONFIG CONFIG_HASH KEEPER_PATCH_VERB REGISTRY_SHARE_DIR_YAML REGISTRY_IMAGE \
        STORE_UID STORE_GID REGISTRY_HOST REGISTRY_PORT REGISTRY_NODE REGISTRY_METADATA_CLASS REGISTRY_KEEP_COUNT REGISTRY_KEEP_DAYS \
        REGISTRY_FOLLOW_LATEST REGISTRY_FOLLOW_SECONDS
}

# The version of the registry image: the zot release and the content of everything the image is made of
registry_image_name()
{
    local zot content
    zot="$(sed -n 's/^ARG ZOT_IMAGE=.*:v\([0-9.]*\)@.*/\1/p' "${REGISTRY_DIR}/Dockerfile")"
    content="$(cd "${REGISTRY_DIR}" && cat Dockerfile container/guard.py container/keeper.py | sha256sum | cut -c1-12)"
    echo "gucef-registry:${zot}-${content}"
}
