# assetpluginMAX

Asset converter importer for 3ds Max scene files.

## Main classes

`CMaxImporter`, `CMaxFile`, `CMaxChunkTree`, `CMaxSceneReader`, `CMaxMeshReader`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, gucefANIMATION, gucefAUDIO, AssetConverterLib.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) assetpluginMAX_TestApp.
