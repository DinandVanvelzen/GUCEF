# gucefBEHAVETREE

Artificial intelligence: blackboards, behavior trees and environment queries, defined in documents and run over an agent and a world that the application implements.

## Main classes

`CBehaviorTreeDefinition`, `CBehaviorTreeInstance`, `CBehaviorTreeRegistry`; `CBlackboard`, `CBlackboardDefinition`; `CEnvQueryDefinition`, `CEnvQueryInstance`; `CBehaveTaskRegistry`; the interfaces `CIBehaveAgent`, `CIEnvQueryWorld` and `CIExternal...Handler`.

## Nodes

- Composites: `sequence`, `selector`, `simpleParallel`, `parallel` (`successCount` and `failureCount` children decide the result, 0 for all) and `externalComposite`, whose children are kept and whose handler (`CIExternalCompositeHandler`) says which one runs next. A sequence or selector takes its children as listed, at random or by their weights (`childOrder`), can try a limited number of them (`attempts`), test the earlier ones again while a later one runs (`reactive`) and go on at the child that stopped it (`resume`).
- Tasks: `wait`, `moveTo`, `runBehavior`, `startCooldown` and `external`.
- The order of the children in the document is the order in which they run. Places on a canvas have no meaning.

## Decorators

- Conditions decide whether a node runs: `blackboard` and `external`, combined with the decorator operations of the node, with an abort mode.
- Flow decorators are around the node, the first in the list is the outermost: `repeat`, `cooldown`, `timeLimit`, `forceResult`, `invert`, `chance` and `runLimit`.

## Built-in tasks

External nodes with a class that starts with `gucef.` need no handler of the application, one that is registered for the class replaces the built-in one: `gucef.setValue`, `gucef.clearValue`, `gucef.addToNumber`, `gucef.copyValue`, `gucef.log`, `gucef.finish`, and the decorator `gucef.compareKeys`. `CBehaveEnvQueryTask` and `CBehaveEnvQueryService` run environment queries for a tree; the application registers them because they need its world.

## View data and type descriptors

`CBehaveViewData` (format `gupbtview`) holds what only an editor needs: the places of nodes, notes and nodes that are not connected. `CBehaveTypeCatalogue` (format `gupbtypes`) holds the properties, defaults and help texts of node classes. The runtime reads neither.

## Importing trees of other formats

`CBehaveSourceNode` is a node as a source describes it, `CBehaveSourceConverter` the base class that turns such nodes into a tree and `CBehaveTreeImport` the result with its blackboard, view data, types and the external classes that need a handler. A class that has no counterpart becomes an external node with its name, all its values and its children.

## Sub trees

A `runBehavior` node runs another tree of the registry on the same blackboard and agent.

- A tree may run itself, directly or through other trees. At most `CBehaviorTreeInstance::MaxSubTreeDepth` (32) sub trees nest in each other: the node that would start the next one fails and the first refusal of a tree is logged.
- The node id that task, decorator and service handlers receive is unique among the nodes of an instance and of all its sub trees, and stays the same when a node is started again. Instances that the application makes itself each count from 0, so a handler that serves several agents keeps its state by agent and node id.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH.
- Used by: assetcookerOGRE, assetcookerOGRECOMMON, assetcookerOGRENEXT, assetpluginGODOT, assetpluginUNITY, assetpluginUNREAL; also the test application(s) assetcookerOGRE_TestApp, assetpluginGODOT_TestApp, assetpluginUNITY_TestApp, assetpluginUNREAL_TestApp, gucefBEHAVETREE_TestApp.
