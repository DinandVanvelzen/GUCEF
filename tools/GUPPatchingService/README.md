# GUPPatchingService

The headless updater of the products of a machine. It runs the update coordinator of gucefPRODMAN over the targets of its
settings, as a console program, a Windows service or a systemd unit, and offers one-shot verbs for scripts and operators.

* The repositories are mounted as release views (`patcher` archives of vfspluginPATCHER, a VFS plugin the tool loads by name from
  its bootstrap file like the others; the tool does not link it): the channel pointer and the manifest are fetched and verified
  against the trusted keys before anything is read from them.
* Every target has an install directory of the file system that is mounted writeable in the VFS; the engine of gucefPATCHER
  installs side by side (`<install>/current`, earlier releases in `<install>/versions/<sequence>`), journaled, with a rollback
  when the health check of a new release fails.
* A repository that cannot be mounted (offline, unreachable, refused) is not fatal: its targets are unavailable, the mount is
  tried again with a doubling delay, and the targets run their policy once it is mounted. A mounted repository is refreshed at
  an interval, so a newer release is noticed without a restart.
* Services are stopped and started through systemd (`systemctl`, system or user scope), launchd (`launchctl`, macOS) or the Windows
  service control manager; a target that depends on another stops after it and starts before it.

## Environment

`GUP_CONFIG_PATH` and `GUP_BOOTSTRAP_CONFIG_PATH` name the settings file and the plugin list when `configPath=` and `bootstrapConfigPath=` are not given
(before the files beside the executable): a Windows service gets its environment from the service control manager (`patching/install.ps1` sets both), whether or not it
gets arguments.

## Command line

```
GUPPatchingService [--console] [options]                     the resident service
GUPPatchingService check  [<target>|all] [options]           is a newer release there
GUPPatchingService update [<target>|all] [options]           prepare and apply now
GUPPatchingService verify [<target>|all] [options]           rehash the install against its release
GUPPatchingService repair [<target>|all] [options]           verify, then fetch and apply what differs
GUPPatchingService status [<target>|all] [options]           the targets as JSON
GUPPatchingService validate [options]                        check the settings and stop
GUPPatchingService apply-self-update <target> [options]      the helper of a self update (see Self update)
GUPPatchingService launch <target> [options]                 start the product with its launch plan (see Launching)
GUPPatchingService pair --hub <host:port|discover> (--code <code> | --code-env <variable>) [--name <device name>]
                        [--hub-key <hex>] [--save-hub <host:port>] [options]
                                                             pair with a fleet hub once
```

| option | meaning |
|---|---|
| `configPath=<file>` | the settings; default `GUPPatchingService.json` beside the executable |
| `bootstrapConfigPath=<file>` | the plugins; default `GUPPatchingService_bootstrap.ini` (`_bootstrap_d.ini` for a debug build) beside the executable |
| `logFile=<file>` | the log file; default the `Logging.logFile` of the settings for the service, else `GUPPatchingService_log.txt` (a verb: `GUPPatchingService_<verb>_log.txt`) beside the executable |
| `minimalLogLevel=<n>` | the level of the log file; default the one of the settings |
| `--console` | the service in a terminal, logging to it |
| `--verbose` | a verb also shows the log lines on the console, not only its answers |
| `--help` | the usage |
| `--hub <host:port>` | `pair`: the pairing listener of the hub (its host and pairing port), or `discover` to look for it on the local network |
| `--code <code>` | `pair`: the one-time code of the pairing window the operator opened on the hub (`K7QM-3XRD-9HTV-W2PA`; case and dashes do not matter) |
| `--code-env <variable>` | `pair`: the code is in this environment variable of the process, not on its command line (which every user of the machine can read): what `gucefLabLink` does when it pairs a machine by itself |
| `--hub-key <hex>` | `pair`: the static key of the hub (64 hex digits) the pairing has to prove; another key refuses it, and nothing is kept. Without it the key of the settings (`Hub.key`) |
| `--save-hub <host:port>` | `pair`: after the pairing the section Hub of the settings file is enabled with this session address, the key that was pinned and the device name; only that section of the file changes. A running service reads it at its next start |
| `--name <device name>` | `pair`: the name of the device at the hub, 1 to 64 characters; default the `name` of the section Hub, else the host name |

Exit codes: 0 done, 1 failed (settings refused, a repository unavailable, a job failed, a release rolled back, damage found by
`verify`, a pairing the hub refused or did not answer, a `launch` that did not start the product or whose product ended with a
code other than 0), 2 usage (an unknown verb, option or target; `launch` of a target without a launch plan; `pair` without
`--hub` and `--code` or with a code that is no pairing code).

The verbs run the same coordinator as the service, without schedules and without staying. `check`, `update`, `verify` and
`repair` are requests of that coordinator, the kind of request a hub orders too: they queue with the same caps (at most two
`verify` or `repair` jobs at once), a `repair` never runs beside a target it depends on or that depends on it, it stops the target and
its dependents before the files change and starts them after, in the order of the dependencies, and it takes the lock of the install
like an apply; a target that is the update service itself (`selfUpdate`) is repaired by the verb, never by a request of the
service that runs. A verb answers per target, in the start order, when all of them are done: `update` applies at once, ignoring
the policy, the schedule and the maintenance window, but never the dependency rules; `update` and `repair` first finish or undo
what an interrupted apply left. Their answers go to the console through the GUCEF console logging (on Linux the terminal, or
standard error with `GUCEF_CONSOLE_LOGGER=stderr`); `status` writes one JSON object, of this content:

```json
{"targets":[{"id":"svc","product":"gup-svc","channel":"stable","state":"ready","available":true,"installedSequence":2,
 "installedVersion":"1.0.2","external":false,"handedOver":false,"availableSequence":2,"lastError":"","badSequences":["3"]}],
 "repositories":[{"id":"lab","mounted":true,"lastError":""}]}
```

`state` is one of `notInstalled`, `updateAvailable`, `preparing`, `prepared`, `applying`, `verifying`, `ready`, `failed`,
`unavailable`; `badSequences` are the releases whose apply was rolled back here (not tried again until a higher one is
published); `external` is true while the install is one of a package or script (installed sequence 0, version `external`,
see [Packages and the update service side by side](#packages-and-the-update-service-side-by-side)); `handedOver` while the
apply of a self update is with its helper. The object `hub` tells the pairing as the credential store has it: `enabled`, `discovery`, `paired`, `deviceId`,
`hubKeyFingerprint`, `state` (`off`, `unpaired` or `paired`; a verb has no link of its own) and `lastError`.

### Launching

`launch <target>` starts the product of the target with the launch plan of its settings (the section `launch` of the target) and
reports the process id; with a plan that waits for the exit it reports the exit code, which is the exit code of the verb (0 when
the product ended with 0, else 1). A target without a plan answers that it has none (exit code 2). The plan is part of the
target and is checked with the settings (`validate` says what it starts on this platform):

```json
"Targets": [ { "id": "lablink", "installPath": "/opt/gucef-lablink", "repositories": [ "hub" ],
  "launch": { "executable": "bin/gucefLabLink", "arguments": [ "--role", "machine" ], "workingDirectory": "bin",
              "environment": { "GUCEF_HOME": "/opt/gucef-lablink/current" }, "waitForExit": false, "detach": true,
              "platforms": { "windows": { "executable": "bin/gucefLabLink.exe" }, "linux-arm64": { "arguments": [ "--role", "machine", "--arm" ] } } } } ]
```

* `executable` and `workingDirectory` are paths below the content root of the install, the directory of the active release (for
  the side by side layout `<installPath>/current`), so the plan names the same file in every release; a path that is absolute,
  has a drive or leaves the install with `..` is refused. The executable is made a native path from the file system mount of the
  install (`CVFS::GetNativePath()`) and has to be a file there; the working directory defaults to the content root.
* `arguments` are handed over one by one, `environment` is set on top of the environment of the tool.
* `waitForExit` (default false) makes the launch last as long as the product runs and report its exit code; `exitTimeoutMs`
  (default 0: no limit) ends the product when the wait takes longer. `detach` (default true) starts the product in a session of its own with
  no terminal, standard streams or descriptors of the tool, so it outlives the tool; the verb starts a product it does not wait for
  detached whatever the plan says, and a product that is not detached ends with the tool.
* `platforms` are entries keyed by `CORE::GetPlatformName()` (`linux`, `windows`, `macos`, ...) or by that name, a dash and
  `CORE::GetArchitectureName()` (`linux-arm64`). The entry of the platform and then the entry of the platform with the
  architecture change the plan: they replace `executable`, `workingDirectory`, `arguments` (also an empty list), `waitForExit` and
  `detach` where they give them and add to `environment`. A plan without an `executable` of its own is valid when the entries
  give one for the platforms it is for.

The launch is a task of a thread pool of the task manager (`PRODMAN::CProductLauncher`, over `CORE::CProcess`); launching is local
only: a fleet hub cannot order it.

## The resident service

1. The settings are loaded and checked as a whole; a refusal ends the start with the reason (exit code 1).
2. The directory of the settings file is mounted read only at the VFS path `config`, so a `trustedKeysFile` of
   `config/release-keys.txt` is the file `release-keys.txt` beside the settings.
3. The install directories and the repositories are mounted, every target is recovered (an apply that was interrupted is
   finished or undone), the targets with `updateOnStart` run their policy.
4. From then on a timer (`pulseIntervalMs`) drives the mounts (retries, refreshes) and the coordinator (schedules, requests).
   A repository that becomes available, or serves a newer release, starts a policy run of its targets: a check for `manual`,
   a prepare for `downloadOnly`, an update for `automatic` whose apply waits for the maintenance window.
5. On SIGTERM or SIGINT (a stop of systemd, Ctrl+C) the service stops at its next tick: checks and prepares are cancelled, an
   apply under way gets `shutdownApplyWaitMs` and is rolled back after it, and the process ends with 0.

Health, through `CServiceHealthRegistry`: a liveness check (`coordinator`), a readiness check (`recovery`: not ready until the
recovery of every target ran, a warning while an apply is under way), one check per target (`target:<id>`: a warning,
degraded but ready, while the target is unavailable or failed) and, with the section Hub enabled, the check `hub` (a warning
while the link is not up: not paired, the hub not reached, the device refused, a hub without fleet support; it never fails,
the targets update by their own policies without a hub). With `Health.httpEnabled` the endpoints `/health/live`,
`/health/ready`, `/health/started` and `/info` of `CServiceHealthHttpEndpoints` are served on `bindAddress:port`
(default `127.0.0.1:47820`, off by default).

## Settings

The settings file is JSON with one section `GUPPatchingService`, the model `PRODMAN::CUpdateServiceSettings`. A section or value
that is not known is refused. `config/GUPPatchingService.example.json` has every section; `config/GUPPatchingService.json` is
the default (no targets).

| section | values |
|---|---|
| top level | `pulseIntervalMs` (100), `shutdownApplyWaitMs` (60000) |
| `Pools` | `maxParallelPrepares` (2), `cpuPool`, `cpuThreads`, `ioPool`, `ioThreads`, `jobPool`: the thread pools of the engine for every target |
| `Repositories` | a list: `id` (UTF-8 allowed, no spaces or slashes), `type` (`patcher`), `source` (`uri`, the default, or `hubShare`, see [The share of the hub as a repository](#the-share-of-the-hub-as-a-repository)), `share` (`hubShare`: the share at the hub, default `releases`), `mountPath` (`repositories/<id>`), `retryInitialMs` (5000), `retryMaxMs` (300000), `refreshIntervalMs` (300000, 0 for never), and the mount settings of vfspluginPATCHER: `pointerUri` or `manifestUri` (not for `hubShare`), `trustedKeys` and/or `trustedKeysFile`, `product` with `channel` (required for `hubShare`), `blobBase`, `minimumSequence` and the cache and fetch settings of its README |
| `Targets` | a list: the settings of `PRODMAN::CUpdateTargetSettings` (`id`, `product`, `channel`, `kind` `service`/`process`/`stdioClient`/`none`, `serviceName`, `dependsOn`, timeouts, `healthType` `none`/`file`/`process`/`external` with `healthParams`, `scheduleCron`, `windowStartUtc`/`windowEndUtc`, `policy`, `forcePush`, `applyMode`, `selfUpdate` (the target is this service: see Self update), `installLockPath` (the lock file; default `<installPath>/.update.lock`), `engine`) plus `installPath` (a directory of the file system), `repositories` (ids, in order of preference), `updateOnStart` and `installLock` (default true: take the lock of the install, see below). The product and channel default to those of the first repository; the install root defaults to `installs/<id>` |
| `ServiceControl` | `command` (the systemctl or launchctl program, default `systemctl`, `launchctl` on macOS), `scope` (`system` or `user`); ignored on Windows |
| `SelfUpdate` | how the helper of a self update is started: `launchCommand` (empty: `systemd-run` on Linux, none elsewhere; `none`: start the helper directly, detached), `launchOptions` (a list of options of the command before the unit name; with the scope `user` and none given, `--user`), `copyToHelperDirectory` (true), `keepCopies` (1) |
| `Health` | `httpEnabled` (false), `bindAddress` (`127.0.0.1`), `port` (47820, 0 for a free one), `checkDetails` (`automatic`, `included`, `omitted`), `checkIntervalMs`, `stalenessMs` |
| `Hub` | the link to a fleet hub (below): `enabled` (false), `discovery` (`mdns`: also look for the paired hub on the local network; `explicit`: only the addresses), `addresses` (`host:port` of the hub's session listener, tried before what the pairing gave), `key` (64 hex digits: the hub must have this key at pairing and later), `service` (`gucef.patch`) and `session` (`gucef-lab`): the DRN service and session of the hub, `credentials` (`hub`: the slot of the device credentials), `credentialDirectory` (the encrypted credential store; empty: `$APPDATADIR$/GUPPatchingService/Auth`), `name` (what the node announces and pairs with; empty: the host name), `discoveryServiceType` (`_gucef-patch._tcp`), `pollIntervalMs` (60000), `reconnectBaseMs` (500), `reconnectMaxMs` (30000), `refusedRetryMs` (3600000), `unsupportedRetryMs` (3600000), `discoveryIntervalMs` (60000) |
| `Logging` | `logFile`, `minimalLogLevel`, `maxRolloverFiles` (10) |

An `external` health check is an HTTP GET: `healthParams` `url` (http or https), `expectedStatus` (200) and `timeout` in
milliseconds (5000). It never blocks the update: the request runs on a thread pool and the check answers pending until it ended.

## Plugins

The bootstrap file loads `dstorepluginJSONPARSER` (the settings, the release documents), `codecspluginMONOCYPHER` (Ed25519),
`codecspluginZLIB` (zlib blobs), `vfspluginPATCHER` (the archive type `patcher`: required, the tool refuses to start without it),
`vfspluginDRN` (the share of the hub; needed for a repository of the source `hubShare`, optional otherwise) and optionally
`httpclientpluginCURL`. A repository that cannot be mounted gives the reason of the archive: the VFS carries the failure of the
plugin (for example a signature that does not verify) to `CVFS::GetLastMountFailureReason()`, and a refresh answers
changed, unchanged, failed or unsupported (`CVFS::RefreshArchiveWithResult()`), so the tool and the mounts of gucefPRODMAN need
none of the classes of the plugin. `http://` repositories and health URLs use the native HTTP client of gucefWEB, which the tool links;
`https://` needs a TLS provider of the native client (Linux: the OpenSSL of the system), the curl plugin, or on Windows the
WinHTTP backend.

## Packs delivered by deltas

A target that holds a guppack can be updated by the deltas of the release instead of the whole pack. The target turns it on in its `engine` settings, and the section `contentUpdate` names the keys that packs and deltas are accepted under:

```
"contentUpdate": { "trustedPackKeys": [ "<64 hex digits: the public pack key>" ], "channel": 1, "requiredProfile": 1 },
"Targets": [ { "id": "game", ..., "engine": { "packDelta": { "enabled": true, "maxChainLength": 8, "maxChainPercentOfBase": 90, "minimumBaseBytes": 1048576 } } } ]
```

The strategy of the guppack kind is a class of gucefPATCHER (`CGupPackContentUpdateStrategy`), registered on the registry of the service with `CContentUpdateRegistry::RegisterGupPackStrategy()` and the keys of this section. The engine fetches the deltas of the chain (verified against the signed manifest), the pack library gucefGUPPACK applies them to a copy of the installed pack in the stage of the update, the result is verified against the manifest, and the normal journaled apply puts it in place. Whatever goes wrong with a delta (damaged, not trusted, not for this pack, no room) ends in the whole pack of the release being fetched. `update` says how many packs were made from deltas, the bytes saved and the packs fetched whole with the reason, `status` has `packDeltas` per target, and `repair` always fetches the base. A cut update of a pack by the library is recovered when the next job starts. A pack in volumes is fetched whole. The release key and the pack key are different keys.

## Packages and the update service side by side

The packages `gucef-mcp` and `gucef-lablink` (and `ci/mcp/install.sh`) install into `/opt/<name>` as a directory per
version (12 hex digits) and a `current` link; the service installs as the real directory `/opt/<name>/current` with earlier
releases in `/opt/<name>/versions/<sequence>`. Both can update one install: neither breaks the other and a release is not
applied twice.

* **Adoption.** An install the service did not make (a `current` link or directory it has no record of) becomes its
  baseline, `external`: it owns no file of it and deletes nothing of it. The first update retires it to
  `versions/external-<time>-<fingerprint>`, which is the rollback target: a directory is moved there; a link is removed and
  the install it led to is copied there (its relative target would point nowhere from `versions/`), the version directory
  of the package stays untouched. A release that is not healthy is rolled back to that copy, which is `current` again as a
  directory. The newest `keepVersions` such installs are kept.
* **A package upgrade** behind the back of the service is noticed at the next job (the link is where the service had a
  directory): that install is the baseline. A release the service accepted before is not installed over it again; only a
  higher sequence is. A package install that holds exactly the files of the release is accepted as installed, without a stop.
* **The lock** `<installPath>/.update.lock` keeps the two apart. The service holds it for the whole of an apply (stop,
  switch, start, health) and a recovery, not for the preparation; busy, the apply waits and is tried again on the next
  tick, a verb fails with "an install script or another updater holds the update lock". The install scripts take the same
  lock (`host-node/update-coexistence.sh`, `flock`), keep it until they end, and wait up to `GUCEF_UPDATE_LOCK_WAIT` seconds
  (600) before they refuse with a message. `"installLock": false` on a target turns the service's side off.
* **The scripts** move a `current` directory of the service to `versions/package-<time>` before they put their link there,
  and prune only their own 12-hex version directories.

The package `gucef-patching` (made by `make-media.sh`) installs the service: `patching/install.sh` makes the install in
`/opt/gup-patching` (a version directory and the `current` link, as the other packages), the settings
`/etc/gup-patching/GUPPatchingService.json` from what is installed on the machine (`patching/settings.sh`: a target per product, force push accepted, the
policy `downloadOnly`, health by the running process, the section Hub on and waiting for its pairing), the public key of the releases in
`/etc/gup-patching/release-keys.txt` (the file `release-key.pub` of the package), and the unit `gup-patching.service`, which it enables and starts; the
hub node pairs its own service at once (`patching/enroll-local.sh`). The service stays optional: the packages install and update the products
without it, and `config/gup-patching.service.example` is the unit as a file to adapt. `make-media.sh --release-repository DIR --release-key FILE` publishes a signed release per product, so that
a hub (`gucefLabLink --patch-repository DIR`) shares them and the service on the nodes updates from it: the channels carry
the architecture (`stable-amd64`, `stable-arm64`).

## Self update

A target with `"selfUpdate": true` is this service. Its prepare is the ordinary one; its apply is not done by the service:
the service hands it to a helper, this executable as `GUPPatchingService apply-self-update <target> configPath=... logFile=...`
started outside the control group of the service (on Linux `systemd-run --collect --quiet --unit=gup-self-update-<time>`, so
stopping the service does not stop the helper; elsewhere a detached second process) and stays in the state `applying`. The
helper runs from a copy of the tree of the running executable in `<installPath>/.patch/helper/<time>/` when that is below the
install, stops the service, switches `current`, starts it, and waits for the health of the target (give the target
`healthType` `external` with the health endpoint of the service); a new service that is not healthy is rolled back (stop,
switch back, start the old release) and the sequence is recorded as bad. A lock that an install script holds keeps the hand
over back. The log of the helper is `<directory of the settings>/GUPPatchingService_apply-self-update_log.txt` (or the
`logFile` of the settings with `.apply-self-update.txt`). A verb is a process of its own and applies a self update target
itself, so `GUPPatchingService update self` also installs it the first time.

## Platforms

* **Linux**: a systemd unit runs `GUPPatchingService --console configPath=/etc/gup/GUPPatchingService.json` (`--console` sends
  the log to the journal as well), `Type=simple`, `KillSignal=SIGTERM`, `TimeoutStopSec` above `shutdownApplyWaitMs`. Services
  are controlled with `systemctl`; the updater must not run inside the control group of a unit it restarts.
* **Windows**: installed as a service (`sc create GUPPatchingService binPath= "C:\...\GUPPatchingService.exe"`). Whether the
  service control manager hands `binPath` arguments to the application is not verified yet (service hosting notes, section
  8.5), so the service reads `GUPPatchingService.json` and the bootstrap file beside the executable; `configPath=` works in
  console mode (`--console`) and for the verbs. Services are controlled through the service control manager. The tests of the
  tool use a fake `systemctl` and the termination signal and run on POSIX systems.
* **macOS**: the jobs of launchd are controlled with `launchctl` (`print`, `kickstart`, `stop`). `stop` ends a job as it
  runs: launchd starts one again whose definition keeps it alive.

## The fleet hub (force push)

A hub (the LabLink hub) can force a node to update a target to a named
release now. An order is a trigger, never a payload: the node prepares from its own repositories, which verify the release as
always, and carries the order out only when the manifest it verified is the one the order names. A target takes part only with
`forcePush` `accept` (the default is `refuse`: such a target is left alone and reported `REFUSED`).

1. Pairing, once: an operator opens a pairing window on the hub and gives the code to the node:
   `GUPPatchingService pair --hub hub.lab:47831 --code K7QM-3XRD-9HTV-W2PA`. (A machine of the lab does not need an operator for this:
   once the hub approved it, its `gucefLabLink` asks the hub for the code and runs this verb itself with `--code-env`, see "Enrollment
   of the update service" in the README of `gucefLabLink`.) The node proves it knows the code, the hub proves
   its static key, and the device credentials (device id and key, the device token, the pinned key of the hub, its endpoints) go
   into the encrypted credential store of the section Hub. The code is a secret: it is never logged and not passed on to the
   environment; the process list shows it while `pair` runs, as for any argument, and it is good for one pairing only. Exit
   code 0 paired, 1 refused or not answered, 2 usage.
2. With `Hub.enabled` the resident service keeps one session to the hub (`PRODMAN::CFleetHubLink` over the coordinator and a
   `PRODMAN::CUpdateCoordinatorFleetHandler`): it announces its device id as its machine id with the fleet targets, reports the
   states of the orders and asks for pending orders at the poll interval, and offers the service `gucef.patch.Node` over the same
   session for the hub to push `Prepare`, `Apply` and `Abort`. Only the hub whose key was pinned at pairing may push.
3. It heals by itself: a lost link is reconnected with a jittered backoff and the node announces itself again; a hub that is away
   at the start is reached once it is there; a node that is paired while the service runs links without a restart. A hub that
   refuses the device (revoked) ends the link, logged once, tried again after `refusedRetryMs`; a hub without fleet support is
   tried again after `unsupportedRetryMs`. Updating by schedule goes on whatever the hub does.

An order has a kind (contract `gucef.patch` 1.1, `kind` of the order document): `update` (the default, all of the above), `verify`
and `repair`. They work on what the target has installed and stage nothing: the node checks that the target accepts force push and
has the release the order names (the sequence and the digest of the manifest, or any release when the order names none), reports
it prepared at once, and carries the work out as the apply step of the order, so waves, canary, the failure threshold and the
deadline work as for an update. A `verify` ends `DONE` when the install is intact and `FAILED` when files differ (the detail names
them, the install is not changed); a `repair` restores them with the target and its dependents stopped and started around it and
ends `DONE` with the files it restored. A node that does not know a kind (a node of contract 1.0 announces none) is recorded
`REFUSED` by the hub, with the reason, and is told nothing. Launching is not a kind of order.

The records of the orders are kept per target in `<install>/.patch/fleet-orders.json`; an order that was under way when the service
stopped is resumed at the next start (a `verify` or `repair` that was under way is reported `FAILED`: the hub orders it again).

Seam: `CPatchingServiceApp::GetCoordinator()` is the coordinator of every target, `GetHubLink()` the link while the resident service
runs with the section Hub enabled, `GetHubShares()` the shares of the hub it mounts, `GetMounts()` tells where the repositories stand.

### The share of the hub as a repository

A hub that runs with a release repository (`gucefLabLink --patch-repository DIR`) shares it as the DRN share `releases`
for its paired nodes. A repository of the source `hubShare` reads it: the share is mounted over the session of the link to
the hub (`PRODMAN::CFleetHubShareMounts` on the connection of `PRODMAN::CFleetHubLink`, not over a connection of its own,
which the hub would count as a second session of the device), at the VFS path `hub-shares/<share>`, and the release view
of the repository is mounted over it. It names no URI of its own, but the product and the channel:

```json
"Repositories": [
    { "id": "hub", "source": "hubShare", "product": "gucef-lablink", "channel": "stable",
      "trustedKeysFile": "config/release-keys.txt", "refreshIntervalMs": 60000 },
    { "id": "mirror", "pointerUri": "https://repo.example.org/releases/", "product": "gucef-lablink", "channel": "stable",
      "trustedKeysFile": "config/release-keys.txt" }
],
"Targets": [ { "id": "lablink", "installPath": "/opt/gucef-lablink", "repositories": [ "hub", "mirror" ], "forcePush": "accept", ... } ],
"Hub": { "enabled": true, ... }
```

* It needs the section Hub enabled (the settings are refused otherwise) and the plugin `vfspluginDRN`.
* The repository is mounted while the share is online: when the link is up, right away, without waiting for the retry
  delay. While the hub is away (not reached, refused, the link not up yet, or the node not paired) the repository is
  unavailable with the reason, and its mount is taken away when the share goes offline, so a target that lists another
  repository after it reads from that one meanwhile (the releases are verified the same way from every source). It is
  mounted again by itself once the hub is back.
* The verbs (`check`, `update`, ...) run without a link to the hub: for them such a repository is unavailable.
* The release a pushed order names is read from the sources of the target as any release: an order needs no
  repository of the source `hubShare`, but with one the hub is the source as well as the trigger, and a fleet update
  needs no other hosting.
