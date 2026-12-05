#!/bin/bash
# Helper functions shared by the Home Assistant scripts. Sourced, not executed.
# Expects SCRIPT_DIR to be set by the caller.

KUBECONFIG_PATH="${KUBECONFIG_PATH:-/etc/rancher/k3s/k3s.yaml}"
KC="kubectl --kubeconfig ${KUBECONFIG_PATH}"
NAMESPACE="homeassistant"
HA_IMAGE_DEFAULT="ghcr.io/home-assistant/home-assistant:2026.12.2"

ha_fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

# The user the files of this installation belong to, also when the script runs under sudo, and their home
ha_local_user()
{
    echo "${SUDO_USER:-$(id -un)}"
}

ha_local_home()
{
    local home=""
    [ -z "${SUDO_USER:-}" ] || home=$(getent passwd "${SUDO_USER}" | cut -d: -f6)
    echo "${home:-${HOME}}"
}

# Defaults, then config.env, then validation.
ha_load_config()
{
    HA_PORT="38123"
    HA_HOST=""
    HA_NODE=""
    HA_OWNER=""
    HA_OWNER_NAME=""
    HA_LOCATION_NAME="Home"
    HA_TIME_ZONE=""
    HA_COUNTRY=""
    HA_CURRENCY=""
    HA_LANGUAGE="en"
    HA_LATITUDE=""
    HA_LONGITUDE=""
    HA_TOKEN_FILE=""
    HA_PVC_SIZE="10Gi"
    HA_STORAGE_CLASS=""
    HA_IMAGE="${HA_IMAGE_DEFAULT}"
    HA_RUSSOUND_HOST=""
    HA_RUSSOUND_PORT="30600"
    HA_RUSSOUND_NAME="Russound"
    HA_RUSSOUND_ZONES=""
    HA_RUSSOUND_SOURCES=""

    if [ -f "${SCRIPT_DIR}/config.env" ]; then
        set -a
        source <(sed 's/\r//' "${SCRIPT_DIR}/config.env")
        set +a
    fi

    if ! [[ "${HA_PORT}" =~ ^[0-9]+$ ]] || [ "${HA_PORT}" -lt 30000 ] || [ "${HA_PORT}" -gt 65535 ]; then
        ha_fail "HA_PORT must be a port from 30000 to 65535, not '${HA_PORT}'."
    fi
    if [ -z "${HA_OWNER}" ]; then
        HA_OWNER=$(ha_local_user | tr '[:upper:]' '[:lower:]' | tr -c 'a-z0-9_\n' '_')
    fi
    [[ "${HA_OWNER}" =~ ^[a-z0-9_.-]+$ ]] || ha_fail "Invalid HA_OWNER '${HA_OWNER}'." "Use lower case letters, digits, dot, dash and underscore."
    [ -n "${HA_OWNER_NAME}" ] || HA_OWNER_NAME="${HA_OWNER}"
    [ -n "${HA_TOKEN_FILE}" ] || HA_TOKEN_FILE="$(ha_local_home)/.config/gucef-k3s/homeassistant.token"
    [[ "${HA_TOKEN_FILE}" = /* ]] || ha_fail "HA_TOKEN_FILE must be an absolute path, not '${HA_TOKEN_FILE}'."
    [[ "${HA_LANGUAGE}" =~ ^[A-Za-z]{2}(-[A-Za-z0-9]+)?$ ]] || ha_fail "Invalid HA_LANGUAGE '${HA_LANGUAGE}'." "A language code such as en or nl."
    [ -z "${HA_COUNTRY}" ] || [[ "${HA_COUNTRY}" =~ ^[A-Z]{2}$ ]] || ha_fail "Invalid HA_COUNTRY '${HA_COUNTRY}'." "A two letter country code such as NL."
    [ -z "${HA_CURRENCY}" ] || [[ "${HA_CURRENCY}" =~ ^[A-Z]{3}$ ]] || ha_fail "Invalid HA_CURRENCY '${HA_CURRENCY}'." "A three letter currency code such as EUR."
    local coordinate
    for coordinate in "${HA_LATITUDE}" "${HA_LONGITUDE}"; do
        [ -z "${coordinate}" ] || [[ "${coordinate}" =~ ^-?[0-9]+(\.[0-9]+)?$ ]] || ha_fail "Invalid coordinate '${coordinate}' (HA_LATITUDE, HA_LONGITUDE)."
    done

    if [ -n "${HA_RUSSOUND_HOST}" ]; then
        [[ "${HA_RUSSOUND_HOST}" =~ ^[A-Za-z0-9.:-]+$ ]] || ha_fail "Invalid HA_RUSSOUND_HOST '${HA_RUSSOUND_HOST}'."
        if ! [[ "${HA_RUSSOUND_PORT}" =~ ^[0-9]+$ ]] || [ "${HA_RUSSOUND_PORT}" -lt 1 ] || [ "${HA_RUSSOUND_PORT}" -gt 65535 ]; then
            ha_fail "Invalid HA_RUSSOUND_PORT '${HA_RUSSOUND_PORT}'."
        fi
    fi
}

# Storage class: HA_STORAGE_CLASS if set, else longhorn-raid when present, else the cluster default.
ha_detect_storage_class()
{
    if [ -n "${HA_STORAGE_CLASS}" ]; then
        ${KC} get storageclass "${HA_STORAGE_CLASS}" >/dev/null 2>&1 \
            || ha_fail "Storage class ${HA_STORAGE_CLASS} (HA_STORAGE_CLASS) does not exist."
        return
    fi
    if ${KC} get storageclass longhorn-raid >/dev/null 2>&1; then
        HA_STORAGE_CLASS="longhorn-raid"
        return
    fi
    HA_STORAGE_CLASS=$(${KC} get storageclass -o jsonpath='{range .items[?(@.metadata.annotations.storageclass\.kubernetes\.io/is-default-class=="true")]}{.metadata.name}{"\n"}{end}' | head -n 1)
    [ -n "${HA_STORAGE_CLASS}" ] || ha_fail "No storage class found." "Set HA_STORAGE_CLASS in config.env."
}

# The node Home Assistant runs on. It uses the network of that node, so its address is the address of the node:
# HA_NODE, else the node it runs on already, else this machine when it is a node, else the first node that is not
# ephemeral. HA_HOST, the address clients use, defaults to the address of that node.
ha_detect_node()
{
    local nodes here
    nodes=$(${KC} get nodes -o jsonpath='{range .items[*]}{.metadata.name}{" "}{.spec.taints[*].key}{"\n"}{end}' 2>/dev/null \
        | awk '$0 !~ /gucef.org\/ephemeral/ {print $1}')
    [ -n "${nodes}" ] || ha_fail "No node without the gucef.org/ephemeral taint found."
    if [ -z "${HA_NODE}" ]; then
        HA_NODE=$(${KC} -n ${NAMESPACE} get deployment homeassistant -o jsonpath='{.spec.template.spec.nodeSelector.kubernetes\.io/hostname}' 2>/dev/null)
    fi
    if [ -z "${HA_NODE}" ]; then
        here=$(hostname | tr '[:upper:]' '[:lower:]')
        HA_NODE=$(echo "${nodes}" | grep -xF -- "${here}" || echo "${nodes}" | head -n 1)
    fi
    HA_NODE_IP=$(${KC} get node "${HA_NODE}" -o jsonpath='{.status.addresses[?(@.type=="InternalIP")].address}' 2>/dev/null | awk '{print $1}')
    [ -n "${HA_NODE_IP}" ] || ha_fail "Could not detect the address of node ${HA_NODE}." "Check HA_NODE in config.env."
    [ -n "${HA_HOST}" ] || HA_HOST="${HA_NODE_IP}"
    [[ "${HA_HOST}" =~ ^[A-Za-z0-9.-]+$ ]] || ha_fail "Invalid HA_HOST '${HA_HOST}'."
}

# Time zone and country: from config.env, else from the settings of this machine
ha_detect_locale()
{
    if [ -z "${HA_TIME_ZONE}" ]; then
        HA_TIME_ZONE=$(timedatectl show -p Timezone --value 2>/dev/null)
        [ -n "${HA_TIME_ZONE}" ] || HA_TIME_ZONE=$(cat /etc/timezone 2>/dev/null)
        [ -n "${HA_TIME_ZONE}" ] || HA_TIME_ZONE=$(readlink -f /etc/localtime 2>/dev/null | sed -n 's|.*/zoneinfo/||p')
        [ -n "${HA_TIME_ZONE}" ] || HA_TIME_ZONE="Etc/UTC"
    fi
    [[ "${HA_TIME_ZONE}" =~ ^[A-Za-z0-9_+/-]+$ ]] || ha_fail "Invalid HA_TIME_ZONE '${HA_TIME_ZONE}'."
    if [ -z "${HA_COUNTRY}" ] && [ -r /usr/share/zoneinfo/zone.tab ]; then
        HA_COUNTRY=$(awk -F'\t' -v zone="${HA_TIME_ZONE}" '$1 !~ /^#/ && $3 == zone {print $1; exit}' /usr/share/zoneinfo/zone.tab)
    fi
}

# A JSON string of the text, which YAML reads as the same string
ha_json_str()
{
    local s="$1"
    shopt -u patsub_replacement 2>/dev/null
    s="${s//\\/\\\\}"
    s="${s//\"/\\\"}"
    s="${s//$'\n'/\\n}"
    s="${s//$'\t'/\\t}"
    s="${s//$'\r'/}"
    printf '"%s"' "${s}"
}

# The entries of a comma separated list, one per line, without surrounding blanks; empty entries are kept
ha_list()
{
    [ -n "$1" ] || return 0
    printf '%s\n' "$1" | tr ',' '\n' | sed -e 's/^[[:space:]]*//' -e 's/[[:space:]]*$//'
}

# The package of the Russound amplifier (integration russound_rnet). The zones of HA_RUSSOUND_ZONES are numbered by
# their position, six per controller, and an empty entry leaves that zone out. The sources of HA_RUSSOUND_SOURCES
# are the inputs of the amplifier in order.
ha_russound_yaml()
{
    local name number=0 zones="${HA_RUSSOUND_ZONES}" sources="${HA_RUSSOUND_SOURCES}" found=false
    [ -n "${zones}" ] || zones="Zone 1,Zone 2,Zone 3,Zone 4,Zone 5,Zone 6"
    [ -n "${sources}" ] || sources="Source 1,Source 2,Source 3,Source 4,Source 5,Source 6"
    printf '# Written by setup.sh from config.env\n'
    printf 'media_player:\n'
    printf '  - platform: russound_rnet\n'
    printf '    host: %s\n' "$(ha_json_str "${HA_RUSSOUND_HOST}")"
    printf '    port: %s\n' "${HA_RUSSOUND_PORT}"
    printf '    name: %s\n' "$(ha_json_str "${HA_RUSSOUND_NAME}")"
    printf '    zones:\n'
    while IFS= read -r name; do
        number=$(( number + 1 ))
        [ -n "${name}" ] || continue
        found=true
        printf '      %d:\n        name: %s\n' "${number}" "$(ha_json_str "${name}")"
    done < <(ha_list "${zones}")
    [ "${found}" = "true" ] || ha_fail "HA_RUSSOUND_ZONES names no zone."
    printf '    sources:\n'
    while IFS= read -r name; do
        # a source without a name keeps its place, so the ones after it stay on their input
        printf '      - name: %s\n' "$(ha_json_str "${name:--}")"
    done < <(ha_list "${sources}")
}

# Writes the files of the ConfigMap homeassistant-config into the directory given
ha_write_config_files()
{
    local dir="$1"
    cp "${SCRIPT_DIR}/container/init.sh" "${SCRIPT_DIR}/container/configuration.yaml" "${dir}/" || return 1
    if [ -n "${HA_RUSSOUND_HOST}" ]; then
        ha_russound_yaml > "${dir}/gucef_russound.yaml" || return 1
    fi
}

# Prints FILE with ${NAME} replaced by the value of variable NAME, for each NAME given.
ha_render()
{
    local file="$1"; shift
    local content name value
    content=$(cat "${file}")
    shopt -u patsub_replacement 2>/dev/null
    for name in "$@"; do
        value="${!name}"
        content="${content//\$\{${name}\}/${value}}"
    done
    printf '%s\n' "${content}"
}

# Value of KEY in the local secrets.env, empty when absent
ha_local_secret()
{
    [ -f "${SCRIPT_DIR}/secrets.env" ] || return 0
    sed 's/\r//' "${SCRIPT_DIR}/secrets.env" | grep -E "^$1=" | tail -n 1 | cut -d= -f2-
}

# Gives a file or directory made under sudo to the user of the installation
ha_give_to_user()
{
    [ "$(id -u)" -eq 0 ] && [ -n "${SUDO_USER:-}" ] && chown "${SUDO_USER}:" "$@"
    return 0
}

# The password of the owner account: the one in secrets.env, else the copy in the home directory, else a new one.
# Both files are readable by their owner only.
ha_ensure_secrets()
{
    local file="${SCRIPT_DIR}/secrets.env" copy_dir copy password
    copy_dir="$(ha_local_home)/.config/gucef-k3s"
    copy="${copy_dir}/homeassistant-secrets.env"
    if [ ! -f "${file}" ] && [ -f "${copy}" ]; then
        ( umask 077; cp "${copy}" "${file}" ) || ha_fail "Could not restore secrets.env from ${copy}."
        echo "Restored secrets.env from ${copy}"
    fi
    if [ -z "$(ha_local_secret HA_OWNER_PASSWORD)" ]; then
        password=$(openssl rand -base64 24 | tr -d '/+=\n' | cut -c1-24)
        [ ${#password} -ge 16 ] || ha_fail "Could not generate a password."
        ( umask 077; printf 'HA_OWNER=%s\nHA_OWNER_PASSWORD=%s\n' "${HA_OWNER}" "${password}" >> "${file}" ) \
            || ha_fail "Could not write ${file}."
        echo "Generated the password of the owner account (secrets.env)"
    fi
    chmod 600 "${file}"
    ha_give_to_user "${file}"
    if ! cmp -s "${file}" "${copy}"; then
        mkdir -p "${copy_dir}" && ( umask 077; cp "${file}" "${copy}" ) || ha_fail "Could not copy secrets.env to ${copy}."
        chmod 600 "${copy}"
        ha_give_to_user "${copy_dir}" "${copy}"
    fi
}

# Writes the access token to HA_TOKEN_FILE, readable by its owner only
ha_write_token()
{
    local dir temp
    dir=$(dirname "${HA_TOKEN_FILE}")
    if [ ! -d "${dir}" ]; then
        ( umask 077; mkdir -p "${dir}" ) || ha_fail "Could not create ${dir}."
        ha_give_to_user "${dir}"
    fi
    temp=$(mktemp "${HA_TOKEN_FILE}.XXXXXX") || ha_fail "Could not write in ${dir}."
    printf '%s\n' "$1" > "${temp}" && chmod 600 "${temp}" && mv -f "${temp}" "${HA_TOKEN_FILE}" \
        || ha_fail "Could not write ${HA_TOKEN_FILE}."
    ha_give_to_user "${HA_TOKEN_FILE}"
}

# Opens the port of Home Assistant and the discovery protocols in the firewall of this machine, for the local
# networks. sudo is used only when the rule is missing: ufw is on or firewalld runs, this machine is the node of
# Home Assistant, and no rule for the port is known. The ufw rules file is read when it is readable; otherwise a
# marker newer than the rules file says the rules were added by an earlier run.
ha_open_firewall()
{
    local rules marker script="${SCRIPT_DIR}/../host-node/open_firewall_ports.sh" firewall=""
    if [ "$(hostname | tr '[:upper:]' '[:lower:]')" != "${HA_NODE,,}" ]; then
        echo "NOTE: Home Assistant runs on ${HA_NODE}. On that machine: sudo env HA_PORT=${HA_PORT} infra/k3s/host-node/open_firewall_ports.sh homeassistant"
        return 0
    fi
    if grep -qs '^ENABLED=yes' "${HA_UFW_CONF:-/etc/ufw/ufw.conf}"; then
        firewall=ufw
    elif systemctl is-active --quiet firewalld 2>/dev/null; then
        firewall=firewalld
    fi
    [ -n "${firewall}" ] || return 0
    rules="${HA_UFW_RULES:-/etc/ufw/user.rules}"
    [ "${firewall}" = "ufw" ] || rules="/etc/firewalld/zones"
    marker="$(ha_local_home)/.cache/gucef-homeassistant/firewall-${HA_PORT}"
    if [ "${firewall}" = "ufw" ] && [ -r "${rules}" ]; then
        grep -q -- "--dport ${HA_PORT} " "${rules}" && grep -q -- "--dport 1900 " "${rules}" && return 0
    elif [ -f "${marker}" ] && [ ! "${rules}" -nt "${marker}" ]; then
        return 0
    fi
    if [ "$(id -u)" -eq 0 ] || sudo -n true 2>/dev/null || [ -t 0 ]; then
        echo "Firewall: opening TCP ${HA_PORT} and device discovery (UDP 5353, 1900) to the local network (sudo)"
        if sudo env "HA_PORT=${HA_PORT}" "${script}" homeassistant; then
            mkdir -p "$(dirname "${marker}")" && touch "${marker}"
            ha_give_to_user "$(dirname "${marker}")" "${marker}"
            return 0
        fi
    fi
    echo "WARNING: the firewall is not open for Home Assistant: sudo env HA_PORT=${HA_PORT} ${script} homeassistant" >&2
}

# Verifies what Home Assistant needs from the machine and the cluster
ha_preflight()
{
    local tool
    for tool in kubectl openssl python3; do
        command -v "${tool}" >/dev/null 2>&1 || ha_fail "${tool} is not installed." "../setup.sh installs kubectl; sudo apt-get install -y openssl python3"
    done
    ${KC} get nodes >/dev/null 2>&1 \
        || ha_fail "Cannot talk to the cluster with ${KUBECONFIG_PATH}." "Is k3s running, and is your user in the k3s-admin group? See ../setup.sh."
}

# Fails when another service of the cluster has the port: with the network of the node, Home Assistant needs it
ha_check_port_free()
{
    local taken
    taken=$(${KC} get svc -A -o jsonpath='{range .items[*]}{.metadata.namespace}{"/"}{.metadata.name}{" "}{.spec.type}{" "}{.spec.ports[*].nodePort}{" "}{.spec.ports[*].port}{"\n"}{end}' \
        | awk -v port="${HA_PORT}" -v own="${NAMESPACE}/homeassistant" '$1 != own { first = ($2 == "NodePort" || $2 == "LoadBalancer") ? 3 : NF + 1; for (i = first; i <= NF; i++) if ($i == port) { print $1; exit } }')
    [ -z "${taken}" ] || ha_fail "Port ${HA_PORT} is used by the service ${taken}." "Set another HA_PORT in config.env."
}
