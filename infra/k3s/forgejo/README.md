# Forgejo

Forgejo on k3s using the official chart `oci://code.forgejo.org/forgejo-helm/forgejo` (version in `config.env`, default 17.3.2).

- Namespace `forgejo`, release `forgejo`.
- Data: PVC `forgejo-data-pvc` on storage class `longhorn-raid`.
- Database: `forgejo` database and role in `my-postgres` (namespace `postgresql`).
- HTTP LoadBalancer port 32001 (`FORGEJO_HTTP_PORT`), SSH LoadBalancer port 32002 (`FORGEJO_SSH_PORT`). Git over HTTP uses the web port.
- Registration disabled, repositories private by default, push-to-create enabled for users and orgs, Actions enabled.
- Organizations from `FORGEJO_ORGS` (default none; set in the gitignored `config.env`) are created private.

## Setup

Part of the main k3s setup (`../setup.sh`). To run it on its own, the components it depends on
must be installed first: Sealed Secrets (`../sealed-secrets/setup.sh`) and PostgreSQL
(`../postgresql/setup.sh`). `./setup.sh` checks for them and names the script to run when one is missing.

1. `./setup.sh` (idempotent). With no configuration it auto-detects the node address and the storage
   class, generates the admin and database passwords, and prints the next steps when it finishes.
2. Passwords are written to `secrets.env` and copied to `~/.config/gucef-k3s/forgejo-secrets.env`.
3. Optional: `cp config.env.example config.env` and uncomment settings (host name, ports, organizations).
   `config.env`, `secrets.env` and `sealed-secret.yaml` are gitignored.

## Secret keys (`forgejo-credentials`)

`DB_PASSWORD`, `username`, `password` (chart admin secret format), `GITHUB_TOKEN`.

## Uninstall

`./uninstall.sh` removes the helm release and keeps the PVC and database.
`./uninstall.sh --wipe-data` also deletes the PVC and the database.

## Workstation helpers

- `workstation/push-local-repos.sh <org> <dir>...` adds the remote `forgejo` (SSH `ssh://git@$FORGEJO_HOST:32002/<org>/<repo>.git`, or HTTP `http://$FORGEJO_HOST:32001/<org>/<repo>.git` when `FORGEJO_TOKEN` is set), pushes all branches and tags, verifies branch heads with `git ls-remote`, prints OK/FAIL per repo.
- `workstation/make-bundles.sh <outdir> <dir>...` writes and verifies `<repo>.bundle` per repo.

The SSH public key of the pushing user must be added to the Forgejo user (Settings, SSH/GPG Keys) before pushing over SSH.

## Actions runner (`runner/`)

`runner/setup.sh` installs a Forgejo Actions runner (`forgejo-runner` plus a privileged Docker-in-Docker sidecar) in the `forgejo` namespace. The top-level `setup.sh` runs it when `CI_ENGINE` is `forgejo` or `all` (see `../config.env.example`).

- Labels default to `gucef-linux` and `docker`, both running the job image `FORGEJO_RUNNER_JOB_IMAGE`. Empty (the default), that is the development image `ci/gucef-dev-base:latest` of the registry of Forgejo (`infra/k3s/gucef_dev/github_gucef_dev_base_image.dockerfile`: `node:20-bookworm`, which the actions run on, plus the compilers, cmake, ninja, ccache, packaging tools and the system development packages the modules build against, such as `libegl-dev`), and `FORGEJO_RUNNER_JOB_IMAGE_FALLBACK` (default `node:20-bookworm`) while the image is not in the registry. The Docker daemon of the sidecar pulls it from the service address of Forgejo (`--insecure-registry`, the registry speaks plain HTTP) with a `read:package` token of the CI bot, which `runner/setup.sh` makes once as the secret `forgejo-runner-registry`. `runner/setup.sh` builds and pushes the image itself when the registry lacks it (`registry/push-base-image.sh --build --forward`: docker and kubectl access are the only needs, no daemon setting and no token file), so a new cluster needs `runner/setup.sh` only. The label `gucef-android` runs the Android image `ci/gucef-android:<tag>` (`infra/k3s/gucef_dev/github_gucef_android_image.dockerfile`: the development image plus a JDK and the Android SDK, NDK, CMake and Gradle that `projects/Android/install-android-sdk.sh` installs at the versions of `projects/Android/versions.properties`; several GB). The tag is a hash of those inputs (`gucef_dev/android_image_tag.sh`), so `runner/setup.sh` is the only step: it builds and pushes the image when the registry lacks that tag (`registry/push-base-image.sh --android --build --forward`, which builds the development image first when docker lacks it), registers the label, and a rerun after a version change moves the runner to the new image. `FORGEJO_RUNNER_ANDROID` in `config.env`: `auto` (default; without docker on the machine the label is skipped with a note), `true` (a missing image is an error), `false`. The Android builds need an x86-64 node: the NDK has no ARM64 Linux host toolchain. Override all labels with `FORGEJO_RUNNER_LABELS` in `config.env`. Workflows select a runner with `runs-on: <label>`.
- Registration is automatic: the token comes from `forgejo actions generate-runner-token` and is stored in the secret `forgejo-runner-registration`. Changing the labels re-registers the runner.
- The Docker daemon MTU is derived from the pod network MTU minus 50. With the default Docker MTU of 1500 on a 1450 network, image pulls stall.
- A NetworkPolicy denies all ingress to the runner pod: the daemon listens on tcp 2375 without authentication.
- Job images are cached on the PVC `forgejo-runner-data-pvc`. `runner/uninstall.sh --wipe-data` deletes it.
- Other settings in `config.env`: `FORGEJO_RUNNER_CAPACITY` (default 2), `FORGEJO_RUNNER_STORAGE_SIZE`, `FORGEJO_RUNNER_VERSION`, `FORGEJO_RUNNER_MTU`.
- Compiler cache: the job containers have `/ccache` (`CCACHE_DIR`), a volume of its own (`forgejo-runner-cache-pvc`) on a scratch disk, so a job compiles only what no earlier job compiled. `FORGEJO_RUNNER_CACHE_STORAGE_CLASS` (default `jbod`, resolved by `gucef_service/scripts/resolve_storage_class.sh`; `none`, or no such class in the cluster: no cache), `FORGEJO_RUNNER_CACHE_SIZE` (default `100Gi`), `FORGEJO_RUNNER_CACHE_MAXSIZE` (default `80G`, what ccache keeps).
- Leftovers: the container `cleanup` of the runner pod removes, every hour, the job containers that are stopped and older than `FORGEJO_RUNNER_CLEANUP_AGE` (default `6h`), the volumes no container uses (the tool cache stays) and dangling images. The runner removes a job container itself; a restart of the node or the pod leaves it behind.
- `runner/setup.sh --dry-run` prints the manifests on standard output (the steps on standard error) and changes nothing; check them with `runner/setup.sh --dry-run | kubectl apply --dry-run=client -f -`.

## macOS runner (`runner/macos/`)
`runner/macos/setup.sh`, run on a Mac as the user the builds run as, installs a runner that takes the macOS cells of the build matrix: the label `gucef-macos:host`, so the jobs run directly on the Mac (macOS jobs cannot run in Linux containers). Idempotent: a rerun registers again only when the instance, the runner name or the labels changed, rewrites the files and reloads the launchd agent (`org.gucef.forgejo-runner`, a LaunchAgent: Xcode tools, the keychain and codesign need the session of a logged in user) only when they changed. `--dry-run` prints the steps, `--no-start` does everything but loading the agent.

- The address of Forgejo is `FORGEJO_URL`, or `http://FORGEJO_HOST:FORGEJO_HTTP_PORT` from `config.env` (copy `config.env` from the machine that installed the cluster, or set the variables).
- The address, the labels and the registration token come from the lab by themselves: the lab link of the Mac gets the solution `forgejo` from the hub (`LAB_RUNNERS="forgejo"` in `infra/k3s/lablink/config.env`, no list of machines, any number of other CI solutions by name next to it) once the Mac is approved (it says it is a Mac, and the hub makes the labels for it), and writes it to `~/Library/Application Support/gucef-mcp/runner/forgejo/`; the macOS medium sets the runner up from there (`install.sh --with-runner`), so nothing is typed. Without the lab link: `--token-file` or `FORGEJO_RUNNER_TOKEN`, `FORGEJO_URL`, or `kubectl` on the Mac reaching the cluster (secret `forgejo-runner-registration`), or make a token in the web interface (Site administration, Actions, Runners). The token is needed for the first registration only.
- Missing tools (cmake, node, which the actions run on, ccache, and Go to build the runner) are downloaded by `cluster-node-installation-media/macos/bootstrap-tools.sh`: no Homebrew and no administrator rights. The Xcode command line tools cannot be installed unattended: the script stops and names `xcode-select --install`.
- The Forgejo project publishes no macOS binary of `forgejo-runner`: the script uses `--binary`/`FORGEJO_RUNNER_BIN`, the runner next to the script (the installation medium carries one), the one in the settings directory or on the `PATH`, else `go install` of `FORGEJO_RUNNER_VERSION`. `runner/macos/test_setup.sh` tests the script, also without a Mac.
- Settings: `FORGEJO_RUNNER_MACOS_LABELS`, `_NAME`, `_CAPACITY`, `_DIR` (default `~/Library/gucef-forgejo-runner`: configuration, registration, work directory; the path must not contain blanks), `_AGENT_DIR`. Logs: `~/Library/Logs/gucef-forgejo-runner/runner.log`.
- The cell of the matrix is the toolchain `appleclang-macos` in `projects/ProjectGenerator.ini` (`Enabled`, then regenerate the CI files); while it is disabled no job asks for `gucef-macos`. The cell builds with the tools of the Mac as they are (`projects/CI/scripts/ci_cell.sh` installs no packages on macOS).
- `runner/macos/uninstall.sh [--purge]` unloads the agent and removes the plist; `--purge` also removes the settings directory and logs. Delete the runner in the web interface too.

## Image build runner (`runner/setup.sh --oci`)

A second runner, `forgejo-runner-oci`, builds container images and pushes them to the container registry of Forgejo. It is
isolated from `forgejo-runner`: its own Deployment, ConfigMap `forgejo-runner-oci-config`, PVC `forgejo-runner-oci-data-pvc`,
registration secret `forgejo-runner-oci-registration` and NetworkPolicy `forgejo-runner-oci-deny-ingress` (all ingress
denied). `runner/setup.sh` without `--oci` and the resources of `forgejo-runner` are unchanged by it; the matrix cells keep
running on `gucef-linux` and never reach the builder.

- Label `gucef-oci:host` (`FORGEJO_RUNNER_OCI_LABELS`, only `<label>:host` labels): the jobs run in host mode, as processes
  in the runner container. The runner has no container daemon. Changing the labels registers the runner again, as for
  `forgejo-runner`. Capacity `FORGEJO_RUNNER_OCI_CAPACITY` (default 1).
- A BuildKit daemon container (`FORGEJO_BUILDKIT_IMAGE`, default `moby/buildkit:<FORGEJO_BUILDKIT_VERSION>-rootless`, version
  pinned in `config.env.example`) listens on `127.0.0.1:1234` and on the socket `/buildkit-socket/buildkitd.sock` in an
  emptyDir that the runner container mounts as well. Its `buildkitd.toml` (from the ConfigMap) lists the registry
  `FORGEJO_REGISTRY_HOST` (default: the Forgejo host and `FORGEJO_HTTP_PORT`) as plain HTTP. Its cache is on the PVC.
- Name resolution: the registry answers an unauthenticated request with `Www-Authenticate: Bearer
  realm="http://worker.lan:32001/v2/token"` (the host of the Forgejo ROOT_URL), so BuildKit fetches its token from
  `worker.lan`. The pod gets `hostAliases` that resolve the names of `FORGEJO_REGISTRY_ALIASES` (default `worker.lan`) to
  the address of `FORGEJO_REGISTRY_HOST` when that is an IPv4 address; with a host name as `FORGEJO_REGISTRY_HOST` no
  aliases are written and the cluster DNS resolves the names. The nodes resolve `worker.lan` themselves and need nothing.
- The jobs find `buildctl` on their `PATH` (`/opt/oci-tools/bin`, also in `BUILDCTL`), and `BUILDKIT_HOST` and `REGISTRY_HOST`
  in the environment of the runner. An init container copies the static `buildctl` binary from the BuildKit image into an
  emptyDir, since the runner image has none. A job that does not inherit the runner environment sets
  `BUILDKIT_HOST=unix:///buildkit-socket/buildkitd.sock` itself.
- Job tools: the runner image is assumed to be Alpine based (it is built on the Forgejo Alpine image and has the busybox tools
  and `apk`). The entry point installs `FORGEJO_RUNNER_OCI_PACKAGES` (default `bash git curl python3 nodejs coreutils`) with
  `apk add` at every pod start, so the container runs as root (unprivileged, no privilege escalation) and needs the Alpine
  package mirrors at start. Actions written in JavaScript (`actions/checkout`) need `nodejs`. A job that needs more tools
  installs them with `apk add` itself.
- Registration: the secret `forgejo-runner-oci-registration` takes the token of `forgejo-runner-registration` when that
  exists (generating a new instance token can invalidate the earlier one, which `forgejo-runner` needs to register again);
  else a token is generated. The token passes through pipes only.
- `runner/setup.sh --oci --dry-run` prints the manifests; `runner/uninstall.sh --oci [--wipe-data]` removes the runner.

Security notes:

- Rootless BuildKit (`FORGEJO_BUILDKIT_MODE=rootless`, the default) runs as uid 1000 in user namespaces. It needs a node that
  allows unprivileged user namespaces: on Ubuntu 23.10 and later `kernel.apparmor_restrict_unprivileged_userns` is 1 by
  default and rootless BuildKit fails there. The daemon container runs with seccomp and AppArmor `Unconfined` (both filters
  block the mounts it makes inside its namespaces) and with `--oci-worker-no-process-sandbox` (build steps share the PID
  namespace of the daemon), as the upstream rootless example does. Bind the runner to a node that allows them with
  `FORGEJO_RUNNER_OCI_NODE` (a node with Ubuntu 22.04 allows them, one with Ubuntu 26.04 restricts them; both read from
  `/proc/sys/kernel`, not tested with a running daemon).
- `FORGEJO_BUILDKIT_MODE=privileged` is the fallback: a privileged daemon container (`moby/buildkit:<version>`), as the
  Docker-in-Docker sidecar of `forgejo-runner` is. A job can then reach a privileged daemon through the socket.
- Every job of this runner can use the builder and the registry credentials it is given: only image jobs are routed here
  (`runs-on: gucef-oci`); the matrix cells never run on it. The pod gets no Kubernetes API token.

## Container registry on the nodes (`registry/`)

The container registry of Forgejo (`http://<host>:32001/v2/`, plain HTTP) holds the images the CI builds, below the owner
`ci`: `<host>:32001/ci/<image>:<tag>`, with the tags `sha-<12 character commit>`, `scratch-<run id>` and `candidate`.
containerd on the nodes pulls them with a pull token (scope `read:package`), without a pull Secret per namespace.

- `sudo registry/setup-node.sh --token-file FILE [--registry HOST:PORT] [--user NAME] [--dry-run]`, once per existing node:
  writes `/etc/rancher/k3s/registries.yaml` (mirror endpoint `http://HOST:PORT`, `configs` auth with the user and the token
  of FILE; root, mode 0600) and restarts `k3s` on a server node or `k3s-agent` on an agent node, only when the file changed
  (running pods keep running; on the server node the API is away for the restart). An existing file with other entries
  is merged and its other entries stay (python3 with the yaml module; comments of the file are not kept); without that
  module an existing file with other content is refused and left alone. The token is never printed. Defaults:
  `FORGEJO_REGISTRY_HOST`, else `FORGEJO_HOST:FORGEJO_HTTP_PORT` of `config.env`; user `ci-bot`. `--file PATH` writes
  another file (tests); `--no-restart` only writes.
- New agent nodes: `agent-node/join.sh --registry-settings FILE` (or the environment `REGISTRY_HOST`, `REGISTRY_TOKEN`) writes
  the same file next to its `config.yaml.d/50-gucef-agent.yaml` and restarts the agent when it changed.
- The pull token: `./scratch-repo.sh --registry-token FILE` (see below). After `--rotate` every node needs
  `registry/setup-node.sh` again.
- `registry/push-base-image.sh --token-file FILE [--build] [--forward] [--minideb TAG] [--dry-run]` (`--build` builds the development image first) pushes the base images of the image builds
  once from a machine that has them in docker: `vanvelzen/github-gucef-dev-base:latest` as `ci/gucef-dev-base:latest`, and
  with `--minideb TAG` `bitnami/minideb:TAG` as `ci/minideb:TAG`. The token needs `write:package` for the packages of `ci`.
  The docker daemon must list the registry in `insecure-registries`; the script checks it and says what to change.
- Images are built and pushed with `infra/k3s/gucef_service/scripts/build_image.sh --builder buildkit --registry
  <host>:32001/ci --push` (its README, "Builder and registry"); a service file with `IMAGE_REGISTRY` makes the manifests pull
  them.

## CI scratch repository (`scratch-repo.sh`)

The matrix CI (`.forgejo/workflows/gucef-ci.yml`) also runs on unpublished work: a snapshot is pushed as a branch
`scratch/<machine>-<utc>-<sha>` to a normal writable repository and started with `workflow_dispatch` (inputs `force`,
`toolchains`, `cppStandards`, `products`, `mode` = `build` or `test`). The pull mirror of the published repository refuses
pushes, so the scratch repository sits next to it. `./scratch-repo.sh` (idempotent) sets it up:

- Bot user `ci-bot` (`FORGEJO_CI_BOT_USER`) with a random password, stored as `FORGEJO_CI_BOT_PASSWORD` in `secrets.env` and
  `~/.config/gucef-k3s/forgejo-secrets.env`. It is never printed.
- Private repository `ci/GUCEF` (`FORGEJO_CI_OWNER`/`FORGEJO_CI_REPO`; the owner is created as a private organization when
  missing), Actions enabled, `ci-bot` collaborator with write access.
- Its default branch is `scratch-home`, which holds no workflows: Forgejo takes schedules from the default branch, so the
  scratch repository builds what is submitted to it and nothing by itself. The mirror builds the published code on pushes
  and nightly.
- `ci-bot` collaborator with read access of the mirror (`FORGEJO_CI_MIRROR`, default the pull mirror in `repos.conf`), so the CI
  tools can say how the published code builds.
- Team `publishers` of the owner `ci` (permission `write`, all repositories, units `repo.code`, `repo.releases`,
  `repo.packages`) with `ci-bot` as member, created when missing; an existing team is kept as it is (a warning when it
  cannot write packages). Forgejo derives the package rights of an organization from team membership, as Gitea does
  (`GetOrgUserMaxAuthorizeLevel` and the package unit of the teams); a repository collaborator gets no access to the
  packages of the organization, so without the team `ci-bot` can neither push nor pull the container images of `ci`.
  This rule is taken from the Gitea semantics and verified only on the live system. When the team or the membership
  cannot be established the script warns and goes on; `--report-token`, `--registry-token` and `--gateway-token` repeat
  the warning.
- `--seed <git url or local repository>` pushes all branches and tags into it, once, while it is empty. Actions are off
  during that push, so it starts no CI run.
- `--report-token` gives `ci-bot` a new token with scope `write:package` (earlier ones of this script are deleted) and stores
  it as the Actions secrets `CI_REPORT_TOKEN` and `CI_REGISTRY_TOKEN` of the scratch repository (one token, two names: the
  report upload and the image push), and as `CI_REPORT_TOKEN` of the mirror. Without that secret the cells still build and write
  their reports, they only skip the upload. Run it once after the first setup, and again to rotate the token.
- `--gateway-token FILE` gives `ci-bot` an access token for the CI gateway (`gucefMcpCi --mode gateway`, see
  [../ci/mcp/README.md](../ci/mcp/README.md)) and writes it to FILE with mode 0600; the directory of FILE must exist.
  Scopes: `write:repository` (push and delete scratch branches, dispatch and cancel runs), `read:package` and
  `write:package` (read and delete the report packages of `ci-bot`). When FILE exists and is not empty nothing is done.
  With `--rotate` a new token is made and written even then, after which the earlier tokens of this option (named
  `ci-gateway-*`) are deleted; without it they stay valid. `ci/mcp/install.sh --role gateway` runs this option when the
  gateway has no token yet.
- `--registry-token FILE` gives `ci-bot` an access token with the single scope `read:package` and writes it to FILE with mode
  0600 (the directory must exist): the pull token of the nodes (`registry/setup-node.sh --token-file FILE`). Nothing is done
  when FILE exists and is not empty; `--rotate` makes a new one and then deletes the earlier tokens of this option (named
  `ci-registry-*`). A rotated token must be written to every node again.
- `--prune [DAYS]` deletes branches `scratch/*` whose head commit is older than DAYS days (default `FORGEJO_CI_PRUNE_DAYS`, 14).
- `--dry-run` prints the planned API calls and git commands without touching the cluster.

Example: `./scratch-repo.sh --seed https://github.com/<owner>/GUCEF.git --report-token`, later `./scratch-repo.sh --prune`.
Tokens are never printed; the gateway token exists only in FILE.

Reports: each matrix cell (`projects/CI/scripts/ci_cell.sh`) writes `ci-report/<cell>/report.json` (per product: status,
phase, exit code, seconds, log tail; in test mode per test application the failed test cases) and `<product>.log.gz`, and
uploads them with `CI_REPORT_TOKEN` to the generic package registry of `ci-bot`: package `ci-reports`, version
`<run id>-<cell id>`, for example `http://<host>:32001/api/packages/ci-bot/generic/ci-reports/<run id>-<cell id>/report.json`.
The upload is one function in `ci_cell.sh` (`upload_report`) and is still to be confirmed on the live Forgejo; upload
failures are warnings. Test applications listed in `projects/CI/matrix/test-skip.txt` are not run.

## Mirrors and CI repositories

`./setup.sh` also applies `repos.conf` (`sync-repos.sh`), sets up the CI scratch repository next to the mirror
(`scratch-repo.sh`), sets up artifact publishing (`publish-setup.sh`) and, when the CI server of this machine looks for the mirrored repository under another owner, updates
it (`../ci/mcp/install.sh`, with sudo). All of it can be run again at any time.

An open source project goes under the owner it has at its source, marked `public` in `repos.conf`: anyone who reaches
Forgejo can read and clone it without signing in.

## CI artifacts

CI publishes Debian packages, RPM packages, Conan packages and container images to the package registry of Forgejo.

| Build | Owner of the packages | Readable by | Kept |
|---|---|---|---|
| a published branch, built by the mirror | the owner of the mirror | everyone, when the mirror is public | until deleted |
| any other ref (a scratch build) | `ci-scratch` | signed in members | 24 hours (`FORGEJO_CI_SCRATCH_RETENTION_HOURS`) |

Each side has its own upload account: the scratch repository holds the token of `ci-bot`, which cannot write to the owner
of the mirror; the mirror holds that of `ci-publish`. The CronJob `package-retention` deletes expired scratch packages.

- **Debian**: one package per module, plugin and program, made by `projects/CI/scripts/ci_deb.sh` from the executable
  targets (`projects/CMake/targets/GUCEF_exe_*`, test applications left out). A program package depends on the packages
  of the libraries and plugins it needs, so installing it brings them; libraries are in `/opt/gucef/lib`, plugins in
  `/opt/gucef/plugins`, a program in `/opt/gucef/<program>` with a link `/usr/bin/<program>`. The mirror builds all of
  them (its variable `CI_PUBLISH_PACKAGES`,
  `FORGEJO_CI_PUBLISH_PACKAGES`); a manual run builds those its `packages` input names. To install from the feed of a
  public owner:

      sudo curl -o /etc/apt/keyrings/forgejo.asc http://<forgejo>:32001/api/packages/<owner>/debian/repository.key
      echo "deb [signed-by=/etc/apt/keyrings/forgejo.asc] http://<forgejo>:32001/api/packages/<owner>/debian bookworm main" | sudo tee /etc/apt/sources.list.d/forgejo.list
      sudo apt update && sudo apt install gucefchathub

  What a run builds follows from `Project.xml` and the commits (`projects/CI/scripts/ci_package_plan.py`): the version
  of a module is that of the last commit that touched its sources or a header it is compiled against, and a target is
  compiled only when the feed lacks the package of one of its modules at that version. Packages depend on the interface
  of a library (its headers), so a fix that changes no header replaces only the package of that library; `apt upgrade`
  picks it up. A scratch build builds everything it is asked for. `Project.xml` has to be regenerated and committed with
  a change of modules or dependencies; a build that makes a module `Project.xml` does not list fails.

- **Conan**: one Conan 2 package per library, plugin, static library and header location of those targets, made by
  `projects/CI/scripts/ci_conan.sh` when the workflow has the job `conan` (`cihelpergen:Matrix:ConanPackages`), from the
  recipes ProjectGenerator generates. It uses the same owners, the same token (`CI_REGISTRY_TOKEN`, written by
  `publish-setup.sh`; Conan sends it as the password of the user `CI_REGISTRY_USER`) and the same retention as the
  Debian packages: the registry of an owner is `http://<forgejo>:32001/api/packages/<owner>/conan`. The Conan packages of
  `ci-scratch` are deleted by the same CronJob. The settings of a package are part of its package id, so the feed holds
  one binary per profile. To use the feed of a public owner:

      conan remote add gucef http://<forgejo>:32001/api/packages/<owner>/conan
      conan install --requires=gucefcore/<version> -pr:h projects/CI/conan/profiles/gucef-linux-gcc -r gucef

  Another Conan server takes over with the repository variables `CONAN_FEED_URL` (published branches) and
  `CONAN_FEED_SCRATCH_URL`.

- **RPM**: the packages of the Debian feed as RPM packages, made by `projects/CI/scripts/ci_rpm.sh` with casing preserved
  (`gucefCORE`, `gucefCORE-devel`, `gucef-cmake-devel`, ...), the same layout, versions (release 1) and gates. Same owners, same
  token (`CI_REGISTRY_TOKEN`, sent as `Authorization: token`) and same retention; the repository of an owner is
  `http://<forgejo>:32001/api/packages/<owner>/rpm`, or `.../rpm/<group>` with the group `CI_RPM_GROUP`. A package is
  uploaded with `PUT .../rpm/[<group>/]upload`; the registry makes `repodata/` itself and signs it with the key at
  `.../rpm/repository.key`. Needs `rpmbuild` (package `rpm` or `rpm-build`) on the runner. The package sets are
  `gucef-set/<id>/set-rpm.xml` in the generic registry. To use the feed of a public owner:

      sudo dnf config-manager addrepo --from-repofile=http://<forgejo>:32001/api/packages/<owner>/rpm.repo
      sudo dnf install gucefChatHub

  ProjectGenerator reads the feed with the `rpm` package provider (`plugins/PROJECTGEN/ProjectGenRpmPackages`,
  `Type="rpm"`, `Url` the repository, `SetUrl` `.../gucef-set/{set}/set-rpm.xml`, `Distribution` `rpm` or the group).

- **Cargo**: the library, plugin, static library and header location modules of those targets as crates in the Cargo
  registry of an owner, `http://<forgejo>:32001/api/packages/<owner>/cargo`, made by `projects/CI/scripts/ci_cargo.sh`
  (helpers: `ci_cargo_tools.py`). Same owners, same token (`CI_REGISTRY_TOKEN`, sent as `Authorization: token`), same
  test gates and the same retention as the other feeds; the package sets are `gucef-set/<id>/set-cargo.xml` in
  the generic registry. The registry settings are the base URL above (`CARGO_FEED_URL` and `CARGO_FEED_SCRATCH_URL` take
  another registry with the sparse protocol), the token (`CARGO_FEED_TOKEN` or `CARGO_FEED_TOKEN_FILE`, default the
  package token) and the publish API (`CARGO_FEED_API_URL`, default the base URL). A crate preserves module casing
  (`gucefCORE`; non-`gucef`/`gup` modules get `gucef-<module>`), `gucef-cmake-dev` for the build files, and its version is
  `0.1.<commit time>` (`0.0.0-scratch<run>.g<commit>` for a scratch build). Layout of a crate, below `<name>-<version>/`:
  `Cargo.toml` (with the table `[package.metadata.gucef]` and an `include` list of the dirs that are carried), an empty
  `src/lib.rs`, `include/<module>/`, `lib/lib<module>.so*` or `.a`, `lib/cmake/<module>/` (the CMake package),
  `share/gucef/modules/<module>/ModuleInfo.xml` and `share/gucef/data/<module>/`. The dependencies of a crate are the
  crates of the modules its CMake package finds, with exact versions. A crate is made without `cargo`: the archive is
  written by `ci_cargo_tools.py` and uploaded with the publish API of the registry (`PUT .../api/v1/crates/new`).
  To use the registry with ProjectGenerator (`Type="cargo"`, `Url` the base URL, optional `SetUrl`
  `.../gucef-set/{set}/set-cargo.xml`, `Crates`, `TokenEnvVar`; see the README of ProjectGenerator), or with cargo:

      # ~/.cargo/config.toml
      [registries.gucef]
      index = "sparse+http://<forgejo>:32001/api/packages/<owner>/cargo/"

  Limitations. A crate holds prebuilt binaries that cargo neither builds nor checks: it is a transport for C++ consumers,
  not a Rust library. crates.io and other registries with a size limit refuse them; the Forgejo limit for Cargo packages
  (`[packages] LIMIT_SIZE_CARGO`) applies, and a debug build of a large library needs it raised. The binaries are Linux
  x86-64 RelWithDebInfo builds, stripped of their symbols (no split debug symbols), and symbolic links of a library stay
  links inside the archive. A registry knows one crate per name and version: a crate cannot be built for several
  platforms or compilers, so a feed per platform is needed. The sparse index and the publish API of Forgejo were not
  available for the verification of this feed: it was tested against a registry of static files and a stand-in of the
  publish API.

- **Container images**: those of `projects/CI/matrix/images.json`, as
  `<registry>/<name>-<deb|rpm>-cxx<NN>-<amd64|arm64>:sha-<commit>`, `candidate` and `latest`. With the image registry of the cluster (`../registry`) `<registry>` is that one, else
  `<forgejo>:32001/<owner>`; the images of scratch builds always go to `<forgejo>:32001/ci-scratch`. A run of the mirror,
  nightly, by a push or by hand, builds the images that changed since their `latest` and those the registry lacks; the
  input `images` of a manual run names others (`all`, `none`). Each is built as soon as the packages of its program exist:
  a product that fails to build does not hold back the others. An image of the kind `deb` installs the Debian package of
  its program and its dependencies, on the release they were built on; nothing is compiled for it. `publish-setup.sh`
  gives the login of the image registry to the mirror and to the repositories of `FORGEJO_CI_IMAGE_REPOS`.

- **Tests gate publishing**: before the packages job uploads anything, it runs the tests (`<module>_TestApp`) of the
  modules about to be published and of the modules that depend on them. A failed test holds back its module and every
  package, program and image that depends on it; everything else is published, and the run is marked failed. To publish
  despite failed tests, set the input `publishFailedTests` of a manual run (`publish_failed_tests` of the CI MCP), or for
  the runs of the mirror `FORGEJO_CI_PUBLISH_FAILED_TESTS=true` and run `publish-setup.sh` again. The report of the
  packages job lists what was published, held back or published despite which tests. Applications that cannot run on a
  CI runner at all belong in `projects/CI/matrix/test-skip.txt`.
