#!/bin/bash
# Runner handler of the solution "forgejo": sets up the Forgejo Actions build runner of this Mac (forgejo-runner/setup.sh).
#
# A handler is called by runner-sync.sh for every solution the lab gives this Mac, with the directory of that solution in
# GUCEF_LAB_RUNNER_DIR (<mcp dir>/runner/<name>: url, registration-token, labels, ca.crt when the instance is https). It
# must be idempotent, and quiet when there is nothing to do. The options of runner-sync.sh follow. More solutions (jenkins, ...)
# are handlers of the same kind: a file runner-handlers/<name>.sh next to this one, or in the runner-handlers directory
# of the install (~/Library/Application Support/gucef-lab/runner-handlers).

HANDLER_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
export GUCEF_LAB_RUNNER_SOLUTION="forgejo"
# the medium carries the runner of the version of the cluster when it was made with --bundle-runner
[ -z "${FORGEJO_RUNNER_BIN}" ] && [ -x "${HANDLER_DIR}/../forgejo-runner/forgejo-runner" ] && export FORGEJO_RUNNER_BIN="${HANDLER_DIR}/../forgejo-runner/forgejo-runner"
exec "${HANDLER_DIR}/../forgejo-runner/setup.sh" "$@"
