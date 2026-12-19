#!/bin/bash
# Removes the Linux machine of this Mac (DRAFT): stops and deletes the Lima instance, its launchd agent and the marker of the lab
# link. The node stays in the cluster until it is deleted there (kubectl delete node <name>-linux).
#
# Usage: bash uninstall.sh

INSTANCE="${GUCEF_LINUX_NODE_INSTANCE:-gucef-k3s}"
STATE_DIR="${GUCEF_LAB_STATE:-${HOME}/Library/Application Support/gucef-lablink}"
AGENT_DIR="${GUCEF_LAB_AGENTS:-${HOME}/Library/LaunchAgents}"
AGENT_LABEL="org.gucef.linux-node"
DOMAIN="gui/$(id -u)"

launchctl bootout "${DOMAIN}/${AGENT_LABEL}" >/dev/null 2>&1
rm -f "${AGENT_DIR:?}/${AGENT_LABEL}.plist" "${STATE_DIR:?}/linux-node-joined"
if command -v limactl >/dev/null 2>&1 && limactl list --format '{{.Name}}' 2>/dev/null | grep -qx "${INSTANCE}"; then
    echo "Removing the Linux machine ${INSTANCE}"
    limactl stop "${INSTANCE}" >/dev/null 2>&1
    limactl delete --force "${INSTANCE}"
fi
echo "Removed. The node stays in the cluster until it is deleted there."
