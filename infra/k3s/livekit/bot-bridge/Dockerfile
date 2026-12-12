# The bridge between Element Call (MatrixRTC, LiveKit) and the speech services of the cluster. Built by ../setup.sh.
FROM python:3.12-slim
WORKDIR /app
COPY requirements.txt /app/
# EXTRA_PACKAGES: only the end to end test adds one (livekit-api)
ARG EXTRA_PACKAGES=""
RUN pip install --no-cache-dir -r requirements.txt ${EXTRA_PACKAGES}
COPY lk_bridge /app/lk_bridge
USER 65534:65534
ENTRYPOINT ["python", "-m", "lk_bridge"]
