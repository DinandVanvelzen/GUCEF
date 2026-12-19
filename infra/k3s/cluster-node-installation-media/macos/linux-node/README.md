# Linux node on a Mac (DRAFT)

`install.sh --with-linux-node` runs a k3s **agent node** of the lab cluster in a Linux virtual machine of the Mac, so the Mac
takes work of the cluster next to its macOS builds. Status: written on Linux, **not run on a Mac yet**. The points under
"To check on a Mac" are the first things to do there.

## How it fits

| Piece | What it does |
|---|---|
| `setup.sh` | Installs Lima with Homebrew when missing, creates the Lima instance `gucef-k3s` from `lima-gucef-k3s.yaml` (Apple's Virtualization framework `vz`, Ubuntu 24.04, bridged network, no home directory mounted) and a launchd agent `org.gucef.linux-node` that starts it at login. |
| `join.sh` | The join script of the lab link (`gucefLabLink --join-script`). When the cluster has a node for this machine, the lab link calls it with `--server URL --version V --token T [--ephemeral]`. It writes `/etc/rancher/k3s/config.yaml` in the machine (the token goes through standard input, not a command line), installs that k3s version as an agent and writes `<state dir>/linux-node-joined`, the file that tells the lab link this machine is a node (`--node-marker`). |
| `uninstall.sh` | Deletes the instance, the launchd agent and the marker. `../uninstall.sh` calls it. The node stays in the cluster until `kubectl delete node <name>-linux`. |

Node settings: the name is `<local host name>-linux`; the labels are `gucef.org/host=macos` (and `gucef.org/node-lifecycle=ephemeral`
for an ephemeral node); the taints are `gucef.org/ephemeral=true:NoSchedule` for an ephemeral node and, on an arm64 machine,
`gucef.org/arch=arm64:NoSchedule`, so only work built for arm64 (and tolerating the taint) is scheduled on it.
`GUCEF_LINUX_NODE_TAINTS` (space separated `key=value:effect`) replaces the architecture taint.

Sizes: `install.sh --linux-node-cpus N --linux-node-memory SIZE --linux-node-disk SIZE` (default: half of the cores, a quarter of the memory between 2GiB and 8GiB, 40GiB; more than half of the memory of the Mac is refused). They are kept
in `install.conf` and apply when the machine is created: an existing machine is changed with `limactl edit gucef-k3s`.

## Why Lima

Lima runs Linux machines on macOS with Apple's Virtualization framework, is maintained, runs a systemd Ubuntu (what the k3s
installer expects) and has a bridged network. Apple's own `container machine` (apple/container) is the alternative; whether it
runs k3s (cgroups, privileged pods, a LAN address, start at boot) is not established, so it is not used.

## To check on a Mac

1. **The bridged network.** `limactl sudoers | sudo tee /etc/sudoers.d/lima` is a one time administrator step (socket_vmnet);
   `setup.sh` says so when it is missing. The `networks: - lima: bridged` syntax of `lima-gucef-k3s.yaml` and the interface name
   `lima0` that `join.sh` reads the node address from depend on the Lima version. The servers of the cluster reach the kubelet
   (10250) and the nodes reach each other (flannel, UDP 8472) over that address: without a LAN address the node joins but logs,
   exec and the pod network do not work.
2. **Start at login.** `launchctl print gui/$(id -u)/org.gucef.linux-node`, and that the machine is up after a login.
3. **The join.** With the Mac approved on the hub and the cluster giving it a node, `~/Library/Logs/gucef-lab/` holds the log of the
   lab link; `limactl shell gucef-k3s sudo systemctl status k3s-agent` and `kubectl get nodes` on the hub show the result.
4. **Memory.** The memory of the machine is not returned to macOS while it runs; that much is taken from the Mac (a Mac mini with 8GiB gets 2GiB, enough for the agent and small pods, not for builds).

An Intel Mac gets an amd64 machine and no architecture taint.
