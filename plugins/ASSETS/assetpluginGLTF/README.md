# assetpluginGLTF

Asset converter import of glTF 2.0 / GLB, export of the intermediate model as glTF, and validation of what was written.

## Main classes

`CGltfImporter`, `CGltfExporter`, `CGltfDocument`, `CGltfSceneReader`, `CGltfSceneWriter`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, AssetConverterLib, cgltf.
- Loaded at run time through the plugin system by the application that wants it.
