#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the update service GUPPatchingService on this machine and runs it as the systemd service gup-patching, so
# that the products of the lab (gucef-lablink, gucef-mcp, gucefMcpCi and the update service itself) are updated from
# signed releases that the hub of the lab pushes: nobody visits this machine for an update again (see README.md).
#
#   - the files of the package gucef-patching (/usr/lib/gucef-patching) are installed as a version in /opt/gup-patching
#     with a "current" link, as the other packages are (host-node/update-coexistence.sh: the same lock, the same layout, so
#     the service can replace its own install later)
#   - the settings /etc/gup-patching/GUPPatchingService.json are made from what is installed on this machine (settings.sh):
#     a target per product, force push accepted, a release is checked against the public key of the package
#     (/etc/gup-patching/release-keys.txt); the section Hub is on and waits for the pairing (gucefLabLink pairs the service with
#     the hub by itself once the machine is approved, see tools/gucefLabLink)
#   - the unit gup-patching.service is made, enabled and started
#
# Idempotent. A re-run installs and restarts only what changed; the settings are kept (the pairing with the hub is
# written into them), unless --regenerate-settings asks for new targets, which keeps the section Hub.
#
# Usage: sudo ./install.sh [--prebuilt DIR] [--package] [--upgrade] [--regenerate-settings] [--key FILE] [--no-start]
#   --prebuilt DIR           the built files (bin/, lib/) to install; default /usr/lib/gucef-patching
#   --package                run by the package (postinst): the same as without it, and a message where there is no key
#   --upgrade                only when the service is installed already: install the new files and keep its settings
#   --regenerate-settings    make the targets again (a product was installed since), keeping the section Hub
#   --key FILE               the public key (64 hex digits) the releases are checked against; default the file
#                            release-key.pub of the package
#   --no-start               install, do not start the service
# Settings of the generator (channel, policy): /etc/gup-patching/install.env, see settings.sh
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
K3S_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
INSTALL_ROOT="${GUP_OPT_DIR:-/opt}/gup-patching"
CONFIG_DIR="${GUP_CONFIG_DIR:-/etc/gup-patching}"
STATE_DIR="${GUP_STATE_DIR:-/var/lib/gup-patching}"
SERVICE="gup-patching"
PACKAGE_DIR="${GUP_PACKAGE_DIR:-/usr/lib/gucef-patching}"
UNIT_DIR="${GUP_UNIT_DIR:-/etc/systemd/system}"
KEEP_VERSIONS=3

PREBUILT=""
UPGRADE=false
FROM_PACKAGE=false
REGENERATE=false
KEY_FILE=""
NO_START=false
while [ $# -gt 0 ]; do
    case "$1" in
        --prebuilt) PREBUILT="$2"; shift ;;
        --package) FROM_PACKAGE=true ;;
        --upgrade) UPGRADE=true ;;
        --regenerate-settings) REGENERATE=true ;;
        --key) KEY_FILE="$2"; shift ;;
        --no-start) NO_START=true ;;
        *) echo "Unknown option: $1"; exit 1 ;;
    esac
    shift
done

if [ "$(id -u)" -ne 0 ] && [ -z "${GUP_UNPRIVILEGED:-}" ]; then
    echo "ERROR: run with sudo: it installs a systemd service."
    exit 1
fi
if [ "${UPGRADE}" = "true" ] && [ ! -f "${UNIT_DIR}/${SERVICE}.service" ]; then
    exit 0
fi

PREBUILT="${PREBUILT:-${PACKAGE_DIR}}"
if [ ! -x "${PREBUILT}/bin/GUPPatchingService" ]; then
    echo "ERROR: ${PREBUILT}/bin/GUPPatchingService is not there: install the package gucef-patching, or give the built files with --prebuilt DIR."
    exit 1
fi
KEY_FILE="${KEY_FILE:-${PREBUILT}/release-key.pub}"
[ -f "${CONFIG_DIR}/install.env" ] && . "${CONFIG_DIR}/install.env"
# shellcheck disable=SC1091
. "${SCRIPT_DIR}/settings.sh" || exit 1
# shellcheck disable=SC1091
. "${K3S_DIR}/host-node/update-coexistence.sh" || exit 1

install -d -m 755 "${INSTALL_ROOT}" "${CONFIG_DIR}"
install -d -m 700 "${STATE_DIR}" "${STATE_DIR}/credentials"
install -d -m 755 "${STATE_DIR}/logs"

# ---------------------------------------------------------------------------
# The files: a version of the package layout, switched in with a link
# ---------------------------------------------------------------------------
STAGE="$(mktemp -d "${INSTALL_ROOT}/.stage.XXXXXX")"
trap 'rm -rf "${STAGE}"' EXIT
cp -a "${PREBUILT}/." "${STAGE}/" || exit 1
# the key of the package is its own file, kept in the settings directory, not part of the version
rm -f "${STAGE}/release-key.pub"
chmod -R a+rX,go-w "${STAGE}"
VERSION="$(cd "${STAGE}" && find . -type f -print0 | sort -z | xargs -0 sha256sum | sha256sum | cut -c1-12)"
gucef_update_lock "${INSTALL_ROOT}" "gup-patching" || exit 1
CURRENT_VERSION="$(basename "$(readlink "${INSTALL_ROOT}/current" 2>/dev/null)")"
if [ "${VERSION}" = "${CURRENT_VERSION}" ]; then
    echo "Version ${VERSION} is installed already."
elif [ -d "${INSTALL_ROOT}/current" ] && [ ! -L "${INSTALL_ROOT}/current" ]; then
    # the update service has replaced its own install: that is newer than a package unless the operator says otherwise
    echo "The update service runs a release of its own in ${INSTALL_ROOT}/current: the package is not installed over it."
    VERSION="${CURRENT_VERSION}"
else
    gucef_make_room_for_link "${INSTALL_ROOT}" || exit 1
    mv "${STAGE}" "${INSTALL_ROOT}/${VERSION}"
    trap - EXIT
    ln -sfn "${VERSION}" "${INSTALL_ROOT}/current.new"
    mv -T "${INSTALL_ROOT}/current.new" "${INSTALL_ROOT}/current"
    echo "Installed version ${VERSION} in ${INSTALL_ROOT}/${VERSION}"
    gucef_prune_versions "${INSTALL_ROOT}" "${KEEP_VERSIONS}" "${VERSION}"
fi
rm -rf "${STAGE}" 2> /dev/null

# ---------------------------------------------------------------------------
# The key the releases are checked against, and the settings
# ---------------------------------------------------------------------------
KEYS_FILE="${CONFIG_DIR}/release-keys.txt"
KEY_PROBLEM=""
if [ -s "${KEY_FILE}" ] && grep -qE '^[0-9a-fA-F]{64}$' "${KEY_FILE}"; then
    NEW_KEYS="# the public key of the releases of this lab (the file release-key.pub of the install medium)
$(grep -E '^[0-9a-fA-F]{64}$' "${KEY_FILE}" | tr 'A-F' 'a-f')"
    # a key that is there is kept and the new one is added: a key that was rotated in stays trusted until it is removed here
    if [ -f "${KEYS_FILE}" ]; then
        MERGED="$(cat "${KEYS_FILE}"; grep -E '^[0-9a-f]{64}$' <<< "${NEW_KEYS}")"
        MERGED="$(grep -v '^$' <<< "${MERGED}" | awk '!seen[$0]++')"
        [ "$(cat "${KEYS_FILE}")" != "${MERGED}" ] && echo "${MERGED}" > "${KEYS_FILE}"
    else
        echo "${NEW_KEYS}" > "${KEYS_FILE}"
    fi
    chmod 644 "${KEYS_FILE}"
elif [ ! -s "${KEYS_FILE}" ]; then
    KEY_PROBLEM="there is no public key of the releases (${KEY_FILE}): the medium was made without --release-key"
fi

SETTINGS_FILE="${CONFIG_DIR}/GUPPatchingService.json"
if [ ! -f "${SETTINGS_FILE}" ] || [ "${REGENERATE}" = "true" ]; then
    NEW_SETTINGS="$(gup_generate_settings)" || exit 1
    if [ -f "${SETTINGS_FILE}" ] && command -v python3 > /dev/null 2>&1; then
        # the pairing with the hub is in the section Hub: it stays
        NEW_SETTINGS="$(python3 -c '
import json, sys
old = json.load(open(sys.argv[1])); new = json.loads(sys.stdin.read())
hub = old.get("GUPPatchingService", {}).get("Hub")
if hub: new["GUPPatchingService"]["Hub"] = hub
print(json.dumps(new, indent=4))' "${SETTINGS_FILE}" <<< "${NEW_SETTINGS}")" || exit 1
        cp -p "${SETTINGS_FILE}" "${SETTINGS_FILE}.old"
    fi
    echo "${NEW_SETTINGS}" > "${SETTINGS_FILE}"
    chmod 644 "${SETTINGS_FILE}"
    echo "Settings: ${SETTINGS_FILE}"
fi

# ---------------------------------------------------------------------------
# The service
# ---------------------------------------------------------------------------
UNIT="$(cat <<UNITEOF
[Unit]
Description=GUCEF update service: updates the lab products from signed releases
After=network-online.target
Wants=network-online.target

[Service]
Type=simple
ExecStart=${INSTALL_ROOT}/current/bin/GUPPatchingService --console configPath=${SETTINGS_FILE}
Restart=on-failure
RestartSec=10
KillSignal=SIGTERM
TimeoutStopSec=90

[Install]
WantedBy=multi-user.target
UNITEOF
)"
UNIT_CHANGED=false
if [ "$(cat "${UNIT_DIR}/${SERVICE}.service" 2>/dev/null)" != "${UNIT}" ]; then
    echo "${UNIT}" > "${UNIT_DIR}/${SERVICE}.service"
    systemctl daemon-reload
    UNIT_CHANGED=true
fi
ln -sf "${INSTALL_ROOT}/current/bin/GUPPatchingService" /usr/local/bin/GUPPatchingService 2> /dev/null

if [ -n "${KEY_PROBLEM}" ]; then
    echo "NOTE: ${KEY_PROBLEM}."
    echo "      The service is not started until ${KEYS_FILE} holds the public key of the releases (the file of PatchSetGenerator keygen, .pub)."
    exit 0
fi
systemctl enable --quiet "${SERVICE}.service"
if [ "${NO_START}" = "true" ]; then
    exit 0
fi
if ! systemctl is-active --quiet "${SERVICE}.service"; then
    systemctl start "${SERVICE}.service"
elif [ "${VERSION}" != "${CURRENT_VERSION}" ] || [ "${UNIT_CHANGED}" = "true" ] || [ "${REGENERATE}" = "true" ]; then
    systemctl restart "${SERVICE}.service"
fi
sleep 2
if ! systemctl is-active --quiet "${SERVICE}.service"; then
    echo "ERROR: ${SERVICE} does not run. See: journalctl -u ${SERVICE} -n 50"
    exit 1
fi
echo "gup-patching ${VERSION:-(its own release)} runs: it updates the lab products installed here, and itself, from the hub of the lab."

# the hub of the lab is on this machine: its own update service is paired with it right here
[ -x "${SCRIPT_DIR}/enroll-local.sh" ] && "${SCRIPT_DIR}/enroll-local.sh" --quiet-when-not-a-hub
exit 0
