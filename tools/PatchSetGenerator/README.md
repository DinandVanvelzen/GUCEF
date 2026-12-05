# PatchSetGenerator

The publisher of releases for gucefPATCHER: a command line over `PATCHER::CReleasePublisher`. It turns a directory tree
into a signed release in a repository of static files, promotes a release from one channel to another (also to another
repository), rotates and revokes signing keys, checks repositories, removes old releases and lists what a repository
holds. Every file access of the publisher goes through gucefVFS: the tool mounts the directories that a
command names for the duration of the run.

Linux, Windows and macOS. Exit codes: `0` done, `1` the command failed, `2` the command line is not a valid one.

## Commands

```
PatchSetGenerator keygen --private-key <file> [--public-key <file>]
PatchSetGenerator public-key --private-key <file> [--public-key <file>]
PatchSetGenerator publish --source <dir> --repository <dir> --product <id> --channel <id> --private-key <file> [options]
PatchSetGenerator promote --repository <dir> --product <id> --from <channel> --to <channel> --private-key <file> [options]
PatchSetGenerator rotate-key --repository <dir> --private-key <file> (--new-public-key <file> | --new-public-key-hex <hex>) [options]
PatchSetGenerator revoke-key --repository <dir> --private-key <file> (--revoke-key-id <id> | --revoke-public-key <file>) [options]
PatchSetGenerator verify-repo --repository <dir> (--public-key <file> | --public-key-hex <hex>)... [--deep]
PatchSetGenerator prune --repository <dir> --keep <n> [--dry-run] [--min-age <seconds>]
PatchSetGenerator show --repository <dir>
PatchSetGenerator catalogue-sign --document <catalogue.json> --private-key <file>
PatchSetGenerator catalogue-verify --document <catalogue.json> (--public-key <file> | --public-key-hex <hex>)... [--repository <dir>] [--at-utc <ms>]
PatchSetGenerator content-sign --document <launcher-content.json> --private-key <file>
PatchSetGenerator content-verify --document <launcher-content.json> (--public-key <file> | --public-key-hex <hex>)... [--repository <dir>] [--at-utc <ms>]
```

Options of every command: `--bootstrap <ini>` (the plugin configuration, see below), `--log <file>` (a log file of the
run), `--log-level <n>` (the minimal log level, as in the other GUCEF tools), `--help`.

### keygen

Makes an Ed25519 key pair. The private key file is made with owner-only access (POSIX mode 0600; on Windows a protected
ACL for the current user alone) and is never written over an existing file or link: keygen fails when the file is
there. The public key file (by default `<private key file>.pub`) holds the public key as 64 hex digits; it is what a
launcher or installer ships as its trusted key. The key id (the first 8 bytes of the SHA-256 of the public key) is
printed with the public key.

### public-key

Prints the public key (64 hex digits, with the key id) of a private key file of keygen, and writes it to `--public-key
<file>` when that is given. For the medium that has to trust a key whose `.pub` file is not at hand: the private key
stays where it is, nothing of it is printed.

### publish

| option | meaning |
|---|---|
| `--source <dir>` | the directory tree to publish |
| `--repository <dir>` | the repository; made when it is not there |
| `--product <id>`, `--channel <id>` | identifiers: `[A-Za-z0-9._-]`, at most 128 characters |
| `--private-key <file>` | the private key file of keygen |
| `--sequence <n>` | the sequence of the release; it must be higher than the sequence of the channel's pointer. Without it: one above it |
| `--version <text>` | the display version; without it the sequence |
| `--created-utc <ms>`, `--expires-utc <ms>` | milliseconds since 1970-01-01 UTC; created defaults to now, expiry to never |
| `--platform <os>[/<arch>]` | a platform of "requires", repeatable; none: every platform |
| `--min-engine-version <text>` | the minimum launcher or service version of "requires" |
| `--include <glob>`, `--exclude <glob>` | repeatable selection rules over the paths relative to the source (`**`, `*`, `?`, `[a-z]`, `{a,b}`; case is ignored unless `--case-sensitive`) |
| `--settings <file.json>` | all settings of `CReleasePublisherSettings` as JSON, among them the components; the options above go over it |
| `--zlib-below <bytes>` | files smaller than this are stored zlib encoded, unless their extension is on the deny list; 0: none (default 8 MiB) |
| `--tree-from <bytes>` | files of at least this size get a leaf hash file (default 8 MiB) |
| `--threads <n>` | threads of the hashing pool `patcher.cpu`; default: as many as there are logical processors |
| `--chunk <bytes>` | the bytes read at once, a multiple of 64 KiB (default 1 MiB): memory per task stays at about this, whatever the size of a file |
| `--files-in-flight <n>` | files worked on at once (default twice the threads) |
| `--symlinks copy\|skip\|error` | what to do with symbolic links in the source (default `copy`), see below; `--symlinks=skip` is the same |
| `--max-link-depth <n>` | directory links followed one inside the other (default 16) |

The publish never changes the pointer when it fails or is stopped: blobs are written to a temporary name and renamed
into place, then the leaf hash files, then the manifest and its signature, and the pointer and its signature last.
A blob that the repository has already (from an earlier release, or another product) is not written again; an identity
blob is checked by its size, a zlib blob is trusted by its name. A file that zlib does not make smaller is stored as
identity. The reserved directory `.patch` at the top of the source is never published. A file that changes or goes
while it is published fails the publish.

#### Packs and their deltas

`publish --pack-delta guppack --pack-delta-scratch <dir>` delivers the files with a pack extension (`--pack-extensions`, default `guppack`) as packs that clients can reach by deltas. For each such file the tool reads the pack of the previous release of the channel from its blob, makes the delta from it to the new pack with the guppack strategy of gucefPATCHER (over the pack library gucefGUPPACK), and publishes the pack that applying that delta makes (so a client that applies the chain and a client that fetches the base end with the same bytes), the delta as a blob, and in the manifest the pack with the links of the chain: the links of the previous release that lead to the previous version, at most `--pack-delta-window` (default 4), and the new one. A delta larger than `--pack-delta-max-percent` percent of the pack (default 50) is not published, and neither are the older links: the release starts a new chain, and a client that falls off the chain fetches the base, which every release carries. The first release of a pack, a pack that is not of the kind, a pack in volumes and a failed delta publish the file as a file, with a warning. `--pack-key <file>` is the private pack key (a key file as of `keygen`, not the release key) that signs the deltas, `--pack-public-key-hex` adds trusted pack keys, `--pack-channel` and `--pack-profile` are the channel and the profile that packs are read under. The scratch directory is a directory outside the source and the repository; what the publish makes there is removed when it ends. `verify-repo` checks the delta blobs like any blob, `prune` keeps those of the releases it keeps. The settings file takes the same as the child `packDelta` of the settings of a publish.

#### Symbolic links in the source

The tool reads the source through the VFS and decides what a link is itself, so the result does not depend on whether the
mount of the directory follows links.

| policy | link to a file | link to a directory | link that leads nowhere |
|---|---|---|---|
| `copy` (default) | published as a file with the content of its target | published as a copy of the tree below it, with the paths it has through the link | warning, left out |
| `skip` | left out | left out | warning, left out |
| `error` | the publish fails | the publish fails | the publish fails |

Under `error` every link is an error that names its path; nothing is written. Under `copy` a link to a directory is
followed only where that cannot go around in a circle: a link whose target is the directory that holds it, or one of
its parents (found by resolving the links of both paths), is a cycle and is left out with a warning. Links inside followed
links are followed to `--max-link-depth`; a deeper one is left out with a warning. A link to a tree outside the source
is followed like any other: the files of that tree are published. A blob is named by its content, so a link and its
target, or two links to one tree, cost one blob. What the file system lists as neither a file nor a directory (a device,
a pipe, a socket) is left out with a warning under every policy.

The publish prints every entry that is left out (`skipped <path>: <kind>, <detail>`) and the counts of links that were
published as copies; `PATCHER::CReleasePublishResult::skipped` holds the same list.

The settings file (`--settings`) is the JSON form of `CReleasePublisherSettings`. Numbers are decimal text, as in the
release documents. Example:

```json
{
    "product": "game.one",
    "channel": "live",
    "version": "1.4.0",
    "platforms": [ { "os": "linux", "arch": "x86_64" } ],
    "include": [ "**" ],
    "exclude": [ "**/*.pdb", "logs/**" ],
    "components": [
        { "name": "binaries", "ownership": "launcher", "optional": "false", "include": [ "bin/**" ] },
        { "name": "hd-textures", "ownership": "launcher", "optional": "true", "include": [ "textures/hd/**" ] },
        { "name": "base", "ownership": "launcher", "optional": "false" }
    ],
    "zlibBelowBytes": "8388608",
    "treeSidecarFromBytes": "8388608"
}
```

Components are tried in order; a file goes to the first component one of whose rules it matches, a component without
rules takes every file, and a file that no component takes fails the publish. Without components there is one,
`base`, owned by the launcher, with every file. Ownership `store` marks the files a store such as Steam installs.

### promote

Makes the release that a channel names the release of another channel of the same product: the usual path from a test
channel to the one users follow.

| option | meaning |
|---|---|
| `--repository <dir>` | the repository that holds the release (and, without `--target-repository`, gets the promotion) |
| `--product <id>`, `--from <channel>`, `--to <channel>` | what is promoted where |
| `--private-key <file>` | signs the new manifest and pointer; its public key is trusted for the source, so a release that this key published verifies without `--public-key` |
| `--public-key <file>`, `--public-key-hex <hex>` | more keys the source documents may be signed with, for a release that an older key signed |
| `--target-repository <dir>` | promote into another repository (a staging host to a production host); the channel names may then be equal |
| `--sequence <n>` | the sequence of the release on the target channel; default: the one it has |
| `--no-deep` | check the blobs by their stored size only; by default every blob of the release is read, decoded and compared with the manifest |
| `--dry-run` | do every check, print what would happen, write nothing |
| `--created-utc <ms>` | the time of the new pointer (default now) |

The source pointer and manifest must verify (with the key statements of the repository applied, see below), agree with
each other and not have expired. Blobs are named by their content and shared by every release, so within a repository no
blob is written. A manifest names its channel, and a client accepts a pointer only for a manifest of the same channel,
so the tool writes the manifest of the release for the target channel: the source manifest with the channel (and the
sequence, when given) changed, signed with the key of the promotion. Every file entry is the one of the source. Promoting
the same release again gives the same bytes, so the second run changes nothing.

Rules of the sequence: the sequence of the release on the target channel has to be above the sequence of the pointer of
the target channel. A release that has a lower sequence than the target channel is renumbered with `--sequence`; the same
sequence for another release is refused (a sequence is never reused on a channel), and so is another manifest of the
target channel at that sequence that no pointer names.

Between repositories the tool first copies the blobs and leaf hash files that the target lacks, a few at a time. Each copy is
written under a temporary name, read back, and compared with the SHA-256 and the hash tree root of the manifest before it
is renamed into place; a copy that does not verify is removed and stops the promotion. With the default deep check a blob
that the target has already is read too and written again when it is damaged.

The order of the writes is blobs, manifest, pointer. Everything before the pointer is checked, so a promotion that fails
or is stopped leaves the pointer of the target channel as it was.

### rotate-key and revoke-key

Key statements let a client that trusts an old key trust a new one without a new installer (design section 5.4 of
`gucefPATCHER_Design.md`). A statement is a small document signed by a key the client trusts, stored in the repository
under `keys/`.

`rotate-key` makes the statement by which the key of `--private-key` introduces a new public key.

| option | meaning |
|---|---|
| `--new-public-key <file>`, `--new-public-key-hex <hex>` | the key that is introduced |
| `--valid-from <ms>`, `--valid-to <ms>` | the period of the new key; 0 (default): from the beginning, without end |
| `--expires-utc <ms>` | the statement is no longer accepted from this time; 0 (default): never |
| `--retire-old <ms>` | the signing key is trusted until this time and no longer; default: it stays trusted |
| `--sequence <n>` | default: one above the statement that introduced the signing key, 1 for a key from the installer |
| `--reason <text>`, `--created-utc <ms>` | a note, and the time of the statement (default now) |

`revoke-key` makes the statement by which the key of `--private-key` revokes another key (`--revoke-key-id <id>` or
`--revoke-public-key <file>`), from `--from <ms>` on or, by default, for all time. The signer is never the key it revokes.

A statement is written once: `keys/<keyId>.rotate.json` (by the key it names as its signer) or
`keys/<keyId>.revoke.json` (about the key it revokes), each with its `.sig`. A client finds what is said about a key it
knows by that name, without listing a directory, so a static web server suffices. A statement that already exists is
never replaced; the same statement written again is no change.

After a rotation, sign the next releases with the new key (`publish --private-key <new key>`). A client that holds only
the old key reads `keys/<old key id>.rotate.json`, verifies it with the old key, and from then on trusts the new key for
the period of the statement; the same holds along a chain of rotations. A revoked key is refused for every document and
statement from its time on, including the releases it signed: publish those again with a trusted key. Retiring a key
(`--retire-old`) has the same effect on its releases from the time it names, and a client that was offline until after
that time can no longer use the statement of the retired key: choose the time with the slowest client in mind.

### verify-repo

Checks every channel pointer and every manifest of every product as a client trusts them: a signature of one of the
given public keys over the bytes, after the key statements of the repository are applied to the given keys (a document
signed by a key that a chain of statements from a given key introduced verifies, one signed by a revoked key does not;
a statement that is refused, or that no given key leads to, is an issue), a valid document, a pointer and manifest that agree (name, sequence, SHA-256 of the
manifest bytes), and every blob a manifest uses present with its stored size. `--deep` also reads every blob (decoding
zlib) and compares the SHA-256 and the root of the hash tree with the manifest, and the leaf hash files with the root.
A document whose signature does not verify is not read further. Exit code 1 when anything is wrong; every issue is
printed.

### prune

Keeps per product and channel the newest `--keep` releases and every release a pointer names; removes the other
manifests with their signatures, then every blob and leaf hash file that no kept manifest of any product uses, and
temporary files of interrupted writes. Files younger than `--min-age` seconds (default 3600) stay, so a publish that
runs at the same time keeps the blobs it wrote before its manifest. A kept manifest that cannot be read stops the
removal of blobs. `--dry-run` lists what would go and removes nothing. Signatures are not checked: run verify-repo for
that.

### show

Lists the products, their channels with the sequence and manifest of the pointer, and the releases of each product,
as the files say them; it checks no signature.

### catalogue-sign, catalogue-verify, content-sign and content-verify

The documents of the product layer (gucefPRODMAN) are signed with the same offline key as the releases.

* The catalogue (`catalogue.json`, `CProductCatalogue`) lists the products, their channels, components, stores and launch plans. It is signed
  as the document kind `catalogue`: the signature file `<document>.sig` goes beside it, at the root of a release repository.
* The content pack (`launcher-content.json`, `CContentPack`) holds the art and the news of a launcher. It is signed as the document kind
  `content`. A signature over one kind never verifies as another: a signed catalogue is no content pack and the other way round.

`catalogue-sign` and `content-sign` read the document, refuse to sign one that cannot be read as a catalogue or content pack, or that breaks a
rule of it (duplicate product ids, an unknown or cyclic parent, an action of a news item that is not one of the fixed set, a path that leaves
the art mount, and so on: the reasons are printed), write `<document>.sig` atomically and read the result back the way a client reads it.
A document that has expired is signed all the same. The sequence of a catalogue and of a pack has to rise with each publication (clients
refuse a lower one), the publisher keeps it up in the document.

`catalogue-verify` and `content-verify` check a signed document against trusted keys, as a client does: the signature and its kind, the
validity of the key at `--at-utc` (default now), the expiry, the format, and every rule of the document. Trusted keys come from
`--public-key <file>` and `--public-key-hex <hex>`, repeatable. The key statements of a repository (rotations and revocations under
`keys/`, see rotate-key and revoke-key) extend the keys exactly as verify-repo does: the repository is `--repository <dir>`, default the
directory of the document, so a catalogue at the root of its repository finds its statements by itself; a statement that is refused is
printed. The result is `ok` with a summary, or `FAILED` with the status (`not found`, `not signed`, `not verified`, `corrupt`, `invalid`)
and the reason; the exit code is 0 or 1.

```
PatchSetGenerator keygen --private-key offline.key --public-key offline.pub
PatchSetGenerator catalogue-sign --document repo/catalogue.json --private-key offline.key
PatchSetGenerator catalogue-verify --document repo/catalogue.json --public-key offline.pub
PatchSetGenerator content-sign --document art/launcher-content.json --private-key offline.key
PatchSetGenerator content-verify --document art/launcher-content.json --public-key offline.pub
```

## Keys

The private key is the 32 byte Ed25519 seed (RFC 8032). Its file:

```
gucef-patcher-private-key-v1
seed <64 lower case hex digits>
public <64 lower case hex digits>
```

It is read only when it has owner-only access (`CORE::ReadOwnerOnlyFile`: no access for the group or others, owned by
the user, no link); a copied file with other permissions is refused until its access is restricted again. Keep it off
the machines that serve the repository. A public key file holds one key per line, 64 hex digits, optionally after
`public `; empty lines and lines that start with `#` are ignored.

## Repository layout

```
<repo>/keys/<keyId>.rotate.json(.sig)                 statement of a key that introduces another key
<repo>/keys/<keyId>.revoke.json(.sig)                 statement that revokes a key, signed by another key
<repo>/<product>/channels/<channel>.json(.sig)        pointer: sequence, manifest name, SHA-256 of the manifest bytes
<repo>/<product>/manifests/<seq>-<sha256>.json(.sig)  immutable release manifest
<repo>/blobs/<aa>/<sha256>                            identity blob: the file itself
<repo>/blobs/<aa>/<sha256>.z                          zlib blob
<repo>/blobs/<aa>/<sha256>.tree                       leaf hashes of the DRN hash tree (64 KiB leaves), 32 bytes per leaf
```

`blobs` and `keys` are the directories of the repository itself: no product has either name.

A blob is named by the SHA-256 of the content it decodes to; `<aa>` is the first two hex digits. A signature file is
the text `gucef-patcher-sig-v1`, `key <key id>`, `sig <signature>` (see `PATCHER::CSignedDocument`). Everything except
the pointers is immutable and named by its content, so it can be served by any static web host, file share or CDN.
Temporary files of the publisher end in `.partial-<random hex>`.

## Plugins

The tool needs JSON (`dstorepluginJSONPARSER`), Ed25519 (`codecspluginMONOCYPHER`) and, for zlib blobs,
`codecspluginZLIB`. It loads them through `PatchSetGenerator_bootstrap.ini` (`PatchSetGenerator_bootstrap_d.ini` in a
debug build), looked for in the working directory and beside the tool (the build copies it there from `config/`), or
the file of `--bootstrap`. A plugin that the configuration did not load is loaded from the directory of the tool.
