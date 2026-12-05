#!/bin/bash
# Removes Nexus from the cluster. Build artifacts are published to the package registry of Forgejo
# (../forgejo/README.md). Idempotent. A Nexus that holds artifacts is left alone unless --force is given.
# Usage: ./uninstall.sh [--force]

KUBECONFIG_PATH="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"
[ -r "${KUBECONFIG_PATH}" ] || [ ! -r "${HOME}/.kube/config" ] || KUBECONFIG_PATH="${HOME}/.kube/config"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
FORCE=false
[ "$1" = "--force" ] && FORCE=true

${KC} get nodes >/dev/null 2>&1 || { echo "ERROR: cannot talk to the cluster with ${KUBECONFIG_PATH}."; exit 1; }
if ! ${KC} get namespace nexus >/dev/null 2>&1; then
    echo "Nexus is not installed."
    exit 0
fi

if ! ${FORCE}; then
    for DEPLOY in $(${KC} -n nexus get deploy -o name); do
        # stored artifacts are .bytes files under content/, apart from the reports under directpath/
        COUNT=$(${KC} -n nexus exec "${DEPLOY}" -- sh -c 'find /nexus-data/blobs -path "*/content/*" ! -path "*/directpath/*" -name "*.bytes" | wc -l' 2>/dev/null)
        if [ "${COUNT}" != "0" ]; then
            echo "ERROR: ${DEPLOY} holds ${COUNT:-an unknown number of} stored files. Nothing is removed; --force removes it anyway."
            exit 1
        fi
    done
fi

if command -v helm >/dev/null 2>&1; then
    for RELEASE in $(helm --kubeconfig "${KUBECONFIG_PATH}" -n nexus list -q); do
        helm --kubeconfig "${KUBECONFIG_PATH}" -n nexus uninstall "${RELEASE}" || exit 1
    done
fi
${KC} delete namespace nexus --timeout=5m || exit 1
echo "Nexus is removed."
