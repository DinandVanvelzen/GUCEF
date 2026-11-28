# PatchSetGenerator

The publisher of releases for gucefPATCHER: a command line over `PATCHER::CReleasePublisher`. It turns a directory tree
into a signed release in a repository of static files, checks repositories, removes old releases and lists what a
repository holds. Every file access of the publisher goes through gucefVFS: the tool mounts the directories that a
command names for the duration of the run.

Linux, Windows and macOS. Exit codes: `0` done, `1` the command failed, `2` the command line is not a valid one.

## Commands

```
PatchSetGenerator keygen --private-key <file> [--public-key <file>]
PatchSetGenerator publish --source <dir> --repository <dir> --product <id> --channel <id> --private-key <file> [options]
PatchSetGenerator verify-repo --repository <dir> (--public-key <file> | --public-key-hex <hex>)... [--deep]
PatchSetGenerator prune --repository <dir> --keep <n> [--dry-run] [--min-age <seconds>]
PatchSetGenerator show --repository <dir>
```

Options of every command: `--bootstrap <ini>` (the plugin configuration, see below), `--log <file>` (a log file of the
run), `--log-level <n>` (the minimal log level, as in the other GUCEF tools), `--help`.

### keygen

Makes an Ed25519 key pair. The private key file is made with owner-only access (POSIX mode 0600; on Windows a protected
ACL for the current user alone) and is never written over an existing file or link: keygen fails when the file is
there. The public key file (by default `<private key file>.pub`) holds the public key as 64 hex digits; it is what a
launcher or installer ships as its trusted key. The key id (the first 8 bytes of the SHA-256 of the public key) is
printed with the public key.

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

The publish never changes the pointer when it fails or is stopped: blobs are written to a temporary name and renamed
into place, then the leaf hash files, then the manifest and its signature, and the pointer and its signature last.
A blob that the repository has already (from an earlier release, or another product) is not written again; an identity
blob is checked by its size, a zlib blob is trusted by its name. A file that zlib does not make smaller is stored as
identity. The reserved directory `.patch` at the top of the source is never published. A file that changes or goes
while it is published fails the publish.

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

### verify-repo

Checks every channel pointer and every manifest of every product as a client trusts them: a signature of one of the
given public keys over the bytes, a valid document, a pointer and manifest that agree (name, sequence, SHA-256 of the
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
<repo>/<product>/channels/<channel>.json(.sig)        pointer: sequence, manifest name, SHA-256 of the manifest bytes
<repo>/<product>/manifests/<seq>-<sha256>.json(.sig)  immutable release manifest
<repo>/blobs/<aa>/<sha256>                            identity blob: the file itself
<repo>/blobs/<aa>/<sha256>.z                          zlib blob
<repo>/blobs/<aa>/<sha256>.tree                       leaf hashes of the DRN hash tree (64 KiB leaves), 32 bytes per leaf
```

A blob is named by the SHA-256 of the content it decodes to; `<aa>` is the first two hex digits. A signature file is
the text `gucef-patcher-sig-v1`, `key <key id>`, `sig <signature>` (see `PATCHER::CSignedDocument`). Everything except
the pointers is immutable and named by its content, so it can be served by any static web host, file share or CDN.
Temporary files of the publisher end in `.partial-<random hex>`.

## Plugins

The tool needs JSON (`dstorepluginJSONPARSER`), Ed25519 (`codecspluginMONOCYPHER`) and, for zlib blobs,
`codecspluginZLIB`. It loads them through `PatchSetGenerator_bootstrap.ini` (`PatchSetGenerator_bootstrap_d.ini` in a
debug build), looked for in the working directory and beside the tool (the build copies it there from `config/`), or
the file of `--bootstrap`. A plugin that the configuration did not load is loaded from the directory of the tool.
