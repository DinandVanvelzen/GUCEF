#!/bin/bash
# Removes the asset tools (namespace assettools, with its token and the credentials of its device), and for the user who
# runs this the local token file, its header helper and the Claude Code registration "assettools".
# The asset store is not touched: remove the device there as well (AssetStoreService --admin devices, then revoke
# --device D). The chat bots lose their asset tools when ../matrix/setup.sh runs with MATRIX_ASSET_USERS empty.

KC="kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml"
${KC} delete namespace assettools --ignore-not-found

rm -f "${HOME}/.config/gucef-k3s/assettools-mcp.token" "${HOME}/.config/gucef-k3s/assettools-mcp-headers.sh"
command -v claude >/dev/null 2>&1 && claude mcp remove --scope user assettools >/dev/null 2>&1
exit 0
