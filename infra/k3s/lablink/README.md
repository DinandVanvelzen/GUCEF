# Lab link

Machines of the home network find the k3s cluster themselves, join it as nodes and set up Claude Code for the MCP
services of the nodes. The service is `gucef-lablink`, the program `tools/gucefLabLink` (how it works, and its trust
model: [tools/gucefLabLink/README.md](../../../tools/gucefLabLink/README.md)).

## Setup

On a k3s server node, once:

```bash
sudo lablink/install.sh
```

That sets up the whole cluster side: the firewall ports, the MCP service of the node, the certificates, lab MCP token
and node list of the MCP services (kept current by a timer as nodes come and go), and the lab link. It shows the lab
secret. On each other machine, from `infra/k3s/lablink` of a checkout of this repository:

```bash
sudo ./install.sh --secret <the secret>
```

That is all: the machine finds the cluster within a minute, joins it as an ephemeral node (Linux; see
[../agent-node/README.md](../agent-node/README.md)), which also installs its own MCP service, and registers the MCP
service of every node with Claude Code of the user that ran `sudo`. Machines that are switched off drop out and come
back when they are on.

Or without a checkout, from an install medium such as a USB stick, which `cluster-node-installation-media/make-media.sh` makes (see
[../cluster-node-installation-media/README.md](../cluster-node-installation-media/README.md)):

```bash
sudo bash /media/$USER/<stick>/gucef-lab/install.sh
```

Without `--secret` a machine asks the cluster for access and waits. On the cluster:

```bash
sudo gucefLabLink --list
sudo gucefLabLink --approve <name>
sudo gucefLabLink --revoke <name>        # its token is refused from then on
```

The certificates and the list of MCP services come from `llm/mcp/cluster.sh`; its timer `gucef-mcp-cluster` runs it
within 2 minutes after a machine joined, so the new node's MCP service gets its certificate and is in the list.

## Settings

`config.env` next to `install.sh`, or `/etc/gucef-lablink/settings.env` when installed from the packages
([config.env.example](config.env.example)):

| Setting | Default |
|---|---|
| `LAB_ALLOW` | the networks of the machine's interfaces (not those of containers): who may link, and which clusters a machine uses |
| `LAB_ROLE` | `cluster` on a k3s server node, `machine` elsewhere |
| `LAB_JOIN` | `true`: a Linux machine joins as a node |
| `LAB_PERMANENT` | `false`: it joins as an ephemeral node |
| `LAB_LLM` | `true`: a machine with an NVIDIA GPU gets an LLM server of the cluster on it when it joins |
| `LAB_CLAUDE_USER` | the user that ran `sudo` |
| `LAB_MDNS`, `LAB_BROADCAST` | `true` |
| `LAB_CLUSTER_NAME` | the host name |
| `LAB_WEB` | `true` on a k3s server node, `false` elsewhere: the website of the hub on 47813/tcp |
| `LAB_WEB_PLAIN_HTTP` | `false`: serve the website without encryption while there is no certificate |
| `LAB_CI_REGISTRY` | cluster: `/var/lib/gucef-lablink/ci.json`, the CI registry approved machines receive |
| `LAB_CI_GATEWAY_URL` | cluster: `https://<cluster name>:8792`, the CI gateway approved machines are told |
| `LAB_CI_GATEWAY_TOKENS` | cluster: `/var/lib/gucef-lablink/ci/gateway-tokens`, the hashes of the gateway tokens for the gateway |
| `LAB_CI_GATEWAY_USER` | cluster: empty (root), the user the gateway runs as, who is given that file |
| `LAB_CI_DEPLOY_MACHINES` | cluster: empty, every machine may only build; otherwise the approved machines (names or machine ids, comma separated) whose gateway token may also deploy |
| `LAB_CI` | machine: `true`, the machine asks the hub for the CI configuration; `false`: it does not |
| `LAB_PATCH_REPOSITORY` | cluster: `/var/lib/gucef-lablink/releases`, the release repository shared with the update services of the machines; `none`: no repository |

Ports: 47810/tcp and 47811/tcp on the cluster, 47814/tcp (the patch endpoint: nodes of the update service link there) and
47815/tcp (its pairing listener, open only while a pairing window is), 5353/udp (mDNS) and 47812/udp (broadcast) everywhere,
and those of k3s and the MCP service on nodes. `install.sh` opens them for the lab networks (`LAB_ALLOW`) when ufw or
firewalld is active ([../host-node/open_firewall_ports.sh](../host-node/open_firewall_ports.sh)).

The update service (GUPPatchingService, [tools/GUPPatchingService](../../../tools/GUPPatchingService/README.md)) is installed by the package `gucef-patching` of the medium, which
`install.sh` of the medium installs with the others ([../patching/README.md](../patching/README.md)): it updates this lab link, the MCP server and itself from the signed releases the hub
pushes, see [Updating the lab](#updating-the-lab). With the service on a node, its updates and the package
upgrades (`install.sh --upgrade`) share the install without fighting: the scripts and the service take the lock
`/opt/<name>/.update.lock` while they change the install, the service adopts what a package installed, and a package
upgrade over a release of the service keeps that release as `versions/package-<time>`
([../host-node/update-coexistence.sh](../host-node/update-coexistence.sh)). `make-media.sh
--release-repository DIR --release-key FILE` also publishes a signed release per product (`gucef-lablink`, `gucef-mcp`,
`gucefMcpCi`, `GUPPatchingService`, channel `stable-<architecture>`) into the directory the hub shares
(`gucefLabLink --patch-repository DIR`; `install.sh` of a cluster makes it, `LAB_PATCH_REPOSITORY`, default
`/var/lib/gucef-lablink/releases`; a hub that was installed before that is installed again, without `--upgrade`, to get the option).

```bash
systemctl status gucef-lablink
journalctl -u gucef-lablink -f
sudo lablink/uninstall.sh [--purge]      # removes the service; --purge also the secret and the identity
```

## Hub and website on the k3s server node

The top-level `setup.sh` installs the lab link on the k3s server node it sets up (`LABLINK=false` in its `config.env`
skips that). `install.sh` takes the role `cluster` on a node that has `/etc/systemd/system/k3s.service`, which makes it
the hub: it announces the cluster, takes the reports of the machines and serves the website on 47813/tcp over HTTPS with
the certificate of the MCP services (`llm/mcp/cluster.sh` makes it). The first install makes the user `admin` and shows
its password once at the end; change it with `sudo gucefLabLink --set-password admin` and add users with
`sudo gucefLabLink --add-user NAME --role admin|viewer`. Without the certificate the website does not start until
`LAB_WEB_PLAIN_HTTP=true` is set or the certificate exists; the hub itself runs either way.

## CI configuration

The hub hands the CI registry, the URL of the CI gateway and a gateway token of its own to every approved machine;
the machine keeps them in `/var/lib/gucef-mcp/ci` (`ci.json`, `gateway.token`, `ca.crt`, owned by `LAB_CLAUDE_USER`,
readable by that user only) for the CI MCP service. Machines that link with the lab secret get none. On the hub, once:

```bash
sudo install -m 0644 lablink/ci.json.example /var/lib/gucef-lablink/ci.json    # then edit it: URL, owners, remotes
```

The hub reads the file again when it changes; without it no CI is configured and the machines remove their files.
`sudo gucefLabLink --list` shows `ci-token` after the machines that have a gateway token, and `ci-deploy` after those
whose token may also deploy, and `--revoke` takes the token away. Every gateway token has the scope `build`; the
machines named in `LAB_CI_DEPLOY_MACHINES` (as `--list` names them, or by machine id; for example
`LAB_CI_DEPLOY_MACHINES=workstation`) have `build,deploy`. A change of the setting takes effect when `install.sh` runs
again. The CI gateway on the hub box checks the tokens and their scopes against the hash file, which holds the SHA-256
hashes of the tokens only: `/var/lib/gucef-lablink/ci/gateway-tokens` by default (`LAB_CI_GATEWAY_TOKENS`), mode 0600 and owned by the user
the gateway runs as (`LAB_CI_GATEWAY_USER`; unset: root). A gateway that runs as another user than root needs
`LAB_CI_GATEWAY_TOKENS` in a directory it can enter, which has to exist before the hub writes to it. Details: [tools/gucefLabLink/README.md](../../../tools/gucefLabLink/README.md#ci-configuration).

## Updating the lab

Install once on every machine, then never again: every later change of the lab products (the lab link, the MCP server, the CI
client and the update service itself) is published as a signed release on the hub and pushed to the machines by one command. Each
machine runs the update service (`GUPPatchingService`, service `gup-patching`), which takes the release from the hub, checks its
signature against the public key it was installed with, stops the product, switches to the new release, starts it, waits for it to be
healthy and goes back to the earlier release when it is not. How it works: [tools/GUPPatchingService/README.md](../../../tools/GUPPatchingService/README.md).

### First rollout checklist

1. **The key, once, offline.** On the machine that builds: `PatchSetGenerator keygen --private-key ~/lab-release.key`. The private key
   signs every release: keep it off the lab machines and back it up; the public key (`~/lab-release.key.pub`) goes on every machine.
2. **The medium.** `cluster-node-installation-media/make-media.sh /media/$USER/<stick> --release-repository ~/lab-releases --release-key ~/lab-release.key`
   builds the packages (the new package `gucef-patching` holds the update service and the public key), publishes release 1 of every
   product, signed, into `~/lab-releases` and writes the medium. `--windows-bin DIR --windows-patching-bin DIR` adds the setup program for Windows PCs.
3. **The hub** (the k3s server node): `sudo lablink/install.sh` (it makes the lab link, the release repository
   `/var/lib/gucef-lablink/releases` and shares it with the fleet), then install the packages of the medium with the update service:
   `sudo apt-get install ./linux/gucef-k3s-scripts-*.deb ./linux/gucef-patching-*-amd64.deb`. The package sets up and starts the
   service, and the hub node's own update service is paired with the hub right there (no code).
4. **Put release 1 in the repository:** `sudo rsync -a ~/lab-releases/ /var/lib/gucef-lablink/releases/` (or publish into it directly, below).
5. **Every PC**, once: `sudo bash /media/$USER/<stick>/gucef-lab/install.sh`. The lab link installs the update service too.
6. **Approve each PC**, the one command the lab always needed: `sudo gucefLabLink --list`, `sudo gucefLabLink --approve <name>`. Within a
   minute its update service is paired with the hub by itself: nobody enters a code.
7. **Check:** `sudo lablink/update-lab.sh nodes` lists every machine of the fleet, what it runs and its state.
8. **Try a push** with a harmless release (publish release 2, push it, below), and `update-lab.sh status`.
9. Keep the key file and the medium in a safe place; to add a PC later repeat 5 and 6.
10. To remove a PC from the lab for good: `sudo gucefLabLink --revoke <name>`.

### Publish a release

On the machine that holds the key, from the files of the product (for the lab link: a build as `make-media.sh` stages it):

```bash
lablink/update-lab.sh publish --product gucef-lablink --source <directory of the files> --arch amd64,arm64 --key ~/lab-release.key \
                              --repository <the repository directory of the hub, or a copy of it that is copied there>
```

The key is a command line option or `LAB_RELEASE_KEY`; it is never stored in the repository or on the hub. The products are
`gucef-lablink`, `gucef-mcp`, `gucefMcpCi` and `GUPPatchingService` (the update service itself); the channel is `stable-<arch>`
(`stable-windows-<arch>` for Windows, `--os windows`). Every publish is one new sequence number on the channel and changes nothing on the
machines: a release only reaches a machine when it is ordered (the machines stage it in advance with the policy `downloadOnly`).
`update-lab.sh check-repository --public-key FILE` verifies every signature and blob of the repository.

### Push it

On the hub:

```bash
sudo lablink/update-lab.sh order --product gucef-lablink --arch amd64 --canary <hub node name> --wave-size 2 --pause 60 --abort 1 --wait 1800
```

The order names the release the channel holds (its sequence and the SHA-256 of its manifest, which every node checks against what it
verified itself), updates the canary machines first, then the others in waves of `--wave-size` with `--pause` seconds between them, and
stops for good when `--abort` machines failed or rolled back. The default canary is this machine, the hub node, so the hub and its own lab
link are updated before the PCs; the order survives the hub restarting in the middle of it (orders are kept in the state directory of the hub and
carried on at the next start). `--dry-run` lists what it would address; `--machines 'pc-*'` limits it; `--deadline-days` (default 14)
is how long a machine that is off keeps the order: when it comes back and links, it takes the order and converges (it is told at its
connect, no new order is needed). The document is kept in `/var/lib/gucef-lablink/orders/<name>.json`; `lablink/order-template.json` shows its fields.

### Watch, stop, roll back

* `update-lab.sh status [ORDER]`: the orders, and the state of every machine in one: waiting, preparing, applying, done, skipped, refused, failed, rolled back.
* `update-lab.sh nodes`: what every machine runs, and whether it is connected.
* `update-lab.sh halt ORDER`: no new apply starts (what is applying finishes); `resume ORDER` goes on; `cancel ORDER` ends it.
* A release that is not healthy on a machine is rolled back there by that machine (the old release is started again, the sequence is remembered as bad and not
  tried again until a higher one is published) and counts against `--abort`. To go back everywhere: publish the old files again as a new release (a sequence is never reused)
  and push that.
* A machine that does not start its new release before the health window ends rolls back by itself, also when the hub or the network is gone: nothing needs the hub for that.

### Repair or re-enroll a machine

* `update-lab.sh verify --product gucef-lablink --machines pc-2` rehashes the install against its release; `repair` restores what differs, stopping and starting the product around it.
* Re-enroll: `sudo gucefLabLink --fleet-revoke pc-2` ends the pairing of its update service; the machine is given a new code at its next look (a few minutes), and pairs again.
* A machine reinstalled from the medium is a new machine for the hub (a new identity): approve it again; its old record is replaced.

### Revoke a PC

`sudo gucefLabLink --revoke <name>` takes its lab approval, its CI token and its fleet device within seconds; it is never given a code again until it is approved again.

### Keys: rotate and revoke

The machines trust the public keys in `/etc/gup-patching/release-keys.txt` (the key of the medium) and the key statements in the release repository of the hub, which they read before they
verify a release. Rotating needs no visit to a machine:

```bash
PatchSetGenerator keygen --private-key ~/lab-release-2.key
PatchSetGenerator rotate-key --repository /var/lib/gucef-lablink/releases --private-key ~/lab-release.key --new-public-key ~/lab-release-2.key.pub    # signed by the key that is trusted
update-lab.sh publish ... --key ~/lab-release-2.key      # from now on releases are signed with the new key; the machines take them
PatchSetGenerator revoke-key --repository /var/lib/gucef-lablink/releases --private-key ~/lab-release-2.key --revoke-public-key ~/lab-release.key.pub   # the old key leaks or is retired
```

A release signed by a revoked key is refused by every machine (an order for it fails with "the sources hold sequence N, not the sequence of the order"), and the machines keep what they run.
Make the medium with the new key for new machines; machines that are installed already need nothing. The rehearsal does exactly this.
Statements need the private key of a trusted key: lose the last one and the lab needs one visit per machine (add the new public key to `release-keys.txt`, or install a new `gucef-patching` package).

### A PC that was off

It is not skipped: the order stays with the hub until its deadline and is handed to the machine when it links (and with the policy `downloadOnly` it
stages newer releases by itself as soon as it is connected). If the order has expired, order again: the machines that have the release skip it.
`lablink/test/rehearse-update.sh` shows it with the real programs.

### Rehearsal

`lablink/test/rehearse-update.sh` runs a throwaway hub and three simulated PCs of the real programs in a network namespace of its own and
shows the whole path: approval, automatic pairing, release 2 with the canary and the waves (the hub restarts in the middle of its own update), release 3 with a
machine that cannot be healthy (rollback) and a machine that was off, a revoked PC. It needs a build of `gucefLabLink`, `GUPPatchingService` and `PatchSetGenerator`.

### Limits

* Linux (Ubuntu, Debian, Raspberry Pi OS; amd64 and arm64) is the tested path, apart from arm64, whose binaries are built by the medium but have not been run: the
  tests of the medium run them only where QEMU is available.
* Windows: the update service and its installation (`patching/install.ps1`, the setup program) are written and compile-checked only as far as a machine without
  Windows allows (NSIS compiles the setup program; PowerShell and the service code were not run). Not tested: registering `gup-patching` with the service control
  manager and whether it reads its settings from its command line or its environment, the stop and start of `gucefLabLink` by the update service through the service
  control manager, the process health check by image path, adopting a junction `current` as the baseline of an install, and the hand over of a self update to a second
  process. The scripts of the Linux packages take the install lock; the Windows scripts do not, so do not run `install.ps1` while an update is applying.
* The update service of a PC is restarted after its pairing by the lab link through `systemctl`; on Windows it reads the pairing at its next start (or finds the hub by discovery).
* A Mac is a machine of the lab through the macOS medium (a launchd agent of the logged in user, no k3s join); a Mac as a CI build node is set up with `infra/k3s/forgejo/runner/macos/setup.sh`, or `install.sh --with-runner` of the medium.

## Windows

On a Windows machine, from `infra\k3s\lablink` of a checkout, in an elevated PowerShell:

```powershell
.\install.ps1 -Secret <the secret>                 # builds in a Developer PowerShell (cmake, ninja, cl)
.\install.ps1 -Secret <the secret> -Prebuilt <dir> # or installs gucefLabLink.exe and the DLLs of a build
.\install.ps1 -Prebuilt <dir> -PatchingPrebuilt <dir> -ReleaseKey <the .pub file> # and the update service as the service gup-patching (untested, see Limits)
```

It installs the program in `%ProgramFiles%\gucef-lablink\<version>` (the junction `current` points to the version in
use, three are kept), writes the settings of the service to `%ProgramData%\gucef-lablink\lablink.conf` from
`config.env` (`LAB_ROLE`, `LAB_ALLOW`, `LAB_MDNS`, `LAB_BROADCAST`, `LAB_CLUSTER_NAME`, `LAB_CI_REGISTRY`,
`LAB_CI_GATEWAY_URL`, `LAB_CI`), limits the access of
`%ProgramData%\gucef-lablink` to SYSTEM and the Administrators, and registers the Windows service `gucefLabLink` with
`sc.exe`: automatic start, restart after 10, 30 and 60 seconds when it fails. The firewall gets the discovery ports
(5353/udp, 47812/udp) for the lab networks, and on a cluster also 47810/tcp and 47811/tcp (rule group `gucef-lab`;
`-NoFirewall` leaves the firewall as it is). Without `-Secret` the machine waits for approval on the cluster, as on
Linux. A re-run installs and restarts only what changed; `-Upgrade` installs new files and keeps `lablink.conf`.

### Setup program

`build-installer.ps1` makes one setup program, `gucefLabLink-<version>-setup.exe`, that does the same on a machine
without a checkout: it holds the program, its DLLs, `install.ps1` and `uninstall.ps1` (CPack and NSIS, the project is
`windows-installer`). From a Developer PowerShell of the checkout (an administrator is not needed to make it):

```powershell
.\build-installer.ps1                  # builds gucefLabLink, then the setup program in common\bin\lablink-windows-installer
.\build-installer.ps1 -Prebuilt <dir>  # packs the gucefLabLink.exe and DLLs of a build instead of building
```

NSIS (`winget install NSIS.NSIS`) must be installed; without it a ZIP is made, which is installed with
`scripts\install.ps1 -Prebuilt bin` from an elevated PowerShell. On a Linux machine `make-media.sh --windows-bin <dir>`
puts the setup program in `windows/` of the install medium (needs `makensis`, Ubuntu: `sudo apt-get install nsis`).

On the machine, run the setup program as an administrator (it asks for it). It installs the files in
`%ProgramFiles%\gucef-lablink-setup`, lets `install.ps1` set up the service as above (installed from the files of the
setup program, without tests) and shows the result. Without a lab secret the machine waits for approval on the cluster;
`gucefLabLink-<version>-setup.exe /SECRET=<lab secret>` links it without approval (silent: `/S /SECRET=...`; the secret
goes to the script in an environment variable). A medium made with `--with-secret` holds `windows\setup-with-lab-secret.cmd`
for that. Running a newer setup program on a machine that has the service upgrades it and keeps its settings
(`lablink.conf`). The settings of `config.env` (for example `LAB_ALLOW`) are those of the copy in
`%ProgramFiles%\gucef-lablink-setup\scripts`; the defaults apply when it is not edited. Remove it under Apps and
features: that runs `uninstall.ps1`, which keeps `%ProgramData%\gucef-lablink` (lab secret, identity, logs);
`uninstall.ps1 -Purge` removes that too. The machine needs a 64-bit Windows and the Visual C++ runtime that the build
needs.

The machine links to the cluster and reports to the hub. Joining the cluster as a k3s node (`LAB_JOIN`) and the
Claude Code setup (`LAB_CLAUDE_USER`) do not apply on Windows; a node in WSL2 is a later phase.

```powershell
Get-Service gucefLabLink
Get-Content -Wait $env:ProgramData\gucef-lablink\logs\gucefLabLink.log
Start-Process -Wait -NoNewWindow "$env:ProgramFiles\gucef-lablink\current\gucefLabLink.exe" "--console --set-secret <secret>"
                                                   # the commands need --console on Windows, and an elevated prompt
.\uninstall.ps1 [-Purge]                           # removes the service; -Purge also the secret and the identity
```

## macOS

A Mac installs the lab link natively with the macOS medium: `make-media.sh` on the Mac, then `install.sh` from the medium (see [cluster-node-installation-media](../cluster-node-installation-media/README.md), "macOS"). It joins as a machine and keeps the CI and local LLM MCP servers registered with Claude Code.
