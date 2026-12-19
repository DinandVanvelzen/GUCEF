# AssetWorkbenchStageOGRENEXT

The stage backend of the asset workbench for OgreNext: the plugin implements the stage interfaces of `tools/AssetWorkbenchLib`
(`CIWorkbenchStageBackend` and what it makes) and registers itself for the cook target `ogrenext`. The backend for Ogre 1.x is
`tools/AssetWorkbenchStageOGRE`; both can be loaded in one process.

## Models

| Shown | How |
|---|---|
| a `.mesh` file of v2 | an `Item` with the datablocks that its sub meshes name |
| a `.mesh` file of v1 | imported into a v2 mesh, with the default datablock of the physically based HLMS |
| a source or intermediate model | read by the importer of the asset converter (`CSourceModelReader`) and built in memory by the cooker `assetcookerOGRENEXT` (`LoadBuilt()`) |

OgreNext has no import of source formats at run time, so the capability `directSourceImport` is not set. A model that is built in
memory is one mesh without its textures and its further levels of detail; its morph targets can be moved. When the cooker plugin is
not loaded the workbench asks for a conversion instead.

OgreNext loads textures on a thread of its own and draws a plain colour in their place until they are there. A stage waits for them
before it hands its workspace to a frame (`COgreNextStageBackend::WaitForTextures()`), so its first picture has them. A stage that no
light rig was set on has the first of the seeded rigs, as the stage of the Ogre 1.x line has.

A level of detail can be forced: the model gives the engine values of its own for the levels, and restores them afterwards. The rest
pose of the joints is one of the model, so an edit of it leaves the skeleton that other models share as it is.

The cloth of a model (`CModelRigFeatures` of `AssetWorkbenchLib`) is shown by `COgreNextStageDeformedSurface`: a mesh with the
triangles, texture coordinates and datablocks of the replaced sub meshes, whose positions, normals and tangents are written every
time. The hair is drawn as lines: the strand renderer exists for Ogre 1.x only.

## Scenes

`COgreNextStageScene` imports a scene file of the SceneFormat of OgreNext. The document `<stem>.scene.gucef.json` that the cooker
writes beside a scene is applied with `COgreNextSceneExtras` of `pluginglueOGRENEXT`: prefab instances, morph target weights and
levels of detail that are meshes of their own, decals, and particle systems (the script `<stem>.particle` beside the scene is read
first). A scene with decals turns the clustered Forward+ of its scene manager on, and its decals share one set of array textures: those
of a prefab with textures of its own are left out with a warning in the log. The files that the user data of the scene names are applied
with `COgreNextSceneBinder`: the parameter collections and the wind of material graphs, the batches of instances, the baked light, the
light profiles and the level sequences. The look of a scene (`sceneLook`) is not shown, because the light rig, the background and the
views are those of the stage. The ambient light of the file is not used: the light rig
of the stage has it. One scene is open at a time in the process, because the importer of OgreNext uses one
resource group for all of them.

## Colours

The surface of a stage has an sRGB format, so materials write linear light and the GPU encodes it, as the shaders of the Ogre 1.x stage do. Colours of
the workbench itself (background, grid, lines, weight display, debug lines) are values of the display and are decoded first
(`COgreNextWorkbenchDatablocks::FromDisplay`). A light of intensity 1 straight on a white Lambert surface shows it white on both stages. The
diffuse term of OgreNext is the renormalised one of Disney: a surface of roughness 1 reflects 1 / 1.51 of what it does with Ogre 1.x.

## Effects

The particle and effect previews (`COgreStageEffectsFeature`, `COgreStageParticlePreview`, `COgreStageEffectPreview`,
`COgreStageCaptureEffects`) are the sources of `tools/AssetWorkbenchStageOGRE`, compiled in the namespace of this module. What the
lines do differently is in `CStageEffectLine`, of which each module has its own source file.

The bloom and the exposure are the `COgreNextBloom` of `pluginglueOGRENEXT`, whose programs are data of that module: its folder must
be reachable through the VFS. With several views the bloom is one pass over the whole surface, so light spreads over the edge of a view.

## Switches

Each of these environment variables turns its feature off when set to `0`, `false` or `off`:

| Variable | Feature |
|---|---|
| `GUCEF_ASSETWORKBENCH_OGRENEXT_SCENES` | scenes |
| `GUCEF_ASSETWORKBENCH_OGRENEXT_MATERIALS` | the material preview |
| `GUCEF_ASSETWORKBENCH_OGRENEXT_SHADOWS` | shadows |
| `GUCEF_ASSETWORKBENCH_OGRENEXT_EFFECTS` | particles and effects |
| `GUCEF_ASSETWORKBENCH_OGRENEXT_COLLECTIONS` | the parameter collections beside a scene |
| `GUCEF_ASSETWORKBENCH_OGRENEXT_WIND` | the wind of a scene |
| `GUCEF_ASSETWORKBENCH_OGRENEXT_INSTANCES` | the instance batches of a scene |
| `GUCEF_ASSETWORKBENCH_OGRENEXT_BAKEDLIGHT` | the baked light of a scene |
| `GUCEF_ASSETWORKBENCH_OGRENEXT_LIGHTPROFILES` | the light profiles of a scene |
| `GUCEF_ASSETWORKBENCH_OGRENEXT_SEQUENCES` | the level sequences of a scene |

## Limits

- The terrain of a scene, weight colours on the mesh itself (`SetWeightColours()`) and `AttachToJoint()` are refused, as by the
  backend for Ogre 1.x.
- The HLSL programs of the gas volume and the bloom are for Direct3D 11, which this plugin is not tested with.
