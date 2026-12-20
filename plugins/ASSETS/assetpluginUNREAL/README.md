# assetpluginUNREAL

Asset converter reader for Unreal Engine packages: meshes, materials, animation, blueprints data, AI assets, landscapes and more. Compressed blocks of the Oodle family are decompressed by an external program that is only started, never linked.

## Main classes

`CUnrealImporter`, `CUnrealArchiveReader`, the `CUnreal...Reader` / `...Converter` classes, `CIUnrealOodleProvider` / `COodleToolProvider`.

## Behavior trees

Behavior trees, blackboards and environment queries, with composites, decorators and their operations, services, abort modes, inversion and the execution order of the asset. The result is a behavior tree with its blackboard, the places and comments of the source as view data, and descriptors of the properties of the classes that need a handler of the application. The report names those classes.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, AssetConverterLib, gucefANIMATION, gucefAUDIO, gucefINPUT, gucefBEHAVETREE, gucefMATERIAL.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) assetpluginUNREAL_TestApp.
