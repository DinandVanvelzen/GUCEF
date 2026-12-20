# assetpluginBLEND

Asset converter importer for Blender files, including modifiers, node graphs, armatures and animation.

## Main classes

`CBlendImporter`, `CBlendFile`, `CBlendSceneBuilder`, `CBlendModifierStack`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, gucefVECTORGFX, AssetConverterLib.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) assetpluginBLEND_TestApp.
