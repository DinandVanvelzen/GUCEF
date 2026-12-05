#!/bin/sh
# Starts the ZONOS3-Mini server on the built program, the downloaded models and the assembled voices.
# Environment: DATA (default /data), TTS_PORT (default 8000), TTS_DEVICE (cuda or cpu), TTS_TEACHER (true: the full
# size decoder is loaded too; requests choose it with "decoder": "full_mr", the others get the small one)
DATA="${DATA:-/data}"
BUILD="${DATA}/build/current"
export LD_LIBRARY_PATH="${BUILD}/lib"
if [ "${TTS_DEVICE:-cuda}" = "cpu" ]; then DEVICE=--cpu; else DEVICE=--gpu; fi
# the decoders are always named: without that the server also loads a full size decoder it finds beside the others
# the first one named is the default
DECODERS="--zac ${DATA}/models/server/zac-keep2.gguf"
[ "${TTS_TEACHER:-false}" != "true" ] || DECODERS="${DECODERS} --zac ${DATA}/models/server/zac.gguf"
exec "${BUILD}/bin/zonos3-server" "${DATA}/models/server/backbone-ptq.gguf" ${DEVICE} \
    --host 0.0.0.0 --port "${TTS_PORT:-8000}" \
    --tts-default-voices-dir "${DATA}/voices" ${DECODERS} ${TTS_EXTRA_ARGS:-}
