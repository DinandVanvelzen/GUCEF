#!/bin/bash
# shellcheck disable=SC2034    # the variables are those of sandbox/image.sh
# ---------------------------------------------------------------------------
# Builds the sandbox image of openharness-agent.sh: the pinned OpenHarness (see
# openharness/requirements.lock) on a base image that supplies the build and
# test tools of the agent. Nothing is installed on this machine besides the
# image. Idempotent: an image of the same inputs is built once.
#
# Usage: openharness-install.sh [--base-image IMAGE] [--rebuild] [--print-tag]
#   --base-image IMAGE  default: the environment's OPENHARNESS_BASE_IMAGE, else
#                       the pinned Python image of openharness/Dockerfile. Needs
#                       Python 3.10+ with venv, or apt-get to install it. Name it
#                       by digest (image@sha256:...) to keep the build pinned
#   --rebuild           build again, for a base image tag that moved on
#   --print-tag         only print the tag the image of these inputs gets
#
# The image is tagged gucef-openharness-agent:<hash of the inputs> and :local,
# the default of openharness-agent.sh.
# Environment: OPENHARNESS_DOCKER (default docker)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")" && pwd)"
AGENT_NAME="openharness"
AGENT_TITLE="OpenHarness"
CONTEXT_DIR="${SCRIPT_DIR}/openharness"
INPUTS=(Dockerfile requirements.lock runner.py)
DOCKER="${OPENHARNESS_DOCKER:-docker}"
BASE_IMAGE="${OPENHARNESS_BASE_IMAGE:-}"
# shellcheck source=sandbox/image.sh
. "${SCRIPT_DIR}/sandbox/image.sh"
