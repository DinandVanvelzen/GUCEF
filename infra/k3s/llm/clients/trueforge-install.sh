#!/bin/bash
# shellcheck disable=SC2034    # the variables are those of sandbox/image.sh
# ---------------------------------------------------------------------------
# Builds the sandbox image of trueforge-agent.sh and trueforge-ui.sh: the pinned TrueForge (see
# trueforge/package-lock.json) on a base image that supplies the build and test tools of the agent. Nothing is installed
# on this machine besides the image. Idempotent: an image of the same inputs is built once.
#
# Usage: trueforge-install.sh [--base-image IMAGE] [--rebuild] [--print-tag]
#   --base-image IMAGE  default: the environment's TRUEFORGE_BASE_IMAGE, else the pinned Node image of
#                       trueforge/Dockerfile. Needs bash, grep and a glibc as new as that of Debian bookworm; the Node
#                       TrueForge runs on is added, outside the PATH of the agent's commands. Name it by digest (image@sha256:...) to keep the build pinned
#   --rebuild           build again, for a base image tag that moved on
#   --print-tag         only print the tag the image of these inputs gets
#
# The image is tagged gucef-trueforge-agent:<hash of the inputs> and :local, the default of trueforge-agent.sh.
# Environment: TRUEFORGE_DOCKER (default docker)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")" && pwd)"
AGENT_NAME="trueforge"
AGENT_TITLE="TrueForge"
CONTEXT_DIR="${SCRIPT_DIR}/trueforge"
INPUTS=(Dockerfile package.json package-lock.json harness.mjs tools.mjs runner.mjs ui.mjs)
DOCKER="${TRUEFORGE_DOCKER:-docker}"
BASE_IMAGE="${TRUEFORGE_BASE_IMAGE:-}"
# shellcheck source=sandbox/image.sh
. "${SCRIPT_DIR}/sandbox/image.sh"
