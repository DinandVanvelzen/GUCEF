# The image registry of the cluster

Holds the container images made here on a redundant network share, so that every node can always pull them again: also after
the kubelet removed an image because the disk of a node filled up, after a reinstall of a node, and for a node that is new.

| part | what it is |
|---|---|
| registry | [zot](https://zotregistry.dev) (one process, OCI image layout as files), on port 30500 of every node. The same port shows the web page: images, tags, sizes, delete |
| images | the folder `container-registry` on the share. The guard in the container refuses to start zot while the share is not mounted, and stops it when the share goes away, so nothing lands on the disk of the node |
| metadata | the small database of the web page on a local volume; zot makes it again from the images |
| keeper | rolls out a new `latest` to the workloads that follow it, and deletes old images once a day |
| nodes | `/etc/rancher/k3s/registries.yaml` with the address and the pull login, beside the registries that are in it. A node reaches the registry on its loopback address first |

## Install

```
infra/k3s/registry/install.sh
```

as your own user on the server node that mounts the share. One run does everything:

1. It finds the share, the node and the address and brings up the registry. sudo is asked for only for the image folder and the
   `registries.yaml` of k3s; k3s restarts once on each node, and running pods keep running.
2. `fill.sh`: the images the registry lacks, from docker (the version a workload runs, else the newest). It compiles none of our
   programs: CI makes their images from the versioned packages it publishes, the ones a native install uses.
3. `move.sh`: the workloads that run an imported image (`imagePullPolicy: Never`), or one from the Forgejo of `../forgejo`, take it from
   the registry. The list of changes is printed before the first one. Only image and pull policy change, so local settings, and two
   versions in one pod, stay.
4. The CI settings of Forgejo.

A second run changes nothing and needs no sudo. `../setup.sh` runs it before the components and once more after them. What a fresh
machine cannot have yet is no failure: an image that waits for the packages of CI, a node that is off, and Forgejo when it is not
installed are named, and a later run adds them. Without the share, docker or access to the cluster `install.sh` stops with one message
before it changes anything, and `setup.sh` goes on with the components.

A service that fails does not stop the others: the exit code is 1, the end of the output says what is open, and the next run does only
that. Run it again also after a change of `config.env` (settings: `config.env.example`) or when a node joined the cluster.
`install.sh --dry-run` checks the settings and says what would change; `--registry-only` leaves out the steps 2 and 3. Passwords are in
`secrets.env` (gitignored): log in to the web page as `admin`.

| workload | what `move.sh` does |
|---|---|
| with or without data | `latest`, followed by the keeper |
| with data, about to get another version, with `REGISTRY_BACKUP_JOB_<namespace>` in `config.env` | the backup CronJob of the namespace runs first, with the new image; when it fails nothing is changed. A later rollout of the keeper runs no backup: the schedule of the CronJob counts |
| with data, with `REGISTRY_PIN_DATA=true` in `config.env` | pinned to exactly the version it has: `<name>:<its tag>@<digest>`. `move.sh --latest <namespace>/<name>` lets it follow `latest`; back up its data first |
| pinned, and docker does not have the image it runs | left as it is; prints the command of `REGISTRY_MOVE_HINT_<namespace>` in `config.env`, which deploys a newer version |
| ran before and does not start with another version, or cannot pull | gets its old image back, and is reported |

`fill.sh --build <name>` builds an image that has no package of ours (`dev-base`, `jenkins-server`, `call-bridge`) from its Dockerfile
again; `fill.sh --from-docker <name:tag>` pushes one image.

`uninstall.sh` removes the registry and keeps the images and the passwords; it refuses while a workload uses an image of it.

## Image names, `latest`, and pinning a service

The name of an image in the registry says which variant it is, and every variant has a `latest` of its own:
`<name>-<deb|rpm>-cxx<NN>-<amd64|arm64>`, for example `asset-store-service-deb-cxx17-amd64`. An image without a C++ program of ours has
no `cxx` part (`jenkins-server-base-deb-amd64`). The deploy scripts take the plain name and add the variant: `deb`, C++17 and the
architecture of the machine, or what `IMAGE_FORMAT`, `IMAGE_CXX` and `IMAGE_ARCH` say. In CI, `format`, `cxx` and `arch` of the
image in `images.json` do.

Every build is pushed under a version of its own and as `latest`. The deploy scripts write
`<host>:30500/images/<image>:latest@sha256:<digest>` with `imagePullPolicy: IfNotPresent`:

- A pod names one exact image. A restart, an eviction or a move to another node starts the same version again, also a stateful
  service. A node that has the image needs no registry for it.
- A new version comes only by a rollout. The keeper makes one, within two minutes, when `latest` is another image. A service
  that converts its data at its start does so then, without anybody watching, and an older version may not read that data.

To pin a service: the annotation `gucef.org/follow-latest: "false"` on its Deployment keeps it on the version it has; an image
reference with a version or with the digest only (`<name>:<version>`, `<name>@sha256:<digest>`) is never changed by the keeper; for a
service of `gucef_service`, `IMAGE_REGISTRY_TAG` in its `service.env.local`. `REGISTRY_FOLLOW_LATEST=false` in `config.env` turns the
rollouts off for all.

## Retention

Once a day the keeper deletes an image when all of this holds: no pod, workload, old revision or job names its tag or digest;
it is neither `latest` nor `candidate`; it is not among the newest 10 of its name; it was pushed more than 90 days ago. When the
cluster or the registry does not answer completely, it deletes nothing. zot frees the space at least 24 hours later.

## CI

`install.sh` gives the mirror repository in Forgejo, and the repositories in `FORGEJO_CI_IMAGE_REPOS` of `../forgejo/config.env`, the
variables `CI_IMAGE_REGISTRY` and `CI_IMAGE_REGISTRY_USER` and the secret `CI_IMAGE_REGISTRY_TOKEN`. Every run of a published branch
(nightly, push, or started by hand) builds the images of `projects/CI/matrix/images.json` that changed since their `latest` or that
the registry lacks. An image of the kind `source` is compiled in `github-gucef-dev-base-deb-amd64:latest` of this registry (`fill.sh dev-base`).

## The image of the registry itself

It cannot be pulled from itself. `install.sh` puts it into `/var/lib/rancher/k3s/agent/images`, from where k3s imports and pins it at
every start, and keeps an archive in `container-registry/bootstrap` on the share.

## When something is wrong

| sign | cause |
|---|---|
| the pod of the registry restarts, `guard: not started: ... not on a network share` in its log | the share is not mounted on the node. It starts by itself when the share is back |
| `ImagePullBackOff` with `401` | the node has another pull password: run `install.sh` |
| `ErrImageNeverPull` although `ctr images ls` shows the image | the kubelet pulled the same image from the registry once, and refuses the imported name after that. Use the reference of the registry (`move.sh`) |
| a push fails with `unauthorized` | `secrets.env` of this checkout is not that of the registry: run `install.sh` |

The registry speaks plain HTTP with a login: use it in a trusted network only.

`tests/run_tests.sh` tests the kit without a cluster.
