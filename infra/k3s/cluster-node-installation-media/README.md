# Install medium

Packages of the home lab services and an install medium made from them, e.g. a USB stick: a machine of the lab
network gets the services from it without a checkout and without building.

## Make a medium

On a machine with a checkout and the build tools (the cluster, to put the lab secret on it):

```bash
cluster-node-installation-media/make-media.sh /media/$USER/<stick>              # the machines ask for the lab secret, or wait for approval
cluster-node-installation-media/make-media.sh /media/$USER/<stick> --with-secret # the machines link without approval
```

It builds `gucefMcpLocalLlm`, `gucefLabLink` and `GUPPatchingService` (Release, relocatable) for amd64 and arm64 in
`~/.cache/gucef-cluster-node-installation-media`, runs the test applications of both, makes the packages with CPack
([packaging/](packaging/)) and writes `<target>/gucef-lab`. `--arch amd64` or `--arch arm64` builds one of them.

arm64 is for 64-bit ARM boards such as the Raspberry Pi 3, 4 and 5, Orange Pi 5 and Banana Pi, with a 64-bit OS
(Raspberry Pi OS 64-bit, Ubuntu, Debian, Armbian); 32-bit systems (armhf) are not supported. On an amd64 machine it is
cross compiled in a container: docker is needed, and the container ([cross/arm64.Dockerfile](cross/arm64.Dockerfile),
toolchain [cross/aarch64-linux-gnu.cmake](cross/aarch64-linux-gnu.cmake)) is made on the first run. Its tests run
when the machine runs arm64 programs through QEMU (Ubuntu: `sudo apt-get install qemu-user-static`); otherwise they
are skipped and the output says so.

| File | Holds |
|---|---|
| `install.sh [--allow-downgrade]` | installs the packages of this medium's version and sets up the service `gucef-lablink`; refuses to replace newer packages unless `--allow-downgrade` ([medium-install.sh](medium-install.sh)) |
| `uninstall.sh [--purge]` | removes the k3s agent when the machine joined, the services, the packages and the firewall rules of the lab; `--purge` also the lab secret, identity and state ([medium-uninstall.sh](medium-uninstall.sh)) |
| `VERSION` | the version of the medium; `install.sh` installs only the packages of that version |
| `linux/` | the packages, DEB and, when `rpmbuild` is there (`sudo apt-get install rpm`), RPM: `<package>-<version>-<amd64\|arm64\|all>.deb` and `.rpm` |
| `docs/` | the README of each service and of its program: `gucef-mcp/README.md`, `gucef-mcp/gucefMcpLocalLlm.md`, `gucef-lablink/README.md`, `gucef-lablink/gucefLabLink.md` |
| `lablink.env` | the settings of `lablink/config.env` of the checkout that apply to every machine, such as `LAB_ALLOW` |
| `lab-secret` | the lab secret, with `--with-secret` only: whoever has the medium can link machines |
| `README.txt` | how to use it ([medium-README.txt](medium-README.txt)) |
| `SHA256SUMS` | checksums, checked by `install.sh` |

Without a target it goes to `common/bin/cluster-node-installation-media`. Next to `gucef-lab` it writes the same as one file to copy to
another machine, `gucef-lab-<version>.tar.gz`, which unpacks to `gucef-lab-<version>`; older archives there are removed. The packages need glibc 2.34 or newer (Ubuntu 22.04, Debian 12, Raspberry Pi OS
12, Fedora 35 and later); the output gives the version per architecture.

## Use it

On the machine, as the user whose Claude Code is to be set up:

```bash
sudo bash /media/$USER/<stick>/gucef-lab/install.sh
```

The machine then does what [../lablink/README.md](../lablink/README.md) describes: it finds the cluster, joins it as
an ephemeral node and registers the MCP services of the nodes with Claude Code. Running it again with a newer medium
upgrades.

## macOS

`make-media.sh` run on a Mac hands over to `macos/make-media.sh`, which makes a medium that installs on macOS natively, without Docker or Kubernetes, for the user that runs it: the lab link (`gucefLabLink`, a launchd agent that starts at login), the CI MCP server (`gucefMcpCi`, registered with Claude Code as `ci`), the local LLM MCP server (`gucefMcpLocalLlm`, registered as `local-llm`) and, with `--with-runner`, the build runners of the CI solutions the lab allows this Mac (0 to N, by name; the handler of Forgejo is `runner-handlers/forgejo.sh` with `forgejo/runner/macos/setup.sh`, labels `gucef-macos` and `gucef-macos-arm64`, and a handler of another CI system is a script of the same kind). The runner setup needs nothing typed: the lab link of the Mac gets the address, the registration token and the labels from the lab once the machine is approved, and a launchd agent sets the runners up. The local LLM MCP server chains to the LLM servers the lab link gets from the lab in the same way. The programs are built on the Mac (CMake, Release, shared libraries found through `@loader_path/../lib`), staged with the libraries they need (`macos/stage.sh`, `otool`) and signed again (ad hoc, or with the Developer ID Application identity in `GUCEF_MACOS_CODESIGN_IDENTITY`), because macOS on Apple silicon runs no unsigned binary. The medium holds the programs itself; `macos/make-pkg.sh` makes an installer package of it (below).

    macos/make-media.sh [TARGET_DIR] [--build-dir DIR] [--lab-secret-file FILE] [--version V] [--bundle-runner]
    cd TARGET_DIR/gucef-lab-macos && bash install.sh [--secret S | --approval] [--with-runner --forgejo-url URL --runner-token-file FILE] [--with-linux-node]

`--build-dir` takes the programs from an existing build tree instead of building them. The medium is `TARGET_DIR/gucef-lab-macos` and `gucef-lab-macos-<version>-<arch>.tar.gz`, for the architecture of the Mac that made it (arm64 or x86_64): make one on each kind of Mac. `install.sh` checks `SHA256SUMS`, installs under `~/Library/Application Support/gucef-lab/<version>` with `current` pointing at the active version (the last three are kept), keeps the state of the lab link in `~/Library/Application Support/gucef-lablink`, and is idempotent: a rerun installs and restarts only what changed and reuses the settings it was given earlier (`install.conf` in the state directory). It runs as the logged in user, not as root, in the session of that user: launchd agents load there, and so does Claude Code. `uninstall.sh [--purge]` removes it again. Without Claude Code (`claude`) the MCP servers are not registered, and the install prints the commands for it.

**Forgejo runner.** The project publishes no macOS binary of the runner. `forgejo/runner/macos/setup.sh` takes, in this order: the file given with `--binary` or `FORGEJO_RUNNER_BIN` (as it is), the runner on the medium (`make-media.sh --bundle-runner` builds it with Go), a runner found in the settings or on the `PATH`, `brew install forgejo-runner`, and `go install` of the version of the cluster. Except for the first, the version has to be `FORGEJO_RUNNER_VERSION` (default the version of `forgejo/runner/setup.sh`, 13.2.1): the workflows and the protocol of the server follow it; `FORGEJO_RUNNER_ANY_VERSION=true` takes any.

**Linux node (draft, not run on a Mac yet).** `install.sh --with-linux-node` runs a k3s agent node in a Lima virtual machine (`macos/linux-node/`, [README](macos/linux-node/README.md)); the lab link joins it to the cluster through `--join-script` and `--node-marker`, as on Linux.

**Installer package (draft).** `macos/make-pkg.sh [--medium DIR] [--output DIR] [--dry-run]` makes `gucefLab-<version>-<arch>.pkg` of a medium, the counterpart of the NSIS installer of Windows: a choices page (lab link and MCP services, Forgejo runner, Linux node) and, as its last step, `install.sh` of the medium for the user that is logged in (`/var/log/gucef-lab-installer.log`; the lab secret of the medium when it has one, else the machine waits for approval on the hub). It is made on a Mac (`pkgbuild`, `productbuild`); `--dry-run` writes only the working directory. Signing comes from the environment, and what is blank is not done: `GUCEF_MACOS_CODESIGN_IDENTITY` (programs, Developer ID Application), `GUCEF_MACOS_INSTALLER_SIGN_IDENTITY` (the package, Developer ID Installer) and `GUCEF_MACOS_NOTARY_PROFILE` (a `notarytool` keychain profile; notarizes and staples a signed package). An unsigned package opens through right click, Open.

Limits: a Mac is a `machine` of the lab (a k3s node only with `--with-linux-node`; no hub and no update service: it is updated by installing a newer medium), the Linux local LLM and CI gateway services are not part of it, and the MCP servers that need Docker (TrueForge, OpenHarness) are not offered. The lab link reads its settings from `settings.env` in its state directory (same keys as `lablink/config.env`).

## Packages

| Package | Files | Service |
|---|---|---|
| `gucef-k3s-scripts` | `/usr/share/gucef-k3s`: `agent-node`, `nvidia`, `host-node/set_inotify_limits.sh`, `host-node/open_firewall_ports.sh`, `llm/mcp`, `lablink` | |
| `gucef-mcp` | `/usr/lib/gucef-mcp`: the MCP server, its libraries, `local-agent.sh`, `README.md`, `gucefMcpLocalLlm.md` | `gucef-mcp` |
| `gucef-lablink` | `/usr/lib/gucef-lablink`: `gucefLabLink`, its libraries, `README.md`, `gucefLabLink.md` | `gucef-lablink` |
| `gucef-patching` | `/usr/lib/gucef-patching`: `GUPPatchingService`, its libraries and plugin list, the public key of the releases (`release-key.pub`); the postinst sets the service up, enables and starts it ([../patching/README.md](../patching/README.md)) | `gup-patching` |

The installed service has the same files in `/opt/<service>/current`, the READMEs included; the scripts and their
READMEs are in `/usr/share/gucef-k3s`.

The scripts are those of the checkout. Without a checkout around them they install the files of the packages instead
of building (`llm/mcp/install.sh`, `lablink/install.sh`; `--prebuilt DIR` does the same from a checkout), and their
settings are `/etc/gucef-mcp/settings.env` and `/etc/gucef-lablink/settings.env`. The packages hold files only:
the services are set up by those scripts, as `install.sh` of the medium and `agent-node/join.sh` run them. A package
upgrade brings a service that is set up to the new files (`--upgrade`); removing a package removes its service
(`uninstall.sh`); the state in `/var/lib` stays.

Versions are `1.<commits of the checkout>.<UTC time of the build>`.

## Signed releases and the update service

`make-media.sh <target> --release-repository DIR --release-key FILE` also publishes, with `PatchSetGenerator`, a signed release of every product (`gucef-lablink`, `gucef-mcp`,
`gucefMcpCi`, `GUPPatchingService`; channel `stable-<arch>`) into DIR, and puts the **public** key of FILE into the package `gucef-patching` (`release-key.pub`: the `.pub` file beside FILE, else
`PatchSetGenerator public-key`). The private key is never on the medium or the machines. Without `--release-key` the update service is installed and not started. After the first install of a machine, nothing is
installed by hand again: see "Updating the lab" in [../lablink/README.md](../lablink/README.md). `--windows-patching-bin DIR` adds the update service to the Windows setup program.

`--windows-bin DIR` (the bin directory of a Windows build of gucefLabLink: `gucefLabLink.exe` and its DLLs) adds
`windows/` with the setup program `gucefLabLink-<version>-setup.exe`, which installs the Windows service on a PC when run
as an administrator (`lablink/windows-installer`, CPack with NSIS; `makensis` is needed, Ubuntu: `sudo apt-get install
nsis`, otherwise a ZIP of the same files is made). By default it also includes the Forgejo CI runner component
(`forgejo-runner.exe`, `runner-sync.ps1` scheduled every 10 minutes via `gucef-lablink-runner-sync`, and
`forgejo/runner/windows/setup.ps1`) selectable in the NSIS Components page (or `/WITH_RUNNER` / `/NO_RUNNER`;
`--windows-runner-bin FILE` supplies a local `forgejo-runner.exe`, `--no-windows-runner` omits it). A medium made with
`--with-secret` also gets `windows/setup-with-lab-secret.cmd`. The Windows build itself cannot be made on the machine
that makes the medium; on Windows `lablink/build-installer.ps1` builds and packs in one go. A Mac has its own medium,
see "macOS" above.
