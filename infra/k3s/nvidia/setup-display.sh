#!/bin/bash
# ---------------------------------------------------------------------------
# Keeps the X server on the NVIDIA GPU that drives the monitors, so that every
# other NVIDIA GPU is left to compute workloads (AI models).
#
# Writes the Xorg configuration file /etc/X11/xorg.conf, which names the display
# GPU and stops Xorg from adding the other GPUs. Takes effect when the display
# manager restarts or after a reboot; running sessions are not touched.
#
# The file is the main configuration file, not a snippet in xorg.conf.d: X
# servers that are started with a configuration file of their own, such as the
# ones of xrdp for remote desktop sessions, read xorg.conf.d as well, and a
# Device section for the nvidia driver there stops them from starting. A snippet
# that an earlier version of this script wrote there is removed. An xorg.conf
# that this script did not write is never changed.
#
# Run by setup-host.sh. Must run as root.
# --check  report what would be changed, change nothing (root not required)
#
# Settings: config.env (see config.env.example)
#   NVIDIA_DISPLAY_GPU  auto (default): the GPU with a connected monitor
#                       a PCI address (0000:68:00.0): that GPU
#                       all: leave Xorg on every GPU (removes what this script wrote)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
XORG_CONF="/etc/X11/xorg.conf"
OLD_SNIPPET="/etc/X11/xorg.conf.d/20-gucef-nvidia-display.conf"
MARKER="# Written by GUCEF infra/k3s/nvidia/setup-display.sh"

CHECK_ONLY=false
[ "$1" = "--check" ] && CHECK_ONLY=true

# shellcheck source=node_detect.sh
. "${SCRIPT_DIR}/node_detect.sh"

if [ -f "${SCRIPT_DIR}/config.env" ]; then
    # shellcheck disable=SC1091
    . "${SCRIPT_DIR}/config.env"
fi
NVIDIA_DISPLAY_GPU="${NVIDIA_DISPLAY_GPU:-auto}"

if [ "${CHECK_ONLY}" != "true" ] && [ "$(id -u)" -ne 0 ]; then
    echo "ERROR: must run as root (use sudo)."
    exit 1
fi

if ! command -v Xorg > /dev/null 2>&1 && [ ! -d /usr/lib/xorg ]; then
    echo "Display: no X server installed, all GPUs are free for compute."
    exit 0
fi

# whether the main configuration file is one that this script wrote
written_by_us() { [ -f "${XORG_CONF}" ] && grep -qxF "${MARKER}" "${XORG_CONF}"; }

# remove_file FILE
remove_file() {
    if [ "${CHECK_ONLY}" = "true" ]; then
        echo "CHECK: would remove $1"
    else
        rm -f "$1"
        echo "Removed $1."
    fi
}

if [ "${NVIDIA_DISPLAY_GPU}" = "all" ]; then
    written_by_us && remove_file "${XORG_CONF}"
    [ -f "${OLD_SNIPPET}" ] && remove_file "${OLD_SNIPPET}"
    echo "Display: Xorg uses every GPU after a restart of the display manager."
    exit 0
fi

mapfile -t NVIDIA_GPUS < <(gucef_nvidia_pci_addresses)
if [ "${#NVIDIA_GPUS[@]}" -lt 2 ]; then
    echo "Display: fewer than two NVIDIA GPUs, nothing to separate."
    exit 0
fi

if [ "${NVIDIA_DISPLAY_GPU}" = "auto" ]; then
    mapfile -t MONITOR_GPUS < <(gucef_nvidia_pci_addresses_with_monitor)
    if [ "${#MONITOR_GPUS[@]}" -eq 0 ]; then
        echo "Display: no monitor detected on an NVIDIA GPU (switched off?). Xorg configuration left as it is."
        echo "         Set NVIDIA_DISPLAY_GPU in ${SCRIPT_DIR}/config.env to choose the display GPU."
        exit 0
    fi
    if [ "${#MONITOR_GPUS[@]}" -gt 1 ]; then
        echo "Display: monitors are connected to several GPUs (${MONITOR_GPUS[*]}). Xorg configuration left as it is."
        echo "         Move the monitors to one GPU, or set NVIDIA_DISPLAY_GPU in ${SCRIPT_DIR}/config.env."
        exit 0
    fi
    DISPLAY_GPU="${MONITOR_GPUS[0]}"
else
    DISPLAY_GPU="$(echo "${NVIDIA_DISPLAY_GPU}" | tr '[:upper:]' '[:lower:]')"
    if ! printf '%s\n' "${NVIDIA_GPUS[@]}" | grep -qx "${DISPLAY_GPU}"; then
        echo "ERROR: NVIDIA_DISPLAY_GPU=${NVIDIA_DISPLAY_GPU} is not an NVIDIA GPU of this machine: ${NVIDIA_GPUS[*]}"
        exit 1
    fi
fi

# PCI address domain:bus:device.function (hexadecimal) to the Xorg BusID (decimal)
IFS=':.' read -r PCI_DOMAIN PCI_BUS PCI_DEVICE PCI_FUNCTION <<< "${DISPLAY_GPU}"
XORG_BUS="$((16#${PCI_BUS}))"
[ "$((16#${PCI_DOMAIN}))" -ne 0 ] && XORG_BUS="${XORG_BUS}@$((16#${PCI_DOMAIN}))"
XORG_BUS_ID="PCI:${XORG_BUS}:$((16#${PCI_DEVICE})):$((16#${PCI_FUNCTION}))"

CONTENT="${MARKER}
# Xorg uses only the GPU with the monitors (${DISPLAY_GPU}); the other GPUs are for compute.
Section \"ServerFlags\"
    Option \"AutoAddGPU\" \"false\"
    Option \"AutoBindGPU\" \"false\"
EndSection

Section \"Device\"
    Identifier \"gucef-display-gpu\"
    Driver \"nvidia\"
    BusID \"${XORG_BUS_ID}\"
EndSection"

echo "Display: Xorg on ${DISPLAY_GPU} (${XORG_BUS_ID}); compute only: $(printf '%s\n' "${NVIDIA_GPUS[@]}" | grep -vx "${DISPLAY_GPU}" | tr '\n' ' ')"
if [ -f "${XORG_CONF}" ] && ! written_by_us; then
    echo "Display: ${XORG_CONF} exists and was not written by this script. Nothing changed."
    echo "         Add the display GPU to it yourself: a Device section with Driver \"nvidia\" and BusID \"${XORG_BUS_ID}\"."
    exit 0
fi
# the snippet of an earlier version stops remote desktop X servers from starting
[ -f "${OLD_SNIPPET}" ] && remove_file "${OLD_SNIPPET}"
if [ -f "${XORG_CONF}" ] && [ "$(cat "${XORG_CONF}")" = "${CONTENT}" ]; then
    echo "Display: ${XORG_CONF} is up to date."
    exit 0
fi
if [ "${CHECK_ONLY}" = "true" ]; then
    echo "CHECK: would write ${XORG_CONF}:"
    echo "${CONTENT}" | sed 's/^/         /'
    exit 0
fi
echo "${CONTENT}" > "${XORG_CONF}"
echo "Wrote ${XORG_CONF}. It takes effect after a reboot, or after restarting the display manager"
echo "(that ends the local desktop session). To undo: remove the file."
