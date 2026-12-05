#!/bin/bash
# ---------------------------------------------------------------------------
# Builds the ZONOS3-Mini C++/ggml server and its command line tools from a pinned commit into the data volume.
# Runs in a CUDA devel image (or any Ubuntu 24.04 image for a CPU build). Does nothing when the build exists.
#
# Environment: ZONOS_REPO, ZONOS_REF (commit), CUDA_ARCH (compute capability without the dot, such as 86, or "cpu"),
#              RUST_URL and RUST_SHA256 (the Rust toolchain of the text normalizer), DATA (default /data),
#              BUILD_JOBS (compilers at a time; default: by the processors and the free memory)
# The work directory ${DATA}/work/<ref>-<arch> is kept until the build succeeds: one that was interrupted continues.
# Result:      ${DATA}/build/<ref>-<arch>/{bin,lib,voices}, ${DATA}/build/current -> that directory
# ---------------------------------------------------------------------------
set -euo pipefail

DATA="${DATA:-/data}"
: "${ZONOS_REPO:?}" "${ZONOS_REF:?}" "${CUDA_ARCH:?}" "${RUST_URL:?}" "${RUST_SHA256:?}"
# CUDA_ARCH may list several capabilities, separated by ";". A change of this script builds again.
RECIPE="$(sha256sum "${BASH_SOURCE[0]}" | cut -c1-8)"
NAME="${ZONOS_REF:0:12}-${CUDA_ARCH//;/-}-${RECIPE}"
OUT="${DATA}/build/${NAME}"

link_current()
{
    ln -sfn "${NAME}" "${DATA}/build/current"
}

if [ "$(uname -m)" != "x86_64" ]; then
    echo "ERROR: the voice server is set up for x86-64 machines only, this is $(uname -m)." >&2
    exit 1
fi

if [ -x "${OUT}/bin/zonos3-server" ]; then
    echo "Build ${NAME} exists."
    link_current
    exit 0
fi

export DEBIAN_FRONTEND=noninteractive
apt-get update -qq
apt-get install -y -qq --no-install-recommends git cmake ninja-build g++ curl ca-certificates xz-utils >/dev/null

WORK="${DATA}/work/${NAME}"
mkdir -p "${WORK}"
free_mib=$(( $(df -Pk "${DATA}" | awk 'NR == 2 { print $4 }') / 1024 ))
if [ "${free_mib}" -lt 6000 ]; then
    echo "ERROR: building needs 6 GB of free space on the data volume, ${free_mib} MB are free." >&2
    exit 1
fi

if [ ! -x "${WORK}/rust/bin/cargo" ]; then
    echo "Fetching the Rust toolchain..."
    sh "$(dirname "${BASH_SOURCE[0]}")/fetch.sh" "${RUST_URL}" "${RUST_SHA256}" "${WORK}/rust.tar.xz"
    mkdir -p "${WORK}/rust-dist"
    tar -xJf "${WORK}/rust.tar.xz" -C "${WORK}/rust-dist" --strip-components=1
    "${WORK}/rust-dist/install.sh" --prefix="${WORK}/rust" --disable-ldconfig \
        --components=rustc,cargo,rust-std-x86_64-unknown-linux-gnu >/dev/null
fi
export PATH="${WORK}/rust/bin:${PATH}" CARGO_HOME="${WORK}/cargo"

if [ "$(cat "${WORK}/src.ref" 2>/dev/null)" != "${ZONOS_REF}" ]; then
    echo "Fetching ${ZONOS_REPO} at ${ZONOS_REF}..."
    git init -q "${WORK}/src"
    git -C "${WORK}/src" fetch -q --depth 1 "${ZONOS_REPO}" "${ZONOS_REF}"
    git -C "${WORK}/src" checkout -q -f FETCH_HEAD
    # the submodules are pinned by the commit above; their addresses are relative to the repository
    git -C "${WORK}/src" config remote.origin.url "${ZONOS_REPO}"
    git -C "${WORK}/src" submodule update -q --init --depth 1 servers/ggml/ggml third_party/zyphra-textnorm
    echo "${ZONOS_REF}" > "${WORK}/src.ref"
fi

# virtual memory management of ggml is left out: it would link the driver library, which a build without GPU lacks
CMAKE_ARGS=(-DCMAKE_BUILD_TYPE=Release -DGGML_NATIVE=ON)
if [ "${CUDA_ARCH}" = "cpu" ]; then
    CMAKE_ARGS+=(-DGGML_CUDA=OFF)
else
    # NCCL is left out: it connects several GPUs, the server uses one
    CMAKE_ARGS+=(-DGGML_CUDA=ON -DGGML_CUDA_NO_VMM=ON -DGGML_CUDA_NCCL=OFF "-DCMAKE_CUDA_ARCHITECTURES=${CUDA_ARCH}")
fi
cmake -S "${WORK}/src/servers/ggml" -B "${WORK}/build" -G Ninja "${CMAKE_ARGS[@]}"
if [ -z "${BUILD_JOBS:-}" ]; then
    # a compiler of the GPU code takes up to about 2 GB of memory
    BUILD_JOBS=$(( $(awk '/^MemAvailable:/ { print $2 }' /proc/meminfo) / 2097152 ))
    [ "${BUILD_JOBS}" -le "$(nproc)" ] || BUILD_JOBS="$(nproc)"
    [ "${BUILD_JOBS}" -ge 1 ] || BUILD_JOBS=1
fi
cmake --build "${WORK}/build" --parallel "${BUILD_JOBS}" --target zonos3-server zonos3-cli spk-encoder-cli zac-encoder-cli

rm -rf "${OUT}.partial"
mkdir -p "${OUT}.partial/bin" "${OUT}.partial/lib" "${OUT}.partial/voices"
for program in zonos3-server zonos3-cli spk-encoder-cli zac-encoder-cli; do
    install -m 755 "$(find "${WORK}/build" -type f -name "${program}" -perm -u+x | head -n 1)" "${OUT}.partial/bin/"
done
# the libraries the programs need beyond a plain Ubuntu image (the driver libraries come from the NVIDIA runtime)
find "${WORK}/build" -name '*.so*' -exec cp -a {} "${OUT}.partial/lib/" \;
for program in "${OUT}.partial/bin/"* "${OUT}.partial/lib/"*.so*; do
    LD_LIBRARY_PATH="${OUT}.partial/lib" ldd "${program}" | awk -v own="${OUT}.partial/" '$3 ~ /^\// && index($3, own) != 1 { print $3 }' \
        | { grep -vE '/(libc|libm|libdl|libpthread|librt|libgcc_s|ld-linux[^/]*|libcuda|libnvidia[^/]*)\.so' || true; } \
        | while read -r library; do cp -L "${library}" "${OUT}.partial/lib/"; done
done
# the voices the project ships, labelled by their first name
for audio in "${WORK}/src/assets/default_voices/English/"*; do
    case "${audio}" in
        *.wav|*.mp3|*.ogg) ;;
        *) continue ;;
    esac
    stem="${audio%.*}"
    first="$(basename "${stem}")"
    first="${first%%_*}"
    cp "${audio}" "${OUT}.partial/voices/${first}.${audio##*.}"
    cp "${stem}.codes.npy" "${OUT}.partial/voices/${first}.codes.npy"
    cp "${stem}.embedding.npy" "${OUT}.partial/voices/${first}.embedding.npy"
done
cp "${WORK}/src/LICENSE" "${WORK}/src/NOTICE" "${OUT}.partial/"

# every library has to be found (those of the driver are only there on a GPU)
unresolved="$(for program in "${OUT}.partial/bin/"*; do LD_LIBRARY_PATH="${OUT}.partial/lib" ldd "${program}"; done \
    | { grep 'not found' || true; } | { grep -vE 'libcuda\.so|libnvidia' || true; } | sort -u)"
if [ -n "${unresolved}" ]; then
    echo "ERROR: libraries are missing from the build:" >&2
    echo "${unresolved}" >&2
    exit 1
fi

rm -rf "${OUT:?}"
mv "${OUT}.partial" "${OUT}"
link_current
# builds of other versions and what this one was made in
find "${DATA:?}/build" -mindepth 1 -maxdepth 1 -type d ! -name "${NAME:?}" -exec rm -rf {} +
rm -rf "${DATA:?}/work"
echo "Built ${NAME}."
