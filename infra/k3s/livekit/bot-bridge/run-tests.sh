#!/bin/bash
# Runs the unit tests of the bridge in docker (python and the packages of requirements.txt); touches nothing else.
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
docker build -q -t gucef-lk-bridge:test "${SCRIPT_DIR}" >/dev/null || exit 1
docker run --rm -v "${SCRIPT_DIR}/tests:/app/tests:ro" -e PYTHONPATH=/app --entrypoint python gucef-lk-bridge:test -m unittest discover -s tests -v
EXIT=$?
docker rmi gucef-lk-bridge:test >/dev/null 2>&1
exit ${EXIT}
