# The image registry of the cluster: zot (https://zotregistry.dev, Apache-2.0) with the guard that ties it to the mounted
# share, and the keeper (rollouts of 'latest', retention). install.sh builds it and keeps it as an archive on the server
# node, because the registry cannot pull its own image.
ARG ZOT_IMAGE=ghcr.io/project-zot/zot-linux-amd64:v2.1.24@sha256:9988964dc3f76fed99ad9097d096724d2ebce996643de27fc3915c83491b5a91
# glibc: the zot program needs it
ARG BASE_IMAGE=python:3.13-slim-trixie@sha256:8ecf205d1da0963036b80808e1d91b2a92c6eb305ecf9e663b5b4934e33d0f1f
FROM ${ZOT_IMAGE} AS zot
FROM ${BASE_IMAGE}
# htpasswd: install.sh makes the password file with it
RUN apt-get update -qq && apt-get install -y -qq --no-install-recommends apache2-utils && rm -rf /var/lib/apt/lists/*
COPY --from=zot /usr/local/bin/zot-linux-amd64 /usr/local/bin/zot
# fails the build when the program does not run on this base
RUN /usr/local/bin/zot --version
COPY container/guard.py container/keeper.py /opt/registry/
ENV PYTHONUNBUFFERED=1 PYTHONDONTWRITEBYTECODE=1
USER 10001:10001
CMD ["python3", "/opt/registry/guard.py", "/usr/local/bin/zot", "serve", "/etc/zot/config.json"]
