#!/bin/bash
# ---------------------------------------------------------------------------
# Builds the sandbox image of a coding agent client: sourced by openharness-install.sh and trueforge-install.sh, which
# set
#   AGENT_NAME    openharness: the image is gucef-openharness-agent:<hash of the inputs> and :local
#   AGENT_TITLE   OpenHarness
#   CONTEXT_DIR   the build context, with its Dockerfile (its last "ARG BASE_IMAGE=" is the default base image)
#   INPUTS        the files of the context that make the image what it is
#   DOCKER        the docker command
#   BASE_IMAGE    the base image to use instead of the default; empty: the default
# and pass their arguments. Options: [--base-image IMAGE] [--rebuild] [--print-tag]
# ---------------------------------------------------------------------------

REPOSITORY="gucef-${AGENT_NAME}-agent"
REBUILD=false
PRINT_TAG=false
while [ $# -gt 0 ]; do
    case "$1" in
        --base-image) BASE_IMAGE="$2"; shift ;;
        --rebuild) REBUILD=true ;;
        --print-tag) PRINT_TAG=true ;;
        *) echo "Unknown option: $1"; exit 1 ;;
    esac
    shift
done
[ -n "${BASE_IMAGE}" ] || BASE_IMAGE="$(sed -n 's/^ARG BASE_IMAGE=//p' "${CONTEXT_DIR}/Dockerfile")"

HASH="$( { echo "${BASE_IMAGE}"; for input in "${INPUTS[@]}"; do cat "${CONTEXT_DIR}/${input}"; done; } | sha256sum | cut -c1-12 )"
TAG="${REPOSITORY}:${HASH}"
if [ "${PRINT_TAG}" = "true" ]; then
    echo "${TAG}"
    exit 0
fi

if ! command -v "${DOCKER}" > /dev/null 2>&1; then
    echo "ERROR: ${DOCKER} not found: ${AGENT_TITLE} only runs inside a container."
    exit 1
fi
if ! "${DOCKER}" info > /dev/null 2>&1; then
    echo "ERROR: this user cannot use ${DOCKER}."
    exit 1
fi

if [ "${REBUILD}" != "true" ] && "${DOCKER}" image inspect "${TAG}" > /dev/null 2>&1; then
    echo "The image ${TAG} is there already."
else
    echo "Building ${TAG} on ${BASE_IMAGE}"
    BUILD_ARGS=(--build-arg "BASE_IMAGE=${BASE_IMAGE}" --tag "${TAG}")
    [ "${REBUILD}" = "true" ] && BUILD_ARGS+=(--no-cache)
    "${DOCKER}" build "${BUILD_ARGS[@]}" "${CONTEXT_DIR}" || { echo "ERROR: the image could not be built."; exit 1; }
fi
# the image must hold the agent this client knows how to restrict
if ! "${DOCKER}" run --rm --network none --read-only --tmpfs /tmp --tmpfs /agent-home --env HOME=/agent-home "${TAG}" --selftest; then
    echo "ERROR: the image ${TAG} does not work."
    exit 1
fi
"${DOCKER}" tag "${TAG}" "${REPOSITORY}:local" || exit 1
echo "${AGENT_TITLE} image ready: ${TAG}"
