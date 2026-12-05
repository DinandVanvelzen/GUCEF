#!/bin/bash
# ---------------------------------------------------------------------------
# The Basalt engine of the local LLM server, sourced by setup.sh.
#
# Basalt (https://github.com/jesdga95/basalt) is much faster than llama.cpp on
# NVIDIA Blackwell GPUs. It is used, on a node whose GPUs can run it, for a model
# profile that names the same model in Basalt's file format (PROFILE_BASALT_*), and
# for a Qwen3.8 Flash-Next GGUF, which is converted (basalt_defaults).
# The server keeps the name, address and APIs of the llama.cpp one.
#
# The pod builds Basalt from a pinned commit and fetches or converts the model
# file in init containers, keeping both on the model storage (basalt/).
# ---------------------------------------------------------------------------

# On a node that can run Basalt, a profile that names no Basalt model but serves a GGUF Basalt can convert
# (Qwen3.8 Flash-Next) gets the settings to convert it. Called after a profile is read.
basalt_defaults() {
    [ -z "${PROFILE_BASALT_PACK_FILE:-}" ] && [ -n "${PROFILE_HF:-}" ] || return 0
    command -v python3 > /dev/null 2>&1 || return 0
    # only ask about the model where the node could run it
    [ -z "$(PROFILE_BASALT_PACK_FILE=any PROFILE_BASALT_MIN_VRAM_MIB=22000 basalt_blocker)" ] || return 0
    local files
    files="$(python3 "${SCRIPT_DIR}/basalt-detect.py" "${PROFILE_HF}" "${PROFILE_ARGS:-}")"
    [ -n "${files}" ] || return 0
    PROFILE_BASALT_PACK_REPO="jesdga/Qwen3.8-Flash-Next-Basalt"
    PROFILE_BASALT_PACK_FILE="Qwen3.8-FN-UD-Q4_K_XL.basalt"
    PROFILE_BASALT_CONVERT_REPO="${PROFILE_HF%%:*}"
    PROFILE_BASALT_CONVERT_FILES="${files}"
    PROFILE_BASALT_ENTRY="${PROFILE_BASALT_ENTRY:-\"kv\": \"int8\", \"reasoning-effort\": \"medium\"}"
    PROFILE_BASALT_MIN_VRAM_MIB="${PROFILE_BASALT_MIN_VRAM_MIB:-22000}"
}

# Prints why Basalt cannot serve the profile read last on the target node, or nothing when it can
basalt_blocker() {
    if [ -z "${PROFILE_BASALT_PACK_FILE}" ]; then
        echo "the model has no equivalent for Basalt"
    elif [ "${USE_GPU}" != "true" ] || [ -z "${SELECTED_GPUS}" ]; then
        echo "the GPUs of the node are not known (nvidia/setup.sh)"
    elif [ "$(${KUBECTL} get node "${TARGET_NODE}" -o jsonpath='{.status.nodeInfo.architecture}')" != "amd64" ]; then
        echo "the node is not x86-64"
    elif echo "${SELECTED_GPUS}" | grep . | grep -qv ':12\.0$'; then
        echo "it needs NVIDIA Blackwell GPUs (compute capability 12.0)"
    elif [ "${GPU_COUNT}" -gt 4 ]; then
        echo "it takes at most 4 GPUs"
    elif ! basalt_driver_ok "${NODE_DRIVER}"; then
        echo "the NVIDIA driver ${NODE_DRIVER:-unknown} is older than 580, or a 615 release before 615.71.09"
    elif [ "${VRAM_MIB}" -lt "${PROFILE_BASALT_MIN_VRAM_MIB:-0}" ]; then
        echo "it needs ${PROFILE_BASALT_MIN_VRAM_MIB} MiB VRAM, has ${VRAM_MIB}"
    fi
}

basalt_driver_ok() {
    local major="${1%%.*}"
    [ -n "${major}" ] && [ "${major}" -ge 580 ] || return 1
    [ "${major}" -ne 615 ] || [ "$(printf '%s\n' 615.71.09 "$1" | sort -V | head -n 1)" = "615.71.09" ]
}

# Prints the --allowed-host arguments of the server. Basalt refuses requests for a host name it does not know (an
# address always passes): the names of its service in the cluster, of its node, and those of LLM_ALLOWED_HOSTS.
basalt_allowed_hosts() {
    local name
    for name in "${APP_NAME}" "${APP_NAME}.${NAMESPACE}" "${APP_NAME}.${NAMESPACE}.svc" \
        "${APP_NAME}.${NAMESPACE}.svc.${LLM_CLUSTER_DOMAIN:-cluster.local}" "${TARGET_NODE}" "${TARGET_NODE_HOSTNAME}" \
        $(echo "${LLM_ALLOWED_HOSTS}" | tr ',' ' '); do
        echo "${name}" | tr '[:upper:]' '[:lower:]'
    done | grep -E '^\.?[a-z0-9]([a-z0-9.-]*[a-z0-9])?$' | sort -u | sed 's/^/--allowed-host /' | paste -sd' ' -
}

# Sets the parts of the deployment that differ from llama.cpp:
# ENGINE_CONFIG (the server configuration) and applies the ConfigMap of the engine
basalt_prepare() {
    LLM_BASALT_REPO="${LLM_BASALT_REPO:-https://github.com/jesdga95/basalt}"
    LLM_BASALT_REF="${LLM_BASALT_REF:-4892b1de6456fc27bf894d4f304a20e6e733df82}"
    LLM_IMAGE_BASALT_BUILD="${LLM_IMAGE_BASALT_BUILD:-nvidia/cuda:13.4.3-devel-ubuntu24.04@sha256:5626a7d0ecafe3e7c115a452f6b05f20f214f8509346196a7835b205dc5b7fd9}"
    LLM_IMAGE_BASALT_RUN="${LLM_IMAGE_BASALT_RUN:-python@sha256:5b5fe805d367f8f5a359ded6ab2652b7f9a206453ee6ee789c0045ba6ec15016}"
    BASALT_HOME="/models/basalt/builds/${LLM_BASALT_REF:0:12}"
    BASALT_PACKS="/models/basalt/packs"
    BASALT_CONVERT_OUT=""
    [ -n "${PROFILE_BASALT_CONVERT_REPO}" ] && BASALT_CONVERT_OUT="${PROFILE}.basalt"
    local pack="${BASALT_PACKS}/${BASALT_CONVERT_OUT:-${PROFILE_BASALT_PACK_FILE}}"
    local gpus="0" mode=""
    if [ "${GPU_COUNT}" -ge 2 ]; then
        gpus="$(seq 0 $(( GPU_COUNT - 1 )) | paste -sd,)"
        mode=', "gpu-mode": "peer"'
    fi
    ENGINE_CONFIG="{\"version\": 2,
  \"models\": [{\"model\": \"${pack}\", \"alias\": \"${LLM_MODEL_ALIAS}\", \"gpu\": \"${gpus}\"${mode}, \"max-context\": ${LLM_CTX_SIZE}, \"parallel\": ${LLM_PARALLEL}${PROFILE_BASALT_ENTRY:+, ${PROFILE_BASALT_ENTRY}}}],
  \"engine\": {\"resident-experts\": true},
  \"server\": {\"port\": ${CONTAINER_PORT}}}"
    ${KUBECTL} create configmap "${APP_NAME}-basalt" -n "${NAMESPACE}" \
        --from-file=build.sh="${SCRIPT_DIR}/basalt/build.sh" --from-file=prepare.py="${SCRIPT_DIR}/basalt/prepare.py" \
        --from-literal=config.json="${ENGINE_CONFIG}" --dry-run=client -o yaml | ${KUBECTL} apply -f -
    ENGINE_CHECKSUM="$( (echo "${ENGINE_CONFIG}"; basalt_allowed_hosts; cat "${SCRIPT_DIR}"/basalt/*) | sha256sum | cut -c1-16)"
}

# Prints the pod spec from "initContainers" through the volume mounts of the server container
basalt_containers_yaml() {
    cat <<YAML
      initContainers:
        - name: build
          image: ${LLM_IMAGE_BASALT_BUILD}
          command: ["bash", "/engine/build.sh"]
          env:
            - { name: BASALT_REPO, value: "${LLM_BASALT_REPO}" }
            - { name: BASALT_REF, value: "${LLM_BASALT_REF}" }
            - { name: BASALT_HOME, value: "${BASALT_HOME}" }
            - { name: NVIDIA_VISIBLE_DEVICES, value: "void" }
          volumeMounts:
            - { name: models, mountPath: /models }
            - { name: engine, mountPath: /engine }
        - name: prepare
          image: ${LLM_IMAGE_BASALT_RUN}
          command: ["python3", "-u", "/engine/prepare.py"]
          env:
            - { name: BASALT_HOME, value: "${BASALT_HOME}" }
            - { name: BASALT_PACKS, value: "${BASALT_PACKS}" }
            - { name: BASALT_PACK_REPO, value: "${PROFILE_BASALT_PACK_REPO}" }
            - { name: BASALT_PACK_FILE, value: "${PROFILE_BASALT_PACK_FILE}" }
            - { name: BASALT_PACK_REVISION, value: "${PROFILE_BASALT_PACK_REVISION}" }
            - { name: BASALT_CONVERT_REPO, value: "${PROFILE_BASALT_CONVERT_REPO}" }
            - { name: BASALT_CONVERT_FILES, value: "${PROFILE_BASALT_CONVERT_FILES}" }
            - { name: BASALT_CONVERT_OUT, value: "${BASALT_CONVERT_OUT}" }
            - { name: HF_CACHE, value: /models }
            - { name: HF_HUB_DOWNLOAD_TIMEOUT, value: "60" }
            - name: HF_TOKEN
              valueFrom:
                secretKeyRef: { name: ${SECRET_NAME}, key: HF_TOKEN, optional: true }
          volumeMounts:
            - { name: models, mountPath: /models }
            - { name: engine, mountPath: /engine }
      containers:
        - name: ${APP_NAME}
          image: ${LLM_IMAGE_BASALT_RUN}
          command: ["sh", "-c"]
          args:
            - mkdir -p /tmp/basalt && cp /engine/config.json /tmp/basalt/ && exec ${BASALT_HOME}/bin/basalt serve --config /tmp/basalt/config.json --host 0.0.0.0 $(basalt_allowed_hosts) \${LLAMA_API_KEY:+--api-key "\$LLAMA_API_KEY"}
          env:
            - { name: LD_LIBRARY_PATH, value: "${BASALT_HOME}/lib" }
            # the server keeps its logs below HOME
            - { name: HOME, value: /models/basalt/home }
            - { name: NVIDIA_DRIVER_CAPABILITIES, value: "compute,utility" }
            - name: LLAMA_API_KEY
              valueFrom:
                secretKeyRef: { name: ${SECRET_NAME}, key: LLAMA_API_KEY, optional: true }
${GPU_ENV_YAML}
          securityContext:
            capabilities:
              add: ["IPC_LOCK"]
          ports:
            - name: http
              containerPort: ${CONTAINER_PORT}
${HOST_PORT_YAML}
          resources:
            requests:
              cpu: 500m
              memory: 1Gi
            limits:
              cpu: "${LLM_CPU_LIMIT}"
              memory: ${LLM_MEMORY_LIMIT}
${GPU_LIMIT_YAML}
          # /health answers while the model loads; ready is when it says it is loaded
          startupProbe:
            exec:
              command: &loaded ["python3", "-c", "import json,urllib.request,sys; sys.exit(0 if json.load(urllib.request.urlopen('http://127.0.0.1:${CONTAINER_PORT}/health', timeout=4)).get('loaded') else 1)"]
            periodSeconds: 10
            timeoutSeconds: 8
            failureThreshold: 180
          readinessProbe:
            exec:
              command: *loaded
            periodSeconds: 15
            timeoutSeconds: 8
          livenessProbe:
            httpGet:
              path: /health
              port: http
            periodSeconds: 30
            timeoutSeconds: 10
            failureThreshold: 6
          volumeMounts:
            - { name: models, mountPath: /models }
            - { name: engine, mountPath: /engine }
YAML
}
