#!/bin/bash
# Calibration of the voiceprint service with the voices of the speech synthesis service of the cluster (../../tts): opens
# port-forwards to both and runs calibrate.py. Needs both services up; read-only for the cluster. Extra arguments go to calibrate.py.
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KC="kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml"
. "${SCRIPT_DIR}/../defaults.sh"
TOKEN_FILE=$(mktemp)
trap 'kill ${PF1} ${PF2} 2>/dev/null; rm -f "${TOKEN_FILE}"' EXIT
${KC} -n voiceprint get secret voiceprint-token -o jsonpath='{.data.token}' | base64 -d > "${TOKEN_FILE}" || exit 1
${KC} -n tts port-forward svc/tts 18000:8000 >/dev/null 2>&1 &
PF1=$!
${KC} -n voiceprint port-forward svc/voiceprint 18799:${VOICEPRINT_PORT} >/dev/null 2>&1 &
PF2=$!
for _ in $(seq 1 30); do
    curl -s -m 2 http://127.0.0.1:18799/health >/dev/null 2>&1 && curl -s -m 2 http://127.0.0.1:18000/health >/dev/null 2>&1 && break
    sleep 1
done
python3 -I "${SCRIPT_DIR}/calibrate.py" --tts http://127.0.0.1:18000 --service http://127.0.0.1:18799/v1 --token-file "${TOKEN_FILE}" "$@"
