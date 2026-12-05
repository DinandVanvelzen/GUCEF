#!/bin/bash
# ---------------------------------------------------------------------------
# End to end test and latency measurement of the voice assistant started with ../local.sh up. Speech for the fake
# microphone is made with the voice service itself (built in synthetic voices), then a headless Chromium in docker
# talks to the page: a question, a question with a pause in it, a Dutch question and an interruption.
#
#   ./run_e2e.sh [OUTPUT_DIR]
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PORT="${VOICE_LOCAL_PORT:-38700}"
TTS_PORT=$(( PORT + 2 ))
OUT="${1:-$(mktemp -d)}"
IMAGE="${E2E_IMAGE:-mcr.microsoft.com/playwright/python:v1.65.3-noble}"
PLAYWRIGHT_VERSION="1.65.3"
mkdir -p "${OUT}"
OUT="$(cd "${OUT}" && pwd)"

docker run --rm --network host --user "$(id -u):$(id -g)" -e HOME=/tmp -v "${SCRIPT_DIR}:/test:ro" -v "${OUT}:/out" "${IMAGE}" \
    bash -c "pip install -q --user playwright==${PLAYWRIGHT_VERSION} 2>/dev/null
             python -I /test/make_microphone.py http://127.0.0.1:${TTS_PORT} /out || exit 1
             status=0
             for scenario in question:25 pause:25 dutch:25 interrupt:35; do
                 name=\${scenario%:*}
                 echo \"=== \${name}\"
                 python /test/e2e_browser.py http://localhost:${PORT} /out/\${name}.wav --seconds \${scenario#*:} | tee /out/\${name}.log
                 [ \${PIPESTATUS[0]} = 0 ] || status=1
             done
             exit \${status}"
