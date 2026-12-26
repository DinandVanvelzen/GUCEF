# assetpluginUNREAL

Asset converter reader for Unreal Engine packages: meshes, materials, animation, blueprints data, AI assets, landscapes and more. Compressed blocks of the Oodle family are decompressed by an external program that is only started, never linked.

## Main classes

`CUnrealImporter`, `CUnrealArchiveReader`, the `CUnreal...Reader` / `...Converter` classes, `CIUnrealOodleProvider` / `COodleToolProvider`.

## Materials

The slots and factors of the metal-roughness material come from the material graph where every expression an output needs can be evaluated.
A colour parameter is a factor only when the graph makes it one, and a roughness, metallic, occlusion or opacity that glTF expects in another channel
becomes a texture that is built from the channels of its sources. Where the graph is not in the pack, or has an expression that is not
evaluated, the names of the parameters tell; the report names the expression, and every texture that has no slot. Texture coordinates that
the graph scales are not carried by the slots.

Textures whose source is compressed with Oodle need the external program. Without it they are skipped with a report entry, and their slots stay empty.

## Animation sequences and skeletal meshes

`CUnrealAnimSequenceReader` reads the raw tracks of the data model, also those of engine 5.0 and 5.1 with keys of 4 or 8 byte components.
Tracks in a form it does not know are an error, not a clip without channels. `CUnrealSkeletalMeshReader` reads the editor levels of detail,
also with sections that a cloth simulation moves: the mesh keeps their render vertices, the simulation data is left out.

## Behavior trees

Behavior trees, blackboards and environment queries, with composites, decorators and their operations, services, abort modes, inversion and the execution order of the asset. The result is a behavior tree with its blackboard, the places and comments of the source as view data, and descriptors of the properties of the classes that need a handler of the application. The report names those classes.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, AssetConverterLib, gucefANIMATION, gucefAUDIO, gucefINPUT, gucefBEHAVETREE, gucefMATERIAL.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) assetpluginUNREAL_TestApp.
