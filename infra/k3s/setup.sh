#!/bin/bash
# ---------------------------------------------------------------------------
# Installs the k3s node and all components.
#
# Default: detects what is already present and installs what is missing.
# Re-runnable and non-destructive: an existing k3s install, its cluster data
# and workloads are kept; component scripts install missing components and
# update existing ones in place. k3s version upgrades are done by upgrade.sh.
#
# Options:
#   --reinstall  wipe the existing k3s cluster, including all workloads and
#                cluster data, and install k3s fresh. Asks for confirmation.
#   --yes        answer every question with yes: skip the --reinstall
#                confirmation and install the optional components without asking
#
# Optional components (asked for unless --yes or set in config.env):
#   MySQL        shared MySQL 8.4 server (mysql/); no component requires it
# ---------------------------------------------------------------------------

cd "$(dirname "${BASH_SOURCE[0]}")" || exit 1
REINSTALL=false
ASSUME_YES=false
for arg in "$@"; do
    case "${arg}" in
        --reinstall) REINSTALL=true ;;
        --yes) ASSUME_YES=true ;;
        *) echo "Unknown option: ${arg}"; exit 1 ;;
    esac
done

# Optional local settings in ./config.env (gitignored, see config.env.example):
#   GIT_SERVER=forgejo|none              git server to install (default forgejo)
#   CI_ENGINE=jenkins|forgejo|all|none   CI to install (default jenkins)
#   LABLINK=true|false                   the lab link hub and its website on this node (default true)
#   CI_GATEWAY=true|false|auto           the CI gateway of gucefMcpCi on this node (default auto: with Forgejo CI)
#   IMAGE_REGISTRY=auto|enabled|none     the image registry (default auto: when a redundant network share is mounted)
#   MYSQL=install|skip|ask               optional MySQL server (default ask)
#   IRC=enabled|none                     IRC server (default enabled)
#   MATRIX=enabled|none                  Matrix server with Element Web (default none), next to or instead of IRC
#   STT=auto|enabled|none                speech to text service (default auto: with MATRIX=enabled or VOICE=enabled)
#   VOICE=enabled|none                   voice assistant to talk to, with a cloned voice (default none)
#   HOMEASSISTANT=enabled|none           Home Assistant, home automation (default none)
if [ -f ./config.env ]; then
    set -a
    source <(sed 's/\r//' ./config.env)
    set +a
fi
GIT_SERVER="${GIT_SERVER:-forgejo}"
LABLINK="${LABLINK:-true}"
CI_GATEWAY="${CI_GATEWAY:-auto}"
case "${CI_GATEWAY}" in
    true|false|auto) ;;
    *) echo "Unknown CI_GATEWAY: ${CI_GATEWAY} (use true, false or auto)"; exit 1 ;;
esac
CI_ENGINE="${CI_ENGINE:-jenkins}"
case "${CI_ENGINE}" in
    jenkins|forgejo|all|none) ;;
    *) echo "Unknown CI_ENGINE: ${CI_ENGINE} (use jenkins, forgejo, all or none)"; exit 1 ;;
esac
if { [ "${CI_ENGINE}" = "forgejo" ] || [ "${CI_ENGINE}" = "all" ]; } && [ "${GIT_SERVER}" != "forgejo" ]; then
    echo "CI_ENGINE=${CI_ENGINE} needs GIT_SERVER=forgejo"
    exit 1
fi
IMAGE_REGISTRY="${IMAGE_REGISTRY:-auto}"
case "${IMAGE_REGISTRY}" in
    auto|enabled|none) ;;
    *) echo "Unknown IMAGE_REGISTRY: ${IMAGE_REGISTRY} (use auto, enabled or none)"; exit 1 ;;
esac
# the build scripts take IMAGE_REGISTRY as a registry address
IMAGE_REGISTRY_CHOICE="${IMAGE_REGISTRY}"
unset IMAGE_REGISTRY
MYSQL="${MYSQL:-ask}"
IRC="${IRC:-enabled}"
case "${IRC}" in
    enabled|none) ;;
    *) echo "Unknown IRC: ${IRC} (use enabled or none)"; exit 1 ;;
esac
MATRIX="${MATRIX:-none}"
case "${MATRIX}" in
    enabled|none) ;;
    *) echo "Unknown MATRIX: ${MATRIX} (use enabled or none)"; exit 1 ;;
esac
STT="${STT:-auto}"
case "${STT}" in
    auto|enabled|none) ;;
    *) echo "Unknown STT: ${STT} (use auto, enabled or none)"; exit 1 ;;
esac
VOICE="${VOICE:-none}"
case "${VOICE}" in
    enabled|none) ;;
    *) echo "Unknown VOICE: ${VOICE} (use enabled or none)"; exit 1 ;;
esac
HOMEASSISTANT="${HOMEASSISTANT:-none}"
case "${HOMEASSISTANT}" in
    enabled|none) ;;
    *) echo "Unknown HOMEASSISTANT: ${HOMEASSISTANT} (use enabled or none)"; exit 1 ;;
esac
if [ "${VOICE}" = "enabled" ] && [ "${STT}" = "none" ]; then
    echo "VOICE=enabled needs speech to text (STT=auto or enabled)"
    exit 1
fi
case "${MYSQL}" in
    install|skip|ask) ;;
    *) echo "Unknown MYSQL: ${MYSQL} (use install, skip or ask)"; exit 1 ;;
esac

K3S_INSTALLED=false
if [ -x /usr/local/bin/k3s ] && [ -f /etc/systemd/system/k3s.service ]; then
    K3S_INSTALLED=true
fi

if [ "${REINSTALL}" = "true" ] && [ "${K3S_INSTALLED}" = "true" ] && [ "${ASSUME_YES}" != "true" ]; then
    echo "--reinstall WIPES the existing k3s cluster and everything running on it."
    read -r -p "Type 'wipe' to continue, anything else aborts: " CONFIRM
    if [ "${CONFIRM}" != "wipe" ]; then
        echo "Aborted. Nothing was changed."
        exit 1
    fi
fi

# Optional components are decided up front, so the run does not stop halfway for a question.
# An optional component that is already installed is kept up to date without asking.
if [ "${MYSQL}" = "ask" ]; then
    if [ "${ASSUME_YES}" = "true" ]; then
        MYSQL=install
    elif [ "${REINSTALL}" != "true" ] && [ "${K3S_INSTALLED}" = "true" ] \
         && kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml -n mysql get statefulset mysql >/dev/null 2>&1; then
        MYSQL=install
    elif [ -t 0 ]; then
        read -r -p "Install the optional MySQL server (mysql/)? No component requires it. [y/N] " ANSWER
        case "${ANSWER}" in
            [yY]|[yY][eE][sS]) MYSQL=install ;;
            *) MYSQL=skip ;;
        esac
    else
        echo "No terminal to ask on: skipping the optional MySQL server (pass --yes or set MYSQL=install in config.env)."
        MYSQL=skip
    fi
fi

# Host level GPU preparation (drivers + container toolkit) runs before k3s is installed
# so that k3s detects the NVIDIA container runtime on startup. Skips itself if there is no NVIDIA GPU.
cd ./nvidia
sudo ./setup-host.sh
HOST_GPU_RESULT=$?
cd ..
if [ ${HOST_GPU_RESULT} -eq 10 ]; then
    echo "A reboot is required to load the new GPU driver. Reboot and then re-run this script."
    exit 10
elif [ ${HOST_GPU_RESULT} -ne 0 ]; then
    echo "WARNING: GPU host setup failed (exit code ${HOST_GPU_RESULT}). Continuing without GPU support."
fi

if [ "${REINSTALL}" = "true" ] && [ "${K3S_INSTALLED}" = "true" ]; then
    # show what is running before it is wiped
    kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml get all -A
    # kill all containers/pods, then remove k3s and its cluster data
    sudo /usr/local/bin/k3s-killall.sh
    sudo /usr/local/bin/k3s-uninstall.sh
    # the image registry went with the cluster; its images are on the share and its install.sh brings it back
    rm -f ./registry/installed.env
    K3S_INSTALLED=false
fi

# kubectl and helm without sudo: the kubeconfig is readable by group k3s-admin, which the
# invoking user is added to. Set in the k3s config file, so it applies from the first k3s start.
sudo ./host-node/set_kubeconfig_access.sh

if [ "${K3S_INSTALLED}" = "true" ]; then
    echo "k3s is already installed ($(k3s --version | head -n 1)); keeping it. Use upgrade.sh to change the k3s version."
else
    sudo curl -sfL https://get.k3s.io | sh -
fi

# set the location of the kubeconfig
export KUBECONFIG=/etc/rancher/k3s/k3s.yaml

# check to see if we are back online
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml get nodes -o wide

# install the system upgrade controller
# this will be used for k3s version upgrades instead of a full reinstall
echo "Installing k3s system-upgrade-controller to manage future k3s upgrades"
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml apply -f https://github.com/rancher/system-upgrade-controller/releases/latest/download/system-upgrade-controller.yaml
kubectl --kubeconfig /etc/rancher/k3s/k3s.yaml apply -f https://github.com/rancher/system-upgrade-controller/releases/latest/download/crd.yaml

# download Helm 3
echo "Installing Helm 3 for helm chart support"
sudo curl -fsSL -o get_helm.sh https://raw.githubusercontent.com/helm/helm/master/scripts/get-helm-3
sudo chmod 700 get_helm.sh

# set up helm
sudo ./get_helm.sh
rm -f ./get_helm.sh

# confirm we are dealing with Helm 3
helm version

# set often used repos and update
echo "Configuring Helm repos"
helm repo add bitnami https://charts.bitnami.com/bitnami --kubeconfig /etc/rancher/k3s/k3s.yaml
helm repo add jenkins https://charts.jenkins.io --kubeconfig /etc/rancher/k3s/k3s.yaml
helm repo add gitlab https://charts.gitlab.io/ --kubeconfig /etc/rancher/k3s/k3s.yaml
helm repo update --kubeconfig /etc/rancher/k3s/k3s.yaml

# The local path provisioner comes standard with k3s as provisioner "rancher.io/local-path" (namespace kube-system).
# That built-in copy is used. An upstream copy conflicts with it and is removed if present.
cd ./local-path-provisioner
./remove_duplicate_provisioner.sh
cd ..

# Install Sealed Secrets controller for safe secret management in git
# Must be installed before any component that uses sealed secrets (e.g. immich)
cd ./sealed-secrets
./setup.sh
cd ..

# Make the local drives of the node available to k8s
# comment this line or edit the yaml for your own node
cd ./host-node
./setup.sh
cd ..

# Use Longhorn for storage management
# This will switch the default away from the local-storage-provisioner
cd ./longhorn
./setup.sh
cd ..

# install the common prereq of cert manager
cd ./cert-manager
./setup.sh
cd ..

# GPU support inside the cluster (NVIDIA device plugin). Skips itself if there is no NVIDIA GPU.
cd ./nvidia
./setup.sh
cd ..

# The image registry on the redundant network share. Before the components, whose images it serves; a failure does not stop
# the rest of the setup, which then imports the images into k3s. install.sh does only what is missing.
IMAGE_REGISTRY_USED=true
if [ "${IMAGE_REGISTRY_CHOICE}" = "enabled" ] || { [ "${IMAGE_REGISTRY_CHOICE}" = "auto" ] \
        && { [ -f ./registry/config.env ] || [ -n "$(bash -c 'source ./registry/lib.sh && detect_share_dir')" ]; }; }; then
    ./registry/install.sh || echo "WARNING: the image registry is not complete, see above. The end of this setup tries again."
elif [ "${IMAGE_REGISTRY_CHOICE}" = "none" ]; then
    IMAGE_REGISTRY_USED=false
    echo "Skipping the image registry (IMAGE_REGISTRY=none)"
else
    IMAGE_REGISTRY_USED=false
    echo "Skipping the image registry: no single mounted network share has 'mirror' or 'raid' in its name. Mount it, or name one with REGISTRY_SHARE_DIR in registry/config.env"
fi

# Local LLM server (llama.cpp llama-server serving a Qwen model)
# Uses the GPU if available, otherwise runs on CPU with a smaller model
cd ./llm
./setup.sh
cd ..

# The lab link: this node is the hub of the home lab (finds, links and shows the machines of the home network,
# website on 47813/tcp). Needs sudo for its systemd service; a failure does not stop the rest of the setup.
if [ "${LABLINK}" = "true" ] && [ -f /etc/systemd/system/k3s.service ]; then
    sudo env "LAB_ROLE=cluster" ./lablink/install.sh --skip-tests || \
        echo "WARNING: the lab link was not installed, see above. Run later: sudo infra/k3s/lablink/install.sh"
else
    echo "Skipping the lab link (LABLINK=${LABLINK}, or this is not a k3s server node)"
fi

# setup the K9s TUI (Text User Interface)
cd ./k9s
./setup.sh
cd ..

# setup the Kubernetes dashboard
cd ./dashboard
./setup.sh
cd ..

# optional MySQL server (MYSQL=install, see the top of this script)
if [ "${MYSQL}" = "install" ]; then
    cd ./mysql
    ./setup.sh
    cd ..
else
    echo "Skipping the optional MySQL server (MYSQL=${MYSQL})"
fi

# setup PostgreSQL
cd ./postgresql
./setup.sh
cd ..

# setup GitHub runner integration
cd ./github
./setup.sh
cd ..

# setup Jenkins for CICD (CI_ENGINE=jenkins or all)
if [ "${CI_ENGINE}" = "jenkins" ] || [ "${CI_ENGINE}" = "all" ]; then
    cd ./jenkins
    ./setup.sh
    cd ..
else
    echo "Skipping Jenkins (CI_ENGINE=${CI_ENGINE})"
fi

# setup metrics support
cd ./metrics
./setup.sh
cd ..

# setup Immich photo management
# Requires: sealed-secrets (above), postgresql (above)
# Optional: create immich/setup-home.sh with your NAS symlinks before running
cd ./immich
./setup.sh
cd ..

# setup the git server (Forgejo): private repositories, mirroring from GitHub
# Requires: sealed-secrets, postgresql and storage (above)
if [ "${GIT_SERVER}" = "forgejo" ]; then
    cd ./forgejo
    ./setup.sh
    # Forgejo Actions runner (CI_ENGINE=forgejo or all)
    if [ "${CI_ENGINE}" = "forgejo" ] || [ "${CI_ENGINE}" = "all" ]; then
        ./runner/setup.sh
    fi
    cd ..
else
    echo "Skipping Forgejo (GIT_SERVER=${GIT_SERVER})"
fi

# setup the IRC server (Ergo): family chat, later with LLM bots
# Requires: sealed-secrets, cert-manager, postgresql and storage (above)
if [ "${IRC}" = "enabled" ]; then
    cd ./irc
    ./setup.sh
    cd ..
else
    echo "Skipping the IRC server (IRC=${IRC})"
fi

# setup the speech to text service (Speaches): the chat bots listen to voice messages with it, the voice assistant to speech
# Requires: storage and nvidia (above)
if [ "${STT}" = "enabled" ] || { [ "${STT}" = "auto" ] && { [ "${MATRIX}" = "enabled" ] || [ "${VOICE}" = "enabled" ]; }; }; then
    cd ./stt
    ./setup.sh
    cd ..
else
    echo "Skipping the speech to text service (STT=${STT}, MATRIX=${MATRIX}, VOICE=${VOICE})"
fi

# setup the voice assistant: the voice with cloning (tts/) and the page one talks to (voice/)
# Requires: llm, storage and speech to text (above); a failure does not stop the rest of the setup
if [ "${VOICE}" = "enabled" ]; then
    # speech to text is up to date from above: the voice, then the page
    { ./tts/setup.sh && ./voice/setup.sh --page-only; } || \
        echo "WARNING: the voice assistant was not installed, see above. Run later: infra/k3s/voice/setup.sh"
else
    echo "Skipping the voice assistant (VOICE=${VOICE})"
fi

# setup the Matrix server (Synapse and Element Web): modern family chat with media, next to or instead of IRC
# Requires: sealed-secrets, cert-manager, postgresql, Traefik and storage (above)
if [ "${MATRIX}" = "enabled" ]; then
    cd ./matrix
    ./setup.sh
    cd ..
else
    echo "Skipping the Matrix server (MATRIX=${MATRIX})"
fi

# setup Home Assistant (home automation), on the network of the node
# Requires: storage (above); a failure does not stop the rest of the setup
if [ "${HOMEASSISTANT}" = "enabled" ]; then
    ./homeassistant/setup.sh || \
        echo "WARNING: Home Assistant was not installed, see above. Run later: infra/k3s/homeassistant/setup.sh"
else
    echo "Skipping Home Assistant (HOMEASSISTANT=${HOMEASSISTANT})"
fi

# The CI gateway of gucefMcpCi (ci/mcp/install.sh --role gateway): the lab machines hand the build matrix of their
# unpublished work to Forgejo Actions through it, next to the lab link hub. Needs Forgejo with its runner and sudo for
# its systemd service; a failure does not stop the rest of the setup.
FORGEJO_CI=false
if [ "${GIT_SERVER}" = "forgejo" ] && { [ "${CI_ENGINE}" = "forgejo" ] || [ "${CI_ENGINE}" = "all" ]; }; then
    FORGEJO_CI=true
fi
if [ "${CI_GATEWAY}" = "false" ]; then
    echo "Skipping the CI gateway (CI_GATEWAY=false)"
elif [ ! -f /etc/systemd/system/k3s.service ]; then
    echo "Skipping the CI gateway (this is not a k3s server node)"
elif [ "${FORGEJO_CI}" != "true" ]; then
    if [ "${CI_GATEWAY}" = "true" ]; then
        echo "WARNING: CI_GATEWAY=true needs Forgejo CI (GIT_SERVER=forgejo and CI_ENGINE=forgejo or all); the CI gateway is skipped"
    else
        echo "Skipping the CI gateway (Forgejo CI is not selected: GIT_SERVER=${GIT_SERVER}, CI_ENGINE=${CI_ENGINE})"
    fi
elif [ ! -f /etc/gucef-ci/ci.json ] && [ ! -f ./lablink/ci.json.example ]; then
    echo "WARNING: there is no CI registry (/etc/gucef-ci/ci.json) and no lablink/ci.json.example to make one from; the CI gateway is skipped"
else
    sudo ./ci/mcp/install.sh --role gateway --skip-tests || \
        echo "WARNING: the CI gateway was not installed, see above. Run later: sudo infra/k3s/ci/mcp/install.sh --role gateway"
fi

# The image registry once more: the components are there now, so their workloads take their images from it, and Forgejo
# gets its settings for CI
if ${IMAGE_REGISTRY_USED}; then
    ./registry/install.sh || echo "WARNING: the image registry is not complete, see above. Run later: infra/k3s/registry/install.sh"
fi

# Make the kubeconfig available without needing sudo for every kubectl/helm call
mkdir -p ~/.kube
sudo cp /etc/rancher/k3s/k3s.yaml ~/.kube/config
sudo chown $USER:$USER ~/.kube/config
chmod 600 ~/.kube/config

