#!/bin/bash
# ---------------------------------------------------------------------------
# Fills the image registry with every image it lacks, as 'latest', from docker: the version a workload runs, else the newest.
# What the registry has is left alone, so a second run does only what failed or is missing. One failure does not stop the
# others. install.sh runs it.
#
# The images of our own programs are made by CI from the versioned packages it publishes, the ones a native install uses
# (projects/CI/matrix/images.json). Nothing here compiles them: one that neither the registry nor docker has comes with the next run of CI. The
# images without a package of ours (the development base, the Jenkins server, the call bridge) are built from their Dockerfile.
#
# Usage: ./fill.sh [--build] [<name>...]
#        ./fill.sh --from-docker <name:tag>[=<name in the registry>]...
#        ./fill.sh --list
#   <name>         only these images (names of --list; default: all of them)
#   --build        with names: build these from their Dockerfile, also when the registry or docker has them
#   --from-docker  push exactly these images of docker
#   --list         the names, what the registry has, and where a missing image would come from; changes nothing
# ---------------------------------------------------------------------------
[ "$(id -u)" -ne 0 ] || { echo "ERROR: Run this as your own user, not as root or through sudo." >&2; exit 1; }
source "$(dirname "${BASH_SOURCE[0]}")/lib.sh"
# the programs of an image run as a user that does not own its files: they have to be readable for everybody
umask 022

# name | name in the registry | script that builds it, relative to infra/k3s; empty: made by CI from packages
IMAGES=(
    "jenkins-server|jenkins-server-base|jenkins/create_jenkins_server_image.sh"
    "call-bridge|gucef-lk-bridge|livekit/bot-bridge/build-image.sh"
    "asset-store-service|asset-store-service|"
    "irc-hub|gucef-irc-hub|"
    "asset-tools|gucef-asset-tools|"
    "device-tools|gucef-mcp-devices|"
    "web-tools|gucef-mcp-web|"
    "picture-tool|gucef-mcp-image|"
)
# the picture server is a program per kind of processor: that of this machine
arch="$(nvidia-smi --query-gpu=compute_cap --format=csv,noheader 2>/dev/null | sort -V | head -n 1 | tr -d '. ')"
[[ "${arch}" =~ ^[0-9]{2,3}$ ]] && arch="cuda${arch}" || arch="cpu"
IMAGES+=( "sd-server|gucef-sd-server-${arch}|" )
# the largest, and no service waits for it
IMAGES+=( "dev-base|github-gucef-dev-base|gucef_dev/create_github_gucef_dev_base_image.sh" )

usage() { sed -n '/^# Usage/,/^# ----/p' "${BASH_SOURCE[0]}" | sed '$d; s/^# \{0,1\}//'; }
BUILD=false
FROM_DOCKER=false
LIST=false
WANTED=()
while [ $# -gt 0 ]; do
    case "$1" in
        --build) BUILD=true ;;
        --from-docker) FROM_DOCKER=true ;;
        --list) LIST=true ;;
        -h|--help) usage; exit 0 ;;
        -*) usage >&2; exit 2 ;;
        *) WANTED+=( "$1" ) ;;
    esac
    shift
done
if registry_installed; then
    registry_connect
elif ! ${LIST}; then
    fail "The image registry is not installed." "Run ${REGISTRY_DIR}/install.sh first."
fi

if ${FROM_DOCKER}; then
    [ ${#WANTED[@]} -gt 0 ] || { usage >&2; exit 2; }
    failed=()
    for image in "${WANTED[@]}"; do
        name=""
        [[ "${image}" != *=* ]] || name="${image#*=}"
        ( registry_push "${image%%=*}" "${name}" && echo "${IMAGE_REF}" ) || failed+=( "${image}" )
    done
    [ ${#failed[@]} -eq 0 ] || fail "Not pushed: ${failed[*]}"
    exit 0
fi

known=" "
for entry in "${IMAGES[@]}"; do known+="${entry%%|*} "; done
! ${BUILD} || [ ${#WANTED[@]} -gt 0 ] || { usage >&2; exit 2; }
for name in "${WANTED[@]}"; do
    [[ "${known}" == *" ${name} "* ]] || fail "There is no image '${name}'." "Known:${known}"
done

DONE=() FAILED=() WAITING=()
for entry in "${IMAGES[@]}"; do
    IFS='|' read -r name registry_name script <<< "${entry}"
    [ ${#WANTED[@]} -eq 0 ] || [[ " ${WANTED[*]} " == *" ${name} "* ]] || continue
    if ${BUILD} && [ -z "${script}" ]; then
        echo "${name}: made by CI from the published packages, not here" >&2
        FAILED+=( "${name}" )
        continue
    fi
    if ! ${BUILD}; then
        if registry_images "${registry_name}"; then
            echo "${name}: in the registry"
            continue
        fi
        copy="$(docker_copy_of "${registry_name}")" || copy=""
        if ${LIST}; then
            if [ -n "${copy}" ]; then echo "${name}: missing, in docker as ${copy}"
            elif [ -n "${script}" ]; then echo "${name}: missing, to be built from its Dockerfile"
            else echo "${name}: missing, to be made by CI from the published packages"; fi
            continue
        fi
        if [ -n "${copy}" ]; then
            echo "${name}: from docker, ${copy}"
            if ( registry_push "${copy}" "${registry_name}" >/dev/null ); then DONE+=( "${name}" ); else FAILED+=( "${name}" ); fi
            continue
        fi
        if [ -z "${script}" ]; then
            echo "${name}: docker does not have it; CI makes it from the published packages"
            # asked for by name it is an error, else there is nothing to repair here
            if [ ${#WANTED[@]} -gt 0 ]; then FAILED+=( "${name}" ); else WAITING+=( "${name}" ); fi
            continue
        fi
    fi
    echo "${name}: building"
    if ( cd "$(dirname "${K3S_DIR}/${script}")" && bash "./$(basename "${script}")" --build </dev/null ) && registry_images "${registry_name}"; then
        DONE+=( "${name}" )
    else
        FAILED+=( "${name}" )
    fi
done
${LIST} && exit 0

echo
[ ${#DONE[@]} -eq 0 ] || echo "Put into the registry: ${DONE[*]}"
[ ${#WAITING[@]} -eq 0 ] || echo "Not there until CI has published its packages and made the image: ${WAITING[*]}"
[ ${#FAILED[@]} -eq 0 ] || fail "Not in the registry: ${FAILED[*]} (their messages are above)." "Run this again when the cause is gone: it does only what is missing."
[ $((${#WANTED[@]} + ${#WAITING[@]})) -gt 0 ] || echo "The registry has every image."
