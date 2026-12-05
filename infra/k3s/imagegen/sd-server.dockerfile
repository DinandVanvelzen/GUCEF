# sd-server of stable-diffusion.cpp as build-image.sh built it, with curl for the job that fetches the models
ARG BASE
FROM ${BASE}
RUN apt-get update \
    && apt-get install -y --no-install-recommends curl ca-certificates \
    && rm -rf /var/lib/apt/lists/*
USER 65534:65534
ENTRYPOINT ["/sd.cpp/bin/sd-server"]
