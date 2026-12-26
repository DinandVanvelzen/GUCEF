#!/bin/bash
# ---------------------------------------------------------------------------
# Makes sure k3s on this machine has, and keeps, every image its workloads expect to find locally.
#
# A workload with imagePullPolicy Never has no registry to pull from, and the kubelet removes images that no container
# uses when the disk of the images fills up. This script takes each such image from docker into the containerd of k3s
# when it is missing there, and pins it: a pinned image is not removed by the image garbage collection.
#
# Usage: restore-images.sh [--dry-run]
#   --dry-run  list the images and whether docker has them; changes nothing, needs no root
#
# Run as the user that owns docker and kubectl access; sudo is used for the containerd of k3s only. Running it again
# changes nothing. Exit code 0 when every image is in place and pinned, 1 when one is missing or a step failed.
# ---------------------------------------------------------------------------
set -uo pipefail

export KUBECONFIG="${KUBECONFIG:-/etc/rancher/k3s/k3s.yaml}"
DRY_RUN=false
case "${1:-}" in
    --dry-run) DRY_RUN=true ;;
    "") ;;
    *) echo "usage: $0 [--dry-run]" >&2; exit 2 ;;
esac

# the images of all workloads that never pull, one per line
never_pulled_images()
{
    local template='{range .items[*]}{range .spec.template.spec.initContainers[*]}{.imagePullPolicy}{" "}{.image}{"\n"}{end}{range .spec.template.spec.containers[*]}{.imagePullPolicy}{" "}{.image}{"\n"}{end}{range .spec.jobTemplate.spec.template.spec.initContainers[*]}{.imagePullPolicy}{" "}{.image}{"\n"}{end}{range .spec.jobTemplate.spec.template.spec.containers[*]}{.imagePullPolicy}{" "}{.image}{"\n"}{end}{end}'
    local kind
    for kind in deployments statefulsets daemonsets cronjobs; do
        kubectl get "${kind}" --all-namespaces -o jsonpath="${template}" || return 1
    done | sed -n 's/^Never //p' | sort -u
}

# shellcheck source=image-import.sh
source "$(dirname "${BASH_SOURCE[0]}")/image-import.sh"

images="$(never_pulled_images)" || { echo "restore-images: the workloads of the cluster could not be read" >&2; exit 1; }
[ -n "${images}" ] || { echo "No workload uses imagePullPolicy Never."; exit 0; }

if ! ${DRY_RUN}; then
    sudo -v || { echo "restore-images: sudo is needed for the containerd of k3s" >&2; exit 1; }
    present="$(sudo k3s ctr images ls -q)" || { echo "restore-images: k3s did not list its images" >&2; exit 1; }
fi

failed=0
while read -r image; do
    ref="$(image_full_name "${image}")"
    short="${ref#docker.io/library/}"
    short="${short#docker.io/}"
    in_docker=false
    docker image inspect "${short}" >/dev/null 2>&1 && in_docker=true

    if ${DRY_RUN}; then
        if ${in_docker}; then echo "in docker      ${ref}"; else echo "NOT IN DOCKER  ${ref}"; fi
        continue
    fi

    if ! grep -Fxq "${ref}" <<<"${present}"; then
        if ! ${in_docker}; then
            echo "MISSING        ${ref}  (not in docker either: build it, then run this again)"
            failed=1
            continue
        fi
        echo "importing      ${ref}"
        if ! docker save "${short}" | sudo k3s ctr images import - >/dev/null; then
            echo "FAILED         ${ref}  (import)"
            failed=1
            continue
        fi
    fi

    if sudo k3s ctr images label "${ref}" io.cri-containerd.pinned=pinned </dev/null >/dev/null \
        && sudo k3s crictl inspecti "${ref}" </dev/null 2>/dev/null | grep -Eq '"pinned": *true'; then
        echo "pinned         ${ref}"
    else
        echo "NOT PINNED     ${ref}"
        failed=1
    fi
done <<<"${images}"

exit ${failed}
