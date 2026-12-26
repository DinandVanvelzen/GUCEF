#!/bin/bash
# ---------------------------------------------------------------------------
# Delivers an image made on this machine to k3s. Sourced by the build-image.sh scripts, not executed. The sourcing
# script defines fail().
#
#   image_deliver      with the image registry of the cluster (../registry) installed: pushes the image to it. Without it:
#                      imports the image into the containerd of k3s on this machine
#
# Whether k3s has an image is asked of the cluster on every run. Nothing is remembered about earlier imports: k3s
# removes images that no container uses when its disk fills up, and with imagePullPolicy Never they do not come back. An
# imported image is therefore pinned, which the image garbage collection respects.
# ---------------------------------------------------------------------------

# shellcheck source=registry.sh
source "$(dirname "${BASH_SOURCE[0]}")/registry.sh"

if [ -z "${K3S_IMAGE_KUBECONFIG:-}" ]; then
    K3S_IMAGE_KUBECONFIG="/etc/rancher/k3s/k3s.yaml"
    [ -r "${K3S_IMAGE_KUBECONFIG}" ] || [ ! -r "${HOME}/.kube/config" ] || K3S_IMAGE_KUBECONFIG="${HOME}/.kube/config"
fi

# The name containerd stores an image under: docker.io/library/<name> for a name without a namespace, docker.io/<name>
# for one with a namespace, and the name itself when it starts with a registry host.
#   image_full_name <name[:tag]>
image_full_name()
{
    local first="${1%%/*}"
    if [[ "$1" != */* ]]; then
        echo "docker.io/library/$1"
    elif [[ "${first}" != *.* && "${first}" != *:* && "${first}" != "localhost" ]]; then
        echo "docker.io/$1"
    else
        echo "$1"
    fi
}

# The full names of the images the pods and workloads of the cluster use, one per line. Fails when the cluster does not
# answer.
cluster_images()
{
    local images image
    images="$(kubectl --kubeconfig "${K3S_IMAGE_KUBECONFIG}" get pods,deployments,statefulsets,daemonsets,jobs,cronjobs -A \
        -o jsonpath='{range .items[*]}{range ..containers[*]}{.image}{"\n"}{end}{range ..initContainers[*]}{.image}{"\n"}{end}{end}' 2>/dev/null)" || return 1
    while read -r image; do
        [ -z "${image}" ] || image_full_name "${image}"
    done <<< "${images}" | sort -u
}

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
    } | grep -Fx "$(image_full_name "$1")" >/dev/null
}

# Pins an image in containerd, so that the kubelet does not remove it. Asks for sudo.
#   k3s_pin_image <name:tag>
k3s_pin_image()
{
    sudo k3s ctr images label "$(image_full_name "$1")" io.cri-containerd.pinned=pinned </dev/null >/dev/null
}

# Takes the pin off the other versions of the image that nothing in the cluster uses, or they would stay forever.
#   k3s_unpin_older_versions <name:tag>
k3s_unpin_older_versions()
{
    local full used other
    full="$(image_full_name "$1")"
    used="$(cluster_images)" || return 0
    sudo k3s ctr images ls -q </dev/null 2>/dev/null | grep -F "${full%:*}:" | grep -Fvx "${full}" | while read -r other; do
        grep -Fxq "${other}" <<< "${used}" || sudo k3s ctr images label "${other}" io.cri-containerd.pinned= </dev/null >/dev/null 2>&1
    done
    return 0
}

# Imports and pins the image unless k3s is known to have it; importing one that is there changes nothing. Asks for sudo.
# Then removes the older versions from docker: not before, as docker may hold the only copy of the version that is
# deployed.
#   k3s_import_image <name:tag> <force: true|false>
k3s_import_image()
{
    local image="$1" force="$2"
    if [ "${force}" = "true" ] || ! k3s_has_image "${image}"; then
        echo "Importing ${image} into k3s (sudo k3s ctr images import)"
        ( set -o pipefail; docker save "${image}" | sudo k3s ctr images import - >/dev/null ) \
            || fail "Importing ${image} into k3s failed." "The image is in docker; run this again in a terminal, where sudo can ask for the password."
        k3s_pin_image "${image}" \
            || fail "${image} is imported but not pinned: k3s would remove it when its disk fills up." "Run ../common/restore-images.sh."
        k3s_unpin_older_versions "${image}"
    fi
    docker_remove_older_versions "${image}"
}

# When an image was made, in nanoseconds; nothing when docker does not have it
#   docker_image_time <name:tag>
docker_image_time()
{
    local created
    created="$(docker image inspect --format '{{.Created}}' "$1" 2>/dev/null)" && [ -n "${created}" ] && date -d "${created}" +%s%N 2>/dev/null
}

# The image of docker for a name of the registry: the one a workload of the cluster runs, else the newest. Only images made
# or imported here, whose names have no registry host. Fails when docker has none.
#   docker_copy_of <name in the registry>
docker_copy_of()
{
    local used image time best="" best_time=0 best_used=false is_used
    used="$(cluster_images)" || used=""
    while read -r image; do
        [ "$(registry_name_of "${image}")" = "$1" ] && [[ "$(image_full_name "${image}")" == docker.io/* ]] || continue
        time="$(docker_image_time "${image}" </dev/null)"
        [ -n "${time}" ] || continue
        is_used=false
        ! grep -Fxq "$(image_full_name "${image}")" <<< "${used}" || is_used=true
        if [ -z "${best}" ] || { ${is_used} && ! ${best_used}; } || { [ "${is_used}" = "${best_used}" ] && [ "${time}" -gt "${best_time}" ]; }; then
            best="${image}" best_time="${time}" best_used="${is_used}"
        fi
    done < <(docker images --format '{{.Repository}}:{{.Tag}}' | grep -v '<none>')
    [ -n "${best}" ] && echo "${best}"
}

# Removes the versions of the image that are older than it from docker, except those a workload of the cluster uses.
# Removes nothing when the cluster does not say what it uses.
#   docker_remove_older_versions <name:tag>
docker_remove_older_versions()
{
    local used other time other_time
    used="$(cluster_images)" || return 0
    time="$(docker_image_time "$1")"
    [ -n "${time}" ] || return 0
    docker images "${1%:*}" --format '{{.Repository}}:{{.Tag}}' | grep -Fvx "$1" | grep -v ':<none>$' | while read -r other; do
        other_time="$(docker_image_time "${other}" </dev/null)"
        [ -n "${other_time}" ] && [ "${other_time}" -lt "${time}" ] || continue
        grep -Fxq "$(image_full_name "${other}")" <<< "${used}" || docker rmi "${other}" </dev/null >/dev/null 2>&1
    done
    return 0
}

# Brings the image to where the cluster takes it from, and sets IMAGE_REF to the reference the manifests use:
# <registry>/<name>:latest@<digest> after a push, <name:tag> after an import. image_pull_policy says the policy for it.
#   image_deliver <name:tag> <force import: true|false> [<name in the registry>]
image_deliver()
{
    if registry_installed; then
        registry_push "$1" "${3:-}"
        docker_remove_older_versions "$1"
    else
        k3s_import_image "$1" "$2"
        IMAGE_REF="$1"
    fi
}

# IfNotPresent for an image of a registry; Never for an imported one, whose name could be somebody else's on Docker Hub.
#   image_pull_policy <image reference>
image_pull_policy()
{
    local first="${1%%/*}"
    if [[ "$1" == */* && ( "${first}" == *.* || "${first}" == *:* ) ]]; then echo IfNotPresent; else echo Never; fi
}
