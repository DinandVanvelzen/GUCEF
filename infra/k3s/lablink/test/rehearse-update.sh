#!/bin/bash
# ---------------------------------------------------------------------------
# Rehearsal of the whole update path of the lab with the real programs, on this machine, by hand (a few minutes):
#
#   a throwaway hub (gucefLabLink, role cluster, own state directory, the release repository) and three simulated PCs, each
#   laid out like a machine installed from the packages (/opt/<name>/<12 hex digits> with a current link, the settings the
#   package makes (patching/settings.sh), the real GUPPatchingService and the real gucefLabLink of the machine role) with a
#   fake systemctl that runs and stops the services for real and writes every stop and start down:
#
#     1. the PCs ask for access, are approved with the one command the lab always needed, and their update services are
#        paired with the hub by themselves: no code is entered anywhere (the hub's own update service too)
#     2. release 1 of the lab link is the installed one; release 2 (with a new file) is published, signed, and pushed with
#        the canary wave (the hub node, which restarts its own hub in the middle of the order) and the waves of the PCs
#     3. release 3 is published while one PC is off and another one cannot be healthy: it rolls back, the order reports it,
#        and the PC that was off converges to release 3 when it comes back
#     4. a PC that is revoked on the hub loses its device
#     5. the release key is rotated (a second key, a statement signed by the first) and then revoked: the machines, which only
#        had the first public key installed, take the releases of the second and refuse those of the revoked one
#
# Everything runs in a network namespace of its own (unshare -Urn: nothing of it is reachable from the LAN, and the LAN
# is not seen by it), as an unprivileged user; --no-isolation runs it on the real network instead.
#
# Usage: rehearse-update.sh [--build-dir DIR] [--patchsetgenerator PATH] [--work DIR] [--keep] [--no-isolation]
#   --build-dir DIR  a build with bin/gucefLabLink, bin/GUPPatchingService and lib/ (the plugins):
#                    default common/bin/CBNINJA_gucefLabLink_TestApp_lr of this checkout, else any CBNINJA_gucefLabLink_TestApp*
#   --patchsetgenerator PATH  default the build in common/bin/CBNINJA_PatchSetGenerator*
#   --work DIR       the directory everything is made in; default a new one in the temporary directory, removed at the end
#   --keep           keep it (the logs of every process are in it)
# Exit code 0: every check passed.
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
LABLINK_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
K3S_DIR="$(cd "${LABLINK_DIR}/.." && pwd)"
GUCEF_ROOT="$(cd "${K3S_DIR}/../.." && pwd)"

BUILD_DIR=""
PATCHSETGENERATOR="${PATCHSETGENERATOR:-}"
WORK=""
KEEP=false
ISOLATE=true
while [ $# -gt 0 ]; do
    case "$1" in
        --build-dir) BUILD_DIR="$2"; shift ;;
        --patchsetgenerator) PATCHSETGENERATOR="$2"; shift ;;
        --work) WORK="$2"; shift ;;
        --keep) KEEP=true ;;
        --no-isolation) ISOLATE=false ;;
        *) echo "Unknown option: $1"; exit 1 ;;
    esac
    shift
done

if [ -z "${BUILD_DIR}" ]; then
    for candidate in "${GUCEF_ROOT}"/common/bin/CBNINJA_gucefLabLink_TestApp_lr "${GUCEF_ROOT}"/common/bin/CBNINJA_gucefLabLink_TestApp*; do
        [ -x "${candidate}/bin/gucefLabLink" ] && [ -x "${candidate}/bin/GUPPatchingService" ] && { BUILD_DIR="${candidate}"; break; }
    done
fi
if [ -z "${PATCHSETGENERATOR}" ]; then
    for candidate in "${GUCEF_ROOT}"/common/bin/CBNINJA_PatchSetGenerator*/bin/PatchSetGenerator; do
        [ -x "${candidate}" ] && { PATCHSETGENERATOR="${candidate}"; break; }
    done
fi
[ -x "${BUILD_DIR}/bin/gucefLabLink" ] && [ -x "${BUILD_DIR}/bin/GUPPatchingService" ] || { echo "ERROR: --build-dir with bin/gucefLabLink and bin/GUPPatchingService (built with the test application of gucefLabLink)"; exit 1; }
[ -x "${PATCHSETGENERATOR}" ] || { echo "ERROR: PatchSetGenerator is not built (--patchsetgenerator PATH)"; exit 1; }

if [ "${ISOLATE}" = "true" ] && [ -z "${REHEARSAL_IN_NAMESPACE:-}" ]; then
    command -v unshare > /dev/null 2>&1 || { echo "ERROR: unshare is needed (or --no-isolation)"; exit 1; }
    exec unshare -Urn env REHEARSAL_IN_NAMESPACE=1 bash "${BASH_SOURCE[0]}" --build-dir "${BUILD_DIR}" --patchsetgenerator "${PATCHSETGENERATOR}" \
        ${WORK:+--work "${WORK}"} $( [ "${KEEP}" = "true" ] && echo --keep )
fi

# ---------------------------------------------------------------------------
# The world
# ---------------------------------------------------------------------------
if [ -z "${WORK}" ]; then
    WORK="$(mktemp -d "${TMPDIR:-/tmp}/lab-rehearsal.XXXXXX")"
else
    mkdir -p "${WORK}"
fi
WORK="$(cd "${WORK}" && pwd)"
LABLINK_BIN="${BUILD_DIR}/bin/gucefLabLink"
GUP_BIN="${BUILD_DIR}/bin/GUPPatchingService"
HUB="${WORK}/hub"
NODES=(hub pc1 pc2 pc3)
SYSTEMCTL_LOG="${WORK}/systemctl.log"
FAILURES=0
STARTED=$(date +%s)

cleanup() {
    local pid
    for pid in "${WORK}"/*/svc/*.pid; do
        [ -f "${pid}" ] && kill "$(cat "${pid}")" 2> /dev/null
    done
    sleep 1
    for pid in "${WORK}"/*/svc/*.pid; do
        [ -f "${pid}" ] && kill -9 "$(cat "${pid}")" 2> /dev/null
    done
    [ "${KEEP}" = "true" ] || rm -rf "${WORK}"
}
trap cleanup EXIT

say() { echo "[$(( $(date +%s) - STARTED ))s] $*"; }
check() {
    # check DESCRIPTION COMMAND...
    local description="$1"; shift
    if "$@" > /dev/null 2>&1; then
        say "ok      ${description}"
    else
        say "FAILED  ${description}"
        FAILURES=$(( FAILURES + 1 ))
    fi
}
wait_for() {
    # wait_for SECONDS COMMAND...
    local end=$(( $(date +%s) + $1 )); shift
    while ! "$@" > /dev/null 2>&1; do
        [ "$(date +%s)" -ge "${end}" ] && return 1
        sleep 1
    done
    return 0
}

if [ -n "${REHEARSAL_IN_NAMESPACE:-}" ]; then
    ip link set lo up
    ip link add lab0 type dummy && ip addr add 10.77.0.1/24 dev lab0 && ip link set lab0 up multicast on && ip route add 224.0.0.0/4 dev lab0 2> /dev/null
    say "network namespace of its own: lab0 10.77.0.1/24 (nothing of this reaches the LAN)"
fi
LAB_RANGES=(--allow 10.77.0.0/24 --allow 127.0.0.0/8)

# the programs of the lab link and of the update service, as a release of each: bin/ and lib/
STAGE="${K3S_DIR}/cluster-node-installation-media/stage.sh"
LABLINK_LIBS=(libcodecspluginMONOCYPHER_d.so libdstorepluginJSONPARSER_d.so libtablecodecpluginPARQUET_d.so libdbpluginVFSTABLES_d.so)
GUP_LIBS=(libdstorepluginJSONPARSER_d.so libcodecspluginMONOCYPHER_d.so libcodecspluginZLIB_d.so libvfspluginPATCHER_d.so libvfspluginDRN_d.so)
[ -f "${BUILD_DIR}/lib/${LABLINK_LIBS[0]}" ] || { LABLINK_LIBS=("${LABLINK_LIBS[@]/_d.so/.so}"); GUP_LIBS=("${GUP_LIBS[@]/_d.so/.so}"); }
mkdir -p "${WORK}/release-src"
"${STAGE}" "${BUILD_DIR}" "${WORK}/release-src/lablink-1" gucefLabLink "${LABLINK_LIBS[@]}" > /dev/null || { echo "ERROR: staging the lab link failed"; exit 1; }
"${STAGE}" "${BUILD_DIR}" "${WORK}/gup-stage" GUPPatchingService "${GUP_LIBS[@]}" > /dev/null || { echo "ERROR: staging the update service failed"; exit 1; }
cp "${BUILD_DIR}"/bin/GUPPatchingService_bootstrap*.ini "${WORK}/gup-stage/bin/"
echo "release 1" > "${WORK}/release-src/lablink-1/release.txt"
for n in 2 3; do
    cp -a "${WORK}/release-src/lablink-1" "${WORK}/release-src/lablink-${n}"
    echo "release ${n}" > "${WORK}/release-src/lablink-${n}/release.txt"
done
mkdir -p "${WORK}/release-src/lablink-2/data" "${WORK}/release-src/lablink-3/data"
echo "a file that only releases 2 and 3 have" > "${WORK}/release-src/lablink-2/data/new-feature.txt"
cp "${WORK}/release-src/lablink-2/data/new-feature.txt" "${WORK}/release-src/lablink-3/data/new-feature.txt"

# ---------------------------------------------------------------------------
# The fake systemctl of a node: the services run for real, every stop and start is written down in order
# ---------------------------------------------------------------------------
make_systemctl() {
    # make_systemctl NODE
    local node="$1" svc="${WORK}/$1/svc"
    mkdir -p "${svc}"
    cat > "${WORK}/${node}/systemctl" <<SCRIPT
#!/bin/bash
S="${svc}"
[ "\$1" = "--user" ] && shift
verb="\$1"; shift
name="\${1%.service}"
log() { echo "\$(date +%s.%N | cut -c1-14) ${node} \$1 \$name" >> "${SYSTEMCTL_LOG}"; }
alive() { [ -f "\$S/\$name.pid" ] && kill -0 "\$(cat "\$S/\$name.pid")" 2> /dev/null; }
case "\$verb" in
    show)
        while [ "\$1" = "-p" ]; do shift 2; done
        name="\${1%.service}"
        if [ ! -f "\$S/\$name.cmd" ]; then echo LoadState=not-found; echo ActiveState=inactive; echo MainPID=0; exit 0; fi
        if alive; then echo LoadState=loaded; echo ActiveState=active; echo MainPID=\$(cat "\$S/\$name.pid"); else echo LoadState=loaded; echo ActiveState=inactive; echo MainPID=0; fi ;;
    is-active) alive ;;
    start)
        log start
        alive && exit 0
        [ -f "\$S/\$name.cmd" ] || exit 5
        setsid nohup bash -c "\$(cat "\$S/\$name.cmd")" >> "\$S/\$name.log" 2>&1 < /dev/null &
        echo \$! > "\$S/\$name.pid"
        # the product says it is healthy once it runs, unless this node is made sick for the rehearsal
        if [ "\$name" = "gucef-lablink" ] && [ ! -f "\$S/sick" ]; then
            mkdir -p "${WORK}/${node}/opt/gucef-lablink/current/run" && : > "${WORK}/${node}/opt/gucef-lablink/current/run/healthy"
        fi ;;
    stop)
        log stop
        if alive; then
            kill "\$(cat "\$S/\$name.pid")"
            for _ in \$(seq 1 150); do alive || break; sleep 0.1; done
            alive && kill -9 "\$(cat "\$S/\$name.pid")"
        fi
        rm -f "\$S/\$name.pid" ;;
    restart) "\$0" stop "\$name"; "\$0" start "\$name" ;;
    *) exit 3 ;;
esac
exit 0
SCRIPT
    chmod +x "${WORK}/${node}/systemctl"
}

service_command() {
    # service_command NODE NAME COMMAND: what the unit runs
    echo "$3" > "${WORK}/$1/svc/$2.cmd"
}

health_port() { case "$1" in hub) echo 47821 ;; pc1) echo 47822 ;; pc2) echo 47823 ;; *) echo 47824 ;; esac; }

install_release() {
    # install_release NODE NAME SOURCEDIR: the package layout, /opt/<name>/<12 hex digits> and the current link
    local node="$1" name="$2" source="$3" version
    version="$(cd "${source}" && find . -type f -print0 | sort -z | xargs -0 sha256sum | sha256sum | cut -c1-12)"
    mkdir -p "${WORK}/${node}/opt/${name}"
    cp -a "${source}" "${WORK}/${node}/opt/${name}/${version}"
    ln -sfn "${version}" "${WORK}/${node}/opt/${name}/current"
}

make_node() {
    # make_node NODE: the install, the settings the package makes, the services
    local node="$1" dir="${WORK}/$1"
    mkdir -p "${dir}/etc" "${dir}/var/credentials" "${dir}/var/logs" "${dir}/var/lablink" "${dir}/mcp"
    make_systemctl "${node}"
    install_release "${node}" gucef-lablink "${WORK}/release-src/lablink-1"
    install_release "${node}" gup-patching "${WORK}/gup-stage"
    # the same generator the package uses
    ( export GUP_OPT_DIR="${dir}/opt" GUP_CONFIG_DIR="${dir}/etc" GUP_STATE_DIR="${dir}/var" GUP_CHANNEL=stable GUP_ARCH=amd64 \
             GUP_HEALTH_MODE=file GUP_HEALTH_TIMEOUT_MS=5000 GUP_SERVICE_CONTROL="${dir}/systemctl" GUP_HEALTH_PORT="$(health_port "${node}")" \
             GUP_NAME="${node}" GUP_REFRESH_MS=1000 GUP_SKIP_PRODUCTS="GUPPatchingService gucefMcpCi" GUP_SELF_UPDATE_LAUNCH=none
      # shellcheck disable=SC1091
      . "${K3S_DIR}/patching/settings.sh" && gup_generate_settings > "${dir}/etc/GUPPatchingService.json" )
    echo "${PUBLIC_KEY}" > "${dir}/etc/release-keys.txt"
    service_command "${node}" gup-patching "${dir}/opt/gup-patching/current/bin/GUPPatchingService --console configPath=${dir}/etc/GUPPatchingService.json logFile=${dir}/var/logs/GUPPatchingService.log"
}

lablink_hub_args() {
    echo "--role cluster --state-dir ${HUB}/lablink --cluster-name rehearsal-hub ${LAB_RANGES[*]} --k3s-bin ${WORK}/no-k3s --mcp-dir ${HUB}/mcp --db none --patch-repository ${HUB}/releases --enroll-window 60"
}

lablink_machine_args() {
    local node="$1" dir="${WORK}/$1"
    echo "--role machine --state-dir ${dir}/var/lablink --machine-name ${node} ${LAB_RANGES[*]} --mcp-dir ${dir}/mcp --no-ci --refresh 15 --retry 3 --report-interval 10 --patch-service ${dir}/opt/gup-patching/current/bin/GUPPatchingService --patch-config ${dir}/etc/GUPPatchingService.json --patch-systemctl ${dir}/systemctl --patch-unit gup-patching.service"
}

LAB() { GUCEF_CONSOLE_LOGGER=none "${LABLINK_BIN}" --state-dir "${HUB}/lablink" "$@"; }
UPDATE_LAB() {
    LAB_STATE_DIR="${HUB}/lablink" LAB_PATCH_REPOSITORY="${HUB}/releases" LAB_RELEASE_KEY="${WORK}/release.key" GUCEF_LABLINK="${LABLINK_BIN}" \
        PATCHSETGENERATOR="${PATCHSETGENERATOR}" LAB_FLEET_WAIT=20 "${LABLINK_DIR}/update-lab.sh" "$@"
}
installed_release() { cat "${WORK}/$1/opt/gucef-lablink/current/release.txt" 2> /dev/null; }
is_release() { [ "$(installed_release "$1")" = "release $2" ]; }
service_active() { "${WORK}/$1/systemctl" is-active "$2"; }
fleet_has() { LAB --fleet-devices 2>&1 | grep -q "$1"; }
order_text() { LAB --fleet-status="$1" 2>&1; }
ordered() { [ -n "$1" ] && [ -n "$2" ] && [ "$1" -lt "$2" ]; }
export WORK HUB LABLINK_BIN
export -f LAB

# ---------------------------------------------------------------------------
# 0. The release key: made once, offline; the public key goes on the machines, the private key never
# ---------------------------------------------------------------------------
say "0. the release key"
echo '#!/bin/sh
exit 1' > "${WORK}/no-k3s"; chmod +x "${WORK}/no-k3s"
mkdir -p "${HUB}/releases" "${HUB}/mcp" "${HUB}/lablink"
GUCEF_CONSOLE_LOGGER=none "${PATCHSETGENERATOR}" keygen --private-key "${WORK}/release.key" > /dev/null
PUBLIC_KEY="$(tr -d '[:space:]' < "${WORK}/release.key.pub")"
DERIVED="$(GUCEF_CONSOLE_LOGGER=stderr "${PATCHSETGENERATOR}" public-key --private-key "${WORK}/release.key" 2>&1 | grep -oE '[0-9a-f]{64}' | head -1)"
check "PatchSetGenerator public-key derives the public key of the private key file" [ "${DERIVED}" = "${PUBLIC_KEY}" ]

# ---------------------------------------------------------------------------
# 1. The hub and its own update service; release 1 is published
# ---------------------------------------------------------------------------
say "1. the hub node: hub, release repository, update service"
for node in "${NODES[@]}"; do make_node "${node}"; done
service_command hub gucef-lablink "${WORK}/hub/opt/gucef-lablink/current/bin/gucefLabLink $(lablink_hub_args)"
LAB --init > /dev/null 2>&1       # the lab secret, as install.sh makes it
"${WORK}/hub/systemctl" start gucef-lablink
check "the hub runs" wait_for 30 service_active hub gucef-lablink
check "the settings the package generator makes are valid for the real program" bash -c "GUCEF_CONSOLE_LOGGER=stderr '${GUP_BIN}' validate 'configPath=${WORK}/hub/etc/GUPPatchingService.json' bootstrapConfigPath='${WORK}/gup-stage/bin/GUPPatchingService_bootstrap_d.ini' 2>&1 | grep -q 'the settings are valid'"
UPDATE_LAB publish --product gucef-lablink --source "${WORK}/release-src/lablink-1" --arch amd64 --version 1 2>&1 | sed 's/^/    /'
check "release 1 is in the repository and verifies with the public key" bash -c "GUCEF_CONSOLE_LOGGER=none '${PATCHSETGENERATOR}' verify-repo --repository '${HUB}/releases' --public-key '${WORK}/release.key.pub'"

# the update service of the hub node itself: paired by the script of the package, with a window the hub opens for it
"${WORK}/hub/systemctl" start gup-patching
GUP_CONFIG_DIR="${WORK}/hub/etc" GUP_PROGRAM="${WORK}/hub/opt/gup-patching/current/bin/GUPPatchingService" GUP_LABLINK_ARGS="${WORK}/hub/args.env" \
    GUP_LABLINK_PROGRAM="${LABLINK_BIN}" GUP_LABLINK_STATE_DIR="${HUB}/lablink" GUP_SYSTEMCTL="${WORK}/hub/systemctl" \
    bash -c "echo '--role cluster' > '${WORK}/hub/args.env'; '${K3S_DIR}/patching/enroll-local.sh'" 2>&1 | sed 's/^/    /'
check "the update service of the hub node is paired with its hub (no code typed)" wait_for 40 fleet_has "hub"

# ---------------------------------------------------------------------------
# 2. Three PCs, approved with one command each; their update services pair by themselves
# ---------------------------------------------------------------------------
say "2. three PCs: lablink asks for access, the operator approves, the rest is automatic"
for node in pc1 pc2 pc3; do
    service_command "${node}" gucef-lablink "${WORK}/${node}/opt/gucef-lablink/current/bin/gucefLabLink $(lablink_machine_args "${node}")"
    "${WORK}/${node}/systemctl" start gup-patching
    "${WORK}/${node}/systemctl" start gucef-lablink
done
check "the three PCs asked for access" wait_for 90 bash -c "[ \$('${LABLINK_BIN}' --state-dir '${HUB}/lablink' --list 2>&1 | grep -c pending) -ge 3 ]"
for node in pc1 pc2 pc3; do LAB --approve "${node}" | sed 's/^/    /'; done
check "the update service of every PC is paired with the hub, with no code entered" wait_for 150 bash -c "LAB() { GUCEF_CONSOLE_LOGGER=none '${LABLINK_BIN}' --state-dir '${HUB}/lablink' \"\$@\"; }; out=\$(LAB --fleet-devices 2>&1); for n in pc1 pc2 pc3; do echo \"\$out\" | grep -q \"\$n\" || exit 1; done"
LAB --fleet-devices 2>&1 | sed 's/^/    /'
check "the hub holds an enrollment per PC" bash -c "[ \$(wc -l < '${HUB}/lablink/fleet/enrollments') -ge 3 ]"
check "the section Hub of the settings of a PC follows the pairing (enabled, address, key, name)" bash -c "grep -q 'rehearsal' /dev/null || python3 -c \"
import json; h=json.load(open('${WORK}/pc1/etc/GUPPatchingService.json'))['GUPPatchingService']['Hub']
assert h['enabled'] and h['key'] and h['addresses'] and h['name']=='pc1', h\""
check "every update service links to the hub and announces what it runs" wait_for 90 bash -c "out=\$('${LABLINK_BIN}' --state-dir '${HUB}/lablink' --fleet-nodes 2>&1); for n in hub pc1 pc2 pc3; do echo \"\$out\" | grep -q \"runs lablink\\|\$n\" || exit 1; done; [ \$(echo \"\$out\" | grep -c 'runs gucef-lablink') -ge 4 ] || [ \$(echo \"\$out\" | grep -c 'gucef-lablink stable-amd64') -ge 4 ]"
LAB --fleet-nodes 2>&1 | sed 's/^/    /'

# ---------------------------------------------------------------------------
# 3. Release 2: the hub node first (its own hub restarts in the middle of the order), then the PCs in waves
# ---------------------------------------------------------------------------
say "3. release 2 (with a new file): canary wave hub, then pc1 and pc2, then pc3"
: > "${SYSTEMCTL_LOG}"
UPDATE_LAB publish --product gucef-lablink --source "${WORK}/release-src/lablink-2" --arch amd64 --version 2 2>&1 | sed 's/^/    /'
sleep 3
UPDATE_LAB order --product gucef-lablink --arch amd64 --canary hub --wave-size 2 --pause 2 --abort 1 --name push-2 --dry-run 2>&1 | sed 's/^/    /'
UPDATE_LAB order --product gucef-lablink --arch amd64 --canary hub --wave-size 2 --pause 2 --abort 1 --name push-2 2>&1 | sed 's/^/    /'
check "the order is completed, and the hub, which restarted in the middle of it, still had it" wait_for 240 bash -c "LAB() { GUCEF_CONSOLE_LOGGER=none '${LABLINK_BIN}' --state-dir '${HUB}/lablink' \"\$@\"; }; LAB --fleet-status=push-2 2>&1 | head -3 | grep -qi completed"
for node in hub pc1 pc2 pc3; do check "${node} runs release 2 with its new file" bash -c "[ \"\$(cat '${WORK}/${node}/opt/gucef-lablink/current/release.txt')\" = 'release 2' ] && [ -f '${WORK}/${node}/opt/gucef-lablink/current/data/new-feature.txt' ]"; done
for node in hub pc1 pc2 pc3; do check "${node}: the lab link service runs again after its update" service_active "${node}" gucef-lablink; done
order_text push-2 | sed 's/^/    /'
say "   the services stopped and started by the update services, in order (time, node, verb, service):"
grep "gucef-lablink" "${SYSTEMCTL_LOG}" | sed 's/^/    /'
FIRST_STOP_HUB="$(grep -n ' hub stop gucef-lablink' "${SYSTEMCTL_LOG}" | head -1 | cut -d: -f1)"
FIRST_STOP_PC="$(grep -n ' pc[123] stop gucef-lablink' "${SYSTEMCTL_LOG}" | head -1 | cut -d: -f1)"
LAST_PC12_STOP="$(grep -n ' pc[12] stop gucef-lablink' "${SYSTEMCTL_LOG}" | tail -1 | cut -d: -f1)"
PC3_STOP="$(grep -n ' pc3 stop gucef-lablink' "${SYSTEMCTL_LOG}" | head -1 | cut -d: -f1)"
check "the hub node was stopped and started before any PC (canary wave first)" ordered "${FIRST_STOP_HUB}" "${FIRST_STOP_PC}"
check "pc3 (the last wave) was stopped after pc1 and pc2" ordered "${LAST_PC12_STOP}" "${PC3_STOP}"
for node in hub pc1 pc2 pc3; do
    check "${node}: stop before start of its service" bash -c "grep ' ${node} ' '${SYSTEMCTL_LOG}' | grep gucef-lablink | awk '{print \$3}' | tr '\\n' ' ' | grep -q 'stop start'"
done

# ---------------------------------------------------------------------------
# 4. Release 3: pc3 is off, pc2 cannot be healthy: it rolls back, the order says so; pc3 converges when it is back
# ---------------------------------------------------------------------------
say "4. release 3: pc2 is not healthy with it and rolls back, pc3 is off meanwhile"
touch "${WORK}/pc2/svc/sick"
"${WORK}/pc3/systemctl" stop gucef-lablink
"${WORK}/pc3/systemctl" stop gup-patching
UPDATE_LAB publish --product gucef-lablink --source "${WORK}/release-src/lablink-3" --arch amd64 --version 3 2>&1 | sed 's/^/    /'
sleep 3
UPDATE_LAB order --product gucef-lablink --arch amd64 --canary hub --wave-size 2 --pause 2 --abort 2 --name push-3 2>&1 | sed 's/^/    /'
check "pc2 rolled back to release 2, its old lab link runs" wait_for 180 bash -c "LAB() { GUCEF_CONSOLE_LOGGER=none '${LABLINK_BIN}' --state-dir '${HUB}/lablink' \"\$@\"; }; LAB --fleet-status=push-3 2>&1 | grep -i pc2 | grep -qi 'rolled'"
check "hub and pc1 run release 3, pc2 still release 2" bash -c "[ \"\$(cat '${WORK}/hub/opt/gucef-lablink/current/release.txt')\" = 'release 3' ] && [ \"\$(cat '${WORK}/pc1/opt/gucef-lablink/current/release.txt')\" = 'release 3' ] && [ \"\$(cat '${WORK}/pc2/opt/gucef-lablink/current/release.txt')\" = 'release 2' ]"
check "pc2's lab link service runs (the rollback started the old release)" service_active pc2 gucef-lablink
order_text push-3 | sed 's/^/    /'
check "pc3 is still at release 2 while it is off" is_release pc3 2
say "   pc3 comes back (it was off during the push):"
"${WORK}/pc3/systemctl" start gup-patching
"${WORK}/pc3/systemctl" start gucef-lablink
check "pc3 converges to release 3 by itself: no new order, no visit" wait_for 180 is_release pc3 3
order_text push-3 | sed 's/^/    /'

# ---------------------------------------------------------------------------
# 5. A PC that is revoked loses the fleet
# ---------------------------------------------------------------------------
say "5. pc1 is revoked on the hub"
LAB --revoke pc1 | sed 's/^/    /'
check "the device of pc1 is revoked within seconds" wait_for 30 bash -c "LAB() { GUCEF_CONSOLE_LOGGER=none '${LABLINK_BIN}' --state-dir '${HUB}/lablink' \"\$@\"; }; LAB --fleet-devices 2>&1 | grep pc1 | grep -qi revoked"
check "no code is given to pc1 any more (no window open, no new device)" bash -c "sleep 20; LAB() { GUCEF_CONSOLE_LOGGER=none '${LABLINK_BIN}' --state-dir '${HUB}/lablink' \"\$@\"; }; [ \$(LAB --fleet-devices 2>&1 | grep -c 'pc1.*active') -eq 0 ]"

# ---------------------------------------------------------------------------
# 6. Key rotation: a second key is rotated in with a statement signed by the first; the machines, which trust the first key only, take
#    releases of the second. Then the first key is revoked: a release it signs is refused
# ---------------------------------------------------------------------------
say "6. key rotation and revocation (the machines only have the first public key in release-keys.txt)"
rm -f "${WORK}/pc2/svc/sick"
GUCEF_CONSOLE_LOGGER=none "${PATCHSETGENERATOR}" keygen --private-key "${WORK}/release2.key" > /dev/null
GUCEF_CONSOLE_LOGGER=none "${PATCHSETGENERATOR}" rotate-key --repository "${HUB}/releases" --private-key "${WORK}/release.key" --new-public-key "${WORK}/release2.key.pub" > /dev/null 2>&1
check "the statement of the rotation is in the repository" bash -c "ls '${HUB}/releases/keys' | grep -q rotate"
mkdir -p "${WORK}/release-src/lablink-4" && cp -a "${WORK}/release-src/lablink-3/." "${WORK}/release-src/lablink-4/" && echo "release 4" > "${WORK}/release-src/lablink-4/release.txt"
LAB_RELEASE_KEY="${WORK}/release2.key" UPDATE_LAB publish --product gucef-lablink --source "${WORK}/release-src/lablink-4" --arch amd64 --version 4 2>&1 | sed 's/^/    /'
sleep 3
UPDATE_LAB order --product gucef-lablink --arch amd64 --canary hub --wave-size 2 --pause 2 --abort 2 --machines "hub,pc2,pc3" --name push-4 2>&1 | sed 's/^/    /'
check "release 4, signed with the new key, is installed by the machines that only know the old key" wait_for 120 bash -c "[ \"\$(cat '${WORK}/hub/opt/gucef-lablink/current/release.txt')\" = 'release 4' ] && [ \"\$(cat '${WORK}/pc2/opt/gucef-lablink/current/release.txt')\" = 'release 4' ] && [ \"\$(cat '${WORK}/pc3/opt/gucef-lablink/current/release.txt')\" = 'release 4' ]"
order_text push-4 | sed 's/^/    /'
GUCEF_CONSOLE_LOGGER=none "${PATCHSETGENERATOR}" revoke-key --repository "${HUB}/releases" --private-key "${WORK}/release2.key" --revoke-public-key "${WORK}/release.key.pub" > /dev/null 2>&1
check "the statement of the revocation is in the repository" bash -c "ls '${HUB}/releases/keys' | grep -q revoke"
mkdir -p "${WORK}/release-src/lablink-5" && cp -a "${WORK}/release-src/lablink-4/." "${WORK}/release-src/lablink-5/" && echo "release 5" > "${WORK}/release-src/lablink-5/release.txt"
LAB_RELEASE_KEY="${WORK}/release.key" UPDATE_LAB publish --product gucef-lablink --source "${WORK}/release-src/lablink-5" --arch amd64 --version 5 2>&1 | sed 's/^/    /'
UPDATE_LAB order --product gucef-lablink --arch amd64 --canary hub --wave-size 2 --pause 2 --abort 2 --machines "hub,pc2,pc3" --name push-5 2>&1 | sed 's/^/    /'
sleep 25
check "release 5, signed with the revoked key, is refused: nobody installed it" bash -c "for n in hub pc2 pc3; do [ \"\$(cat '${WORK}'/\$n/opt/gucef-lablink/current/release.txt)\" = 'release 4' ] || exit 1; done"
order_text push-5 | sed 's/^/    /'

say "done in $(( $(date +%s) - STARTED )) seconds: ${FAILURES} checks failed"
[ "${KEEP}" = "true" ] && say "kept: ${WORK}"
[ "${FAILURES}" -eq 0 ]
