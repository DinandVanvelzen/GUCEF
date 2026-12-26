#!/bin/bash
# ---------------------------------------------------------------------------
# Moves the workloads of the cluster to the image registry: those whose image was imported into k3s (imagePullPolicy Never),
# and those that take it from the Forgejo of this kit. It changes the image and the pull policy of their containers and
# nothing else, so the settings of a service, and different versions in one pod, stay as they are.
#
#   - a workload takes 'latest' and follows it: a new 'latest' is rolled out by the keeper
#   - with REGISTRY_PIN_DATA=true a workload with data (a volume claim or a folder of the node) keeps exactly the version
#     it has: that image is pushed under its own tag and the workload is pinned to it. Its data meets no other version
#   - before a workload with data gets another version, the backup job of its namespace runs (REGISTRY_BACKUP_JOB_*). When the
#     backup fails, the workload is not changed
#   - a pinned workload whose image is gone is left as it is, with the command that brings it up (REGISTRY_MOVE_HINT_*)
#
# It says what it will change first. What is on the registry is skipped. A workload that ran before and does not start with
# another version, or cannot pull its image, gets its old image back. One failure does not stop the others. install.sh runs it.
#
# Usage: ./move.sh [--dry-run] [<namespace>/<name>...]
#        ./move.sh --latest [--dry-run] <namespace>/<name>...
#   <namespace>/<name>  only these workloads
#   --latest            let these follow 'latest', also when they have data or are pinned: back up their data first
#   --dry-run           only say what it would change; works before the registry is installed
# Settings: REGISTRY_MOVE_HINT_<namespace>, REGISTRY_BACKUP_JOB_<namespace>, REGISTRY_BACKUP_SECONDS, REGISTRY_MOVE_SECONDS of
# config.env (config.env.example).
# ---------------------------------------------------------------------------
[ "$(id -u)" -ne 0 ] || { echo "ERROR: Run this as your own user, not as root or through sudo." >&2; exit 1; }
source "$(dirname "${BASH_SOURCE[0]}")/lib.sh"

usage() { sed -n '/^# Usage/,/^# Settings/p' "${BASH_SOURCE[0]}" | sed '$d; s/^# \{0,1\}//'; }
DRY_RUN=false
LATEST=false
WANTED=()
while [ $# -gt 0 ]; do
    case "$1" in
        --dry-run) DRY_RUN=true ;;
        --latest) LATEST=true ;;
        -h|--help) usage; exit 0 ;;
        -*) usage >&2; exit 2 ;;
        */*) WANTED+=( "$1" ) ;;
        *) usage >&2; exit 2 ;;
    esac
    shift
done
! ${LATEST} || [ ${#WANTED[@]} -gt 0 ] || { usage >&2; exit 2; }
command -v python3 >/dev/null 2>&1 || fail "python3 is not installed."
SECONDS_TO_START="$(setting REGISTRY_MOVE_SECONDS 600)"
[[ "${SECONDS_TO_START}" =~ ^[1-9][0-9]{0,5}$ ]] || fail "REGISTRY_MOVE_SECONDS '${SECONDS_TO_START}' is not a number above 0."
BACKUP_SECONDS="$(setting REGISTRY_BACKUP_SECONDS 900)"
[[ "${BACKUP_SECONDS}" =~ ^[1-9][0-9]{0,5}$ ]] || fail "REGISTRY_BACKUP_SECONDS '${BACKUP_SECONDS}' is not a number above 0."
if registry_installed; then
    registry_connect
elif ${DRY_RUN}; then
    load_settings
    REGISTRY_BASE="${REGISTRY_HOST}:${REGISTRY_PORT}/${REGISTRY_PREFIX}"
else
    fail "The image registry is not installed." "Run ${REGISTRY_DIR}/install.sh first."
fi
FORGEJO="$(registry_value "${K3S_DIR}/forgejo/config.env" FORGEJO_HOST)"
[ -z "${FORGEJO}" ] || FORGEJO+=":$(p="$(registry_value "${K3S_DIR}/forgejo/config.env" FORGEJO_HTTP_PORT)"; echo "${p:-32001}")/"

WORK="$(mktemp -d)" || exit 1
trap 'rm -rf "${WORK}"' EXIT

# ---------------------------------------------------------------------------
# The containers to move, one per line: kind namespace name data runs field container policy image id-of-the-running-image.
# With --latest also the ones that are pinned to an image of the registry.
# ---------------------------------------------------------------------------
"${KC[@]}" get deployments,statefulsets,daemonsets,cronjobs,pods -A -o json > "${WORK}/cluster.json" || fail "The cluster does not say what runs in it."
python3 - "${WORK}/cluster.json" "${NAMESPACE}" "${REGISTRY_BASE}/" "${FORGEJO}" "${LATEST}" "${WANTED[@]}" > "${WORK}/containers" <<'P' || fail "The workloads could not be read."
import json, sys

path, own_namespace, registry, forgejo, latest = sys.argv[1:6]
wanted = set(sys.argv[6:])
with open(path, encoding="utf-8") as f:
    items = json.load(f)["items"]

running, found = {}, set()
for item in items:
    if item["kind"] == "Pod":
        status = item.get("status") or {}
        for state in (status.get("initContainerStatuses") or []) + (status.get("containerStatuses") or []):
            # of an imported image the id is that of its configuration, as in docker
            if state.get("imageID", "").startswith("sha256:"):
                name = state["image"].replace("docker.io/library/", "").replace("docker.io/", "")
                running.setdefault((item["metadata"]["namespace"], name), set()).add(state["imageID"])

for item in items:
    kind, meta, spec, status = item["kind"], item["metadata"], item["spec"], item.get("status") or {}
    where = meta["namespace"] + "/" + meta["name"]
    if kind == "Pod" or meta["namespace"] == own_namespace or (wanted and where not in wanted):
        continue
    found.add(where)
    template = spec["jobTemplate"]["spec"]["template"] if kind == "CronJob" else spec["template"]
    pod = template["spec"]
    data = bool(spec.get("volumeClaimTemplates")) or any("persistentVolumeClaim" in v or "hostPath" in v or "ephemeral" in v for v in pod.get("volumes") or [])
    if kind == "DaemonSet":
        want, ready = status.get("desiredNumberScheduled", 0), status.get("numberReady", 0)
    else:
        want, ready = spec.get("replicas", 1), status.get("readyReplicas", 0)
    runs = "cron" if kind == "CronJob" else "stopped" if not want else "yes" if ready >= want else "no"
    for field in ("initContainers", "containers"):
        for container in pod.get(field) or []:
            image, policy = container["image"], container.get("imagePullPolicy", "IfNotPresent")
            if image.startswith(registry):
                if latest != "true" or image[len(registry):].partition("@")[0].endswith(":latest"):
                    continue
            elif policy != "Never" and not (forgejo and image.startswith(forgejo)):
                continue
            name = image.replace("docker.io/library/", "").replace("docker.io/", "")
            ids = ",".join(sorted(running.get((meta["namespace"], name), ()))) or "-"
            print("\t".join((kind.lower(), meta["namespace"], meta["name"], "data" if data else "free", runs, field, container["name"], policy, image, ids)))
for where in sorted(wanted - found):
    print("ERROR: the cluster has no workload " + where, file=sys.stderr)
sys.exit(1 if wanted - found else 0)
P
[ -s "${WORK}/containers" ] || { echo "Every workload is on the image registry."; exit 0; }

# ---------------------------------------------------------------------------
# Where the image of a container comes from. Sets SOURCE (what is to be done), SHOWN (the reference in the plan) and WHY:
#   ref <reference>          the registry has it
#   latest <docker image>    to be pushed as 'latest'
#   keep <docker image>      to be pushed under its own tag; the container is pinned to it
#   none                     there is no such image
#   find_source <image> <data|free> <ids>
# ---------------------------------------------------------------------------
declare -A LATEST_OF=()
find_source()
{
    local image="$1" name repository local_name id copy tag digest=""
    name="$(registry_name_of "${image}")"
    repository="$(registry_repository "${name}")"
    local_name="$(image_full_name "${image}")"
    local_name="${local_name#docker.io/library/}"
    local_name="${local_name#docker.io/}"
    tag="${local_name%%@*}"
    [[ "${tag##*/}" == *:* ]] && tag="${tag##*:}" || tag=""
    if [ "$2" = "free" ]; then
        [ -n "${LATEST_OF[${name}]+set}" ] || LATEST_OF[${name}]="$(registry_latest "${name}" >/dev/null 2>&1 && echo "${IMAGE_REF}")"
        SHOWN="${REGISTRY_BASE}/${repository}:latest" WHY="another version than now; follows latest"
        if [ -n "${LATEST_OF[${name}]}" ]; then
            SOURCE="ref ${LATEST_OF[${name}]}"
            digest="${local_name##*@}"
            [ "${digest}" != "${local_name}" ] || { [ -n "${tag}" ] && digest="$(registry_digest "${name}" "${tag}")"; }
            [ "${LATEST_OF[${name}]#*@}" != "${digest}" ] || WHY="the version it has; follows latest"
            return 0
        fi
        if copy="$(docker_copy_of "${name}")"; then
            SOURCE="latest ${copy}"
            [ "${copy}" != "${local_name}" ] || WHY="the version it has; follows latest"
            return 0
        fi
        WHY="neither the registry nor docker has an image ${name}"
        SOURCE="none"
        return 1
    fi
    tag="${tag:-latest}"
    SHOWN="${REGISTRY_BASE}/${repository}:${tag}" WHY="the version it has; pinned to it"
    id="$(docker image inspect --format '{{.Id}}' "${local_name}" 2>/dev/null)"
    if [ -n "${id}" ] && { [ "$3" = "-" ] || [[ ",$3," == *",${id},"* ]]; }; then
        [ "${tag}" != "latest" ] || SHOWN="${REGISTRY_BASE}/${repository}:id-$(sed 's/^sha256://' <<< "${id}" | cut -c1-12)"
        SOURCE="keep ${local_name}"
        return 0
    fi
    WHY="docker does not have ${local_name}"
    [ -z "${id}" ] || WHY="the ${local_name} of docker is not the image that runs"
    SOURCE="none"
    return 1
}

# ---------------------------------------------------------------------------
# The plan
# ---------------------------------------------------------------------------
cut -f1-5 "${WORK}/containers" | sort -u > "${WORK}/workloads"
READY=() LEFT=() LEFT_NAMESPACES=" "
echo "Workloads to move to the image registry:"
while IFS=$'\t' read -r kind namespace name data runs; do
    has_data="${data}"
    # a workload with data follows latest as well, unless it is to be pinned
    if ${LATEST} || [ "$(setting REGISTRY_PIN_DATA false)" != "true" ]; then data="free"; fi
    plan="${WORK}/plan.${kind}.${namespace}.${name}"
    reasons=""
    while IFS=$'\t' read -r _ _ _ _ _ field container policy image ids; do
        find_source "${image}" "${data}" "${ids}" || reasons+="${reasons:+; }${WHY}"
        printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "${field}" "${container}" "${policy}" "${image}" "${SOURCE}" "${SHOWN}" "${WHY}" >> "${plan}"
    done < <(awk -F'\t' -v k="${kind}" -v s="${namespace}" -v n="${name}" '$1 == k && $2 == s && $3 == n' "${WORK}/containers")
    if [ -n "${reasons}" ]; then
        echo "  ${kind} ${namespace}/${name}: LEFT AS IT IS, ${reasons}"
        LEFT+=( "${kind} ${namespace}/${name}" )
        [[ "${LEFT_NAMESPACES}" == *" ${namespace} "* ]] || LEFT_NAMESPACES+="${namespace} "
        cut -f4 "${plan}" >> "${WORK}/left.${namespace}"
        continue
    fi
    case "${runs}" in
        cron) effect="from its next run" ;;
        stopped) effect="it is stopped and stays so" ;;
        no) effect="it does not run now; it starts" ;;
        *) effect="it restarts" ;;
    esac
    backup="-"
    if [ "${has_data}" = "data" ] && [ "${runs}" != "cron" ] && grep -q "another version" "${plan}"; then
        backup="$(setting "REGISTRY_BACKUP_JOB_${namespace}" "-")"
        [ "${backup}" = "-" ] || effect+=", after a backup by the CronJob ${backup}"
    fi
    echo "  ${kind} ${namespace}/${name}: ${effect}"
    while IFS=$'\t' read -r field container policy image source shown why; do
        echo "      ${container}: ${image} -> ${shown} (${why})"
    done < "${plan}"
    READY+=( "${kind} ${namespace} ${name} ${runs} ${backup}" )
done < "${WORK}/workloads"

# What to do about a workload that is left: the command of the owner. {image} in it is the newest version docker has of the
# image, which is pushed for it under its own tag; nothing uses it before the command runs.
hints()
{
    local namespace hint image copy ref
    for namespace in ${LEFT_NAMESPACES}; do
        hint="$(registry_value "${REGISTRY_DIR}/config.env" "REGISTRY_MOVE_HINT_${namespace}")"
        if [ -z "${hint}" ]; then
            echo "  ${namespace}: build its image and run its deploy script (REGISTRY_MOVE_HINT_${namespace} in config.env can name the command)"
            continue
        fi
        if [[ "${hint}" == *"{image}"* ]]; then
            image="$(registry_name_of "$(head -n 1 "${WORK}/left.${namespace}")")"
            if ! copy="$(docker_copy_of "${image}")"; then
                echo "  ${namespace}: docker has no version of ${image}: build one, then run this again"
                continue
            fi
            ref="${REGISTRY_BASE}/$(registry_repository "${image}"):${copy##*:}"
            if ! ${DRY_RUN}; then
                ref="$( registry_push "${copy}" "${image}" keep >&2 && echo "${IMAGE_REF%@*}" )" || { FAILED+=( "the image for ${namespace}" ); continue; }
            fi
            hint="${hint//"{image}"/"${ref}"}"
        fi
        echo "  ${namespace}: ${hint}"
    done
}
FAILED=() MOVED=()
if ${DRY_RUN}; then
    [ ${#LEFT[@]} -eq 0 ] || { echo "Left as it is; the command for it:"; hints; }
    echo "Dry run: nothing was changed."
    exit 0
fi

# ---------------------------------------------------------------------------
# The moves
# ---------------------------------------------------------------------------
# The patch that gives the containers these images. Lines of standard input: field, container, image, policy
#   make_patch <kind>
make_patch()
{
    python3 -c '
import json, sys
pod = {}
for line in sys.stdin:
    field, name, image, policy = line.rstrip("\n").split("\t")
    pod.setdefault(field, []).append({"name": name, "image": image, "imagePullPolicy": policy})
patch = {"spec": {"template": {"spec": pod}}}
print(json.dumps({"spec": {"jobTemplate": patch}} if sys.argv[1] == "cronjob" else patch))' "$1"
}
patch_workload() { "${KC[@]}" -n "$2" patch "$1" "$3" --type strategic -p "$4" >/dev/null; }

# True when the workload starts and keeps running: a program that ends at once counts as started for a moment when the
# container has no readiness probe. REGISTRY_MOVE_PAUSE is for the tests
#   starts <kind> <namespace> <name>
starts()
{
    local ready
    "${KC[@]}" -n "$2" rollout status "$1/$3" --timeout="${SECONDS_TO_START}s" </dev/null || return 1
    for _ in 1 2 3 4; do
        sleep "${REGISTRY_MOVE_PAUSE:-5}"
        ready="$("${KC[@]}" -n "$2" get "$1" "$3" -o jsonpath='{.spec.replicas}{.status.desiredNumberScheduled}/{.status.readyReplicas}{.status.numberReady}')" || return 1
        [ "${ready%/*}" = "${ready#*/}" ] || { echo "It started and does not keep running" >&2; return 1; }
    done
}

# True when a pod of the workload cannot get its image
#   pull_fails <namespace> <name>
pull_fails()
{
    "${KC[@]}" -n "$1" get pods -o jsonpath='{range .items[*]}{.metadata.name}{" "}{..waiting.reason}{"\n"}{end}' | grep "^$2-" | grep -q -E 'ErrImagePull|ImagePullBackOff'
}

# Runs the CronJob of the backups once and waits for its end, with the image the workload is about to get: the version it has
# may be gone. The job is removed when it succeeded.
#   back_up <namespace> <cronjob> <image>
back_up()
{
    local job="$2-move-$(date +%s)" manifest state="" started=${SECONDS}
    echo "Backup: job $1/${job}"
    manifest="$("${KC[@]}" -n "$1" create job "${job}" --from="cronjob/$2" --dry-run=client -o json)" || return 1
    python3 -c '
import json, sys
job = json.load(sys.stdin)
for container in job["spec"]["template"]["spec"]["containers"]:
    container.update(image=sys.argv[1], imagePullPolicy="IfNotPresent")
print(json.dumps(job))' "$3" <<< "${manifest}" | "${KC[@]}" -n "$1" create -f - >/dev/null || return 1
    while [ $((SECONDS - started)) -lt "${BACKUP_SECONDS}" ]; do
        state="$("${KC[@]}" -n "$1" get job "${job}" -o jsonpath='{range .status.conditions[?(@.status=="True")]}{.type}{" "}{end}')"
        [[ " ${state}" != *" Complete "* ]] || { "${KC[@]}" -n "$1" delete job "${job}" >/dev/null; echo "Backup: done"; return 0; }
        [[ " ${state}" != *" Failed "* ]] || break
        sleep "${REGISTRY_MOVE_PAUSE:-5}"
    done
    "${KC[@]}" -n "$1" logs "job/${job}" --tail 8 >&2
    echo "The backup did not succeed: kubectl -n $1 describe job ${job}" >&2
    return 1
}

declare -A PUSHED=()
for workload in "${READY[@]}"; do
    read -r kind namespace name runs backup <<< "${workload}"
    where="${kind} ${namespace}/${name}"
    plan="${WORK}/plan.${kind}.${namespace}.${name}"
    echo
    echo "${where}"
    : > "${WORK}/new"
    good=true
    while IFS=$'\t' read -r field container policy image source shown why; do
        action="${source%% *}" from="${source#* }"
        if [ "${action}" != "ref" ]; then
            if [ -z "${PUSHED[${source}]:-}" ]; then
                # in a subshell: fail ends only it
                mode="" && [ "${action}" != "keep" ] || mode="keep"
                PUSHED[${source}]="$( registry_push "${from}" "" "${mode}" >&2 && echo "${IMAGE_REF}" )" || { good=false; break; }
            fi
            from="${PUSHED[${source}]}"
        fi
        printf '%s\t%s\t%s\t%s\n' "${field}" "${container}" "${from}" "IfNotPresent" >> "${WORK}/new"
    done < "${plan}"
    if ! ${good}; then
        FAILED+=( "${where} (its image was not pushed; nothing was changed)" )
        continue
    fi
    if [ "${backup}" != "-" ] && ! back_up "${namespace}" "${backup}" "$(awk -F'\t' '$1 == "containers" { print $3; exit }' "${WORK}/new")" </dev/null; then
        FAILED+=( "${where} (its data was not backed up; nothing was changed)" )
        continue
    fi
    if ! patch_workload "${kind}" "${namespace}" "${name}" "$(make_patch "${kind}" < "${WORK}/new")"; then
        FAILED+=( "${where} (the cluster refused the change)" )
        continue
    fi
    if [ "${runs}" = "cron" ] || [ "${runs}" = "stopped" ]; then
        MOVED+=( "${where}" )
        continue
    fi
    if starts "${kind}" "${namespace}" "${name}"; then
        MOVED+=( "${where}" )
    elif [ "${runs}" = "yes" ] && ! grep -q "another version" "${plan}" && ! pull_fails "${namespace}" "${name}"; then
        # going back would change nothing but the name, and the kubelet refuses an imported image under its old name
        # (ErrImageNeverPull) once it pulled the same image from a registry
        FAILED+=( "${where} (does not start again, with the image it had: the cause is not the image. kubectl -n ${namespace} describe ${kind} ${name})" )
    elif [ "${runs}" = "yes" ]; then
        echo "It does not start: it gets the image it had" >&2
        if patch_workload "${kind}" "${namespace}" "${name}" "$(awk -F'\t' -v OFS='\t' '{ print $1, $2, $4, $3 }' "${plan}" | make_patch "${kind}")" \
            && starts "${kind}" "${namespace}" "${name}"; then
            FAILED+=( "${where} (does not start with it; runs on its old image again)" )
        else
            FAILED+=( "${where} (does not start, also not with its old image)" )
        fi
    else
        FAILED+=( "${where} (does not start; it did not run before either. kubectl -n ${namespace} describe ${kind} ${name})" )
    fi
done

echo
[ ${#MOVED[@]} -eq 0 ] || { echo "Moved to the image registry:"; printf '  %s\n' "${MOVED[@]}"; }
[ ${#LEFT[@]} -eq 0 ] || { echo "Left as they were:"; printf '  %s\n' "${LEFT[@]}"; echo "The command for them:"; hints; }
[ ${#FAILED[@]} -eq 0 ] || { echo "Not moved:" >&2; printf '  %s\n' "${FAILED[@]}" >&2; exit 1; }
exit 0
