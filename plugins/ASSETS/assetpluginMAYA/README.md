# assetpluginMAYA

Asset converter importer for Maya ASCII (.ma) and binary (.mb) scene files.

## Main classes

`CMayaImporter`, `CMayaAsciiReader`, `CMayaBinaryReader`, `CMayaSceneBuilder`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, gucefANIMATION, gucefAUDIO, AssetConverterLib.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) assetpluginMAYA_TestApp.
