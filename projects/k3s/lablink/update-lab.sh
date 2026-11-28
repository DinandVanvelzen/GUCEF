#!/bin/bash
# ---------------------------------------------------------------------------
# The operator of the update path of the lab: publish a signed release of a product into the repository of the hub, push it
# to the machines in waves (the hub node first), watch it, stop it, repair a machine. Run on the hub (the k3s server node),
# as root: the commands talk to the running hub (gucefLabLink --fleet-...). See README.md, "Updating the lab".
#
#   update-lab.sh publish --product P --source DIR [--channel stable] [--arch amd64,arm64] [--os linux|windows] [--key FILE] [--version V]
#                         [--sequence N] [--repository DIR]
#   update-lab.sh order   --product P [--sequence N] [--channel stable] [--arch amd64] [--os linux|windows] [--canary A,B] [--wave-size N]
#                         [--pause SECONDS] [--abort N] [--deadline-days N] [--name ID] [--machines A,B] [--dry-run]
#                         [--wait SECONDS]
#   update-lab.sh status  [ORDER]            the orders (all, or one with the state of each node), what each node runs: nodes
#   update-lab.sh nodes
#   update-lab.sh halt|resume|cancel ORDER   halt: no new apply starts; resume goes on; cancel ends the order
#   update-lab.sh verify  --product P [--machines A,B] [--name ID]    the nodes rehash the install of the product
#   update-lab.sh repair  --product P [--machines A,B] [--name ID]    the nodes restore what differs
#   update-lab.sh check-repository --public-key FILE [--repository DIR]   the signatures and the blobs of the repository
#
# The signing key never lives on the hub: --key FILE (the private key file of PatchSetGenerator keygen) or LAB_RELEASE_KEY, on
# the machine that publishes; publish writes into the repository directory, which can be a mount of the hub's directory.
#
# Environment: LAB_RELEASE_KEY, LAB_PATCH_REPOSITORY (default /var/lib/gucef-lablink/releases), LAB_STATE_DIR (the state
# directory of the hub, default /var/lib/gucef-lablink), LAB_ORDER_DIR (where the order documents are kept, default
# <state dir>/orders), GUCEF_LABLINK (the program, default gucefLabLink), PATCHSETGENERATOR (the program).
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GUCEF_ROOT="$(cd "${SCRIPT_DIR}/../../.." && pwd)"
STATE_DIR="${LAB_STATE_DIR:-/var/lib/gucef-lablink}"
REPOSITORY="${LAB_PATCH_REPOSITORY:-${STATE_DIR}/releases}"
ORDER_DIR="${LAB_ORDER_DIR:-${STATE_DIR}/orders}"
LABLINK="${GUCEF_LABLINK:-gucefLabLink}"
FLEET_WAIT="${LAB_FLEET_WAIT:-30}"
OS="linux"

usage() { sed -n '3,/^# Environment/p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//' | head -40; }
fail() { echo "ERROR: $*" >&2; exit 1; }

find_patchsetgenerator() {
    local candidate
    for candidate in "${PATCHSETGENERATOR:-}" "${GUCEF_ROOT}"/common/bin/CBNINJA_PatchSetGenerator*/bin/PatchSetGenerator "$(command -v PatchSetGenerator 2>/dev/null)"; do
        [ -n "${candidate}" ] && [ -x "${candidate}" ] && { echo "${candidate}"; return 0; }
    done
    return 1
}

# OS is linux (default) or windows: a Windows release has a channel of its own, <channel>-windows-<arch>, as the Windows update service follows it
arch_platform() { case "$1" in amd64) echo "${OS}/x86_64" ;; arm64) echo "${OS}/aarch64" ;; *) return 1 ;; esac; }
channel_of() { if [ "${OS}" = "windows" ]; then echo "$1-windows-$2"; else echo "$1-$2"; fi; }
arch_node() { case "$1" in amd64) echo "x86_64" ;; arm64) echo "arm64" ;; *) return 1 ;; esac; }

# json_list "a,b,c" -> [ "a", "b", "c" ]
json_list() {
    local item out="" first=true
    local IFS=','
    set -f      # a pattern such as * is a name pattern, not files
    for item in $1; do
        item="${item//\\/\\\\}"; item="${item//\"/\\\"}"
        $first || out="${out}, "
        out="${out}\"${item}\""
        first=false
    done
    set +f
    echo "[ ${out} ]"
}

# the sequence and the manifest digest the pointer of a channel names
pointer_info() {
    local product="$1" channel="$2" file="${REPOSITORY}/$1/channels/$2.json" name
    [ -f "${file}" ] || fail "the repository ${REPOSITORY} has no release of ${product} in the channel ${channel}"
    name="$(grep -o '"manifestName": *"[^"]*"' "${file}" | sed 's/.*: *"\(.*\)"/\1/')"
    POINTER_SEQUENCE="${name%%-*}"
    POINTER_DIGEST="${name#*-}"; POINTER_DIGEST="${POINTER_DIGEST%.json}"
    [[ "${POINTER_SEQUENCE}" =~ ^[0-9]+$ ]] && [[ "${POINTER_DIGEST}" =~ ^[0-9a-f]{64}$ ]] || fail "the pointer ${file} does not name a manifest"
}

run_fleet() {
    GUCEF_CONSOLE_LOGGER=none "${LABLINK}" --state-dir "${STATE_DIR}" --fleet-wait "${FLEET_WAIT}" "$@"
}

cmd_publish() {
    local product="" source="" channel="stable" arch="amd64,arm64" key="${LAB_RELEASE_KEY:-}" version="" sequence="" extra=() generator a output
    while [ $# -gt 0 ]; do
        case "$1" in
            --product) product="$2"; shift ;;
            --source) source="$2"; shift ;;
            --channel) channel="$2"; shift ;;
            --arch) arch="$2"; shift ;;
            --os) OS="$2"; shift ;;
            --key) key="$2"; shift ;;
            --version) version="$2"; shift ;;
            --sequence) sequence="$2"; shift ;;
            --repository) REPOSITORY="$2"; shift ;;
            --patchsetgenerator) PATCHSETGENERATOR="$2"; shift ;;
            *) fail "publish: unknown option $1" ;;
        esac
        shift
    done
    [ -n "${product}" ] && [ -d "${source}" ] || fail "publish: --product and --source DIR (the files of the release) are needed"
    [ -n "${key}" ] && [ -f "${key}" ] || fail "publish: the private key file of the releases: --key FILE or LAB_RELEASE_KEY (PatchSetGenerator keygen makes it; keep it off the hub)"
    generator="$(find_patchsetgenerator)" || fail "publish: PatchSetGenerator is not built: see make-media.sh --help, or set PATCHSETGENERATOR"
    mkdir -p "${REPOSITORY}" || fail "publish: cannot write ${REPOSITORY}"
    [ -n "${version}" ] && extra+=(--version "${version}")
    [ -n "${sequence}" ] && extra+=(--sequence "${sequence}")
    for a in ${arch//,/ }; do
        local platform
        platform="$(arch_platform "${a}")" || fail "publish: the architecture ${a} is amd64 or arm64"
        echo "Publishing ${product} (${OS} ${a}) as $(channel_of "${channel}" "${a}") into ${REPOSITORY}"
        output="$(GUCEF_CONSOLE_LOGGER=none "${generator}" publish --source "${source}" --repository "${REPOSITORY}" --product "${product}" \
            --channel "$(channel_of "${channel}" "${a}")" --private-key "${key}" --platform "${platform}" "${extra[@]}" 2>&1)" || { echo "${output}" >&2; fail "publish: PatchSetGenerator refused the release"; }
        sed 's/^/  /' <<< "${output}"
        pointer_info "${product}" "$(channel_of "${channel}" "${a}")"
        echo "  ${product} $(channel_of "${channel}" "${a}"): sequence ${POINTER_SEQUENCE}, manifest ${POINTER_DIGEST}"
    done
}

# a document of an order kind that carries no release: verify and repair
write_order() {
    # kind product channel sequence digest canary wavesize pause abort deadlinedays id machines arch
    local kind="$1" product="$2" channel="$3" sequence="$4" digest="$5" canary="$6" wave="$7" pause="$8" abort="$9" days="${10}" id="${11}" machines="${12}" archn="${13}"
    local file="${ORDER_DIR}/${id}.json" strategy targets
    mkdir -p "${ORDER_DIR}" || fail "cannot write ${ORDER_DIR}"
    targets="\"namePatterns\": $(json_list "${machines:-*}"), \"os\": [ \"${OS}\" ]"
    [ -n "${archn}" ] && targets="${targets}, \"arch\": [ \"${archn}\" ]"
    if [ -n "${canary}" ]; then
        strategy="{ \"type\": \"waves\", \"canary\": $(json_list "${canary}"), \"waveSizeCount\": ${wave}, \"pauseBetweenWavesMs\": $(( pause * 1000 )) }"
    else
        strategy="{ \"type\": \"waves\", \"canary\": [], \"waveSizeCount\": ${wave}, \"pauseBetweenWavesMs\": $(( pause * 1000 )) }"
    fi
    cat > "${file}" <<ORDER
{ "orderId": "${id}", "kind": "${kind}", "product": "${product}", "channel": "${channel}", "sequence": ${sequence}$( [ -n "${digest}" ] && printf ', "manifestSha256": "%s"' "${digest}" ),
  "targets": { ${targets} },
  "mode": "prepareAndApply",
  "strategy": ${strategy},
  "abort": { "failureCount": ${abort} }, "deadlineMinutes": $(( days * 1440 )) }
ORDER
    ORDER_FILE="${file}"
}

# wait_order ID SECONDS: until the order is closed; the lines of the status are shown as they change
wait_order() {
    local id="$1" limit="$2" end last="" now text
    end=$(( $(date +%s) + limit ))
    while :; do
        text="$(run_fleet --fleet-status="${id}" 2>&1)"
        [ "${text}" != "${last}" ] && { echo "${text}"; last="${text}"; }
        if grep -qiE "completed|failed|cancelled|halted for good|expired" <<< "$(head -1 <<< "${text}")"; then
            grep -qiE "completed" <<< "$(head -1 <<< "${text}")" && return 0
            return 1
        fi
        now="$(date +%s)"
        [ "${now}" -ge "${end}" ] && { echo "The order is not closed after ${limit} seconds: it goes on, watch it with: $0 status ${id}"; return 2; }
        sleep 3
    done
}

cmd_order() {
    local kind="update" product="" channel="stable" arch="amd64" sequence="" canary="" wave="2" pause="60" abort="1" days="14" id="" machines="" dry=false wait=""
    local default_canary
    default_canary="$(uname -n | tr '[:upper:]' '[:lower:]')"
    canary="${default_canary}"
    while [ $# -gt 0 ]; do
        case "$1" in
            --product) product="$2"; shift ;;
            --channel) channel="$2"; shift ;;
            --arch) arch="$2"; shift ;;
            --os) OS="$2"; shift ;;
            --sequence) sequence="$2"; shift ;;
            --canary) canary="$2"; shift ;;
            --wave-size) wave="$2"; shift ;;
            --pause) pause="$2"; shift ;;
            --abort) abort="$2"; shift ;;
            --deadline-days) days="$2"; shift ;;
            --name) id="$2"; shift ;;
            --machines) machines="$2"; shift ;;
            --dry-run) dry=true ;;
            --wait) wait="$2"; shift ;;
            --repository) REPOSITORY="$2"; shift ;;
            *) fail "order: unknown option $1" ;;
        esac
        shift
    done
    [ -n "${product}" ] || fail "order: --product is needed"
    channel="$(channel_of "${channel}" "${arch}")"
    pointer_info "${product}" "${channel}"
    [ -n "${sequence}" ] && [ "${sequence}" != "${POINTER_SEQUENCE}" ] && fail "order: the channel ${channel} is at sequence ${POINTER_SEQUENCE}, not ${sequence}: a push names the release the channel holds"
    sequence="${POINTER_SEQUENCE}"
    id="${id:-${product}-${channel}-${sequence}-$(date -u +%Y%m%d%H%M%S)}"
    write_order update "${product}" "${channel}" "${sequence}" "${POINTER_DIGEST}" "${canary}" "${wave}" "${pause}" "${abort}" "${days}" "${id}" "${machines}" "$(arch_node "${arch}")"
    echo "The order ${id}: ${product} ${channel} sequence ${sequence}, first ${canary:-nobody}, then ${wave} at a time with ${pause} seconds between waves; it stops at ${abort} failed nodes (${ORDER_FILE})"
    if [ "${dry}" = "true" ]; then
        run_fleet --fleet-order "${ORDER_FILE}" --dry-run
        return $?
    fi
    run_fleet --fleet-order "${ORDER_FILE}" || return $?
    [ -n "${wait}" ] && wait_order "${id}" "${wait}"
}

cmd_kind() {
    local kind="$1" product="" machines="" id="" arch="amd64" channel="stable" wait=""
    shift
    while [ $# -gt 0 ]; do
        case "$1" in
            --product) product="$2"; shift ;;
            --machines) machines="$2"; shift ;;
            --name) id="$2"; shift ;;
            --arch) arch="$2"; shift ;;
            --os) OS="$2"; shift ;;
            --channel) channel="$2"; shift ;;
            --wait) wait="$2"; shift ;;
            *) fail "${kind}: unknown option $1" ;;
        esac
        shift
    done
    [ -n "${product}" ] || fail "${kind}: --product is needed"
    id="${id:-${kind}-${product}-$(date -u +%Y%m%d%H%M%S)}"
    # a verify or a repair names no release: the nodes check what they have installed
    write_order "${kind}" "${product}" "$(channel_of "${channel}" "${arch}")" 0 "" "" 2 0 1 7 "${id}" "${machines}" "$(arch_node "${arch}")"
    echo "The order ${id}: ${kind} ${product} on ${machines:-every machine} (${ORDER_FILE})"
    run_fleet --fleet-order "${ORDER_FILE}" || return $?
    [ -n "${wait}" ] && wait_order "${id}" "${wait}"
}

COMMAND="$1"
[ $# -gt 0 ] && shift
case "${COMMAND}" in
    publish) cmd_publish "$@" ;;
    order) cmd_order "$@" ;;
    verify|repair) cmd_kind "${COMMAND}" "$@" ;;
    status) if [ -n "$1" ]; then run_fleet --fleet-status="$1"; else run_fleet --fleet-status; fi ;;
    nodes) run_fleet --fleet-nodes ;;
    halt) [ -n "$1" ] || fail "halt: the order id"; run_fleet --fleet-halt "$1" ;;
    resume) [ -n "$1" ] || fail "resume: the order id"; run_fleet --fleet-resume "$1" ;;
    cancel) [ -n "$1" ] || fail "cancel: the order id"; run_fleet --fleet-cancel "$1" ;;
    wait) [ -n "$1" ] || fail "wait: the order id"; wait_order "$1" "${2:-600}" ;;
    check-repository)
        pub=""
        while [ $# -gt 0 ]; do case "$1" in --repository) REPOSITORY="$2"; shift ;; --public-key) pub="$2"; shift ;; *) fail "check-repository: unknown option $1" ;; esac; shift; done
        generator="$(find_patchsetgenerator)" || fail "PatchSetGenerator is not built"
        [ -f "${pub}" ] || fail "check-repository: --public-key FILE (the .pub file of the release key, or /etc/gup-patching/release-keys.txt of a node)"
        GUCEF_CONSOLE_LOGGER=none "${generator}" verify-repo --repository "${REPOSITORY}" --public-key "${pub}" --deep ;;
    ""|-h|--help|help) usage ;;
    *) echo "Unknown command ${COMMAND}"; usage; exit 1 ;;
esac
