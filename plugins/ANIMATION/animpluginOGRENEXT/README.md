# animpluginOGRENEXT

Joins gucefANIMATION and OgreNext. As a plugin it registers the codec `ogrenext-skeleton` (extension `skeleton`) with gucefANIMATION; as a
library it applies poses, sockets, effects and pose weights to an `Ogre::Item`, and draws crowds of animated characters. It loads beside `animpluginOGRE` in one process. It has no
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
| `COgreNextCrowd` | thousands of animated characters: their transforms, clips, blends, tint, glow, dissolving, outline and picking |
| `CCrowdClipBaker`, `CCrowdClip` | the skinning matrices of clips at fixed steps of time, for the crowd |
| `COgreNextCrowdMesh`, `COgreNextCrowdMaterial` | the mesh and the materials that the crowd draws, made from those of the character |
| `COgreNextCrowdSocketSource` | the sockets of a `CSocketSet` on a character of a crowd, as the socket source of the effect player |

The codec, the two importers, the bridge and the global of the plugin are sources of `animpluginOGRE`, compiled into this module in its
namespace: a change of them has to build and pass its tests for both.

A program that links the module instead of loading it calls `animpluginOGRENEXT_GUCEFPlugin_Load()` and
`animpluginOGRENEXT_GUCEFPlugin_Unload()`. The names without the module name are those the plugin loader looks up; every plugin has them, so
in a program that links several plugins such a call reaches the first of them.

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

## Crowds

`COgreNextAnimatedItem` is for the few characters that need an animation graph, inverse kinematics or poses of their own. `COgreNextCrowd` is
for many that play clips. It needs `COgreNextHlmsPbs` of `pluginglueOGRENEXT`, and belongs to the thread that renders.

```cpp
CCrowdClipBaker baker( skeleton );                      // the CSkeletonDefinition of the meshes
baker.AddClip( "walk", walkBinding, true, problem );    // a CClipBinding; true: looped

COgreNextCrowd::TLevelVector levels;
levels.push_back( COgreNextCrowdMesh::CLevel( nearMesh, 0.0f ) );
levels.push_back( COgreNextCrowdMesh::CLevel( farMesh, 0.004f ) );      // when it covers less than 0.4 % of the picture

COgreNextCrowd crowd( sceneManager );
UInt32 set = crowd.AddMeshSet( "walker", levels, COgreNextCrowd::TDatablockVector(), baker, problem );
crowd.Reserve( set, 200 );

UInt32 character = crowd.AddCharacter( set );
crowd.SetTransform( character, position, orientation );
crowd.Play( character, baker.FindClip( "walk" ), 1.0f, 0.2f );          // speed, seconds to blend
crowd.Update( seconds );                                                // each frame, before it is rendered
```

- The frames of the clips are in the parameter buffer of the PBS and the vertex shader poses the vertices, near and far. Characters are items
  without skeletons: OgreNext culls them, chooses their level of detail and draws those with the same level and material as instances.
- A clip change blends over the given time. One during a blend starts when the blend is over. The poses are mixed as matrices, so limbs get
  shorter in the middle of a blend between poses that are far apart: keep such blends below a quarter of a second.
- Looped clips start at another part of the cycle for each character, and a looped clip after a looped one goes on at the same part.
- Shadow maps show the same pose. The shadow of a dissolving character shrinks instead of getting holes.
- Sockets and `Pick()` read the same frames on the processor, at any distance.
- `Update()`, `Play()` and the setters allocate nothing. OgreNext allocates when a character starts or stops to dissolve, which changes its
  material, and the first outline of a character makes an item.
- Limits: 256 bones, 4 bones for a vertex, no vertex colours, no pose weights, root motion is not applied, and scales are the same for all
  axes. Later changes of a source datablock are not seen.
- Frames take 48 bytes for each bone: 40 bones and 4 seconds of clips at 30 frames a second are 230 kB.

2,000 characters of 30 kinds with 40 bones, all in a picture of 2560 x 1440 with three shadow maps, on a Ryzen 9 9950X3D and a GeForce RTX 5080 with OpenGL:

| | Processor, whole frame | Graphics card, scene | Graphics card, shadow maps | Draws |
|---|---|---|---|---|
| items with skeletons, same levels | 3.8 ms | 0.35 ms | 0.33 ms | 40 |
| crowd | 1.0 ms | 0.34 ms | 0.27 ms | 37 |

The long running performance tests of the test application measure this again (`GUCEF_TEST_SELECT=performance,long`).

Tests: `tests/animpluginOGRENEXT_TestApp`.
