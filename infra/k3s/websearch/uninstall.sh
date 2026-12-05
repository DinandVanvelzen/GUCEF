#!/bin/bash
# Removes the web search service (namespace websearch, with its token). It keeps no data.
# The chat bots lose their web tool when ../matrix/setup.sh runs with MATRIX_WEB_USERS empty.

KC="kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml"
${KC} delete namespace websearch --ignore-not-found
