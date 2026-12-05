# GucefArchiver

Lists, extracts and creates archives through the GUCEF VFS (any archive type that a VFS plugin provides), makes, applies and
inspects delta packs of the guppack format, and compacts a pack and the delta packs over it. Options are `key=value` pairs;
`help=true` prints the summary below. The exit code is 0 when the work was done and 1 when it was not.

## Archives

| Command | Parameters |
|---|---|
| list or extract | `archive=<file> [archiveType=<type>] [list=true] [extract=true] [outputDir=<dir>] [overwrite=true]` |
| create | `create=<archive file> input=<directory> [archiveType=<type>] [compression=none\|deflate\|<family/type>] [compressionLevel=<n>] [scope=block\|stream]` |

## Delta packs

`delta=<output.guppackdelta> base=<root> result=<root>` writes the difference between two versions of a pack (format: section 14
of `plugins/VFS/vfspluginGUPPACK/docs/GuppackFormatSpecification.md`). A root is a directory, a `.guppack` file or an archive of a
type that a VFS plugin mounts; the roots are read through `gucefGUPPACK` (directories and packs) or the VFS (other archives).
The statistics are printed: the files added, deleted, changed and unchanged, the blocks that the delta carries and the blocks that
it reuses from the base, and the saving.

| Option | Meaning |
|---|---|
| `packId`, `titleId` (32 hexadecimal digits), `packName`, `baseGeneration`, `resultGeneration` | the identity of a root that is not a pack; the generation of the result has to be higher than that of the base |
| `chunking=fixed\|cdc`, `blockSizeLog2` (14 to 20), `cdcMin`, `cdcMax`, `compression=deflate\|<family/type>`, `compressionLevel`, `scope=block\|stream` | how content that is not a pack is cut and stored; a base pack gives its own chunking and codecs, which keeps the block ids of unchanged content |
| `signingKeyFile=<file>`, `channel`, `profile` | sign the delta (the key is an Ed25519 seed: 64 hexadecimal digits or 32 bytes in the file) |
| `protect=true`, `contentKeyFile=<file>`, `keyId` (32 hex), `contentDomain` (32 hex), `keyGeneration`, `encrypt=true` | seal the sections that name paths and, for content that is not a pack, the blocks |
| `trustKey=<64 hex public key>`, `trustChannel`, `requireProfile` (0 to 4), `acceptUnverified=true` | the trust that packs and deltas are read with; without `trustKey` the public key of `signingKeyFile` is trusted |
| `embedResultIndex=true\|false`, `compareModificationTimes=true`, `useWorkers=true\|false` | carry the signed index of the result (default), treat a changed modification time as a change, run the hashing and the block making on the workers (default) |

Secrets are read from files and never from the command line, and nothing that is printed holds key material.

## Inspect

`inspect=<pack or .guppackdelta> [entries=true|false] [trustKey=...] [contentKeyFile=... keyId=...] [acceptUnverified=true]`
prints the header, the identity (pack, title, generations, the kind and digest of the base and the result), the features, the
statistics and, with `entries=true` (default), every entry or instruction. A signed file that cannot be verified is refused,
unless `acceptUnverified=true` is given, which then says that it was not verified.

## Apply

`apply=<delta.guppackdelta> target=<pack file or directory> [out=<path>] trustKey=<64 hex public key> [requireProfile=<0..4>]` is the
block level update. Before anything is written it identifies the installed version (the digest of the signed root of a pack, the
content catalog digest of a directory or an unsigned pack) and refuses the delta unless that is the version it applies to: another
pack, another generation and other content are three different refusals. It then makes the new version beside the installed one,
verifies it, and switches with a journal, so that a cut update is completed or taken back by the next `apply` or `recover` and the
result is the old version or the new one, never a mixture.

| Delta makes | Target | Result |
|---|---|---|
| a signed pack (the delta carries the signed index of its result) | a pack file | the new pack, verified against the signed index and the signature of the publisher; in place, or at `out=<new pack file>` |
| a directory (a content catalog digest) | a directory | the new tree, verified against the content catalog digest and the digest of every file; in place, or at `out=<new directory>`, which must not exist |
| a directory | a pack file | `out=<new directory>` is needed |

| Option | Meaning |
|---|---|
| `trustKey`, `trustChannel`, `requireProfile`, `acceptUnverified=true` | the trust that the delta and the packs are read with, as for `inspect` |
| `contentKeyFile=<file>`, `keyId=<32 hex>`, `contentDomain`, `keyGeneration` | only where blocks have to be opened: a directory that is made from a delta whose blocks are sealed. A pack whose blocks are sealed is updated without any key: sealed blocks are moved, never opened |
| `useWorkers=true\|false` | the digests on the workers (default) |

The progress is printed per stage. The journal, the stage and the backup are `<target>.guppackjournal`, `<target>.guppackstage` and
`<target>.guppackbackup` next to the target, and are gone when the update is done. The disk needs room for the new version beside
the installed one.

## Compact

`compact=<output pack> base=<pack> layers=<delta,delta,...> [mode=auto|reassemble|rebuild] [trustKey=...]` makes one pack of a pack
and the delta packs over it, locally, without a download. Every layer is checked against the version below it first. When the
output is the base pack the pack is replaced and the files of the layers are removed in the same journaled switch (the layers have
to be in the directory of the base pack); with another output nothing else is touched.

* `reassemble` makes the signed pack that the top layer says it makes, with the signature of the publisher: the blocks of the
  layers are moved sealed and nothing is signed here. It needs the signed index of the result in the top layer, and keeps the
  signed root: a delta that was made for the version above applies to the compacted pack.
* `rebuild` puts the merged content through the builder. It keeps the chunking mode, the block size, the compression of every entry
  and the protection (encrypted blocks, protected sections, hidden names) and the layout of the base pack unless they are
  given: `chunking=fixed|cdc`, `blockSizeLog2`, `cdcMin`, `cdcMax`, `compression=none|deflate|<family/type>`, `encrypt=true`,
  `protect=true` (with `contentKeyFile` and `keyId`), `maxVolumeSize=<bytes>`. It signs with `signingKeyFile=<file> channel=<n>
  profile=<0..4>` when given. The new pack has the pack id, the title id and the generation of the top layer and the content
  catalog digest of the top version, which a delta that names its base by content applies to; its signed root is new.
* `auto` (default) reassembles when it can and rebuilds otherwise.

The policy decides whether to compact: `evaluate=true` prints the figures of the chain (layers, sizes, share of replaced content,
share of blocks outside the base, read amplification) and what the thresholds say, and compacts nothing; `ifNeeded=true` compacts only
when they say so. `maxLayers=<n>` (default 8), `maxDeltaPercent=<n>` (50), `maxReplacedPercent=<n>` (30), `maxOutsidePercent=<n>`,
`maxReadAmplification=<hundredths>`, `maxMountMs=<ms>` with `measuredMountMs=<ms>`; 0 switches a threshold off.

## Recover

`recover=<pack file or directory>` completes or takes back an update of the target that was cut, and says which. `apply` and
`compact` do the same first.

## Plugins

The tool loads the plugins named in `GucefArchiver.ini` (`GucefArchiver_d.ini` for a debug build); `codecspluginZLIB` and
`vfspluginGUPPACK` are needed for compressed packs and for mounting guppacks, `codecspluginMONOCYPHER` for signatures, key
derivation and encryption.
