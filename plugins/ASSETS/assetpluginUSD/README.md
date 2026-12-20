# assetpluginUSD

Asset converter importer for USD: text and binary (crate) layers and usdz packages, with composition of the stage.

## Main classes

`CUsdImporter`, `CUsdCrateReader`, `CUsdTextReader`, `CUsdStage`, `CUsdSceneBuilder`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefMATH, AssetConverterLib.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) assetpluginUSD_TestApp.
