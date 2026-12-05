#!/bin/bash
# ---------------------------------------------------------------------------
# The whole voice assistant in docker on this machine, without the cluster: speech to text, the voice and the web page
# on http://localhost:38700. For trying it out and for working on it. The language model is the one of the cluster
# (found through kubectl) or the one VOICE_LLM_URL names.
#
#   ./local.sh [up]     start (builds and downloads what is missing; the first time takes a while)
#   ./local.sh down     stop and remove the containers; models and voices are kept
#   ./local.sh voices   learn new recordings and restart the voice service
#   ./local.sh web      apply changed settings or page files
#   ./local.sh list     the voices
#
# Settings: config.env, ../tts/config.env, ../stt/config.env
#   VOICE_LOCAL_PORT=38700    the port of the page (this machine only); 38701 and 38702 are used by the services
#   VOICE_LOCAL_GPU=auto      auto: a GPU with enough free memory, the display GPU first; none: CPU; or a GPU UUID
#   VOICE_DATA_DIR=~/.local/share/gucef/voice   models, build and learned voices (about 10 GB)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KUBECONFIG_PATH="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NETWORK="gucef-voice"
STT_CONTAINER="gucef-voice-stt"
TTS_CONTAINER="gucef-voice-tts"
WEB_CONTAINER="gucef-voice-web"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

# shellcheck source=lib.sh
. "${SCRIPT_DIR}/lib.sh"
# shellcheck source=../tts/defaults.sh
. "${SCRIPT_DIR}/../tts/defaults.sh"
# shellcheck source=../stt/defaults.sh
. "${SCRIPT_DIR}/../stt/defaults.sh"
# shellcheck source=../nvidia/node_detect.sh
. "${SCRIPT_DIR}/../nvidia/node_detect.sh"
# shellcheck source=../nvidia/media_gpu.sh
. "${SCRIPT_DIR}/../nvidia/media_gpu.sh"

VOICE_LOCAL_PORT="${VOICE_LOCAL_PORT:-38700}"
VOICE_LOCAL_GPU="${VOICE_LOCAL_GPU:-auto}"
VOICE_LOCAL_MIN_FREE_MIB="${VOICE_LOCAL_MIN_FREE_MIB:-5000}"
VOICE_DATA_DIR="${VOICE_DATA_DIR:-${HOME}/.local/share/gucef/voice}"
VOICE_DATA_DIR="${VOICE_DATA_DIR/#\~/${HOME}}"
STT_PORT=$(( VOICE_LOCAL_PORT + 1 ))
TTS_PORT=$(( VOICE_LOCAL_PORT + 2 ))
TTS_DATA="${VOICE_DATA_DIR}/tts"
STATE="${VOICE_DATA_DIR}/local.state"

command -v docker >/dev/null 2>&1 || fail "docker is not installed." "https://docs.docker.com/engine/install/"
docker info >/dev/null 2>&1 || fail "Cannot talk to docker." "Is it running, and is your user in the docker group?"
command -v curl >/dev/null 2>&1 || fail "curl is not installed."

# sets GPU_UUID, GPU_CAPABILITY (empty: CPU)
choose_gpu()
{
    GPU_UUID=""
    GPU_CAPABILITY=""
    [ "${VOICE_LOCAL_GPU}" != "none" ] || return 0
    if ! gucef_has_nvidia_gpu; then
        echo "No NVIDIA GPU: running on the CPU."
        return 0
    fi
    if [ -z "$(gucef_loaded_nvidia_driver_version)" ] || ! command -v nvidia-smi >/dev/null 2>&1; then
        echo "The NVIDIA driver is not loaded (../nvidia/setup-host.sh): running on the CPU."
        return 0
    fi
    if ! command -v nvidia-container-runtime-hook >/dev/null 2>&1 && ! command -v nvidia-ctk >/dev/null 2>&1; then
        echo "The NVIDIA container toolkit is not installed (../nvidia/setup-host.sh): running on the CPU."
        return 0
    fi
    local inventory taken line
    inventory="$(gucef_nvidia_gpu_inventory)"
    if [ "${VOICE_LOCAL_GPU}" = "auto" ]; then
        taken="$(nvidia-smi --query-gpu=uuid,memory.free --format=csv,noheader,nounits | tr -d ' ' \
            | awk -F, -v need="${VOICE_LOCAL_MIN_FREE_MIB}" '$2 < need { print $1 }')"
        line="$(gucef_media_gpu_pick "${inventory}" "${taken}" 0)"
        [ -n "${line}" ] || echo "No GPU has ${VOICE_LOCAL_MIN_FREE_MIB} MiB free: running on the CPU."
    else
        line="$(echo "${inventory}" | grep "^${VOICE_LOCAL_GPU}:")"
        [ -n "${line}" ] || fail "There is no GPU ${VOICE_LOCAL_GPU}." "nvidia-smi -L lists them."
    fi
    [ -n "${line}" ] || return 0
    IFS=':' read -r GPU_UUID _ _ GPU_CAPABILITY <<< "${line}"
}

gpu_args()
{
    GPU_ARGS=()
    [ -z "${GPU_UUID}" ] || GPU_ARGS=(--gpus "\"device=${GPU_UUID}\"" -e NVIDIA_DRIVER_CAPABILITIES=compute,utility)
}

wait_for()
{
    local url="$1" container="$2"
    for _ in $(seq 1 180); do
        curl -s -f -m 3 -o /dev/null "${url}" && return 0
        # a container that stopped, or keeps starting over, does not get there
        [ "$(docker inspect -f '{{.State.Running}} {{.RestartCount}}' "${container}" 2>/dev/null)" = "true 0" ] || { sleep 2; break; }
        sleep 1
    done
    docker logs --tail 30 "${container}" >&2
    fail "${container} did not become ready."
}

# runs one of the scripts of ../tts/container on the data directory; the files stay yours
tts_step()
{
    local script="$1" image="$2"
    shift 2
    docker run --rm --entrypoint "" -e NVIDIA_VISIBLE_DEVICES=void --name "gucef-voice-step-${script%.sh}" -v "${TTS_DATA}:/data" -v "${TTS_DIR}/container:/scripts:ro" \
        -v "${TTS_RECORDINGS_DIR}:/data/recordings:ro" "$@" "${image}" \
        bash -c "/scripts/${script}; status=\$?; find /data -path /data/recordings -prune -o -exec chown -h $(id -u):$(id -g) {} +; exit \$status"
}

start_tts()
{
    local build_image="${TTS_IMAGE_BUILD}" arch device="cuda" problem
    problem="$(tts_engines_problem)"
    [ -z "${problem}" ] || fail "${problem}"
    if [ -z "${GPU_UUID}" ]; then
        build_image="${TTS_IMAGE_RUN}"
        arch="cpu"
        device="cpu"
    else
        arch="$(tts_cuda_arch "${GPU_CAPABILITY}")"
    fi
    mkdir -p "${TTS_DATA}/recordings"
    [ -d "${TTS_RECORDINGS_DIR}" ] || ( umask 077; mkdir -p "${TTS_RECORDINGS_DIR}" )
    docker rm -f "${TTS_CONTAINER}-gateway" "${TTS_CONTAINER}" >/dev/null 2>&1
    if tts_has_engine zonos; then
        tts_step build.sh "${build_image}" -e "ZONOS_REPO=${TTS_ZONOS_REPO}" -e "ZONOS_REF=${TTS_ZONOS_REF}" -e "CUDA_ARCH=${arch}" \
            -e "RUST_URL=${TTS_RUST_URL}" -e "RUST_SHA256=${TTS_RUST_SHA256}" || fail "Building the voice server failed."
        tts_step models.sh "${build_image}" -e "MODEL_REPO=${TTS_MODEL_REPO}" -e "MODEL_REVISION=${TTS_MODEL_REVISION}" -e "TTS_TEACHER=${TTS_TEACHER}" \
            || fail "Downloading the models failed."
        tts_step voices.sh "${build_image}" -e "REFERENCE_SECONDS=${TTS_REFERENCE_SECONDS}" || fail "Learning the voices failed."
        gpu_args
        docker run -d --name "${TTS_CONTAINER}" --restart unless-stopped --network "${NETWORK}" --user "$(id -u):$(id -g)" "${GPU_ARGS[@]}" \
            -p "127.0.0.1:${TTS_PORT}:8000" -e HOME=/tmp -e "TTS_DEVICE=${device}" -e "TTS_TEACHER=${TTS_TEACHER}" -e "TTS_EXTRA_ARGS=${TTS_EXTRA_ARGS}" \
            -v "${TTS_DATA}:/data:ro" -v "${TTS_DIR}/container:/scripts:ro" "${TTS_IMAGE_RUN}" sh /scripts/serve.sh >/dev/null \
            || fail "Could not start the voice server."
        wait_for "http://127.0.0.1:${TTS_PORT}/v2/health" "${TTS_CONTAINER}"
    fi
    tts_has_engine piper || return 0
    # the front of the service: trained Piper voices, everything else to the server
    mkdir -p "${TTS_DATA}/piper"
    docker run -d --name "${TTS_CONTAINER}-gateway" --restart unless-stopped --network "${NETWORK}" --user "$(id -u):$(id -g)" -e HOME=/tmp \
        -e "UPSTREAM=$(tts_has_engine zonos && echo "${TTS_CONTAINER}:8000")" -e PORT=8001 -e PIPER_ENVS=/piper -v "${TTS_DATA}/piper:/piper" \
        -v "${TTS_RECORDINGS_DIR}:/data/recordings:ro" -v "${TTS_DIR}/container:/scripts:ro" "${TTS_IMAGE_GATEWAY}" sh /scripts/piper.sh >/dev/null \
        || fail "Starting the voice gateway failed."
    if ! tts_has_engine zonos; then
        wait_for_gateway
    fi
}

# Piper alone publishes no port of its own: the web server reaches it inside the network
wait_for_gateway()
{
    local tries
    for tries in $(seq 1 180); do
        docker exec "${TTS_CONTAINER}-gateway" python3 -c "import urllib.request;urllib.request.urlopen('http://127.0.0.1:8001/v2/health',timeout=3)" >/dev/null 2>&1 && return 0
        sleep 5
    done
    fail "The voice gateway did not start. See: docker logs ${TTS_CONTAINER}-gateway"
}

start_stt()
{
    local image="${STT_IMAGE_CUDA}" device="cuda"
    if [ -z "${GPU_UUID}" ] || [ "${STT_DEVICE}" = "cpu" ] || [ "${STT_GPU}" = "none" ]; then
        image="${STT_IMAGE_CPU}"
        device="cpu"
    fi
    STT_MODEL_RUNNING="${VOICE_STT_MODEL:-${STT_MODEL:-$(stt_default_model "${device}")}}"
    gpu_args
    [ "${device}" = "cuda" ] || GPU_ARGS=()
    mkdir -p "${VOICE_DATA_DIR}/stt"
    # the image runs as the user 1000
    docker run --rm -v "${VOICE_DATA_DIR}/stt:/models" "${TTS_IMAGE_RUN}" chown -R 1000:1000 /models
    docker rm -f "${STT_CONTAINER}" >/dev/null 2>&1
    docker run -d --name "${STT_CONTAINER}" --restart unless-stopped --network "${NETWORK}" "${GPU_ARGS[@]}" \
        -p "127.0.0.1:${STT_PORT}:8000" -e ENABLE_UI=false -e HF_HUB_CACHE=/models -e "WHISPER__INFERENCE_DEVICE=${device}" \
        -e "WHISPER__COMPUTE_TYPE=$([ "${device}" = "cuda" ] && echo "${STT_COMPUTE_TYPE}" || echo int8)" \
        -e "WHISPER__TTL=${STT_MODEL_TTL}" -e LOG_LEVEL=info -v "${VOICE_DATA_DIR}/stt:/models" "${image}" >/dev/null \
        || fail "Could not start speech to text."
    wait_for "http://127.0.0.1:${STT_PORT}/health" "${STT_CONTAINER}"
    echo "Loading ${STT_MODEL_RUNNING} (the first time downloads it)..."
    curl -s -f -m 1800 -o /dev/null -X POST "http://127.0.0.1:${STT_PORT}/v1/models/${STT_MODEL_RUNNING}" \
        || echo "WARNING: the model could not be loaded ahead; it is loaded on the first request."
    # a second of silence brings it into memory
    local warm
    warm="$(mktemp --suffix=.wav)"
    { printf 'RIFF\x24\x7d\x00\x00WAVEfmt \x10\x00\x00\x00\x01\x00\x01\x00\x80\x3e\x00\x00\x00\x7d\x00\x00\x02\x00\x10\x00data\x00\x7d\x00\x00'; head -c 32000 /dev/zero; } > "${warm}"
    curl -s -f -m 600 -o /dev/null -X POST "http://127.0.0.1:${STT_PORT}/v1/audio/transcriptions" -F "file=@${warm}" -F "model=${STT_MODEL_RUNNING}" \
        || echo "WARNING: speech to text could not be warmed up."
    rm -f -- "${warm:?}"
}

start_web()
{
    local llm_url="${VOICE_LLM_URL}" llm_key="${VOICE_LLM_API_KEY}" conf="${VOICE_DATA_DIR}/web-conf" ip port
    if [ -z "${llm_url}" ]; then
        ip="$(${KC} -n llm get svc llama-server -o jsonpath='{.status.loadBalancer.ingress[0].ip}' 2>/dev/null)"
        port="$(${KC} -n llm get svc llama-server -o jsonpath='{.spec.ports[0].port}' 2>/dev/null)"
        [ -n "${ip}" ] || fail "No language model found in the cluster." "Set VOICE_LLM_URL (an OpenAI compatible /v1 base) in config.env."
        llm_url="http://${ip}:${port}/v1"
        [ -n "${llm_key}" ] || llm_key="$(${KC} -n llm get secret llama-server-secrets -o jsonpath='{.data.LLAMA_API_KEY}' 2>/dev/null | base64 -d)"
    fi
    STT_MODEL_RUNNING="${STT_MODEL_RUNNING:-$(sed -n 's/^STT_MODEL_RUNNING=//p' "${STATE}" 2>/dev/null)}"
    echo "STT_MODEL_RUNNING=${STT_MODEL_RUNNING}" > "${STATE}"
    mkdir -p "${conf}" "${VOICE_DATA_DIR}/web-vendor"
    docker run --rm -v "${VOICE_DIR}/container/vendor.sh:/scripts/vendor.sh:ro" -v "${VOICE_DIR}/container/vendor.list:/scripts/vendor.list:ro" \
        -v "${TTS_DIR}/container/fetch.sh:/scripts/fetch.sh:ro" -v "${VOICE_DATA_DIR}/web-vendor:/vendor" "${VOICE_IMAGE_WEB}" \
        sh -c "sh /scripts/vendor.sh /vendor; status=\$?; chown -R $(id -u):$(id -g) /vendor; exit \$status" \
        || fail "Downloading the libraries of the page failed."
    voice_config_json "${STT_MODEL_RUNNING}" > "${conf}/config.json"
    # one server, for this machine only: other host names are refused, so no other web site can reach it through DNS
    {
        printf 'server { listen 8080 default_server; return 421; }\n'
        LISTEN_LINES="listen 8080;" SERVER_NAMES="localhost 127.0.0.1" AUTH_LINES="" \
            voice_nginx_conf "${llm_url}" "${llm_key}" "http://${STT_CONTAINER}:8000/v1" "http://$(tts_has_engine piper && echo "${TTS_CONTAINER}-gateway:8001" || echo "${TTS_CONTAINER}:8000")"
    } > "${conf}/default.conf" || exit 1
    chmod 600 "${conf}/default.conf"
    docker rm -f "${WEB_CONTAINER}" >/dev/null 2>&1
    docker run -d --name "${WEB_CONTAINER}" --restart unless-stopped --network "${NETWORK}" -p "127.0.0.1:${VOICE_LOCAL_PORT}:8080" \
        -v "${VOICE_DIR}/web:/usr/share/nginx/voice:ro" -v "${VOICE_DATA_DIR}/web-vendor:/usr/share/nginx/vendor:ro" \
        -v "${conf}:/etc/nginx/conf.d:ro" --add-host host.docker.internal:host-gateway "${VOICE_IMAGE_WEB}" >/dev/null \
        || fail "Could not start the web server."
    wait_for "http://localhost:${VOICE_LOCAL_PORT}/healthz" "${WEB_CONTAINER}"
}

case "${1:-up}" in
    up)
        docker network inspect "${NETWORK}" >/dev/null 2>&1 || docker network create "${NETWORK}" >/dev/null
        mkdir -p "${VOICE_DATA_DIR}"
        # our own containers hold video memory: gone before the GPU is chosen
        docker rm -f "${STT_CONTAINER}" "${TTS_CONTAINER}-gateway" "${TTS_CONTAINER}" >/dev/null 2>&1
        choose_gpu
        echo "GPU: ${GPU_UUID:-none (CPU)}"
        start_tts
        start_stt
        start_web
        echo
        echo "The voice assistant is on http://localhost:${VOICE_LOCAL_PORT}"
        ;;
    down)
        docker rm -f "${WEB_CONTAINER}" "${TTS_CONTAINER}-gateway" "${TTS_CONTAINER}" "${STT_CONTAINER}" >/dev/null 2>&1
        docker network rm "${NETWORK}" >/dev/null 2>&1
        echo "Stopped. Models and voices are kept in ${VOICE_DATA_DIR}."
        ;;
    voices)
        docker rm -f "${TTS_CONTAINER}" >/dev/null 2>&1
        choose_gpu
        start_tts
        ;;
    web)
        start_web
        ;;
    list)
        (cd "${TTS_DATA}/voices" 2>/dev/null && ls builtin/*.codes.npy own/*.codes.npy 2>/dev/null) | sed 's/\.codes\.npy$//; s/^/  /'
        ;;
    *)
        sed -n '3,19p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'
        exit 1
        ;;
esac
