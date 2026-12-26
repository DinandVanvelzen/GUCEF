# assetcookerOGRECOMMON

What the asset cookers of the Ogre lines share. A cooker turns the engine-neutral intermediate of the asset converter
(`tools/AssetConverterLib`) into the runtime files of an engine; `assetcookerOGRE` is the cooker for Ogre 1.x and
`assetcookerOGRENEXT` the cooker for OgreNext.

| Class | Role |
|---|---|
| `COutputNames` | the names of the cooked files, resources and script objects of one asset |
| `CMaterialNameRegistry` | the script names of a pack with the source of each, kept in `material-names.json` beside the cooked files |
| `CCookedAssetNames` | the names of the cooked files of another asset of the same pack |
| `CHiddenFaceNames` | the names of the submeshes and materials of faces that an outfit hides |
| `CParticleScriptWriter` | the particle systems of an asset as an Ogre particle script, in the dialect of Ogre 1.x or of OgreNext, with the `particleScale` of the profile |
| `CIntermediateReader` | the intermediate of an asset: its model, authored clips and sidecar |
| `CPrefabReader` | the prefabs of an asset and the one that is the asset itself |
| `CPassThroughCook` | files that a cooked pack takes as they are (effect definitions, socket sets) |
| `CAudioCook` | the sounds of an asset as audio files, audio effects and the special effect that plays them |
| `CDataObjectCook`, `CDataObjectCookContext`, `CDataObjectCookStepRegistry`, `CDataObjectCookSteps` | the data objects of an asset as one file each, by the cook step of their kind |
| `CIDataObjectCookStep`, `CBehaveCook`, `CInputCook`, `CPhysicalMaterialCook` | the cook steps: behaviour trees, blackboards and environment queries, input bindings, physical materials |
| `CLightProfileCook`, `CRigLogicCook`, `CClothCook`, `CHairCook`, `CSceneNodeFinder` | the light profile, rig logic, cloth and hair files and the node each belongs to |
| `CMaterialGraphCook`, `CIMaterialGraphChecker` | the material graphs with their collections and subsurface profiles; the checker says what the runtime of a line draws |
| `CMaterialFactors` | the plain values of materials that the cooked ones keep as values a sequence can move |
| `CSceneLookCook` | the look and the look volumes of a scene |
| `CBakedLightingCook`, `CIBakedLightingPageCook`, `CReflectionCubeCook` | the baked light of a scene, the lightmap pages of a line with another encoding, the cubes of the reflection probes |
| `CSequenceCook` | the level sequences |
| `CFoliageCook` | the foliage and grass types and the instance batches |
| `CRuntimeVirtualTexturePlan`, `CRuntimeVirtualTextureVolume` | the runtime virtual texture volumes that a scene can hold |
| `CWindSourceCook` | the wind sources of a scene as node properties |
| `CIScenePropertySink` | the scene writer of a cooker, as these cooks set properties on it |
| `CAssetEffectBuilder` | the particle systems and gas simulations of an asset as the layers of one effect definition of `gucefSFX` |
| `CSkeletonPlan`, `CSkeletonPlanBone`, `CSkeletonPlanClip`, `CSkeletonPlanTrack` | the bones, binding poses and keys of a skeleton, with the keys that linear playback needs within the `animationTolerance` of the profile |
| `CLodTable`, `CLodLevel` | the levels of detail of a mesh by screen relative height, and the values of the screen ratio pixel count strategy |
| `CAssetLodPlan` | where the levels of detail of each mesh of an asset come from, by the LOD policy of the pack; `BakeLevelTransforms()` puts authored levels in the space of the first one |
| `CLodReductionPlan`, `CLodReductionLevel` | the search for the reductions and heights that meet the LOD settings of an asset |
| `CIReducibleMesh` | the mesh of an engine that the search reduces |
| `CLodGeneratorSettings` | which generator makes the levels of a mesh and its options, and the least that a level has to save |
| `CSimplifiedLevels` | the levels of a mesh as the mesh simplifier of `AssetConverterLib` makes them, each from the full detail; a level can have weights of its own (`SimplifyMeshes`, `levelWeights`) |
| `CImpostorBaker`, `CImpostorCook` | the atlases of an impostor, with the surfaces read by `CMaterialSurfaceSampler` of `AssetConverterLib`, and the files of the last level of a mesh that draws it |
| `CLodSettingsFacts`, `CMeshLodDocument` | the LOD settings beside an asset, and the `.meshlod.json` file with what a mesh file cannot hold |

## What belongs here

- Rules, names and text formats that both Ogre lines read.
- Code without an Ogre format, name rule or limit belongs in `AssetConverterLib`, where every cooker can use it.
- Code that calls an Ogre API belongs in the cooker of its line.

## Rules

- No header and no library of Ogre, and no identifier `Ogre` in the code: a cooker can be compiled with a define of that name.
- No global state that changes. The library is static and each cooker plugin has its own copy; both can be in one process.
- The classes are hidden (`GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP`): a plugin that links the library does not export them.
- A class that reports takes the name to report under from its cooker.
