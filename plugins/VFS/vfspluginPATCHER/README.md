# vfspluginPATCHER

A VFS archive type `patcher` that presents one release of a patcher repository as a read only file tree: the release view of
design section 5.5 of gucefPATCHER. It is the one place where a repository becomes a file tree. Code that reads through the VFS
(`CVFS::GetFile`, `CVFS::FetchFileAsync`, the `vfs` URI scheme, the update engine copying into staging) reads the files of the
release without knowing about blobs, URLs or transports.

* The archive is mounted with the URI of a channel pointer (the view follows the channel) or of a fixed manifest. Mounting fetches
  the documents through the URI layer of gucefCORE, verifies their signatures and the sequence rules with gucefPATCHER, validates
  the manifest and builds an index of its files. A release that fails any check is not mounted.
* Names (stat, list, existence, sizes, digests, the executable bit) come from that index, in memory, without network.
* Bytes come from the content addressed blobs of the repository below `blobBase`, read through the URI layer by byte range, or
  fetched, decoded and verified whole.
* The archive is a remote archive of gucefVFS (`VFS::CVfsRemoteArchive` over `VFS::CVfsRemoteArchiveCore`): the rule of a thread that
  must not wait, background fetches and their events, the persistent block cache, pins, digest verification of complete files and
  the statistics are the generic layer's. The plugin supplies the release (`CPatcherViewBackend`) and the bytes
  (`CPatcherViewBlockSource`).
* The plugin is a thin adapter: the document model, the signatures, the layout of the repository and the rules of the documents are
  in gucefPATCHER (`CReleaseManifest`, `CChannelPointer`, `CSignedDocument`, `CTrustedKeySet`, `CRepositoryLayout`,
  `CReleaseDocumentRules`), which the plugin links.

## Mounting

The archive settings name type `patcher`. The VFS needs a non empty actual archive path for a mount by settings: give the pointer or
manifest URI there as well (it is not interpreted). What is mounted is given by the archive specific settings
(`"ArchiveSpecificSetting.<key>"` in a configuration, `CPatcherViewSettings` in code, `SaveToArchiveSettings()` writes them):

```cpp
VFSPLUGIN::PATCHERVIEW::CPatcherViewGlobal::Instance();       // when the application links the plugin; loading the plugin does the same

VFSPLUGIN::PATCHERVIEW::CPatcherViewSettings view;
view.pointerUri = "https://cdn.example.org/repo/";             // the repository root ...
view.product = "mygame";                                       // ... with product and channel
view.channel = "stable";
view.trustedKeys = "<64 hex digits of the Ed25519 public key>";

VFS::CArchiveSettings settings;
settings.SetArchiveName( "release" );
settings.SetArchiveType( "patcher" );
settings.SetActualArchivePath( view.pointerUri );
settings.SetMountPath( "/release/" );
view.SaveToArchiveSettings( settings );
if ( !VFS::CVfsGlobal::Instance()->GetVfs().MountArchive( settings ) )
    ...;    // the reason is logged; the typed route below gives it to the caller
```

The typed route gives the reason of a refusal: `CPatcherViewArchive::LoadArchive( const CPatcherViewSettings&, archiveName )` and
`GetLastLoadResult()` (`CPatcherViewLoadResult`: a code and a reason in words). The archive type is made known to the VFS by
`CPatcherViewGlobal::Instance()` or by loading the plugin (`GUCEFPlugin_Load` does the same); `Deinstance()` and the unload of the
plugin take it away again.

### Settings

| key | default | meaning |
|---|---|---|
| `pointerUri` | | a channel pointer. Without `product` and `channel` the URI of the pointer document itself (`<root>/<product>/channels/<channel>.json`, the root of the repository is what is before that path); with them the root of the repository, the pointer is found there with `CRepositoryLayout` |
| `manifestUri` | | a fixed manifest instead of a pointer: one release that does not change. Exactly one of `pointerUri` and `manifestUri` |
| `signatureUri` | the document URI + `.sig` | the signature file of the document `pointerUri` or `manifestUri` names. The signature of the manifest of a pointer is always beside the manifest |
| `product`, `channel` | | identifiers, given together. With a pointer: `pointerUri` is the root; with either form the documents must be of this product and channel |
| `trustedKeys` | | Ed25519 public keys as 64 hex digits, `;` separated |
| `trustedKeysFile` | | a VFS path of a text file with one public key (hex) per line; empty lines and lines that start with `#` are skipped. Taken together with `trustedKeys`; at least one key is needed |
| `blobBase` | `<root>/blobs/` | the URI of the blobs directory: `https://host/repo/blobs/`, `file:///path/blobs/`, `vfs:///<mount>/blobs/`. Needed when the root of the repository cannot be told: a manifest that is not at `<root>/<product>/manifests/<name>` |
| `minimumSequence` | 0 | the lowest sequence accepted: an anti-rollback floor the application keeps (for example the highest sequence it installed) |
| `maxDocumentBytes` | 268435456 | the largest pointer or manifest accepted; no more than one byte above it is read |
| `documentCodec` | `json` | the data store codec of the documents |
| `maxFiles` | 1000000 | the most files a manifest may have (at most the limit of the document rules) |
| `verifyBlobs` | true | every file is checked against the SHA-256 of the manifest (see Integrity) |
| `verifyInMemoryMaxBytes` | 67108864 | identity blobs up to this size are fetched whole and verified before a byte of them is served; larger ones are read by range. 0 reads every identity blob by range |
| `maxDecodedBlobBytes` | 536870912 | the largest blob the view decodes (zlib) or verifies in memory, at most 1 GiB. A zlib blob above it cannot be read (publish large files as identity, open question 3 of the design) |
| `blobMemoryMaxBytes` | 134217728 | the bytes of verified blobs and of the manifest kept in memory for reuse; the least recently used go first. A blob above it is handed to its reader and not kept |
| `listReleaseFiles` | false | whether `.release` shows in the listing of the root. It is reached by its path either way |
| `metadataTtlMs` | 600000 | how long the generic layer takes its metadata as current. The view changes only by `Refresh()`, which drops the metadata of the layer |
| `maxCachedEntries` | 16384 | records and listings the layer keeps in memory |
| `blockCacheFolder` | empty | the folder of the persistent block cache; empty: the default block cache of the VFS, if any |
| `blockCacheMaxBytes`, `blockCacheBlockBytes` | 0 | the bound and the block size of the cache when this mount opens its folder first; 0 is no bound and the default block size |
| `cacheIdentity` | `patcher:` + the URI mounted | the name of the release view in the block cache |
| `readAheadAfterBlocks`, `readAheadBlocks`, `maxBlocksPerFetch` | 2, 8, 16 | read ahead and run length of the layer |
| `maxBackgroundFetches`, `maxQueuedFetches`, `fetchThreadPool` | 8, 256, `VfsRemoteOps` | the background fetches of this mount |
| `refetchPinned`, `offlineListings` | true, true | as in the generic layer |

## The reserved directory

| path | content |
|---|---|
| `.release/manifest.json` | the manifest, exactly the bytes that were verified. Kept in memory as far as `blobMemoryMaxBytes` allows; when it was dropped it is fetched again from its URI and verified against its SHA-256 before it is served |
| `.release/pointer.json` | the channel pointer, exactly the bytes that were verified (not there for a fixed manifest) |
| `.release/release.json` | a summary, in the document codec: `format` (`gucef-patcher-release-view-v1`), `product`, `channel`, `sequence`, `version`, `createdUtc`, `expiresUtc`, `fileCount`, `totalSize`, `manifestSha256` |

A manifest with a file in `.release` (in any case: `.Release` is one directory on a case insensitive file system), or a file named
`.release`, is refused (`LOADRESULT_RESERVED_PATH`). The rules of the documents keep `.patch` for the engine.

## Behaviour

* **Read only.** `IsWriteable()` is false; storing, deleting, moving and opening for anything but reading are refused.
* **Files and directories.** A directory is every prefix of the paths of the manifest that ends at a `/`: a release has no empty
  directories. Paths are relative, `/` separated, compared byte for byte. Every file has the creation time of the release as its
  modification time. `GetFileMetaData()` (also through `CVFS::GetFileMetaData()`) sets `hasIsExecutable` and `isExecutable` from the
  manifest.
* **Revisions and digests.** The revision of a file is the SHA-256 of its content; `GetFileDigest()` is that SHA-256 (algorithm
  named, lower case), `GetFileHash()` its value. A file that a newer release did not change keeps its revision, so the block cache
  keeps what it holds of it and an open reader of it reads on after a refresh.
* **Blobs.** Blobs are named by the SHA-256 of the decoded content (`blobs/<aa>/<sha256>[.z]`, `CRepositoryLayout`):
  * *identity* blobs up to `verifyInMemoryMaxBytes` are fetched whole, checked against the size and the SHA-256 of the manifest and
    served from memory; larger ones are read by range, a run of the layer being the same bytes of the blob;
  * *zlib* blobs are fetched whole (at most `maxDecodedBlobBytes`), decoded with the `zlib` codec of the `CompressionCodec` family
    of the codec registry (codecspluginZLIB) into a buffer of exactly the size of the manifest (a blob that decodes to more fails,
    it does not take more memory) and checked;
  * what was fetched whole is kept by its SHA-256, bounded by `blobMemoryMaxBytes`: files that share content share one fetch.
* **Threads.** The calls of the archive are answered by the layer: a thread with the rule `FAIL` or `FAIL_AND_FETCH`
  (`VFS::CVfsThreadPolicyScope`) is never held up by a fetch: it gets `FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE` and, with
  `FAIL_AND_FETCH` and a block cache, a background job fetches the bytes. Mounting and `Refresh()` fetch documents on the calling
  thread; `Refresh()` is refused on a thread that must not wait (`LOADRESULT_WOULD_BLOCK`).
* **Transport.** Documents and blobs are read through `CORE::CUriResourceAccessor` of the scheme registry
  (`GetPartialResource()`): `file` and `data` are there with gucefCORE, `vfs` with gucefVFS, `http` and `https` when the application
  loads the web module that registers them. The plugin links no transport of its own. A mount through `CVFS::MountArchive()` holds the
  lock of the VFS while it loads, so documents named by a `vfs` URI are read with that lock held (it is reentrant for the thread);
  blobs are read later, by the reads.

## Refresh

`CPatcherViewArchive::Refresh()` fetches the channel pointer again. Bytes that are the ones of the pointer served are
`REFRESH_UNCHANGED` without anything else being fetched (the conditional fetch the URI layer allows: it has no conditional request).
A pointer of a higher sequence is verified as a mount verifies; when all checks pass the view switches to the new release as a whole
(`REFRESH_SWITCHED`) and drops the metadata of the layer. A lower sequence, or the sequence served with another manifest, is refused
(`REFRESH_REFUSED`, `LOADRESULT_ROLLBACK`); any other failure is `REFRESH_FAILED`. In both cases the release served stays.

Files opened before the switch: one whose content changed (or that is gone) fails from its next read that needs bytes it does not
hold with `FILESYSTEMACCESS_REMOTE_RESOURCE_CHANGED` and stays failed, the rule of the bridge; opening it again gives the new
content. One that did not change reads on. A refresh of a fixed manifest is `LOADRESULT_NOT_SUPPORTED`.

A caller that mounts the view through the VFS needs none of the classes of the plugin. `CVFS::RefreshArchiveWithResult( name, reason )`
(`VFS::CArchive::RefreshWithResult()`, which the view overrides) answers `VFS::REFRESH_CHANGED` for `REFRESH_SWITCHED`,
`VFS::REFRESH_UNCHANGED`, `VFS::REFRESH_FAILED` with the text of the load result in the reason for `REFRESH_REFUSED` and `REFRESH_FAILED`, and
`VFS::REFRESH_UNSUPPORTED` for a view that is not loaded; `CVFS::RefreshArchive()` is the bool form (everything but a failure is true).
A mount that is refused leaves the text of the load result (`LOADRESULT_SIGNATURE_REFUSED: ...`) in `CVFS::GetLastMountFailureReason()`
(`VFS::CArchive::GetLastLoadFailureReason()`, which the view overrides).

## Security rules

* No document is parsed before its signature is verified (`CSignedDocument::Verify()` for the expected kind, against the trusted keys,
  at the current UTC time); a document of another kind (a pointer signed as a manifest) does not verify.
* The pointer must be the one of the product and channel asked for and of the place it was read from; the manifest must have the
  SHA-256 the pointer names and be consistent with it (`CChannelPointer::IsConsistentWith()`).
* The manifest is validated with every rule of `CReleaseManifest::Validate()` (paths, digests, sizes, limits), may not have expired,
  and its sequence may not be below `minimumSequence` (nor, for a refresh, at or below the sequence served).
* Every byte of a file is checked against the SHA-256 of the manifest before it is served where the whole file is read at once:
  zlib blobs, identity blobs up to `verifyInMemoryMaxBytes` and the manifest document. A blob that does not match fails the read
  with `FILESYSTEMACCESS_RESOURCE_CORRUPT` and nothing of it is served.
* An identity blob above `verifyInMemoryMaxBytes` is read by range and cannot be checked before it is complete (the leaf hash
  sidecar of design 5.2 is not built). Its runs are hashed as they pass when they are read in order from the start, and the run that
  completes the file is withheld when the digest does not match; with a block cache the layer checks every complete file and empties
  a wrong one. A reader that reads such a file by ranges can be given bytes of a damaged blob before the damage is found; lower
  `verifyInMemoryMaxBytes` only as far as that is acceptable. `verifyBlobs` off turns all of this off (for a trusted local mirror).
* The `merkleRoot` of the manifest is not checked by the view (only the SHA-256).

## Limits

* The design limit is 1,000,000 files (`CReleaseDocumentRules::MaxFiles`). The index holds one record of 64 bytes per file plus the
  bytes of its path, sorted by path; a directory listing is made from it when it is asked for. The tests mount 100,000 files.
* While a mount verifies a manifest it holds its bytes, the data tree the codec makes of them and the manifest model; these go when
  the index is built. A JSON manifest of 1,000,000 files is some hundreds of megabytes: `maxDocumentBytes` bounds it.
* The documents and the index are in memory; a blob held whole takes its size until its last reader lets go.

## Plugins the application loads

`codecspluginMONOCYPHER` (Ed25519), `dstorepluginJSONPARSER` (the JSON codec of the documents), `codecspluginZLIB` (zlib blobs) and,
for `http` and `https`, the web module. Without the signature codec every mount is refused (`VERIFY_NO_CODEC`).

## Not in this version

Range verification with the leaf hash sidecar, the `btv2Root` of BitTorrent, a conditional request of the pointer (the URI layer has
none: the bytes are compared), several repositories with failover (design section 8, which the update engine does with several
mounts), events of a refresh, and a refresh that runs by itself.
