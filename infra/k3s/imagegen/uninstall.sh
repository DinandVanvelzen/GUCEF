#!/bin/bash
# Removes the picture tool (namespace imagegen, with its token and the volume with the model files).
# The chat bots lose the tool when ../matrix/setup.sh runs with MATRIX_IMAGE_USERS empty. The images stay in docker
# and k3s; the build stays in ~/.cache/gucef-mcp-image.

KC="kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml"
${KC} delete namespace imagegen --ignore-not-found
