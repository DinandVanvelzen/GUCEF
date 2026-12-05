#!/bin/bash
# ---------------------------------------------------------------------------
# Assembles the voices the server offers in ${DATA}/voices: builtin/ (the voices the model's project ships) and
# own/ (cloned from the recordings in ${DATA}/recordings, one voice per file, named after the file).
#
# A recording is converted once (first 30 seconds of speech, mono, even loudness) and encoded into the codes and the
# speaker embedding the server clones from. The encoding runs on the CPU, so it takes no video memory. A voice whose
# recording is removed disappears.
# ---------------------------------------------------------------------------
set -euo pipefail

DATA="${DATA:-/data}"
BUILD="${DATA}/build/current"
export LD_LIBRARY_PATH="${BUILD}/lib${LD_LIBRARY_PATH:+:${LD_LIBRARY_PATH}}"
VOICES="${DATA}/voices"
REFERENCE_SECONDS="${REFERENCE_SECONDS:-30}"
mkdir -p "${DATA}/recordings" "${VOICES}/builtin" "${VOICES}/own"
cp -u "${BUILD}/voices/"* "${VOICES}/builtin/"

need_ffmpeg()
{
    command -v ffmpeg >/dev/null 2>&1 && return 0
    export DEBIAN_FRONTEND=noninteractive
    apt-get update -qq && apt-get install -y -qq --no-install-recommends ffmpeg >/dev/null
}

declare -A KEEP=()
FAILED=0
shopt -s nullglob nocaseglob
for recording in "${DATA}/recordings/"*.{wav,mp3,ogg,opus,flac,m4a,aac,webm,mp4}; do
    base="$(basename "${recording}")"
    name="${base%.*}"
    if ! [[ "${name}" =~ ^[A-Za-z0-9][A-Za-z0-9\ -]*$ ]]; then
        echo "WARNING: ${base} is skipped: a voice name holds letters, digits, spaces and '-' only." >&2
        continue
    fi
    KEEP["${name}"]=1
    out="${VOICES}/own/${name}"
    stamp="$(sha256sum "${recording}" | cut -d' ' -f1) ${REFERENCE_SECONDS}"
    if [ -f "${out}.wav" ] && [ -f "${out}.codes.npy" ] && [ -f "${out}.embedding.npy" ] \
       && [ "$(cat "${out}.stamp" 2>/dev/null)" = "${stamp}" ]; then
        continue
    fi
    echo "Learning the voice '${name}' from ${base}..."
    available=$(( $(awk '/^MemAvailable:/ { print $2 }' /proc/meminfo) / 1024 ))
    [ "${available}" -ge 9000 ] || echo "WARNING: learning a voice takes about 8 GB of main memory, ${available} MiB are free." >&2
    need_ffmpeg
    work="$(mktemp -d)"
    if ffmpeg -nostdin -v error -i "${recording}" -vn \
           -af "silenceremove=start_periods=1:start_threshold=-45dB:start_silence=0.1,loudnorm=I=-20:TP=-2:LRA=11" \
           -t "${REFERENCE_SECONDS}" -ac 1 -ar 44100 -c:a pcm_s16le "${work}/reference.wav" \
       && "${BUILD}/bin/spk-encoder-cli" "${DATA}/models/encoders/spk-encoder.gguf" --audio "${work}/reference.wav" "${work}/embedding.npy" --cpu \
       && "${BUILD}/bin/zac-encoder-cli" "${DATA}/models/encoders/zac-encoder.gguf" "${DATA}/models/encoders/ssl-teacher.gguf" \
              --audio "${work}/reference.wav" "${work}/codes.npy" --cpu; then
        seconds=$(( ($(stat -c %s "${work}/reference.wav") - 44) / 88200 ))
        [ "${seconds}" -ge 8 ] || echo "WARNING: '${name}' holds only ${seconds} s of speech; 10 to 30 s clone much better." >&2
        mv "${work}/reference.wav" "${out}.wav"
        mv "${work}/codes.npy" "${out}.codes.npy"
        mv "${work}/embedding.npy" "${out}.embedding.npy"
        echo "${stamp}" > "${out}.stamp"
        echo "Voice '${name}' is ready."
    else
        echo "ERROR: the voice '${name}' could not be learned from ${base}." >&2
        FAILED=1
    fi
    rm -rf "${work}"
done
for existing in "${VOICES}/own/"*.wav; do
    name="$(basename "${existing%.wav}")"
    if [ -z "${KEEP[${name}]:-}" ]; then
        echo "Removing the voice '${name}': its recording is gone."
        for suffix in wav codes.npy embedding.npy stamp; do rm -f -- "${VOICES:?}/own/${name:?}.${suffix}"; done
    fi
done
# one broken recording does not keep the service from starting
[ "${FAILED}" = 0 ] || echo "WARNING: not every recording became a voice, see above." >&2
echo "Voices: $(cd "${VOICES}" && ls builtin/*.codes.npy own/*.codes.npy 2>/dev/null | sed 's/\.codes\.npy$//' | tr '\n' ' ')"
