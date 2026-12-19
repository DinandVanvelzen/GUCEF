# animpluginOGRE

Joins gucefANIMATION and Ogre 1.x. As a plugin it registers the codec `ogre-skeleton` (extension `skeleton`) with gucefANIMATION; as a
library it puts poses, sockets, effects, morph weights, rig logic, cloth and hair on an `Ogre::Entity`. It has no third party dependency
besides the modules of `dependencies/Ogre`, and needs no operating system packages of its own.

| Classes | Role |
|---|---|
| `COgreSkeletonCodec`, `COgreSkeletonImporter`, `COgreClipImporter` | `.skeleton` files as skeleton definitions and clips |
| `COgrePoseApplier`, `COgreAnimatedEntity`, `COgreDebugSkeletonData` | poses on the bones of an entity, and its joints for debug drawing |
| `COgreSocketAttacher` | the sockets of a `CSocketSet` on an entity, as the socket source of the effect player |
| `CAnimationEffectBridge` | turns the animation events `fx.play` and `fx.stop` into effects on a target of the effect player |
| `COgreMorphWeightApplier` | the weights of the poses of an entity |
| `CRigLogicFile`, `COgreRigLogicDriver`, `CRigLogicMorphSink` | the rig logic of a face, from its cooked document to joints and morph weights |
| `COgreClothDeformer`, `COgreClothRenderable` | cooked cloth on the mesh of an entity |
| `COgreHairAttacher`, `COgreHairRenderer`, `COgreHairGroupRenderable`, `COgreHairRibbonGeometry` | cooked hair strands on the skin of an entity |
| `COgreSkinningPaletteUpdater`, `COgreSkinnedSubMesh` | bone matrices for the palette texture of `pluginglueOGRE`, and skinning on the CPU |
| `COgreDataNodeFile` | the file form of the cooked documents |

The codec, the two importers, `CAnimationEffectBridge` and the global of the plugin are also compiled into `animpluginOGRENEXT`, in its
namespace: a change of them has to build and pass its tests for both.

Tests: `tests/animpluginOGRE_TestApp`.
