#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the image registry of the cluster (zot), fills it and moves the workloads to it, or brings all of that up to
# date. Run it on the k3s server node that mounts the redundant share, as your own user. It looks at what is in place first
# and does only what is missing; sudo asks for the password only for the two steps that need it (the image folder and the
# registries.yaml of k3s), when they are missing, before the long steps.
#
#   1. the folder on the share, the passwords (secrets.env, gitignored; also in the cluster)
#   2. the image of the registry: built, kept in the image folder of k3s (imported and pinned at every start of k3s) and
#      as an archive on the share
#   3. namespace registry: zot on port 30500 of every node with its web page, and the keeper (rollouts of 'latest',
#      retention)
#   4. every node pulls from it: /etc/rancher/k3s/registries.yaml, beside the registries that are in it. k3s restarts once
#      on each node; running pods keep running
#   5. fill.sh: the images it lacks, from docker. None of our programs is compiled: new versions come from CI
#   6. move.sh: the workloads take their images from it and follow 'latest'. It says what changes before it changes it
#   7. CI: the image registry settings of the Forgejo repositories, and the image runner (when Forgejo is installed)
#
# A service that fails in step 5 or 6 does not stop the others; the exit code is then 1 and the end says what is open. The
# next run does only that.
#
# Usage: ./install.sh [--dry-run] [--registry-only]
#   --dry-run        checks the settings, lets the cluster check the manifests, and says what steps 5 and 6 would do; changes
#                    nothing
#   --registry-only  without the steps 5 and 6
# Settings: config.env (config.env.example). uninstall.sh removes the registry and keeps the images.
# ---------------------------------------------------------------------------
[ "$(id -u)" -ne 0 ] || { echo "ERROR: Run this as your own user, not as root or through sudo: it asks for sudo itself where it needs it." >&2; exit 1; }

source "$(dirname "${BASH_SOURCE[0]}")/lib.sh"
DRY_RUN=false
SERVICES=true
while [ $# -gt 0 ]; do
    case "$1" in
        --dry-run) DRY_RUN=true ;;
        --registry-only) SERVICES=false ;;
        *) echo "Usage: $0 [--dry-run] [--registry-only]" >&2; exit 2 ;;
    esac
    shift
done
IMAGES_DIR="/var/lib/rancher/k3s/agent/images"
SECRETS_FILE="${REGISTRY_DIR}/secrets.env"
umask 077

# ---------------------------------------------------------------------------
# What is here
# ---------------------------------------------------------------------------
for tool in docker kubectl curl openssl python3; do
    command -v "${tool}" >/dev/null 2>&1 || fail "${tool} is not installed."
done
docker info >/dev/null 2>&1 || fail "docker does not answer." "Is your user in the docker group? sudo usermod -aG docker \$USER, then log in again."
"${KC[@]}" get nodes >/dev/null 2>&1 || fail "The cluster does not answer with this user's access." "Is k3s running, and is your user in the k3s-admin group? A new member has to log in again."
load_settings
[ "${REGISTRY_NODE}" = "$(hostname | tr '[:upper:]' '[:lower:]')" ] || fail "The registry runs on ${REGISTRY_NODE}: run this there." "It puts the image of the registry into the k3s of that node."
"${KC[@]}" get node "${REGISTRY_NODE}" >/dev/null 2>&1 || fail "The cluster has no node ${REGISTRY_NODE}." "Set REGISTRY_NODE in config.env."
"${KC[@]}" get storageclass "${REGISTRY_METADATA_CLASS}" >/dev/null 2>&1 || fail "The cluster has no storage class ${REGISTRY_METADATA_CLASS}." "Set REGISTRY_METADATA_CLASS in config.env."
taken="$("${KC[@]}" get services -A -o jsonpath='{range .items[*]}{.metadata.namespace}{"/"}{.metadata.name}{range .spec.ports[*]}{" "}{.nodePort}{end}{"\n"}{end}' | grep -v "^${NAMESPACE}/registry " | grep -w "${REGISTRY_PORT}")"
[ -z "${taken}" ] || fail "Port ${REGISTRY_PORT} is used by the service ${taken%% *}." "Set another REGISTRY_PORT in config.env."

share_parent="$(dirname "${REGISTRY_SHARE_DIR}")"
ls "${share_parent}" >/dev/null 2>&1      # an automount mounts it now
share_type="$(findmnt -n -o FSTYPE --target "${share_parent}" 2>/dev/null | tail -n 1)"
[[ " ${NETWORK_FSTYPES} " == *" ${share_type} "* ]] || fail "${share_parent} is on a '${share_type}' file system, not on a mounted network share." "Mount the share, or set REGISTRY_SHARE_DIR in config.env."
owner_dir="${REGISTRY_SHARE_DIR}"
[ -d "${owner_dir}" ] || owner_dir="${share_parent}"
STORE_UID="$(stat -c %u "${owner_dir}")"
STORE_GID="$(stat -c %g "${owner_dir}")"
[ "${STORE_UID}" -ne 0 ] || fail "${owner_dir} belongs to root, and the registry does not run as root." "Mount the share with a uid and gid of its own (mount options uid= and gid=)."
REGISTRY_IMAGE="$(registry_image_name)"
echo "Registry ${REGISTRY_HOST}:${REGISTRY_PORT}/${REGISTRY_PREFIX} on ${REGISTRY_NODE}, images in ${REGISTRY_SHARE_DIR} (${share_type}, uid ${STORE_UID})"

if ${DRY_RUN}; then
    PASSWORDS_HASH="dry-run"
    # a dry run cannot make the namespace, so the objects are checked in one that exists
    render_manifests | sed 's/^  namespace: registry$/  namespace: default/; s/^    namespace: registry$/    namespace: default/' \
        | "${KC[@]}" apply --dry-run=server -f - || fail "The cluster refuses the manifests."
    if ${SERVICES}; then
        echo
        echo "Images:"
        bash "${REGISTRY_DIR}/fill.sh" --list || fail "The images could not be listed."
        echo
        bash "${REGISTRY_DIR}/move.sh" --dry-run || fail "The workloads could not be read."
    else
        echo "Dry run: nothing was changed."
    fi
    exit 0
fi

WORK="$(mktemp -d)" || exit 1
trap 'rm -rf "${WORK}"' EXIT

# ---------------------------------------------------------------------------
# Passwords: secrets.env, else those in the cluster, else new ones
# ---------------------------------------------------------------------------
declare -A PASSWORDS=()
for user in admin push pull keeper; do
    key="REGISTRY_${user^^}_PASSWORD"
    value="$(registry_value "${SECRETS_FILE}" "${key}")"
    [ -n "${value}" ] || value="$("${KC[@]}" -n "${NAMESPACE}" get secret registry-credentials -o "jsonpath={.data.${user}}" 2>/dev/null | base64 -d)"
    [ -n "${value}" ] || value="$(openssl rand -hex 24)"
    [[ "${value}" =~ ^[A-Za-z0-9._~+/=-]{12,72}$ ]] || fail "${key} in ${SECRETS_FILE} needs 12 to 72 letters, digits or . _ ~ + / = -"
    PASSWORDS[${user}]="${value}"
    printf '%s' "${value}" > "${WORK}/${user}"
    printf '%s=%s\n' "${key}" "${value}" >> "${WORK}/secrets.env"
done
if ! cmp -s <(grep -E '^REGISTRY_[A-Z]+_PASSWORD=' "${SECRETS_FILE}" 2>/dev/null) "${WORK}/secrets.env"; then
    { echo "# The users of the image registry. Written by install.sh; a changed password is applied by its next run."; cat "${WORK}/secrets.env"; } > "${WORK}/secrets.new"
    [ ! -e "${SECRETS_FILE}" ] || mv "${SECRETS_FILE}" "${SECRETS_FILE}.old"
    install -m 600 "${WORK}/secrets.new" "${SECRETS_FILE}" || fail "${SECRETS_FILE} cannot be written."
    echo "Passwords: written to ${SECRETS_FILE}"
fi
PASSWORDS_HASH="$(sha256sum < "${WORK}/secrets.env" | cut -c1-32)"

# ---------------------------------------------------------------------------
# The image of the registry and the folder on the share
# ---------------------------------------------------------------------------
ARCHIVE="${REGISTRY_SHARE_DIR}/bootstrap/${REGISTRY_IMAGE/:/-}.tar"
if ! docker image inspect "${REGISTRY_IMAGE}" >/dev/null 2>&1; then
    if [ -r "${ARCHIVE}" ] && docker load -q -i "${ARCHIVE}" >/dev/null 2>&1 && docker image inspect "${REGISTRY_IMAGE}" >/dev/null 2>&1; then
        echo "Image ${REGISTRY_IMAGE}: taken from ${ARCHIVE}"
    else
        echo "Building the image ${REGISTRY_IMAGE}"
        docker build -q -t "${REGISTRY_IMAGE}" "${REGISTRY_DIR}" >/dev/null || fail "docker build of the registry image failed."
    fi
fi
# as the user the share gives its files to: this user may not be allowed to write there
if [ ! -r "${ARCHIVE}" ]; then
    docker save -o "${WORK}/image.tar" "${REGISTRY_IMAGE}" || fail "docker save of ${REGISTRY_IMAGE} failed."
    docker run --rm -i --network none -u "${STORE_UID}:${STORE_GID}" -v "${share_parent}:/share" "${REGISTRY_IMAGE}" \
        sh -c 'd="/share/$1"; mkdir -p "$d/store" "$d/bootstrap" && cat > "$d/bootstrap/.new" && mv "$d/bootstrap/.new" "$d/bootstrap/$2"' \
        - "$(basename "${REGISTRY_SHARE_DIR}")" "$(basename "${ARCHIVE}")" < "${WORK}/image.tar" \
        || fail "${REGISTRY_SHARE_DIR} could not be made or written as uid ${STORE_UID}."
fi

"${KC[@]}" get namespace "${NAMESPACE}" >/dev/null 2>&1 || "${KC[@]}" create namespace "${NAMESPACE}" >/dev/null || fail "The namespace ${NAMESPACE} could not be made."
# the image folder of k3s is not readable without root: what is in it is written down in the cluster, on the node, which
# is a new object after a reinstall of k3s
in_place="$("${KC[@]}" get node "${REGISTRY_NODE}" -o jsonpath='{.metadata.annotations.gucef\.org/registry-archive}')"
NEW_IMAGE=false
if [ "${in_place}" != "${REGISTRY_IMAGE}" ]; then
    NEW_IMAGE=true
    echo "Putting the image of the registry into ${IMAGES_DIR} (sudo)"
    [ -f "${WORK}/image.tar" ] || docker save -o "${WORK}/image.tar" "${REGISTRY_IMAGE}" || fail "docker save of ${REGISTRY_IMAGE} failed."
    # k3s reads files that end in .tar; the name of the unfinished copy does not
    sudo install -D -m 0644 "${WORK}/image.tar" "${IMAGES_DIR}/gucef-registry.tar.new" \
        && sudo mv "${IMAGES_DIR}/gucef-registry.tar.new" "${IMAGES_DIR}/gucef-registry.tar" \
        && sudo k3s ctr images import "${IMAGES_DIR}/gucef-registry.tar" >/dev/null \
        && k3s_pin_image "${REGISTRY_IMAGE}" || fail "The image of the registry could not be given to k3s." "Run this again in a terminal, where sudo can ask for the password."
    "${KC[@]}" annotate node "${REGISTRY_NODE}" --overwrite "gucef.org/registry-archive=${REGISTRY_IMAGE}" >/dev/null || fail "The node could not be annotated."
fi

# ---------------------------------------------------------------------------
# The registry in the cluster
# ---------------------------------------------------------------------------
if [ "$("${KC[@]}" -n "${NAMESPACE}" get secret registry-users -o jsonpath='{.metadata.annotations.gucef\.org/passwords}' 2>/dev/null)" != "${PASSWORDS_HASH}" ]; then
    for user in admin push pull keeper; do
        docker run --rm -i --network none "${REGISTRY_IMAGE}" htpasswd -niB "${user}" < <(printf '%s\n' "${PASSWORDS[${user}]}") | grep "^${user}:" \
            || fail "htpasswd failed for ${user}."
    done > "${WORK}/htpasswd" || exit 1
    "${KC[@]}" -n "${NAMESPACE}" create secret generic registry-credentials --from-file=admin="${WORK}/admin" --from-file=push="${WORK}/push" \
        --from-file=pull="${WORK}/pull" --from-file=keeper="${WORK}/keeper" --dry-run=client -o yaml | "${KC[@]}" apply -f - >/dev/null \
        && "${KC[@]}" -n "${NAMESPACE}" create secret generic registry-users --from-file=htpasswd="${WORK}/htpasswd" --dry-run=client -o yaml \
        | "${KC[@]}" apply -f - >/dev/null || fail "The secrets of the registry could not be written."
    "${KC[@]}" -n "${NAMESPACE}" annotate secret registry-users --overwrite "gucef.org/passwords=${PASSWORDS_HASH}" >/dev/null || exit 1
fi
render_manifests > "${WORK}/registry.yaml"
"${KC[@]}" apply -f "${WORK}/registry.yaml" || fail "The manifests of the registry were not applied."
"${KC[@]}" -n "${NAMESPACE}" rollout status deployment/registry --timeout=600s || {
    "${KC[@]}" -n "${NAMESPACE}" logs deployment/registry --tail 5 >&2
    fail "The registry does not start (above)." "kubectl -n ${NAMESPACE} describe pod -l app=registry"
}
# what this machine needs to use it
printf '# Written by install.sh: the image registry the scripts of this checkout use\nREGISTRY_HOST=%s\nREGISTRY_PORT=%s\nREGISTRY_PREFIX=%s\n' \
    "${REGISTRY_HOST}" "${REGISTRY_PORT}" "${REGISTRY_PREFIX}" > "${REGISTRY_DIR}/installed.env"
registry_connect
printf 'user = "pull:%s"\n' "${PASSWORDS[pull]}" | curl -sf -m 30 -K - -o /dev/null "http://${REGISTRY_ENDPOINT}/v2/" || fail "The registry runs and refuses the login of the nodes."
"${KC[@]}" -n "${NAMESPACE}" rollout status deployment/registry-keeper --timeout=120s || fail "The keeper does not start." "kubectl -n ${NAMESPACE} logs deployment/registry-keeper"

# the image the registry ran on before: nothing uses it once the new one runs
! ${NEW_IMAGE} || k3s_unpin_older_versions "${REGISTRY_IMAGE}"

# ---------------------------------------------------------------------------
# The nodes: registries.yaml. What a node has is written on its object in the cluster, as the file needs root to read
# ---------------------------------------------------------------------------
NODE_ARGS=( --registry "${REGISTRY_HOST}:${REGISTRY_PORT}" --user pull --endpoint "127.0.0.1:${REGISTRY_PORT}" --endpoint "${REGISTRY_HOST}:${REGISTRY_PORT}" )
NODE_HASH="$(printf '%s\n' "${NODE_ARGS[*]}" "${PASSWORDS[pull]}" | sha256sum | cut -c1-32)"
node_done() { [ "$("${KC[@]}" get node "$1" -o jsonpath='{.metadata.annotations.gucef\.org/registry-settings}')" = "${NODE_HASH}" ]; }
mark_node() { "${KC[@]}" annotate node "$1" --overwrite "gucef.org/registry-settings=${NODE_HASH}" >/dev/null; }
OPEN_NODES=()
if ! node_done "${REGISTRY_NODE}"; then
    echo "Node ${REGISTRY_NODE}: /etc/rancher/k3s/registries.yaml, then a restart of k3s (sudo)"
    sudo bash "${K3S_DIR}/forgejo/registry/setup-node.sh" "${NODE_ARGS[@]}" --token-file "${WORK}/pull" || fail "This node was not configured to pull from the registry."
    for _ in $(seq 60); do "${KC[@]}" get --raw /readyz >/dev/null 2>&1 && break; sleep 2; done
    mark_node "${REGISTRY_NODE}" || fail "The cluster does not answer after the restart of k3s." "Run this again when it does: what is done stays done."
fi
for node in $("${KC[@]}" get nodes -o jsonpath='{range .items[*]}{.metadata.name}{"\n"}{end}'); do
    node_done "${node}" && continue
    if [ "${REGISTRY_SETUP_AGENTS}" != "true" ] || [ "$("${KC[@]}" get node "${node}" -o jsonpath='{.status.conditions[?(@.type=="Ready")].status}')" != "True" ]; then
        OPEN_NODES+=( "${node}" )
        continue
    fi
    echo "Node ${node}: registries.yaml through a job on the node, then a restart of its k3s agent"
    "${KC[@]}" -n "${NAMESPACE}" create configmap registry-node-setup --from-file=setup-node.sh="${K3S_DIR}/forgejo/registry/setup-node.sh" \
        --dry-run=client -o yaml | "${KC[@]}" apply -f - >/dev/null || fail "The script for the nodes could not be stored."
    NODE_NAME="${node}" SETUP_ARGS="${NODE_ARGS[*]}"
    "${KC[@]}" -n "${NAMESPACE}" delete job "registry-node-${node}" --ignore-not-found >/dev/null
    render "${REGISTRY_DIR}/node-job.yaml.tmpl" NODE_NAME SETUP_ARGS | "${KC[@]}" apply -f - >/dev/null || fail "The job for ${node} was not accepted."
    if "${KC[@]}" -n "${NAMESPACE}" wait --for=condition=complete "job/registry-node-${node}" --timeout=240s >/dev/null 2>&1; then
        mark_node "${node}"
        "${KC[@]}" -n "${NAMESPACE}" delete job "registry-node-${node}" >/dev/null
    else
        "${KC[@]}" -n "${NAMESPACE}" logs "job/registry-node-${node}" --tail 5 >&2
        OPEN_NODES+=( "${node}" )
    fi
done
"${KC[@]}" -n "${NAMESPACE}" delete configmap registry-node-setup --ignore-not-found >/dev/null

# ---------------------------------------------------------------------------
# The images and the workloads
# ---------------------------------------------------------------------------
NOTES=()
# the restart of k3s can take the registry with it for a moment
for _ in $(seq 60); do
    printf 'user = "pull:%s"\n' "${PASSWORDS[pull]}" | curl -sf -m 10 -K - -o /dev/null "http://${REGISTRY_ENDPOINT}/v2/" && break
    sleep 5
done
if ${SERVICES}; then
    echo
    echo "Filling the registry"
    bash "${REGISTRY_DIR}/fill.sh" || NOTES+=( "Images are missing (above). After a fix: run this again, or fill.sh." )
    echo
    bash "${REGISTRY_DIR}/move.sh" || NOTES+=( "Workloads were not moved (above). After a fix: run this again, or move.sh." )
    echo
fi

# ---------------------------------------------------------------------------
# CI
# ---------------------------------------------------------------------------
if "${KC[@]}" -n forgejo get deployment forgejo >/dev/null 2>&1; then
    if ! KUBECONFIG_PATH="${KC[2]}" bash "${K3S_DIR}/forgejo/publish-setup.sh" --image-registry; then
        NOTES+=( "The CI settings were not written (above): run this again, or forgejo/publish-setup.sh --image-registry." )
    fi
    if "${KC[@]}" -n forgejo get configmap forgejo-runner-oci-config >/dev/null 2>&1 \
        && ! "${KC[@]}" -n forgejo get configmap forgejo-runner-oci-config -o jsonpath='{.data.buildkitd\.toml}' | grep -Fq "registry.${NAMESPACE}.svc.cluster.local:${REGISTRY_PORT}"; then
        KUBECONFIG_PATH="${KC[2]}" bash "${K3S_DIR}/forgejo/runner/setup.sh" --oci \
            || NOTES+=( "The image runner was not updated (above): run forgejo/runner/setup.sh --oci." )
    fi
else
    echo "Forgejo is not installed: CI does not make images yet. Run this again after forgejo/setup.sh (setup.sh does)."
fi

echo
echo "The image registry runs."
echo "  Web page   http://${REGISTRY_HOST}:${REGISTRY_PORT}/   user admin, password REGISTRY_ADMIN_PASSWORD in ${SECRETS_FILE}"
echo "  Images     ${REGISTRY_HOST}:${REGISTRY_PORT}/${REGISTRY_PREFIX}/<name>-<deb|rpm>-cxx<NN>-<arch>:<version>, stored in ${REGISTRY_SHARE_DIR}/store"
[ ${#OPEN_NODES[@]} -eq 0 ] || echo "  NOTE: not configured to pull from it: ${OPEN_NODES[*]}. Run this again when the node is up."
[ ${#NOTES[@]} -eq 0 ] || { printf '  OPEN: %s\n' "${NOTES[@]}" >&2; exit 1; }
