#!/bin/bash
# ---------------------------------------------------------------------------
# The image registry of the cluster (../registry) for the scripts that build and deploy images. Sourced, not executed. The
# sourcing script defines fail().
#
# ../registry/install.sh writes what is needed to use it: installed.env (REGISTRY_HOST, REGISTRY_PORT, REGISTRY_PREFIX) and
# secrets.env (the passwords, mode 0600), both gitignored. On a machine without them there is no registry to use. The
# environment variable REGISTRY_KIT_DIR names another folder with these files (for the tests).
# ---------------------------------------------------------------------------

REGISTRY_KIT_DIR="${REGISTRY_KIT_DIR:-$(cd "$(dirname "${BASH_SOURCE[0]}")/../registry" 2>/dev/null && pwd)}"

# a value of a KEY=value file, which is not run
#   registry_value <file> <key>
registry_value()
{
    [ -r "$1" ] || return 0
    sed -n "s/\r\$//; s/^$2=//p" "$1" | tail -n 1 | sed 's/^"\(.*\)"$/\1/'
}

registry_installed()
{
    [ -f "${REGISTRY_KIT_DIR}/installed.env" ]
}

# Sets REGISTRY_BASE (what image references begin with: host:port/prefix) and REGISTRY_ENDPOINT (host:port this machine
# reaches it at). A node reaches it on its loopback address, which docker accepts without TLS and without configuration.
registry_connect()
{
    local host port prefix candidate code
    host="$(registry_value "${REGISTRY_KIT_DIR}/installed.env" REGISTRY_HOST)"
    port="$(registry_value "${REGISTRY_KIT_DIR}/installed.env" REGISTRY_PORT)"
    prefix="$(registry_value "${REGISTRY_KIT_DIR}/installed.env" REGISTRY_PREFIX)"
    [ -n "${host}" ] && [ -n "${port}" ] && [ -n "${prefix}" ] || fail "${REGISTRY_KIT_DIR}/installed.env is not complete." "Run registry/install.sh again."
    REGISTRY_BASE="${host}:${port}/${prefix}"
    for candidate in "127.0.0.1:${port}" "${host}:${port}"; do
        code="$(curl -s -o /dev/null -m 10 -w '%{http_code}' "http://${candidate}/v2/")" || code=000
        if [ "${code}" = "401" ] || [ "${code}" = "200" ]; then
            REGISTRY_ENDPOINT="${candidate}"
            return 0
        fi
    done
    fail "The image registry does not answer on port ${port}." "kubectl -n registry get pods; kubectl -n registry logs deployment/registry"
}

# The name of an image in the registry says what it runs on and what it is made of: <name>-<deb|rpm>-cxx<NN>-<amd64|arm64>, so
# that every variant has a 'latest' of its own. Images without a C++ program of ours have no cxx part. Every function below
# takes the plain name or this one. CI makes the same name (projects/CI/scripts/ci_image_plan.py).
# IMAGE_FORMAT (default deb), IMAGE_CXX (17) and IMAGE_ARCH (that of this machine) choose another variant.
#   registry_repository <name>
registry_repository()
{
    local cxx="-cxx${IMAGE_CXX:-17}" arch="${IMAGE_ARCH:-}"
    if [[ "$1" =~ -(deb|rpm)(-cxx(98|11|14|17|20|23))?-(amd64|arm64)(-dbg)?$ ]]; then
        echo "$1"
        return 0
    fi
    if [ -z "${arch}" ]; then
        arch="$(uname -m)"
        case "${arch}" in x86_64) arch=amd64 ;; aarch64) arch=arm64 ;; esac
    fi
    case "$1" in github-gucef-dev-base|jenkins-server-base|gucef-lk-bridge|gucef-sd-server*) cxx="" ;; esac
    echo "$1-${IMAGE_FORMAT:-deb}${cxx}-${arch}"
}

# The digest of an image of the registry, empty when it is not there. The login goes to curl on its standard input.
#   registry_digest <name> <tag>
registry_digest()
{
    printf 'user = "push:%s"\n' "$(registry_value "${REGISTRY_KIT_DIR}/secrets.env" REGISTRY_PUSH_PASSWORD)" \
        | curl -s -m 30 -I -K - \
            -H 'Accept: application/vnd.oci.image.index.v1+json, application/vnd.oci.image.manifest.v1+json, application/vnd.docker.distribution.manifest.list.v2+json, application/vnd.docker.distribution.manifest.v2+json' \
            "http://${REGISTRY_ENDPOINT}/v2/${REGISTRY_BASE#*/}/$(registry_repository "$1")/manifests/$2" \
        | tr -d '\r' | awk 'NR == 1 && $2 != 200 { exit } tolower($1) == "docker-content-digest:" { print $2 }' | grep -x 'sha256:[0-9a-f]\{64\}'
}

# Sets IMAGE_REF to <registry>/<name>:latest@<digest>, the reference that follows 'latest' and names one exact image: a pod
# that has it on its node starts without the registry. Fails when the registry has no 'latest' of the image.
#   registry_latest <name>
registry_latest()
{
    local digest
    registry_installed || return 1
    registry_connect
    digest="$(registry_digest "$1" latest)" || return 1
    IMAGE_REF="${REGISTRY_BASE}/$(registry_repository "$1"):latest@${digest}"
}

# The images CI built, for the build-image.sh scripts: sets IMAGE_REFS to the 'latest' of every name, separated by spaces.
# Fails without a registry, or when it does not have all of them.
#   registry_images <name>...
registry_images()
{
    local name
    IMAGE_REFS=""
    registry_installed || return 1
    for name in "$@"; do
        registry_latest "${name}" || return 1
        IMAGE_REFS="${IMAGE_REFS:+${IMAGE_REFS} }${IMAGE_REF}"
    done
}

# The plain name of an image: the last part of its name. The picture server is a program per kind of processor,
# which its version ends with (-cuda86, -cpu); here the name says it, as one 'latest' cannot name both.
#   registry_name_of <image reference>
registry_name_of()
{
    local name="${1%%@*}" tag=""
    name="${name##*/}"
    [[ "${name}" != *:* ]] || tag="${name#*:}"
    name="${name%%:*}"
    [[ "${name}" != "gucef-sd-server" || ! "${tag}" =~ -(cuda[0-9]+|cpu)$ ]] || name+="-${BASH_REMATCH[1]}"
    echo "${name}"
}

# Pushes one tag of an image of docker, with the login of the folder that is given
#   registry_push_tag <name:tag> <name in the registry>:<tag> <docker config folder>
registry_push_tag()
{
    local target="${REGISTRY_ENDPOINT}/${REGISTRY_BASE#*/}/$2" pushed=true
    docker tag "$1" "${target}" && DOCKER_CONFIG="$3" docker push -q "${target}" >/dev/null </dev/null || pushed=false
    docker rmi "${target}" >/dev/null 2>&1
    ${pushed}
}

# Pushes an image of docker under its own tag and as 'latest', and sets IMAGE_REF to the 'latest'. The tag is id-<image id>
# for an image that has only 'latest', and when another image has the tag (two builds of a checkout with uncommitted changes):
# that image stays as it is. The name in the registry is the variant (registry_repository) of registry_name_of, or of the name
# that is given.
# With 'keep' an existing 'latest' stays as well, and IMAGE_REF is <registry>/<name>:<tag>@<digest>: exactly this image,
# which does not follow 'latest'.
#   registry_push <name:tag> [<name in the registry>] [keep]
registry_push()
{
    local image="$1" name="${2:-$(registry_name_of "$1")}" keep="${3:-}" tag id password work tags pushed=true there digest=""
    tag="${image##*/}"
    id="id-$(docker image inspect --format '{{.Id}}' "${image}" 2>/dev/null | sed 's/^sha256://' | cut -c1-12)"
    name="$(registry_repository "${name}")"
    [ "${id}" != "id-" ] || fail "${image} is not in docker."
    # an image without a version of its own gets one from its content: every image in the registry keeps a tag
    [[ "${tag}" == *:* ]] && [ "${tag##*:}" != "latest" ] && tag="${tag##*:}" || tag="${id}"
    registry_connect
    password="$(registry_value "${REGISTRY_KIT_DIR}/secrets.env" REGISTRY_PUSH_PASSWORD)"
    [ -n "${password}" ] || fail "${REGISTRY_KIT_DIR}/secrets.env has no REGISTRY_PUSH_PASSWORD." "Run registry/install.sh again."
    # the login only for this push, in a private folder
    work="$(umask 077 && mktemp -d)" || fail "No temporary folder."
    printf '{"auths":{"%s":{"auth":"%s"}}}\n' "${REGISTRY_ENDPOINT}" "$(printf 'push:%s' "${password}" | base64 -w0)" > "${work}/config.json"
    tags="${tag}"
    there="$(registry_digest "${name}" "${tag}")" || there=""      # the caller may run with set -e
    if [ -n "${there}" ] && [ "${tag}" != "${id}" ]; then
        # the tag is taken, by this image or by another one, which keeps it
        registry_push_tag "${image}" "${name}:${id}" "${work}" || pushed=false
        [ "$(registry_digest "${name}" "${id}")" = "${there}" ] || tag="${id}"
        tags=""
    fi
    [ "${keep}" = "keep" ] && [ -n "$(registry_digest "${name}" latest)" ] || tags+=" latest"
    echo "Pushing ${image} to ${REGISTRY_BASE}/${name}:${tag}"
    # the version first: 'latest' never names an image that has no tag of its own
    for there in ${tags}; do
        ${pushed} && registry_push_tag "${image}" "${name}:${there}" "${work}" || { pushed=false; break; }
    done
    rm -rf "${work}"
    ${pushed} || fail "Pushing ${image} to the image registry failed."
    if [ "${keep}" = "keep" ]; then
        digest="$(registry_digest "${name}" "${tag}")" || fail "The registry does not name the image that was pushed (${name}:${tag})."
        IMAGE_REF="${REGISTRY_BASE}/${name}:${tag}@${digest}"
    else
        registry_latest "${name}" || fail "The registry does not name the image that was pushed (${name}:latest)."
    fi
}
