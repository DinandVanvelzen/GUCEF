# AssetConverter

Command line executable of the asset converter: converts asset packs into the engine neutral intermediate (glTF plus sidecar) and cooks it into runtime files. The logic is in AssetConverterLib.

`AssetConverter --help` lists the options. The cooked files of several cook targets go to folders of their own below the output folder;
`--target-out <target>=<folder>` gives the files of one target another folder and can be repeated.

## Dependencies and users

- Built as: executable for mswin, linux.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefAUDIO, gucefMATH, gucefGEOMETRY, AssetConverterLib.
- Used by: a program run on its own.
