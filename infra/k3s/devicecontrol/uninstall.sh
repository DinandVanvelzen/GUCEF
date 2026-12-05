#!/bin/bash
# Removes the device tools (namespace devicecontrol, with its token). It keeps no data; Home Assistant is not touched.
# The chat bots lose their device tools when ../matrix/setup.sh runs with MATRIX_DEVICE_USERS empty.

KC="kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml"
${KC} delete namespace devicecontrol --ignore-not-found
