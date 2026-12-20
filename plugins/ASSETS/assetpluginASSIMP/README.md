# assetpluginASSIMP

Asset converter importer for the model formats that assimp reads and no other importer of the converter claims.

## Main classes

`CAssimpImporter`, `CAssimpSceneReader`, `CAssimpFormats`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, gucefANIMATION, gucefAUDIO, AssetConverterLib, assimp.Includes, assimp.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) assetpluginASSIMP_TestApp.
