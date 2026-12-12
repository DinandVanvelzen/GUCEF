#!/bin/bash
# Runs the bridge against a real LiveKit server in docker: tests/e2e_livekit.py. Needs docker and network access for the
# python image and the pip packages. Nothing of the cluster is touched.
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
IMAGE="${LIVEKIT_IMAGE:-livekit/livekit-server:v1.14.0}"
NET="lkbridge-e2e-$$"
CONFIG=$(mktemp)
trap 'docker rmi gucef-lk-bridge:e2e >/dev/null 2>&1; docker rm -f "lkbridge-e2e-sfu-$$" >/dev/null 2>&1; docker network rm "${NET}" >/dev/null 2>&1; rm -f "${CONFIG}"' EXIT
cat > "${CONFIG}" <<EOT
port: 7880
rtc:
  tcp_port: 7881
  udp_port: 7882
  use_external_ip: false
  node_ip: 127.0.0.1
keys:
  devkey: devsecret-devsecret-devsecret-0123
EOT
docker network create "${NET}" >/dev/null || exit 1
docker run -d --name "lkbridge-e2e-sfu-$$" --network "${NET}" --network-alias livekit -v "${CONFIG}:/etc/livekit.yaml:ro" \
    "${IMAGE}" --config /etc/livekit.yaml >/dev/null || exit 1
sleep 3
docker build -q --build-arg EXTRA_PACKAGES=livekit-api -t gucef-lk-bridge:e2e "${SCRIPT_DIR}" >/dev/null || exit 1
docker run --rm --network "${NET}" -v "${SCRIPT_DIR}/tests:/app/tests:ro" -e LIVEKIT_URL=ws://livekit:7880 -e PYTHONPATH=/app \
    --entrypoint python gucef-lk-bridge:e2e tests/e2e_livekit.py
