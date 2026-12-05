#!/bin/sh
# Downloads what the page runs in the browser (onnxruntime-web, Silero VAD, Smart Turn; vendor.list next to this
# script, pinned by SHA-256) into the directory given as the first argument. Runs in the nginx image.
set -eu
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
# the downloader of ../../tts/container, mounted next to this script
FETCH="${SCRIPT_DIR}/fetch.sh"
[ -f "${FETCH}" ] || FETCH="${SCRIPT_DIR}/../../tts/container/fetch.sh"
OUT="$1"
mkdir -p "${OUT}"
grep -v '^#' "${SCRIPT_DIR}/vendor.list" | while read -r name sha256 url; do
    [ -n "${name}" ] || continue
    [ "$(cat "${OUT}/${name}.sha256" 2>/dev/null)" = "${sha256}" ] && continue
    echo "Downloading ${name}..."
    sh "${FETCH}" "${url}" "${sha256}" "${OUT}/${name}"
    case "${name}" in
        *.tgz)
            tar -xzf "${OUT}/${name}" -C "${OUT}" --strip-components=2 \
                package/dist/ort.wasm.min.mjs package/dist/ort-wasm-simd-threaded.mjs package/dist/ort-wasm-simd-threaded.wasm
            rm "${OUT}/${name}" ;;
    esac
    echo "${sha256}" > "${OUT}/${name}.sha256"
done
chmod -R a+rX "${OUT}"
echo "Browser libraries and models are complete."
