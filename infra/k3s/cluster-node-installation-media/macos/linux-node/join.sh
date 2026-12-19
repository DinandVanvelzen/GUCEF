#!/bin/bash
# The join script of the lab link of a Mac (gucefLabLink --join-script): joins the Linux machine of this Mac (setup.sh) to the
# cluster as a k3s agent node (DRAFT: not run on a Mac yet). The lab link calls it with what the cluster gave this machine, as
# agent-node/join.sh on Linux:  join.sh --server URL --version VERSION --token TOKEN [--ephemeral]
# It writes the configuration of the agent into the machine, installs the k3s version of the servers there and, once the agent
# runs, the marker file that tells the lab link this machine is a node (<state dir>/linux-node-joined).
# Settings (environment): GUCEF_LINUX_NODE_INSTANCE (default gucef-k3s), GUCEF_LAB_STATE (the state directory of the lab link),
# GUCEF_LINUX_NODE_TAINTS (space separated key=value:effect, default: the architecture of the machine when it is not amd64, so
# only work built for it comes here).
# Exit codes: 0 joined, 1 error.

INSTANCE="${GUCEF_LINUX_NODE_INSTANCE:-gucef-k3s}"
STATE_DIR="${GUCEF_LAB_STATE:-${HOME}/Library/Application Support/gucef-lablink}"
MARKER="${STATE_DIR}/linux-node-joined"

fail()
{
    echo "ERROR: $1" >&2
    exit 1
}

SERVER=""; VERSION=""; TOKEN=""; EPHEMERAL=false
while [ $# -gt 0 ]; do
    case "$1" in
        --server) SERVER="$2"; shift ;;
        --version) VERSION="$2"; shift ;;
        --token) TOKEN="$2"; shift ;;
        --ephemeral) EPHEMERAL=true ;;
        *) fail "unknown argument: $1" ;;
    esac
    shift
done
# what goes into a script of the machine is checked here
printf '%s' "${SERVER}" | grep -Eq '^https://[A-Za-z0-9._:-]+$' || fail "the server address is not an https address"
printf '%s' "${VERSION}" | grep -Eq '^v[0-9]+\.[0-9]+\.[0-9]+(\+k3s[0-9]+)?$' || fail "the k3s version is not a version"
printf '%s' "${TOKEN}" | grep -Eq '^[A-Za-z0-9:._-]+$' || fail "the join token has characters a token does not have"
printf '%s' "${GUCEF_LINUX_NODE_TAINTS}" | grep -Eq '^[A-Za-z0-9._/=: -]*$' || fail "GUCEF_LINUX_NODE_TAINTS has characters a taint does not have"
case "${INSTANCE}" in *[!A-Za-z0-9_-]*|"") fail "GUCEF_LINUX_NODE_INSTANCE is letters, digits, - and _" ;; esac
command -v limactl >/dev/null 2>&1 || fail "limactl is not found: run setup.sh"

if ! limactl list --format '{{.Name}} {{.Status}}' 2>/dev/null | grep -qx "${INSTANCE} Running"; then
    limactl start "${INSTANCE}" || fail "the Linux machine ${INSTANCE} does not start: run setup.sh"
fi
NODE_NAME="$(scutil --get LocalHostName 2>/dev/null || hostname -s)"
NODE_NAME="$(printf '%s' "${NODE_NAME}" | tr '[:upper:]' '[:lower:]')-linux"
printf '%s' "${NODE_NAME}" | grep -Eq '^[a-z0-9-]+$' || fail "the node name ${NODE_NAME} is not a node name"
echo "Joining ${NODE_NAME} to ${SERVER} (k3s ${VERSION}, ephemeral: ${EPHEMERAL})"

# The script of the machine arrives on standard input: the token is on no command line.
# Variables with a backslash are those of the machine; the others are filled in here.
limactl shell "${INSTANCE}" sudo bash -s <<SCRIPT || fail "the agent could not be set up in the machine"
set -e
mkdir -p /etc/rancher/k3s
ARCH="\$(dpkg --print-architecture)"
NODE_IP="\$(ip -4 -o addr show dev lima0 2>/dev/null | awk '{print \$4}' | cut -d/ -f1 | head -n 1)"
TAINTS="${GUCEF_LINUX_NODE_TAINTS}"
if [ -z "\${TAINTS}" ] && [ "\${ARCH}" != "amd64" ]; then TAINTS="gucef.org/arch=\${ARCH}:NoSchedule"; fi
if ${EPHEMERAL}; then TAINTS="gucef.org/ephemeral=true:NoSchedule \${TAINTS}"; fi
umask 077
{
    echo 'server: "${SERVER}"'
    echo 'token: "${TOKEN}"'
    echo 'node-name: "${NODE_NAME}"'
    if [ -n "\${NODE_IP}" ]; then echo "node-ip: \"\${NODE_IP}\""; fi
    echo 'node-label:'
    echo '  - "gucef.org/host=macos"'
    if ${EPHEMERAL}; then echo '  - "gucef.org/node-lifecycle=ephemeral"'; fi
    if [ -n "\${TAINTS// /}" ]; then
        echo 'node-taint:'
        for taint in \${TAINTS}; do echo "  - \"\${taint}\""; done
    fi
} > /etc/rancher/k3s/config.yaml
if ! systemctl is-active --quiet k3s-agent || [ "\$(k3s --version 2>/dev/null | awk 'NR==1 {print \$3}')" != "${VERSION}" ]; then
    curl -sfL https://get.k3s.io | INSTALL_K3S_VERSION="${VERSION}" INSTALL_K3S_EXEC=agent sh -
fi
systemctl restart k3s-agent
for i in \$(seq 1 60); do
    if systemctl is-active --quiet k3s-agent; then exit 0; fi
    sleep 2
done
echo "the k3s agent did not start" >&2
exit 1
SCRIPT

mkdir -p "${STATE_DIR}" && : > "${MARKER}" || fail "the marker ${MARKER} cannot be written"
echo "Joined: the lab link takes this machine for a node from now on"
