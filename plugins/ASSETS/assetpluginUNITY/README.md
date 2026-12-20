# assetpluginUNITY

Asset converter importer for Unity projects and packages: scenes, prefabs, meshes, materials, shader graphs, animation, terrain, lighting, UI and behavior trees.

## Main classes

`CUnityImporter`, `CUnityProject`, `CUnityYamlReader`, `CUnitySerializedFileReader` and the converter classes.

## Behavior trees

Unity has no behavior tree of its own. These forms are read, as assets and, for the second and the third, as components of prefabs and scenes:

- graphs of the Unity Behavior package, with their sub graphs; the asset has to hold the runtime graph that the editor writes when it saves
- Behavior Designer, in the JSON and the binary form
- NodeCanvas behaviour trees
- trees whose nodes are objects of their own with a `child` or `children` member, a common form in projects with their own editor

The result is a behavior tree with its blackboard, the places and comments of the source as view data, and descriptors of the properties of the classes that need a handler of the application. The report names those classes.
The setting `importBehaviorTrees` turns the import off.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, gucefGUI, gucefMATERIAL, gucefBEHAVETREE, AssetConverterLib.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) assetcookerOGRE_TestApp, assetpluginUNITY_TestApp.
