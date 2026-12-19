#!/bin/bash
# Sets up the Linux virtual machine of this Mac, in which the k3s agent node of the lab runs (DRAFT: not run on a Mac yet).
# The machine is a Lima instance (Apple's Virtualization framework, Ubuntu 24.04) that starts at login. It does not join the cluster
# itself: the lab link of this Mac does that with join.sh when the cluster has a node for it (install.sh --with-linux-node).
# Idempotent: a rerun creates what is missing and starts what is not running.
#
# Usage: bash setup.sh [--no-start]
# Settings (environment):
#   GUCEF_LINUX_NODE_INSTANCE   name of the Lima instance, default gucef-k3s
#   GUCEF_LINUX_NODE_CPUS       default half of the cores of this Mac, at least 2
#   GUCEF_LINUX_NODE_MEMORY     default a quarter of the memory of this Mac, from 2GiB to 8GiB
#   GUCEF_LINUX_NODE_DISK       default 40GiB (a sparse file: it grows with use)
#   GUCEF_LAB_AGENTS            where the launchd plist goes, default ~/Library/LaunchAgents
#   GUCEF_LAB_LOGS              default ~/Library/Logs/gucef-lab
# Lima comes from Homebrew when it is not there. A bridged network needs socket_vmnet and a sudoers entry, which only an
# administrator can make: if it is not there the script says which command to run once.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
INSTANCE="${GUCEF_LINUX_NODE_INSTANCE:-gucef-k3s}"
HOST_CPUS="$(sysctl -n hw.ncpu 2>/dev/null || echo 4)"
HOST_MEM_GIB=$(( $(sysctl -n hw.memsize 2>/dev/null || echo 8589934592) / 1073741824 ))
DEFAULT_CPUS=$(( HOST_CPUS / 2 )); [ "${DEFAULT_CPUS}" -ge 2 ] || DEFAULT_CPUS=2
DEFAULT_MEM_GIB=$(( HOST_MEM_GIB / 4 )); [ "${DEFAULT_MEM_GIB}" -ge 2 ] || DEFAULT_MEM_GIB=2; [ "${DEFAULT_MEM_GIB}" -le 8 ] || DEFAULT_MEM_GIB=8
CPUS="${GUCEF_LINUX_NODE_CPUS:-${DEFAULT_CPUS}}"
MEMORY="${GUCEF_LINUX_NODE_MEMORY:-${DEFAULT_MEM_GIB}GiB}"
DISK="${GUCEF_LINUX_NODE_DISK:-40GiB}"
AGENT_DIR="${GUCEF_LAB_AGENTS:-${HOME}/Library/LaunchAgents}"
LOG_DIR="${GUCEF_LAB_LOGS:-${HOME}/Library/Logs/gucef-lab}"
AGENT_LABEL="org.gucef.linux-node"
PLIST="${AGENT_DIR}/${AGENT_LABEL}.plist"
DOMAIN="gui/$(id -u)"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

NO_START=false
while [ $# -gt 0 ]; do
    case "$1" in
        --no-start) NO_START=true ;;
        -h|--help) sed -n '2,/^# administrator/p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) echo "Unknown argument: $1" >&2; exit 2 ;;
    esac
    shift
done
[ "$(uname -s)" = "Darwin" ] || fail "this sets up the Linux node of a Mac"
[ "$(id -u)" -ne 0 ] || fail "run this as the user the Mac is used by, not as root"
case "${INSTANCE}" in *[!A-Za-z0-9_-]*|"") fail "GUCEF_LINUX_NODE_INSTANCE is letters, digits, - and _" ;; esac
case "${CPUS}" in *[!0-9]*|"") fail "GUCEF_LINUX_NODE_CPUS is a number" ;; esac
case "${MEMORY}${DISK}" in *[!A-Za-z0-9.]*) fail "memory and disk are sizes such as 4GiB" ;; esac
# memory given in GiB: more than half of this Mac would leave macOS and its builds without
case "${MEMORY}" in
    *GiB) if [ "${MEMORY%GiB}" -gt $(( HOST_MEM_GIB / 2 )) ] 2>/dev/null; then fail "${MEMORY} is more than half of the ${HOST_MEM_GIB}GiB of this Mac" "Give GUCEF_LINUX_NODE_MEMORY (install.sh --linux-node-memory) a smaller size."; fi ;;
esac

if ! command -v limactl >/dev/null 2>&1; then
    command -v brew >/dev/null 2>&1 || fail "Lima is not installed" "Install Homebrew (https://brew.sh) and run this again, or install Lima (https://lima-vm.io)."
    echo "Installing Lima with Homebrew"
    brew install lima || fail "brew install lima failed"
fi

# the bridged network: socket_vmnet with a sudoers entry, made once by an administrator
if ! limactl sudoers --check >/dev/null 2>&1; then
    fail "Lima has no permission for the bridged network yet" "An administrator runs once:  limactl sudoers | sudo tee /etc/sudoers.d/lima   (then run this again)"
fi

if ! limactl list --format '{{.Name}}' 2>/dev/null | grep -qx "${INSTANCE}"; then
    echo "Creating the Linux machine ${INSTANCE} (${CPUS} CPUs, ${MEMORY} memory, ${DISK} disk)"
    TEMPLATE="$(mktemp -t gucef-lima).yaml"
    sed -e "s/__CPUS__/${CPUS}/" -e "s/__MEMORY__/${MEMORY}/" -e "s/__DISK__/${DISK}/" "${SCRIPT_DIR}/lima-gucef-k3s.yaml" > "${TEMPLATE}"
    if ! limactl create --name="${INSTANCE}" --tty=false "${TEMPLATE}"; then
        rm -f "${TEMPLATE:?}"
        fail "limactl create failed"
    fi
    rm -f "${TEMPLATE:?}"
fi

# starts at login: limactl start does nothing for a machine that runs
mkdir -p "${AGENT_DIR}" "${LOG_DIR}"
LIMACTL="$(command -v limactl)"
PLIST_TEXT="<?xml version=\"1.0\" encoding=\"UTF-8\"?>
<!DOCTYPE plist PUBLIC \"-//Apple//DTD PLIST 1.0//EN\" \"http://www.apple.com/DTDs/PropertyList-1.0.dtd\">
<plist version=\"1.0\">
<dict>
    <key>Label</key><string>${AGENT_LABEL}</string>
    <key>ProgramArguments</key>
    <array>
        <string>${LIMACTL}</string>
        <string>start</string>
        <string>${INSTANCE}</string>
    </array>
    <key>EnvironmentVariables</key>
    <dict>
        <key>PATH</key><string>/opt/homebrew/bin:/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin</string>
        <key>HOME</key><string>${HOME}</string>
    </dict>
    <key>RunAtLoad</key><true/>
    <key>StandardOutPath</key><string>${LOG_DIR}/linux-node.log</string>
    <key>StandardErrorPath</key><string>${LOG_DIR}/linux-node.log</string>
</dict>
</plist>"
if [ "$(cat "${PLIST}" 2>/dev/null)" != "${PLIST_TEXT}" ]; then
    printf '%s\n' "${PLIST_TEXT}" > "${PLIST}"
    launchctl bootout "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1
fi
if ${NO_START}; then
    echo "The Linux machine is created; not started (--no-start). It starts at the next login."
    exit 0
fi
if ! limactl list --format '{{.Name}} {{.Status}}' 2>/dev/null | grep -qx "${INSTANCE} Running"; then
    echo "Starting the Linux machine ${INSTANCE}"
    limactl start "${INSTANCE}" || fail "limactl start failed" "limactl shell ${INSTANCE} and the log in ~/.lima/${INSTANCE}/ say why."
fi
launchctl print "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1 || launchctl bootstrap "${DOMAIN}" "${PLIST}" >/dev/null 2>&1
echo "The Linux machine ${INSTANCE} runs. The lab link joins it to the cluster as soon as the cluster has a node for this Mac."
