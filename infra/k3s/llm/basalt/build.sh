#!/bin/bash
# ---------------------------------------------------------------------------
# Init container of a Basalt LLM server (../engine-basalt.sh), in an NVIDIA CUDA
# development image: builds Basalt (https://github.com/jesdga95/basalt, MIT) from
# the pinned commit BASALT_REF into BASALT_HOME on the model storage. Does nothing
# when that commit is built there already. Needs the network the first time.
# ---------------------------------------------------------------------------
set -e
: "${BASALT_REPO:?}" "${BASALT_REF:?}" "${BASALT_HOME:?}"
if [ -f "${BASALT_HOME}/.built" ]; then
    echo "Basalt ${BASALT_REF} is built."
    exit 0
fi
export DEBIAN_FRONTEND=noninteractive
apt-get update
apt-get install -y --no-install-recommends ca-certificates cmake git python3
rm -rf /tmp/basalt
git init -q /tmp/basalt
cd /tmp/basalt
git fetch -q --depth 1 "${BASALT_REPO}" "${BASALT_REF}"
git checkout -q FETCH_HEAD
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBASALT_MODELS=all
cmake --build build -j "$(nproc)"
rm -rf "${BASALT_HOME}"
mkdir -p "${BASALT_HOME}/lib"
cp -a bin serve tools data requirements.txt LICENSE THIRD_PARTY_LICENSES "${BASALT_HOME}/"
# the CUDA libraries the engine links, so it runs in an image without CUDA
CUDA_LIB="${CUDA_HOME:-/usr/local/cuda}/lib64"
cp -a "${CUDA_LIB}"/libcudart.so* "${CUDA_LIB}"/libcublas.so* "${CUDA_LIB}"/libcublasLt.so* "${BASALT_HOME}/lib/"
touch "${BASALT_HOME}/.built"
echo "Basalt ${BASALT_REF} built in ${BASALT_HOME}"
