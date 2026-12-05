# The sandbox image of openharness-agent.sh: OpenHarness in /opt/openharness on a base image that supplies the build
# and test tools of the agent. Built by openharness-install.sh. The default base is pinned and has Python only; another
# one (OPENHARNESS_BASE_IMAGE) needs Python 3.10 or newer with venv, or apt-get to install it.
ARG BASE_IMAGE=python:3.12-slim@sha256:5b5fe805d367f8f5a359ded6ab2652b7f9a206453ee6ee789c0045ba6ec15016
FROM ${BASE_IMAGE}

USER root
RUN if ! python3 -c 'import sys, venv, ensurepip; sys.exit(sys.version_info < (3, 10))' 2>/dev/null; then \
        command -v apt-get >/dev/null || { echo "ERROR: the base image has no Python 3.10+ with venv, and no apt-get to install it" >&2; exit 1; }; \
        apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends python3 python3-venv && \
        rm -rf /var/lib/apt/lists/*; \
    fi

# every package pinned with its hashes, wheels only: nothing of a package runs while the image is built
COPY requirements.lock /opt/openharness-requirements.lock
RUN python3 -m venv /opt/openharness && \
    /opt/openharness/bin/python -m pip install --no-cache-dir --disable-pip-version-check --require-hashes \
        --only-binary=:all: -r /opt/openharness-requirements.lock

COPY runner.py /opt/openharness-runner.py

ENTRYPOINT ["/opt/openharness/bin/python", "-I", "/opt/openharness-runner.py"]
CMD []
