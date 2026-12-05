#!/bin/bash
# ---------------------------------------------------------------------------
# Trains a Piper voice on a free NVIDIA GPU of this machine, in docker (see README.md, "Training a Piper voice").
# NAME is the name of the voice (letters, digits, '-').
#
#   ./train.sh auto NAME --voice VOICE [--originals FOLDER|ARCHIVE] [options of generate and of start]
#                              generate, prepare and train in one go, in the background: start it and walk away.
#                              The same command goes on after a stop, a crash or a reboot
#   ./train.sh auto NAME stop|log
#   ./train.sh generate NAME --voice VOICE [--hours 5] [--extra FILE]... [--language en_gb] [--sentences FILE]
#                              [--limit N] [--foreground]
#                              make a data set with a voice of the running voice service as the teacher; --extra: your
#                              own sentences, on top; --sentences: others in place of the general ones
#   ./train.sh generate NAME pause|continue|stop
#   ./train.sh prepare NAME [FOLDER|ARCHIVE...] [--metadata FILE] [--skip-bad] [--originals FOLDER|ARCHIVE]
#                              [--originals-share 0.25]   original recordings of the voice, repeated to that share
#                              check a data set (without sources: the generated one), fetch the base voice, build
#                              the training image
#   ./train.sh start NAME [--base northern|alan|...] [--epochs N] [--batch N]
#                              train in the background; run it again to go on after stop, a crash or a reboot
#   ./train.sh status NAME     progress, ETA, checkpoints
#   ./train.sh log NAME [-f]
#   ./train.sh stop NAME       stops after the running epoch, saving the state
#   ./train.sh export NAME [last|best|EPOCHS|FILE] [--output DIR]
#                              NAME.onnx with NAME.onnx.json, for ./voices.sh add
#   ./train.sh list
#
# Work directory: PIPER_TRAIN_DIR (~/.local/share/gucef/piper-train). Settings: config.env (config.env.example).
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=training/defaults.sh
. "${SCRIPT_DIR}/training/defaults.sh"
# shellcheck source=training/gpu.sh
. "${PIPER_TRAIN_SCRIPTS}/gpu.sh"
KUBECONFIG_PATH="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"

fail()
{
    echo "ERROR: $1" >&2
    exit 1
}

usage()
{
    sed -n '3,29p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'
    exit 1
}

valid_name() { [[ "$1" =~ ^[A-Za-z0-9][A-Za-z0-9-]{0,60}$ ]]; }
number() { [[ "$1" =~ ^[0-9]+([.][0-9]+)?$ ]]; }
whole() { [[ "$1" =~ ^[1-9][0-9]*$ ]]; }
tool() { python3 -I "${PIPER_TRAIN_SCRIPTS}/$1" "${@:2}"; }
container_name() { echo "gucef-piper-train-$1"; }

need_docker()
{
    command -v docker >/dev/null 2>&1 || fail "docker is needed for training."
    docker info >/dev/null 2>&1 || fail "docker does not answer: is it running, and is your user in the docker group?"
}

# the run directory of a voice, made on demand; nothing of a run belongs into a repository
run_dir()
{
    umask 077
    mkdir -p "${PIPER_TRAIN_DIR}/downloads" || fail "Cannot make ${PIPER_TRAIN_DIR}."
    if command -v git >/dev/null 2>&1 && [ "$(git -C "${PIPER_TRAIN_DIR}" rev-parse --is-inside-work-tree 2>/dev/null)" = "true" ] \
       && ! git -C "${PIPER_TRAIN_DIR}" check-ignore -q . 2>/dev/null; then
        fail "PIPER_TRAIN_DIR (${PIPER_TRAIN_DIR}) is inside a git repository; voices and recordings are private."
    fi
    RUN="${PIPER_TRAIN_DIR}/$1"
    mkdir -p "${RUN}/logs"
}

image_tag()
{
    echo "gucef-piper-train:$( { cat "${PIPER_TRAIN_SCRIPTS}/Dockerfile" "${PIPER_TRAIN_SCRIPTS}/requirements.txt"; echo "${PIPER_TRAIN_REPO} ${PIPER_TRAIN_REF} ${PIPER_TRAIN_BASE_IMAGE}"; } | sha256sum | cut -c1-12)"
}

need_image()
{
    need_docker
    IMAGE="$(image_tag)"
    docker image inspect "${IMAGE}" >/dev/null 2>&1 && return 0
    echo "Building the training image ${IMAGE} (a few GB of downloads, once)..."
    docker build -t "${IMAGE}" --build-arg "BASE_IMAGE=${PIPER_TRAIN_BASE_IMAGE}" --build-arg "PIPER_REPO=${PIPER_TRAIN_REPO}" \
        --build-arg "PIPER_REF=${PIPER_TRAIN_REF}" "${PIPER_TRAIN_SCRIPTS}" || fail "The training image could not be built."
}

# in_image [docker options] -- command: a short job in the training image, without network
in_image()
{
    local options=()
    while [ "$1" != "--" ]; do options+=("$1"); shift; done
    shift
    docker run --rm --init --network none --label gucef.piper-train=job -u "$(id -u):$(id -g)" -e HOME=/tmp -e NUMBA_CACHE_DIR=/tmp \
        -v "${PIPER_TRAIN_SCRIPTS}:/scripts:ro" "${options[@]}" "${IMAGE}" "$@"
}

fetch() { sh "${SCRIPT_DIR}/container/fetch.sh" "$1" "$2" "$3"; }

# fetch_base NAME: sets BASE_* and BASE_FILE (downloaded, checked)
fetch_base()
{
    piper_train_base "$1" || fail "Unknown base voice '$1'; training/bases.list has: $(awk '!/^#/ {print $1}' "${PIPER_TRAIN_SCRIPTS}/bases.list" | tr '\n' ' ')"
    BASE_FILE="${PIPER_TRAIN_DIR}/downloads/base-$1.ckpt"
    echo "Base voice $1: checking or downloading its checkpoint (about 1 GB)..."
    fetch "${PIPER_TRAIN_CHECKPOINTS_URL}/${BASE_PATH}" "${BASE_SHA256}" "${BASE_FILE}" || fail "The base voice could not be fetched."
}

training_state() { docker inspect -f '{{.State.Status}} {{.State.ExitCode}}' "$(container_name "$1")" 2>/dev/null; }
training_runs() { [[ "$(training_state "$1")" == running* ]]; }

generator_pid()
{
    local pid
    pid="$(cat "${PIPER_TRAIN_DIR}/$1/teacher/generate.pid" 2>/dev/null)"
    [ -n "${pid}" ] && { tr '\0' ' ' < "/proc/${pid}/cmdline"; } 2>/dev/null \
        | grep -q "generate_dataset.py --dir ${PIPER_TRAIN_DIR}/$1/teacher " && echo "${pid}"
}

# ------------------------------------------------------------------ commands

cmd_generate()
{
    local voice="" hours="${PIPER_TRAIN_HOURS}" language="en_gb" sentences="" limit=0 foreground=false action="" extra=() file
    [ -z "${PIPER_TRAIN_EXTRA_SENTENCES}" ] || extra+=("${PIPER_TRAIN_EXTRA_SENTENCES/#\~/${HOME}}")
    while [ $# -gt 0 ]; do
        case "$1" in
            --voice) voice="$2"; shift 2 ;;
            --hours) hours="$2"; shift 2 ;;
            --language) language="$2"; shift 2 ;;
            --sentences) sentences="$2"; shift 2 ;;
            --extra) extra+=("$2"); shift 2 ;;
            --limit) limit="$2"; shift 2 ;;
            --foreground) foreground=true; shift ;;
            pause|continue|stop) action="$1"; shift ;;
            *) usage ;;
        esac
    done
    local teacher="${RUN}/teacher" pid
    pid="$(generator_pid "${NAME}")"
    case "${action}" in
        pause) mkdir -p "${teacher}" && : > "${teacher}/pause" && echo "Paused; './train.sh generate ${NAME} continue' goes on."; return ;;
        continue) rm -f -- "${teacher}/pause"; [ -n "${pid}" ] && { echo "Going on."; return; }
                  echo "Not running: start it again with --voice."; return ;;
        stop) [ -n "${pid}" ] || { echo "Generation of '${NAME}' is not running."; return; }
              kill -TERM "${pid}"; echo "Stopping after the current sentence."; return ;;
    esac
    [ -n "${voice}" ] || fail "Name the teacher: ./train.sh generate ${NAME} --voice VOICE (./voices.sh list)"
    number "${hours}" || fail "--hours takes a number."
    whole "${limit}" || [ "${limit}" = 0 ] || fail "--limit takes a number."
    [ -z "${pid}" ] || fail "Generation of '${NAME}' is already running (process ${pid})."
    command -v python3 >/dev/null 2>&1 || fail "python3 is needed."
    for file in "${extra[@]}"; do
        [ -r "${file}" ] || fail "Cannot read the sentences of ${file}."
    done
    mkdir -p "${teacher}"
    rm -f -- "${teacher}/pause" "${teacher}/status.json"
    # your own sentences are collected in the run: a later start without --extra keeps them
    for file in "${extra[@]}"; do
        { cat -- "${teacher}/extra.txt" 2>/dev/null; sed 's/\r$//' -- "${file}"; echo; } | awk 'NF && !seen[$0]++' > "${teacher}/extra.txt.new" \
            && mv -- "${teacher}/extra.txt.new" "${teacher}/extra.txt" || fail "Cannot keep the sentences of ${file}."
    done
    local much chosen_for
    # chosen for twice the hours asked for, at least 12: dropped clips and a later, larger request are covered
    much="$(awk -v h="${hours}" 'BEGIN { print int((2 * h > 12) ? 2 * h + 0.999 : 12) }')"
    chosen_for="$(cat "${teacher}/sentences.hours" 2>/dev/null)"
    if [ -n "${sentences}" ]; then
        cp -- "${sentences}" "${teacher}/sentences.txt" || fail "Cannot read ${sentences}."
        rm -f -- "${teacher}/sentences.hours"
    elif [ ! -s "${teacher}/sentences.txt" ] || { [ -n "${chosen_for}" ] && awk -v h="${hours}" -v c="${chosen_for}" 'BEGIN { exit !(1.5 * h > c) }'; }; then
        local corpus="${PIPER_TRAIN_DIR}/downloads/sentences-cv.txt"
        fetch "${PIPER_TRAIN_CORPUS_URL}" "${PIPER_TRAIN_CORPUS_SHA256}" "${corpus}" || fail "The sentences could not be fetched."
        piper_train_base "${PIPER_TRAIN_BASE}" || fail "Unknown PIPER_TRAIN_BASE."
        need_image
        echo "Choosing phonetically diverse sentences (Mozilla Common Voice, CC0)..."
        in_image -v "${corpus}:/corpus.txt:ro" -v "${teacher}:/out" -- \
            python3 /scripts/select_sentences.py /corpus.txt /out/sentences.txt --hours "${much}" --espeak-voice "${BASE_ESPEAK}" \
            || fail "No sentences could be chosen."
        echo "${much}" > "${teacher}/sentences.hours"
    fi
    local arguments=(--dir "${teacher}" --sentences "${teacher}/sentences.txt" --voice "${voice}" --language "${language}"
        --hours "${hours}" --limit "${limit}" --pause "${PIPER_TRAIN_PAUSE_SECONDS}" --max-wer "${PIPER_TRAIN_MAX_WER}"
        --stt-model "${PIPER_TRAIN_STT_MODEL}" --tts-url "${PIPER_TRAIN_TTS_URL}" --stt-url "${PIPER_TRAIN_STT_URL}"
        --extra-max-wer "${PIPER_TRAIN_EXTRA_MAX_WER}" --kubectl "kubectl --kubeconfig ${KUBECONFIG_PATH}")
    [ ! -s "${teacher}/extra.txt" ] || arguments+=(--extra "${teacher}/extra.txt")
    if [ "${foreground}" = true ]; then
        python3 -I "${PIPER_TRAIN_SCRIPTS}/generate_dataset.py" "${arguments[@]}" 2>&1 | tee -a "${RUN}/logs/generate.log"
        return "${PIPESTATUS[0]}"
    fi
    setsid nohup python3 -I "${PIPER_TRAIN_SCRIPTS}/generate_dataset.py" "${arguments[@]}" >> "${RUN}/logs/generate.log" 2>&1 < /dev/null &
    echo $! > "${teacher}/generate.pid"
    sleep 5
    if grep -q '"failed' "${teacher}/status.json" 2>/dev/null && [ -z "$(generator_pid "${NAME}")" ]; then
        tail -n 3 "${RUN}/logs/generate.log"
        fail "Generation stopped right away."
    fi
    echo "Generating ${hours} h of speech in the background; one sentence at a time."
    echo "  ./train.sh status ${NAME}      (log: ${RUN}/logs/generate.log)"
    echo "  ./train.sh generate ${NAME} pause|continue|stop"
}

cmd_prepare()
{
    local sources=() metadata="" skip=() mounts=() inside=() index=0 source originals=() share=""
    while [ $# -gt 0 ]; do
        case "$1" in
            --metadata) metadata="$2"; shift 2 ;;
            --skip-bad) skip=(--skip-bad); shift ;;
            --originals) originals+=("$2"); shift 2 ;;
            --originals-share) share="$2"; shift 2 ;;
            -*) usage ;;
            *) sources+=("$1"); shift ;;
        esac
    done
    if [ ${#sources[@]} -eq 0 ]; then
        [ -s "${RUN}/teacher/metadata.csv" ] || fail "Name a data set (folder or archive), or make one first: ./train.sh generate ${NAME} --voice VOICE"
        [ -z "$(generator_pid "${NAME}")" ] || fail "The data set is still being generated; stop that first."
        sources=("${RUN}/teacher")
    fi
    need_docker
    training_runs "${NAME}" && fail "'${NAME}' is training; stop it first."
    [ -z "$(find "${RUN}/checkpoints" -name '*.ckpt' -print -quit 2>/dev/null)" ] \
        || fail "'${NAME}' has trained checkpoints; another data set needs another name (or remove ${RUN}/checkpoints)."
    for source in "${sources[@]}"; do
        [ -e "${source}" ] || fail "${source} does not exist."
        source="$(readlink -f "${source}")"
        [[ "${source}" != *,* ]] || fail "A comma in a path cannot be handed to docker: ${source}"
        # the name of a file is kept: it says what kind of archive it is
        if [ -d "${source}" ]; then inside+=("/input/${index}"); else inside+=("/input/${index}/$(basename "${source}")"); fi
        mounts+=(--mount "type=bind,src=${source},dst=${inside[-1]},readonly")
        index=$((index + 1))
    done
    for source in "${originals[@]}"; do
        [ -e "${source}" ] || fail "${source} does not exist."
        source="$(readlink -f "${source}")"
        [[ "${source}" != *,* ]] || fail "A comma in a path cannot be handed to docker: ${source}"
        local target="/input/original-${index}"
        [ -d "${source}" ] || target="${target}/$(basename "${source}")"
        mounts+=(--mount "type=bind,src=${source},dst=${target},readonly")
        skip+=(--originals "${target}")
        index=$((index + 1))
    done
    if [ -n "${share}" ]; then number "${share}" || fail "--originals-share takes a number such as 0.25."; skip+=(--originals-share "${share}"); fi
    if [ -n "${metadata}" ]; then
        [ -f "${metadata}" ] || fail "${metadata} does not exist."
        mounts+=(--mount "type=bind,src=$(readlink -f "${metadata}"),dst=/input/metadata.csv,readonly")
        skip+=(--metadata /input/metadata.csv)
    fi
    need_image
    rm -rf -- "${RUN:?}/cache" "${RUN:?}/config.json" "${RUN:?}/run.env"
    in_image "${mounts[@]}" -v "${RUN}:/work" -- python3 -I /scripts/prepare_dataset.py --out /work/dataset "${skip[@]}" "${inside[@]}" \
        || fail "The data set was not accepted."
    fetch_base "${PIPER_TRAIN_BASE}"
    echo "Ready: ./train.sh start ${NAME}"
}

cmd_start()
{
    local base="" epochs="" batch="" free_disk
    while [ $# -gt 0 ]; do
        case "$1" in
            --base) base="$2"; shift 2 ;;
            --epochs) epochs="$2"; shift 2 ;;
            --batch) batch="$2"; shift 2 ;;
            *) usage ;;
        esac
    done
    [ -s "${RUN}/dataset/metadata.csv" ] || fail "'${NAME}' has no data set yet: ./train.sh prepare ${NAME} ..."
    need_docker
    training_runs "${NAME}" && fail "'${NAME}' is training already: ./train.sh status ${NAME}"
    local RUN_BASE="" RUN_EPOCHS="" trained
    # shellcheck source=/dev/null
    [ -f "${RUN}/run.env" ] && . "${RUN}/run.env"
    trained="$(find "${RUN}/checkpoints" -name '*.ckpt' -print -quit 2>/dev/null)"
    if [ -n "${trained}" ] && [ -n "${base}" ] && [ "${base}" != "${RUN_BASE}" ]; then
        fail "'${NAME}' was started from the base '${RUN_BASE}'; another base needs another name."
    fi
    base="${base:-${RUN_BASE:-${PIPER_TRAIN_BASE}}}"
    epochs="${epochs:-${RUN_EPOCHS:-${PIPER_TRAIN_EPOCHS}}}"
    [ -n "${epochs}" ] || epochs="$(python3 -I -c 'import json,sys; print(json.load(open(sys.argv[1]))["recommended_epochs"])' "${RUN}/dataset/report.json")"
    batch="${batch:-${PIPER_TRAIN_BATCH}}"
    whole "${epochs}" || fail "The number of epochs is not a number: '${epochs}'"
    [ -z "${batch}" ] || whole "${batch}" || fail "The batch size is not a number: '${batch}'"
    fetch_base "${base}"
    need_image
    piper_train_speech_ready || fail "${TRAIN_GPU_REASON}"
    piper_train_gpu || fail "${TRAIN_GPU_REASON}"
    batch="${batch:-$(piper_train_batch "${TRAIN_GPU_FREE_MIB}" "${BASE_QUALITY}")}"
    free_disk=$(( $(df -Pk "${RUN}" | awk 'NR == 2 { print $4 }') / 1048576 ))
    [ "${free_disk}" -ge 5 ] || fail "Only ${free_disk} GB free in ${PIPER_TRAIN_DIR}; checkpoints need about 15 GB."
    [ "${free_disk}" -ge 25 ] || echo "WARNING: ${free_disk} GB free; the checkpoints of a run take about 15 GB (30 GB for high quality)."
    if tool checkpoints.py list "${RUN}" | awk -v e="${epochs}" '$1 >= e { found = 1 } END { exit !found }'; then
        echo "'${NAME}' has trained ${epochs} epochs: export it (./train.sh export ${NAME}), or train on with --epochs and a larger number."
        return 0
    fi
    local samples="${PIPER_TRAIN_SAMPLES_EVERY:-$(( epochs / 20 > 0 ? epochs / 20 : 1 ))}"
    local keep="${PIPER_TRAIN_KEEP_EVERY:-$(( epochs / 10 > 0 ? epochs / 10 : 1 ))}"
    printf 'RUN_BASE=%q\nRUN_EPOCHS=%q\n' "${base}" "${epochs}" > "${RUN}/run.env"
    cp -- "${PIPER_TRAIN_SENTENCES}" "${RUN}/sample_sentences.txt" || fail "Cannot read ${PIPER_TRAIN_SENTENCES}."
    echo "GPU:    ${TRAIN_GPU_UUID} (${TRAIN_GPU_REASON}; ${TRAIN_GPU_FREE_MIB} MiB free)"
    echo "Voice:  ${NAME}, ${BASE_QUALITY} quality from '${base}', ${epochs} epochs, batch ${batch}"
    docker rm "$(container_name "${NAME}")" >/dev/null 2>&1
    docker run -d --init --name "$(container_name "${NAME}")" --label gucef.piper-train="${NAME}" --network none \
        --gpus "\"device=${TRAIN_GPU_UUID}\"" --shm-size 4g -u "$(id -u):$(id -g)" \
        -e HOME=/tmp -e NUMBA_CACHE_DIR=/tmp -e PYTORCH_CUDA_ALLOC_CONF=expandable_segments:True -e NVIDIA_DRIVER_CAPABILITIES=compute,utility \
        -v "${PIPER_TRAIN_SCRIPTS}:/scripts:ro" -v "${RUN}:/work" --mount "type=bind,src=${BASE_FILE},dst=/base.ckpt,readonly" -w /work \
        "${IMAGE}" sh -c 'exec python3 /scripts/run_training.py "$@" >> /work/logs/train.log 2>&1' train \
        --run /work --name "${NAME}" --base /base.ckpt --quality "${BASE_QUALITY}" --espeak-voice "${BASE_ESPEAK}" \
        --epochs "${epochs}" --batch "${batch}" --precision "${PIPER_TRAIN_PRECISION}" --save-minutes "${PIPER_TRAIN_SAVE_MINUTES}" \
        --samples-every "${samples}" --keep-every "${keep}" --sentences /work/sample_sentences.txt \
        --noise-scale "${PIPER_TRAIN_NOISE_SCALE:-${BASE_NOISE_SCALE}}" --noise-w "${PIPER_TRAIN_NOISE_W:-${BASE_NOISE_W}}" \
        --length-scale "${PIPER_TRAIN_LENGTH_SCALE}" --reserve-mib "${PIPER_TRAIN_RESERVE_MIB}" >/dev/null \
        || fail "The training container could not be started."
    sleep 5
    if ! training_runs "${NAME}"; then
        tail -n 20 "${RUN}/logs/train.log"
        [[ "$(training_state "${NAME}")" == "exited 0" ]] || fail "Training stopped right away, see ${RUN}/logs/train.log"
    fi
    echo "Training in the background."
    echo "  ./train.sh status ${NAME}     samples to listen to: ${RUN}/samples/"
    echo "  ./train.sh stop ${NAME}       and 'start' again to go on (also after a reboot)"
}

cmd_status()
{
    local state=""
    command -v docker >/dev/null 2>&1 && state="$(training_state "${NAME}")"
    case "${state}" in
        running*) echo "container: training" ;;
        "") echo "container: none" ;;
        "exited 0") echo "container: ended normally" ;;
        *) echo "container: ${state% *} with code ${state#* } (see ./train.sh log ${NAME}; './train.sh start ${NAME}' goes on)"
           # the log holds every start; the last one counts
           awk '/ training may use / { found = 0 } /OutOfMemoryError/ { found = 1 } END { exit !found }' "${RUN}/logs/train.log" 2>/dev/null \
               && echo "           it ran out of video memory: try ./train.sh start ${NAME} --batch with a smaller number" ;;
    esac
    [ -n "$(generator_pid "${NAME}")" ] && echo "generation: running (process $(generator_pid "${NAME}"))"
    tool checkpoints.py status "${RUN}"
}

cmd_stop()
{
    need_docker
    local name
    name="$(container_name "${NAME}")"
    if ! training_runs "${NAME}"; then
        docker rm "${name}" >/dev/null 2>&1
        echo "'${NAME}' is not training."
        return 0
    fi
    echo "Asking '${NAME}' to stop; it finishes the epoch and saves..."
    docker stop -t 900 "${name}" >/dev/null || fail "Could not stop ${name}."
    tail -n 3 "${RUN}/logs/train.log"
    docker rm "${name}" >/dev/null 2>&1
    echo "Stopped. './train.sh start ${NAME}' goes on."
}

cmd_export()
{
    local which="last" output="" path epochs
    while [ $# -gt 0 ]; do
        case "$1" in
            --output) output="$2"; shift 2 ;;
            -*) usage ;;
            *) which="$1"; shift ;;
        esac
    done
    which="$(basename -- "${which}")"
    path="$(tool checkpoints.py find "${RUN}" "${which}")" || exit 1
    [ -f "${RUN}/run.env" ] || fail "'${NAME}' has not been trained."
    local RUN_BASE="" RUN_EPOCHS=""
    # shellcheck source=/dev/null
    . "${RUN}/run.env"
    piper_train_base "${RUN_BASE}" || fail "Unknown base voice '${RUN_BASE}'."
    epochs="$(tool checkpoints.py list "${RUN}" | awk -v n="$(basename "${path}")" '$3 == n { print $1 }')"
    output="${output:-${RUN}/export/epoch-${epochs}}"
    mkdir -p "${output}" || fail "Cannot make ${output}."
    output="$(readlink -f "${output}")"
    need_image
    in_image -v "${RUN}:/work" -v "${output}:/out" -- python3 /scripts/export_voice.py --run /work \
        --checkpoint "/work/checkpoints/$(basename "${path}")" --out /out --name "${NAME}" --language "${BASE_LANGUAGE}" \
        --quality "${BASE_QUALITY}" --noise-scale "${PIPER_TRAIN_NOISE_SCALE:-${BASE_NOISE_SCALE}}" \
        --noise-w "${PIPER_TRAIN_NOISE_W:-${BASE_NOISE_W}}" --length-scale "${PIPER_TRAIN_LENGTH_SCALE}" \
        || fail "The export failed."
    echo "Listen to ${output}/check.wav, then serve it with:"
    echo "  ${SCRIPT_DIR}/voices.sh add '${output}/${NAME}.onnx' ${NAME}"
}

auto_pid()
{
    local pid
    pid="$(cat "${RUN}/auto.pid" 2>/dev/null)"
    [ -n "${pid}" ] && { tr '\0' ' ' < "/proc/${pid}/cmdline"; } 2>/dev/null | grep -q "train.sh auto-run ${NAME} " && echo "${pid}"
}

cmd_auto()
{
    local pid
    pid="$(auto_pid)"
    case "${1:-}" in
        log) tail -n 40 "${RUN}/logs/auto.log"; return ;;
        stop)
            # the generator runs in the process group of the chain
            if [ -n "${pid}" ]; then kill -TERM -- "-${pid}" 2>/dev/null; echo "Stopped the chain."; fi
            if training_runs "${NAME}"; then cmd_stop; fi
            return ;;
    esac
    [ -z "${pid}" ] || fail "'${NAME}' is being prepared already (process ${pid}): ./train.sh auto ${NAME} log"
    training_runs "${NAME}" && fail "'${NAME}' is training already: ./train.sh status ${NAME}"
    need_docker
    setsid nohup bash "${SCRIPT_DIR}/train.sh" auto-run "${NAME}" "$@" >> "${RUN}/logs/auto.log" 2>&1 < /dev/null &
    echo $! > "${RUN}/auto.pid"
    sleep 8
    if [ -z "$(auto_pid)" ] && ! training_runs "${NAME}"; then
        tail -n 5 "${RUN}/logs/auto.log"
        fail "It stopped right away."
    fi
    echo "Running in the background: generating, then preparing, then training."
    echo "  ./train.sh auto ${NAME} log       what step it is at"
    echo "  ./train.sh status ${NAME}         progress"
    echo "  ./train.sh auto ${NAME} stop"
}

# the chain itself, started by cmd_auto
cmd_auto_run()
{
    local generate=() start=() prepare=() self="${SCRIPT_DIR}/train.sh"
    while [ $# -gt 0 ]; do
        case "$1" in
            --voice|--hours|--language|--sentences|--extra|--limit) generate+=("$1" "$2"); shift 2 ;;
            --epochs|--batch) start+=("$1" "$2"); shift 2 ;;
            --originals|--originals-share) prepare+=("$1" "$2"); shift 2 ;;
            --base) start+=("$1" "$2"); export PIPER_TRAIN_BASE="$2"; shift 2 ;;
            *) usage ;;
        esac
    done
    # with checkpoints there is nothing left to prepare: training goes on
    if [ -z "$(find "${RUN}/checkpoints" -name '*.ckpt' -print -quit 2>/dev/null)" ]; then
        echo "== $(date '+%F %T') generating"
        bash "${self}" generate "${NAME}" "${generate[@]}" --foreground || fail "Generating did not finish; run the same command to go on."
        echo "== $(date '+%F %T') preparing"
        bash "${self}" prepare "${NAME}" --skip-bad "${prepare[@]}" || fail "Preparing the data set failed."
    fi
    # the teacher's full decoder holds video memory the training needs; the voice service restarts without it, which
    # also gives back what generating made it take
    if grep -qs full_mr "${RUN}/teacher/teacher.json"; then
        echo "== $(date '+%F %T') unloading the teacher's full decoder (./setup.sh brings it back)"
        bash "${SCRIPT_DIR}/setup.sh" --without-teacher || echo "WARNING: the voice service could not be set up without it."
    fi
    echo "== $(date '+%F %T') training"
    bash "${self}" start "${NAME}" "${start[@]}" || fail "Training did not start."
}

COMMAND="${1:-}"
[ -n "${COMMAND}" ] && shift
case "${COMMAND}" in
    list)
        for directory in "${PIPER_TRAIN_DIR}"/*/; do
            [ -d "${directory}" ] && [ "$(basename "${directory}")" != "downloads" ] || continue
            echo "== $(basename "${directory}")"
            tool checkpoints.py status "${directory%/}" | head -n 4
        done
        ;;
    auto|auto-run|generate|prepare|start|status|log|stop|export)
        NAME="${1:-}"
        valid_name "${NAME}" || usage
        shift
        run_dir "${NAME}"
        case "${COMMAND}" in
            log) if [ "${1:-}" = "-f" ]; then tail -n 40 -F "${RUN}/logs/train.log"; else tail -n 40 "${RUN}/logs/train.log"; fi ;;
            auto-run) cmd_auto_run "$@" ;;
            *) "cmd_${COMMAND}" "$@" ;;
        esac
        ;;
    *) usage ;;
esac
