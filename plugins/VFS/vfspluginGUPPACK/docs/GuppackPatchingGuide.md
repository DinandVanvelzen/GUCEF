# guppack Patching and Delta Update Guide

This guide is for the people who build the launcher, the patcher and the release tooling around guppack. It explains
how an update of a guppack is delivered and applied, what the reference implementation (the plugin `vfspluginGUPPACK`)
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

| Part | Class or setting |
|---|---|
| Building a patch pack | `CGupPackBuilder` with `SGupPackBuilderSettings::overlay`, `basePackId`, `baseRootDigest`; `AddEntry()` for new and changed files, `AddTombstone()` for removed ones |
| The digest to bind | `CGupPackBuilder::GetRootDigest()` after `Finish()` of the pack that is the base, or `CGupPackIndex::GetRootDigest()` of a pack that is loaded and verified |
| Mounting a chain | the mount setting `guppack.patches`: a comma separated list of file names in the directory of the base, in the order of the chain |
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
SGupPackBuilderSettings s;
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

## 4. Method B: block level update, format ready, not built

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
| Writing a new generation into new volumes | the builder writes whole packs; an updater that assembles volumes from old and fetched blocks is **not built** |
| Journal, free extents, `LocalState` writes (`RoCompatUpdateJournal`, `RoCompatFreeExtents`) | format defined, the reference code reads and ignores them, a writer is **not built** |
| Content defined chunking, so that an insertion in a large file does not shift all later blocks | defined (`VARIABLE_BLOCKS`), the builder uses fixed blocks and so a change in the middle of a file that changes its length changes every later block of that file. **Not built** |
| Plain byte deltas (bsdiff style) inside a block | not defined for protected packs, see section 10.5 of the specification |

A shape for the missing part, so that it is built once and shared: a class `CGupPackUpdater` in the plugin (or a library
of its own if the owner decides so) with an input of the installed pack, the verified new index and a block source, and an
output of the new files, using only the VFS for file access and the same parsing code as the reader (section 10.5 of the
specification requires one shared implementation). A block source is an interface with "give me the stored bytes of this
block of the new pack", implemented over the file system, over HTTP ranges, or over an archive of the release.

## 5. Choosing between the methods

| Situation | Use |
|---|---|
| Small and frequent content changes, hotfixes, many small files | A |
| Large files that change in part, big data packs, minimal download size | B (when built) |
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
  `tests/vfspluginGUPPACK_TestApp/src/TestGupPack.cpp` (the tests with `ovbase`, `ovp1`, `ovp2`).
* Release catalog and rollback records: the catalog and `rb` cases of the same file.
* Split volumes and damaged volumes: the `split` cases of the same file.
* Sealed prefixes: the `gpsealed` cases.
* Reference packs with their keys: `vectors/`.
