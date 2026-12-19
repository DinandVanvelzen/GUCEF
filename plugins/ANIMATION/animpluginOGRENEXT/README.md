# animpluginOGRENEXT

Joins gucefANIMATION and OgreNext. As a plugin it registers the codec `ogrenext-skeleton` (extension `skeleton`) with gucefANIMATION; as a
library it applies poses, sockets, effects and pose weights to an `Ogre::Item`. It loads beside `animpluginOGRE` in one process. It has no
third party dependency besides the modules of `dependencies/OgreNext`, and needs no operating system packages of its own.

| Class | Role |
|---|---|
| `COgreSkeletonCodec`, `COgreSkeletonImporter`, `COgreClipImporter` | `.skeleton` files, read with the v1 skeleton classes of OgreNext, as skeleton definitions and clips |
| `COgreNextPoseApplier` | writes poses of gucefANIMATION into the bones of a `SkeletonInstance` |
| `COgreNextAnimatedItem` | binds an item: its own skeleton animations stop and it is skinned with the poses that are written |
| `COgreNextDebugSkeletonData` | joints and bone segments for debug drawing |
| `COgreNextSocketAttacher` | the sockets of a `CSocketSet` on an item, as the socket source of the effect player |
| `CAnimationEffectBridge` | turns the animation events `fx.play` and `fx.stop` into effects on a target of the effect player |
| `COgreNextPoseWeightPlayer` | plays the pose weight clips (morph targets) of an item together with its skeletal animation |

The codec, the two importers, the bridge and the global of the plugin are sources of `animpluginOGRE`, compiled into this module in its
namespace: a change of them has to build and pass its tests for both.

## Order of the work of a frame

1. Update the `CAnimationPlayer` and apply its pose with `COgreNextAnimatedItem`.
2. `COgreNextSocketAttacher::UpdatePose()` with the same local pose.
3. `COgreNextPoseWeightPlayer::Follow()` with the player: the pose weight clip with the name of the skeletal clip is sampled at its time.
4. Give the animation events to `CAnimationEffectBridge`, then call `CEffectPlayer::Update()` of `pluginglueOGRENEXT`.

None of these allocates once the effects in use have been played before.

`COgreNextSocketAttacher::MakeTarget()` gives the description to register the item with the effect player. Release the target before
`Unbind()`, and unbind and detach before the item is destroyed.

## Pose weights

The clips are the `morph` object of a node in the `<stem>.scene.gucef.json` that `assetcookerOGRENEXT` writes. The item needs a mesh with
poses: `COgreNextSceneExtras::ImportMeshes()` of `pluginglueOGRENEXT` imports the cooked v1 meshes that have them. To play the morph clips
of a whole scene on a clock of their own, use `COgreNextMorphPlayer` of that module.

Tests: `tests/animpluginOGRENEXT_TestApp`.
