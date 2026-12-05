#!/bin/bash
# ---------------------------------------------------------------------------
# The voices of the voice service. A voice is one recording in TTS_RECORDINGS_DIR (private, outside the repository,
# default ~/.local/share/gucef/voices); the file name without its extension is the name of the voice.
#
#   ./voices.sh add RECORDING [NAME] [--default]   copy the recording there and hand it to the service;
#                                                  --default: the voice assistant (../voice) speaks with it
#   ./voices.sh add MODEL.onnx [NAME] [--default]
#                                                  a trained Piper voice (MODEL.onnx.json beside it). It speaks the
#                                                  language it was trained for, on the CPU
#   ./voices.sh add FOLDER|ARCHIVE NAME [--default]
#                                                  a folder with a trained Piper voice: that voice, its clips are not
#                                                  used. Otherwise a data set of short WAV clips: the first
#                                                  TTS_REFERENCE_SECONDS of them are joined into a recording to clone
#                                                  from. A folder without WAV files of its own may hold archives
#                                                  (.7z, .zip, .tar.*) of them. For a clone of the clips of a folder
#                                                  that has a trained voice too, add the archive under another name
#   ./voices.sh default NAME                       the voice the voice assistant speaks with
#   ./voices.sh remove NAME                        forget a voice
#   ./voices.sh sync                               after changing the directory by hand
#   ./voices.sh list                               the voices the service offers
#
# Works on the service in the cluster and on the local docker one (../voice/local.sh); --cluster or --local picks one.
#
# The recording: 10 to 30 seconds of one person talking naturally (more is cut off), quiet room, no music, close to
# the microphone, in the language the voice mostly speaks. wav, mp3, m4a, ogg, opus, flac, webm, aac or mp4.
# Only clone the voice of somebody who agreed to it.
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
LOCAL_CONTAINER="gucef-voice-tts"
VOICE_DIR="${SCRIPT_DIR}/../voice"
EXTENSIONS="wav mp3 m4a ogg opus flac webm aac mp4"

fail()
{
    echo "ERROR: $1" >&2
    exit 1
}

usage()
{
    sed -n '3,28p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'
    exit 1
}

# shellcheck source=defaults.sh
. "${SCRIPT_DIR}/defaults.sh"

TARGET=""
MAKE_DEFAULT=false
ARGS=()
for arg in "$@"; do
    case "${arg}" in
        --cluster) TARGET="cluster" ;;
        --local) TARGET="local" ;;
        --default) MAKE_DEFAULT=true ;;
        -h|--help) usage ;;
        *) ARGS+=("${arg}") ;;
    esac
done
COMMAND="${ARGS[0]:-}"
[ -n "${COMMAND}" ] || usage

has_local() { command -v docker >/dev/null 2>&1 && [ -n "$(docker ps -q -f "name=^${LOCAL_CONTAINER}$" 2>/dev/null)" ]; }
has_cluster() { command -v kubectl >/dev/null 2>&1 && ${KC} -n tts get deployment tts >/dev/null 2>&1; }

targets()
{
    if [ -n "${TARGET}" ]; then
        echo "${TARGET}"
        return
    fi
    has_cluster && echo cluster
    has_local && echo local
}

valid_name() { [[ "$1" =~ ^[A-Za-z0-9][A-Za-z0-9\ -]*$ ]]; }

# removes the recordings of the voice NAME from the recordings directory
forget_recording()
{
    local extension
    for extension in ${EXTENSIONS} onnx onnx.json; do
        rm -f -- "${TTS_RECORDINGS_DIR:?}/${1:?}.${extension}"
    done
}

# the container of the service that can take files: the ZONOS server's, or the gateway where Piper runs alone
service_container()
{
    ${KC} -n tts get deployment tts -o jsonpath='{.spec.template.spec.containers[0].name}'
}

sync_cluster()
{
    local container
    container="$(service_container)"
    if [ ! -d "${TTS_RECORDINGS_DIR}" ]; then
        echo "There is no ${TTS_RECORDINGS_DIR}: the voices of the cluster are left as they are."
        return 0
    fi
    # the directory is mirrored to the volume; a restart learns what is new
    tar -C "${TTS_RECORDINGS_DIR}" -cf - . \
        | ${KC} -n tts exec -i deploy/tts -c "${container}" -- sh -c 'mkdir -p /data/recordings && find /data/recordings -mindepth 1 -delete && tar -C /data/recordings --no-same-owner -xf -' \
        || fail "Could not copy the recordings to the service."
    echo "Restarting the voice service; learning a new voice takes a few minutes."
    ${KC} -n tts rollout restart deployment/tts >/dev/null || fail "Could not restart the service."
    ${KC} -n tts rollout status deployment/tts --timeout=30m || fail "The voice service did not come back. Check: ${KC} -n tts logs deploy/tts -c voices"
    ${KC} -n tts logs deploy/tts -c voices --tail=5
}

sync_all()
{
    local target found=false
    for target in $(targets); do
        found=true
        case "${target}" in
            cluster) sync_cluster ;;
            local) "${VOICE_DIR}/local.sh" voices || fail "The local service did not take the voices." ;;
        esac
    done
    [ "${found}" = true ] || echo "No voice service runs yet; the recording is learned when it is set up."
}

set_default()
{
    local config="${VOICE_DIR}/config.env" target
    valid_name "$1" || fail "A voice name holds letters, digits, spaces and '-' only: '$1'."
    [ -f "${config}" ] || : > "${config}"
    sed -i '/^VOICE_VOICE=/d' "${config}"
    echo "VOICE_VOICE=\"$1\"" >> "${config}"
    echo "The voice of the voice assistant is '$1' (${config})."
    for target in $(targets); do
        case "${target}" in
            cluster) if ${KC} -n voice get deployment voice >/dev/null 2>&1; then "${VOICE_DIR}/setup.sh" --page-only; fi ;;
            local) "${VOICE_DIR}/local.sh" web ;;
        esac
    done
}

is_archive() { case "${1,,}" in *.7z|*.zip|*.tar|*.tar.gz|*.tgz|*.tar.xz|*.tar.bz2) return 0 ;; *) return 1 ;; esac; }

# unpack ARCHIVE FOLDER
unpack()
{
    case "${1,,}" in
        *.7z|*.zip)
            command -v 7z >/dev/null 2>&1 || fail "7z is needed to unpack $1: sudo apt-get install -y p7zip-full"
            7z x -y -bd "-o$2" -- "$1" >/dev/null || fail "Could not unpack $1." ;;
        *) tar -C "$2" --no-same-owner -xf "$1" || fail "Could not unpack $1." ;;
    esac
}

# keep_model MODEL.onnx NAME: copies a trained Piper voice into the recordings directory
keep_model()
{
    [ -f "$1.json" ] || fail "$1.json is missing: a Piper voice is a .onnx file with its .onnx.json."
    cp -- "$1" "${TTS_RECORDINGS_DIR}/$2.onnx" && cp -- "$1.json" "${TTS_RECORDINGS_DIR}/$2.onnx.json" \
        || fail "Could not copy the voice model."
    echo "Trained voice kept as ${TTS_RECORDINGS_DIR}/$2.onnx."
}

# reference_of FOLDER|ARCHIVE: sets RECORDING to a recording made of its clips
reference_of()
{
    local source="$1" archive found=false
    WORK_DIR="$(mktemp -d)" || fail "Could not make a temporary directory."
    trap 'rm -rf -- "${WORK_DIR:?}"' EXIT
    mkdir "${WORK_DIR}/clips"
    if [ -d "${source}" ]; then
        # the folder's own files are the data set: clips beside it, otherwise its archives; only a folder with
        # neither has its clips in subfolders (which may as well hold other things, such as samples made of the voice)
        if [ -n "$(find "${source}" -maxdepth 1 -type f -iname '*.wav' -print -quit)" ]; then
            find "${source}" -maxdepth 1 -type f -iname '*.wav' -exec cp -t "${WORK_DIR}/clips" -- {} + || fail "Could not copy the clips."
            source="${WORK_DIR}/clips"
        elif [ -n "$(find "${source}" -maxdepth 1 -type f \( -iname '*.7z' -o -iname '*.zip' -o -iname '*.tar*' \) -print -quit)" ]; then
            while IFS= read -r -d '' archive; do
                is_archive "${archive}" || continue
                found=true
                echo "Unpacking $(basename "${archive}")..."
                mkdir -p "${WORK_DIR}/clips/$(basename "${archive}").d"
                unpack "${archive}" "${WORK_DIR}/clips/$(basename "${archive}").d"
            done < <(find "${source}" -maxdepth 1 -type f -print0 | sort -z)
            [ "${found}" = true ] || fail "${source} holds neither .wav files nor archives."
            source="${WORK_DIR}/clips"
        fi
    else
        unpack "${source}" "${WORK_DIR}/clips"
        source="${WORK_DIR}/clips"
    fi
    python3 -I "${SCRIPT_DIR}/make_reference.py" "${source}" "${TTS_REFERENCE_SECONDS:-30}" "${WORK_DIR}/reference.wav" \
        || fail "No recording could be made of the clips."
    RECORDING="${WORK_DIR}/reference.wav"
}

case "${COMMAND}" in
    add)
        RECORDING="${ARGS[1]:-}"
        MODEL=""
        CLIPS=true
        if [ -f "${RECORDING}" ] && [[ "${RECORDING,,}" == *.onnx ]]; then
            MODEL="${RECORDING}"
            CLIPS=false
            NAME="${ARGS[2]:-$(basename "${RECORDING%.*}")}"
        elif [ -d "${RECORDING}" ] || { [ -f "${RECORDING}" ] && is_archive "${RECORDING}"; }; then
            [ -n "${ARGS[2]:-}" ] || fail "A voice made of a folder or archive needs a name: $0 add '${RECORDING}' NAME"
            NAME="${ARGS[2]}"
            if [ -d "${RECORDING}" ]; then
                mapfile -t MODELS < <(find "${RECORDING}" -maxdepth 1 -type f -iname '*.onnx' | sort)
                [ "${#MODELS[@]}" -le 1 ] || fail "${RECORDING} holds several voice models; add one of them by its file name."
                MODEL="${MODELS[0]:-}"
            fi
            # a trained voice and the clips it was trained from are different voices: the model is preferred
            if [ -n "${MODEL}" ]; then
                CLIPS=false
                echo "Using the trained voice $(basename "${MODEL}"); other files of the folder are not used."
            else
                reference_of "${RECORDING}"
            fi
        else
            [ -f "${RECORDING}" ] || fail "Recording '${RECORDING}' does not exist."
            NAME="${ARGS[2]:-$(basename "${RECORDING%.*}")}"
        fi
        valid_name "${NAME}" || fail "A voice name holds letters, digits, spaces and '-' only: '${NAME}'."
        [ -z "${MODEL}" ] || [ -f "${MODEL}.json" ] || fail "${MODEL}.json is missing: a Piper voice is a .onnx file with its .onnx.json."
        umask 077
        mkdir -p "${TTS_RECORDINGS_DIR}"
        if [ "${CLIPS}" = true ]; then
            EXTENSION="${RECORDING##*.}"
            EXTENSION="${EXTENSION,,}"
            case " ${EXTENSIONS} " in *" ${EXTENSION} "*) ;; *) fail "Unknown kind of recording: .${EXTENSION}" ;; esac
            TARGET_FILE="${TTS_RECORDINGS_DIR}/${NAME}.${EXTENSION}"
            if [ "$(readlink -f "${RECORDING}")" != "$(readlink -f "${TARGET_FILE}")" ]; then
                forget_recording "${NAME}"
                cp -- "${RECORDING}" "${TARGET_FILE}" || fail "Could not copy the recording."
            fi
            echo "Recording kept as ${TARGET_FILE}."
        else
            forget_recording "${NAME}"
        fi
        [ -z "${MODEL}" ] || keep_model "${MODEL}" "${NAME}"
        if [ -n "${MODEL}" ]; then
            tts_has_engine piper || echo "WARNING: a trained voice needs the piper engine; TTS_ENGINES is '${TTS_ENGINES}'." >&2
        else
            tts_has_engine zonos || echo "WARNING: cloning from a recording needs the zonos engine; TTS_ENGINES is '${TTS_ENGINES}'." >&2
        fi
        sync_all
        if [ "${MAKE_DEFAULT}" = true ]; then set_default "${NAME}"; fi
        ;;
    default)
        [ -n "${ARGS[1]:-}" ] || usage
        set_default "${ARGS[1]}"
        ;;
    remove)
        NAME="${ARGS[1]:-}"
        valid_name "${NAME}" || usage
        forget_recording "${NAME}"
        sync_all
        ;;
    sync)
        sync_all
        ;;
    list)
        for target in $(targets); do
            echo "${target}:"
            case "${target}" in
                cluster) ${KC} -n tts exec deploy/tts -c "$(service_container)" -- sh -c 'cd /data/voices && ls builtin/*.codes.npy own/*.codes.npy 2>/dev/null; cd /data/recordings && ls *.onnx 2>/dev/null | sed "s/^/trained (Piper) /"' | sed 's/\.codes\.npy$//; s/\.onnx$//; s/^/  /' ;;
                local) "${VOICE_DIR}/local.sh" list ;;
            esac
        done
        ;;
    *) usage ;;
esac
