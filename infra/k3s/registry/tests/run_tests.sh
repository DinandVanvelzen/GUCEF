#!/bin/bash
# ---------------------------------------------------------------------------
# Tests of the image registry kit: the guard and the keeper (test_container.py), the settings and the manifests, the
# registries.yaml of the nodes, and the scripts of ../../common that bring images to k3s (against stand-ins for kubectl,
# docker, sudo and curl). No cluster, no registry, no root, no network. Needs bash, python3 with the yaml module.
# Usage: tests/run_tests.sh
# ---------------------------------------------------------------------------
TESTS_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
KIT="$(cd "${TESTS_DIR}/.." && pwd)"
K3S="$(cd "${KIT}/.." && pwd)"
WORK="$(mktemp -d)" || exit 1
trap 'rm -rf "${WORK}"' EXIT
PASSED=0 FAILED=0
# check <text> <command>...
check()
{
    local text="$1"
    shift
    if "$@" > "${WORK}/check.log" 2>&1; then
        PASSED=$((PASSED + 1)); echo "  ok    ${text}"
    else
        FAILED=$((FAILED + 1)); echo "  FAIL  ${text}"; sed 's/^/        /' "${WORK}/check.log" | tail -n 15
    fi
}
equal() { [ "$1" = "$2" ] || { printf 'expected: %s\ngot:      %s\n' "$2" "$1"; return 1; }; }
not() { ! "$@"; }

echo "syntax"
for file in "${KIT}"/*.sh "${K3S}"/common/*.sh "${K3S}"/forgejo/registry/setup-node.sh "${K3S}"/forgejo/publish-setup.sh "${K3S}"/forgejo/runner/setup.sh \
    "${K3S}"/{assettools,devicecontrol,websearch,imagegen,irc/hub,livekit/bot-bridge}/build-image.sh "${K3S}"/{assettools,devicecontrol,websearch,imagegen,irc,livekit,matrix,jenkins,gucef_dev}/*.sh "${K3S}/setup.sh"; do
    check "${file#"${K3S}/"}" bash -n "${file}"
done

echo "guard and keeper"
check "test_container.py" python3 "${TESTS_DIR}/test_container.py"

# ---------------------------------------------------------------------------
echo "settings and manifests"
# ---------------------------------------------------------------------------
# a copy of the kit, so that the settings of this machine play no part
mkdir -p "${WORK}/k3s/forgejo"
cp -r "${KIT}" "${WORK}/k3s/registry"
cp -r "${K3S}/common" "${WORK}/k3s/common"
rm -f "${WORK}"/k3s/registry/{config,secrets,installed}.env
COPY="${WORK}/k3s/registry"
in_kit() { env -u REGISTRY_KIT_DIR K3S_IMAGE_KUBECONFIG=/nonexistent bash -c "source '${COPY}/lib.sh'; $1"; }
cat > "${WORK}/mounts" <<'M'
/dev/sda1 / ext4 rw 0 0
//nas/data /mnt/data cifs rw 0 0
//nas/one /mnt/my\040mirror cifs rw 0 0
/dev/md0 /mnt/raid ext4 rw 0 0
M
check "the share is the only network share with mirror or raid in its name" equal "$(in_kit "detect_share_dir '${WORK}/mounts'")" "/mnt/my mirror/container-registry"
echo "//nas/two /mnt/raid2 cifs rw 0 0" >> "${WORK}/mounts"
check "two of them: none is chosen" equal "$(in_kit "detect_share_dir '${WORK}/mounts'")" ""

settings() { printf 'REGISTRY_HOST=registry.example\nREGISTRY_SHARE_DIR=/mnt/share/container-registry\nREGISTRY_NODE=node-1\n%s\n' "$1" > "${COPY}/config.env"; }
RENDER='load_settings; REGISTRY_IMAGE=gucef-registry:1 STORE_UID=10001 STORE_GID=10001 PASSWORDS_HASH=x; render_manifests'
settings ""
in_kit "${RENDER}" > "${WORK}/manifests.yaml"
check "the manifests are complete YAML without a placeholder" python3 - "${WORK}/manifests.yaml" <<'P'
import json, sys, yaml
text = open(sys.argv[1]).read()
assert "${" not in text, [l for l in text.splitlines() if "${" in l]
objects = {(o["kind"], o["metadata"]["name"]): o for o in yaml.safe_load_all(text) if o}
json.loads(objects["ConfigMap", "registry-config"]["data"]["config.json"])
pod = objects["Deployment", "registry"]["spec"]["template"]["spec"]
share = [v for v in pod["volumes"] if "hostPath" in v]
assert share and all(v["hostPath"]["path"].startswith("/mnt/share") and v["hostPath"].get("type") == "Directory" for v in share), share
assert pod["containers"][0]["imagePullPolicy"] == "Never"
ports = [p.get("nodePort") for o in objects.values() if o["kind"] == "Service" for p in o["spec"]["ports"]]
assert ports == [30500], ports
P
check "the keeper may change workloads when it follows latest" grep -q '"patch"' "${WORK}/manifests.yaml"
settings "REGISTRY_FOLLOW_LATEST=false"
in_kit "${RENDER}" > "${WORK}/manifests2.yaml"
check "and may not when it does not" not grep -q '"patch"' "${WORK}/manifests2.yaml"
for bad in "REGISTRY_PORT=5000" "REGISTRY_KEEP_COUNT=0" "REGISTRY_SHARE_DIR=relative" "REGISTRY_SHARE_DIR=/mnt/../etc" "REGISTRY_PREFIX=A/b" "REGISTRY_HOST=a b" "REGISTRY_FOLLOW_LATEST=yes"; do
    settings "${bad}"
    check "refused: ${bad}" not in_kit load_settings
done

# ---------------------------------------------------------------------------
echo "registries.yaml of a node"
# ---------------------------------------------------------------------------
NODE="${WORK}/registries.yaml"
echo "pull-token-of-the-test" > "${WORK}/token"
node() { bash "${K3S}/forgejo/registry/setup-node.sh" --token-file "${WORK}/token" --file "${NODE}" --no-restart "$@"; }
cat > "${NODE}" <<'Y'
mirrors:
  "git.example:32001":
    endpoint: ["http://git.example:32001"]
configs:
  "git.example:32001":
    auth: {username: bot, password: other-token-of-the-test}
Y
NODE_ARGS=( --registry registry.example:30500 --user pull --endpoint 127.0.0.1:30500 --endpoint registry.example:30500 )
check "a dry run shows no token, also not of the other registry" bash -c "bash '${K3S}/forgejo/registry/setup-node.sh' --token-file '${WORK}/token' --file '${NODE}' --no-restart --dry-run ${NODE_ARGS[*]} > '${WORK}/dry.log' 2>&1; grep -q registry.example '${WORK}/dry.log' && ! grep -q -e pull-token -e other-token '${WORK}/dry.log'"
check "the registry is added" node "${NODE_ARGS[@]}"
check "beside the one that is there, with both endpoints and their logins" python3 - "${NODE}" <<'P'
import sys, yaml
d = yaml.safe_load(open(sys.argv[1]))
assert d["mirrors"]["git.example:32001"]["endpoint"] == ["http://git.example:32001"]
assert d["configs"]["git.example:32001"]["auth"]["password"] == "other-token-of-the-test"
assert d["mirrors"]["registry.example:30500"]["endpoint"] == ["http://127.0.0.1:30500", "http://registry.example:30500"]
assert all(d["configs"][e]["auth"] == {"username": "pull", "password": "pull-token-of-the-test"} for e in ("127.0.0.1:30500", "registry.example:30500"))
P
before="$(stat -c %Y.%i "${NODE}")"
check "a second run" node "${NODE_ARGS[@]}"
check "changes nothing" equal "$(stat -c %Y.%i "${NODE}")" "${before}"

# ---------------------------------------------------------------------------
echo "images to k3s (common/image-import.sh, common/registry.sh)"
# ---------------------------------------------------------------------------
BIN="${WORK}/bin"
FAKE="${WORK}/fake"
mkdir -p "${BIN}" "${FAKE}"
export FAKE
cat > "${BIN}/kubectl" <<'S'
#!/bin/bash
[ ! -e "${FAKE}/cluster-down" ] || exit 1
case "$*" in
    *"get node "*) cat "${FAKE}/node-images" ;;
    *"--field-selector"*) cat "${FAKE}/running" ;;
    *"get pods,deployments"*) cat "${FAKE}/used" ;;
    *"get deployments,statefulsets"*) cat "${FAKE}/cluster.json" ;;
    *" create job "*) echo '{"spec":{"template":{"spec":{"containers":[{"name":"backup","image":"old","imagePullPolicy":"Never"}]}}}}' ;;
    *" create -f -"*) echo "job $(cat)" >> "${FAKE}/calls" ;;
    *" get job "*) [ -e "${FAKE}/refuse-backup" ] && echo "Failed " || echo "Complete " ;;
    *" patch "*) echo "patch $6 $4/$7 ${*: -1}" >> "${FAKE}/calls" ;;
    *numberReady*) grep -q -x "$4/$7" "${FAKE}/crashes" 2>/dev/null && echo 1/ || echo 1/1 ;;
    *waiting.reason*) cat "${FAKE}/waiting" 2>/dev/null ;;
    *"rollout status"*) echo "rollout $4/${7#*/}" >> "${FAKE}/calls"; ! grep -q -x "$4/${7#*/}" "${FAKE}/refuse-rollout" 2>/dev/null ;;
esac
S
cat > "${BIN}/docker" <<'S'
#!/bin/bash
echo "docker $*" >> "${FAKE}/calls"
case "$1" in
    images) [[ "$2" != --* ]] || set -- images ".*"
            cut -d' ' -f1 "${FAKE}/docker-images" | grep "^$2:" ;;
    tag) id="$(awk -v n="$2" '$1 == n { print $3 }' "${FAKE}/docker-images")"; echo "$3 ${id:-sha256:0123456789abcdef}" >> "${FAKE}/tagged" ;;
    # an image has its id in the third column; without one every name exists
    image) [ "$4" != "{{.Id}}" ] || { awk -v n="${*: -1}" '$1 == n { print $3; f = 1 } END { exit !f }' "${FAKE}/docker-images" | grep . && exit 0
               [ -e "${FAKE}/registry-content" ] && exit 1; echo "sha256:0123456789abcdef"; exit 0; }
           awk -v n="${*: -1}" '$1 == n { print $2; f = 1 } END { exit !f }' "${FAKE}/docker-images" ;;
    save) echo archive ;;
    push) [ ! -e "${FAKE}/registry-content" ] || { ! { [ -e "${FAKE}/refuse-push" ] && grep -q -F -f "${FAKE}/refuse-push" <<< "${*: -1}"; } && grep "^${*: -1} " "${FAKE}/tagged" | tail -n 1 >> "${FAKE}/registry-content"; exit; }
          [ -f "${DOCKER_CONFIG}/config.json" ] && [ "$(stat -c %a "${DOCKER_CONFIG}")" = 700 ] && ! { [ -e "${FAKE}/refuse-push" ] && grep -q -F -f "${FAKE}/refuse-push" <<< "${*: -1}"; } ;;
esac
S
cat > "${BIN}/sudo" <<'S'
#!/bin/bash
echo "sudo $*" >> "${FAKE}/calls"
case "$*" in
    *"images import"*) cat > /dev/null ;;
    *"images ls -q"*) cat "${FAKE}/containerd" ;;
    *"pinned=pinned"*) [ ! -e "${FAKE}/refuse-pin" ] ;;
esac
S
cat > "${BIN}/curl" <<'S'
#!/bin/bash
echo "curl $*" >> "${FAKE}/calls"
case "$*" in
    *http_code*) cat "${FAKE}/registry-code" ;;
    */manifests/*) cat > /dev/null
        [ -e "${FAKE}/registry-content" ] || { cat "${FAKE}/manifest-head"; exit; }
        # a registry with a memory: the digest of an image is its id
        name="${*: -1}" name="${name#http://}" name="${name/\/v2\//\/}" name="${name/\/manifests\//:}"
        digest="$(awk -v n="${name}" '$1 == n { d = $2 } END { print d }' "${FAKE}/registry-content")"
        [ -n "${digest}" ] && printf 'HTTP/1.1 200 OK\r\nDocker-Content-Digest: %s\r\n' "${digest}" || printf 'HTTP/1.1 404 Not Found\r\n' ;;
esac
S
printf '#!/bin/bash\necho Node-1\n' > "${BIN}/hostname"
chmod +x "${BIN}"/*
DIGEST="sha256:$(printf 'a%.0s' $(seq 64))"
RKIT="${FAKE}/registry"
reset()
{
    rm -rf "${FAKE:?}"/*
    touch "${FAKE}"/{node-images,running,used,docker-images,containerd,calls}
    echo 401 > "${FAKE}/registry-code"
    printf 'HTTP/1.1 200 OK\r\nDocker-Content-Digest: %s\r\n' "${DIGEST}" > "${FAKE}/manifest-head"
}
with_registry()
{
    mkdir -p "${RKIT}"
    printf 'REGISTRY_HOST=registry.example\nREGISTRY_PORT=30500\nREGISTRY_PREFIX=images\n' > "${RKIT}/installed.env"
    printf 'REGISTRY_PUSH_PASSWORD=push-password-of-the-test\n' > "${RKIT}/secrets.env"
}
run() { PATH="${BIN}:${PATH}" REGISTRY_KIT_DIR="${RKIT}" K3S_IMAGE_KUBECONFIG=/fake bash -c "fail() { echo \"ERROR: \$*\" >&2; exit 1; }; source '${K3S}/common/image-import.sh'; $1"; }
called() { grep -q -x -F -- "$1" "${FAKE}/calls"; }

reset
check "full name: no namespace" equal "$(run 'image_full_name web:1')" "docker.io/library/web:1"
check "full name: a namespace" equal "$(run 'image_full_name team/web:1')" "docker.io/team/web:1"
check "full name: a registry" equal "$(run 'image_full_name registry.example:30500/images/web-deb-cxx17-amd64:1')" "registry.example:30500/images/web-deb-cxx17-amd64:1"
echo "docker.io/team/web:1" > "${FAKE}/node-images"
check "k3s has an image with a namespace" run 'k3s_has_image team/web:1'
check "k3s does not have another tag of it" not run 'k3s_has_image team/web:2'
echo "docker.io/library/api:3" > "${FAKE}/running"
check "a running container is proof as well" run 'k3s_has_image api:3'

printf '%s\n' "web:old 2024-01-01T00:00:00Z" "web:used 2024-01-02T00:00:00Z" "web:now 2024-01-03T00:00:00Z" "web:newer 2024-01-04T00:00:00Z" > "${FAKE}/docker-images"
echo "docker.io/library/web:used" > "${FAKE}/used"
run 'docker_remove_older_versions web:now'
check "docker: an older version is removed" called "docker rmi web:old"
check "docker: only that one, not a used, a newer or the same version" equal "$(grep -c 'docker rmi' "${FAKE}/calls")" 1
: > "${FAKE}/calls"
touch "${FAKE}/cluster-down"
run 'docker_remove_older_versions web:now'
check "docker: nothing is removed when the cluster does not answer" not grep -q 'docker rmi' "${FAKE}/calls"
rm "${FAKE}/cluster-down"

printf '%s\n' docker.io/library/web:old docker.io/library/web:used docker.io/library/web:now docker.io/library/webshop:1 > "${FAKE}/containerd"
: > "${FAKE}/calls"
check "import: deliver without a registry" equal "$(run 'image_deliver web:now false > /dev/null; echo "${IMAGE_REF}"')" "web:now"
check "import: the image is pinned" called "sudo k3s ctr images label docker.io/library/web:now io.cri-containerd.pinned=pinned"
check "import: the pin of the unused older version is taken off" called "sudo k3s ctr images label docker.io/library/web:old io.cri-containerd.pinned="
check "import: that of no other image" equal "$(grep -c 'pinned=$' "${FAKE}/calls")" 1
touch "${FAKE}/refuse-pin"
check "import: an image that cannot be pinned is an error" not run 'image_deliver web:now true'

reset; with_registry
: > "${FAKE}/registry-content"
printf '%s\n' "web:1.0 2024-01-01T00:00:00Z ${DIGEST}" "team/web:latest 2024-01-01T00:00:00Z sha256:0123456789abcdef" > "${FAKE}/docker-images"
check "push: deliver with a registry names latest and the digest" equal "$(run 'image_deliver web:1.0 false > /dev/null; echo "${IMAGE_REF}"')" "registry.example:30500/images/web-deb-cxx17-amd64:latest@${DIGEST}"
check "push: the version first, then latest" equal "$(grep '^docker push' "${FAKE}/calls" | awk '{ print $NF }' | tr '\n' ' ')" "127.0.0.1:30500/images/web-deb-cxx17-amd64:1.0 127.0.0.1:30500/images/web-deb-cxx17-amd64:latest "
check "push: nothing needs root" not grep -q '^sudo' "${FAKE}/calls"
check "push: the password is on no command line" not grep -q push-password "${FAKE}/calls"
: > "${FAKE}/calls"
run 'registry_push team/web:latest other > /dev/null'
check "push: an image without a version gets one from its content, and the given name" called "docker push -q 127.0.0.1:30500/images/other-deb-cxx17-amd64:id-0123456789ab"
echo "web-deb-cxx17-amd64:1.0" > "${FAKE}/refuse-push"
: > "${FAKE}/calls"
rm "${FAKE}/registry-content"
printf 'HTTP/1.1 404 Not Found\r\n' > "${FAKE}/manifest-head"
check "push: a failed push is an error" not run 'registry_push web:1.0'
check "push: and leaves latest where it is" not grep -q 'push.*latest' "${FAKE}/calls"
printf 'HTTP/1.1 404 Not Found\r\n' > "${FAKE}/manifest-head"
check "the registry lacks an image: it has to be built" not run 'registry_images web'
printf 000 > "${FAKE}/registry-code"
check "a registry that does not answer is an error, not a reason to import" not run 'image_deliver web:1.0 false'
check "name in the registry: format, C++ version and architecture; none of them twice" equal "$(run 'for n in web web-rpm-cxx20-arm64 jenkins-server-base gucef-sd-server-cuda86 a-deb-amd64-dbg; do registry_repository "${n}"; done' | tr '\n' ' ')" \
    "web-deb-cxx17-amd64 web-rpm-cxx20-arm64 jenkins-server-base-deb-amd64 gucef-sd-server-cuda86-deb-amd64 a-deb-amd64-dbg "
check "name in the registry: another variant" equal "$(run 'IMAGE_FORMAT=rpm IMAGE_CXX=20 IMAGE_ARCH=arm64 registry_repository web')" web-rpm-cxx20-arm64
check "name in the registry: CI makes the same names" equal "$(run 'for n in web jenkins-server-base; do registry_repository "${n}"; done' | tr '\n' ' ')" \
    "$(cd "${K3S}/../../projects/CI/scripts" && python3 -c 'import ci_image_plan as p; print(*[p.registry_name(dict({"format": "deb", "cxx": c, "arch": "amd64"}, registryName=n)) for n, c in (("web", "17"), ("jenkins-server-base", ""))], end=" ")')"
check "pull policy of a registry image" equal "$(run "image_pull_policy registry.example:30500/images/web-deb-cxx17-amd64:latest@${DIGEST}")" IfNotPresent
check "pull policy of an imported image" equal "$(run 'image_pull_policy team/web:1; image_pull_policy web:1' | sort -u)" Never

# ---------------------------------------------------------------------------
echo "filling the registry and moving the workloads (fill.sh, move.sh)"
# ---------------------------------------------------------------------------
id() { printf "sha256:$1%.0s" 1; printf "$1%.0s" $(seq 63); echo; }
lab()
{
    reset; with_registry
    : > "${FAKE}/registry-content"
    rm -rf "${COPY}/config.env"
    cp "${KIT}"/{fill,move}.sh "${COPY}/"
    settings "REGISTRY_PIN_DATA=true"
    cat > "${FAKE}/docker-images" <<D
team/store:dev 2024-01-01T00:00:00Z $(id a)
team/store:special 2024-01-01T00:00:00Z $(id b)
tool:v1 2024-01-02T00:00:00Z $(id c)
tool:v2 2024-01-03T00:00:00Z $(id d)
gucef-sd-server:v7-cuda86 2024-01-04T00:00:00Z $(id e)
team/ci:latest 2024-01-05T00:00:00Z $(id f)
records:newer 2024-01-06T00:00:00Z $(id 7)
D
    printf '%s\n' docker.io/team/store:dev docker.io/team/store:special docker.io/library/tool:v1 docker.io/library/records:gone > "${FAKE}/used"
    python3 - "$(id c)" > "${FAKE}/cluster.json" <<'P'
import json, sys
def workload(kind, name, containers, init=(), claim=False, ready=1, replicas=1):
    pod = {"containers": [dict(zip(("name", "image", "imagePullPolicy"), c)) for c in containers]}
    if init: pod["initContainers"] = [dict(zip(("name", "image", "imagePullPolicy"), c)) for c in init]
    if claim: pod["volumes"] = [{"name": "data", "persistentVolumeClaim": {"claimName": "data"}}]
    spec = {"replicas": replicas, "template": {"spec": pod}}
    if kind == "CronJob": spec = {"jobTemplate": {"spec": {"template": {"spec": pod}}}}
    return {"kind": kind, "metadata": {"namespace": name.split("/")[0], "name": name.split("/")[1]}, "spec": spec, "status": {"readyReplicas": ready}}
items = [
    workload("Deployment", "store/store", [("service", "docker.io/team/store:special", "Never")], [("check", "docker.io/team/store:dev", "Never")], claim=True, ready=0),
    workload("Deployment", "tools/tool", [("mcp", "tool:v1", "Never"), ("side", "docker.io/library/nginx:1", "IfNotPresent")]),
    workload("Deployment", "pictures/sd", [("sd", "gucef-sd-server:v7-cuda86", "Never")], claim=True),
    workload("StatefulSet", "ci/ci", [("ci", "team/ci:latest", "Never")], claim=True),
    workload("Deployment", "records/records", [("service", "records:gone", "Never")], claim=True, ready=0),
    workload("CronJob", "records/backup", [("backup", "records:gone", "Never")], claim=True),
    workload("CronJob", "tools/nightly", [("job", "tool:v1", "Never")]),
    workload("Deployment", "registry/registry", [("registry", "gucef-registry:1", "Never")], claim=True),
    workload("Deployment", "web/done", [("web", "registry.example:30500/images/web-deb-cxx17-amd64:v1@sha256:1", "IfNotPresent")], claim=True),
    {"kind": "Pod", "metadata": {"namespace": "tools", "name": "tool-1"}, "spec": {}, "status": {"containerStatuses": [{"image": "docker.io/library/tool:v1", "imageID": sys.argv[1]}]}},
]
print(json.dumps({"items": items}))
P
}
kit() { env PATH="${BIN}:${PATH}" REGISTRY_KIT_DIR="${RKIT}" KUBECONFIG_PATH=/fake K3S_IMAGE_KUBECONFIG=/fake REGISTRY_MOVE_PAUSE=0 bash "${COPY}/$1.sh" "${@:2}"; }
patched() { grep "^patch $1 $2 " "${FAKE}/calls" | tail -n "${3:-1}" | cut -d' ' -f4-; }
BASE="registry.example:30500/images"
json() { python3 -c 'import json, sys; sys.exit(json.loads(sys.argv[1]) != json.loads(sys.argv[2]))' "$1" "$2" || { printf 'got: %s\nnot: %s\n' "$1" "$2"; return 1; }; }

lab
check "docker's copy for a name: the version that runs, not the newest" equal "$(run 'docker_copy_of tool')" "tool:v1"
check "docker's copy: none is an error" not run 'docker_copy_of other'
check "the picture server has its processor in its name" equal "$(run 'registry_name_of gucef-sd-server:v7-cuda86; registry_name_of a.b:5/x/gucef-sd-server:v7-cpu@sha256:1; registry_name_of team/web:1-cpu' | tr '\n' ' ')" "gucef-sd-server-cuda86 gucef-sd-server-cpu web "

kit move --dry-run > "${WORK}/plan.log" 2>&1
check "move --dry-run says what changes" bash -c "grep -q 'deployment tools/tool: it restarts' '${WORK}/plan.log' && grep -q 'service: docker.io/team/store:special -> ${BASE}/store-deb-cxx17-amd64:special (the version it has; pinned to it)' '${WORK}/plan.log' && grep -q 'records/records: LEFT AS IT IS' '${WORK}/plan.log'"
check "and changes nothing" not grep -q -E '^(patch|docker (push|tag)|rollout)' "${FAKE}/calls"
mv "${RKIT}/installed.env" "${WORK}/installed.env"
settings "REGISTRY_PIN_DATA=true"
check "it works before the registry is installed" kit move --dry-run
check "a real run does not" not kit move
check "fill.sh --list says where an image would come from, also then" bash -c "$(declare -f kit); BIN='${BIN}' RKIT='${RKIT}' COPY='${COPY}'; kit fill --list | grep -q 'dev-base: missing, to be built from its Dockerfile'"
mv "${WORK}/installed.env" "${RKIT}/installed.env"

lab
printf 'REGISTRY_MOVE_HINT_records=A="b c" /x/deploy.sh --image {image}\n' >> "${COPY}/config.env"
kit move > "${WORK}/move.log" 2>&1
check "move: a workload that is left is no failure" equal "$?" 0
check "move: the plan comes before the first change" bash -c "[ \"\$(grep -n 'Workloads to move' '${WORK}/move.log' | cut -d: -f1)\" -lt \"\$(grep -n '^Pushing' '${WORK}/move.log' | head -n 1 | cut -d: -f1)\" ]"
check "move: two versions in one pod stay two versions, pinned" json "$(patched deployment store/store)" \
    "{\"spec\":{\"template\":{\"spec\":{\"initContainers\":[{\"name\":\"check\",\"image\":\"${BASE}/store-deb-cxx17-amd64:dev@$(id a)\",\"imagePullPolicy\":\"IfNotPresent\"}],\"containers\":[{\"name\":\"service\",\"image\":\"${BASE}/store-deb-cxx17-amd64:special@$(id b)\",\"imagePullPolicy\":\"IfNotPresent\"}]}}}}"
check "move: without data it follows latest, and the other container stays" json "$(patched deployment tools/tool)" \
    "{\"spec\":{\"template\":{\"spec\":{\"containers\":[{\"name\":\"mcp\",\"image\":\"${BASE}/tool-deb-cxx17-amd64:latest@$(id c)\",\"imagePullPolicy\":\"IfNotPresent\"}]}}}}"
check "move: a CronJob" json "$(patched cronjob tools/nightly)" \
    "{\"spec\":{\"jobTemplate\":{\"spec\":{\"template\":{\"spec\":{\"containers\":[{\"name\":\"job\",\"image\":\"${BASE}/tool-deb-cxx17-amd64:latest@$(id c)\",\"imagePullPolicy\":\"IfNotPresent\"}]}}}}}}"
check "move: the picture server under the name of its processor" bash -c "grep -q 'patch deployment pictures/sd .*${BASE}/gucef-sd-server-cuda86-deb-amd64:v7-cuda86@' '${FAKE}/calls'"
check "move: with data and only 'latest', the version is its content" bash -c "grep -q 'patch statefulset ci/ci .*${BASE}/ci-deb-cxx17-amd64:id-ffffffffffff@' '${FAKE}/calls'"
check "move: the workload with data and no image is not touched" not grep -q -E '^(patch|rollout) .*records/' "${FAKE}/calls"
check "move: its command is printed, with the newest version, which was pushed" bash -c "grep -q -F 'A=\"b c\" /x/deploy.sh --image ${BASE}/records-deb-cxx17-amd64:newer' '${WORK}/move.log' && grep -q '/records-deb-cxx17-amd64:newer ' '${FAKE}/registry-content'"
check "move: the registry itself and what is on a registry stay" not grep -q -E '^patch .*(registry/registry|web/done)' "${FAKE}/calls"
check "move: nothing needs root" not grep -q '^sudo' "${FAKE}/calls"

lab
echo "127.0.0.1:30500/images/store-deb-cxx17-amd64:latest $(id 9)" >> "${FAKE}/registry-content"
echo "127.0.0.1:30500/images/store-deb-cxx17-amd64:special $(id 8)" >> "${FAKE}/registry-content"
check "move: latest of the registry is elsewhere" kit move store/store
check "move: it stays there" equal "$(grep -c '/store-deb-cxx17-amd64:latest' "${FAKE}/registry-content")" 1
check "move: a tag that names another image stays, the image gets one from its content" bash -c "grep -q 'patch deployment store/store .*${BASE}/store-deb-cxx17-amd64:id-bbbbbbbbbbbb@$(id b)' '${FAKE}/calls' && [ \"\$(grep -c '/store-deb-cxx17-amd64:special ' '${FAKE}/registry-content')\" -eq 1 ]"
check "move: only the named workload" equal "$(grep -c '^patch' "${FAKE}/calls")" 1
check "move: a workload that does not exist is an error" not kit move no/such

lab
printf '%s\n' tools/tool store/store > "${FAKE}/refuse-rollout"
kit move > "${WORK}/move.log" 2>&1
check "move: a workload that does not start is a failure" equal "$?" 1
check "move: the others are moved" grep -q '^patch statefulset ci/ci' "${FAKE}/calls"
check "move: with the same version it stays on the registry: the image is not the cause" bash -c "[ \"\$(grep -c '^patch deployment tools/tool' '${FAKE}/calls')\" -eq 1 ] && grep -q 'tools/tool (does not start again, with the image it had' '${WORK}/move.log'"
check "move: one that did not run keeps the new one" equal "$(grep -c '^patch deployment store/store' "${FAKE}/calls")" 1
OLD='{"spec":{"template":{"spec":{"containers":[{"name":"mcp","image":"tool:v1","imagePullPolicy":"Never"}]}}}}'
lab
echo tools/tool > "${FAKE}/refuse-rollout"
echo "tool-1 ImagePullBackOff" > "${FAKE}/waiting"
kit move tools/tool > "${WORK}/move.log" 2>&1
check "move: one that ran and cannot pull its image gets the old one back" json "$(patched deployment tools/tool)" "${OLD}"
lab
echo "127.0.0.1:30500/images/tool-deb-cxx17-amd64:latest $(id 9)" >> "${FAKE}/registry-content"
echo tools/tool > "${FAKE}/crashes"
check "move: a program that starts and ends is a failure" not kit move tools/tool
check "move: one that ran and does not run with another version gets the old one back" json "$(patched deployment tools/tool)" "${OLD}"
lab
echo "gucef-sd-server" > "${FAKE}/refuse-push"
check "move: an image that cannot be pushed is a failure" not kit move
check "move: its workload is not touched, the others are" bash -c "! grep -q '^patch deployment pictures/sd' '${FAKE}/calls' && grep -q '^patch deployment tools/tool' '${FAKE}/calls'"
lab
sed -i "s/$(id c)/$(id 5)/" "${FAKE}/cluster.json"
sed -i 's/"name": "tool"}, "spec": {"replicas": 1, "template": {"spec": {/&"volumes": [{"name": "d", "hostPath": {"path": "\/d"}}], /' "${FAKE}/cluster.json"
kit move --dry-run tools/tool > "${WORK}/plan.log" 2>&1
check "move: with data, a rebuilt image of the same name in docker is not the version it has" grep -q 'tool:v1 of docker is not the image that runs' "${WORK}/plan.log"
check "move --latest: a workload with data follows latest when told to" bash -c "$(declare -f kit); BIN='${BIN}' RKIT='${RKIT}' COPY='${COPY}'; kit move --latest tools/tool && grep -q 'patch deployment tools/tool .*${BASE}/tool-deb-cxx17-amd64:latest@' '${FAKE}/calls'"
check "move --latest needs a name" not kit move --latest
lab
settings ""
check "move: by default a workload with data follows latest" bash -c "$(declare -f kit); BIN='${BIN}' RKIT='${RKIT}' COPY='${COPY}'; kit move store/store && grep -q 'patch deployment store/store .*${BASE}/store-deb-cxx17-amd64:latest@' '${FAKE}/calls'"
lab
echo "127.0.0.1:30500/images/web-deb-cxx17-amd64:latest $(id 9)" >> "${FAKE}/registry-content"
check "move --latest: also one that is pinned to an image of the registry" bash -c "$(declare -f kit); BIN='${BIN}' RKIT='${RKIT}' COPY='${COPY}'; kit move --latest web/done && grep -q 'patch deployment web/done .*${BASE}/web-deb-cxx17-amd64:latest@$(id 9)' '${FAKE}/calls'"

lab
OTHER="$(id 9)"
echo "127.0.0.1:30500/images/tool-deb-cxx17-amd64:v2 ${OTHER}" >> "${FAKE}/registry-content"
run 'registry_push tool:v2 > /dev/null; echo "${IMAGE_REF}"' > "${WORK}/ref"
check "push: another image with the same tag keeps it, the new one gets a tag from its content and latest" bash -c "[ \"\$(grep '/tool-deb-cxx17-amd64:v2 ' '${FAKE}/registry-content')\" = '127.0.0.1:30500/images/tool-deb-cxx17-amd64:v2 ${OTHER}' ] && grep -q '/tool-deb-cxx17-amd64:id-dddddddddddd $(id d)' '${FAKE}/registry-content' && grep -q -x '${BASE}/tool-deb-cxx17-amd64:latest@$(id d)' '${WORK}/ref'"

lab
settings "REGISTRY_BACKUP_JOB_records=backup"
kit move --dry-run > "${WORK}/plan.log" 2>&1
check "move: the plan names the backup before another version" grep -q 'deployment records/records: .*after a backup by the CronJob backup' "${WORK}/plan.log"
kit move records/records > "${WORK}/move.log" 2>&1
check "move: the backup runs with the new image, before the change" bash -c "[ \"\$(grep -E '^(job|patch) ' '${FAKE}/calls' | cut -d' ' -f1 | tr '\n' ' ')\" = 'job patch ' ] && grep -q '^job .*${BASE}/records-deb-cxx17-amd64:latest@$(id 7)' '${FAKE}/calls'"
lab
settings "REGISTRY_BACKUP_JOB_records=backup"
touch "${FAKE}/refuse-backup"
check "move: a failed backup is a failure" not kit move records/records
check "move: and the workload is not changed" not grep -q '^patch' "${FAKE}/calls"
lab
settings "REGISTRY_BACKUP_JOB_store=backup"
kit move tools/tool > /dev/null 2>&1
check "move: no backup for the version it has, or for another namespace" not grep -q '^job' "${FAKE}/calls"

lab
# a kit with three images: docker has the first, a script builds the second, CI makes the third
sed -i '/^IMAGES=(/,/^)/c IMAGES=( "tool|tool|build.sh" "made|made|build.sh" "ours|ours|" "sd|gucef-sd-server-cuda86|" )' "${COPY}/fill.sh"
sed -i -e "/^arch=/,/^IMAGES+=/d" -e "/^IMAGES+=/d" "${COPY}/fill.sh"
printf '#!/bin/bash\necho "built $*" >> "${FAKE}/calls"\numask >> "${FAKE}/umasks"\necho "127.0.0.1:30500/images/made-deb-cxx17-amd64:latest %s" >> "${FAKE}/registry-content"\n' "$(id 1)" > "${WORK}/k3s/build.sh"
check "fill --list: an image of ours that is missing comes from CI" bash -c "$(declare -f kit); BIN='${BIN}' RKIT='${RKIT}' COPY='${COPY}'; kit fill --list | grep -q 'ours: missing, to be made by CI'"
( umask 077; kit fill > "${WORK}/fill.log" 2>&1 )
check "fill: an image of ours that is nowhere is no failure" equal "$?" 0
check "fill: it is named, and what makes it" grep -q '^Not there until CI has published .*: ours$' "${WORK}/fill.log"
check "fill: asked for by name it is an error" not kit fill ours
check "fill: an image of docker is pushed without a build, the version that runs" grep -q "images/tool-deb-cxx17-amd64:latest $(id c)" "${FAKE}/registry-content"
check "fill: an image of ours in docker is pushed under its name in the registry" grep -q "images/gucef-sd-server-cuda86-deb-amd64:latest $(id e)" "${FAKE}/registry-content"
check "fill: only what docker lacks and has a Dockerfile of its own is built" equal "$(grep '^built' "${FAKE}/calls")" "built --build"
check "fill: what a build makes is readable for the user of the image, whatever the umask is" equal "$(tail -n 1 "${FAKE}/umasks")" 0022
: > "${FAKE}/calls"
kit fill tool made > "${WORK}/fill.log" 2>&1
check "fill: a second run does nothing" not grep -q -E '^(built|docker push)' "${FAKE}/calls"
kit fill --build made > /dev/null 2>&1
check "fill --build builds although the registry has it" grep -q '^built --build' "${FAKE}/calls"
: > "${FAKE}/calls"
check "fill --build of an image of ours is refused" not kit fill --build ours
check "fill --build needs a name" not kit fill --build
check "and nothing is built" not grep -q '^built' "${FAKE}/calls"

# ---------------------------------------------------------------------------
echo "install.sh from nothing to a second run, and setup.sh"
# ---------------------------------------------------------------------------
# a copy of the kit with stand-ins that remember what was made; its own fill.sh and move.sh are above
INST="${WORK}/inst"
mkdir -p "${INST}/k3s/forgejo/registry" "${INST}/share" "${INST}/state" "${INST}/bin" "${INST}/home"
cp -r "${KIT}" "${K3S}/common" "${INST}/k3s/"
rm -f "${INST}"/k3s/registry/{config.env,secrets.env,installed.env}
IKIT="${INST}/k3s/registry"
printf 'REGISTRY_HOST=registry.example\nREGISTRY_SHARE_DIR=%s/share/container-registry\n' "${INST}" > "${IKIT}/config.env"
export ISTATE="${INST}/state"
cat > "${INST}/bin/kubectl" <<'S'
#!/bin/bash
shift 2     # --kubeconfig
echo "kubectl $*" >> "${ISTATE}/calls"
case "$*" in
    "get nodes") ;;
    "get nodes -o jsonpath={range"*) printf 'node-1\nnode-2\n' ;;
    "get node node-2 "*conditions*) cat "${ISTATE}/node-2" ;;
    "get node "*annotations*) key="${*: -1}"; key="${key#*gucef\\.org/}"; cat "${ISTATE}/$3.${key%%\}*}" 2>/dev/null ;;
    "annotate node "*) pair="${*: -1}"; pair="${pair#gucef.org/}"; printf '%s' "${pair#*=}" > "${ISTATE}/$3.${pair%%=*}" ;;
    *"get secret registry-users "*) cat "${ISTATE}/secret" 2>/dev/null ;;
    *"annotate secret registry-users "*) printf '%s' "${*: -1}" | sed 's/^[^=]*=//' > "${ISTATE}/secret" ;;
    *"get deployment forgejo") exit 1 ;;
    *"get secret "*) exit 1 ;;
    *"apply "*-) cat > /dev/null ;;
    *"apply "*) cp "${*: -1}" "${ISTATE}/manifests.$(ls "${ISTATE}" | grep -c '^manifests')" ;;
    *"get deployments,statefulsets"*) echo '{"items": []}' ;;
esac
S
cat > "${INST}/bin/docker" <<'S'
#!/bin/bash
echo "docker $*" >> "${ISTATE}/calls"
case "$1" in
    info) [ ! -e "${ISTATE}/no-docker" ] ;;
    images) ;;
    build) echo "$4" >> "${ISTATE}/built" ;;
    image) grep -q -x -- "${*: -1}" "${ISTATE}/built" 2>/dev/null ;;
    save) echo archive > "$3" ;;
    run) case "$*" in
            *htpasswd*) cat > /dev/null; echo "${*: -1}:hash" ;;
            *) cat > /dev/null; mkdir -p "${IDIR}/share/container-registry/bootstrap"; echo a > "${IDIR}/share/container-registry/bootstrap/${*: -1}" ;;
         esac ;;
esac
S
printf '#!/bin/bash\necho "sudo $*" >> "${ISTATE}/calls"\n' > "${INST}/bin/sudo"
printf '#!/bin/bash\ncat "${ISTATE}/fstype"\n' > "${INST}/bin/findmnt"
printf '#!/bin/bash\necho Node-1\n' > "${INST}/bin/hostname"
printf '#!/bin/bash\n[ "$1" = -q ] || exit 1\n' > "${INST}/bin/nvidia-smi"
cat > "${INST}/bin/curl" <<'S'
#!/bin/bash
cat > /dev/null < <([ -t 0 ] || cat)
case "$*" in *http_code*) printf 401 ;; *) ;; esac
S
chmod +x "${INST}"/bin/*
echo cifs > "${ISTATE}/fstype"
echo Unknown > "${ISTATE}/node-2"
: > "${ISTATE}/calls"
# nothing is built here: the images with a Dockerfile are only named
sed -i '/^    "\(jenkins-server\|call-bridge\)|/d; /^IMAGES+=( "dev-base/d' "${IKIT}/fill.sh"
install_kit() { env -u KUBECONFIG_PATH PATH="${INST}/bin:${PATH}" IDIR="${INST}" HOME="${INST}/home" REGISTRY_KIT_DIR="${IKIT}" bash "${IKIT}/install.sh" "$@" > "${INST}/log" 2>&1 < /dev/null; }
said() { grep -q -- "$1" "${INST}/log" || { cat "${INST}/log"; return 1; }; }
touch "${ISTATE}/no-docker"
check "install: without docker it fails" not install_kit
check "install: and says so in one line" said '^ERROR: docker does not answer'
rm "${ISTATE}/no-docker"
echo ext4 > "${ISTATE}/fstype"
check "install: without the share it fails" not install_kit
check "install: and says so" said "^ERROR: .*not on a mounted network share"
check "install: nothing was made before that" not grep -q -E 'apply|create|^sudo|build' "${ISTATE}/calls"
echo cifs > "${ISTATE}/fstype"
check "install: docker and registry empty, no packages of CI, a node that is off, no Forgejo: it works" bash -c "$(declare -f install_kit); INST='${INST}' IKIT='${IKIT}'; install_kit || { cat '${INST}/log'; exit 1; }"
check "install: it says which images CI has to make" said '^Not there until CI has published .*asset-store-service'
check "install: which node is open" said 'not configured to pull from it: node-2'
check "install: and that CI is not there" said '^Forgejo is not installed'
cp "${IKIT}/secrets.env" "${INST}/secrets.first"
: > "${ISTATE}/calls"
check "install: a second run succeeds" install_kit
check "install: it needs no root" not grep -q '^sudo' "${ISTATE}/calls"
check "install: it builds and pushes nothing" not grep -q -E '^docker (build|push|save|run)' "${ISTATE}/calls"
check "install: the same manifests, the same passwords" bash -c "cmp '${ISTATE}/manifests.0' '${ISTATE}/manifests.1' && cmp '${IKIT}/secrets.env' '${INST}/secrets.first'"

# setup.sh as a whole, every component and every program that changes a machine replaced by a stand-in
SET="${WORK}/set"
mkdir -p "${SET}/k3s" "${SET}/bin" "${SET}/home"
cp "${K3S}/setup.sh" "${SET}/k3s/"
cp -r "${K3S}/common" "${SET}/k3s/"
for path in $(grep -o '\./[a-z0-9_/-]*\.sh' "${K3S}/setup.sh" | sort -u) $(sed -n 's/^ *cd \.\/\([a-z0-9-]*\)$/\1\/setup.sh/p' "${K3S}/setup.sh") nvidia/setup-host.sh local-path-provisioner/remove_duplicate_provisioner.sh; do
    case "${path}" in ./setup.sh|./get_helm.sh) continue ;; esac
    mkdir -p "$(dirname "${SET}/k3s/${path}")"
    printf '#!/bin/bash\necho "%s" >> "${SETLOG}"\n' "${path#./}" > "${SET}/k3s/${path}"
    chmod +x "${SET}/k3s/${path}"
done
cp "${KIT}/lib.sh" "${SET}/k3s/registry/"
printf '#!/bin/bash\necho registry/install.sh >> "${SETLOG}"\n[ ! -e "${SETLOG}.refuse" ]\n' > "${SET}/k3s/registry/install.sh"
for program in sudo kubectl helm curl k3s; do printf '#!/bin/bash\n' > "${SET}/bin/${program}"; chmod +x "${SET}/bin/${program}"; done
export SETLOG="${SET}/log"
set_up() { : > "${SETLOG}"; ( cd / && env PATH="${SET}/bin:${PATH}" HOME="${SET}/home" CI_ENGINE=all MYSQL=skip "$@" bash "${SET}/k3s/setup.sh" > "${SET}/out" 2>&1 < /dev/null ); }
set_up IMAGE_REGISTRY=enabled
check "setup.sh: the registry before the components, and once more after them" equal "$(grep -n 'registry/install.sh\|^llm/\|^forgejo/setup\|^irc/' "${SETLOG}" | cut -d: -f2 | tr '\n' ' ')" \
    "registry/install.sh llm/setup.sh forgejo/setup.sh irc/setup.sh registry/install.sh "
touch "${SETLOG}.refuse"
set_up IMAGE_REGISTRY=enabled
check "setup.sh: a registry that fails does not stop the components" grep -q '^irc/setup.sh' "${SETLOG}"
check "setup.sh: and is said" grep -q '^WARNING: the image registry is not complete' "${SET}/out"
set_up IMAGE_REGISTRY=none
check "setup.sh: IMAGE_REGISTRY=none leaves it out" not grep -q '^registry/' "${SETLOG}"
sed -i 's/^detect_share_dir()$/detect_share_dir() { :; }\nunused()/' "${SET}/k3s/registry/lib.sh"
set_up IMAGE_REGISTRY=auto
check "setup.sh: without a share the registry is left out" not grep -q '^registry/' "${SETLOG}"
check "setup.sh: and the reason is said" grep -q '^Skipping the image registry: no single mounted network share' "${SET}/out"

# ---------------------------------------------------------------------------
echo "CI settings (forgejo/publish-setup.sh --image-registry, forgejo/runner/setup.sh --oci)"
# ---------------------------------------------------------------------------
# a copy without the settings of this machine; stand-ins for the cluster and for the API of Forgejo
cp -r "${K3S}/forgejo" "${WORK}/k3s/forgejo-kit" 2>/dev/null
rm -rf "${WORK}/k3s/forgejo"
mv "${WORK}/k3s/forgejo-kit" "${WORK}/k3s/forgejo"
rm -f "${WORK}"/k3s/forgejo/{config.env,secrets.env,repos.conf}
printf 'Team Code pull https://example.invalid/code.git 10m public\n' > "${WORK}/k3s/forgejo/repos.conf"
printf 'FORGEJO_HOST=git.example\nFORGEJO_CI_REPO=Code\nFORGEJO_CI_IMAGE_REPOS="Other/private"\n' > "${WORK}/k3s/forgejo/config.env"
reset; with_registry
FJBIN="${WORK}/fjbin"
mkdir -p "${FJBIN}"
cat > "${FJBIN}/kubectl" <<'S'
#!/bin/bash
case "$*" in
    *port-forward*) echo "Forwarding from 127.0.0.1:4711 -> 1"; exec sleep 30 ;;
    *generate-access-token*) echo admin-token-of-the-test ;;
esac
S
cat > "${FJBIN}/curl" <<'S'
#!/bin/bash
body=""
case "$*" in *"--data-binary @-"*) body="$(cat)" ;; esac
echo "$* ${body}" >> "${FAKE}/api"
case "$*" in *http_code*) case "$*" in *"-X GET"*) printf 200 ;; *) printf 201 ;; esac ;; esac
S
chmod +x "${FJBIN}"/*
check "publish-setup.sh --image-registry" env PATH="${FJBIN}:${PATH}" REGISTRY_KIT_DIR="${RKIT}" KUBECONFIG_PATH=/fake bash "${WORK}/k3s/forgejo/publish-setup.sh" --image-registry
for repo in Team/Code Other/private; do
    check "${repo} gets the address, the user and the password" bash -c "grep -F '/repos/${repo}/actions/' '${FAKE}/api' > '${WORK}/repo.api'; grep -q 'variables/CI_IMAGE_REGISTRY {\"value\":\"registry.registry.svc.cluster.local:30500/images\"}' '${WORK}/repo.api' && grep -q 'variables/CI_IMAGE_REGISTRY_USER {\"value\":\"push\"}' '${WORK}/repo.api' && grep -q 'secrets/CI_IMAGE_REGISTRY_TOKEN {\"data\":\"push-password-of-the-test\"}' '${WORK}/repo.api'"
done
check "and nothing else is changed" not grep -E -- '-X (POST|PUT) .*/(orgs|teams|admin|users)' "${FAKE}/api"
rm "${RKIT}/installed.env"
check "without the registry it is an error" not env PATH="${FJBIN}:${PATH}" REGISTRY_KIT_DIR="${RKIT}" KUBECONFIG_PATH=/fake bash "${WORK}/k3s/forgejo/publish-setup.sh" --image-registry
runner() { env PATH="${FJBIN}:${PATH}" REGISTRY_KIT_DIR="${RKIT}" KUBECONFIG_PATH=/fake FORGEJO_STORAGE_CLASS=x bash "${WORK}/k3s/forgejo/runner/setup.sh" --oci --dry-run 2>/dev/null; }
runner > "${WORK}/runner0.yaml"
with_registry
runner > "${WORK}/runner1.yaml"
check "the image runner knows the registry as plain HTTP when it is installed, beside Forgejo" python3 - "${WORK}/runner0.yaml" "${WORK}/runner1.yaml" <<'P'
import sys, tomllib, yaml
def registries(path):
    return [tomllib.loads(o["data"]["buildkitd.toml"])["registry"] for o in yaml.safe_load_all(open(path)) if o and "buildkitd.toml" in (o.get("data") or {})][0]
one, two = registries(sys.argv[1]), registries(sys.argv[2])
name = "registry.registry.svc.cluster.local:30500"
assert name not in one and two == dict(one, **{name: {"http": True, "insecure": True}}), (one, two)
P

echo
echo "passed: ${PASSED}, failed: ${FAILED}"
[ "${FAILED}" -eq 0 ]
