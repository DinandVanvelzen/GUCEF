# assetpluginABC

Asset converter importer for Alembic files (Ogawa core) read through the VFS.

## Main classes

`CAbcImporter`, `CAbcArchive`, `CAbcSceneBuilder` and the reader classes per object type.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, gucefANIMATION, gucefAUDIO, AssetConverterLib.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) assetpluginABC_TestApp.
