# The image Piper voices are trained in (../train.sh): piper1-gpl (GPL-3.0, fetched at a pinned commit and built here,
# not part of this repository) with its training dependencies, pinned by hash.
ARG BASE_IMAGE=python@sha256:44cf1793efa7c7a476bb0f2cff81443f4a072c90c1cb127e2924933daa3e8c64
FROM ${BASE_IMAGE}

# build-essential builds espeak-ng and the extensions of piper; p7zip unpacks data sets
RUN apt-get update \
    && apt-get install -y --no-install-recommends build-essential ca-certificates git p7zip-full \
    && rm -rf /var/lib/apt/lists/*

COPY requirements.txt /tmp/requirements.txt
RUN pip install --no-cache-dir --require-hashes -r /tmp/requirements.txt

ARG PIPER_REPO
ARG PIPER_REF
RUN git init -q /opt/piper1-gpl \
    && cd /opt/piper1-gpl \
    && git fetch -q --depth 1 "${PIPER_REPO}" "${PIPER_REF}" \
    && git checkout -q FETCH_HEAD \
    && test "$(git rev-parse HEAD)" = "${PIPER_REF}" \
    && python3 setup.py build_ext --inplace \
    && ./build_monotonic_align.sh \
    && rm -rf _skbuild .git

ENV PYTHONPATH=/opt/piper1-gpl/src \
    PYTHONDONTWRITEBYTECODE=1 \
    PYTHONUNBUFFERED=1
