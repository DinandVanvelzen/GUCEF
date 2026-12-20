# assetpluginFBX

Asset converter importer for FBX (binary and ASCII) and Wavefront OBJ files, parsed with ufbx.

## Main classes

`CFbxImporter`, `CFbxDocument`, `CFbxSceneReader`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, AssetConverterLib, ufbx.
- Loaded at run time through the plugin system by the application that wants it.
