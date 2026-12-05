#!/bin/sh
# Prepares /config before Home Assistant starts. Run by the init container; the files next to this script are the
# ConfigMap homeassistant-config.
#
# configuration.yaml and the files it includes are made when they are missing and are the user's to edit after that.
# The files packages/gucef_* are replaced on every start with those setup.sh made from config.env.
# The port is SETUP_PORT. Home Assistant takes it from there on its first start and stores it; later starts use the
# stored one, so it is set there too.
set -e
CONFIG="${1:-/config}"
SOURCE="$(dirname "$0")"

mkdir -p "${CONFIG}/packages" "${CONFIG}/themes"
[ -f "${CONFIG}/configuration.yaml" ] || cp "${SOURCE}/configuration.yaml" "${CONFIG}/configuration.yaml"
[ -f "${CONFIG}/automations.yaml" ] || echo "[]" > "${CONFIG}/automations.yaml"
[ -f "${CONFIG}/scripts.yaml" ] || : > "${CONFIG}/scripts.yaml"
[ -f "${CONFIG}/scenes.yaml" ] || : > "${CONFIG}/scenes.yaml"

rm -f "${CONFIG}"/packages/gucef_*.yaml
for file in "${SOURCE}"/gucef_*.yaml; do
    [ ! -f "${file}" ] || cp "${file}" "${CONFIG}/packages/"
done

if [ -n "${SETUP_PORT}" ] && [ -f "${CONFIG}/.storage/http" ]; then
    python3 - "${CONFIG}/.storage/http" "${SETUP_PORT}" <<'EOT'
import json, os, sys

path, port = sys.argv[1], int(sys.argv[2])
with open(path) as file:
    store = json.load(file)
data = store["data"]
stable, pending = data["stable"], data.get("pending")
if stable.get("server_port") != port or (pending and pending.get("server_port") != port):
    stable["server_port"] = port
    data["pending"] = None
    with open(path + ".new", "w") as file:
        json.dump(store, file, indent=2)
    os.chmod(path + ".new", os.stat(path).st_mode & 0o777)
    os.replace(path + ".new", path)
    print("Port set to %d" % port)
EOT
fi
