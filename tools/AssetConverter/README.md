# AssetConverter

Command line executable of the asset converter: converts asset packs into the engine neutral intermediate (glTF plus sidecar) and cooks it into runtime files. The logic is in AssetConverterLib.

`AssetConverter --help` lists the options. The cooked files of several cook targets go to folders of their own below the output folder;
`--target-out <target>=<folder>` gives the files of one target another folder and can be repeated.

`--simplify <n|ratio|n%>` reduces the meshes of every asset to that many triangles or to that part of them, `--simplify-error <part>` as far as the
surface moves less than that part of the size of a mesh, and `--simplify-set <name>=<value>` gives another setting of the reduction (`foliage=off`,
`lockBorders=true`; repeatable). The source files stay as they are.

`--intermediate <folder>` is where the intermediate is written. With `--manifest` it replaces the `intermediate` folder of the manifest.

## Pack projects

The `--pack-...` options build packs from a pack project; `AssetConverter --help` lists them and the exit codes, and the README of
AssetConverterLib has the operations and the script file.

```
AssetConverter --pack-project sample.packproject.json --pack-build --locked --json --mount art=/data/art --key-folder /secure/keys
AssetConverter --pack-project sample.packproject.json --pack-build --store storage:47400 --store-settings store.json
AssetConverter --pack-project sample.packproject.json --pack-publish --publish-to /data/assetstore --dry-run
```

- `--mount` needs no asset store at all. `--store <folder>` opens a local store, whose catalogue no other program may have open.
- `--store <host>:<port>` uses a remote service as a paired device. AssetToolsMcp makes the pairing (`--remote`, `--data-dir DIR`,
  `--pair-code`, `--pair-only`). The settings then have `"RemoteAssetStore": { "credentialsDirectory": "DIR/credentials", "credentialsSlot":
  "assettools-mcp" }`.
- `--pack-publish` puts the packs that `--pack-build` made in an asset store, below `projects/<name>`. The store is a local one (`--store <folder>`),
  or the folder of a storage location (`--publish-to <folder>`). With `--store <host>:<port>` the service of that store writes it. When other files are published it
  writes nothing and ends with 3; `--replace` replaces them and keeps them as the previous generation.
  `--restore` puts that generation back; the present one takes its place. It goes with `--dry-run`, not with `--replace` or a choice of packs.
- An intermediate that the store does not have is made by the store, or in the cache of the build when the store refuses.

## Dependencies and users

- Built as: executable for mswin, linux.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefAUDIO, gucefVIDEO, gucefMATH, gucefGEOMETRY, gucefGUPPACK, gucefCOMCORE, gucefCOM, gucefWEB, gucefAUTH, gucefASSETSTORE, AssetConverterLib, AssetStoreConverterHook.
- Used by: a program run on its own.
