#!/bin/bash
# ---------------------------------------------------------------------------
# Removes the update service gup-patching from this machine: the service, its unit, /opt/gup-patching and
# /etc/gup-patching. The products it updated stay as they are. /var/lib/gup-patching (the pairing with the hub, the log)
# is kept unless --purge is passed.
#
# Usage: sudo ./uninstall.sh [--purge]
# ---------------------------------------------------------------------------

STATE_DIR="/var/lib/gup-patching"
CONFIG_DIR="/etc/gup-patching"
SERVICE="gup-patching"

PURGE=false
[ "$1" = "--purge" ] && PURGE=true
if [ "$(id -u)" -ne 0 ]; then
    echo "ERROR: run with sudo."
    exit 1
fi

systemctl disable --now "${SERVICE}.service" > /dev/null 2>&1
rm -f "/etc/systemd/system/${SERVICE}.service"
systemctl daemon-reload
rm -rf /opt/gup-patching "${CONFIG_DIR}"
[ "$(readlink /usr/local/bin/GUPPatchingService)" = "/opt/gup-patching/current/bin/GUPPatchingService" ] && rm -f /usr/local/bin/GUPPatchingService
echo "Removed the service ${SERVICE}."
if [ "${PURGE}" = "true" ]; then
    rm -rf "${STATE_DIR}"
    echo "Removed ${STATE_DIR}."
else
    echo "Kept ${STATE_DIR} (the pairing with the hub, the log). --purge removes it."
fi
exit 0
