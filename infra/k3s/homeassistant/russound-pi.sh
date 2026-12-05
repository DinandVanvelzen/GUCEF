#!/bin/bash
# ---------------------------------------------------------------------------
# Run on a Raspberry Pi (or any Debian based machine) that has a serial adapter to
# a Russound amplifier: makes the serial port reachable over TCP with ser2net, for
# the russound_rnet integration of Home Assistant. Idempotent; sudo is used only
# for what is missing.
#
#   bash russound-pi.sh [--device /dev/ttyUSB0] [--port 30600]
#
#   --device   the serial port; default: the only USB serial adapter there is
#   --port     the TCP port, 30000 or higher (default 30600)
#
# The serial settings are those of Russound RNET: 19200 baud, 8 data bits, no
# parity, 1 stop bit, no flow control. The TCP port has no password: whoever can
# reach it controls the amplifier. ufw, when active, is opened for the local
# network only. ser2net serves this one port; a configuration of ser2net that this
# script did not write is saved next to it with the suffix .orig.
#
# Ends by asking the amplifier for the state of its first zone and says whether it
# answered.
# ---------------------------------------------------------------------------

PORT=30600
DEVICE=""
MARKER="# Written by russound-pi.sh"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

while [ $# -gt 0 ]; do
    case "$1" in
        --device) [ -n "$2" ] || fail "--device needs a path."; DEVICE="$2"; shift 2 ;;
        --port) [ -n "$2" ] || fail "--port needs a number."; PORT="$2"; shift 2 ;;
        *) echo "Usage: $0 [--device <path>] [--port <port>]"; exit 1 ;;
    esac
done
if ! [[ "${PORT}" =~ ^[0-9]+$ ]] || [ "${PORT}" -lt 30000 ] || [ "${PORT}" -gt 65535 ]; then
    fail "The port must be from 30000 to 65535, not '${PORT}'."
fi

SUDO=""
[ "$(id -u)" -eq 0 ] || SUDO="sudo"

# The serial port: the name under /dev/serial/by-id stays the same across reboots and replugging.
if [ -z "${DEVICE}" ]; then
    FOUND=()
    for path in /dev/serial/by-id/*; do
        [ -e "${path}" ] && FOUND+=("${path}")
    done
    if [ ${#FOUND[@]} -eq 0 ]; then
        for path in /dev/ttyUSB* /dev/ttyACM*; do
            [ -e "${path}" ] && FOUND+=("${path}")
        done
    fi
    [ ${#FOUND[@]} -gt 0 ] || fail "No USB serial adapter found." "Plug it in and run this again, or name the port with --device."
    [ ${#FOUND[@]} -eq 1 ] || fail "More than one serial adapter: ${FOUND[*]}" "Name the one of the amplifier with --device."
    DEVICE="${FOUND[0]}"
fi
[ -e "${DEVICE}" ] || fail "${DEVICE} does not exist."
[[ "${DEVICE}" =~ ^/[A-Za-z0-9._:+/-]+$ ]] || fail "Unexpected characters in the device path '${DEVICE}'."
echo "Serial port: ${DEVICE}"

# ser2net
find_ser2net()
{
    command -v ser2net 2>/dev/null && return
    [ -x /usr/sbin/ser2net ] && echo /usr/sbin/ser2net
}
SER2NET="$(find_ser2net)"
if [ -z "${SER2NET}" ]; then
    command -v apt-get >/dev/null 2>&1 || fail "ser2net is not installed and there is no apt-get." "Install ser2net and run this again."
    echo "Installing ser2net..."
    { ${SUDO} apt-get update && ${SUDO} apt-get install -y ser2net; } || fail "ser2net could not be installed."
    SER2NET="$(find_ser2net)"
    [ -n "${SER2NET}" ] || fail "ser2net was installed but cannot be found."
fi

# ser2net 4 reads YAML, ser2net 3 reads lines of port:state:timeout:device:options
VERSION="$("${SER2NET}" -v 2>&1 | sed -n 's/.*version \([0-9][0-9]*\)\..*/\1/p' | head -n 1)"
[ -n "${VERSION}" ] || fail "Could not read the version of ser2net."
WORK="$(mktemp)"
trap 'rm -f "${WORK:?}"' EXIT
if [ "${VERSION}" -ge 4 ]; then
    CONFIG="${SER2NET_CONFIG_DIR:-/etc}/ser2net.yaml"
    cat > "${WORK}" <<EOT
%YAML 1.1
---
${MARKER}
connection: &russound
    accepter: tcp,${PORT}
    enable: on
    connector: serialdev,${DEVICE},19200n81,local
    options:
      kickolduser: true
EOT
else
    CONFIG="${SER2NET_CONFIG_DIR:-/etc}/ser2net.conf"
    cat > "${WORK}" <<EOT
${MARKER}
${PORT}:raw:0:${DEVICE}:19200 8DATABITS NONE 1STOPBIT -XONXOFF -RTSCTS LOCAL kickolduser
EOT
fi
chmod 644 "${WORK}"

CHANGED=false
if ! cmp -s "${WORK}" "${CONFIG}"; then
    if [ -f "${CONFIG}" ] && [ ! -f "${CONFIG}.orig" ] && ! grep -qF "${MARKER}" "${CONFIG}"; then
        ${SUDO} cp -p "${CONFIG}" "${CONFIG}.orig" || fail "Could not save ${CONFIG}."
        echo "Saved the previous configuration as ${CONFIG}.orig"
    fi
    ${SUDO} install -m 644 "${WORK}" "${CONFIG}" || fail "Could not write ${CONFIG}."
    echo "Wrote ${CONFIG}"
    CHANGED=true
fi

if command -v systemctl >/dev/null 2>&1 && [ -d /run/systemd/system ]; then
    if ! systemctl is-enabled --quiet ser2net 2>/dev/null; then
        ${SUDO} systemctl enable ser2net || fail "Could not enable ser2net."
    fi
    if [ "${CHANGED}" = "true" ] || ! systemctl is-active --quiet ser2net; then
        ${SUDO} systemctl restart ser2net || fail "ser2net did not start." "Check: journalctl -u ser2net"
    fi
else
    echo "NOTE: no systemd here; start ser2net yourself (${SER2NET} -c ${CONFIG})."
fi

# Firewall: only when ufw is on. The rules file is readable for root only on most machines, so a marker newer
# than the rules file says the rule is there.
if grep -qs '^ENABLED=yes' /etc/ufw/ufw.conf; then
    RULES=/etc/ufw/user.rules
    DONE="${XDG_CACHE_HOME:-${HOME}/.cache}/gucef-russound/ufw-tcp-${PORT}"
    if { [ -r "${RULES}" ] && grep -q -- "--dport ${PORT} " "${RULES}"; } || { [ -f "${DONE}" ] && [ ! "${RULES}" -nt "${DONE}" ]; }; then
        :
    else
        for cidr in $(ip -o -4 addr show scope global | awk '$2 !~ /^(docker|br-|veth|virbr|tailscale)/ {print $4}'); do
            range="$(python3 -c 'import ipaddress,sys; print(ipaddress.ip_interface(sys.argv[1]).network)' "${cidr}")"
            echo "Firewall: letting ${range} reach TCP ${PORT}"
            ${SUDO} ufw allow from "${range}" to any port "${PORT}" proto tcp >/dev/null || fail "Could not open the firewall."
        done
        mkdir -p "$(dirname "${DONE}")" && touch "${DONE}"
    fi
fi

# Ask the amplifier for the state of zone 1 of controller 1, through ser2net
if command -v python3 >/dev/null 2>&1; then
    python3 - "${PORT}" <<'EOT'
import socket, sys, time

request = [0xF0, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x70, 0x01, 0x04, 0x02, 0x00, 0x00, 0x07, 0x00, 0x00]
request += [(sum(request) + len(request)) & 0x7F, 0xF7]
reply = b""
for attempt in range(5):
    try:
        with socket.create_connection(("127.0.0.1", int(sys.argv[1])), timeout=3) as link:
            link.settimeout(1)
            link.sendall(bytes(request))
            try:
                while bytes([0x04, 0x02, 0x00, 0x00, 0x07]) not in reply:
                    data = link.recv(256)
                    if not data:
                        break
                    reply += data
            except socket.timeout:
                pass
        break
    except OSError as error:
        last = error
        time.sleep(1)
else:
    print("WARNING: ser2net does not accept connections on port %s: %s" % (sys.argv[1], last))
    sys.exit(0)

if bytes([0x04, 0x02, 0x00, 0x00, 0x07]) in reply:
    print("The amplifier answers.")
else:
    print("WARNING: the amplifier did not answer (%d bytes received)." % len(reply))
    print("         Check that it has power, that the cable is in its RS-232 port, and try the other")
    print("         kind of cable: straight through or null modem. Then run this again.")
EOT
fi

ADDRESS="$(ip -o -4 route get 1.1.1.1 2>/dev/null | sed -n 's/.* src \([0-9.]*\).*/\1/p')"
echo
echo "Put this in infra/k3s/homeassistant/config.env on the cluster machine, then run its setup.sh:"
echo "  HA_RUSSOUND_HOST=\"${ADDRESS:-<address of this machine>}\""
echo "  HA_RUSSOUND_PORT=\"${PORT}\""
