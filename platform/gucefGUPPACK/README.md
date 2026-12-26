# gucefGUPPACK

gucefGUPPACK is the platform module of the guppack format, the general format for bundling anything with any
application: the format, with everything that does not depend on the VFS. It reads and writes packs, gives block level
access to them, checks signatures and decrypts through the codec registry of gucefCORE, and builds packs. The VFS plugin
`vfspluginGUPPACK` is one consumer of it, the update engine `gucefPATCHER` links it for its guppack content update
strategy, and tools and other plugins use the same code directly, which is the single implementation of the parsing that
the format specification asks for.

* Module: `platform/gucefGUPPACK`, a shared library, namespace `GUCEF::GUPPACK`, headers `gucefGUPPACK_<Class>.h`,
  umbrella header `gucefGUPPACK.h`.
* Depends on `gucefMT` and `gucefCORE` only (not on `gucefVFS`, `gucefPATCHER` or `gucefDRN`). No third party code: compression, encryption and signatures are reached
  through the codec registry (`CORE::CCodecRegistry`), so a pack needs the codec plugins that its codec table names
  (for example `codecspluginZLIB`, `codecspluginMONOCYPHER`) to be loaded, as with the plugin.
* Tests: `tests/gucefGUPPACK_TestApp`.
* The format is specified in `plugins/VFS/vfspluginGUPPACK/docs/GuppackFormatSpecification.md`, publishing and patching in
  `docs/GuppackPatchingGuide.md` of the same plugin.

## Files are reached through a seam

The library never calls a native file API for the files of a pack. Every file (the index file, the volumes of the split
layout, patch packs, a volume that is created by the builder) is reached through `IGupPackFileAccess`:

| Method | Meaning |
|---|---|
| `OpenForRead( path )` | an `IOAccess` of an existing plain file, a NULL pointer when there is none (a directory, and where the implementation can tell a symbolic link or reparse point, is refused) |
| `Create( path )` | a new or emptied file, opened for writing and seeking |
| `FileExists( path )` | whether a plain file exists |

Implementations:

* `CGupPackNativeFileAccess` (in the library): files of the operating system through the file classes of gucefCORE.
  This is what tools and tests use, and what a loader or a volume opener uses when it is given no other.
* `CGupPackVfsFileAccess` (in `vfspluginGUPPACK`): the same seam over the files of a VFS, with VFS paths. Use it from code
  that holds VFS paths of packs, volumes or patch packs. A mount of a pack by the archive of the plugin does not use it:
  the VFS hands that archive the actual path of the pack file in the file system, as it does for every archive that is
  made from a file, so the archive uses the native one. A pack that is mounted from a resource (a pack inside another
  archive) is read through the `IOAccess` of the resource, and the split layout is refused there.

A pack can also be read from any `IOAccess` that the caller already has (`CGupPackLoader::LoadReader()`), without a file.

## Overview of the API

Reading and block access

| Class | Role |
|---|---|
| `CGupPackLoader` | the one way to open packs: a reader from an `IOAccess` or a file, or a whole set (a base and its patch packs) from a file, with the options of the consumer (cache budget, block verification, the path the policy is looked up by). `GetErrorMessage()` says why a load failed |
| `CGupPackReader` | the shared state of a loaded pack: the index, the cache of decoded blocks, range reads of volumes, `GetBlock()` (decoded bytes), `ReadRaw()` and `ReadSource()` (stored bytes), prefetching on the workers |
| `CGupPackIndex` | the parsed and checked header and sections: entries, blocks, volumes, names, extensions, the root digest, the signature |
| `CGupPackSet` | a chain of packs that serve one tree of paths (base and patch packs, tombstones); `ResolveFile()` turns a path into a global entry id, `GetReaderOf()` gives the reader and local entry |
| `CGupPackEntryIOAccess` | a read only, seekable stream over the plain bytes of one entry |
| `CGupPackDirectoryTree` (with `CGupPackDirectoryChild`) | the directories and files that a set shows, for listing |
| `CGupPackEntryDigest` | SHA-256 and MD5 of the plain content of an entry |
| `CGupPackFileVolumeOpener` | opens the volumes `<base>.<NNN>.gupvol` next to an index file through a file access |
| `IGupPackVolumeOpener` | the interface the reader uses to get volumes; implement it to serve volumes from anywhere |

Building

| Class | Role |
|---|---|
| `CGupPackBuilder` | writes a pack to an `CIOAccess` (single file) or to an index plus volumes (with a volume sink) from entries that are added one at a time; blocks are made on the workers, the output does not depend on their number |
| `CGupPackBuilderSettings`, `CGupPackSecuritySettings`, `CGupPackEntrySettings` | the settings of a pack and of an entry (compression scope and codec, block size and chunking, solid blocks, signing, encryption, hidden names, patch pack binding, a block observer): classes with private members, accessors and a copy that keeps the defaults; the secrets are wiped when the object is destroyed |
| `CGupPackChunker` | content defined chunking (FastCDC, section 5.2.1 of the specification), used by the builder when the settings ask for `GUPPACK_CHUNKING_CONTENT_DEFINED` and by anything that has to cut content as a pack does |
| `IGupPackBlockObserver`, `CGupPackNullOutput` | a builder that is given an observer sees every block (id, stored bytes, sizes, codec) before it is written; with the null output it makes blocks for content that has no pack |
| `IGupPackSigner` | signing with a key that is not on the build machine |
| `IGupPackVolumeSink`, `CGupPackFileVolumeSink` | where the volumes of a split pack are created |

Security

| Class | Role |
|---|---|
| `CGupPackTrustPolicy` | what an application accepts: required profile, trust anchors per channel, title and pack restrictions, minimum generation, state store, catalog, key provider |
| `CGupPackPolicyRegistry` | the policies of an application by mount path |
| `CGupPackKeyProviderRegistry` | the key providers of an application by name; the settings of a mount name a provider and never hold a key |
| `CGupPackCatalog` (with `SGupPackCatalogEntry`) | the signed release catalog |
| `IGupPackStateStore`, `CGupPackMemoryStateStore` | the record of the highest generation accepted per pack, against rollback |
| `IGupPackKeyProvider`, `CGupPackStaticKeyProvider` | content keys |
| `CGupPackCrypto`, `CGupPackCipher`, `CGupPackDecoder` | key derivation, signatures, sealing and opening of blocks, decoding of blocks, all through the codec registry |

Format

| Class | Role |
|---|---|
| `CGupPackFormat` | constants of the format (versions, section types, feature bits, flags), little endian helpers, canonical paths |
| `SGupPackHeader`, `SGupPackSectionEntry`, `SGupPackBlock`, `SGupPackEntry`, `SGupPackBlockLocation`, `SGupPackVolume`, `SGupPackLimits`, `SGupPackRootBlock`, `SGupPackDeltaBlockRef`, `SGupPackDeltaNewBlock` | plain value records that mirror the records of the specification (the reader keeps millions of them in vectors and reads their fields in its hot loops); these format records stay plain records. Everything with behaviour, and everything that is a setting, a result or a statistic, is a class with private members |

Delta packs (`.guppackdelta`, section 14 of the specification)

| Class | Role |
|---|---|
| `CGupPackDeltaGenerator`, `CGupPackDeltaSettings`, `CGupPackDeltaStatistics` | makes a delta pack from two roots, with the identity and security of a builder; returns the statistics (files by kind of change, blocks carried and reused, bytes, reuse and saving) |
| `IGupPackRootSource` | what a root is: its entries, its files, and for a pack its block table and stored blocks. Implementations: `CGupPackNativeRootSource` (a directory or a set of files, through gucefCORE), `CGupPackPackRootSource` (one pack that the caller loaded), and in `GucefArchiver` the VFS backed `CGucefArchiverVfsRootSource` (any archive that a VFS plugin mounts). The library does not depend on the VFS |
| `CGupPackRootEntry`, `SGupPackRootBlock` | one entry and one block row as a root source reports them |
| `CGupPackRootVersion`, `CGupPackVersionId`, `CGupPackContentDigester` | the logical identity of a version (a signed root digest or the content catalog digest), and the content digests that it needs, made on the workers |
| `CGupPackDeltaReader` | loads and verifies a delta pack: signature, trust policy, key, sealed sections; the header, the binding (`CheckBase()`), the instructions, the block references and the carried blocks (`ReadNewBlock()`, `ReadNewBlockPlain()`), the statistics |
| `CGupPackDeltaWriter`, `CGupPackDeltaEntry`, `CGupPackDeltaFormat` | the writer of the format and its records and constants; the generator uses the writer, a tool that makes deltas in another way can too |
| `CGupPackDeltaContentAccess` | a read only stream over the content that a delta gives an entry of the result, from the carried blocks and the blocks of a base pack |
| `CGupPackResultIndex` | the signed index of the result as a delta carries it: `Build()` from a loaded pack, `Verify()` against the policy |
| `CGupPackSingleFileSink` | a volume sink that is one file at a path: the output of the generator |
| `CGupPackWorkGroup`, `IGupPackWorkItem` | runs work items on the workers of the library (`CGupPackWorkers`) and waits for them; used for the content digests |

The block level updater, the layers and the compaction (section 14.14 of the specification, `docs/GuppackPatchingGuide.md`)

| Class | Role |
|---|---|
| `CGupPackDeltaApplier` | the block level update: `ApplyToPack()` (a delta that makes a signed pack is applied to a pack), `ApplyToTree()` (a delta that makes a directory is applied to a directory or a pack), `Recover()`, `LoadDelta()`, and the asynchronous forms `ApplyToPackAsync()` and `ApplyToTreeAsync()` that return a `CORE::CFutureResult` and run as a task of the task manager. The installed version is identified and checked with `CheckBase()` before anything is written; the new version is made beside the installed one, verified, and switched in with a journal |
| `CGupPackUpdateSettings`, `CGupPackUpdateOutcome`, `IGupPackUpdateObserver` | the settings (file access, trust policy, workers, observer), what an update came to (success, failure kind, message, the installed version, counts, the recovery that ran) and the observer that is told about the stages, can cancel up to the switch, and sees every step of the journal |
| `CGupPackUpdateJournal`, `CGupPackUpdateItem` | the journal file `<target>.guppackjournal` (begun, prepared, committed; written whole and atomically each time), the files that the switch moves, and the roll forward, the roll back and the clean up that a recovery carries out. A step of the journal can end the update, as a crash would, which is how the tests cut an update at every step |
| `CGupPackUpdateRun` | the part that the update and the compaction share: the outcome, the recovery of a cut update, the making of a pack from a signed index, the verification of the new pack and the switch |
| `CGupPackPackAssembler` | writes a pack (index file, and volumes for the split layout) from the signed index of a version and the stored bytes of its blocks: the signed sections are written as they were signed, only the location map and the offsets are new, so the pack carries the signature of its publisher |
| `IGupPackBlockSource`, `CGupPackLayerBlockSource`, `CGupPackTreeBlockSource` | where the blocks of a version come from, found by block id: the base pack and the blocks of the deltas of a chain, or (for a base that is a directory) the blocks that the content of the changed files makes, made again as the generator made them |
| `CGupPackLayerChain`, `CGupPackLayerEntry`, `CGupPackLayerMetrics` | a pack with an ordered chain of delta packs over it as one tree: every layer is checked against the version below it, whiteouts remove paths, directories merge, a file is read from the layer that holds its last version and its blocks from the layers that hold them; and the figures of the cost of the chain |
| `CGupPackCompactor`, `CGupPackCompactionPolicy`, `CGupPackCompactionDecision`, `CGupPackCompactionSettings` | the compaction of a chain into one pack, reassembled (the signed pack of the top layer, with the signature of the publisher) or rebuilt through the builder, in place with the removal of the layers in the same switch, and the policy with its thresholds (layers, size of the delta packs against the base, replaced content, blocks outside the base, read amplification, a measured mount time) |
| `CGupPackPackVersion` | the logical identity of an installed pack (the signed root or the content catalog digest) and `Match()`, which accepts a delta that names its base by either |
| `IGupPackJob`, `CGupPackJobData`, `CGupPackJobTaskConsumer` | the asynchronous updates as tasks of the task manager of gucefCORE, no thread of the library |

The file access seam has the operations that an update needs, beside `OpenForRead()`, `Create()` and `FileExists()`: `Rename()`,
`Delete()`, `DirectoryExists()`, `MakeDirectory()`, `DeleteDirectory()` and `WriteAtomically()`. An implementation that does not
have them keeps the defaults, which fail, and the updater then refuses before it writes anything. The native and the VFS backed
access have them.

Apply a delta to a pack, and compact a chain:

```cpp
GUCEF::GUPPACK::CGupPackUpdateSettings settings;
settings.SetPolicy( policy );                           // the trust anchors; a content key only for what has to be opened
GUCEF::CORE::CString error;
GUCEF::GUPPACK::TGupPackDeltaReaderPtr delta = GUCEF::GUPPACK::CGupPackDeltaApplier::LoadDelta( "update.guppackdelta", settings, error );
GUCEF::GUPPACK::CGupPackUpdateOutcome outcome;
if ( !GUCEF::GUPPACK::CGupPackDeltaApplier::ApplyToPack( delta, "game.guppack", "", settings, outcome ) )
    GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Not applied: " << outcome.GetReason() );   // outcome.GetFailure() says which refusal

GUCEF::GUPPACK::CGupPackLayerChain chain;               // a base and the layers over it, as one tree
chain.SetBase( basePack, true );
chain.AddLayer( layer1 );                               // refused with the reason unless it applies to the version below it
chain.AddLayer( layer2 );
chain.Build();
GUCEF::GUPPACK::CGupPackCompactionDecision decision;
GUCEF::GUPPACK::CGupPackCompactor::Evaluate( chain, GUCEF::GUPPACK::CGupPackCompactionPolicy(), 0, decision );
if ( decision.GetShouldCompact() )
    GUCEF::GUPPACK::CGupPackCompactor::Compact( chain, "game.guppack", "", layerPaths, GUCEF::GUPPACK::CGupPackCompactionSettings(), outcome );
```

Process wide

| Class | Role |
|---|---|
| `CGupPackGlobal` | the global systems of the library, made on first use: the workers and the policy registry. `Deinstance()` ends them |
| `CGupPackWorkers` | the pool (a thread pool of the task manager) that makes blocks ready ahead of the readers and builds blocks for the builder. `CGupPackWorkers::Deinstance()` stops only the workers |

The global systems also register the task consumer of the asynchronous updates with the task manager. A host that used the library calls `CGupPackGlobal::Deinstance()` before it ends or unloads the library. The plugin
stops only the workers when it unloads, which leaves the policies of the application in place.

## Using it

Read a pack from a file, without a VFS:

```cpp
GUCEF::GUPPACK::CGupPackLoader loader;                         // native file access
loader.SetBlockCacheBytes( 16 * 1024 * 1024 );
GUCEF::GUPPACK::CGupPackSet set;
if ( !loader.LoadSet( "game.guppack", patchNames, set ) )      // patchNames: names of files next to the base
    GUCEF_ERROR_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, "Not loaded: " << loader.GetErrorMessage() );

GUCEF::UInt32 id = 0, local = 0;
if ( set.ResolveFile( "data/config.json", id ) )
{
    GUCEF::GUPPACK::TGupPackReaderPtr reader = set.GetReaderOf( id, local );
    GUCEF::GUPPACK::CGupPackEntryIOAccess stream( reader, local );
    // stream is a seekable CORE::CIOAccess over the content of the entry
}
```

Block level access: `set.GetIndexOf( id )` gives the `CGupPackIndex` with the block table of the entry
(`SGupPackEntry::firstBlock`, `blockCount`), `reader->GetBlock( blockIndex )` the decoded bytes of a block,
`reader->ReadRaw()` and `ReadSource()` the stored bytes, and the `blockId` of every block is the SHA-256 of its stored bytes.

Make a delta pack:

```cpp
GUCEF::GUPPACK::CGupPackNativeRootSource base( "v1" ), result( "v2" );              // directories; or CGupPackPackRootSource over a loaded pack
GUCEF::GUPPACK::CGupPackDeltaSettings settings;
settings.GetBuilder().GetSecurity().SetSign( true );                                // and the seed, the channel; the pack id and generations for roots that are not packs
GUCEF::GUPPACK::CGupPackSingleFileSink sink( "update.guppackdelta" );
GUCEF::GUPPACK::CGupPackDeltaGenerator generator;
GUCEF::GUPPACK::CGupPackDeltaStatistics stats;
if ( generator.Generate( base, result, settings, sink, stats ) )
    GUCEF_LOG( GUCEF::CORE::LOGLEVEL_NORMAL, stats.Describe() );
```

Build a pack: make a `CGupPackBuilder` over an output (a `CORE::CFileAccess`, or any seekable `CIOAccess`) with
`CGupPackBuilderSettings`, call `AddEntry()` for every entry, `AddDirectory()` and `AddTombstone()` where needed, then
`Finish()`. For a pack in the split layout give the settings a `CGupPackFileVolumeSink`.

## Adding a consumer

1. Add `gucefGUPPACK` to the `Dependencies` and the `Linker` of the `ModuleInfo.xml` of the consumer (and nothing else is
   needed for the include path; regenerate the project files as described in `docs/agentguides/project-generation.md`). A consumer that is a
   plugin also names `gucefGUPPACK` in its link back module dependencies.
2. Include the headers it uses (`gucefGUPPACK_C...h`).
3. Choose the file access: nothing for the native one, an instance of `CGupPackVfsFileAccess` (or an implementation of
   `IGupPackFileAccess` of your own) for another source of files, and give it to the loader and the volume opener or sink.
4. Set the policies of the application in `CGupPackPolicyRegistry::Instance()` before packs that are signed or protected
   are loaded; without a policy for the path of the loader such a pack is refused.
5. Load the codec plugins that the packs use.
6. Call `CGupPackGlobal::Deinstance()` at the end, when the consumer is an application.

Current consumers: the strategy of the update engine (`CGupPackContentUpdateStrategy` of `gucefPATCHER`: it applies, recovers and makes the deltas of the release path for `GUPPatchingService`, `PatchSetGenerator` and the `Launcher`), `vfspluginGUPPACK` (the VFS archive, which also mounts a pack with delta packs over it as one tree, the archive of
delta packs and the archive writer) and `GucefArchiver`, which links the library for its `delta`, `inspect`, `apply`, `compact` and
`recover` commands and still reaches guppacks for `list`, `extract` and `create` through that plugin and the generic archive
interface of the VFS.

## Naming

The classes keep the names that the plugin gave them (`CGupPack...`, `IGupPack...`, `SGupPack...`); the file names have
the module prefix. The namespace is `GUCEF::GUPPACK`; the plugin keeps `GUCEF::VFSPLUGIN::GUPPACK` for its own classes and
refers to the library through the namespace alias `PACKLIB`.
