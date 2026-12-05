#!/bin/bash
# ---------------------------------------------------------------------------
# Runs ../../tts/setup.sh, ../../stt/setup.sh and ../setup.sh against made up clusters: several GPUs, one GPU with and
# without the LLM server, a small GPU, no (NVIDIA) GPU. Nothing is applied anywhere: kubectl and curl are replaced by
# stand ins that record what would be applied. The recorded manifests are checked, and with docker the rendered
# configuration of the web server is tested with nginx itself.
#
# Needs bash, openssl; python3 with PyYAML and docker add checks when present. Exit code 0 when every case passes.
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
K3S_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"
WORK="$(mktemp -d)"
trap 'if [ -n "${KEEP_DIR}" ]; then cp -r "${WORK:?}/." "${KEEP_DIR}"; fi; rm -rf "${WORK:?}"' EXIT
FAILED=0

mkdir -p "${WORK}/bin" "${WORK}/home"
# a copy without the settings of this machine
for part in tts stt voice chathub nvidia; do
    cp -r "${K3S_DIR}/${part}" "${WORK}/${part}"
    rm -f "${WORK:?}/${part}/config.env"
done

cat > "${WORK}/bin/kubectl" <<'EOF'
#!/bin/bash
args=()
while [ $# -gt 0 ]; do
    case "$1" in
        --kubeconfig|-n) shift 2 ;;
        *) args+=("$1"); shift ;;
    esac
done
all="${args[*]}"
case "${all}" in
    "apply -f -"*) { echo "---"; cat; } >> "${CAPTURE}/applied.yaml" ;;
    "create "*)
        for a in "${args[@]}"; do
            case "${a}" in
                --from-file=*)
                    value="${a#--from-file=}"; file="${value#*=}"
                    [ -f "${file}" ] || { echo "missing file ${file}" >&2; exit 1; }
                    cp "${file}" "${CAPTURE}/$(basename "${value%%=*}")" ;;
                --cert=*) cp "${a#--cert=}" "${CAPTURE}/tls.crt" ;;
                --key=*) cp "${a#--key=}" "${CAPTURE}/tls.key" ;;
            esac
        done
        printf 'apiVersion: v1\nkind: Fake\nmetadata:\n  name: %s\n' "${args[2]:-x}" ;;
    "annotate "*|"rollout "*|"port-forward "*|"exec "*|"delete "*) ;;
    "get storageclass longhorn-jbod"*) exit 1 ;;
    "get storageclass"*) echo "local-path" ;;
    "get pvc"*) exit 1 ;;
    "get nodes -o jsonpath"*InternalIP*) echo "10.0.0.2" ;;
    "get nodes -o jsonpath"*) echo "node1 ${FAKE_ALLOCATABLE} " ;;
    "get nodes"*) ;;
    "get node node1 -o jsonpath"*annotations*) echo "${FAKE_INVENTORY}" ;;
    "get node node1 -o jsonpath"*allocatable*) echo "${FAKE_ALLOCATABLE}" ;;
    "get node node1 -o jsonpath"*labels*) echo "node1" ;;
    "get node node1"*) ;;
    "get deployments,statefulsets,daemonsets"*) echo "${FAKE_WORKLOADS}" ;;
    "get deployment speaches -o jsonpath"*) grep -A1 'WHISPER__INFERENCE_DEVICE' "${CAPTURE}/applied.yaml" 2>/dev/null | sed -n 's/.*value: "\(.*\)"/\1/p' | head -n 1 ;;
    "get deployment tts -o jsonpath"*) echo "1 1 1 1 1 1" ;;
    "get pods"*) ;;
    "get deployment"*) exit 1 ;;
    "get svc llama-server -o jsonpath"*) echo "8080" ;;
    "get secret"*) exit 1 ;;
    *) echo "stand in kubectl: unexpected: ${all}" >&2; echo "${all}" >> "${CAPTURE}/unexpected" ;;
esac
EOF
cat > "${WORK}/bin/curl" <<'EOF'
#!/bin/bash
out=""
code=""
while [ $# -gt 0 ]; do
    case "$1" in
        -o) out="$2"; shift ;;
        -w) code=200; shift ;;
    esac
    shift
done
printf '%s' "${code}"
EOF
printf '#!/bin/bash\nexit 0\n' > "${WORK}/bin/sleep"
chmod +x "${WORK}/bin/"*

check() {
    if eval "$2" >/dev/null 2>&1; then
        echo "PASS $1"
    else
        echo "FAIL $1"
        FAILED=1
    fi
}

BIG="GPU-aaaa:24467:compute:12.0,GPU-bbbb:24467:compute:12.0"
SCREEN="GPU-cccc:12288:display:8.6"

# run_case NAME INVENTORY ALLOCATABLE WORKLOADS: installs everything through ../setup.sh into ${WORK}/NAME
run_case() {
    export CAPTURE="${WORK}/$1" FAKE_INVENTORY="$2" FAKE_ALLOCATABLE="$3" FAKE_WORKLOADS="$4"
    mkdir -p "${CAPTURE}"
    env PATH="${WORK}/bin:${PATH}" HOME="${WORK}/home" KUBECONFIG_PATH=/nonexistent "${WORK}/voice/setup.sh" > "${CAPTURE}/output" 2>&1
    STATUS=$?
    check "$1: setup succeeds" "[ ${STATUS} = 0 ]"
    [ "${STATUS}" = 0 ] || tail -n 20 "${CAPTURE}/output"
    check "$1: only expected kubectl calls" "[ ! -e '${CAPTURE}/unexpected' ]"
    check "$1: no placeholder left" "! grep -v '^ *#' '${CAPTURE}/applied.yaml' | grep -q '\${[A-Z_]*}'"
    if python3 -c 'import yaml' 2>/dev/null; then
        check "$1: manifests are valid YAML" "python3 -c 'import sys,yaml; list(yaml.safe_load_all(open(sys.argv[1])))' '${CAPTURE}/applied.yaml'"
    fi
    awk -v RS='---' '/kind: Deployment/ && /name: tts/' "${CAPTURE}/applied.yaml" > "${CAPTURE}/tts.yaml"
    awk -v RS='---' '/kind: Deployment/ && /name: speaches/' "${CAPTURE}/applied.yaml" > "${CAPTURE}/stt.yaml"
}

run_case three-gpus "${BIG},${SCREEN}" 12 "llm|GPU-aaaa,GPU-bbbb||1|node1"
check "three-gpus: the voice on the display GPU" "grep -q 'value: \"GPU-cccc\"' '${CAPTURE}/tts.yaml' && ! grep -q 'nvidia.com/gpu: 1' '${CAPTURE}/tts.yaml'"
check "three-gpus: speech to text on the same GPU" "grep -q 'value: \"GPU-cccc\"' '${CAPTURE}/stt.yaml'"
check "three-gpus: the voice built for compute capability 8.6" "grep -q 'CUDA_ARCH, value: \"86\"' '${CAPTURE}/tts.yaml'"
check "three-gpus: the large transcription model" "grep -q large-v3-turbo '${CAPTURE}/config.json'"

run_case one-gpu-llm "GPU-aaaa:24467:display:12.0" 4 "llm||1|1|node1"
check "one-gpu-llm: everything on the CPU" "! grep -q 'runtimeClassName' '${CAPTURE}/tts.yaml' '${CAPTURE}/stt.yaml' && grep -q 'CUDA_ARCH, value: \"cpu\"' '${CAPTURE}/tts.yaml'"
check "one-gpu-llm: the small transcription model" "grep -q faster-whisper-small '${CAPTURE}/config.json'"

run_case one-gpu-headless "GPU-aaaa:16376:compute:8.9" 4 ""
check "one-gpu-headless: through the device plugin" "grep -q 'nvidia.com/gpu: 1' '${CAPTURE}/tts.yaml' && grep -q 'nvidia.com/gpu: 1' '${CAPTURE}/stt.yaml'"
check "one-gpu-headless: built for 8.9" "grep -q 'CUDA_ARCH, value: \"89\"' '${CAPTURE}/tts.yaml'"

run_case small-gpu "GPU-aaaa:2048:display:7.5" 4 ""
check "small-gpu: everything on the CPU" "! grep -q 'runtimeClassName' '${CAPTURE}/tts.yaml' '${CAPTURE}/stt.yaml'"

run_case no-nvidia-gpu "" "" ""
check "no-nvidia-gpu: everything on the CPU" "! grep -q 'runtimeClassName\\|nvidia' '${CAPTURE}/stt.yaml' && grep -q 'TTS_DEVICE, value: \"cpu\"' '${CAPTURE}/tts.yaml'"
check "no-nvidia-gpu: the voice is built in a plain image" "[ \$(grep -c 'image: .*cuda' '${CAPTURE}/tts.yaml') = 0 ]"

# the engines of the voice service
check "engines: both by default" "grep -q 'name: gateway' '${WORK}/three-gpus/tts.yaml' && grep -q 'name: tts\$' '${WORK}/three-gpus/tts.yaml'"
echo 'TTS_ENGINES=piper' > "${WORK}/tts/config.env"
run_case piper-only "${BIG},${SCREEN}" 12 "llm|GPU-aaaa,GPU-bbbb||1|node1"
check "piper-only: the gateway alone, without GPU or builds" "grep -q 'name: gateway' '${CAPTURE}/tts.yaml' && ! grep -q 'initContainers\|zonos\|GPU-cccc\|runtimeClassName' '${CAPTURE}/tts.yaml' && grep -q 'UPSTREAM, value: \"\"' '${CAPTURE}/tts.yaml'"
check "piper-only: nothing is deleted" "! grep -q '^delete pvc' '${CAPTURE}/applied.yaml'"
echo 'TTS_ENGINES="zonos"' > "${WORK}/tts/config.env"
run_case zonos-only "${BIG},${SCREEN}" 12 "llm|GPU-aaaa,GPU-bbbb||1|node1"
check "zonos-only: no gateway, the service goes to the server" "! grep -q 'name: gateway' '${CAPTURE}/tts.yaml' && grep -q 'targetPort: http' '${CAPTURE}/applied.yaml'"
rm -f "${WORK:?}/tts/config.env"

# settings: a password, a voice and a prompt with characters that need quoting
cat > "${WORK}/voice/config.env" <<'EOF'
VOICE_PASSWORD='p4ss&word with spaces'
VOICE_VOICE="family"
VOICE_SYSTEM_PROMPT='Say "hi" to {name} \ & friends'
VOICE_LLM_API_KEY=abc123
VOICE_HOSTNAMES=assistant.example.lan
EOF
run_case settings "${SCREEN}" 4 ""
check "settings: the voice of the settings" "grep -q '\"voice\": \"family\"' '${CAPTURE}/config.json'"
if command -v python3 >/dev/null; then
    check "settings: config.json is valid" "python3 -c 'import json,sys; c=json.load(open(sys.argv[1])); assert c[\"systemPrompt\"] == \"Say \\\"hi\\\" to {name} \\\\ & friends\"' '${CAPTURE}/config.json'"
fi
check "settings: the key of the model reaches the web server only" "grep -q 'Bearer abc123' '${CAPTURE}/default.conf' && ! grep -q abc123 '${CAPTURE}/config.json'"
check "settings: the name is in the certificate" "openssl x509 -in '${CAPTURE}/tls.crt' -noout -text | grep -q assistant.example.lan"
check "settings: the password matches its hash" "[ \"\$(openssl passwd -apr1 -salt \$(cut -d'\$' -f3 '${CAPTURE}/htpasswd') 'p4ss&word with spaces')\" = \"\$(cut -d: -f2 '${CAPTURE}/htpasswd')\" ]"

if command -v docker >/dev/null 2>&1 && docker info >/dev/null 2>&1; then
    IMAGE="$(. "${WORK}/voice/lib.sh"; echo "${VOICE_IMAGE_WEB}")"
    check "settings: nginx accepts the rendered configuration" "docker run --rm \
        --add-host speaches.stt.svc.cluster.local:127.0.0.1 --add-host tts.tts.svc.cluster.local:127.0.0.1 --add-host llama-server.llm.svc.cluster.local:127.0.0.1 \
        -v '${CAPTURE}/default.conf:/etc/nginx/conf.d/default.conf:ro' -v '${CAPTURE}/htpasswd:/etc/nginx/conf.d/htpasswd:ro' \
        -v '${CAPTURE}/tls.crt:/etc/nginx/tls/tls.crt:ro' -v '${CAPTURE}/tls.key:/etc/nginx/tls/tls.key:ro' '${IMAGE}' nginx -t"
    # the rendered web server with its certificate and password, services absent
    WEB="gucef-voice-simtest"
    docker rm -f "${WEB}" >/dev/null 2>&1
    docker run -d --name "${WEB}" \
        --add-host speaches.stt.svc.cluster.local:127.0.0.1 --add-host tts.tts.svc.cluster.local:127.0.0.1 --add-host llm.invalid.example:127.0.0.1 \
        --add-host llama-server.llm.svc.cluster.local:127.0.0.1 \
        -v "${CAPTURE}/default.conf:/etc/nginx/conf.d/default.conf:ro" -v "${CAPTURE}/htpasswd:/etc/nginx/conf.d/htpasswd:ro" \
        -v "${CAPTURE}/config.json:/etc/nginx/conf.d/config.json:ro" -v "${WORK}/voice/web:/usr/share/nginx/voice:ro" \
        -v "${CAPTURE}/tls.crt:/etc/nginx/tls/tls.crt:ro" -v "${CAPTURE}/tls.key:/etc/nginx/tls/tls.key:ro" "${IMAGE}" >/dev/null
    status() { docker exec "${WEB}" curl -sk -o /dev/null -w '%{http_code}' "$@"; }
    for _ in 1 2 3 4 5 6 7 8 9 10; do [ "$(status https://localhost:8443/healthz)" = 200 ] && break; command sleep 1; done
    check "web: health without password" "[ \"\$(status https://localhost:8443/healthz)\" = 200 ]"
    check "web: the page needs the password" "[ \"\$(status https://localhost:8443/)\" = 401 ]"
    check "web: the language model needs the password" "[ \"\$(status -X POST https://localhost:8443/llm/chat/completions)\" = 401 ]"
    check "web: the page with the password" "[ \"\$(status -u 'voice:p4ss&word with spaces' https://localhost:8443/)\" = 200 ]"
    check "web: plain http on the loopback" "[ \"\$(status http://localhost:8080/config.json)\" = 200 ]"
    check "web: other host names are refused on it" "[ \"\$(status -H 'Host: evil.example' http://127.0.0.1:8080/)\" = 421 ]"
    check "web: other calls are not passed on" "[ \"\$(status http://localhost:8080/tts/v2/edit)\" = 404 ]"
    docker rm -f "${WEB}" >/dev/null 2>&1
else
    echo "SKIP nginx -t (no docker)"
fi

exit ${FAILED}
