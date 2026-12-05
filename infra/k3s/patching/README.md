# Update service of the lab (gup-patching)

`GUPPatchingService` (`tools/GUPPatchingService`) updates the products of a lab machine from the signed releases the hub of the lab pushes: the lab link, the MCP
server, the CI client and itself. This directory holds what puts it on a machine; how the whole path works and how to use it is "Updating the lab" in
[../lablink/README.md](../lablink/README.md).

| File | |
|---|---|
| `install.sh` | installs the files (a version in `/opt/gup-patching`, the link `current`), the settings, the public key of the releases and the unit `gup-patching.service`, and starts it; run by the postinst of the package `gucef-patching`, idempotent; `--regenerate-settings` makes the targets again (a product was installed since) and keeps the section Hub |
| `settings.sh` | the generator of the settings file from what is installed on the machine (sourced; the rehearsal runs the same one) |
| `enroll-local.sh` | on the hub node: pairs the update service of the hub node with the hub, with a window the hub opens for the local machine; the other machines are enrolled by their lab link |
| `uninstall.sh` | removes the service, its install and its settings; `--purge` also the credentials of the pairing |
| `install.ps1`, `uninstall.ps1` | the same for Windows (not tested on Windows) |

Settings of the generator, in `/etc/gup-patching/install.env` (read by `install.sh`): `GUP_CHANNEL` (`stable`), `GUP_POLICY` (`downloadOnly`: a release is staged, its apply is the order of the hub; `manual`; `automatic`),
`GUP_SKIP_PRODUCTS`; see the head of `settings.sh`. The public key of the releases is `/etc/gup-patching/release-keys.txt`, one key per line: add a key to trust it, remove a line to stop trusting it.

```bash
systemctl status gup-patching
journalctl -u gup-patching -f
GUPPatchingService status configPath=/etc/gup-patching/GUPPatchingService.json      # what it runs and whether it is paired
sudo ./uninstall.sh [--purge]
```
