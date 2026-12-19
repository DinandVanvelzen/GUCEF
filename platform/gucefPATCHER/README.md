# gucefPATCHER

Distributes and installs releases: a publisher that writes signed releases into a repository, and an update engine that brings an install to a release.
Both work through gucefVFS only, so a repository can be a directory, a server or an archive. No third party dependency.

## The repository

| Class | Role |
|---|---|
| `CRepositoryLayout`, `CReleaseRepository` | the paths of a repository, and its content: products, channels, manifests and blobs that are named by their content |
| `CReleaseManifest`, `CChannelPointer`, `CSignedDocument` | the files of a release, the newest release of a channel, and the signature that both have |
| `CReleasePublisher`, `CReleasePublishJob` | make a release from a directory. The pointer of the channel is written last: a publish that fails changes nothing for the clients |
| `CReleasePromoter` | takes a release over from one channel to another without its blobs |
| `CRepositoryPruner`, `CRepositoryVerifier` | remove old releases, and check a repository |
| `CReleaseSigningKey`, `CTrustedKeySet`, `CKeyStatement` | the keys, those that a client trusts, and signed statements that replace or revoke keys |

## The update

| Class | Role |
|---|---|
| `CProductUpdater` | the whole update: check, plan, transfer, apply, health check. Each phase can be called on its own |
| `CInstallScanner`, `CReleasePlanner` | what is installed, and what has to change |
| `CTransferStage` | fetches and verifies the blobs, and goes on where it stopped |
| `CApplyTransaction`, `CApplyJournal` | change the install by renames with a journal: after a crash it is the old or the new release, never a mixture |
| `CHealthGate`, `IUpdateHealthProbe` | decide whether the new release stays or the old one comes back |
| `IUpdateTargetControl` | stops and starts what is updated |
| `IContentUpdateStrategy`, `CPackDeltaPlanner`, `CPackDeltaStage` | packs that are updated with deltas; the format is that of the library that registers the strategy |

The services and the user interface over it are in gucefPRODMAN and `tools/GUPPatchingService`.
