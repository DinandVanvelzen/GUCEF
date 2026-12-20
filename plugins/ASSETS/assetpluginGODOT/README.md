# assetpluginGODOT

Asset converter importer for the scenes, mesh resources, materials and behavior trees of Godot 4 projects, in text and binary form.

## Main classes

`CGodotImporter`, `CGodotTextReader`, `CGodotBinaryReader`, `CGodotSceneReader`.

## Behavior trees

Godot has no behavior tree of its own. The trees of two addons are read:

- LimboAI: tree resources, trees inside a scene and the variables that a player node sets
- Beehave: trees of nodes in a scene, with the branches that are scenes of their own

The result is a behavior tree with its blackboard, the places and comments of the source as view data, and descriptors of the properties of the classes that need a handler of the application. The report names those classes.
The setting `importBehaviorTrees` turns the import off.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, gucefBEHAVETREE, AssetConverterLib.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) assetpluginGODOT_TestApp.
