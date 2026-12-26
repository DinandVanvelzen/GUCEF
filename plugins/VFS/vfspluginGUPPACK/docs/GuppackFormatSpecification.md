# guppack Format Specification

Format version 1.0 of the guppack asset package format (Galaxy Unlimited Platform Pack), as implemented by the GUCEF VFS plugin `vfspluginGUPPACK`.

This document is normative. It is written so that a reader, a writer or a patcher can be implemented from it alone, in any language.

## 1. Scope and conventions

### 1.1 Purpose

A guppack stores any number of named resources (text, JSON, XML, INI, rich text, audio, music, video, images, models, engine data, and archives of other formats). It is designed for:

* fast loading: indexed lookup, independently decodable blocks, block alignment that suits memory mapping, optional zero-copy reads;
* optional per-resource compression, using the codecs registered in GUCEF (`CCodecRegistry`);
* optional protection: integrity, signing, encryption and hidden names, selected per pack;
* mounting through the GUCEF VFS, including recursive mounting of archives stored inside a pack;
* later delta updates of individual resources by a patcher that does not hold any content key.

A pack created today MUST remain valid and fully usable when features that are only described here (and implemented later) are used by newer packs. The format therefore carries version numbers and three sets of capability flags (section 2), and every table can grow without invalidating existing readers.

### 1.2 Terminology

| Term | Meaning |
|---|---|
| pack | the complete logical object: an index file plus zero or more volumes, or one single file |
| index file | the file `<name>.guppack`; it always holds the header and the index sections |
| volume | a file `<name>.NNN.gupvol` that holds blocks (split layout only) |
| section | a typed, versioned region of the index file (section 4) |
| entry | one named resource (or a tombstone) in the pack |
| block | the unit of storage, encryption, integrity checking and patching |
| plain bytes | the uncompressed, unencrypted content of an entry |
| sealed plaintext | the bytes that are handed to the cipher: the compressed bytes of a block, or the raw bytes when the block is not compressed |
| stored bytes | the bytes of a block, or of a section, as they lie in the file |
| generation | a counter that increases with every published change of a pack |
| sealed prefix, trust policy | application concepts, see section 7 |

### 1.3 Notation

* The words MUST, MUST NOT, SHOULD, SHOULD NOT and MAY are used as defined in RFC 2119.
* All integers are unsigned and little-endian unless stated otherwise. Types are `u8`, `u16`, `u32`, `u64`. `u8[n]` is an array of `n` bytes.
* `A ‖ B` is the concatenation of the byte strings `A` and `B`.
* `LP(x)` is a `u32` length of `x` in bytes, followed by `x`.
* Text constants written in quotes are ASCII byte strings without a terminating zero, unless a `\0` is written.
* A `reserved` field MUST be written as zero and MUST be ignored when read, unless this document says otherwise.
* All offsets are in bytes. The offsets of the index file are relative to the start of the index file. The offsets within a volume are relative to the start of that volume. In the single-file layout the index file is also the only volume (volume index 0).
* A table with `recordSize` and `recordCount` is an array of fixed-size records. Readers MUST accept a `recordSize` that is larger than the size defined here and MUST ignore the extra bytes of every record (section 2.6).
* "Verify" always means: compare, and refuse the pack (or the entry) on mismatch. Comparisons of digests, tags and signatures MUST be constant-time.

### 1.4 Primitives

| Primitive | Definition | Used for |
|---|---|---|
| SHA-256 | FIPS 180-4 | block ids, section digests, root digest, content digests |
| HMAC-SHA256 | RFC 2104 | deterministic nonces, hidden path tags, keyed digests |
| HKDF-SHA256 | RFC 5869, output 32 bytes | key separation |
| CRC-32 | the IEEE 802.3 polynomial, as in zlib | damage detection of the header only; never integrity |
| Ed25519 | RFC 8032 | signatures |
| XChaCha20-Poly1305 | 32-byte key, 24-byte nonce, 16-byte tag, the tag appended to the ciphertext | block and section encryption |
| deflate | RFC 1951 (raw deflate) | baseline compression |
| FNV-1a-64 | offset basis `0xcbf29ce484222325`, prime `0x100000001b3` | open path tags |
| UTF-8, NFC | Unicode normalisation form C | names |

SHA-256, HMAC-SHA256 and HKDF-SHA256 are built into the GUCEF core codecs (`sha256`, `hmac-sha256`, `hkdf-sha256`), so reading unprotected packs needs no cryptographic plugin.

### 1.5 File names

| File | Extension | Content |
|---|---|---|
| index file or single-file pack | `.guppack` | header, sections, and in the single-file layout the blocks |
| volume | `.gupvol` (for example `game.000.gupvol`) | blocks of a split pack |
| release catalog | `.gupcatalog` | signed list of the current generation of packs (section 4.18) |
| delta pack | `.guppackdelta` | the difference between two versions of a pack, signed (section 14) |

The extension `.gupvol` is deliberately not registered as an archive type, so that automatic mounting never treats a volume as an archive.

## 2. Versioning and compatibility

### 2.1 Version numbers

A pack has `formatMajor` and `formatMinor`. This document defines major 1, minor 0.

* A reader MUST refuse a pack whose `formatMajor` is higher than the highest major it implements.
* A new minor version only adds things that older readers can ignore or that are described by feature bits. A reader MUST accept any minor within a supported major.
* A new major version is used only for changes that feature bits cannot express.
* A writer MUST write the lowest version that can describe the pack, and MUST set only the feature bits that the pack actually uses, so that older readers keep reading packs that do not use new features.

Every section has its own `sectionVersion` (section 3.3). A reader MUST refuse a section whose `sectionVersion` is higher than it implements when the section is critical, and MUST skip it when it is not.

### 2.2 Capability flags

The header holds three sets of 64-bit feature flags, in the style of the ext4 file system:

| Set | A reader that does not know a set bit |
|---|---|
| `compat` | MAY ignore it and read, and MAY modify the pack |
| `roCompat` | MAY read the pack, MUST NOT modify or patch it |
| `incompat` | MUST refuse the pack, and SHOULD report the numbers of the unknown bits |

Bit 63 of every feature word is the "extended word follows" bit. Each set can be extended with up to three additional words (`extWordCount`, 0 to 3), so a set has at most 4 words and 252 usable bits. Bit 63 of word `k` of every set is 1 if and only if `k < extWordCount`. A reader MUST refuse a pack where these bits and `extWordCount` disagree.

#### Feature bits defined for 1.0

| Set | Bit | Name | Meaning |
|---|---|---|---|
| incompat | 0 | SPLIT_VOLUMES | blocks are in volumes; a `VolumeTable` is present |
| incompat | 1 | ENCRYPTED_BLOCKS | at least one block is encrypted |
| incompat | 2 | PROTECTED_SECTIONS | at least one section is encrypted |
| incompat | 3 | HIDDEN_NAMES | path tags are keyed (128-bit), the `NameTable` is absent or protected |
| incompat | 4 | SOLID_BLOCKS | blocks that hold more than one entry exist |
| incompat | 5 | VARIABLE_BLOCKS | blocks have variable plain sizes (content-defined chunking) |
| incompat | 6 | DICTIONARIES | a `Dictionaries` section is present and blocks refer to it |
| incompat | 7 | OVERLAY | the pack has a base pack binding, or contains tombstones |
| incompat | 8 | NESTED_BINDINGS | entries carry a `nestedRootDigest` |
| incompat | 9 | PADDED_BLOCKS | at least one block has the `padded` flag |
| incompat | 10 | RANDOM_NONCES | at least one block or section uses a random nonce |
| incompat | 11 | STREAM_COMPRESSION | at least one entry has the `streamCompressed` flag |
| incompat | 12 | DIRECTORY_ENTRIES | at least one entry has the `directory` flag |
| roCompat | 0 | FREE_EXTENTS | `LocalState` holds free extents |
| roCompat | 1 | UPDATE_JOURNAL | `LocalState` holds an update journal |
| compat | 0 | SIGNED | `SignedRoot` and `SignatureTable` are present |
| compat | 1 | LOAD_GROUPS | a `LoadGroups` section is present |
| compat | 2 | SUB_RANGES | entries carry `subRanges` extensions |
| compat | 3 | METADATA | a `MetadataTable` is present |
| compat | 4 | CONTENT_DIGESTS | entries carry content digests |
| compat | 5 | KEYED_CONTENT_DIGESTS | the content digests are keyed |

All other bits are reserved for future versions. A writer MUST write them as zero. Bit numbers in other words are `64 × k + bit`.

### 2.3 Compatibility of sections

Every section table entry has the flag `critical` (section 3.3):

* a reader that meets a critical section type it does not know MUST refuse the pack;
* a reader that meets a non-critical (ancillary) section type it does not know MUST skip it.

Skipping is safe because a reader never derives security-relevant decisions from a section it does not understand: the set of sections that count is fixed by the signed root (section 4.3) or, in unsigned packs, by the sections defined in this document.

### 2.4 Reader obligations (summary)

A conforming reader:

1. checks the magic, `endianCheck`, `headerSize` bounds and the version, and refuses a pack with a higher major version;
2. checks every feature set as in section 2.2;
3. refuses duplicate section types, critical section types it does not know, and critical TLV items it does not know;
4. ignores unknown non-critical sections, unknown non-critical TLV items, unknown reserved fields and any tail of a record or of the header that is beyond the sizes it knows;
5. never uses a header bit, a key identifier, a claimed profile or a setting stored in the pack to relax a check that its own policy requires (section 7);
6. refuses a pack in which an undefined bit is set in the `flags` of a section table entry, an `EntryTable` record or a `BlockTable` record, in which a record has a `recordSize` below the size defined here, or in which a flag combination is used that this document declares invalid (for example `streamCompressed` without `compressed`); it ignores undefined bits in the `flags` of `KeyTable`, `VolumeTable`, `CodecTable` and `CipherTable` records.

### 2.5 Writer obligations (summary)

A conforming writer:

1. writes the lowest version and the fewest feature bits that describe the pack (section 2.1);
2. writes reserved fields as zero;
3. sorts tables as required by section 4, and writes unique, canonical names (section 5.1);
4. produces identical bytes for identical inputs, so that unchanged resources give identical blocks across builds: no timestamps in hashed data, a stable entry order, deterministic nonces (section 5.4), a fixed compressor version and level per build profile;
5. never writes a table `recordSize` smaller than defined here.

### 2.6 Growth rules

* Every table section stores its own `recordSize`. A later minor version can append fields to records; readers use the fields they know and skip the rest.
* A field that a later version gives meaning to in the header or in a section table entry MUST have a copy in the `SignedRoot` (introduced with a new `rootVersion`), because those areas are not signed. Until then such fields are reserved and a reader MUST NOT act on them.
* New table sections get new type ids; new TLV types get new numbers; both are non-critical unless a reader that does not understand them would misinterpret the pack.
* Algorithms are not baked into the layout. Compression codecs and ciphers are named in tables (sections 4.7 and 6), and a new codec or cipher needs no change of the format. The hash used for ids and digests is named in the manifest (section 4.5); in version 1.0 it is SHA-256 and all digest fields are 32 bytes. A different hash algorithm needs a new incompat bit and a new section version.

## 3. File and volume layouts

### 3.1 The index file

```
offset 0                +-----------------------------------------------+
                        | header (160 bytes + 24 per extended word set) |
                        +-----------------------------------------------+
aligned                 | blocks (single-file layout only)              |
                        +-----------------------------------------------+
                        | sections (stored bytes, each 8-byte aligned)  |
                        +-----------------------------------------------+
sectionTableOffset      | section table                                 |
                        +-----------------------------------------------+
localStateOffset        | LocalState (unsigned, mutable)                |
                        +-----------------------------------------------+
```

The order of the parts after the header is a recommendation of the writer; readers MUST locate parts only through the offsets in the header and the section table. The index is written last, so a pack can be written in one pass. In the split layout the index file holds no blocks.

### 3.2 Header

The header starts at offset 0. Its first 24 bytes (`magic` to `headerCrc32`) are the **preamble**: their layout never changes in any version, so every reader can parse them before it knows the version. In version 1.0 its size is `160 + 24 × extWordCount` bytes. Writers SHOULD keep `headerSize` at or below 4096 so that the header can be replaced in one sector write. Readers MUST refuse `headerSize` larger than 65536 and MUST refuse a `headerSize` smaller than `160 + 24 × extWordCount`.

| Offset | Type | Field | Copy in SignedRoot |
|---|---|---|---|
| 0 | u8[8] | `magic` = `GUPPACK\0` | implied |
| 8 | u16 | `formatMajor` = 1 | yes |
| 10 | u16 | `formatMinor` = 0 | yes |
| 12 | u32 | `headerSize` | yes |
| 16 | u32 | `endianCheck` = `0x01020304`; a pack with a different value MUST be refused | no |
| 20 | u32 | `headerCrc32`: CRC-32 of bytes `[0, headerSize)` with this field set to zero; detects damage only | no |
| 24 | u64 | `compat[0]` | yes |
| 32 | u64 | `roCompat[0]` | yes |
| 40 | u64 | `incompat[0]` | yes |
| 48 | u8[16] | `packId`: identifier of the pack, stable across its generations (a patch pack has its own `packId`) | yes |
| 64 | u8[16] | `titleId`: identifier of the title or product the pack belongs to | yes |
| 80 | u64 | `generation` | yes |
| 88 | u64 | `sectionTableOffset` | no |
| 96 | u32 | `sectionCount` (at most 256) | no |
| 100 | u32 | `sectionEntrySize` (at least 48, at most 256) | no |
| 104 | u8 | `blockAlignmentLog2`: 12 by default, 9 to 21 | yes |
| 105 | u8 | `viewGranularityLog2`: 16 by default, at least `blockAlignmentLog2`, at most 30 | yes |
| 106 | u8 | `layout`: 0 single file, 1 split | yes |
| 107 | u8 | `extWordCount`, 0 to 3 | yes |
| 108 | u32 | reserved | no |
| 112 | u64 | `localStateOffset` | no |
| 120 | u64 | `localStateSize` | no |
| 128 | u8[32] | reserved | no |
| 160 | u64 × 3 × `extWordCount` | extended feature words: for each `k` in `1..extWordCount` in order, `compat[k]`, `roCompat[k]`, `incompat[k]` | yes |

"Copy in SignedRoot: yes" means that the signed root holds the same value and that the reader MUST refuse the pack if the header value differs (section 4.3). The fields marked "no" are location hints and are validated indirectly: every section is checked against its digest, and every offset is bounds-checked.

`layout` MUST agree with the SPLIT_VOLUMES bit: 1 if and only if the bit is set.

### 3.3 Section table

`sectionCount` entries of `sectionEntrySize` bytes (at least 48) start at `sectionTableOffset`. The table MUST lie within the file. The reader MUST refuse a table that has two entries with the same `typeId`.

| Offset | Type | Field |
|---|---|---|
| 0 | u32 | `typeId` (section 4.1) |
| 4 | u16 | `sectionVersion` |
| 6 | u16 | `flags`: bit 0 critical, bit 1 signed, bit 2 protected (encrypted), bit 3 compressed, bit 4 randomNonce (the protected section's nonce is random, not derived) |
| 8 | u32 | `recordSize` (0 for a blob section) |
| 12 | u32 | `recordCount` (0 for a blob section) |
| 16 | u64 | `offset` of the stored bytes |
| 24 | u64 | `storedSize` |
| 32 | u64 | `plainSize`: size after decryption and decompression |
| 40 | u16 | `codecIdx`: index into the `CodecTable`; `0xFFFF` if the section is not compressed |
| 42 | u16 | `cipherIdx`: index into the `CipherTable`; `0xFFFF` if the section is not encrypted |
| 44 | u16 | `keyIdx`: index into the `KeyTable`; `0xFFFF` if the section is not encrypted |
| 46 | u16 | reserved |

Rules:

* `offset + storedSize` MUST NOT exceed the file size (checked in 64-bit arithmetic without overflow), and sections MUST NOT overlap each other or the header or the section table.
* For a table section, `plainSize` MUST equal `recordSize × recordCount`.
* The `protected` flag and `cipherIdx ≠ 0xFFFF` MUST agree. The `compressed` flag and `codecIdx ≠ 0xFFFF` MUST agree.
* The `SignedRoot` and the `SignatureTable` MUST have `flags` = critical only (bit 0) and `codecIdx`, `cipherIdx` and `keyIdx` all `0xFFFF`: their digest is over the stored bytes, and they are read before any table is verified.
* A section that is compressed and protected is first compressed, then encrypted.
* The stored bytes of a protected section are `nonce ‖ ciphertext ‖ tag (16 bytes)` (the nonce length is that of the cipher, see section 3.7) with the associated data of section 5.5. The stored bytes of a section that is not protected are the compressed or plain bytes.
* A section is compressed with a `CompressionCodec` row of the `CodecTable`. The decompressed size MUST equal `plainSize` exactly.
* Reader limits: a section's `plainSize` MUST be at most 1 GiB, and the `SignedRoot` and `SignatureTable` at most 1 MiB. A policy MAY lower these limits.

### 3.4 Volume header (split layout)

Each volume file starts with a 64-byte header:

| Offset | Type | Field |
|---|---|---|
| 0 | u8[8] | `magic` = `GUPVOL\0\0` |
| 8 | u16 | `formatMajor` |
| 10 | u16 | `formatMinor` |
| 12 | u32 | `headerSize` = 64 |
| 16 | u8[16] | `packId`, equal to the packId of the index file |
| 32 | u8[16] | `volumeId`, equal to the `volumeId` in the `VolumeTable` row |
| 48 | u32 | `volumeIndex` |
| 52 | u32 | `headerCrc32` (as for the index file header) |
| 56 | u64 | reserved |

The reader MUST check the `packId`, `volumeId` and `volumeIndex` of every volume it opens against the signed `VolumeTable` (or, in an unsigned pack, the `VolumeTable`), and MUST refuse a volume that does not match. Volume files are named `<base>.<NNN>.gupvol`, where `<base>` is the file name of the index file without its extension and `NNN` is the volume index in decimal, with at least three digits. A reader and a patcher MUST derive volume file names only from the base name and the volume index, never from strings stored in the pack, and MUST NOT follow symbolic links or reparse points when opening volumes.

A reader MUST refuse a volume whose `formatMajor` is higher than it implements, and ignores the tail of a volume header beyond 64 bytes if `headerSize` is larger. Blocks in a volume begin at the first offset that is a multiple of `1 << blockAlignmentLog2` and is not less than 64.

### 3.5 Single-file and split layouts

* **Single file** (`layout` = 0): the blocks follow the header in the index file, starting at the first multiple of the block alignment at or after `headerSize`. Volume index 0 means the index file itself. No `VolumeTable` is present.
* **Split** (`layout` = 1): the index file holds no blocks. Every block lives in a volume named by the `VolumeTable`.

Volumes are found in the directory of the index file. A pack that is mounted from a resource that is not a file in a directory (for example from inside another archive) MUST use the single-file layout, and a reader refuses a split pack in that case. The base name of volume files is the file name of the index file without its last extension, compared exactly.

The reader of both layouts is the same: a block is located through the location map (section 4.17), which names a volume index and an offset.

### 3.6 Alignment and memory mapping

* Every block starts at an offset that is a multiple of `1 << blockAlignmentLog2` (4096 by default). Padding between blocks is not part of any block, and is not covered by any digest. The only exception is a block that is not the first block of a passthrough entry: it starts immediately after the stored bytes of the previous block, without padding (section 4.11).
* Writers SHOULD place large regions of blocks, such as large entries and passthrough entries, at multiples of `1 << viewGranularityLog2` (65536 by default), so that mapped views of a volume start at an allocation boundary on every supported operating system.
* A reader that maps a volume SHOULD map windows of the volume, not the whole file (section 8.4).

### 3.7 Stored encoding of a block

A block is described by one row of the `BlockTable` (section 4.10). Its stored bytes at the location from the location map have length `storedSize` and are:

* if the block is not encrypted (`cipherIdx` = `0xFFFF`): the sealed plaintext as is (compressed or raw bytes);
* if the block is encrypted: `nonce ‖ ciphertext ‖ tag (16 bytes)`, where the nonce length is that of the cipher (24 bytes for `xchacha20-poly1305`, 12 bytes for `aes-256-gcm`), so `storedSize = nonceLength + len(sealed plaintext) + 16`.

For a block with the `padded` flag, the sealed plaintext is `u32 payloadLength ‖ payload ‖ zero bytes`, where the total length is rounded up to a multiple of 4096. The `payload` is the compressed or raw bytes, and the reader discards the padding after decryption. The `plainSize` of the `BlockTable` row never includes the length prefix or the padding.

`blockId` is the SHA-256 of the stored bytes (including the nonce and tag). Therefore a block id identifies exactly the bytes a patcher transfers.

## 4. Sections

### 4.1 Section types

| `typeId` | Name | Critical | Signed | May be protected | Form |
|---|---|---|---|---|---|
| 1 | `SignedRoot` | yes | covered by the signature | no | blob |
| 2 | `SignatureTable` | yes | no | no | table, 112-byte records |
| 3 | `Manifest` | yes | yes | no | TLV blob |
| 4 | `StringTable` | yes | yes | no | blob |
| 5 | `CodecTable` | yes | yes | no | table, 24-byte records |
| 6 | `CipherTable` | yes | yes | no | table, 24-byte records |
| 7 | `KeyTable` | yes | yes | no | table, 48-byte records |
| 8 | `VolumeTable` | yes | yes | no | table, 32-byte records |
| 9 | `BlockTable` | yes | yes | no | table, 56-byte records |
| 10 | `EntryTable` | yes | yes | yes | table, 64-byte records |
| 11 | `NameTable` | no | yes | yes | blob |
| 12 | `MetadataTable` | no | yes | yes | blob |
| 13 | `EntryExtensions` | yes | yes | yes | TLV blob |
| 14 | `LoadGroups` | no | yes | yes | TLV blob |
| 15 | `Dictionaries` | yes | yes | no | blob |
| `0x80000001` | `LocalState` | yes | no | no | blob |

Type ids with bit 31 set are local and unsigned. In a signed pack, every section with `typeId` 3 to 15 that is present is a signed section and MUST appear in the `SignedRoot`. In an unsigned pack no `SignedRoot` or `SignatureTable` is present and the reader applies the bounds checks of this document to every section.

Sections with the `critical` flag set in the table MUST be exactly those listed as critical here for their type. A reader MUST refuse a pack whose table disagrees for a type it knows. All sections of version 1.0 have `sectionVersion` = 1. A section type that this document does not define is unknown: a reader skips it if it is not critical and refuses the pack if it is critical. In a signed pack an unknown non-critical section with the `signed` flag set MUST have a row in the `SignedRoot`; unknown sections with a local type id (bit 31 set) are never covered by the signature and are ignored. The SIGNED bit MUST be set if and only if the sections `SignedRoot` and `SignatureTable` are present; a reader refuses a pack otherwise.

Sections `EntryTable`, `BlockTable`, `Manifest`, `CodecTable`, `CipherTable`, `KeyTable` and `StringTable` MUST be present in every pack. `VolumeTable` is present if and only if the SPLIT_VOLUMES bit is set. `NameTable` MUST be present in every pack without the HIDDEN_NAMES bit; with that bit it is absent (the pack cannot be listed) or protected. `Dictionaries` is present if and only if the DICTIONARIES bit is set. `LoadGroups` is present only with the LOAD_GROUPS bit, and `MetadataTable` only with the METADATA bit.

### 4.2 Common rules

* The digest of a section is the SHA-256 of its stored bytes (after compression and encryption, so a keyless patcher can verify it).
* A reader MUST read the stored bytes of a section into memory it owns before verifying, decrypting or parsing them, and MUST NOT keep pointers into memory-mapped or shared memory (section 8.4).
* A protected section MUST be decrypted with a key from the `KeyTable` row named by its `keyIdx`, with the cipher of its `cipherIdx`.

### 4.3 SignedRoot (type 1)

The `SignedRoot` is a blob. It is the only thing the signature covers directly, and it binds every other signed section by digest. Its layout:

| Offset | Type | Field |
|---|---|---|
| 0 | u8[16] | label = `GUPPACK1/root` followed by three zero bytes |
| 16 | u32 | `rootVersion` = 1 |
| 20 | u32 | `rowCount` |
| 24 | u16 | `formatMajor` (copy of the header) |
| 26 | u16 | `formatMinor` (copy) |
| 28 | u32 | `headerSize` (copy) |
| 32 | u8 | `blockAlignmentLog2` (copy) |
| 33 | u8 | `viewGranularityLog2` (copy) |
| 34 | u8 | `layout` (copy) |
| 35 | u8 | `extWordCount` (copy) |
| 36 | u32 | `claimedProfile`: 0 to 4 for P0 to P4, descriptive only (section 7) |
| 40 | u32 | `channel`: release channel number |
| 44 | u32 | reserved |
| 48 | u8[16] | `packId` (copy) |
| 64 | u8[16] | `titleId` (copy) |
| 80 | u64 | `generation` (copy) |
| 88 | u8[16] | `basePackId`: the pack this pack patches; all zero if none |
| 104 | u8[32] | `baseRootDigest`: the root digest of the exact base pack generation; all zero if none |
| 136 | u64 × 3 × (1 + `extWordCount`) | the feature words: `compat[0]`, `roCompat[0]`, `incompat[0]`, then the extended triples, as in the header |
| after the feature words | 72 × `rowCount` | rows |

A row is 72 bytes, one per signed section, sorted by ascending `typeId`, with unique `typeId`:

| Offset | Type | Field |
|---|---|---|
| 0 | u32 | `typeId` |
| 4 | u16 | `sectionVersion` |
| 6 | u16 | `flags` (as in the section table) |
| 8 | u32 | `recordSize` |
| 12 | u32 | `recordCount` |
| 16 | u64 | `storedSize` |
| 24 | u64 | `plainSize` |
| 32 | u16 | `codecIdx` |
| 34 | u16 | `cipherIdx` |
| 36 | u16 | `keyIdx` |
| 38 | u16 | reserved |
| 40 | u8[32] | `digest` = SHA-256 of the stored bytes |

The `SignedRoot` `plainSize` MUST equal 136 + 24 × (1 + `extWordCount`) + 72 × `rowCount`. The **root digest** is the SHA-256 of the complete `SignedRoot` bytes. The **signature input** is `"GUPPACK1-INDEX-SIG\0" ‖ rootDigest`.

Reader rules for a signed pack:

1. Verify at least one signature of the `SignatureTable` over the signature input, with a public key that the application's trust policy names as a trust anchor (section 7). A key identifier in the pack is a hint only.
2. Only after that, parse the `SignedRoot` and compare every header copy with the header. Refuse on any difference, including the feature words, except the bits 0 and 1 of `roCompat[0]` (FREE_EXTENTS and UPDATE_JOURNAL), which describe the unsigned `LocalState`: they are written as zero in the `SignedRoot` copy and are not compared. Check that `titleId`, `channel` and `packId` are values that the policy of the prefix names, and that the verifying key is a trust anchor of the channel named in the `SignedRoot`.
3. For every row, find the section table entry with the same `typeId`; every field of the row except `digest` MUST equal the table entry. Read the stored bytes into private memory and verify the digest.
4. Refuse the pack if a section of type 3 to 15 is present in the table but has no row, or if a row has no section.
5. Parse only sections that have a row, plus the `SignedRoot`, `SignatureTable` and `LocalState`.

### 4.4 SignatureTable (type 2)

At most 8 records of 112 bytes:

| Offset | Type | Field |
|---|---|---|
| 0 | u16 | `algorithmId`: 1 = Ed25519; other values are reserved and a reader MUST ignore a record with an unknown value |
| 2 | u16 | reserved |
| 4 | u32 | reserved |
| 8 | u8[32] | `keyIdHint`: SHA-256 of the signing public key, a hint for choosing a trust anchor |
| 40 | u8[64] | `signature` |
| 104 | u8[8] | reserved |

Public keys are the raw 32-byte keys and signatures are the 64-byte signatures of RFC 8032 (pure Ed25519). A pack is accepted if at least one record verifies against a trust anchor; if no record verifies, the pack has no valid signature and a policy that requires P1 or higher refuses it. If a policy lists trust anchors for a prefix and a pack under it fails verification, the pack is refused even at P0. A policy MAY require more than one (several signers, key rotation). Each trust anchor counts at most once towards such a threshold, however many records name it.

### 4.5 Manifest (type 3) and the TLV encoding

The `Manifest` is a TLV blob. Every TLV item is:

| Offset | Type | Field |
|---|---|---|
| 0 | u16 | `type` |
| 2 | u16 | `flags`: bit 0 critical |
| 4 | u32 | `length` |
| 8 | u8[`length`] | value |

Items follow each other without padding. Nesting depth is at most 4 and a single value at most 1 MiB. A reader MUST refuse an unknown item with the `critical` flag, and MUST skip an unknown item without it. All integers in values are little-endian. Strings are UTF-8 without a terminator.

Manifest item types, version 1.0:

| Type | Name | Value | Critical |
|---|---|---|---|
| 1 | `packName` | string | no |
| 2 | `buildVersion` | string | no |
| 3 | `creatorTool` | string | no |
| 4 | `chunkingMode` | u8: 0 fixed, 1 FastCDC | yes |
| 5 | `nominalBlockSizeLog2` | u8, 14 to 20 | no |
| 6 | `cdcSizes` | u32 minimum, u32 average, u32 maximum plain block size | no |
| 7 | `contentDomainName` | `u8[16] contentDomainId` ‖ string (informative name); may repeat | no |
| 8 | `pathTagKeyIdx` | u16 index into the `KeyTable`: the key from which the path tag key is derived (required with HIDDEN_NAMES) | yes |
| 9 | `digestKeyIdx` | u16 index into the `KeyTable`: the key for keyed content digests (required with KEYED_CONTENT_DIGESTS) | yes |
| 10 | `hashAlgorithm` | string; 1.0 requires `sha256` | yes |
| 11 | `archiveType` | string naming a VFS archive type; may repeat; `archiveTypeIdx` of an entry is the 1-based ordinal in this list | yes |

If `chunkingMode` is absent it is 0 (fixed); if `nominalBlockSizeLog2` is absent it is 16. The `critical` flag of an item MUST equal the "Critical" column; the other flag bits are reserved and ignored. No item of version 1.0 contains nested TLV items; the nesting limit applies to future types.

The `hashAlgorithm` item is required in version 1.0. A reader that implements only SHA-256 MUST refuse any other value. The hash that verifies the `Manifest` itself is fixed by `rootVersion` of the `SignedRoot` (SHA-256 for `rootVersion` 1); a future change of the hash needs a new `rootVersion`, so the manifest item is a consistency check and not the source of the algorithm.

### 4.6 StringTable (type 4)

A blob. It is a pool: strings are `u16 length ‖ bytes` (UTF-8, at most 1024 bytes), and parameter blocks (section 4.7) are stored at offsets named by other tables. Strings and blocks are addressed by byte offset within the blob (`u32`). An offset MUST NOT point outside the blob, and a string MUST NOT extend beyond the end of the blob.

### 4.7 CodecTable (type 5) and CipherTable (type 6)

Both tables have 24-byte records:

| Offset | Type | Field |
|---|---|---|
| 0 | u32 | `familyNameOffset`: a string in the `StringTable`, such as `CompressionCodec` or `EncryptionCodec` |
| 4 | u32 | `typeNameOffset`: a string, such as `deflate` or `xchacha20-poly1305` |
| 8 | u32 | `paramsOffset`: offset of a parameter block in the `StringTable`; `0xFFFFFFFF` if none |
| 12 | u32 | `paramsSize`: size of the parameter block in bytes |
| 16 | u32 | `flags`; for the `CodecTable`: bit 0 = the codec supports block scope (recorded by the writer) |
| 20 | u32 | reserved |

A **parameter block** is `u32 count`, followed by `count` pairs of `u16 keyLength ‖ key ‖ u32 valueLength ‖ value`, with keys sorted in ascending byte order and unique. Keys and values are UTF-8 strings. A parameter block maps one-to-one onto a `CORE::CValueList`. `paramsSize` MUST equal the size that this layout gives.

A `CodecTable` row is a **codec descriptor**: a reader obtains the decoder by calling `CCodecRegistry::TryGetCodec( family, type )` and passes the parameters to `CreateInstance`. The family of every row referenced for compression MUST be `CompressionCodec`. The family of every `CipherTable` row MUST be `EncryptionCodec`. The `CipherTable` contains the cipher type names and parameters; it never contains key material.

The index in a table row is the position of the record, counted from 0. `0xFFFF` is never a valid index.

### 4.8 KeyTable (type 7)

Records of 48 bytes. The table describes which keys the pack needs. It never contains key material.

| Offset | Type | Field |
|---|---|---|
| 0 | u8[16] | `keyId`: identifies a content key at the key provider |
| 16 | u8[16] | `contentDomainId`: groups content that shares a key schedule (for example a DLC) |
| 32 | u32 | `keyGeneration` |
| 36 | u16 | `cipherIdx`: the `CipherTable` row this key is used with |
| 38 | u16 | `releaseMode`: 0 = provided by the key provider at mount time, 1 = released online after an entitlement check |
| 40 | u32 | `flags` |
| 44 | u32 | reserved |

The `cipherIdx` of a block or section MUST equal the `cipherIdx` of the `KeyTable` row named by its `keyIdx`; a reader refuses the pack otherwise. The rows named by the manifest items `pathTagKeyIdx` and `digestKeyIdx` MUST have a `cipherIdx` that is not `0xFFFF`. If the key provider cannot supply a key (for example content that the account is not entitled to), reads of the blocks and sections that need it fail with the error `key unavailable`; if the key is needed for a section that is required to mount the pack, mounting fails. For `releaseMode` 1 a mount may stay pending until the key is released.

The key provider is part of the application's trust policy. A given `keyId` and `keyGeneration` yields a 32-byte content key (`IKM` in section 5.3).

### 4.9 VolumeTable (type 8)

Records of 32 bytes, present only in the split layout. The record index is the volume index.

| Offset | Type | Field |
|---|---|---|
| 0 | u32 | `volumeIndex` (equal to the record index) |
| 4 | u32 | `flags` |
| 8 | u64 | `maxSize`: the size limit the writer used for this volume; 0 = unlimited |
| 16 | u8[16] | `volumeId` |

### 4.10 BlockTable (type 9)

Records of 56 bytes, in block index order (block indices are 0-based positions in this table).

| Offset | Type | Field |
|---|---|---|
| 0 | u8[32] | `blockId` = SHA-256 of the stored bytes |
| 32 | u32 | `storedSize` (at most 8 MiB) |
| 36 | u32 | `plainSize`: size of the block after decryption and decompression (at most 4 MiB); for a block of a stream-scope entry or of an uncompressed entry, the size of the stored plaintext |
| 40 | u16 | `codecIdx`: `0xFFFF` = stored raw (not compressed) |
| 42 | u16 | `cipherIdx`: `0xFFFF` = not encrypted |
| 44 | u16 | `keyIdx`: `0xFFFF` = not encrypted |
| 46 | u16 | `dictIdx`: index of a dictionary in the `Dictionaries` section; `0xFFFF` = none |
| 48 | u32 | `flags`: bit 0 padded, bit 1 randomNonce, bit 2 passthrough, bit 3 solid |
| 52 | u32 | reserved |

A writer MAY store identical stored bytes once. Every use still has its own `BlockTable` row (an entry refers to a consecutive run of rows), rows with equal `blockId` have the same location in the location map, and rows with equal `blockId` MUST have identical `storedSize`.

The **flags** are defined as follows:

* `padded`: the sealed plaintext carries a length prefix and zero padding (section 3.7).
* `randomNonce`: the nonce was drawn from a cryptographically secure random source instead of derived (section 5.4).
* `passthrough`: the block is stored raw (neither compressed nor encrypted), and the blocks of the entry are stored contiguously in one volume (section 4.11).
* `solid`: the block holds the data of more than one entry (section 4.11).

### 4.11 EntryTable (type 10)

Records of 64 bytes, sorted in ascending bytewise order of `pathTag` (16 bytes); entries with equal tags (open packs only) are ordered by ascending lookup key, compared bytewise. Entry indices are 0-based positions in this sorted table.

| Offset | Type | Field |
|---|---|---|
| 0 | u8[16] | `pathTag` (section 5.1) |
| 16 | u32 | `firstBlock`: index of the first block |
| 20 | u32 | `blockCount`: number of consecutive blocks |
| 24 | u32 | `offsetInFirstBlock`: byte offset in the plain bytes of the first block where the entry begins (non-zero only in solid blocks) |
| 28 | u32 | `flags`: bit 0 tombstone, bit 1 isArchive, bit 2 passthrough, bit 3 compressed, bit 4 streamCompressed (valid only with bit 3), bit 5 directory |
| 32 | u64 | `size`: size of the entry's plain bytes |
| 40 | u32 | `nameOffset`: offset of the name in the `NameTable`; `0xFFFFFFFF` = none |
| 44 | u32 | `metadataIdx`: offset of a record in the `MetadataTable`; `0xFFFFFFFF` = none |
| 48 | u32 | `extOffset`: offset in `EntryExtensions` |
| 52 | u32 | `extSize`: size of the entry's extension TLVs |
| 56 | u16 | `archiveTypeIdx`: 1-based ordinal in the manifest's `archiveType` items; `0xFFFF` = none |
| 58 | u16 | `codecIdx`: the entry's compression codec in the `CodecTable`; `0xFFFF` = none |
| 60 | u32 | reserved |

Rules:

* A tombstone (bit 0) has `blockCount` = 0 and `size` = 0, and hides an entry with the same path in the base pack (sections 4.3 and 8.8).
* `compressed` (bit 3) is set if and only if `codecIdx` ≠ `0xFFFF`, and the codec row MUST be a `CompressionCodec`.
* **Block scope** (bit 3 set, bit 4 clear): each block of the entry is compressed separately with the entry's codec. A block whose compressed form is not smaller is stored raw, with block `codecIdx` = `0xFFFF`. Every other block of the entry MUST have block `codecIdx` equal to the entry's `codecIdx`. The sum of the block plain sizes MUST equal `size`.
* **Stream scope** (bits 3 and 4 set): the whole entry is one compressed stream, produced by the entry's codec. The stream is cut into blocks of raw bytes (block `codecIdx` = `0xFFFF`), only for storage, encryption, integrity and patching. The sum of the block plain sizes is the length of the compressed stream. After decoding the stream, the output length MUST equal `size`. The STREAM_COMPRESSION incompat bit MUST be set.
* **Uncompressed entry** (bit 3 clear): all blocks are raw and the sum of their plain sizes MUST equal `size`.
* **Solid blocks**: an entry in a solid block has `blockCount` = 1 and `offsetInFirstBlock + size` MUST NOT exceed the block's plain size. A solid block holds only entries that use block scope with the same codec as the block, or no compression, and the entry's `codecIdx` MUST equal the block's `codecIdx`, or the block is raw. The SOLID_BLOCKS incompat bit MUST be set. Entries whose size is larger than a quarter of the nominal block size SHOULD NOT be solid.
* For a non-solid entry, `offsetInFirstBlock` MUST be 0 and `firstBlock + blockCount` MUST NOT exceed the number of blocks.
* **Passthrough entries** (bit 2): the entry's blocks are raw, carry the block flag `passthrough`, and are stored contiguously, in order, in one volume, starting at a block alignment boundary (the blocks after the first follow without alignment padding), so that the entry is one contiguous byte range of `size` bytes. A passthrough entry MUST NOT be compressed. See sections 7.5 and 8.7 for when it is permitted.
* **Archive entries** (bit 1): the entry is an archive that a reader can mount. `archiveTypeIdx` names its type, or is `0xFFFF` and the type is derived from the file name for open packs.
* **Directory entries** (bit 5): the entry is a directory that exists in the pack even though it holds no entry, an empty directory. It has `blockCount` = 0, `size` = 0, `codecIdx` = `0xFFFF`, `archiveTypeIdx` = `0xFFFF` and none of the flags tombstone, isArchive, passthrough, compressed and streamCompressed, and the DIRECTORY_ENTRIES incompat bit MUST be set. Its name is the canonical path of the directory. Directories that hold entries exist without a directory entry: a writer only writes directory entries for empty directories (it MAY write more). A directory entry is not a file: it cannot be opened and has no content.
* An entry that is not a directory entry MUST NOT have a path that is a segment prefix of the path of another entry (a file cannot also be a directory).
* All counts, offsets and sums MUST be computed in 64-bit arithmetic with overflow checks. A reader MUST refuse a pack where `size` does not follow from the block sums as described (for entries in solid blocks the rule is that `offsetInFirstBlock + size` does not exceed the plain size of the block).
* `extOffset` = 0 and `extSize` = 0 mean that the entry has no extensions; the `EntryExtensions` section MUST be present if any entry has `extSize` > 0, and is otherwise absent. A non-tombstone entry with `size` = 0 has `blockCount` = 0. A table section with `recordCount` = 0 is valid.
* `pathTag` values within an open pack: runs of equal tags MUST NOT exceed 8; in a pack with HIDDEN_NAMES equal tags are not allowed.

### 4.12 NameTable (type 11)

A blob of names, each `u16 length ‖ bytes` (the canonical path of section 5.1, at most 1024 bytes). The `nameOffset` of an entry is the offset of its record. With HIDDEN_NAMES the table is absent (the pack cannot be listed and entries have `nameOffset` = `0xFFFFFFFF`) or protected. In an open pack every non-tombstone entry has a name.

### 4.13 MetadataTable (type 12)

A blob of records, each `u32 length ‖ TLV list` (`length` is the size of the TLV list, without the 4 length bytes). The `metadataIdx` of an entry is the byte offset of its record. Metadata items use TLV types 192 and above: `type 192` = user metadata: `u16 keyLength ‖ key ‖ u32 valueLength ‖ value`; other types in the range 193 to 255 are reserved. A reader decodes the table only after the signature check of a signed pack, and with the limits of section 4.5.

### 4.14 EntryExtensions (type 13)

A TLV blob. The extensions of an entry are the bytes `[extOffset, extOffset + extSize)`, a list of TLV items:

| Type | Name | Value |
|---|---|---|
| 64 | `subRanges` | `u32 count`; per range `u8 nameLength ‖ name ‖ u64 offset ‖ u64 size`; every range MUST start at a block boundary of the entry: with fixed chunking its offset is a multiple of the nominal block size, with VARIABLE_BLOCKS it equals the sum of the plain sizes of a prefix of the entry's blocks |
| 65 | `mimeType` | string |
| 66 | `tags` | strings, each `u16 length ‖ bytes`, repeated until the end of the value |
| 67 | `contentDigest` | `u16 algorithmId` (1 = SHA-256) ‖ `u8 keyed` ‖ 32 digest bytes |
| 68 | `nestedRootDigest` | u8[32]: the root digest of a nested guppack that this entry contains |
| 69 | `modificationTime` | u64, milliseconds since the Unix epoch, UTC |

The content digest covers the entry's plain bytes. The `keyed` byte MUST equal the KEYED_CONTENT_DIGESTS bit of the pack. A reader verifies a content digest when it reads the whole entry; range reads do not need to. When it is keyed (`keyed` = 1) it is `HMAC-SHA256(K_entry-digest, plain bytes)` (section 5.3); otherwise it is SHA-256. All types in the range 64 to 127 not listed here are reserved, and unknown items are skipped unless critical.

### 4.15 LoadGroups (type 14)

A TLV blob. Item type 128 is a group: `u16 nameLength ‖ name ‖ u32 count ‖ u32 entryIndex[count]`, where each `entryIndex` is a position in the `EntryTable`. Groups name the entries that a title loads together (a level, a menu), in load order, so that a writer can place their blocks next to each other and a reader can prefetch them. The section is protected in profiles P3 and P4.

### 4.16 Dictionaries (type 15)

A blob: `u32 count`, then for each dictionary `u16 codecIdx ‖ u16 reserved ‖ u32 length ‖ bytes`. The index of a dictionary is its position. A block refers to a dictionary through `dictIdx`, and its codec parameters can name how the dictionary is used. A dictionary is passed to the codec instance as the binary parameter `dictionary`. `dictIdx` is only used by blocks of block-scope entries, and MUST be `0xFFFF` for the raw blocks of stream-scope and uncompressed entries. The section exists only with the DICTIONARIES bit.

### 4.17 LocalState (type `0x80000001`)

`LocalState` is the only mutable and unsigned area. It holds information that can change without invalidating the signature: where blocks lie and which space is free. A reader MUST NOT trust any content decision to it, and MUST validate every value in it:

| Offset | Type | Field |
|---|---|---|
| 0 | u8[8] | `magic` = `GUPLOCAL` |
| 8 | u32 | `version` = 1 |
| 12 | u32 | `blockCount`; MUST equal the number of records in the `BlockTable` |
| 16 | u64 | `locationMapOffset` |
| 24 | u64 | `freeExtentsOffset` |
| 32 | u32 | `freeExtentCount` |
| 36 | u32 | reserved |
| 40 | u64 | `journalOffset` |
| 48 | u32 | `journalSize` |
| 52 | u32 | reserved |

`LocalState` appears in the section table like any section and is counted in `sectionCount`; the header fields `localStateOffset` and `localStateSize` MUST equal `offset` and `storedSize` of that entry, and its size MUST NOT exceed 1 GiB. All offsets inside `LocalState` are relative to its start, and MUST lie within it.

* The **location map** has `blockCount` records of 16 bytes, indexed by block index: `u32 volumeIndex ‖ u32 reserved ‖ u64 offset`. The block lies at `offset` in the volume `volumeIndex` (volume 0 of a single-file pack is the index file). The reader MUST check that `volumeIndex` exists, that `offset` is a multiple of the block alignment (except for the blocks after the first of a passthrough entry), that `offset + storedSize` lies within the volume, and that the block does not overlap the header, or the index sections.
* **Free extents** (with the FREE_EXTENTS bit) are records of 24 bytes: `u32 volumeIndex ‖ u32 reserved ‖ u64 offset ‖ u64 size`. A writer or patcher may place new blocks there. A reader that does not modify the pack ignores them.
* The **update journal** (with the UPDATE_JOURNAL bit) is a sequence of 64-byte records: `u32 kind` (1 = update begin, 2 = update commit) ‖ `u32 reserved` ‖ `u64 targetGeneration` ‖ `u8[32] newRootDigest` ‖ `u8[16] reserved`. `journalSize` is in bytes and a multiple of 64. Section 10 explains its use.

A tampered location map cannot make a reader accept foreign content: the bytes found at any location are verified against the signed `blockId` (section 8.3).

### 4.18 Release catalog (`.gupcatalog`)

A catalog is a separate small file that lists the current generation of the packs of a title. An application and a patcher use it to detect rollback, freezing and revoked packs (section 7.4).

| Offset | Type | Field |
|---|---|---|
| 0 | u8[8] | `magic` = `GUPCATLG` |
| 8 | u16 | `formatMajor` = 1 |
| 10 | u16 | `formatMinor` = 0 |
| 12 | u32 | `entryCount` |
| 16 | u32 | `entrySize` = 96 (at least 96; readers skip the tail) |
| 20 | u32 | `channel` |
| 24 | u64 | `catalogVersion`: increases with every published catalog |
| 32 | u64 | `issuedUtcMs` |
| 40 | u64 | `expiresUtcMs` |
| 48 | u8[16] | `titleId` |
| 64 | `entryCount` × `entrySize` | entries |
| after the entries | u32 | `signatureCount` (at most 4) |
| after that | `signatureCount` × 112 | signature records, as in section 4.4 |

A catalog entry (96 bytes):

| Offset | Type | Field |
|---|---|---|
| 0 | u8[16] | `packId` |
| 16 | u64 | `generation`: the current generation of the pack |
| 24 | u64 | `minGeneration`: the oldest generation that is still acceptable |
| 32 | u8[32] | `rootDigest` of the current generation |
| 64 | u32 | `flags`: bit 0 = the pack is revoked |
| 68 | u32 | reserved |
| 72 | u8[24] | reserved |

The signature input is `"GUPPACK1-CATALOG-SIG\0" ‖ SHA-256(all bytes before signatureCount)`. A catalog is accepted only if it verifies against a trust anchor, is not expired, has the `titleId` and `channel` that the policy names, and has a `catalogVersion` not lower than the highest seen for that (`titleId`, `channel`). A pack of a prefix that is checked against a catalog and that the catalog does not list MUST be refused. Each trust anchor counts at most once towards a signature threshold. Readers MUST refuse a catalog of more than 16 MiB before verification.

## 5. Algorithms

### 5.1 Canonical paths, lookup keys and path tags

**Canonical path.** The name of an entry is a UTF-8 string in Unicode normalisation form C, with these properties. A writer MUST refuse a name that does not have them, and a reader MUST refuse an entry whose name does not have them:

* the separator is `/`; the path has no leading and no trailing `/`; it has no empty segment;
* no segment is `.` or `..`;
* the path contains none of: a backslash, a NUL character, a colon, or a control character (U+0000 to U+001F, U+007F);
* no segment ends in a dot or a space;
* no segment, taken up to its first dot, equals (case-insensitively) `CON`, `PRN`, `AUX`, `NUL`, `COM1` to `COM9`, `LPT1` to `LPT9`, `CONIN$`, `CONOUT$`, or the same with the superscript digits `¹`, `²`, `³`;
* the path is at most 1024 bytes.

The VFS adds a leading `/` to the paths it uses; a reader strips that one leading `/` before lookup.

**Lookup key.** The lookup key of a path is the canonical path itself. Lookups are case sensitive and compare bytes exactly, as the VFS does, so a pack never folds case when it resolves a path. A writer MUST refuse a pack in which two entries have equal lookup keys.

**Collision key.** So that the content of a pack can also be extracted to a case-insensitive file system, a writer MUST refuse a pack in which two entries have equal collision keys, where the collision key is the canonical path with the ASCII letters `A` to `Z` replaced by `a` to `z`. A reader is not required to check this, since it only matters for extraction.

**Path tag, open packs** (HIDDEN_NAMES clear): the 16-byte tag is `u64 FNV-1a-64(lookupKey)` in little-endian order, followed by 8 zero bytes. The hash uses the offset basis XOR the little-endian `u64` formed by the first 8 bytes of `packId`; for each byte, `hash = hash XOR byte`, then `hash = hash × prime` modulo 2^64.

**Path tag, hidden packs** (HIDDEN_NAMES set): the tag is the first 16 bytes of `HMAC-SHA256( K_path-tag, lookupKey )`, where `K_path-tag` is derived (section 5.3) from the `KeyTable` row named by the manifest item `pathTagKeyIdx`.

**Lookup.** A reader finds an entry by a binary search for the tag in the sorted `EntryTable`, then checks all entries with an equal tag. In an open pack it compares the stored name with the requested canonical path, byte for byte. In a hidden pack equal tags do not occur, and the found entry is the answer. In an open pack a reader MUST check that the `pathTag` of every entry equals the tag computed from its stored name, and every tombstone MUST have a name.

### 5.2 Chunking into blocks

* **Fixed chunking** (`chunkingMode` 0): the plain bytes of an entry are cut into pieces of the nominal block size (`1 << nominalBlockSizeLog2`, default 64 KiB; allowed range 16 KiB to 1 MiB). The last piece is shorter. No block has a plain size above 4 MiB.
* **Content-defined chunking** (`chunkingMode` 1, the VARIABLE_BLOCKS bit): the writer cuts the plain bytes of an entry with the FastCDC algorithm as section 5.2.1 defines it, using the minimum, average and maximum sizes of the manifest item `cdcSizes` (the average is `1 << nominalBlockSizeLog2`). This keeps block boundaries stable when bytes are inserted into or removed from a large entry, so that only the blocks near the change differ. The minimum is at least 64, the maximum at most 4 MiB, and minimum < average < maximum. The entries of a pack that has VARIABLE_BLOCKS are cut like this, except stream-scope entries (below) and passthrough entries, which are opaque and are cut into pieces of the nominal block size; a reader does not depend on how a block was cut.
* **Solid blocks**: a writer MAY pack several small entries (each at most a quarter of the nominal block size) into one solid block, in any deterministic order. Entries of unequal compression settings, or of data that an attacker controls and data that is secret, SHOULD NOT share a block.
* **Stream-scope entries** are compressed first. The compressed stream is then cut into pieces of the nominal block size (the last piece is shorter); content-defined chunking does not apply to it. The pieces are stored raw (block `codecIdx` = `0xFFFF`).

### 5.2.1 Content-defined chunking (FastCDC)

The cut points depend on the bytes and on the three sizes only, never on how the bytes are delivered to the writer. For the plain bytes `d[0..n)` of an entry the writer repeatedly takes the length of the next chunk from the bytes that are left (`size` = the number of bytes left, at most the maximum are looked at):

```
gear[i] (i = 0..255): SplitMix64 from the state 0x47555050414B3031 ("GUPPAK01"):
    state += 0x9E3779B97F4A7C15;  z = state;
    z = (z xor (z >> 30)) * 0xBF58476D1CE4E5B9;  z = (z xor (z >> 27)) * 0x94D049BB133111EB;
    gear[i] = z xor (z >> 31)                                   (all arithmetic modulo 2^64)
bits      = floor(log2(average))
maskSmall = the top (bits + 2) bits of a u64 set, the others zero
maskLarge = the top (bits - 2) bits of a u64 set, the others zero

next( d, size ):
    if size <= minimum: return size
    limit  = min( size, maximum );  normal = min( average, limit )
    hash = 0;  i = minimum
    while i < normal:  hash = (hash << 1) + gear[ d[i] ];  i += 1;  if (hash and maskSmall) == 0: return i
    while i < limit:   hash = (hash << 1) + gear[ d[i] ];  i += 1;  if (hash and maskLarge) == 0: return i
    return limit
```

The first `minimum` bytes of a chunk are not hashed. The last chunk of an entry is what is left and can be shorter than the minimum. An entry that is at most the minimum is one block.

Test vector: the bytes `b[k]` of the stream of a 32-bit generator `x = seed * 2654435761 + 12345` (modulo 2^32, seed 5), `x = x * 1664525 + 1013904223` before each byte, `b[k] = x >> 24`, 1 000 000 bytes, cut with minimum 2048, average 8192, maximum 32768: 108 chunks, of which the first six have the lengths 10411, 4315, 2197, 10600, 8518 and 9574.

### 5.3 Key derivation

The key provider returns for a `KeyTable` row a 32-byte content key `IKM`. Every key that the format uses is derived from it:

```
K(label) = HKDF-SHA256( IKM,
                        salt = titleId ‖ contentDomainId,
                        info = "GUPPACK1/" ‖ label ‖ 0x00 ‖ cipherTypeName ‖ 0x00 ‖ u32 keyGeneration,
                        length = 32 )
```

`cipherTypeName` is the type name of the `CipherTable` row of that `KeyTable` row, `contentDomainId` and `keyGeneration` come from the `KeyTable` row. For blocks and sections that use random nonces, `info` is extended with `‖ packId ‖ u64 generation`, so that random nonces under one content key do not accumulate across packs and generations. The labels are:

| Label | Key | Used for |
|---|---|---|
| `blk-enc` | `K_enc` | sealing blocks |
| `blk-siv` | `K_siv` | deriving deterministic nonces of blocks and sections |
| `sec-enc` | `K_sec` | sealing sections |
| `path-tag` | `K_path-tag` | hidden path tags |
| `entry-digest` | `K_entry-digest` | keyed content digests |

A key MUST be used with one purpose only (`K_siv` derives the nonces of blocks and of sections; the inputs never coincide, section 5.4). Implementations MUST wipe derived keys from memory after use.

### 5.4 Nonces

* **Deterministic nonce** (the default for blocks and sections that are encrypted with `xchacha20-poly1305`):

  ```
  nonce = first 24 bytes of HMAC-SHA256( K_siv, "GUPPACK1/siv" ‖ AAD ‖ LP(sealedPlaintext) )
  ```

  `AAD` is the exact associated data byte string of section 5.5, and `sealedPlaintext` is exactly the bytes that are encrypted: the compressed bytes (or raw bytes) of the block, including the length prefix and padding of a padded block. Because the nonce depends on what is sealed, a different compressor output under the same key can never reuse a nonce. A deterministic nonce MUST NOT be used with any cipher other than `xchacha20-poly1305`. Sections use `K_siv` with the section associated data, which starts with a different label than block associated data, so block and section nonce inputs never coincide.
* **Random nonce** (the `randomNonce` block flag, the RANDOM_NONCES bit): the nonce is drawn from a cryptographically secure random source. It is the only mode allowed for `aes-256-gcm`. Random nonces MUST come from a cryptographically secure generator that is never seeded per build. A writer that needs reproducible output (section 9.2) reuses the stored bytes of the unchanged blocks of the previous generation instead of sealing them again. Sections that use a random nonce record this in their section `flags` bit 4 (`randomNonce`); a reader accepts both modes since the nonce is stored with the data.
* The nonce is stored at the start of the stored bytes (section 3.7), so `blockId` and the section digest cover it.

Deterministic nonces make the stored bytes of an unchanged block identical in every build under the same key, which allows block-level patching and deduplication. They reveal which blocks are equal under one key; profiles that must hide this use random nonces (section 7.2).

### 5.5 Associated data

The associated data (AAD) of the AEAD binds each sealed object to its role. All integers are little-endian.

**Block AAD:**

```
LP("GUPPACK1/blk") ‖ LP(cipherTypeName) ‖ u32 keyGeneration ‖
LP(blockCodecName) ‖ codecParamsDigest[32] ‖ u16 dictIdx ‖ u32 plainSize ‖ u32 flags ‖ contentDomainId[16]
```

* `blockCodecName` is the codec family and type of the block's codec row, joined by `/` (for example `CompressionCodec/deflate`); it is empty if the block is stored raw.
* `codecParamsDigest` is the SHA-256 of the parameter block bytes `[paramsOffset, paramsOffset + paramsSize)` of the `StringTable`, including the 4-byte count (a block with count 0 is hashed); it is 32 zero bytes if `paramsOffset` is `0xFFFFFFFF` or the block is stored raw.
* `plainSize`, `dictIdx` and `flags` are the values of the `BlockTable` row.

**Section AAD:**

```
LP("GUPPACK1/sec") ‖ packId[16] ‖ u64 generation ‖ u32 typeId ‖ u16 sectionVersion ‖ u32 recordSize ‖
LP(cipherTypeName) ‖ u32 keyGeneration ‖ contentDomainId[16]
```

Because the AAD contains the pack identity, the generation and the type, protected sections cannot be moved between packs or generations that share a key.

### 5.6 Sealing a block (writer)

1. Take the plain bytes of the piece (section 5.2).
2. If the entry uses block scope, compress the piece with the entry's codec. If the result is not smaller than the piece, use the piece as is and record block `codecIdx` = `0xFFFF`. For uncompressed entries and stream-scope entries the piece is used as is.
3. If the block is padded, form `u32 payloadLength ‖ payload ‖ zero bytes` rounded up to a multiple of 4096.
4. If the block is not encrypted, the stored bytes are the result of step 3 (or step 2). Otherwise derive the keys (section 5.3), form the AAD (section 5.5), derive the nonce (section 5.4), seal with the AEAD, and the stored bytes are `nonce ‖ ciphertext ‖ tag`.
5. Compute `blockId` = SHA-256 of the stored bytes and write the `BlockTable` row.
6. Write the stored bytes at an offset that is a multiple of the block alignment, record the location in the location map, and skip to the next aligned offset.

### 5.7 Opening a block (reader)

1. Look up the location, check it (section 4.17), and **copy the stored bytes into private memory**.
2. In every profile of P1 and above (and always if the policy asks for it): compute SHA-256 of the copy and compare it, in constant time, with the `blockId` of the signed `BlockTable`. Refuse the block on a mismatch. Every fetch of stored bytes from storage into private memory MUST be verified in this way; only decoded bytes that are held in the reader's private cache may be reused without a new check. This check is what ties blocks that are found through the unsigned location map to the signature; it MUST NOT be skipped, and a CRC-32 MUST NOT be used instead of it.
3. If the block is encrypted, form the AAD from the signed `BlockTable` row and the tables, and open the AEAD from the private copy into a private buffer. On failure wipe the output and refuse the block.
4. If the block is padded, read `payloadLength`, check that it does not exceed the remaining length, and keep the payload.
5. If block `codecIdx` ≠ `0xFFFF`, decompress into a buffer of exactly `plainSize` bytes. A decoder that produces more or fewer bytes, or reports an error, means the block is refused. Decoders MUST be limited to `plainSize` output bytes.

### 5.8 Compression of entries and sections

* The compression of an entry is described by its `codecIdx`, its flags (section 4.11) and the `CodecTable` row. The codec is found with `CCodecRegistry::TryGetCodec( family, type )`, and its instance is created with the parameters of the row as a `CValueList`.
* **Block scope** decodes one block at a time, so any range of the entry can be read by decoding only the blocks that cover it.
* **Stream scope** feeds the stored plaintexts of the entry's blocks, in order, to one streaming decoder instance. The decoder output is limited to the entry `size`; more output means refusal. Reading forward to a later position skips decoded bytes; reading before the current position restarts the decoder at block 0. A reader MAY decode a small stream-scope entry fully into memory.
* The compressed form of a section (section flag `compressed`) uses the same codec descriptors.
* A writer chooses codec, parameters and scope per entry. Entries that are already compressed (for example Ogg, Opus, MP4, WebM, PNG, JPEG, KTX2) SHOULD be stored uncompressed.

### 5.9 Sub-ranges

An entry MAY declare named sub-ranges (the `subRanges` extension), for example the header and the mip levels of a texture. Every range starts at a block boundary of the entry (with fixed chunking its offset is a multiple of the nominal block size, with VARIABLE_BLOCKS the sum of the plain sizes of a prefix of the blocks), so it can be read and streamed independently. Ranges of one entry MUST NOT overlap and MUST lie within `size`.

### 5.10 Sealing and opening a section

**Writer.** Serialise the section. If `codecIdx` ≠ `0xFFFF`, compress it with that codec (section 5.8). If the section is protected, take the `KeyTable` row named by `keyIdx`, derive `K_sec` and `K_siv` (section 5.3), form the section AAD (section 5.5), derive the nonce (section 5.4; random if section flag bit 4 is set), and seal. The stored bytes are `nonce ‖ ciphertext ‖ tag`, or the compressed or plain bytes if the section is not protected. The digest of the section is the SHA-256 of the stored bytes.

**Reader.** Copy the stored bytes into private memory, verify the digest (signed packs), open the AEAD (wipe the output on failure), decompress into exactly `plainSize` bytes, and for table sections check that `plainSize` equals `recordSize × recordCount`.

The sections `SignedRoot`, `SignatureTable`, `StringTable`, `CodecTable`, `CipherTable`, `KeyTable` and `LocalState` MUST NOT be compressed, because they are needed to resolve codecs and keys (the first three, `KeyTable` and `LocalState` also MUST NOT be protected, see section 4.1). The other sections MAY be compressed.

## 6. Registered names and codec descriptors

### 6.1 Codec and cipher names

Names are those of the GUCEF codec registry (`CCodecRegistry`). A pack stores them in the `CodecTable` and the `CipherTable` (section 4.7).

| Family | Type name | Requirement |
|---|---|---|
| `CompressionCodec` | `deflate` (raw deflate, RFC 1951) | a conforming reader MUST be able to decode it |
| `CompressionCodec` | `zlib`, `gzip` | MAY be used |
| `CompressionCodec` | `zstd`, `lz4` | names reserved for these codecs; usable when a codec plugin provides them; no change of the format |
| `EncryptionCodec` | `xchacha20-poly1305` (key 32, nonce 24, tag 16) | profiles P2 to P4 MUST support it |
| `EncryptionCodec` | `aes-256-gcm` (key 32, nonce 12, tag 16) | MAY be used, with random nonces only |

A `CipherTable` row for a cipher other than the two named above MUST carry the parameters `nonceSize` and `tagSize` (decimal strings, in bytes), which define the layout of section 3.7 for it. Other `CompressionCodec` and `EncryptionCodec` names may be registered by any codec plugin. A pack that names them is valid; a reader that cannot instantiate a codec MUST fail the read of the entries that use it, with an error that names the codec family and type, and MUST NOT refuse the whole pack for a compression codec. A reader MUST refuse to mount a pack if a protected section or a block of an encrypted pack requires a cipher that is not available.

A new hash algorithm or signature algorithm is added to the format by a new incompat bit, a new `algorithmId`, and (for hashes) a new section version. In version 1.0 the hash is SHA-256, the signature is Ed25519 (`algorithmId` 1), the MAC is HMAC-SHA256 and the KDF is HKDF-SHA256. `algorithmId` values below `0x8000` are reserved for this specification; values from `0x8000` are free for private use.

### 6.2 Codec descriptor resolution

To open an entry or section with a `CodecTable` row, a reader:

1. reads the family string and type string from the `StringTable`, and checks that the family is `CompressionCodec`;
2. reads the parameter block (section 4.7) into a `CValueList`;
3. calls `TryGetCodec( family, type )`; on failure reports the missing codec as described in section 6.1;
4. creates a codec instance with the parameter list, and runs the decode in the sequence of section 5.7 or 5.8.

The registry interface is the reference model: a codec is identified by family and type name and configured with a list of string parameters. Outside GUCEF, a codec of the same name implements the same transform (`deflate` is raw deflate, RFC 1951). Parameters that only affect the compressor, such as `level`, are informational for a reader. A decode is complete when the codec reports the end of the stream or has consumed all its input; the output MUST then have the declared size.

The descriptors of a pack are fixed by the signature, so a pack cannot make a reader load a codec by any name other than the registry lookup. A policy MUST restrict the allowed codec names for P0 prefixes (default: `deflate` only) and the allowed cipher names for P2 and above, and SHOULD restrict codecs for other prefixes (section 7.1).

## 7. Security profiles and trust policy

### 7.1 Trust policy

The key that decrypts a pack ships with the application, so an attacker who controls the machine can extract it. The only root of trust that survives that is the signature: the signing key never ships. Everything that decides how strictly a pack is checked therefore belongs to the **application**, in a trust policy that is compiled in or protected in the same way as the application itself. The policy is not part of the pack, and nothing in the pack, in a configuration file or in a mount setting can relax it.

A trust policy is defined per mount prefix and contains:

* the required profile (section 7.2);
* the `titleId`, the channels and the set of allowed `packId` values for the prefix;
* the trust anchors: the Ed25519 public keys per channel, and revoked keys;
* the allowed ciphers, compression codecs and archive types;
* the minimum generation for each pack and the store of the highest generation seen (section 7.4);
* the catalog trust anchors (section 7.4);
* limits: nesting depth, number of mounts, sizes (section 7.7);
* whether packs with hidden names may be listed, and whether paths of such packs may be logged;
* whether development keys and key files are accepted (never in a release build);
* whether the storage is declared verified by the operating system (which alone permits zero-copy reads), and the maximum values of the cache and mapping budgets.

The pack's header bits, key identifiers and `claimedProfile` describe the pack and MAY make a reader refuse it. They MUST NOT make a reader accept less than the policy requires. Settings from configuration files, such as per-mount `ArchiveSpecificSettings`, MAY only make the checks stricter (for example a lower cache budget or an additional verification), never turn a required check off or select a key file for a prefix whose policy forbids it.

### 7.2 Profiles

A profile is a set of requirements. The reader checks the actual features of the pack against the required profile of the policy; the `claimedProfile` of the pack is used for diagnostics only.

| Profile | Name | Requirements of the reader (MUST) |
|---|---|---|
| P0 | Open | apply all bounds and limit checks of this document; no signature required; block integrity optional |
| P1 | Integrity | P0, plus: the pack is signed (SIGNED) and the signature verifies against a policy trust anchor; the `SignedRoot` binds all sections (section 4.3); `blockId` of every block is verified every time its stored bytes are fetched from storage (decoded bytes in the private cache may be reused); zero-copy reads of blocks are permitted only where the application declares the storage to be verified by the operating system |
| P2 | Protected | P1, plus: all blocks (except those of nested guppack passthrough entries, section 7.5) are encrypted with an AEAD from the policy's allowed list; deterministic nonces are used only with `xchacha20-poly1305`; per-entry content digests, if present, are keyed |
| P3 | Protected, hidden | P2, plus: HIDDEN_NAMES is set (128-bit keyed path tags); the `EntryTable`, `MetadataTable`, `EntryExtensions` and `LoadGroups`, and the `NameTable` if present, are protected sections; the pack is not listable by default and release packs SHOULD omit the `NameTable`; entry paths are not logged |
| P4 | Gated | P3, plus: every `KeyTable` row has `releaseMode` = 1 or the policy releases keys per entitlement; blocks use random nonces and padding; the pack is listed in a verified release catalog (section 7.4) |

* CRC-32 is never an integrity mode.
* Encryption without a signature is a development configuration only. An encrypted pack without a signature allows an attacker to point entries at other authentic blocks without any key, and MUST NOT be accepted by a policy that requires P1 or higher.
* Deterministic encryption reveals which blocks are equal under one key, and sizes remain visible; P4 uses random nonces and padding for that reason.

### 7.3 Shadowing and sealed prefixes

A reader inside a VFS that resolves a path through several mounts can be bypassed by an additional mount that serves the same path first. For prefixes whose policy requires P1 or higher, the application MUST ensure that a path under the prefix can only be served by the pack set that the policy names (a **sealed prefix**): no other archive, loose directory, alias or mount whose path equals the prefix, contains it or lies within it may be mounted. The pack set resolves a path across its own packs (base, patches, tombstones) by generation, according to section 8.8; the resolution inside the set never depends on mount order. Patch packs and mod packs cannot ask for priority: the format does not carry a priority. Prefixes are compared in the canonical form that the VFS uses to resolve paths, with case folded and the path normalised, so that case and normalisation variants of a sealed prefix are sealed too. Once an application has enabled sealed prefixes, mounting at a prefix that has no policy is refused in a release build (default deny); an application that has not enabled them keeps the behaviour of the VFS as it is. Archives that a pack of the set mounts for its own nested entries (section 8.6) belong to the set; they are not an exception that other mounts can use.

### 7.4 Rollback, generations and the release catalog

* A pack's `generation` is signed. The application stores, per `packId`, the highest generation that it has accepted (the high-water mark) in storage that the user cannot freely edit, and refuses a pack with a lower generation than the high-water mark or than the policy minimum.
* A **release catalog** (section 4.18) lets an application or a patcher check the current generation, the minimum generation and the revocation of every pack of a title, and detects old signed packs and frozen updates. A catalog is checked against its own expiry. P4 requires it. Protection against frozen updates and against missed revocation exists only where a catalog is required; P1 to P3 SHOULD use one when the title is patched online.
* For a pack set, the application also stores the root digest and generation of the chain head that it accepted, and refuses a set whose head is older. The catalog lists every member of a set.
* A patch pack binds the exact `baseRootDigest` of its base (section 4.3). A reader of a patch pack MUST refuse to apply it to a base with a different root digest. A nested pack's `nestedRootDigest` (section 4.14) binds the nested pack's root digest, so a nested pack cannot be replaced by an older signed copy.

### 7.5 Nested archives and passthrough

* A pack may contain archives of any type that the VFS can mount (including other guppacks). The reader mounts them according to section 8.6.
* **Passthrough storage** (an entry with the `passthrough` flag, stored raw and contiguous) makes a zero-copy window possible. A writer MUST use it only for a nested guppack, and a reader MUST refuse passthrough for any other entry when the policy requires P2 or higher, because a plain nested archive would hold unprotected content next to protected content. For a passthrough nested guppack: its `nestedRootDigest` MUST be present in the entry extensions and bound by the outer signed index; its own profile MUST be at least the outer pack's required profile; it MUST be signed by the same trust root; and the outer reader verifies the nested pack through the nested pack's own signed index, instead of the per-block `blockId` check of the outer blocks.
* At P3 and above nested archives MUST be guppacks with HIDDEN_NAMES: other archive plugins can expose plaintext through temporary files and caches, list internal names, and parse with weaker limits.
* All other nested archives are stored like any entry (encrypted and verified in P2 and above) and are read through a decoding stream.
* The policy of a nested pack is inherited from the pack that contains it: the nested pack MUST meet the same or a higher profile.

### 7.6 Keys

* Keys come only from the application's key provider. **The key provider MUST release a content key only to a pack that verified under a policy of P1 or higher, whose prefix policy names that `contentDomainId` and the `titleId` of the pack; an unsigned pack MUST NOT receive a production key, and a pack whose `contentDomainId` belongs to the policy of another prefix MUST be refused.** A key file is a development means for P0 and P1; a policy for a release build MUST reject development keys.
* A client holds keys per content domain and generation, never one root secret for all titles. A key with `releaseMode` 1 is only released after an entitlement check and is kept in memory only.
* Keys are held in secure memory, wiped after use, and kept out of crash dumps.
* A new key generation protects only content sealed with it; old blocks remain readable by the old key.
* A codec that holds production keys MUST NOT work as an encryption oracle for callers other than the pack reader (section 11).

### 7.7 Limits for untrusted packs

A reader applies at least these limits. A policy MAY set lower ones.

| Item | Default limit |
|---|---|
| `headerSize` | 65536 bytes |
| feature words per set | 4 |
| `sectionCount` | 256 |
| signature records | 8 |
| entries | 4 194 304 |
| blocks | 16 777 216 |
| block `plainSize` | 4 MiB |
| block `storedSize` | 8 MiB |
| section `plainSize` | 1 GiB (`SignedRoot`, `SignatureTable`: 1 MiB) |
| TLV nesting depth | 4 |
| TLV value size | 1 MiB |
| name length | 1024 bytes |
| nesting depth of archives | 3 |
| total mounts over the whole tree of one top-level mount | 4096 |
| total `blockCount` over all entries | 4 × the number of blocks |
| decoded index memory per pack (all sections together) | 2 GiB |
| `recordSize` | 4096 bytes |
| `size` of a stream-scope entry | 256 MiB |
| `localStateSize`, `journalSize`, `freeExtentCount` | 1 GiB, 1 MiB, 1 048 576 |
| dictionaries | 256 dictionaries of at most 64 MiB each |
| parameter block | at most 64 pairs; `count × 6 ≤ paramsSize` |
| catalog size | 16 MiB |

Further rules: all arithmetic on sizes and offsets is checked 64-bit arithmetic; sections lie within the file and do not overlap; the `EntryTable` is sorted as section 4.11 requires; decompression output is bounded by the declared size; nested mounts are limited by depth and count, and cycles (the same `packId` and root digest being mounted inside itself) are refused. The reader MUST NOT use a generic parser with unbounded recursion on data of an untrusted pack; the TLV encoding of section 4.5 is the only structured format inside a pack. A `storedSize` smaller than the nonce length plus the tag length of an encrypted block is refused. The range `[extOffset, extOffset + extSize)` MUST lie within `EntryExtensions`, and `paramsOffset + paramsSize` within the `StringTable`. A reader computes the block prefix sums once per pack, so that checking the entry sums is linear in the total number of blocks.

## 8. Reading a pack

### 8.1 Opening

1. Read the preamble and header. Check the magic, `endianCheck`, `headerSize` bounds, version, feature words (sections 2 and 3.2) and `headerCrc32` (a mismatch means damage and the pack is refused).
2. Read the section table (at most 256 entries) and check the rules of section 3.3.
3. If the pack is signed: follow section 4.3 (verify the signature first, then compare the header copies, then verify every row digest). The policy decides whether an unsigned pack is acceptable (section 7.2).
4. Decrypt protected sections and decompress compressed sections into private memory, then parse them with the limits of section 7.7.
5. Check the cross-references: counts, ranges, indices into the tables, the ascending order of the `EntryTable` (section 4.11), uniqueness of lookup keys (open packs), `LocalState` consistency.
6. For the split layout, open volumes lazily; check each volume header on first use (section 3.4).
7. Check the generation against the high-water mark and the catalog (section 7.4).

### 8.2 Finding an entry

Strip the leading `/`, normalise the path to NFC, check the canonical path (refuse a path that violates it) and compute the lookup key and the path tag (section 5.1). Search the `EntryTable`. A tombstone answers "does not exist". With overlays, resolve across the pack set (section 8.8). Report "not found" and "refused" with the same error for hidden packs.

### 8.3 Reading a block

Follow section 5.7. The reader keeps decoded blocks in a cache with a byte budget and least-recently-used eviction. Cache entries and verification results MUST be keyed by (mount instance, block index), never by `blockId` alone, so that a pack that declares a foreign `blockId` cannot make a reader serve its bytes for another pack. In profiles P3 and higher a cache entry is wiped when it is evicted.

### 8.4 Memory mapping

* A reader MAY map volume files read-only. It SHOULD map windows of at least the view granularity, sized by a budget (for example 64 MiB to 1 GiB each), so that very large volumes can be used on 32-bit address spaces and so that blocks can be paged in and out.
* **The reader MUST copy the stored bytes of a block into private memory before hashing, decrypting or decompressing them**, and MUST copy the header, the section table and every section into private memory before verifying and parsing them. Other processes can modify mapped memory at any time, and a cipher that reads its input twice would otherwise be open to a double-fetch attack. A reader MUST NOT keep pointers into mapped memory in parsed structures.
* A reader SHOULD open volumes in a mode that does not allow other writers (on Windows `FILE_SHARE_READ` only). This is best effort and not a security control, because not every platform offers it: the verification of every fetch (section 5.7) is what protects the reader. A reader MUST handle I/O faults caused by truncated files (for example SIGBUS or an in-page error) as read errors.
* **Zero-copy** reads, handing out the mapped bytes of an uncompressed, unencrypted entry directly, are permitted for profile P0, and in other profiles only where the application declares the storage verified by the operating system. For a passthrough nested guppack the nested reader verifies what it reads.
* A reader SHOULD offer pinned ranges for very large entries (a view of a byte range that is released by the caller) and a prefetch operation for entries or load groups.

### 8.5 Reading entry bytes

* **Block scope or uncompressed**: find the blocks that cover the range (using the block plain sizes and `offsetInFirstBlock`), open them (section 8.3), and copy the requested part. Blocks are independent, so they may be opened in parallel.
* **Stream scope**: follow section 5.8.
* A reader MUST NOT return more bytes than the entry `size`, and MUST check that the sum rules of section 4.11 hold for the entry before it returns data. A reader SHOULD build a prefix sum of the block plain sizes when it opens an entry, so that range reads need no repeated summation.

### 8.6 Sub-archives

When the application asks the VFS to mount sub-archives automatically, a pack mounts every non-tombstone entry with the `isArchive` flag:

* The archive type is taken from `archiveTypeIdx`; for open packs without it, from the file extension.
* The mount path is the mount path of the parent combined with the canonical path of the entry. For packs with hidden names the mount name is opaque (derived from the entry index) and the path is not logged.
* The recursion setting of the parent applies to the nested archive. The depth limit, the mount limit and cycle detection of section 7.7 apply.
* For a passthrough nested guppack, the nested pack is mounted from a window onto the bytes of the entry (section 7.5). Other nested archives are mounted from a stream that is read through section 8.5.
* The policy of the parent is inherited (section 7.5).
* A reader refuses a pack in which the path of an entry that is not a directory entry is a segment prefix of the path of another entry (section 4.11); for an archive entry the mount paths would collide.

### 8.7 Passthrough entries

The entry bytes are read from the contiguous raw blocks as one range. The reader checks that the blocks are contiguous in the location map, and that the range `size` equals the sum of the block plain sizes. Every passthrough block MUST be verified against its `blockId` (section 5.7), except the blocks of a nested guppack that is bound by a `nestedRootDigest`, which the nested reader verifies. The window that the nested reader receives is exactly `[start, start + size)` of the entry, and offsets outside it are refused. A nested guppack MUST use `layout` 0 (a nested pack with SPLIT_VOLUMES is refused), MUST have the `titleId` and the channel of the outer pack, and MUST have a `packId` that differs from that of every other pack in the set.

### 8.8 Overlays and tombstones

A pack with the OVERLAY bit names a base pack (`basePackId`, `baseRootDigest`). A patch pack is a pack of its own: it has its own `packId` and `BlockTable` and holds only the entries and blocks that are new or changed, entries it does not contain come from the base, and its entries never refer to blocks of the base. Its `generation` MUST be greater than that of its base. A pack set resolves a path as follows:

1. Order the packs of the set by their position in the patch chain: the base first, then every patch pack whose `baseRootDigest` is the root digest of the previous pack (the chain order is authoritative; generations are compared only within one `packId`).
2. For a path, the entry in the latest pack that has the path wins. If that entry is a tombstone, the path does not exist.
3. A patch pack is accepted into a set only if it is signed by the same trust root and the same channel as the set, and the catalog lists it where a catalog is used. A pack that is not part of the signed chain cannot hide entries of the base. Mod packs are never members of a sealed set: they are mounted under their own prefix that the policy gives them (for example `/mods/<id>/`) and cannot name a base outside it. A pack that contains tombstones MUST have a base binding.
4. A set with two packs that bind the same `baseRootDigest` MUST be refused, and so MUST a set whose chain head is older than the stored head (section 7.4).

### 8.9 Errors

A reader reports at least: not found; refused (policy, signature, digest, tag failure); unsupported (unknown incompat bit, unknown major version, missing cipher); damaged (bounds, structure); and codec missing (naming family and type). Error messages MUST NOT contain key material, and MUST NOT contain entry paths of packs with hidden names.

## 9. Writing a pack

### 9.1 Procedure

A writer produces a pack in one pass over the entries, then writes the index.

1. **Inputs**: the entries (canonical path, bytes, optional metadata), a build profile (section 12.4), the key material or key provider (for protected packs), and the signing means (for signed packs).
2. **Validate names**: apply section 5.1 to every entry; refuse equal lookup keys and equal collision keys; compute path tags and refuse tag runs longer than allowed (section 4.11).
3. **Order**: arrange the entries in a deterministic order. If the build profile gives a load order or load groups, place the blocks of the entries of a group next to each other. Otherwise use ascending lookup key order.
4. **Choose per entry**: compression codec, parameters and scope (section 5.8); solid packing (section 5.2); passthrough (section 7.5); sub-ranges (section 5.9). Entries that are already compressed are stored uncompressed.
5. **Seal the blocks** (section 5.6). Identical stored bytes MAY be stored once and shared by several entries, within the same key domain.
6. **Place the blocks**: write them to the single file or to volumes, aligned (section 3.6). Start a new volume when `maxSize` would be exceeded. Record every location in the location map. The blocks of a passthrough entry are contiguous.
7. **Build the tables**: `StringTable`, `CodecTable` and `CipherTable` (only the rows in use, in first-use order), `KeyTable`, `VolumeTable`, `BlockTable`, `EntryTable` sorted by `pathTag`, `NameTable`, `MetadataTable`, `EntryExtensions`, `LoadGroups`, `Dictionaries` and `Manifest`.
8. **Compress and protect sections** as the profile requires (sections 3.3, 5.4, 5.5 and 5.10), and record codec, cipher and key indices in the section table.
9. **Compute the digests** of the stored bytes of every signed section, build the `SignedRoot` (section 4.3), and compute the root digest.
10. **Sign**: sign the signature input with the signing key, or write the signature input to an external signer and insert the returned signature (**detached signing**: the signing key never needs to be on the build machine). Write the `SignatureTable`.
11. **Write** the `LocalState`, the sections, the section table and finally the header with the header CRC-32. In the split layout write the index file to a temporary file and move it into place atomically; write volumes before the index file.
12. **Verify**: re-open the written pack with the reader of the same profile and compare the digest of every entry with its source.

### 9.2 Determinism

Two builds from identical inputs, build profile, keys and tool versions MUST produce identical bytes, except for the signature if the signing algorithm is randomised (Ed25519 is not). This requires: no timestamps or host data in hashed or sealed bytes (the `modificationTime` extension is taken from the source files, not from the build time); a stable order of entries, sections and table rows; deterministic nonces; fixed compressor versions and settings; and unique, sorted parameter blocks. This is what makes block-level patching possible. Packs that use random nonces are reproducible only for the blocks that the writer takes over unchanged from the previous generation.

### 9.3 Minimal features

The writer sets in the header only the feature bits that the pack uses, writes `formatMinor` 0 as long as only features of this document are used, and uses the lowest `sectionVersion` of every section. It MUST set the matching incompat bit for each feature of section 2.2 that the pack uses.

## 10. Patching model

This section describes what a patcher may do. It is informative about the patcher application and normative about the format, so that packs and patchers written independently agree.

### 10.1 What a patcher needs and never needs

A patcher needs only public information: the new signed index (the sections as stored bytes, protected sections as opaque bytes), the signature, the release catalog, and the blocks it has to fetch, addressed by `blockId`. It never needs a content key or a signing key, and it never decrypts anything. It holds the public trust anchors, so it can verify what it applies.

### 10.2 Procedure

1. Fetch the catalog and the new `SignedRoot` and `SignatureTable`, with size limits applied before any signature check.
2. Verify the catalog (signature, expiry, version) and the signature of the new `SignedRoot` against the trust anchors; check that the new root has the same `packId`, `titleId`, `channel` and `layout` as the installed pack and is the root that the catalog lists for that `packId`; check that the new generation is higher than the installed one and not lower than `minGeneration`, and that the root digest agrees with the catalog.
3. Fetch the other index sections, and verify each one against its row digest in the `SignedRoot`.
4. Compare the `blockId` values of the new `BlockTable` with those of the installed pack. The blocks that are not installed are the blocks to fetch; blocks that are installed are kept.
5. Fetch each missing block, and verify its SHA-256 against the `blockId` before writing it.
6. Write the new blocks only into new volumes (in the single-file layout: appended at the end of the file) or, for a pack that is not mounted, into free extents. The patcher MUST NOT trust the free extents of `LocalState`: it recomputes the free space from the signed tables and the validated location map, or checks every extent against them (no overlap with the header, the sections, `LocalState` or any block of the current or the new generation, and within the volume size). It never writes over a block in use.
7. Journal the update: write an update begin record (`kind` 1) to the journal with the target generation and the new root digest. A patcher writes a block only after its stored bytes were verified against the `blockId` of the new signed `BlockTable`.
8. Write the new `LocalState` (location map, free extents), the new sections and the new section table, then replace the header fields that change (all fields that carry a signed copy, and the location fields `sectionTableOffset`, `sectionCount`, `localStateOffset`, `localStateSize`) and `headerCrc32`. The result must again satisfy section 4.3 for the new `SignedRoot`. In the split layout the new index file is written whole and moved into place atomically.
9. Write an update commit record (`kind` 2). Old blocks that are no longer referenced become free extents.

### 10.3 What a patcher may change

* the volumes it adds, and the free extents it uses;
* `LocalState`, which is unsigned by design;
* the index sections and the header, replaced by the content of a newer, signed generation.

It MUST NOT change the stored bytes of a block in place, MUST NOT write outside the pack's own files, MUST derive volume names from the base name and the volume index only, MUST NOT follow symbolic links or reparse points, and MUST run without elevated privileges, or else MUST resolve every path beneath the pack directory without following any path component (for example `openat2` with `RESOLVE_BENEATH` and `RESOLVE_NO_SYMLINKS`, or a per-component reparse point check on Windows), MUST refuse files with a link count above 1, and MUST write only through handles it opened at the start of the update.

### 10.4 Crash safety

* Everything that is appended is referenced only after the header (or the index file) has been replaced, so an interruption before that leaves the old generation intact. The appended data is then free space.
* The header is small (writers keep it at most 4096 bytes, section 3.2) and replaced by one write; the index file of a split pack is replaced atomically.
* After an interruption, an update journal that ends with a `begin` record and no `commit` record means that the update has to be completed or repeated. The journal is unsigned and only triggers a restart: the patcher repeats the procedure from step 2, and the target always comes from the verified catalog, never from the journal; every step is idempotent. A reader that mounts such a pack verifies it as usual, and accepts whichever consistent generation the header and the `SignedRoot` describe.

### 10.5 Compaction and deltas

* **Compaction** (rewriting volumes to remove free extents) moves stored bytes only. It does not need keys, and it changes only the location map.
* **Deltas** are exchanged per block: a unit of transfer is a block identified by `blockId`. Because nonces are deterministic and compression is deterministic, an unchanged resource yields identical blocks. Content-defined chunking (VARIABLE_BLOCKS) keeps block boundaries stable inside large entries when bytes are inserted. Byte-level deltas of plain content (such as bsdiff) are not defined for protected packs, because applying them needs the plain bytes and therefore the key on the client.
* A reader and a patcher MUST share one implementation of the parsing and verification rules, so that they cannot read the same pack differently.

### 10.6 Two ways to deliver an update

An update of a title can be delivered in either of two ways, or in both.

* **Patch packs.** The publisher builds a signed pack that holds the entries that are new or changed and tombstones for the entries that are gone, binds the exact root digest of the pack before it (section 4.3) and lists every pack of the chain in the release catalog (section 4.18). A client adds the files to what it has and a reader resolves the chain as described in section 8.8. The patcher moves files and applies nothing; the reader verifies the whole chain when it mounts it, and refuses all of it if any link is wrong. The unit of transfer is a file, the size of an update is that of the new and changed entries.
* **Block level update.** The publisher builds the new generation of the pack whole. A patcher compares the block tables, fetches the blocks that the installed pack does not have, and builds the new generation from stored blocks, following sections 10.2 to 10.5. The unit of transfer is a block, no key is involved, and the size of an update is that of the new blocks.

An application that publishes updates chooses per pack. A chain of patch packs is folded into a new base by building a complete pack with the same `packId` and a higher `generation` and listing it in the catalog. `GuppackPatchingGuide.md`, next to this document, explains both ways step by step for the authors of launchers, patchers and publishing tools, and says which parts of the reference implementation exist.

## 11. Security considerations

### 11.1 Threat model

The format is designed against these attackers, at the profile named in section 7.2:

| Attacker | Goal | Countermeasure |
|---|---|---|
| a user with file access | read assets, unpack them with a tool | encrypted blocks and sections (P2, P3); hidden names (P3) |
| a user with file access | change assets, add or swap content, use a modified pack | signed root, block digests, AEAD (P1 and above) |
| a user with file access and the extracted content key | forge blocks, or point entries at other blocks | the `blockId` check against the signed `BlockTable` on every fetch of stored bytes; signature required by policy |
| a user with file and configuration access | turn off the checks, point at their own key or an unsigned pack | policy compiled into the application; settings may only be stricter |
| a mod or another archive | override a protected path | sealed prefixes and pack sets (section 7.3) |
| a network attacker or an old copy | roll back or freeze updates | generations, high-water mark, signed catalog with expiry (freeze and revocation protection only where a catalog is required) |
| a hostile pack (mod, uploaded content) | exploit the reader | limits, bounded parsing, no unbounded recursion, codec and archive allowlists (section 7.7) |
| a local process | change mapped memory during reading | copy before verify (section 8.4) |

### 11.2 What the format does not protect

A person who controls the running application and its memory can read decoded content and keys while the application uses them. Nothing in a file format changes that. The profiles raise the cost of extraction (P4 releases keys only after an entitlement check and keeps them in memory, and custom cipher implementations can add obfuscation) but they are not a guarantee against a determined attacker who owns the machine.

### 11.3 Cryptographic rules

* A nonce MUST NOT be reused under one key for different plaintext. Deterministic nonces are derived from exactly the bytes sealed (section 5.4); any change of the compressed form therefore changes the nonce. Writers MUST use one codec instance per thread.
* Deterministic nonces are allowed only with `xchacha20-poly1305`. `aes-256-gcm` MUST use random nonces.
* Each key has one purpose (section 5.3). The associated data binds the role, the cipher, the key generation, the codec, the content domain and the sizes (section 5.5), so sealed objects cannot be moved between roles, packs or generations.
* Authenticity of protected content comes from the signature, not from the content key: any holder of the content key can create valid ciphertext. The `blockId` check (section 5.7 step 2) is therefore required in every signed profile.
* A decryption failure MUST wipe the output buffer. A cipher implementation that releases unauthenticated plaintext on a tag failure MUST NOT be used without that wipe.
* A codec that holds production keys MUST NOT work as an encryption or decryption oracle for callers other than the pack reader of the process (for example by requiring a capability that only the reader holds, and by offering decryption only in release builds).
* Cipher implementations MUST be constant-time with respect to key and data (table-based AES implementations MUST NOT be used). Tags, digests and signatures are compared in constant time.
* The message prefix of the signature input (pure Ed25519, RFC 8032, no context parameter) separates pack signatures from signatures of other kinds that use the same key type. A signing key MUST NOT be used for another purpose.
* The signing keys are kept offline or in a hardware module, per channel; the build uses detached signing (section 9.1).

### 11.4 Information that remains visible

* Sizes (`storedSize`, `plainSize`) and the number of blocks and entries are visible without the key, and with unpadded blocks the boundary of every entry (the shorter last block). P3 and P4 reduce this with block ordering by load group and with padding.
* Deterministic encryption shows which blocks are equal under one key, and which blocks changed between two generations of a pack.
* A `NameTable` that is present makes the pack fully listable for every holder of the key; P3 release packs SHOULD omit it. Tombstones and tags that stay the same across generations show which paths were removed or changed, and the time that a lookup takes can differ between found and not found.
* A per-entry content digest in an open or P2 pack confirms guesses of file content; in P2 and above digests are keyed or protected.
* The compression ratio of a block can reveal information about its content. Data that an attacker can influence MUST NOT share a block with data that is secret.

### 11.5 Logging and errors

An implementation MUST NOT log entry paths of a pack with hidden names, nor key material or the keys' identifiers in clear in release builds. It SHOULD pass messages through a redaction mechanism. A VFS that logs paths applies the same redaction to sealed prefixes of hidden packs. "Not found" and "refused" are indistinguishable to the caller of a hidden pack.

### 11.6 Conformance of readers and writers

A reader that claims profile Pn conformance MUST enforce all MUST rules of sections 4, 5, 7 and 8 for that profile and below. A writer that claims conformance MUST satisfy sections 2.5, 5 and 9, and a pack it writes for a profile MUST satisfy the requirements of section 7.2 for that profile.

## 12. Using guppack from GUCEF (informative)

The names in this section describe the GUCEF implementation. They are not part of the file format.

### 12.1 Plugin and archive type

The plugin `vfspluginGUPPACK` registers the VFS archive type `guppack` with the file extension `guppack`, and an archive writer for the same type. Load the plugin before mounting a pack. A mount names the index file (the `.guppack` file); volumes are found next to it by their derived names. The plugin is a thin adapter: the reference implementation of the format (parsing, reading, building, signatures, encryption) is the library `gucefGUPPACK` in `platform/gucefGUPPACK`, which tools and other plugins use directly without the VFS.

The plugin also registers the read only archive type `guppackdelta` with the file extension `guppackdelta`, which shows a delta pack for inspection (the listing of what it adds, changes and deletes, the header as text); the settings, the policy and the key of the mount are those of a pack, `guppackdelta.base` names the base pack that the files that refer to it are read with, and a delta that the policy does not accept is not mounted.

The archive type `guppack` with the setting `guppack.layers` (and the type `guppacklayers`, which always has layers) mounts a pack with an ordered chain of delta packs over it as one tree; section 14.14 rule 6 gives the rules of the chain and `GuppackPatchingGuide.md` section 4.5 the mount.

Like other archive plugins, the archive supports mounting from a path and from an already opened resource (a pack inside another archive). When the application asks for automatic mounting of sub-archives, the archive mounts the entries described in section 8.6.

### 12.2 Mount settings

Settings are given as archive-specific settings of the mount. They may only make checks stricter (section 7.1). Values are clamped to the maximum that the policy gives, and an unknown value of `verifyBlocks` is refused.

| Setting | Meaning |
|---|---|
| `blockCacheBytes` | byte budget of the decoded block cache |
| `mapViewBytes` | size of a mapped view window; 0 disables mapping |
| `verifyBlocks` | `always` switches on the `blockId` check of every fetch for a P0 pack (it is always on at P1 and above) |
| `guppack.patches` | the patch packs of the mounted base, a comma separated list of file names in the directory of the index file, in the order of the chain (section 8.8). A name that is a path, a pack that does not extend the one before it, or a pack that the policy does not accept makes the whole mount fail |
| `guppack.layers` | the delta packs that are laid over the mounted base, a comma separated list of file names in the directory of the index file, in the order of the versions that they make. They are listed and never looked for. A name that is a path, a layer that does not apply to the version below it (by its pack, its generation or its content), or a layer that the policy does not accept makes the whole mount fail, with the reason. A mount has patch packs or layers, not both |
| `keyFile` | a key file for development; refused by a policy that forbids it |
| `guppack.requiredProfile` | the least protection that is accepted: `open`, `signed`, `protected` or `protectedHidden` (P0 to P3). Without it, trust anchors require `signed` |
| `guppack.trustAnchors` | the public keys whose signatures are accepted: 64 hexadecimal digits each, comma separated, each followed by `@` and a decimal channel when it is trusted for that channel only |
| `guppack.titleId`, `guppack.packId` | accept only packs of the title, or only the packs of the comma separated list: ids of 32 hexadecimal digits |
| `guppack.minimumGeneration` | refuse a pack of a lower generation |
| `guppack.keyProvider` | the name of a key provider that the application registered; a name that is not registered makes the mount fail, and so does a content key that does not open the blocks of the pack |
| `prefetchGroups` | names of load groups to prefetch after mounting |

When the application has a trust policy for the mount path, the settings `guppack.requiredProfile` to `guppack.keyProvider` are added to it: the higher profile and generation hold, only trust anchors, titles and packs that both name are accepted, and the key provider of the policy is used if it has one. Trust anchors of a mount are not added to a policy that has none, except to one that accepts unverified packs, which then accepts verified packs only. Settings that leave nothing to accept make the mount fail. Without a policy of the application these settings are the policy of the mount; whoever can write them then decides which packs are trusted. A setting that cannot be read makes the mount fail. No setting holds a secret key.

A nested pack that is mounted automatically inherits the required profile, the trust anchors, the title and the key provider of the mount around it. `guppack.packId` and `guppack.minimumGeneration` identify the outer pack and are not inherited.

### 12.3 Trust policy

The application gives the plugin a trust policy for each mount prefix (an object of the class `CGupPackTrustPolicy`, indicative name) with the contents of section 7.1, and a key provider. A separate application plugin can supply the policy, the trust anchors and the key provider for a title, and other codec plugins can register additional cipher codecs under their own names (section 6.1), without any change to the format or to this plugin.

Sealed prefixes (section 7.3) are declared on the VFS: `SealPrefix( prefix, "guppack" )` makes the pack set the only thing that can be mounted at, above or below the prefix, `UnsealPrefix()` lifts it. Mounts of another archive type, aliases and VFS roots that would serve a path of the prefix are refused, also when the prefix is written in another case or with other separators. An archive that is mounted from a resource that was read from the mount below the prefix (a nested archive of the set) is not refused. A prefix cannot be sealed while an archive of another type serves it.

### 12.4 Build profile

A writer is controlled by a JSON build profile. The schema:

```
{
  "profile": "P0" | "P1" | "P2" | "P3" | "P4",
  "layout": "single" | "split",
  "volumeMaxBytes": 2147483648,
  "blockSizeLog2": 16,
  "alignmentLog2": 12,
  "chunking": "fixed" | "fastcdc",
  "cdc": { "min": 16384, "avg": 65536, "max": 262144 },
  "padBlocks": false,
  "cipher": { "type": "xchacha20-poly1305", "keyId": "<hex>", "contentDomain": "<hex>", "keyGeneration": 1 },
  "signing": { "mode": "key" | "detached", "keyIdHint": "<hex>" },
  "rules": [
    { "glob": "**/*.json", "compression": { "codec": "deflate", "params": { "level": "9" }, "scope": "stream" } },
    { "glob": "**/*.ogg",  "compression": null },
    { "glob": "**",        "compression": { "codec": "deflate", "params": { "level": "6" }, "scope": "block" } }
  ],
  "loadGroups": [ { "name": "menu", "globs": ["ui/**"] } ],
  "order": [ "<glob>", "..." ]
}
```

The first matching rule decides. A `compression` of `null` stores the entry uncompressed. `scope` is `block` (random access, the default) or `stream` (the best ratio, sequential).

### 12.5 Tools

The `GucefArchiver` tool lists and extracts any mountable archive, including guppacks that its policy allows, and its `create=<file> input=<directory>` command builds an unsigned guppack (compression and scope as options). Signed packs, protected packs and patch packs are built through the builder interface of the guppack library (`CGupPackBuilder` in `platform/gucefGUPPACK`). Its `delta=<file> base=<root> result=<root>` command makes a delta pack (section 14) with the keys and the trust that its options name, and its `inspect=<file>` command prints the header, the identity, the statistics and the entries of a pack or of a delta pack, never key material. Its `apply=<delta> target=<pack or directory>` command applies a delta (the block level update of section 14.14), its `compact=<output> base=<pack> layers=<delta,...>` command makes one pack of a pack and the delta packs over it, and its `recover=<path>` command completes or takes back an update that was cut. `GuppackPatchingGuide.md` describes the publishing of updates.

## 13. Test vectors

Test vectors make a reader or writer verifiable without access to the reference implementation. They are produced by the reference implementation and published with it, in files next to this document, in these forms:

| Vector | Content |
|---|---|
| open P0 pack | a pack of a handful of entries (block-scope compressed, stream-scope compressed, uncompressed, solid, a nested guppack as passthrough), with expected entry bytes |
| signed P1 pack | the same entries, with a test signing key and its public key |
| protected P2 pack | the same entries with a test content key, the derived keys of every label, and the nonces |
| hidden P3 split pack | an index file and two volumes, hidden names |
| negative packs | one pack per rule that MUST be refused: unknown incompat bit, duplicate section, flipped header feature bit, wrong section digest, swapped block through the location map, wrong key, decompression bomb, truncated volume, over-deep TLV nesting, rolled-back generation |
| key derivation | input and output of `K(label)` for every label of section 5.3 |
| chunking | the lengths of the chunks of a stream of bytes (section 5.2.1) |
| delta pack | a signed delta pack between two small packs, with their content and the description of the instructions (section 14.15) |
| path tags | canonical paths, lookup keys and tags for open and hidden packs |

Test keys in the vectors are published test values and are never used in release builds.

The directory `vectors/` next to this document holds the reference packs of the first four rows (an open pack, a signed pack, a protected pack and a split pack with hidden names), the test keys and the digest of the content of every entry, and the delta pack of section 14.15 with the two packs it is made from. Its `README.md` describes how to use them. The negative cases and the key derivation are exercised by the tests of the reference implementation, which build the damaged packs themselves; they are not published as files.

## 14. Delta packs (`.guppackdelta`)

This section is normative. It defines the delta pack: a file that holds the difference between two versions of a pack, so that the second version can be made from the first by a program that holds no content key. The format reuses the encodings of the pack (tables, TLV items, parameter blocks, the section table, the signed root and the sealing of sections). The reference implementation of the delta format is in the same library as that of the pack, `gucefGUPPACK`; the single-implementation rule of section 10.5 applies to both.

### 14.1 Purpose and scope

A delta pack:

* names the **base**, the version of the pack that it applies to, and the **result**, the version that it makes, each by its **logical identity** (section 14.3) and not by the layout of any file;
* lists, for each path that differs, an **instruction**: the path is added, deleted, has a changed content or has changed attributes, for files and for directories (sections 14.7 and 14.8);
* gives, for each added or changed file, the **block level difference**: the blocks of the result content in order, of which the blocks that the base has are references and the others are carried by the delta, stored exactly as a pack stores them (compressed, and sealed when the pack is encrypted);
* is **signed** with the pack key and **protected** like the pack: the same signature, trust policy, key and sealing rules apply (section 14.9);
* can carry the **signed index of the result** (section 14.11), so that the result can be verified without any other input.

A delta pack is a single file. A delta pack applies to one pack, which is a pack file with its volumes, and not to a chain of patch packs; a chain is brought to one pack (or to the files it serves) first. The extension of the file is `.guppackdelta`.

### 14.2 File layout

```
offset 0                +-----------------------------------------------+
                        | header (128 bytes)                            |
dataOffset (128)        +-----------------------------------------------+
                        | data region: the stored bytes of the blocks   |
                        | that the delta carries                        |
                        +-----------------------------------------------+
                        | sections (stored bytes, each 8-byte aligned)  |
sectionTableOffset      +-----------------------------------------------+
                        | section table                                 |
                        +-----------------------------------------------+
```

The order of the parts after the header is the order the reference writer uses; a reader MUST locate parts only through the offsets of the header and the section table. A delta can be written in one pass: the data region first, the sections and the header last.

### 14.3 Logical identity of a version

The identity of a version of a pack is the tuple **(packId, titleId, generation, kind, digest)**. It never depends on how the content is laid out in files, so a pack that was compacted, or built again with other volume sizes, is the same version as long as its signed content is the same.

| `kind` | Name | `digest` |
|---|---|---|
| 1 | signed root | the **root digest** (section 4.3) of a pack that is signed and whose signature verified: SHA-256 of the `SignedRoot`. It covers every signed section and so the block table, the entries and the manifest, and not the volume layout |
| 2 | content catalog | the **content catalog digest** of a root that is not a signed pack: a directory, a set of files, an archive of another format or a pack that is not signed |

The content catalog digest is `SHA-256( "GUPPACK1/catalog" ‖ 0x00 ‖ u32 itemCount ‖ item* )`, where the items are in ascending bytewise order of their canonical path and each item is

```
u8 kind (0 file, 1 empty directory) ‖ LP(path) ‖ u64 size ‖ u8[32] contentDigest
```

`size` is that of the plain content of a file (0 for a directory). `contentDigest` is SHA-256 of the plain content of a file, and 32 zero bytes for a directory. The items are the files and the directories that have nothing below them; a directory that has entries follows from their paths. Two roots with the same files have the same digest whatever way they are stored, so a directory and a pack with equal content have the same one.

The `packId` and `titleId` of a version that is not a signed pack are given by the person who makes the delta (they are those of the other root when that is a pack). The `generation` of the result MUST be greater than that of the base.

### 14.4 Header

The header is 128 bytes. All integers are little-endian.

| Offset | Type | Field |
|---|---|---|
| 0 | u8[8] | `magic` = `GUPDELTA` |
| 8 | u16 | `formatMajor` = 1 |
| 10 | u16 | `formatMinor` = 0 |
| 12 | u32 | `headerSize` = 128 |
| 16 | u32 | `endianCheck` = `0x01020304` |
| 20 | u32 | `headerCrc32`: CRC-32 of bytes `[0, 128)` with this field set to zero; detects damage only |
| 24 | u64 | `compat`: bit 0 SIGNED, bit 1 RESULT_INDEX |
| 32 | u64 | `incompat`: bit 0 PROTECTED_SECTIONS, bit 1 ENCRYPTED_BLOCKS, bit 2 VARIABLE_BLOCKS |
| 40 | u8[16] | `packId` of the pack (the base and the result have the same) |
| 56 | u8[16] | `titleId` |
| 72 | u64 | `baseGeneration` |
| 80 | u64 | `resultGeneration`, greater than `baseGeneration` |
| 88 | u64 | `sectionTableOffset` |
| 96 | u32 | `sectionCount`, 1 to 32 |
| 100 | u32 | `sectionEntrySize`, 48 to 256 |
| 104 | u64 | `dataOffset`, at least 128 |
| 112 | u64 | `dataSize` |
| 120 | u64 | reserved |

**Versioning.** The delta has its own `formatMajor` and `formatMinor`, defined here as 1.0, and the rules of section 2 apply: a reader refuses a higher major version and accepts any minor within the major; a minor version only adds things that an older reader can skip (a new non-critical section or manifest item, bytes at the end of a record: a reader uses the `recordSize` of the table and ignores what it does not know) or that a feature bit announces. A writer writes the lowest version and the fewest feature bits that describe the delta. A header or section field that a later version gives a meaning to has a copy in the `Root`, as section 2.6 says.

A reader MUST refuse a delta whose `formatMajor` is higher than it implements, whose `incompat` has a bit that it does not implement, whose header checksum does not match, or whose `dataOffset` and `dataSize` are not inside the file. The rules for `compat` bits that a reader does not know are those of section 2.2. SIGNED is set if and only if the sections `Root` and `SignatureTable` are present, RESULT_INDEX if and only if the section `ResultIndex` is present, ENCRYPTED_BLOCKS if the carried blocks are sealed, PROTECTED_SECTIONS if any section is protected, and VARIABLE_BLOCKS if and only if the manifest item `chunkingMode` is 1.

### 14.5 Sections, signed root and signature

The section table has the layout of section 3.3 (entries of at least 48 bytes) and the same rules for offsets, sizes, overlap and flags. The sections never use a codec (`codecIdx` = `0xFFFF`) and are not compressed in version 1.0. The type ids are not those of the pack sections, so that a sealed section of a pack cannot take the place of a section of a delta:

| `typeId` | Name | Form | Critical | Signed | May be protected |
|---|---|---|---|---|---|
| `0x101` | `Root` | blob | yes | covered by the signature | no |
| `0x102` | `SignatureTable` | table, 112-byte records (section 4.4) | yes | no | no |
| `0x103` | `Manifest` | TLV blob | yes | yes | no |
| `0x104` | `StringTable` | blob (section 4.6) | yes | yes | no |
| `0x105` | `CodecTable` | table, 24-byte records (section 4.7) | yes | yes | no |
| `0x106` | `CipherTable` | table, 24-byte records | yes | yes | no |
| `0x107` | `KeyTable` | table, 48-byte records (section 4.8) | yes | yes | no |
| `0x108` | `EntryTable` | table, 88-byte records (section 14.7) | yes | yes | yes |
| `0x109` | `BlockRefTable` | table, 48-byte records (section 14.8) | yes | yes | no |
| `0x10A` | `NewBlockTable` | table, 64-byte records (section 14.8) | yes | yes | no |
| `0x10B` | `NameTable` | blob (section 14.7) | yes | yes | yes |
| `0x10C` | `EntryExtensions` | TLV blob | yes | yes | yes |
| `0x10D` | `ResultIndex` | blob (section 14.11) | no | yes | no |

Every delta has the sections `0x103` to `0x10C` (a table may have no records). `Root` and `SignatureTable` are present in a signed delta, `ResultIndex` when the header says so. A section type that is not in this table is unknown: a reader skips it if it is not critical, and refuses the delta if it is. At most 1 GiB per section, `Root` and `SignatureTable` at most 1 MiB.

**Root.** The `Root` is the only thing that the signature covers directly; it binds every other section by digest.

| Offset | Type | Field |
|---|---|---|
| 0 | u8[16] | label = `GUPDELTA1/root` followed by two zero bytes |
| 16 | u32 | `rootVersion` = 1 |
| 20 | u32 | `rowCount` |
| 24 | u16 | `formatMajor` (copy of the header) |
| 26 | u16 | `formatMinor` (copy) |
| 28 | u32 | `headerSize` (copy) |
| 32 | u64 | `compat` (copy) |
| 40 | u64 | `incompat` (copy) |
| 48 | u8[16] | `packId` (copy) |
| 64 | u8[16] | `titleId` (copy) |
| 80 | u64 | `baseGeneration` (copy) |
| 88 | u64 | `resultGeneration` (copy) |
| 96 | u32 | `channel`: the release channel |
| 100 | u32 | `claimedProfile`: 0 to 4, descriptive only |
| 104 | 72 × `rowCount` | rows |

A row is 72 bytes with the layout of a row of the signed root of a pack (section 4.3), one for every section other than `Root` and `SignatureTable`, in ascending order of `typeId`; every field of a row except `digest` equals the section table entry, and `digest` is the SHA-256 of the stored bytes of the section. The **root digest of the delta** is the SHA-256 of the `Root`. The **signature input** is the 14 bytes `"GUPDELTA1-SIG\0"` followed by the root digest (46 bytes). A signature is Ed25519 as in section 4.4.

A reader of a signed delta verifies at least one signature of the signature table against a trust anchor of the policy for the channel of the root, and only then believes the root; it compares the copies in the root with the header, checks that every row agrees with the section table entry and that every section has a row, and verifies the digest of every section before it parses it. The rules of section 4.3 for the policy, the title, the pack and the generation apply: the policy accepts the delta only if it accepts the pack of the `packId` and `titleId` and a generation of `resultGeneration`.

### 14.6 Manifest

The manifest is a TLV blob (section 4.5). Items of version 1.0:

| Type | Name | Value | Critical |
|---|---|---|---|
| 3 | `creatorTool` | string | no |
| 4 | `chunkingMode` | u8: 0 fixed, 1 FastCDC. The chunking of the blocks of the result | yes |
| 5 | `nominalBlockSizeLog2` | u8, 14 to 20 | no |
| 6 | `cdcSizes` | u32 minimum, u32 average, u32 maximum block size; present with mode 1 | no |
| 10 | `hashAlgorithm` | string `sha256` | yes |
| 11 | `archiveType` | string; may repeat; `archiveTypeIdx` of an instruction is the 1-based ordinal | yes |
| 20 | `baseVersion` | u32 `kind`, u8[32] `digest` of the identity of the base (section 14.3); the other fields of the identity are `packId`, `titleId` and `baseGeneration` of the header | yes |
| 21 | `resultVersion` | the same for the result, with `resultGeneration` | yes |

Items 20 and 21 are required. Because they are in the manifest, the binding is signed whenever the delta is signed.

### 14.7 Instructions

The `NameTable` is a blob of names, each `u16 length ‖ bytes` (a canonical path, section 5.1, at most 1024 bytes). The `EntryTable` has records of 88 bytes, in strictly ascending bytewise order of the name (no path twice):

| Offset | Type | Field |
|---|---|---|
| 0 | u32 | `nameOffset` in the `NameTable` |
| 4 | u8 | `operation`: 1 ADD, 2 DELETE, 3 CHANGE, 4 ATTRIBUTES |
| 5 | u8 | `itemKind`: 0 file, 1 directory |
| 6 | u16 | `flags`: bit 0 explicitDirectory (the result has an empty directory here), bit 1 hasContentDigest |
| 8 | u32 | `resultEntryFlags`: the `flags` of the entry of the result in the `EntryTable` of the pack (section 4.11), 0 for a deletion |
| 12 | u32 | `firstBlockRef` |
| 16 | u32 | `blockRefCount` |
| 20 | u32 | `offsetInFirstBlock`: where the entry starts in its first block, not zero only in a solid block |
| 24 | u64 | `resultSize`: size of the content in the result, 0 for a deletion and a directory |
| 32 | u64 | `baseSize`: size of the content in the base, 0 for an addition |
| 40 | u32 | `extOffset`: offset in the `EntryExtensions` |
| 44 | u32 | `extSize` |
| 48 | u16 | `codecIdx`: the compression codec of the entry in the `CodecTable` of the delta, `0xFFFF` = none |
| 50 | u16 | `archiveTypeIdx`: 1-based ordinal of the manifest items `archiveType`, `0xFFFF` = none |
| 52 | u32 | reserved |
| 56 | u8[32] | `contentDigest`: SHA-256 of the plain content of the entry in the result, valid with `hasContentDigest` |

The operations:

* **ADD**: the path exists in the result and not in the base. For a file the blocks of its content are given. For a directory, `explicitDirectory` is set when the directory has nothing below it in the result.
* **DELETE**: the path exists in the base and not in the result. This is the **whiteout** of the path. The delta lists every deleted file and every deleted directory: a directory is deleted when no path of the result is the directory or below it, and the files below a deleted directory are deleted by instructions of their own. A patcher removes files before the directories that hold them.
* **CHANGE**: a file whose content differs; its blocks are given.
* **ATTRIBUTES**: a file whose content is the same and whose entry flags, archive type or extension items differ (for example the modification time). No blocks are given.

A directory has the operations ADD and DELETE only and no blocks. A path is a file in both roots, or a directory in both: a path that is a file in the base and a directory in the result (or the other way round) cannot be expressed in one delta and is refused by the generator.

`extOffset` and `extSize` address the extension items of the entry of the result (section 4.14) in the `EntryExtensions` section, a blob that is the concatenation of the TLV lists of the entries. `blockRefCount` blocks starting at `firstBlockRef` of the `BlockRefTable` are the blocks of the content of the entry in order; for an entry that is not stream compressed their plain sizes add up to `resultSize` (an entry in a solid block has one block, which holds at least `offsetInFirstBlock + resultSize` bytes; for a stream compressed entry the blocks hold the compressed stream).

### 14.8 Blocks

The `BlockRefTable` has records of 48 bytes, one for every block of the content of an added or changed file (the blocks of different entries are separate rows even where the block is the same):

| Offset | Type | Field |
|---|---|---|
| 0 | u8[32] | `blockId`: SHA-256 of the stored bytes of the block (section 3.7) |
| 32 | u32 | `plainSize` |
| 36 | u32 | `flags`: bit 0 NEW: the delta carries the block |
| 40 | u32 | `index`: with NEW the row of the `NewBlockTable`, whose `blockId` and `plainSize` MUST equal those of this row; without it the index of the block in the `BlockTable` of the base pack, or `0xFFFFFFFF` when the base is not a pack (a hint: the block is found by its `blockId`) |
| 44 | u32 | reserved |

The `NewBlockTable` has records of 64 bytes, one for every distinct block that the delta carries (a writer MUST NOT carry a block twice):

| Offset | Type | Field |
|---|---|---|
| 0 | u8[32] | `blockId` |
| 32 | u32 | `storedSize`, at most 8 MiB |
| 36 | u32 | `plainSize`, at most 4 MiB |
| 40 | u16 | `codecIdx`: row of the `CodecTable` of the delta, `0xFFFF` = stored raw |
| 42 | u16 | `cipherIdx`: 0 (the one cipher of the delta) or `0xFFFF` |
| 44 | u16 | `keyIdx`: 0 or `0xFFFF`, as `cipherIdx` |
| 46 | u16 | `dictIdx`: `0xFFFF` |
| 48 | u32 | `flags`: the block flags of the pack (section 4.10) |
| 52 | u32 | reserved |
| 56 | u64 | `dataOffset`: the position of the stored bytes in the data region |

The stored bytes of a carried block are exactly the bytes that the pack stores for it, so a block id identifies the same bytes in the pack and in the delta, and a block of an encrypted pack is carried sealed, with no key involved. A reader MUST verify the SHA-256 of the stored bytes against the `blockId` whenever it reads a carried block. The `CodecTable` of the delta holds the compression codecs that the carried blocks and the instructions use, in the form of the pack table (section 4.7); the `CipherTable` and the `KeyTable` hold at most one row each: the cipher and the key (never its material) with which the carried blocks, and the sections that are protected, are sealed. A block that is sealed has its associated data from section 5.5 with the codec name and the parameter digest of its row in the `CodecTable` of the delta.

**Reuse and the base.** A block of the result is a reference when the base has a block of the same `blockId`, and is carried otherwise. For a base that is not a pack the generator makes the blocks that the base content would have (14.12) to find what is the same.

### 14.9 Protection

A delta is protected like a pack (section 7):

* **Signature.** A signed delta is accepted only when the policy has a trust anchor that verifies it (section 14.5). A policy that requires profile P1 or higher refuses an unsigned delta. The delta is signed with the pack key, not with a key of the release layer: it is authentic with respect to the pack it applies to, and the result is verified again against its own signed index.
* **Sections.** With the incompat bit PROTECTED_SECTIONS the sections `EntryTable`, `NameTable` and `EntryExtensions` are sealed (section 5.10): `nonce ‖ ciphertext ‖ tag`, with the key `K_sec` and the nonce derived from `K_siv` of section 5.3, using the key row 0 and the title id of the header, and the section associated data of section 5.5 with `packId` of the header, `generation` = `resultGeneration`, the type id of the section in the delta (14.5), `sectionVersion` 1 and the `recordSize`. The names and the paths of the instructions are then visible only to the holder of the key.
* **Blocks.** The carried blocks are sealed when the pack is (ENCRYPTED_BLOCKS), with the key of the pack.
* **Profiles.** The profiles of section 7.2 apply: P2 and higher require every carried block to be sealed (a delta without blocks satisfies it), P3 requires the three sections to be protected. A policy decides whether a delta is good enough; nothing in the delta relaxes it.
* **Keys.** The key provider of the policy gives the content key of the key row; a delta whose sections are protected and for which the provider has no key, or has another key, is refused.

### 14.10 Limits

A reader applies at least: 4 194 304 instructions, 16 777 216 block references, 16 777 216 carried blocks, 32 sections, 64 parameters per codec parameter block, name length 1024 bytes, block sizes of section 7.7, section sizes of section 14.5. A name must be a canonical path. A reader refuses a block reference whose `index` for a carried block is not a row of the `NewBlockTable` with the same id and size, a carried block whose stored bytes are not inside the data region, and instructions that are not in order.

### 14.11 Result index

With the compat bit RESULT_INDEX the section `ResultIndex` holds the signed index of the result, when the result is a signed pack: the header of that pack and the stored bytes of all its sections except `LocalState`. A patcher can write the index file of the new version from it, and has the signed `BlockTable` of the result against which it verifies the blocks it assembles (section 10.2).

```
u32 headerSize ‖ the header bytes of the pack ‖ u32 sectionCount ‖
sectionCount × the section table entry of the pack (48 bytes), whose offset field is the offset of the stored bytes of the section inside this blob ‖
the stored bytes of every section, each starting at a multiple of 8
```

A reader that uses the result index MUST verify it as section 4.3 says for a pack: a signature of the `SignatureTable` of the pack verifies against a trust anchor, the SHA-256 of the signed root equals the `digest` of the result version (which then has the kind 1), the `packId`, `titleId` and `generation` of the root and of the header equal those of the result, and the stored bytes of every section match their row of the signed root. The size of the section is at most 1 GiB.

### 14.12 Generating a delta

The generator takes two roots, each a directory, a set of files or a pack, and finds:

1. **The entries of each root**: the files and the directories with their canonical paths. Directories that hold entries are derived from the paths; a directory that holds nothing is a directory of its own.
2. **The identity of both** (section 14.3). The `packId` and the `titleId` of both MUST be equal, and the `resultGeneration` greater than the `baseGeneration`. A root that is not a pack takes its identity from the settings or from the other root.
3. **The kind of change of every path**: a path in one root only is an ADD or a DELETE. For a file in both roots: when both roots are packs, the files are the same when their blocks have the same ids, sizes and the same start in the first block, and their attributes are the same when the entry flags, the archive type and the extension items are equal. Otherwise the files are the same when their sizes and the SHA-256 of their content are equal, and the attributes differ when the modification times are asked to be compared and differ. Unchanged files get no instruction.
4. **The blocks of every added or changed file.** When the result is a pack, they are its blocks. When it is not, the content is cut and stored as a builder would store it, with the chunking, the block size, the codec and the key of the base pack when there is one (so that content that did not change gives the blocks that the base pack has), or those of the settings. A block of the result whose id is the id of a block of the base is a reference; the others are carried. Solid blocks are not made for a root that is not a pack.
5. **The result index**, when the result is a pack that is signed and verified and the settings do not say otherwise.

With **fixed blocks** a file that grows or shrinks in the middle changes the content of every block after the change, so all those blocks are carried: that is expected, and the statistics report it. With **content defined chunking** (section 5.2) only the blocks near the change differ, so a base pack built with VARIABLE_BLOCKS gives far fewer carried blocks for the same change.

The output does not depend on the order in which the roots were listed or on the number of workers that made the blocks.

### 14.13 Statistics

A generator reports: the number of files added, deleted, changed with new content, changed in attributes only and unchanged; the number of directories added and deleted; the number of distinct blocks carried and their stored and plain bytes; the number of block references of added and changed files that refer to the base and their plain and stored bytes; the content of the files of the result and of the files that change; how many files were compared through the block tables of two packs and how many by content; the bytes of file content that were read; and the size of the delta pack. The **reuse ratio** is the share of the plain bytes of the blocks of added and changed files that is reused from the base, the **saving** is `1 − delta size / content of the result`.

### 14.14 Applying a delta (informative)

Applying a delta is the block level update of sections 10.2 to 10.5 with this file as the source of the blocks and of the new signed index. The rules that this format fixes for it:

1. Before anything is written, compute the identity of the installed base (section 14.3) and refuse the delta unless `packId`, `titleId`, `baseGeneration`, `kind` and `digest` are all equal to the binding of the delta. A different pack, another generation and other content are three different refusals. A signed pack has two identities, the digest of its signed root and the content catalog digest of what it holds; a delta whose base is named by the content catalog applies to a signed pack whose content is that one.
2. Verify the signature and the sections of the delta (14.5); with a result index, verify that too (14.11), which gives the signed `BlockTable`, `EntryTable` and the other sections of the new version. A delta whose result is a signed pack and that carries no result index cannot be applied to a pack.
3. Carry out the instructions: the blocks of the new version are the blocks of the installed pack (found by `blockId`) and the carried blocks; no block is written before its stored bytes were verified against its `blockId`. A block id is the SHA-256 of the stored bytes, so every holder of an id has the same bytes and a reader may take the block from any of them.
4. Verify the result against the signed index of the new version (or, for a result that is not a signed pack, recompute the content catalog digest and compare it to the digest of the result version) before the new version replaces the old one, and switch with the journal of section 10.2.
5. **Writing the pack of a signed index.** The sections of the carried index are written as they are stored, so the signed root, the block table and the entry table are the ones that were signed; the unsigned parts are made again: the location map of `LocalState` (the blocks are placed in the order of the block table, each at a multiple of the block alignment, except the blocks after the first of a passthrough entry, which follow the one before without padding, which the entry table says), the offsets of the section table and of `LocalState`, and the header fields that carry them. A pack of the split layout gets the volumes of its `VolumeTable`, in which the blocks are placed in order and a block that does not fit below the size limit of the volume goes to the next volume. A pack whose entry table is protected cannot be written when it has passthrough blocks, because the places of the continuation blocks are in the entry table. No key is needed otherwise, sealed blocks are moved as stored bytes.
6. **A chain of layers.** The deltas of a chain apply in order to one pack: the first to the logical identity of the pack, each of the others to the result version that the one below it declares. In the merged tree an ADD or a CHANGE gives the path the content of the instruction, a DELETE removes the path (the whiteout), an ATTRIBUTES instruction changes the modification time. An instruction on a path that is not in the tree below it, except an ADD, or an ADD of a path that is in it, or a path that is a file in one layer and a directory in another, makes the chain invalid. The blocks that an instruction refers to are looked for by `blockId` in the base pack and in the blocks that the deltas of the chain carry.
7. **The identity of a compacted pack.** A compaction that reassembles the pack of the top layer from its result index has the signed root, and so the identity, of the top version. A compaction that builds the merged content again is a new pack: it has the `packId`, the `titleId` and the `generation` of the top version, the content catalog digest of the top version and a signed root of its own, so a delta that names the top version by its content applies to it and one that names it by the signed root of the publisher does not.

The classes that implement this are `CGupPackDeltaApplier`, `CGupPackPackAssembler`, `CGupPackUpdateJournal`, `CGupPackLayerChain` and `CGupPackCompactor` of `gucefGUPPACK`, described in `GuppackPatchingGuide.md`.

### 14.15 Test vectors

`vectors/vec_delta.guppackdelta` is the delta between the packs `vectors/vec_delta_base.guppack` (generation 1) and `vectors/vec_delta_result.guppack` (generation 2). Both packs are signed (profile 1, channel 1), have 16 KiB blocks and hold their entries uncompressed; the delta is signed with the same key, has no protected sections, carries the result index, and has five instructions: `docs/readme.txt` CHANGE, `new` ADD (a directory), `new/added.txt` ADD, `old` DELETE (a directory) and `old/gone.txt` DELETE. `data/blob.bin` is the same in both and has no instruction. The signing seed and public key, the pack id, the title id, the SHA-256 and the size of the delta and the SHA-256 of the content of every entry of both packs are in `vectors/vec_delta_info.txt`. A reader of the format checks the instructions and the binding (the root digests of the two packs, section 4.3) against the delta, and a writer checks that it makes the same bytes from the same two packs, the same key and the same creator tool (`guppack reference`).

The chunking vector of section 5.2.1 and these files are pinned by the tests of the reference implementation.
