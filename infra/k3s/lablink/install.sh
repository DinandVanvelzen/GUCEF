#!/bin/bash
# ---------------------------------------------------------------------------
# Builds, tests and installs gucefLabLink on this machine and runs it as the
# systemd service gucef-lablink (see tools/gucefLabLink/README.md):
#
#   - on a k3s server node it announces the cluster on the local network and
#     answers the machines that link to it. Everything the cluster side needs is
#     set up with it: the MCP service of the node (llm/mcp/install.sh), the
#     certificates, lab MCP token and node list of the MCP services, kept
#     current as nodes come and go (llm/mcp/cluster.sh and its timer), and the
#     lab secret, which it shows
#   - on any other machine it finds the cluster, links to it (with the lab
#     secret, or after approval on the cluster), joins it as an ephemeral node
#     (Linux, agent-node/join.sh) and sets up Claude Code of the user for the MCP
#     services of the nodes
#   - both: the ports of the lab are opened in the firewall (ufw, firewalld)
#     for the lab networks (host-node/open_firewall_ports.sh)
#
# Idempotent: a re-run builds what changed, and installs and restarts only when
# the result or the settings differ.
#
# Without a checkout around this script, as in the package gucef-k3s-scripts,
# it installs the built files of the package gucef-lablink
# (/usr/lib/gucef-lablink) instead of building, and its settings are
# /etc/gucef-lablink/settings.env.
#
# The cluster also holds the release repository the nodes update from: --patch-repository
# (LAB_PATCH_REPOSITORY, default /var/lib/gucef-lablink/releases) is made and shared with the
# fleet of update services; update-lab.sh publishes signed releases into it and orders the
# update (see README.md, "Updating the lab"). The update service of this node itself is paired
# with the hub here, as the first node of the fleet.
#
# Usage: sudo ./install.sh [--secret SECRET] [--skip-tests] [--prebuilt DIR] [--upgrade]
#   --secret SECRET  a machine: the lab secret the cluster printed; without it
#                    the machine asks the cluster for access and waits until it
#                    is approved there: sudo gucefLabLink --approve <name>
#   --skip-tests     install without running the tests
#   --prebuilt DIR   install the built files in DIR (bin/, lib/) instead of building
#   --upgrade        only when the service is installed already: install the new
#                    files and keep its settings (used by the package)
# Settings: config.env next to this script (see config.env.example)
# ---------------------------------------------------------------------------

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
K3S_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
GUCEF_ROOT="$(cd "${K3S_DIR}/../.." && pwd)"
STATE_DIR="/var/lib/gucef-lablink"
BUILD_DIR="/var/cache/gucef-lablink/build"   # outside STATE_DIR, which only root can read
INSTALL_ROOT="/opt/gucef-lablink"
CONFIG_DIR="/etc/gucef-lablink"
SERVICE="gucef-lablink"
PACKAGE_DIR="/usr/lib/gucef-lablink"
KEEP_VERSIONS=3

SECRET=""
SKIP_TESTS=false
PREBUILT=""
UPGRADE=false
while [ $# -gt 0 ]; do
    case "$1" in
        --secret) SECRET="$2"; shift ;;
        --skip-tests) SKIP_TESTS=true ;;
        --prebuilt) PREBUILT="$2"; shift ;;
        --upgrade) UPGRADE=true ;;
        *) echo "Unknown option: $1"; exit 1 ;;
    esac
    shift
done

if [ "$(id -u)" -ne 0 ]; then
    echo "ERROR: run with sudo: it installs a systemd service."
    exit 1
fi
if [ "${UPGRADE}" = "true" ] && { [ ! -f "/etc/systemd/system/${SERVICE}.service" ] || [ ! -f "${CONFIG_DIR}/args.env" ]; }; then
    exit 0
fi
BUILD_USER="${SUDO_USER:-root}"
as_builder() { if [ "${BUILD_USER}" = "root" ]; then "$@"; else sudo -u "${BUILD_USER}" -H "$@"; fi; }

SETTINGS_FILE="${SCRIPT_DIR}/config.env"
if [ ! -d "${GUCEF_ROOT}/projects/CMake/targets/GUCEF_exe_gucefLabLink_TestApp" ]; then
    PREBUILT="${PREBUILT:-${PACKAGE_DIR}}"
    SETTINGS_FILE="${CONFIG_DIR}/settings.env"
fi
if [ -n "${PREBUILT}" ] && [ ! -x "${PREBUILT}/bin/gucefLabLink" ]; then
    echo "ERROR: ${PREBUILT}/bin/gucefLabLink is not there: install the package gucef-lablink, or run this from a checkout."
    exit 1
fi
if [ ! -f "${SETTINGS_FILE}" ]; then
    install -d -m 755 "$(dirname "${SETTINGS_FILE}")"
    cp "${SCRIPT_DIR}/config.env.example" "${SETTINGS_FILE}"
    [ "${BUILD_USER}" != "root" ] && [ -z "${PREBUILT}" ] && chown "${BUILD_USER}" "${SETTINGS_FILE}"
    echo "Created ${SETTINGS_FILE} (all settings commented out, defaults apply)."
fi
# shellcheck disable=SC1090
. "${SETTINGS_FILE}"

ROLE="${LAB_ROLE:-}"
# an upgrade keeps the role and the settings the service runs with
[ "${UPGRADE}" = "true" ] && ROLE="$(sed -n 's/.*--role \([a-z]*\).*/\1/p' "${CONFIG_DIR}/args.env")"
if [ -z "${ROLE}" ]; then
    if [ -f /etc/systemd/system/k3s.service ]; then ROLE="cluster"; else ROLE="machine"; fi
fi
# the networks of this machine, when no ranges are given
if [ -z "${LAB_ALLOW}" ]; then
    # not the networks of containers, the cluster and virtual machines
    LAB_ALLOW="$(ip -o -4 addr show scope global 2>/dev/null | awk '$2 !~ /^(docker|br-|cni|flannel|veth|virbr|tailscale|lxc|kube)/ {print $4}' | \
        while read -r cidr; do python3 -c 'import ipaddress,sys; print(ipaddress.ip_interface(sys.argv[1]).network)' "${cidr}"; done | \
        sort -u | tr '\n' ' ')"
fi
LAB_JOIN="${LAB_JOIN:-true}"
LAB_PERMANENT="${LAB_PERMANENT:-false}"
# the website of the hub: on by default on the cluster (k3s server) node, off elsewhere; an upgrade keeps what runs
if [ "${UPGRADE}" = "true" ]; then
    LAB_WEB="false"
    grep -qE -- '--web( |"|$)' "${CONFIG_DIR}/args.env" && LAB_WEB="true"
elif [ -z "${LAB_WEB}" ]; then
    LAB_WEB="false"
    [ "${ROLE}" = "cluster" ] && LAB_WEB="true"
fi
LAB_CLAUDE_USER="${LAB_CLAUDE_USER:-${SUDO_USER}}"
[ "${LAB_CLAUDE_USER}" = "root" ] && LAB_CLAUDE_USER=""

# ---------------------------------------------------------------------------
# Firewall, and on a server node the cluster side of the MCP services
# ---------------------------------------------------------------------------
FIREWALL_ROLE="machine"
[ "${ROLE}" = "cluster" ] && FIREWALL_ROLE="cluster"
[ "${ROLE}" != "cluster" ] && [ "${LAB_JOIN}" = "true" ] && FIREWALL_ROLE="node"
"${K3S_DIR}/host-node/open_firewall_ports.sh" "${FIREWALL_ROLE}" ${LAB_ALLOW} || echo "WARNING: the firewall could not be changed; open the ports of the lab by hand."
if [ "${ROLE}" = "cluster" ] && [ "${LAB_WEB}" = "true" ]; then
    "${K3S_DIR}/host-node/open_firewall_ports.sh" web ${LAB_ALLOW} || echo "WARNING: the firewall could not be changed; open 47813/tcp of the website by hand."
fi

MCP_PROBLEM=""
if [ "${ROLE}" = "cluster" ] && [ "${UPGRADE}" != "true" ]; then
    echo ""
    echo "The MCP service of this node"
    if [ -z "${SUDO_USER}" ] || [ "${SUDO_USER}" = "root" ]; then
        MCP_PROBLEM="the MCP service runs as a user: run this with sudo from that user"
    elif ! "${K3S_DIR}/llm/mcp/install.sh" --user "${SUDO_USER}"; then
        MCP_PROBLEM="the MCP service was not installed, see above"
    fi
    echo ""
    echo "The cluster side of the MCP services"
    "${K3S_DIR}/llm/mcp/cluster.sh" || MCP_PROBLEM="${MCP_PROBLEM:+${MCP_PROBLEM}; }llm/mcp/cluster.sh failed, see above"
    echo ""
fi

install -d -m 700 "${STATE_DIR}"
install -d -m 755 "${STATE_DIR}/logs" "${INSTALL_ROOT}" "${CONFIG_DIR}"
STAGE="$(mktemp -d "${INSTALL_ROOT}/.stage.XXXXXX")"
trap 'rm -rf "${STAGE}"' EXIT

if [ -n "${PREBUILT}" ]; then
    cp -a "${PREBUILT}/." "${STAGE}/" || exit 1
    SKIP_TESTS=true
else
    # -----------------------------------------------------------------------
    # Build tools
    # -----------------------------------------------------------------------
    MISSING_PACKAGES=()
    command -v cmake > /dev/null 2>&1 || MISSING_PACKAGES+=(cmake)
    command -v ninja > /dev/null 2>&1 || MISSING_PACKAGES+=(ninja-build)
    command -v g++ > /dev/null 2>&1 || MISSING_PACKAGES+=(build-essential)
    command -v python3 > /dev/null 2>&1 || MISSING_PACKAGES+=(python3)
    command -v strip > /dev/null 2>&1 || MISSING_PACKAGES+=(binutils)
    if [ ${#MISSING_PACKAGES[@]} -gt 0 ]; then
        if command -v apt-get > /dev/null 2>&1; then
            echo "Installing ${MISSING_PACKAGES[*]}"
            apt-get update -q && DEBIAN_FRONTEND=noninteractive apt-get install -y -q "${MISSING_PACKAGES[@]}" || exit 1
        else
            echo "ERROR: install these first: ${MISSING_PACKAGES[*]}"
            exit 1
        fi
    fi

    # -----------------------------------------------------------------------
    # Build
    # -----------------------------------------------------------------------
    install -d -m 755 -o "${BUILD_USER}" "${BUILD_DIR}"
    echo "Building gucefLabLink from ${GUCEF_ROOT}"
    # relocatable: the installed copy finds its libraries next to itself, never in the build tree
    # the generated CMake files of GUCEF ask for CMake 2.6; CMake 4 refuses that without a policy minimum
    PLUGINS="codecspluginMONOCYPHER dstorepluginJSONPARSER tablecodecpluginPARQUET dbpluginVFSTABLES"
    CMAKE_ARGS=(-G Ninja -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DCMAKE_BUILD_WITH_INSTALL_RPATH=ON '-DCMAKE_INSTALL_RPATH=$ORIGIN/../lib')
    # the program and the tests are two projects of GUCEF: the tests compile the sources of the program themselves
    BUILD_OK=false
    if as_builder cmake -S "${GUCEF_ROOT}/projects/CMake/targets/GUCEF_exe_gucefLabLink" -B "${BUILD_DIR}/app" "${CMAKE_ARGS[@]}" \
            > "${STATE_DIR}/logs/build.log" 2>&1 &&
        as_builder cmake --build "${BUILD_DIR}/app" --target gucefLabLink ${PLUGINS} >> "${STATE_DIR}/logs/build.log" 2>&1; then
        BUILD_OK=true
        if [ "${SKIP_TESTS}" != "true" ]; then
            BUILD_OK=false
            as_builder cmake -S "${GUCEF_ROOT}/projects/CMake/targets/GUCEF_exe_gucefLabLink_TestApp" -B "${BUILD_DIR}/test" "${CMAKE_ARGS[@]}" \
                >> "${STATE_DIR}/logs/build.log" 2>&1 &&
            as_builder cmake --build "${BUILD_DIR}/test" --target gucefLabLink_TestApp ${PLUGINS} >> "${STATE_DIR}/logs/build.log" 2>&1 &&
            as_builder cp "${BUILD_DIR}/app/bin/gucefLabLink" "${BUILD_DIR}/test/bin/gucefLabLink" && BUILD_OK=true
        fi
    fi
    if [ "${BUILD_OK}" != "true" ]; then
        grep -E 'error' "${STATE_DIR}/logs/build.log" | head -20
        echo "ERROR: the build failed, see ${STATE_DIR}/logs/build.log. The installed version stays."
        exit 1
    fi
    "${K3S_DIR}/cluster-node-installation-media/stage.sh" \
        --doc "${SCRIPT_DIR}/README.md" --doc "${GUCEF_ROOT}/tools/gucefLabLink/README.md:gucefLabLink.md" \
        "${BUILD_DIR}/app" "${STAGE}" gucefLabLink libcodecspluginMONOCYPHER.so libdstorepluginJSONPARSER.so \
        libtablecodecpluginPARQUET.so libdbpluginVFSTABLES.so || exit 1
fi
chmod -R a+rX,go-w "${STAGE}"
VERSION="$(cd "${STAGE}" && find . -type f -print0 | sort -z | xargs -0 sha256sum | sha256sum | cut -c1-12)"
# the update service (GUPPatchingService) can update this install too: whoever changes it holds the lock, and this
# script keeps it until it ends, restart of the service included (host-node/update-coexistence.sh)
# shellcheck disable=SC1091
. "${K3S_DIR}/host-node/update-coexistence.sh" || exit 1
gucef_update_lock "${INSTALL_ROOT}" "gucef-lablink" || exit 1
# read after the lock: the update service may have changed it while this script built
CURRENT_VERSION="$(basename "$(readlink "${INSTALL_ROOT}/current" 2>/dev/null)")"

if [ "${VERSION}" = "${CURRENT_VERSION}" ]; then
    echo "Version ${VERSION} is installed already."
else
    if [ "${SKIP_TESTS}" != "true" ]; then
        echo "Testing version ${VERSION}"
        if ! ( cd "${BUILD_DIR}/test/bin" && as_builder env GUCEF_CONSOLE_LOGGER=none ./gucefLabLink_TestApp > "${STATE_DIR}/logs/test.log" 2>&1 ); then
            python3 - "${BUILD_DIR}/test/bin/gucefLabLink_TestApp_Results.xml" <<'PYEOF' 2>/dev/null
import sys, xml.etree.ElementTree as ET
for case in ET.parse(sys.argv[1]).getroot().iter("testcase"):
    for result in case:
        if result.tag == "failure":
            print("  failed: " + case.get("name", ""))
PYEOF
            echo "ERROR: the tests failed, see ${STATE_DIR}/logs/test.log. The installed version stays."
            exit 1
        fi
        echo "Tests passed."
    fi
    gucef_make_room_for_link "${INSTALL_ROOT}" || exit 1
    mv "${STAGE}" "${INSTALL_ROOT}/${VERSION}"
    trap - EXIT
    ln -sfn "${VERSION}" "${INSTALL_ROOT}/current.new"
    mv -T "${INSTALL_ROOT}/current.new" "${INSTALL_ROOT}/current"
    echo "Installed version ${VERSION} in ${INSTALL_ROOT}/${VERSION}"
    gucef_prune_versions "${INSTALL_ROOT}" "${KEEP_VERSIONS}" "${VERSION}"
fi
ln -sf "${INSTALL_ROOT}/current/bin/gucefLabLink" /usr/local/bin/gucefLabLink

# ---------------------------------------------------------------------------
# The lab secret
# ---------------------------------------------------------------------------
LABLINK="${INSTALL_ROOT}/current/bin/gucefLabLink"
SECRET_SHOWN=""
if [ "${UPGRADE}" = "true" ]; then
    :
elif [ "${ROLE}" = "cluster" ]; then
    "${LABLINK}" --state-dir "${STATE_DIR}" --init > /dev/null 2>&1
    SECRET_SHOWN="$(tr -d '[:space:]' < "${STATE_DIR}/secret" 2>/dev/null)"
elif [ -n "${SECRET}" ]; then
    # the log of the program is shown only when it fails
    if ! SET_OUTPUT="$("${LABLINK}" --state-dir "${STATE_DIR}" --set-secret "${SECRET}" 2>&1)"; then
        echo "${SET_OUTPUT}" | grep -E "ERROR|gucefLabLink:" | tail -5
        echo "ERROR: the lab secret could not be stored."
        exit 1
    fi
fi

# ---------------------------------------------------------------------------
# The website of the hub: the first user, an administrator with a password made here and shown once at the end
# ---------------------------------------------------------------------------
WEB_ADMIN_PASSWORD=""
if [ "${UPGRADE}" != "true" ] && [ "${ROLE}" = "cluster" ] && [ "${LAB_WEB}" = "true" ] && [ ! -s "${STATE_DIR}/users" ]; then
    CANDIDATE="$(head -c 48 /dev/urandom | base64 | tr -d '/+=\n' | cut -c1-24)"
    if printf '%s\n' "${CANDIDATE}" | "${LABLINK}" --state-dir "${STATE_DIR}" --add-user admin --role admin > /dev/null 2>&1; then
        WEB_ADMIN_PASSWORD="${CANDIDATE}"
    else
        echo "WARNING: the first user of the website could not be made: sudo gucefLabLink --add-user NAME --role admin"
    fi
fi

# ---------------------------------------------------------------------------
# Service
# ---------------------------------------------------------------------------
ARGS="--role ${ROLE} --state-dir ${STATE_DIR}"
for range in ${LAB_ALLOW}; do ARGS="${ARGS} --allow ${range}"; done
[ "${LAB_MDNS:-true}" = "true" ] || ARGS="${ARGS} --no-mdns"
[ "${LAB_BROADCAST:-true}" = "true" ] || ARGS="${ARGS} --no-broadcast"
if [ "${ROLE}" = "cluster" ]; then
    ARGS="${ARGS} --cluster-name ${LAB_CLUSTER_NAME:-$(uname -n | tr '[:upper:]' '[:lower:]')}"
    ARGS="${ARGS} --join-command ${K3S_DIR}/agent-node/join-command.sh"
    if [ "${LAB_WEB}" = "true" ]; then
        ARGS="${ARGS} --web"
        [ "${LAB_WEB_PLAIN_HTTP:-false}" = "true" ] && ARGS="${ARGS} --web-allow-plain-http"
    fi
    # the release repository the fleet of update services reads: a directory of signed releases (update-lab.sh publish)
    LAB_PATCH_REPOSITORY="${LAB_PATCH_REPOSITORY:-${STATE_DIR}/releases}"
    if [ "${LAB_PATCH_REPOSITORY}" != "none" ]; then
        install -d -m 755 "${LAB_PATCH_REPOSITORY}"
        ARGS="${ARGS} --patch-repository ${LAB_PATCH_REPOSITORY}"
    fi
    # the CI configuration the hub hands to approved machines (tools/gucefLabLink/README.md, CI configuration)
    [ -n "${LAB_CI_REGISTRY:-}" ] && ARGS="${ARGS} --ci-registry ${LAB_CI_REGISTRY}"
    [ -n "${LAB_CI_GATEWAY_URL:-}" ] && ARGS="${ARGS} --ci-gateway-url ${LAB_CI_GATEWAY_URL}"
    [ -n "${LAB_CI_GATEWAY_TOKENS:-}" ] && ARGS="${ARGS} --ci-gateway-tokens ${LAB_CI_GATEWAY_TOKENS}"
    [ -n "${LAB_CI_GATEWAY_USER:-}" ] && ARGS="${ARGS} --ci-gateway-user ${LAB_CI_GATEWAY_USER}"
    # the machines whose gateway token may also deploy (names or machine ids, comma separated, no spaces)
    LAB_CI_DEPLOY_MACHINES="$(printf '%s' "${LAB_CI_DEPLOY_MACHINES:-}" | tr -d '[:space:]')"
    [ -n "${LAB_CI_DEPLOY_MACHINES}" ] && ARGS="${ARGS} --ci-deploy-machines ${LAB_CI_DEPLOY_MACHINES}"
    # the CI solutions whose build runners approved machines set up by themselves (RunnerConfig): LAB_RUNNERS is a list of names
    # (forgejo, jenkins, ...); per name NAME: LAB_RUNNER_<NAME>_URL, _TOKEN_FILE and _LABELS (comma separated; {os} and {arch} become
    # the operating system and architecture a machine says it has). Every approved machine may ask for it; _MACHINES (names or machine
    # ids), _OS and _ARCH (comma separated) limit it. The token of forgejo is the one of the runners of the cluster
    for RUNNER_NAME in ${LAB_RUNNERS:-}; do
        RUNNER_KEY="$(printf '%s' "${RUNNER_NAME}" | tr '[:lower:]-' '[:upper:]_')"
        eval "RUNNER_URL=\"\${LAB_RUNNER_${RUNNER_KEY}_URL:-}\" RUNNER_TOKEN_FILE=\"\${LAB_RUNNER_${RUNNER_KEY}_TOKEN_FILE:-}\" RUNNER_LABELS=\"\${LAB_RUNNER_${RUNNER_KEY}_LABELS:-}\" RUNNER_MACHINES=\"\${LAB_RUNNER_${RUNNER_KEY}_MACHINES:-}\" RUNNER_OS=\"\${LAB_RUNNER_${RUNNER_KEY}_OS:-}\" RUNNER_ARCH=\"\${LAB_RUNNER_${RUNNER_KEY}_ARCH:-}\""
        RUNNER_MACHINES="$(printf '%s' "${RUNNER_MACHINES}" | tr -d '[:space:]' | tr ',' ';')"
        RUNNER_OS="$(printf '%s' "${RUNNER_OS}" | tr -d '[:space:]' | tr ',' ';')"
        RUNNER_ARCH="$(printf '%s' "${RUNNER_ARCH}" | tr -d '[:space:]' | tr ',' ';')"
        RUNNER_LABELS="$(printf '%s' "${RUNNER_LABELS}" | tr -d '[:space:]' | tr ',' ';')"
        if [ "${RUNNER_NAME}" = "forgejo" ]; then
            if [ -z "${RUNNER_URL}" ] && [ -f "${K3S_DIR}/forgejo/config.env" ]; then
                RUNNER_HOST="$(sed 's/\r//' "${K3S_DIR}/forgejo/config.env" | sed -n 's/^FORGEJO_HOST=//p' | tail -n 1 | tr -d '"')"
                RUNNER_PORT="$(sed 's/\r//' "${K3S_DIR}/forgejo/config.env" | sed -n 's/^FORGEJO_HTTP_PORT=//p' | tail -n 1 | tr -d '"')"
                [ -n "${RUNNER_HOST}" ] && RUNNER_URL="http://${RUNNER_HOST}:${RUNNER_PORT:-32001}"
            fi
            [ -n "${RUNNER_LABELS}" ] || RUNNER_LABELS="gucef-{os}:host;gucef-{os}-{arch}:host"
            if [ -z "${RUNNER_TOKEN_FILE}" ]; then
                RUNNER_TOKEN_FILE="${STATE_DIR}/runner/forgejo-registration-token"
                if command -v kubectl > /dev/null 2>&1; then
                    # the secret the runners of the cluster use, written to the file the hub reads (when it differs)
                    KC="kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml"
                    TOKEN="$(${KC} -n forgejo get secret forgejo-runner-registration -o jsonpath='{.data.token}' 2> /dev/null | base64 -d 2> /dev/null | tr -d '\r\n ')"
                    if [ -z "${TOKEN}" ]; then
                        # none yet: make it the way runner/setup.sh does, so that the runners of the cluster use the same one
                        TOKEN="$(${KC} -n forgejo exec deploy/forgejo -c forgejo -- forgejo actions generate-runner-token 2> /dev/null | tail -n 1 | tr -d '\r\n ')"
                        [ -n "${TOKEN}" ] && ${KC} -n forgejo create secret generic forgejo-runner-registration --from-literal=token="${TOKEN}" > /dev/null 2>&1
                    fi
                    if [ -n "${TOKEN}" ]; then
                        install -d -m 700 "$(dirname "${RUNNER_TOKEN_FILE}")"
                        if [ "$(cat "${RUNNER_TOKEN_FILE}" 2> /dev/null)" != "${TOKEN}" ]; then
                            ( umask 077; printf '%s\n' "${TOKEN}" > "${RUNNER_TOKEN_FILE}" )
                        fi
                        chmod 600 "${RUNNER_TOKEN_FILE}"
                    else
                        echo "NOTE: the registration token of the Forgejo runners could not be read or made (is Forgejo installed? infra/k3s/forgejo/setup.sh). Put it in ${RUNNER_TOKEN_FILE} (mode 600) or set LAB_RUNNER_FORGEJO_TOKEN_FILE."
                    fi
                fi
            fi
        fi
        if [ -z "${RUNNER_URL}" ] || [ -z "${RUNNER_TOKEN_FILE}" ] || [ -z "${RUNNER_LABELS}" ]; then
            echo "NOTE: the runner ${RUNNER_NAME} of LAB_RUNNERS needs LAB_RUNNER_${RUNNER_KEY}_URL, _TOKEN_FILE and _LABELS: it is not handed out."
        else
            ARGS="${ARGS} --runner name=${RUNNER_NAME},url=${RUNNER_URL},token-file=${RUNNER_TOKEN_FILE},labels=${RUNNER_LABELS}"
            [ -n "${RUNNER_MACHINES}" ] && ARGS="${ARGS},machines=${RUNNER_MACHINES}"
            [ -n "${RUNNER_OS}" ] && ARGS="${ARGS},os=${RUNNER_OS}"
            [ -n "${RUNNER_ARCH}" ] && ARGS="${ARGS},arch=${RUNNER_ARCH}"
        fi
    done
else
    [ "${LAB_JOIN}" = "true" ] && ARGS="${ARGS} --join-script ${K3S_DIR}/agent-node/join.sh"
    [ "${LAB_PERMANENT}" = "true" ] && ARGS="${ARGS} --permanent"
    if [ -n "${LAB_CLAUDE_USER}" ]; then
        ARGS="${ARGS} --claude-user ${LAB_CLAUDE_USER} --local-node $(uname -n | tr '[:upper:]' '[:lower:]')"
    fi
    [ "${LAB_CI:-true}" = "true" ] || ARGS="${ARGS} --no-ci"
    [ "${LAB_RUNNER:-true}" = "true" ] || ARGS="${ARGS} --no-runner"
    [ "${LAB_LLM_SERVERS:-true}" = "true" ] || ARGS="${ARGS} --no-llm"
fi

CONFIG_CHANGED=false
NEW_CONFIG="LABLINK_ARGS=\"${ARGS}\""
[ "${UPGRADE}" = "true" ] && NEW_CONFIG="$(cat "${CONFIG_DIR}/args.env")"
if [ "$(cat "${CONFIG_DIR}/args.env" 2>/dev/null)" != "${NEW_CONFIG}" ]; then
    echo "${NEW_CONFIG}" > "${CONFIG_DIR}/args.env"
    CONFIG_CHANGED=true
fi

UNIT="$(cat <<EOF
[Unit]
Description=GUCEF lab link: the cluster announces itself, machines of the home network link to it
After=network-online.target
Wants=network-online.target

[Service]
EnvironmentFile=${CONFIG_DIR}/args.env
ExecStart=${INSTALL_ROOT}/current/bin/gucefLabLink \$LABLINK_ARGS
Restart=on-failure
RestartSec=10
KillSignal=SIGTERM
TimeoutStopSec=30

[Install]
WantedBy=multi-user.target
EOF
)"
UNIT_CHANGED=false
if [ "$(cat "/etc/systemd/system/${SERVICE}.service" 2>/dev/null)" != "${UNIT}" ]; then
    echo "${UNIT}" > "/etc/systemd/system/${SERVICE}.service"
    systemctl daemon-reload
    UNIT_CHANGED=true
fi
systemctl enable --quiet "${SERVICE}.service"
if ! systemctl is-active --quiet "${SERVICE}.service"; then
    systemctl start "${SERVICE}.service"
elif [ "${VERSION}" != "${CURRENT_VERSION}" ] || [ "${CONFIG_CHANGED}" = "true" ] || [ "${UNIT_CHANGED}" = "true" ]; then
    systemctl restart "${SERVICE}.service"
fi
sleep 2
if ! systemctl is-active --quiet "${SERVICE}.service"; then
    echo "ERROR: ${SERVICE} does not run. See: journalctl -u ${SERVICE} -n 50"
    exit 1
fi

echo ""
echo "gucef-lablink ${VERSION} runs as ${ROLE}, for ${LAB_ALLOW:-every address}."
if [ "${ROLE}" = "cluster" ]; then
    if [ -n "${SECRET_SHOWN}" ]; then
        echo "  The lab secret, for machines that link without approval:"
        echo "    ${SECRET_SHOWN}"
        echo "  On a machine:  sudo bash <install medium>/gucef-lab/install.sh  (it asks for the secret),"
        echo "  or from a checkout:  sudo infra/k3s/lablink/install.sh --secret <the secret>"
        echo "  Machines without it wait for approval:  sudo gucefLabLink --list  /  sudo gucefLabLink --approve <name>"
    fi
    if [ "${LAB_WEB}" = "true" ]; then
        WEB_SCHEME="https"
        WEB_HAS_CERTIFICATE="true"
        [ -s /var/lib/gucef-mcp/tls/tls.crt ] || WEB_HAS_CERTIFICATE="false"
        [ "${WEB_HAS_CERTIFICATE}" = "false" ] && [ "${LAB_WEB_PLAIN_HTTP:-false}" = "true" ] && WEB_SCHEME="http"
        echo "  The website of the hub: ${WEB_SCHEME}://$(uname -n | tr '[:upper:]' '[:lower:]'):47813"
        if [ -n "${WEB_ADMIN_PASSWORD}" ]; then
            echo "    first user:  admin  /  ${WEB_ADMIN_PASSWORD}   (shown once; change it: sudo gucefLabLink --set-password admin)"
        else
            echo "    users:  sudo gucefLabLink --list-users  /  --add-user NAME --role admin|viewer"
        fi
        if [ "${WEB_HAS_CERTIFICATE}" = "false" ] && [ "${LAB_WEB_PLAIN_HTTP:-false}" != "true" ]; then
            echo "WARNING: there is no certificate (/var/lib/gucef-mcp/tls/tls.crt), so the website does not start. Run llm/mcp/cluster.sh,"
            echo "         or set LAB_WEB_PLAIN_HTTP=true to serve it without encryption until there is one (passwords cross the network in the clear)."
        fi
    fi
    if [ "${LAB_PATCH_REPOSITORY}" != "none" ]; then
        echo "  The release repository of the update services: ${LAB_PATCH_REPOSITORY}"
        echo "    publish and push an update with: $(cd "${SCRIPT_DIR}" && pwd)/update-lab.sh publish --help   (README.md, \"Updating the lab\")"
    fi
    # the update service of this node is the first of the fleet: paired here, without a code anybody enters
    [ -x "${K3S_DIR}/patching/enroll-local.sh" ] && "${K3S_DIR}/patching/enroll-local.sh" --quiet-when-not-a-hub
    if [ -n "${MCP_PROBLEM}" ]; then
        echo "WARNING: ${MCP_PROBLEM}. Machines link, but get no MCP services until this is fixed and this script runs again."
        exit 1
    fi
else
    echo "  It finds the cluster within a minute; follow it with: journalctl -u ${SERVICE} -f"
    [ -z "${SECRET}" ] && [ ! -s "${STATE_DIR}/secret" ] && \
        echo "  Without the lab secret it waits for approval on the cluster: sudo gucefLabLink --approve $(uname -n | tr '[:upper:]' '[:lower:]')"
fi
exit 0
