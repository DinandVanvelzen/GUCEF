# AssetStoreConverterHook

Connects the asset converter pipeline to gucefASSETSTORE as its conversion step, and runs captures of assets (contact sheets) in a separate process.

## Main classes

`CPipelineConverterHook`, the `CPipeline...Operations` classes, `CWorkbenchProcessRenderHook`, `CCaptureProcess`.

A conversion cooks for one or more cook targets, each into the cooked area of its target. The references and the sizes of the cooked
files of a pack (`references.json`, `sizes.json`) are of one target and lie in the area of that target.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, gucefCOMCORE, gucefCOM, gucefWEB, gucefAUTH, gucefASSETSTORE, AssetConverterLib.
- Used by: AssetStoreService, AssetToolsMcp, AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT; also test applications such as AssetStoreConverterHook_TestApp, AssetWorkbenchLib_TestApp, AssetWorkbenchStageConformance_TestApp.
