#!/bin/bash
# ---------------------------------------------------------------------------
# Brings an image made on this machine into the containerd of k3s. Sourced by the build-image.sh scripts, not executed.
# The sourcing script defines fail().
#
# Whether k3s has the image is asked of the cluster on every run. Nothing is remembered about earlier imports: k3s
# removes images that no container uses when its disk fills up, and with imagePullPolicy Never they do not come back.
# ---------------------------------------------------------------------------

K3S_IMAGE_KUBECONFIG="${K3S_IMAGE_KUBECONFIG:-/etc/rancher/k3s/k3s.yaml}"

# True when the cluster shows that this node has the image. Needs no root. False can also mean "not known": the list of
# images of a node is capped (50, the largest), so an image that is not on it can still be there. A running container
# is proof as well.
#   k3s_has_image <name:tag>
k3s_has_image()
{
    local node
    node="$(hostname | tr '[:upper:]' '[:lower:]')"
    {
        kubectl --kubeconfig "${K3S_IMAGE_KUBECONFIG}" get node "${node}" \
            -o jsonpath='{range .status.images[*]}{range .names[*]}{@}{"\n"}{end}{end}' 2>/dev/null
        kubectl --kubeconfig "${K3S_IMAGE_KUBECONFIG}" get pods -A --field-selector "spec.nodeName=${node}" \
            -o jsonpath='{range .items[*].status.containerStatuses[?(@.state.running)]}{.image}{"\n"}{end}' 2>/dev/null
    } | grep -Fx "docker.io/library/$1" >/dev/null
}

# Imports the image unless k3s is known to have it; importing one that is there changes nothing. Asks for sudo. Then
# removes the older versions from docker: not before, as docker may hold the only copy of the version that is deployed.
#   k3s_import_image <name:tag> <force: true|false>
k3s_import_image()
{
    local image="$1" force="$2"
    if [ "${force}" = "true" ] || ! k3s_has_image "${image}"; then
        echo "Importing ${image} into k3s (sudo k3s ctr images import)"
        ( set -o pipefail; docker save "${image}" | sudo k3s ctr images import - >/dev/null ) \
            || fail "Importing ${image} into k3s failed." "The image is in docker; run this again in a terminal, where sudo can ask for the password."
    fi
    docker_remove_older_versions "${image}"
}

#   docker_remove_older_versions <name:tag>
docker_remove_older_versions()
{
    docker images "${1%%:*}" --format '{{.Repository}}:{{.Tag}}' | grep -Fvx "$1" | xargs -r docker rmi >/dev/null 2>&1
    return 0
}
