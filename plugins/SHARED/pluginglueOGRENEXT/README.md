# pluginglueOGRENEXT

Support library of the OgreNext plugin set (`OgreNextPlugin_GucefVFS`, `OgreNextCodec_GucefIMAGE`, the GUI drivers for OgreNext) and
of applications that draw with OgreNext. It has no third party dependency besides the modules of `dependencies/OgreNext`, and needs
no operating system packages of its own; those of a render system are in the documentation of that module.

| Class | Role |
|---|---|
| `COgreNextGlobal` | access to all of it, and the line lock |
| `COgreNextRootSetup` | makes the Root without plugin, configuration and log files, selects the render system, declares the resource groups |
| `COgreNextPluginManager`, `COgreNextPluginAdapter` | the plugin type `OgreNextPlugin`: OgreNext plugins listed in the bootstrap configuration |
| `COgreNextLogAdapter` | the log of OgreNext in the GUCEF logs |
| `COgreNextThreadRegistrar` | the threads that OgreNext starts, shown by the task manager |
| `COgreNextThreadCurrentContextOwner` | hands the OpenGL context of the thread over between the line and other users of it |
| `COgreNextRenderContextScope`, `COgreNextLineLockScope` | taken around work on OgreNext, see below |
| `COgreNextHlmsSetup` | registers the Unlit and PBS HLMS with their templates from the VFS |
| `COgreNextHlmsPbs` | the PBS of OgreNext with what GUCEF adds, see below |
| `COgreNextHlmsUnlit`, `COgreNextUnlitPassData` | the Unlit of OgreNext with the fog and the air of a look |
| `COgreNextMaterialExtension` | the properties and shader pieces that a datablock has besides those of OgreNext |
| `COgreNextObjectDataBuffer`, `COgreNextObjectData` | a record per object for the shaders |
| `COgreNextVectorBuffer` | ranges of float4 values in one read only buffer; the object records and the parameters of the materials are in one each |
| `COgreNextHlmsListener`, `COgreNextHlmsPassFeature` | the list of what adds data and textures to whole passes, and one entry of it |
| `COgreNextGraphPassData` | time, sun, exposure and camera for the material graphs |
| `CMaterialGraphPieceWriter`, `CGraphMaterialBinding`, `COgreNextGraphMaterials` | material graphs: the shader text, one datablock with its graph, and the graphs of material files |
| `COgreNextSceneLook`, `COgreNextExposureMeter`, `COgreNextHeightFog` | the look of a scene: exposure, bloom, tone mapping, grading, vignette, sun and height fog, see below |
| `COgreNextScreenSpace`, `COgreNextVolumetricFog` | ambient occlusion, reflections, depth of field and motion blur; the volumetric fog |
| `COgreNextSubsurface`, `COgreNextSubsurfaceKernels` | the blur of the light below the surface of materials with a subsurface profile |
| `COgreNextIndirectLight` | the light that surfaces throw on each other in a scene without baked light |
| `COgreNextSky`, `COgreNextSkyAtmosphere`, `COgreNextSkyLight` | the sky with its clouds, the tables of the atmosphere, the light of the sky |
| `COgreNextCloudShadow`, `COgreNextAerialPerspective` | the shadow of the clouds and the air between the camera and the scene, on all materials of the PBS of GUCEF |
| `COgreNextBakedLighting`, `COgreNextBakedProbes` | lightmaps and the shadow masks of mixed lights; the light probes and the reflection probes, see below |
| `CIOgreNextTerrain`, `CIOgreNextTerrainFactory`, `COgreNextTerrainFactories` | a terrain, what makes it, and where the plugin with the terrain renderer registers |
| `COgreNextInstanceBuilder` | places the instances of a `.gupinst` file |
| `COgreNextInstanceField`, `COgreNextInstanceCell`, `COgreNextDistanceFade` | many static instances of one mesh without an Item each; the pattern with which objects fade by their distance |
| `COgreNextImpostorMaterial` | draws an object as a square with the views of an atlas |
| `COgreNextLightProfiles` | gives spot and point lights the intensities of a measured profile, and their channel in the shadow masks |
| `COgreNextDecals` | the order, the opacity, the fades and the effect of decals |
| `COgreNextRuntimeVirtualTexture`, `COgreNextVirtualTextureVolume` | the surface of the ground in textures that other materials read |
| `COgreNextDynamicMeshData`, `COgreNextDynamicMesh` | a mesh of arrays that is replaced while it is drawn, see below |
| `COgreNextRegionTexture` | a texture with its picture in memory, of which only what changed is sent |
| `CIOgreNextUpload`, `COgreNextUploadQueue` | what sends data in pieces, and the limit of the bytes that a frame sends |
| `COgreNextSurfaceMaterial`, `COgreNextLayeredSurface`, `COgreNextFlowSurface` | surfaces of the PBS that are made by code: ground and walls of layers, and what flows |
| `COgreNextSceneBinder` | puts all files that the cooker writes beside a scene to use |
| `COgreNextSceneWarmUp` | draws a scene once with all of its objects, so the shaders are made while it loads |
| `COgreNextQuadPass` | a pass over the whole target with a fragment program of `data/shaders` |
| `COgreNextQuadTargets` | such passes into textures, their faces and slices, outside of a workspace |
| `COgreNextShaderCache` | the compiled shaders on disk, with a check of what is read |
| `COgreNextDebugDrawRenderer` | draws a `GEOMETRY::CDebugDrawList` in a scene; `SetLinearLight()` for a target with an sRGB format |
| `COgreNextParticleStepping` | particle systems on the clock of the application, in fixed steps |
| `COgreNextSceneExtras`, `CIOgreNextSceneImporter` | cooked scenes, see below |
| `CLevelSequencePlayer`, `CLevelSequenceDefinition` | plays a sequence (`.gupseq`) in a scene, see below |
| `CDatablockFactors` | the plain values of a datablock (base colour, emission, metalness, roughness) by name, for the tracks of a sequence |
| `COgreNextMorphPlayer`, `COgreNextLevelMeshes` | the morph target weights and the levels of detail of a cooked scene |
| `CEffectPlayer`, `CSpecialEffectPlayer`, `CEffectNodeSocketSource`, `CGasGrid`, `CGasGridSolver` | plays the effects of gucefSFX, see below |
| `COgreNextGasVolume` | the ray marched volume of a gas layer |
| `COgreNextOutline`, `COgreNextScreenWarp` | parts of the last pass of a look: the line around hidden objects; the distortion, the fringe and the colour filter |
| `COgreNextBloom` | bloom and exposure as passes of a compositor node that the application defines; the look is that of `CSceneLookBloom` of `pluginglueOGRE` |
| `COgreNextLowLevelProgram` | the GLSL, HLSL and Metal programs in `data/shaders` for the render system in use |

A program that links the module calls `pluginglueOGRENEXT_GUCEFPlugin_Load()` and `pluginglueOGRENEXT_GUCEFPlugin_Unload()`, or
`COgreNextGlobal` itself. The names without the module name are those the plugin loader looks up; every plugin has them, so in a program
that links several plugins such a call reaches the first of them.

## Configuration

`COgreNextRootSetup` reads the section `OgreNext` of the global configuration. The settings are listed in
`include/pluginglueOGRENEXT_COgreNextRootSetup.h`.

## The PBS of GUCEF

`COgreNextHlmsPbs` is registered as the HLMS of the type PBS. It adds the shader pieces in `data/Hlms/Gucef/Any` behind the
libraries of the stock HLMS. Those of the air (fog, cloud shadow, aerial perspective) are in `data/Hlms/GucefAir/Any`, which `COgreNextHlmsUnlit`
has as well, with its own in `data/Hlms/GucefUnlit/Any`. Each replaces a piece of the stock HLMS only when a datablock uses it, so other datablocks have the stock
shaders.

An **occlusion map** lowers the light of the environment and its reflections. A datablock has it in the slot of the fourth detail map,
with the weight 0, the scale 0, 0 and its strength as the offset in x; the header of the class has the lines of a material file,
`SetOcclusionStrength()` sets it in code. An application with the stock HLMS draws such a material without its occlusion. The setting
`occlusionMaps` of the configuration switches it off.

The **vertex colours** of a mesh are multiplied into the base colour and the opacity, as linear values, unless the graph of the material reads
them or makes the surface. A mesh whose colours are other data must not have them as `VES_DIFFUSE`; the cooker leaves such colours out.

The setting `gucefPbs` (on by default) registers the stock HLMS when it is off; nothing in this section is there then.

An update of OgreNext can change the piece `DoAmbientLighting`: the test `TestOgreNextHlmsPbs` compares the text of the stock piece with the
copy in `GucefOcclusion_piece_ps.any`. `TestOgreNextHlmsExtension` checks that every piece that is replaced and every hook exists in the
stock templates, and that the shaders of datablocks without additions have the text of the stock HLMS in GLSL, HLSL and Metal.

### Material extensions

`SetMaterialExtension()` gives a datablock properties and pieces of its own, for the colour passes, the shadow maps or both. The names of the
pieces start with `GucefMaterial_`, followed by the name of a hook of the stock HLMS (`GucefHooks_piece_all.any` has the list). Two
datablocks with equal extensions share their shaders. The text of a piece can use `@insertpiece`, `@value` and `@counter`; other commands of the
HLMS are not run in it.

### Object data

`GetObjectData()` holds a record per object: lightmap area, probe record, parameter offset, fade distances, a random value and four values
for the application. `Create()` gives an index, `Assign()` puts it on a `Renderable`. Objects with different records stay in one instanced
draw. A record has 7 vectors of 4 values: besides the above, the place of the object in the shadow masks and the direction pages,
and the distance nearer than which it is not drawn (`SetNearDistance()`). The index takes the place of the light mask per object, so OgreNext has to be built with
`OGRE_NO_FINE_LIGHT_MASK_GRANULARITY`, as it is in GUCEF.

### Material graphs

A `MATERIAL::CMaterialGraph` (gucefMATERIAL) becomes shader text on the PBS, so skinning, instancing, shadows, decals and the lights are
those of OgreNext:

```cpp
CGraphMaterialBinding binding( *hlms, *datablock );
binding.Create( graph, textures, "Materials", problem );   // false: the datablock is as it was
binding.SetParameter( "Tint", values, 3 );                 // changes values, makes no shader
hlms->GetGraphPassData().SetTime( realTime, gameTime, gameDelta );
```

A material file names a graph instead:

```json
"gucef" : { "graph" : "stone.gupmatgraph.json", "parameters" : { "Tint" : [ 1, 0.5, 0.2 ] }, "textures" : { "Colour" : "stone.dds" } }
```

It needs the data store codec for JSON. When the graph cannot be drawn, the material has the other values of the file and the log has the reason.

| Of a graph | Support |
|---|---|
| shading models | lit with metallic workflow, clear coat and anisotropy, unlit, subsurface, two sided foliage, cloth, subsurface profile, hair. The blur of a profile is that of `COgreNextSceneLook`. Other models are drawn as lit, and `GetIgnoredOutputs()` lists what is not drawn |
| blend modes | opaque, masked (in shadow maps too), translucent, additive, modulate, alphaComposite, alphaHoldout |
| vertex outputs | world position offset (in shadow maps too), position, UV sets |
| textures | 2D, arrays and cubes, up to 14, of these 9 on a mesh without tangents and 6 in the opacity mask, in the vertex shader too. The first cube has the slot of the environment map, a further one is an array with its six faces |
| the opaque scene | its colour, depth, normal and ambient occlusion (`sceneTexture` 0 to 3), the values of its materials (4 to 6) and `depthFade`, for objects in a render queue from 200 on, in the workspace of `COgreNextSceneLook`; refraction |
| object | the bounds and the radius, which are those of the mesh |
| particles | the colour of the vertices of a billboard; the random value of a particle with `BillboardSet::setShadedVertices()`, which the renderer `gucef_sprite_sheet` sets; `dynamicParameter` of the groups 0 to 3 is `COgreNextObjectData::SetUserValue()` from 4 * group on |
| light vector | the direction to the sun of `COgreNextGraphPassData` |
| `custom` | the code that `MATERIAL::CMaterialGraphCustomCode` can read |
| decals | a graph of the domain `decal` is drawn on an object that lies on another one, and `decalPosition` is the position of the object. The decals that OgreNext projects have no shader of their own: `assetcookerOGRENEXT` makes their pictures from the graph |
| parameters, collections | in the parameter buffer; an object takes other values with `COgreNextObjectData::SetParameterOffset()`. `COgreNextGraphMaterials::SetCollectionValue()` sets a collection entry for all materials |
| wind | `speedTreeWind` has the model of `MATERIAL::CMaterialGraphIntrinsics::TreeWind()`, see the README of gucefMATERIAL |
| refused with the name of the node | `custom` with other code, `dynamicParameter` of a group above 3, scene textures with an id above 6 |

The profile of a graph with the model `subsurfaceProfile` is the file `<name>.gupsss.json` that the graph names;
`CGraphMaterialBinding::SetSubsurfaceProfile()` sets it in code. `CMaterialGraphPieceWriter::WriteLayer()` writes a graph as a layer of a terrain: a
block of text that sets `gucefLayer`, of which a shader can have several. The class has what the shader defines for it.

The functions of the nodes in `GucefGraphFunctions_piece_all.any` are those of `GucefMaterialGraph.glsl` of `pluginglueOGRE`. The tests
compare the picture of each op and input with `MATERIAL::CMaterialGraphEvaluator` on OpenGL and Vulkan. The hash `sine` of the Unity noise ops depends on the
precision of the sine of the GPU, so its picture differs from the evaluator; the hash `deterministic` does not.

### Features of whole passes

A class of the type `COgreNextHlmsPassFeature` adds values and textures to the passes, through `GetListener()`. When its shader pieces apply to
all materials, not only to those with an extension, it sets `PassFeaturesProperty` in `SetPassProperties()`. Pieces that add to the
buffer of the pass are in a file that ends with `_piece_all`, because the vertex and the pixel shader declare the same buffer.

## Look

`COgreNextSceneLook` draws a scene with the settings of a `CSceneLookDefinition` (`.guplook`), in a workspace that it makes:

```cpp
look.Create( sceneManager, target, camera, definition, "Looks", problem );
// every frame
look.Update( secondsSinceLastFrame );
```

| Part | What it does |
|---|---|
| exposure | manual, or metered: the average or the percentiles of the histogram of the scene, adapted with the two speeds. The metering is in pixel shaders and reads the scene before the exposure |
| bloom | `COgreNextBloom` with the tint and the threshold of the settings |
| tone mapping | the operator of the settings, the grading as a table on the GPU, the vignette |
| fog | exponential with one or two layers over the height, squared exponential or linear, with the scattering of the sun. It needs the PBS of GUCEF |
| sky | the kinds atmosphere, gradient, sphere, cubemap, equirect and unityProcedural, with stars, the disc of the sun and clouds. It is in render queue 0, behind everything |
| clouds | their shadow is on the light of the sun, and on the sun that the fog and the air scatter |
| aerial perspective | of the kind atmosphere: the light that the air takes and scatters in front of the materials of the PBS |
| light of the sky | reflections and diffuse light from a picture of the sky, or from the cube texture of the definition. The picture is made again when the sun moves or after an interval; a cube texture stays as it is |
| sun, ambient light | the light that the definition names, or the angles of its sky. With an atmosphere the air colours it; `Destroy()` gives the light its own colour back. The ambient light of the definition |
| volumetric fog | a grid along the view with the light of up to `maxLights` lights; those with a shadow map have shafts |
| ambient occlusion, reflections | in the materials: they change the light from around, not that of light sources. A reflection shows the picture of the last frame |
| depth of field, motion blur | passes over the picture |
| antialiasing | a filter on the finished picture that turns the steps of its edges into ramps. `SetAntialiasingStrength()`, 1 at first. A target with several samples for a pixel has none |
| outline | `GetOutline()`: a line around the parts of objects that are behind something, for objects in the render queue `COgreNextOutline::V2Queue` (`V1Queue` for the namespace v1) |
| distortion | `GetScreenWarp()`: up to 16 places of the world with a radius in metres that pull, turn or ripple the picture around them, and a fringe of red and blue towards the edges |
| colour filter | `GetScreenWarp()`: a tint from dark to bright, saturation and contrast, on the whole picture or towards its edges |
| light below the surface | the light of materials with a subsurface profile is blurred with the kernel of the profile |
| light between the surfaces | see below |
| volumes | the settings are blended at the place of the camera. Only parts that need passes of their own make the workspace again |

- Queues from `SetUnexposedQueue()` on (254 at first) are drawn after the tone mapping, without fog.
- The antialiasing, the outline, the distortion and the filter share one pass after the tone mapping. Each has a strength from 0 to 1. Without a strength, a source or
  an object for any of them there is no pass and the picture has every bit of the one without it. The first and the last of them make the workspace again, which takes
  0.1 to 1 ms in a debug build once the shader is there (15 ms on Vulkan the first time); the outline adds the pass of the depth of the scene and two small ones. What is drawn from `SetUnexposedQueue()` on is not changed.
- `COgreNextScreenWarp::GetUndistortedPlace()` gives the place of the scene that a place of the picture shows, for a pointer.
- `Enable()` switches a part off. The look logs which parts of a definition it does not draw: a sky of the kind mesh, and, with the stock
  HLMS, the fog and the screen space effects.
- The tables of the atmosphere, the clouds and the light of the sky are made by pixel shaders and need no compute.
- A look whose sky texture is not in the resource group is drawn without the sky, with a warning in the log.
- When no light casts a shadow, the shadow node of the look is left out of the frame, and the materials take their variant without shadows.
- The programs of the sky are written once in `data/shaders/*.any`, for GLSL, HLSL and Metal, with the words of
  `GucefLanguage_glsl.any`, `GucefLanguage_hlsl.any` and `GucefLanguage_metal.any`. A `.metal` file has the entry point, which gets the
  textures and parameters that such a text names.
- The fog, the shadow of the clouds and the aerial perspective are on materials of the PBS and of the Unlit, also on those that blend: an additive
  surface gets darker with the air, one that multiplies fades out. `COgreNextHlmsUnlit::SetIsInAir()` takes a datablock out. Low level materials have
  programs of their own and no air.

### Light between the surfaces

`COgreNextIndirectLight` makes voxels of the scene, puts the light of the lights into them with one more bounce, and gives it to the materials.
The setting `indirectLighting` of the definition has these values:

| Value | What is drawn |
|---|---|
| `automatic` (the default) | `field` in a scene without baked light when the render system has compute shaders, else nothing |
| `field` | a grid of probes: diffuse light, two textures in the materials |
| `voxel` | cones through the voxels, traced by the materials: diffuse light and reflections, at a higher cost |
| `baked`, `none` | nothing: only the light of the bake, or none |

- `COgreNextSceneBinder` tells the look whether the scene has baked light; other applications call `SetBakedLight()`.
- All materials of the PBS have the light: also skinned Items, the instances of a field and impostors.
- The voxels are made of the opaque Items and instances. Items that come or go and lights that change are followed, and so are
  Items that move: such an Item is taken out while it moves and is there again where it rests, one to two seconds later. `SetFollowItems( false )`
  switches that off. Items of static nodes and changes of materials need `InvalidateIndirectLight()`, which makes the voxels again.
- A skinned Item is in the voxels in the pose that it has when they are made. When it leaves its place it is taken out, until the voxels are
  made again by `InvalidateIndirectLight()`. An impostor is a picture that turns with the camera: the voxels have the
  body of its definition instead, a box of the mean size and colour of the mesh.
- Of the instances of a field the largest 1024 that are not smaller than a voxel are in the voxels (`SetInstanceLimit()`).
- `GetIndirectLight()` has the resolution (128 voxels and 16 probes along a side) and the range round the camera (64).
- The test compares the light of a wall on a floor with the integral over the wall. The probes give 0.77 to 0.96 of it with cells of 7 cm,
  the cones 0.77 near the wall to 1.25 at the far side. A mirror shows the wall with 0.89 of its light.
- What it needs is in the data of the module `OgreNextHlmsPbs`: the folders `VCT`, `Compute/Algorithms/IrradianceFields` and `Hlms/Pbs/Any`.
  Without them the look has a warning in the log and no such light.

## Baked light, instances and light profiles

```cpp
instances.Build( sceneManager, parent, batch, "Scene", problem );      // for each batch of the .gupinst file
baked.Apply( sceneManager, definition, "Scene", problem, &instances, &data );
profiles.Load( "lamp.gupies.json", "Scene", problem );
profiles.Assign( light, "lamp.gupies.json" );
```

- **Lightmaps** are linear: the pages of a kind have one size, and an object has its place in them in its object record, so objects with
  different pages stay in one draw. A lit object has the baked light instead of the ambient light. The mesh needs the texture coordinate set that
  the bake names (1 by default); the log has the objects without it. The encodings of Unreal are refused: their cook has to give linear pages.
- **Specular light of lightmaps**: a page with a dominant direction gives the specular light of a directional light with the light and the direction of
  the texel, the weaker and wider the less of the light comes from one side. `SetDirectionalSpecular()` is its factor, `directionalSpecular` in the file.
- **Occlusion maps of lightmaps**: a sky occlusion map adds the light of the sky along its bent normal times its visibility, for a sky whose light is
  not in the page. An ambient occlusion mask lowers the light that is not baked: ambient light, reflections and the specular light above.
- **Shadow masks** apply to directional lights, the first 8 of a scene, and to spot and point lights. A light that is baked entirely is hidden.
- **Light probes** are sampled into a volume of at most 65536 places, which each pixel without a lightmap reads. Only the first field of a scene is used.
- **Reflection probes** have the projections and the order of `MATERIAL::CReflectionProbeSelector`. Their cubes have one size; a pass has the
  16 that are nearest to the camera.
- `Remove()`, or the destructor, comes before the objects, the lights and the scene manager go.
- **Instances** are static items, which OgreNext merges into instanced draws. A batch of 2048 or more is a `COgreNextInstanceField`, whose cells of
  at most 64 instances are culled and have their level of detail as a whole. `SetFieldThreshold()` changes the number, `KeepItems()` keeps the items of a
  batch, which its places in lightmaps need. The instances fade out before the rendering distance. Instances
  nearer than the minimum distance of the batch are left out, by the shader of the PBS of GUCEF. The wind distance is not used.
- A frame with 50176 visible squares takes 18 ms as items and 11 ms as a field on OpenGL, 14 and 8 ms on Vulkan; with 10000 it takes 3.4 and 2.6 ms, 2.2 and
  1.5 ms. Making them takes 960 ms as items and 46 ms as a field. These are times of a debug build on a GeForce RTX 5080 with the picture read back
  (`TestOgreNextSceneContent.cpp` logs them).
- **Light profiles** apply to spot and point lights, by the angle from the axis and about it.

## Decals

`COgreNextDecals` (`COgreNextHlmsPbs::GetDecals()`) gives a decal of OgreNext the settings that the stock HLMS does not have: order, opacity, fades by angle,
distance, size and time, and what of the surface it changes. Decals without settings are drawn first, as the stock HLMS does. A surface has no decals with
`COgreNextObjectData::FLAG_NO_DECALS`. The material graph of a decal is not run.

## Impostors

`COgreNextImpostorMaterial` draws a `.gupimpostor` atlas on a square that faces the camera, lit by the normals of the atlas, also in shadow maps. A material
file names it: `"gucef" : { "impostor" : "tree_impostor.gupimpostor.json" }`. It is a level of detail of a mesh, or the mesh of an instance batch or field.

## Levels that fade

`COgreNextLevelMeshes` shows an object as one of several meshes, each with its own materials, and fades from one to the next:

- Both levels are drawn within a band around the change, each in the pixels of one part of a fixed pattern: every pixel has exactly one of them. `SetFade()` sets the
  width of the band (a part of the distance) and the shortest time of a fade; with a camera that jumps the level changes at once.
- A `shadowLevel` above 0 casts the shadows of all levels, at any distance: the shadow does not change with them. With 0 the shown level casts, and its shadow fades too.
- `SetSway()` bends the object in the wind of `COgreNextGraphPassData::SetWind()`, by the place in the world alone: all levels bend alike.
- `SplitMesh()` makes the levels inside of a mesh into meshes that share its buffers, so that other models fade as well.
- Items of one level stay in one instanced draw: what differs per object is in its record (`COgreNextObjectDataBuffer`).

Call `Update()` with the camera and the time of the frame before each frame. The shaders in `data` belong to the library of the same build: the record of an object
has the same layout in both, so a pack must have the `data` of the version that it is used with.

## Meshes that change

`COgreNextDynamicMesh` shows a mesh made of arrays, in parts with a material each and with levels of detail, and replaces it without a frame that has neither or half of one:

```cpp
data.Clear( 1, 2 );                                        // COgreNextDynamicMeshData: plain memory, a task can fill it
data.AddVertices( 0, positions, normals, values, count );
data.AddIndices( 0, 0, indices, indexCount );
mesh.Create( sceneManager, "Ground/3", position, true );
mesh.SetDatablock( 0, datablock );
mesh.Build( data );                                        // takes the arrays, sends nothing
queue.Add( mesh );                                         // COgreNextUploadQueue
// every frame
queue.Update();                                            // sends at most SetBudget() bytes, 1 MB at first
if ( mesh.IsReady() ) mesh.Swap();                         // several meshes can be exchanged in one frame
```

- The levels follow the part of the picture that the mesh fills: `SetLevelScreenShares()`, and `GetScreenShare()` for a radius and a distance.
- A vertex has four values from 0 to 1 for its material. It can have an offset too, the way back to its place in another mesh: with
  `COgreNextSurfaceMaterial::SetTransition()` the mesh moves from there with the value of its object record.
- Times of a debug build on a GeForce RTX 5080: a mesh of 1 MB is sent in 1.0 ms (median, single ones take up to 1.8 ms) and one of 2 MB in 2.0 ms; the exchange
  takes less than 0.1 ms. Pieces of 512 KB stay below 1 ms. On Vulkan the first exchanges, and those while another program keeps the GPU busy, take
  several times as long: set a budget of 512 KB where a frame has no room for that.

`COgreNextRegionTexture` is a texture whose picture stays in memory. `Write()` or `GetPixels()` with `MarkChanged()` change it, and the queue sends the squares of 16
texels that changed.

## Surfaces of layers and surfaces that flow

`COgreNextLayeredSurface` and `COgreNextFlowSurface` put their shader text (`data/Hlms/Gucef/Any/GucefLayeredSurface_piece_all.any`, `GucefFlowSurface_piece_all.any`) on a
datablock of the PBS of GUCEF, so lights, shadows, decals, fog and ambient occlusion are those of other materials. Their headers have the values of the vertices and examples.

| Surface | Content |
|---|---|
| layered, ground | up to eight kinds by a map of weights, the layer with the highest texels on top; another layer where it is steep, projected from two sides; variation against repetition |
| layered, wall | strata at heights of the world, a cover where it is flat, streaks below the edge |
| both | a map of what happened to the place (burnt, wet, hot, dusty) and one of its stress with cracks |
| flow, liquid | ripples and streaks that move with the metres per second of a map, foam at banks and obstacles, the colour by the depth, refraction |
| flow, crust | plates that drift with the map, with a glow between them by the temperature |

- `COgreNextLayeredSurface::SetShortForm()` and `SetDetail()` select how many layers a place mixes and whether steep places have two projections; `EnableFeature()` switches the parts of the full form. Each form is a shader of its own.
- Every texture can be missing: its part is a plain value then. The arrays of the layers come from the setting `layerArrays` of `assetcookerOGRENEXT`.
- `SetCode()` adds a piece of shader text with values and a texture of the application.
- The PBS is not changed for other datablocks. The texts exist for GLSL, HLSL and Metal; the HLSL and Metal texts have not been compiled.

## Runtime virtual textures

`COgreNextRuntimeVirtualTexture` keeps the colour, normal, roughness, metalness and height of what lies in a box in texture arrays, seen from above, with
8 levels round the camera. Only texels that come in are drawn. At most 2 boxes are there at once. A datablock reads one after `SetSampling()`.

- The textures have mipmaps (`SetMipCount()`, 4 by default, 1 for none), made for each part that is drawn. A pixel takes the finest level round the
  camera that has a mipmap of its size, with an anisotropic filter.
- The colour is in BC7 and the normal, roughness and metalness are in BC5 (`SetCompressed()`, on by default). The graphics card encodes the parts that
  are drawn. This needs OpenGL 4.3 or Vulkan with those formats (`IsCompressionSupported()`); elsewhere, and for the height, the textures stay
  uncompressed.
- With mipmaps and blocks the levels move in steps of the texels of a block of the smallest mipmap, 32 with the defaults.
- `GetTextureSize()` tells the memory: 4 levels of 1024 texels with height take 48 MB plain, 64 MB with mipmaps and 37 MB with mipmaps in blocks, and
  16, 20 and 24 MB for the textures that the parts are drawn into. The test `TestVirtualTextureCost` logs the times with `GUCEF_TEST_SELECT=performance`.
- A scene sets both per volume with `mips` and `compressed`.

## Threads

The managers of OgreNext take no locks. Code that reaches the render system holds a `COgreNextRenderContextScope`; a thread that
only works on the managers holds a `COgreNextLineLockScope`. Both take the same recursive lock.

## Effects

`CEffectPlayer` plays the visual effects of `SFX::CEffectLibrary` in one scene, `CSpecialEffectPlayer` the special effects that
combine them with audio effects. Their sources, the layers and the object pool are those of `plugins/SHARED/pluginglueOGRE`: this
module compiles them in its own namespace, so both Ogre lines have the same interface and the same behaviour. What the lines do
differently is in the internal class `CEffectLine`, with one source file per line.

| Layer | What it is made of |
|---|---|
| particle, icon | a `ParticleSystem` stepped by `COgreNextParticleStepping`, a `v1::BillboardSet` |
| beam, trail, ground decal | `v1::BillboardChain`, `v1::RibbonTrail`, a quad that is laid on the ground |
| mesh shell | an `Item` with a clone of its materials for the opacity; only the alpha of the colour of the layer is used |
| tint | clones of the PBS and Unlit datablocks of the `Item` of the target, shared by the targets in the same state |
| light | a point light without shadow |
| gas | `COgreNextGasVolume` |

- A light without shadow lights a scene of OgreNext through Forward+ only. The player switches clustered Forward+ on when a library
  with light layers is played in a scene manager that has none; an application that sets up its own Forward+ keeps it.
- The sky of OgreNext is in the render queue group 212 and covers what was drawn before it without depth. Items that blend are drawn
  in the group 214, gas in 216, particles, billboards, chains and trails in 230. The passes of the compositor workspace have to
  include these groups.
- The gas volume and the bloom need GLSL (OpenGL), GLSL for Vulkan, HLSL (Direct3D 11) or Metal and the programs in `data/shaders`, which are
  the data of this module. Without them the gas layer is left out with an error in the log. It is drawn for a perspective camera, and scene
  geometry inside the volume does not cut it off softly.

The definitions of the look, the sky, the baked light and the light profiles are in `gucefMATERIAL`, those of the instance batches and the level
sequences in `gucefSFX`; both lines use them.

## Level sequences

`CLevelSequencePlayer` plays a `CLevelSequenceDefinition` in a scene: animations of the scene manager, camera cuts, tracks of node, light and
camera properties, events, audio, clips, fades and sequences in it. It is a source of `pluginglueOGRE` as well; `CLevelSequenceLine` has what
the two lines do differently.

```cpp
player.Bind( *sceneManager, definition, "" );   // false: GetProblem()
player.Play();
// every frame
player.Update( secondsSinceLastFrame );
```

- Nodes are found by the name of the scene node, cameras also by their own name. `GetUnresolvedNames()` lists what is not in the scene.
- A node that an animation or a transform moves has to be dynamic. A `NodeAnimationTrack` of OgreNext does not read the place of its node:
  whoever makes the animation calls its `setInitialState()`.
- A material track changes a parameter of the graph of a material, an entry of a collection, or a plain value of a datablock (`CDatablockFactors`).

## Cooked scenes

The cooker `assetcookerOGRENEXT` writes what the SceneFormat of OgreNext cannot express in `<stem>.scene.gucef.json` beside
`<stem>.scene.json`. `COgreNextSceneExtras` puts it to use. The application implements `CIOgreNextSceneImporter` with
`Ogre::SceneFormatImporter`, because this library does not link `OgreNextSceneFormat`, and calls:

```cpp
extras.Load( sceneName, group, "SceneFormatImporter" );  // the document, and those of the prefabs that it names
extras.ImportMeshes();                                   // before the scene: the v1 meshes with poses, as v2 meshes
importer.ImportScene( sceneName, group, *sceneManager, *root, *staticRoot, problem );
extras.Apply( *sceneManager, *root, staticRoot, &importer );
// every frame
extras.Update( camera, secondsSinceLastFrame );
// before the scene, the scene manager or the resource group goes
extras.Clear();
```

| Content of the document | What is done |
|---|---|
| `v1Meshes` | imported with `createByImportingV1` under the name that the scene uses |
| `morph` | the weights at rest are set; `GetMorphs()` plays the clips and sets weights |
| `lodMeshes` | `Update()` shows the level that the size on the screen asks for and fades between levels (`COgreNextLevelMeshes`) |
| `instanceBatches`, `prefabScene` | the prefab is imported below each of its nodes |
| `particleSystem` | a system of the template in render queue group 230, which emits when `playOnAwake` says so; the prewarm is on the node (`COgreNextParticleStepping::GetPrewarm()`). The application reads the script `<stem>.particle` before. The systems run on the frame time of OgreNext (`Ogre::ControllerManager`), not on the time given to `Update()` |
| `animations` | an animation of the scene manager per clip and node, `<clip>/<node>`, switched off; below an instance of a prefab the name starts with the name of the instance. The node becomes dynamic. `GetAnimationNames()` lists them, for a `CLevelSequencePlayer` or the application |
| `decal` | the roughness, the metalness and the settings for `COgreNextDecals` of the decals that the scene file made. A scene has them when it is imported with `Ogre::SceneFlags::Decals` and has a clustered Forward+ with decals. Decals in prefabs are not drawn |

User data, cameras, sockets and the environment of the document are left to the application. The user data of the scene names the files for `COgreNextSceneLook`,
`COgreNextBakedLighting` and `CLevelSequencePlayer`.

`COgreNextSceneBinder` does all of this and applies those files too: `Load()` and `ImportMeshes()` before the import, `Apply()` after it, `Update()` every frame,
`Clear()` before the scene goes. Parameter collections, wind, instance batches, baked light, light profiles, sequences, terrains, virtual textures, the look and the warm up
of the shaders are features that are on at first and that `Enable()` switches off. `tools/AssetWorkbenchStageOGRENEXT` uses it.

The terrains of the nodes with the user data `terrain` are made by the factory that `OgreNextPlugin_GucefTerrain` registers in `COgreNextTerrainFactories`.
Without the plugin `GetTerrainProblems()` names the nodes whose terrain is not drawn.

`DestroyResourceGroup()` takes a resource group down with the datablocks and the templates of particle systems that its files made. OgreNext keeps those
when a group goes, and refuses the files when they are loaded again.

What cannot be done is listed in `GetProblems()`. The group must find the names in the document, which start at the folder above the
folder of the pack, and the data store codec for JSON (`dstorepluginJSONPARSER`) must be loaded.
