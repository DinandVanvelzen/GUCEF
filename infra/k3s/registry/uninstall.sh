#!/bin/bash
# ---------------------------------------------------------------------------
# Removes the image registry from the cluster. The images on the share, the passwords (secrets.env) and config.env stay: a
# later install.sh brings the registry back with everything in it.
#
# Refuses while a workload uses an image of the registry, because its nodes could not pull it again.
#
# Usage: ./uninstall.sh [--force]
#   --force  remove it although workloads use its images
# The entry in /etc/rancher/k3s/registries.yaml of the nodes stays; it does nothing without the registry.
# ---------------------------------------------------------------------------
source "$(dirname "${BASH_SOURCE[0]}")/lib.sh"
FORCE=false
case "${1:-}" in
    --force) FORCE=true ;;
    "") ;;
    *) echo "Usage: $0 [--force]" >&2; exit 2 ;;
esac
load_settings

used="$(cluster_images)" || fail "The cluster does not say which images it uses." "Nothing was removed."
used="$(grep -F "${REGISTRY_HOST}:${REGISTRY_PORT}/" <<< "${used}")"
if [ -n "${used}" ] && ! ${FORCE}; then
    printf '%s\n' "${used}" >&2
    fail "The cluster uses these images of the registry." "Nothing was removed. --force removes the registry anyway."
fi
"${KC[@]}" delete namespace "${NAMESPACE}" --ignore-not-found || fail "The namespace ${NAMESPACE} could not be removed."
"${KC[@]}" delete clusterrolebinding,clusterrole registry-keeper --ignore-not-found
if [ -n "$("${KC[@]}" get node "${REGISTRY_NODE}" -o jsonpath='{.metadata.annotations.gucef\.org/registry-archive}' 2>/dev/null)" ]; then
    echo "Removing the image of the registry from the image folder of k3s (sudo)"
    sudo rm -f /var/lib/rancher/k3s/agent/images/gucef-registry.tar \
        && "${KC[@]}" annotate node "${REGISTRY_NODE}" gucef.org/registry-archive- >/dev/null
fi
rm -f "${REGISTRY_DIR}/installed.env"
echo "The registry is removed. Kept: the images in ${REGISTRY_SHARE_DIR} and the passwords in ${REGISTRY_DIR}/secrets.env"
