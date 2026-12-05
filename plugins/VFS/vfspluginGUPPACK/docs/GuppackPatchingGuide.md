# guppack Patching and Delta Update Guide

This guide is for the people who build the launcher, the patcher and the release tooling around guppack. It explains
how an update of a guppack is delivered and applied, what the reference implementation (the library `gucefGUPPACK` in
`platform/gucefGUPPACK`, which holds the format, and the plugin `vfspluginGUPPACK`, which presents packs as VFS archives)
can do for that today, and what has to be built. The format rules are in `GuppackFormatSpecification.md`; this guide
does not repeat them but names the sections it relies on (section 4.18 catalog, 7.4 rollback, 8.8 overlays, 10 patching).

## 1. The idea

A guppack is made so that an update moves as little data as possible and needs no secrets on the machine that applies it.

* Content is stored in **blocks** (64 KiB by default). A block is identified by its `blockId`, the SHA-256 of its stored
  bytes. Building is deterministic: the same input with the same settings and keys gives the same stored bytes, so a file
  that did not change gives the same blocks in the new generation.
* The index (entry table, block table, signed root) is small and public to a patcher. The signed root binds all of it with
  one signature. A patcher verifies what it receives with public keys only. It never needs a content key and never decrypts.
* A patch is therefore either **a small pack that sits on top of the installed one** (section 3), or **the blocks that the
  installed pack does not have yet** (section 4).

## 2. Who needs what

| Party | Needs | Never needs |
|---|---|---|
| Publisher (build machine) | the input files, the signing key, and for a protected pack the content key | nothing from clients |
| Server | static file hosting (HTTP range requests help, nothing else) | any key, any code |
| Launcher or patcher on the client | public trust anchors, the catalog, the files it downloads | content key, signing key |
| The game, when it reads the packs | trust policy, and for protected packs the content key | the signing key |

The content key belongs to the game, not to the patcher. A patcher that moves blocks or patch packs around never opens them.

## 3. Method A: patch packs (overlays), usable now

A patch pack holds only the entries that are new or changed, plus **tombstones** for entries that are gone. It names its
base by pack id and by the exact root digest of the base (section 8.8). The game mounts the base and its patches as one tree: for
every path the latest pack that has it wins, and a tombstone hides a path. The files of the base stay as they are on disk.

### 3.1 What the reference implementation provides

All classes below are in the library `gucefGUPPACK` (namespace `GUCEF::GUPPACK`, headers `gucefGUPPACK_<Class>.h`), except the
mount setting and the sealing of a prefix, which belong to the VFS plugin and the VFS.

| Part | Class or setting |
|---|---|
| Building a patch pack | `CGupPackBuilder` with `CGupPackBuilderSettings::overlay`, `basePackId`, `baseRootDigest`; `AddEntry()` for new and changed files, `AddTombstone()` for removed ones |
| The digest to bind | `CGupPackBuilder::GetRootDigest()` after `Finish()` of the pack that is the base, or `CGupPackIndex::GetRootDigest()` of a pack that is loaded and verified |
| Mounting a chain | the mount setting `guppack.patches` of the VFS plugin: a comma separated list of file names in the directory of the base, in the order of the chain. Without the VFS: `CGupPackLoader::LoadSet()` with the same list as a vector of names |
| Rules for a chain | `CGupPackSet`: each pack binds the one before it by pack id and root digest, same title and channel, a higher generation, a pack id that is new, every signature verified |
| Rollback records | `IGupPackStateStore` (with `CGupPackMemoryStateStore`), set on the trust policy |
| Release catalog | `CGupPackCatalog` (`Save()`, `Load()`), set on the trust policy with `SetCatalog()` |
| Keeping other mounts from shadowing the tree | `CVFS::SealPrefix( prefix, "guppack" )` |

A patch pack has to be **signed** (its base binding is part of the signed root), with the same key and channel as the base.

### 3.2 Publisher flow

1. Build the base once, signed, with an explicit pack id and generation 1. Keep the root digest.
2. For release N, compare the new input tree with the input tree of the previous release (file hashes). The files that
   are new or changed go into a patch pack, the files that are gone become tombstones.
3. Build the patch pack: `overlay = true`, `basePackId` and `baseRootDigest` of the pack that comes right before it in the
   chain (the base for the first patch, the previous patch for later ones), a pack id of its own (a pack name that is
   different gives a different derived pack id), a generation above that of the pack before it, the same title id,
   channel and signing key. Keep the root digest of this patch for the next one.
4. Write the catalog: one entry for **every** pack of the chain (base included) with its pack id, current generation,
   the minimum generation that is still acceptable, and its root digest. A policy that carries a catalog refuses a pack
   that the catalog does not list. Sign it with the release signing key, with a catalog version above the one before.
5. Upload the patch pack and the catalog. Nothing that was uploaded before is touched.

C++98 sketch (error handling left out):

```cpp
// the patch pack for release 2, on top of the base of release 1
CGupPackBuilderSettings s;
s.packName = "data-patch-2";                 // a different name gives a different pack id
memcpy( s.titleId, titleId, 16 );
s.generation = 2;                            // above the generation of the pack before it
s.security.sign = true;
memcpy( s.security.signingSeed, seed, 32 );  // or s.security.signer for an offline signer
s.security.channel = 1;
s.overlay = true;
memcpy( s.basePackId, previousPackId, 16 );
memcpy( s.baseRootDigest, previousRootDigest, 32 );

CORE::CFileAccess output( "data-patch-2.guppack", "wb" );
CGupPackBuilder builder( output, s );
builder.AddEntry( "game/level3.dat", changedFileBytes, size, entrySettings );   // new or changed
builder.AddTombstone( "game/old_level.dat" );                                    // gone
builder.Finish();
UInt8 rootDigest[ 32 ];
builder.GetRootDigest( rootDigest );         // what the next patch binds as its base
```

The tool `GucefArchiver create=` builds unsigned packs only. A publisher that makes signed packs and patch packs is a small
program over the builder API (or an option of `PatchSetGenerator`, see section 6).

### 3.3 Client flow (launcher and game)

1. The launcher downloads the catalog and the patch packs that it does not have, as ordinary files next to the installed
   base. It verifies nothing of the packs itself unless it wants an early check: the game verifies when it mounts.
2. At start the game sets its trust policy for the prefix, once, from compiled-in values:

```cpp
CGupPackTrustPolicy policy;
policy.SetRequiredProfile( 1 );                      // or the profile of the title
policy.AddTrustAnchor( publicKey, channel );
policy.SetStateStore( &store );                      // the application's record of what it accepted
// the catalog, checked against the same anchors, the expiry, the title, the channel and the stored catalog version
TGupPackCatalogPtr catalog( new CGupPackCatalog() );
catalog->Load( bytes, size, policy, channel, titleId, nowUtcMs, &store, error );
policy.SetCatalog( catalog );
CGupPackPolicyRegistry::Instance().SetPolicy( "/data", policy );
vfs.SealPrefix( "/data", "guppack" );               // nothing else can serve /data
```

3. The game mounts the base with the patches (`guppack.patches` = `data-patch-1.guppack,data-patch-2.guppack`). A chain
   that is not the chain (wrong order, another base, an old generation, another signer, an unsigned pack) makes the mount
   fail as a whole: no half updated tree. The launcher answers a failed mount by fetching the catalog again or by falling back to
   the previous chain, which it still has.

### 3.4 Properties and limits

* **Size of an update:** the new and changed files in full (recompressed, resealed), plus tombstones. A file that changes by
  a few bytes costs its whole size again. Use method B for large files that change in part.
* **No keys on the client for applying:** the patch is just files. The game needs its content key to read protected
  packs, as before.
* **Chain length:** every patch adds a lookup and an open file. Fold the chain into a new base now and then: build a
  complete pack of the current tree with the same pack id and a higher generation, list it in the catalog, and the old
  patches can go. Clients that follow releases one by one never download the whole base again until you do this.
* **Removal of old content:** a tombstone hides the path, the bytes stay on disk in the base until the base is rebuilt.
* **Rollback:** the state store records the highest generation accepted per pack and the highest catalog version.
  An old signed pack or an old catalog is refused. Keep the store where the user cannot edit it.

## 4. Method B: block level update with delta packs

For large packs where a release changes a small part of the data (for example one level of ten gigabytes), method A is
wasteful because a changed file is sent whole. The format supports a smaller unit: the block.

### 4.1 The principle

The new generation of the pack is built whole by the publisher, the same way as the first one. Blocks of unchanged data
have the same `blockId` as before. The client:

1. downloads the **new index** (the small index file in the split layout; the new signed root, signature table and
   sections) and verifies it with public keys (sections 4.3 and 10.2);
2. compares the `blockId` values of the new block table with those of the installed pack: the blocks that are not
   installed are the ones to fetch;
3. downloads exactly those blocks from the new volumes, as byte ranges (HTTP range requests on static files), each
   range being `storedSize` bytes at the offset that the new location map gives; each block is verified against its
   `blockId` before it is used (the location map is unsigned, it only says where to look, the hash decides);
4. writes the **new volumes** from blocks that it already has (copied as stored bytes) and the blocks that it fetched,
   writes the new index file atomically, and removes the old generation when the new one is complete (sections
   10.2 to 10.4: only append and replace, never change a block in place, journal, atomic swap).

No key is involved: blocks are copied and verified as opaque stored bytes. For a protected pack the patcher cannot read
content, which is the point.

### 4.2 What exists and what does not

| Part | State |
|---|---|
| Deterministic builds, so unchanged data gives unchanged blocks | built, tested (the reference packs are the same on every run) |
| Reading and verifying an index without keys | built (`CGupPackIndex`, signature first) |
| The block table with `blockId`, the location map, volumes with checked headers | built |
| Writing a new generation into new volumes | built: `CGupPackPackAssembler` writes the index file and the volumes of the new version from its signed index and the stored bytes of its blocks, in the order of the block table; the new files are made beside the installed ones |
| Refusing a delta for a base that is another pack, another generation or other content, before anything is written | built (`CGupPackDeltaReader::CheckBase()` with the identity of the installed pack, `CGupPackRootVersion`) |
| Journal, switch, recovery | built, with a journal file of its own next to the target (`CGupPackUpdateJournal`) and not the `UPDATE_JOURNAL` area of `LocalState`, which the reference code still reads and ignores: the new pack is made whole and replaced, so there are no free extents to track (section 4.6) |
| The block level updater: apply a delta to an installed pack or tree, verified against the signed index or the catalog digest, atomic, crash recoverable | built: `CGupPackDeltaApplier`, the `apply` and `recover` commands of `GucefArchiver` (section 4.3) |
| Overlay layers over a base pack, and their local compaction | built: `CGupPackLayerChain`, `CGupPackCompactor` and the mount setting `guppack.layers` of the plugin, the `compact` command (section 4.5) |
| Content defined chunking, so that an insertion in a large file does not shift all later blocks | built: the builder cuts with FastCDC when its settings ask for it (`VARIABLE_BLOCKS`, section 5.2.1 of the specification); with fixed blocks a change in the middle of a file that changes its length still changes every later block of that file, and the delta statistics report it |
| The delta pack (`.guppackdelta`, section 14 of the specification): the difference between two versions, signed, protected like the pack, with the blocks that the installed pack lacks | built: the generator (`CGupPackDeltaGenerator`, the `delta` command of `GucefArchiver`), the reader and verifier (`CGupPackDeltaReader`, the `inspect` command, the `guppackdelta` archive of the plugin) |
| Plain byte deltas (bsdiff style) inside a block | not defined for protected packs, see section 10.5 of the specification |

A delta pack is the transport of this method in one file: instead of the client comparing block tables and fetching ranges, the publisher (or the patching toolchain) makes one `.guppackdelta` from the two versions with `GucefArchiver delta=<file> base=<root> result=<root>`, and the client applies it to the installed pack after it checked that the installed pack is the base that the delta names. The delta carries exactly the blocks that the base lacks, sealed as the pack seals them, so no key is involved in carrying or applying it. Section 14 of the specification defines the file and the rules for applying it.

### 4.3 The block level updater

`CGupPackDeltaApplier` (and `GucefArchiver apply=<delta> target=<pack or directory> [out=<path>]`) applies a delta to what is
installed. The procedure is the same for a pack and for a tree, and the order of its steps is the safety of it:

1. **A cut update is recovered first** (`Recover()`): the journal next to the target says whether the earlier update is to be
   taken back (nothing was moved yet), completed (it was prepared: the new files are all there) or only cleaned up
   (committed).
2. **The installed version is identified and checked before anything is written.** A signed pack is identified by the digest of its
   signed root, everything else by the content catalog digest (section 14.3 of the specification; a signed pack is also accepted
   by its content when the delta names its base that way). `CheckBase()` gives the three refusals: another pack, another
   generation, other content, reported as different outcomes.
3. **The delta is checked.** It has to be loaded under the policy and, when it is signed, verified. A delta whose result is a
   signed pack has to carry the signed index of the result, which is verified against the trust anchors; instructions that do
   not fit what is installed (a path that is added and exists, a deletion of what is not there, a file that becomes a
   directory, a path that leaves the tree, another size than the base has) are refused, and every block that the delta
   refers to has to be available.
4. **The new version is made beside the installed one**, in `<target>.guppackstage`, from stored blocks (a pack: the blocks of the
   installed pack and of the delta, found by block id and checked against it; sealed blocks are moved and never opened, so
   the updater needs no content key for a pack) or from the instructions, file by file (a tree: the content is put together
   from the blocks of the delta and of the base, and every file is checked against the content digest that the delta gives).
5. **It is verified.** A pack is loaded under the policy, which verifies the signature, and its root digest has to be that of the
   result version. A tree gets the content catalog digest of its files and empty directories computed and compared to the digest of the result version.
   Nothing that fails here is installed.
6. **The switch.** The journal is written as "prepared" with the files to move, the old files go to `<target>.guppackbackup`
   and the new ones are moved into place (the one file of a pack in the single file layout is replaced by one rename, which is
   atomic), the journal is committed, and the backup, the stage and the journal are removed. Every write of the journal and every
   move is a numbered step that an observer sees.

A cancellation (`IGupPackUpdateObserver::OnProgress()` returning false, or `RequestCancellation()` on the future of the asynchronous
form) up to the switch, and every failure up to it, leave the installed version exactly as it was. The switch itself is not
cancelled. A cut at any step (the tests end the update at every step of its journal, for a pack, a pack in volumes and a tree, and
after each cut run the recovery, also cut at each of its own first steps) ends with the old version or the new one in place, never a
mixture, and no work files left. The update writes a whole new pack beside the old one: it needs free space for the new version, and
it does not append to a pack that is mounted (section 4.6 lists what this leaves for a later optimisation).

### 4.4 Targets and what each needs

| The delta makes | Installed | Result | Notes |
|---|---|---|---|
| a signed pack | a pack (single file or split) | a pack, in place or in a new place | needs the signed index of the result in the delta (`embedResultIndex`, the default); the pack may have sealed blocks and the updater needs no key for them; a pack with protected sections and a key table needs its key to be read at all |
| a directory (content catalog) | a directory | a directory, in place or in a new one | the files that change are made in the stage and moved in; a new directory is made whole and must not exist |
| a directory (content catalog) | a pack | a new directory | the pack is only read |
| a signed pack | a directory | not done | a tree is not turned into a signed pack |

When the installed version is not a pack and a delta refers to blocks of it, the blocks are made again from the files that the
delta changes, as the generator made them (chunking, block size and compression of the delta; for sealed blocks the key, which
is then asked of the key provider and refused clearly when there is none). A reference to a block of a stream compressed entry
cannot be resolved that way and is refused. The attributes of a file (its modification time) are not set on a tree.

### 4.5 Layers and compaction

A pack with an ordered chain of delta packs over it is **one tree** (`CGupPackLayerChain`, the mount setting `guppack.layers`),
as the layers of a container image are one file system: the caller never sees the layers.

* Every delta is checked against the version below it: the first against the logical identity of the base pack (by its signed
  root or its content, whichever the delta names), the others against the result version that the delta below them declares. A
  chain that has a layer out of order, twice, missing, of another pack or for other content is refused with the reason.
* An ADD or CHANGE gives the path the content of the instruction, a DELETE is a whiteout, an ATTRIBUTES instruction changes the
  modification time. A path that the layer below does not have cannot be deleted or changed, one that it has cannot be added,
  and a path is never a file in one layer and a directory in another.
* The blocks of a file are found by block id in the base pack and in the blocks that the deltas carry, so a read is served by the
  layer that holds the block, nothing is copied to put the layers together, and the mount time grows with the instructions of the layers.
* The mount names the layers explicitly (file names in the directory of the base pack, in order): `guppack.layers=l1.guppackdelta,l2.guppackdelta`
  on the archive type `guppack`, or the type `guppacklayers`. They are listed and not looked for: a directory can hold delta
  packs of other installations and of versions that were folded away, so a rule that picks files by their name would make a chain that nobody wrote down.
  Every layer is accepted under the policy of the application for the mount path, like the base pack. A chain that is not valid
  is not mounted, and `CVFS::GetLastMountFailureReason()` says why.

**Compaction** merges the chain into one pack of the same logical content, locally, without a download (`CGupPackCompactor`,
`GucefArchiver compact=...`). It is started by hand or when `CGupPackCompactionPolicy` says so: the number of layers (default
more than 8), the delta packs as a share of the base (50%), the share of the base that the layers replace or delete (30%), the
share of the blocks of changed files that lie outside the base, an estimate of the read amplification (the layers a read of a changed
file touches on average) and a mount time that the caller measured; 0 switches a threshold off, a chain without layers is never
compacted. Two ways to make the pack, which differ in the identity of the result:

* **Reassembled** (the default when the top layer carries the signed index of its result): the pack that the top layer makes, with the
  signature of its publisher; its signed root, and so its version identity, is the one of the top version, bit for bit, so a delta that
  was made for the next version applies to the compacted pack as it did to the chain. No key and no signature is involved.
* **Rebuilt** (the top layer has no signed index, or the settings ask for it): the merged content goes through the builder, with
  the chunking, block size, codecs and protection of the base unless overridden, signed with the key of the caller (the same
  `signingKeyFile` as the delta command). The pack has the pack id, title id and generation of the top version, and the content
  catalog digest of the top version, which a delta that names its base by content (the delta of a publisher that made its versions
  from directories) applies to. Its signed root is new, so a delta that names the top version by the signed root of the publisher does not apply to it.

A compaction is verified like an update (the signed root for a reassembly; for a rebuild the new pack is loaded under the policy and
gives back the content digest of every file of the chain), runs in the stage of a journal, and in place removes the layers in the same switch, so a cut
compaction is completed or taken back by the next recovery.

### 4.6 What is left to later steps

* The new pack is written whole. For the split layout the volumes that did not change could stay and only the new ones be added
  (section 10.2 step 6), and `FREE_EXTENTS` and the journal area of `LocalState` could be used; this saves the copy of the unchanged
  blocks of an update, and is not needed for correctness.
* The data of the new files is flushed, the journal and the renames are made durable (`WriteAtomically()`, a sync of the
  directory after a rename), but the file data is not synced one file at a time through the file access seam; after a power loss the recovery finds a damaged stage and takes the update back.
* The update path of the engine (gucefPATCHER and PRODMAN) that downloads the delta and chooses between a chain of deltas and a newer base is not built.

## 5. Choosing between the methods

| Situation | Use |
|---|---|
| Small and frequent content changes, hotfixes, many small files | A |
| Large files that change in part, big data packs, minimal download size | B |
| The client must never hold the signing key or content key | both |
| The tree of an installed game has to stay readable by the game at every moment, also while the update downloads | both: the old generation stays until the new one is complete |
| A mod or a user pack | neither: it is mounted under its own prefix and cannot patch the base (section 8.8) |

The two can be mixed: patch packs for the weeks between two releases, a rebuilt base with a block level update for a large release.

## 6. Fitting into gucefPATCHER and the release publisher

`gucefPATCHER` publishes a release as a manifest of whole files, content addressed, in a static repository, and the
launcher downloads what it does not have (see `gucefPATCHER_Design.md`; binary deltas are out of its scope). That works with guppack in two steps.

1. **Method A needs no change of the patcher.** A patch pack, the catalog and an unchanged base are files of the
   release tree. The base is the same file as in the release before, so it is not downloaded again; the patch pack is new and small. The only
   work is on the publisher side: build the patch pack and the catalog from the previous and the new input trees, and place them in the
   tree that `PatchSetGenerator publish --source` takes. A natural extension is a `--guppack` mode of the publisher
   that does this, so that a game team states the data directory and the signing keys and gets the patch pack.
2. **Method B needs a block aware transfer stage.** The planner already compares what is installed with what the release
   needs. For a guppack file it would read the new index (a normal blob of the release), compute the missing blocks as in
   section 4.1, and ask the transfer stage for ranges of the new volume files instead of the whole files. The releases stay
   static files on a plain web server. The manifest does not need new fields: the block table of the pack is the map.

Two different signatures are involved and are best kept apart: the release manifest signature of the patcher (what the
launcher installs) and the guppack signature (what the game accepts). They may use the same key pair, but the game must hold
only the public key and decide on its own policy.

## 7. Checks that a launcher integration should include

* Never delete the previous generation until the new one has been mounted and read successfully once.
* Apply a catalog only through `CGupPackCatalog::Load()` (it checks the signature, the expiry, the title, the channel and
  the catalog version), then store the catalog version with the state store.
* Treat a mount failure of a chain as "this release is not usable": do not fall back to listing files by hand.
* Keep patches and base in one directory, volumes next to their index file, named by the rules of section 3.4 of the
  specification. File names of patches in `guppack.patches` are names only, not paths.
* Do not give a mod or user pack the prefix of the game data.

## 8. Where to look in the code and the tests

* Patch chains, tombstones, wrong order, wrong base, old generation, forged signer: the overlay cases in
  `tests/gucefGUPPACK_TestApp/src/TestGupPackLib.cpp` (the tests with `ovbase`, `ovp1`, `ovp2`), and the mount of a chain
  through the VFS in `tests/vfspluginGUPPACK_TestApp/src/TestGupPack.cpp`.
* Release catalog and rollback records: the catalog and `rb` cases of `TestGupPackLib.cpp`.
* Split volumes and damaged volumes: the `split` cases of `TestGupPackLib.cpp`.
* Sealed prefixes: the `gpsealed` cases of `TestGupPack.cpp` of the plugin test application.
* Reference packs with their keys: `vectors/`.
* Delta packs: the generator, reader, binding and protection cases in `tests/gucefGUPPACK_TestApp/src/TestGupPackDelta.cpp`, the mount of a delta pack for inspection in `tests/vfspluginGUPPACK_TestApp/src/TestGupPackDeltaMount.cpp`, the reference delta in `vectors/vec_delta*`.
* The updater: the refusals, the cut at every step, cancellation, the asynchronous form, trees and the deltas that were made by hand in `tests/gucefGUPPACK_TestApp/src/TestGupPackUpdate.cpp`; the layers, the policy and the compaction in `TestGupPackLayers.cpp` of the same application; the mount of a pack with layers in `tests/vfspluginGUPPACK_TestApp/src/TestGupPackLayeredMount.cpp`.
