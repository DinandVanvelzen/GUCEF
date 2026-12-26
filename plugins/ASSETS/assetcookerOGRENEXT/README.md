# assetcookerOGRENEXT

The plugin of the asset converter (`tools/AssetConverterLib`) that cooks its engine-neutral intermediate for OgreNext. It
registers the cooker `ogrenext` and the alias `gucef-ogrenext`, the name of the cooked area of this cooker in an asset store.

For an asset it writes, in the folder of the asset:

| File | Content |
|---|---|
| `<mesh>.mesh`, `<skin>.skeleton` | meshes and skeletons with their clips: v2 meshes with their levels of detail, v1 meshes for those with morph targets |
| `<stem>.material.json` | the datablocks of the materials and particle systems |
| `<stem>.particle` | particle system templates, for `OgreNextPlugin_ParticleFX` and `OgreNextPlugin_GucefParticleFX` |
| `<stem>.gupvfx`, `<stem>.gupsfx`, audio files | the effect of the particle systems and gas, and the sounds (`gucefSFX`, `gucefAUDIO`) |
| `<stem>.scene.json` | the scene and one per prefab, in the SceneFormat of OgreNext |
| `<stem>.scene.gucef.json` | what SceneFormat cannot express: node clips, particle systems, morph targets, levels that are meshes of their own, user data, cameras, the surface values of decals, sockets, environment, runtime virtual texture volumes, and the names of the files below |
| `<material>.gupmatgraph.<codec>`, `<collection>.gupmpc.<codec>`, `<profile>.gupsss.<codec>` | material graphs with their parameter collections and subsurface profiles |
| `<stem>.guplook.<codec>` | the look, the sky and the look volumes |
| `<stem>.gupbake.<codec>`, `<stem>.gupprobes`, `<stem>.lightmap<n>.dds`, `.lightmapdirection<n>.dds`, `.shadowmask<n>.dds`, `.skyocclusion<n>.dds`, `.aomask<n>.dds`, `<stem>.probe<n>.dds` | the baked light: bindings and probes, lightmap pages, reflection probes |
| `<stem>.<sequence>.gupseq.<codec>` | level sequences |
| `<mesh>_impostor.gupimpostor.<codec>`, `<mesh>_impostor.mesh`, `<mesh>_impostor.material.json`, `<mesh>_impostor_albedo.dds`, `<mesh>_impostor_normal.dds` | the impostor of a mesh, by the rules `impostor` of the `lod` settings (off by default) |
| `<stem>.gupfoliage.<codec>`, `<stem>.gupinst` | foliage and grass types with the wind of the materials, instance batches |
| `<stem>.decalcolours.oitd`, `.decalnormals.oitd`, `.decalemission.oitd` | the array textures of the decals |
| `<stem>.<set>.layercolours.oitd`, `.layernormals.oitd`, `.layersurfaces.oitd` | array textures with a material in each slice, by the setting `layerArrays` |
| `<stem>.collision.json`, `.collision.bin` | the colliders |
| `<name>.<kind>.<codec>`, `.gupies`, `.guprig`, `.gupcloth`, `.guphair` | data objects, light profiles, rig logic, cloth and hair: the files of `assetcookerOGRECOMMON`, which the cooker for Ogre 1.x writes too. The nodes name them in their user data, as for the wind sources |

The codec of the data files is the setting `dataCodec`, `json` by default. The setting `instanceBatchOutput` says what becomes of instance batches and foliage:
`expanded` (the default) makes them objects of the scene, `batches` writes `<stem>.gupinst` for `COgreNextInstanceBuilder`, `both` does both.

Instances in the scene are nodes `<stem>/<batch>/<index>` with an item each below the node of their
batch, with the material overrides, the shadow casting and the rendering distance of the batch; OgreNext draws items of one mesh
and datablock instanced. Instances of a prefab have no item: `instanceBatches` of `.scene.gucef.json` names their nodes and
the prefab's scene file.

`COgreNextSceneExtras` of `pluginglueOGRENEXT` applies `v1Meshes`, `morph`, `lodMeshes`, `instanceBatches`, `animations` and `decal` in an application that
loads the scene; its README has the calls. The user data of the scene names the files of the look (`sceneLook`), the baked light
(`sceneBakedLighting`) and the sequences (`sequences`, joined by `;`).

Scripts, meshes and scenes name each other by resource names below the folder above the folder of the pack, which is the root of
the resource location that loads them.

Terrains are cooked by the terrain cooker of `assetcookerOGRE`, whose source is compiled for this line: a `.gupterrain.json` definition with its heights,
weights, holes and layer pictures, which the user data `terrain` of the node names. `OgreNextPlugin_GucefTerrain` draws it. A page keeps the 8 layers with the
most weight (`terrainMaxLayers` for less); pictures of the colour of a whole page are not made.

Not cooked, and reported as skipped: particles whose mesh has morph targets. The hysteresis of LOD levels and the distance from
which instances are drawn are not made either.

| Class | Role |
|---|---|
| `COgreNextCooker` | the cooker: its names, its version and `Cook()` |
| `CAssetCook` | the cook of one asset |
| `CSceneFormatWriter`, `CSceneExtrasWriter` | the scene file and the document beside it |
| `COgreNextCookEnvironment` | OgreNext for a cook, without a window and without a graphics driver |
| `CSkeletonCooker` | a skin with its clips as a `.skeleton` file (v1, the format OgreNext has for skeletons) |
| `CMeshCooker` | a mesh as a `.mesh` file: built as a v1 mesh (`CV1MeshBuilder`) that OgreNext imports to v2 |
| `CLodCooker` | levels of detail generated with the `MeshLodGenerator` of OgreNext |
| `CAuthoredLodMesh` | a mesh with its authored levels in it, as index buffers of the same submeshes |
| `CVertexPacker` | the small vertex types of a v2 mesh |
| `CLodStrategyScope` | the LOD strategy of a cook, restored afterwards |
| `CInMemoryBuilder` | the meshes, skeletons and datablocks of `BuildInMemory()` |
| `CMaterialPlan`, `CMaterialPlanTable` | the kind of datablock of each material, its textures and the UV sets its meshes have; meshes and materials both follow it |
| `CMaterialGraphSet`, `CMaterialGraphFacts`, `CMaterialGraphChecker` | the cooked graphs of a scene, what they ask of the meshes, and which graphs the PBS draws |
| `CLinearLightmapCook` | the lightmap pages as linear light of one size |
| `CImpostorCook` | the impostor of a mesh with a material for `COgreNextImpostorMaterial`; the rules and the atlases are those of `assetcookerOGRECOMMON` |
| `CDecalGraph` | the graph of the material of a decal, run on the CPU for the points of its picture |
| `CDecalArrayCook` | the array textures of the decals and the slices and values of each decal |
| `CLayerArrayCook` | the array textures of the layers of a surface |
| `CMaterialDetailMaps` | the detail maps of the extension `GUCEF_materials_detail` |
| `CHlmsMaterialWriter` | the materials of an asset as an HLMS document (`.material.json`) |
| `CHlmsBlockTable` | the samplers, macroblocks and blendblocks of a document, each written once |
| `CMaterialTextureDeriver` | the textures that a datablock needs and the asset does not have: one channel of another texture, premultiplied colours |
| `CCookedFileBuffer` | a file that a serializer of OgreNext writes in memory, stored in the VFS as a whole |

## The cook environment

- An OgreNext Root of the process is used as it is. Without one, the environment makes a Root through `pluginglueOGRENEXT` with
  the NULL render system, and `Cook()` takes it down when it is done.
- The meshes of a cook use the buffer managers of the environment, not those of the render system. Their buffers are in
  memory, so a cook makes no graphics call, also in an application that draws windows with OgreNext.
- The managers of OgreNext take no locks. Work on them is done under the line lock of `pluginglueOGRENEXT`
  (`COgreNextLineLockScope`), which the frames of OgreNext windows hold as well.

## Scenes

- The first scene node is the root of the scene that `Ogre::SceneFormatImporter` imports into; the node names are unique in a file.
- Numbers have a decimal point or an exponent: the importer reads others as no float.
- The PBS divides the light by 0.5 plus the quadratic attenuation times the squared distance. Point and spot lights have a large
  quadratic factor with the power scale multiplied by it, which is an inverse square falloff.

## Decals

OgreNext draws all decals of a scene from three array textures of one size per array. A decal is a child node `<node>.decal` of its node
in the scene file, because it projects along its Y axis.

| Property of a decal | Cooked as |
|---|---|
| base colour, opacity | a slice of `.decalcolours.oitd`, RGBA8 sRGB, with the opacity in the alpha |
| normal | a slice of `.decalnormals.oitd`, RG8 with a sign |
| emission | a slice of `.decalemission.oitd`, the format of the profile for light: BC6H, R11G11B10F or RGBA16F |
| rectangle of the texture | resampled into the slice |
| sort order | `decal` of `.scene.gucef.json`, and one of the five render queues 0 to 4 by rank, which is all that the stock HLMS has |
| roughness, metalness, what the decal changes, whether it multiplies the colour below it, the fades by angle, distance, size and time, translucent surfaces | `decal` of `.scene.gucef.json`, for `COgreNextDecals` of `pluginglueOGRENEXT`. The stock HLMS shows the plain decal |
| surfaces without decals | `receivesDecals` in the `userData` of the node |
| a material graph | run when the scene is cooked, into the slices of the decal, once for each node when it reads the place of the decal: the world position is that of the middle of the box, and inputs that change while the application runs have one value, which is reported. The roughness and the metalness are their means. A graph that cannot be run is reported, and the plain values of the material are used |
| layer masks, occlusion | reported: the objects of a scene do not tell their layers |

- A slice has at most 1024 x 1024 texels, or the texture size of the profile. Decals that look the same share a slice. The colours and
  normals are not block compressed.
- The files are in the format OITD of OgreNext: its DDS reader takes no arrays.
- An application imports the scene with `Ogre::SceneFlags::Decals` and has a clustered Forward+ with room for decals
  (`SceneManager::setForwardClustered`).

## Layers

The setting `layerArrays` makes three array textures of materials of the asset, for `COgreNextLayeredSurface` of `pluginglueOGRENEXT`:

```json
"layerArrays" : [ { "name" : "ground", "size" : 1024, "layers" : [ { "material" : "Gravel", "porosity" : 0.6 }, { "material" : "Rock", "isWall" : true } ] } ]
```

| Array | Content | Format with the desktop preset |
|---|---|---|
| colours | base colour in sRGB, height in alpha | BC7 |
| normals | x and y along the columns and the rows of the slice | BC5 |
| surfaces | roughness, occlusion, porosity, emission as a part of 1 | BC7 |

- The slice of a material is its place in the list. All slices have one size, a power of two of at most 4096, `size` and the texture size of the profile.
- The height is that of the extension `GUCEF_terrain_layer` of the material (`heightTexture` with `heightChannel`, or `heightConstant`), as for the terrain of Ogre 1.x.
- The mipmaps widen the roughness by the variation of the normals that a texel covers, so distant relief does not glitter. The amount is that of
  `IMAGE::CNormalVariance`, as for the roughness textures of materials.
- `isWall` turns the rows, because a wall has the rows of its layers going up and the ground along +Z.
- Profiles with formats of KTX files, and converters without the compressors, get RGBA8 and RG8, with a report. The metalness of a layer is a value of the surface.

- The setting is a rule of the pack manifest. It is an error in a run without a cooker that makes the arrays (the target `ogre` alone), in a preset or an
  override of an asset, and when it is no list or an empty one. A run that leaves the target `ogrenext` of the manifest out reports that the arrays are not made.

## Baked light

- `COgreNextBakedLighting` reads linear light. The pages are written so, in the format of the profile for light: BC6H with the desktop preset, else
  R11G11B10F or RGBA16F, and RGBA8 for directions and shadow masks. BC6H pages are extended to a multiple of 4 texels. All pages of a kind have one size, as they are the slices of one array; smaller pages are extended.
- The coefficient pages of Unreal are decoded with the coefficients of each binding, and its shadow maps with the penumbra of the binding.
- The sky occlusion map and the ambient occlusion mask of a page of light are RGBA8 with the size of the light.
- Instances that are nodes of the scene have no place in a lightmap: `instanceBatchOutput` `batches` or `both` keeps their light.

## Sequences and node clips

- An animation of a node has the name `<clip>/<node>`, which the sequences use. `COgreNextSceneExtras` makes these animations.
- A track of a plain value of a material (base colour, emission, metalness, roughness) names the datablock that holds the value, with the strength
  of the emission in it. A value that is in a texture or in a graph cannot be moved and is reported.
- Tracks, cuts and events of a node that is not in the scene are left out with a report.

## Skeletons and meshes

- OgreNext caches skeleton definitions by name only. `CMeshCooker` takes the definition of its skeleton out of the cache, so
  two assets of one cook can have skeletons with the same name.
- A vertex has at most 4 influences, the strongest ones. A submesh has at most 255 bones, because the v2 file counts them
  in 8 bits: a submesh with more is split by bone subsets. A skeleton can have up to 1024 bones
  (`OGRE_MAX_SKELETON_BONES`, see `dependencies/OgreNext/LOCAL_PATCHES.md`).
- The vertex masks of a submesh are in `VES_SPECULAR`, its colours in `VES_DIFFUSE`.
- The PBS and the Unlit throw for a mesh without the UV sets that the datablock reads, and the PBS for a normal map without
  tangents. The mesh gets what its material needs.

## Vertices and indices

The settings are those of the cook profile (`CCookProfile` of `AssetConverterLib`).

- `packVertices`: a normal and a tangent become a QTangent (8 bytes for 28), texture coordinates from -1 to 1 16 bits each (4 bytes for 8), bone
  weights 16 bits each. Texture coordinates beyond keep their floats, and so do positions. A mesh without tangents keeps its
  normals. The v1 files of meshes with morph targets are not packed.
- `optimiseIndices`: the triangles of a submesh and of its levels are in the order of the vertex cache, its vertices in the order of
  their first use (`CIndexOrderOptimiser` of `AssetConverterLib`).

## Levels of detail

- `CAssetLodPlan` of `assetcookerOGRECOMMON` decides where the levels of a mesh come from, for both Ogre lines alike. The levels
  use the strategy `screen_ratio_pixel_count`, so a level changes at the same height on the screen in both.
- A v2 mesh has its levels as index buffers of its submeshes. Authored levels are merged into one mesh that way
  (`CAuthoredLodMesh`). Levels that cannot be merged stay meshes of their own, listed in `lodMeshes` of `.scene.gucef.json`.
- An authored level whose node stands elsewhere than that of the first level is moved, turned and scaled into its place. A skinned level stays, as
  its bones place it.
- An authored level without a stated switch height gets one from its deviation from the first level.
- A tree has the card mesh, the cluster cards that the post-processor `FoliageLevels` of `AssetConverterLib` makes, and an impostor: meshes of their own with a
  material each, in `lodMeshes` of `.scene.gucef.json`. `shadowLevel` beside them is the first level that casts shadows and `sway` the way of the top in the wind. The cook
  setting `impostor` with `"enabled": false` leaves the impostor out; other meshes get one only when the setting asks for it.
- The levels that a source does not have are made by the mesh simplifier of `AssetConverterLib` (`CMeshSimplifier`): it weighs the normals, the texture
  coordinates, the skin and the morph targets beside the surface, keeps seams and the borders between materials closed, and gives the leaf
  cards of foliage fewer triangles within their outline. `"method": "engine"` in the rules `generator` of the `lod` settings asks for the generator of OgreNext instead, and so
  does an option that only that generator has. The weights of the simplifier are in the child `simplifier`.
- The other rules `generator` of the `lod` settings hold for the generator of OgreNext, except `preventHoles` and `preventBreakingLines`, which that of OgreNext
  does not have.
- The generator of OgreNext picks triangles between the vertices of the mesh, by position. A triangle that then has its corners in different islands of the
  texture gets the texture coordinates of the island that fits the surface below it best (`CLevelTextureFitter` of `AssetConverterLib`).
  Corners that have no vertex of that island get one more vertex of the mesh; triangles and levels share them. The number of
  triangles and their places stay those of the generator, and a mesh whose levels lie over no seam keeps its vertices. A coarse triangle over many
  small islands shows one of them, so a texture of fewer, larger islands gives better levels.
- `minLod` of the profile leaves out the first levels. Of a mesh with generated levels the reduced level takes the place of the full detail, and the
  vertices that no level uses are not written.
- An application has the strategy as its default before it loads the meshes: `pluginglueOGRENEXT` sets it.

## Morph targets

- A v2 mesh file has no place for poses. A mesh with morph targets is a v1 file, listed in `v1Meshes` of `.scene.gucef.json`.
  The application loads it with `v1::MeshManager` and makes the mesh of the items with
  `MeshManager::createByImportingV1()`, under the name that the scene file uses, before it imports the scene.
- A submesh has at most 16 poses. The targets after those are reported and have no effect.
- OgreNext leaves out offsets of a pose that are shorter than about a millimetre.
- The weights at rest and the clips of the weights are in `morph` of `.scene.gucef.json`.

## Build in memory

- `BuildInMemory()` makes the objects in the OgreNext of the process, in the buffers of its render system, and
  `ReleaseInMemory()` removes them. The entries of the meshes have `meshApi` `v2`: they are shown with an `Item`. The cooker
  for Ogre 1.x writes `v1`.
- The meshes have their first level of detail only, or the authored levels of the source with the option `levels`. Levels that
  cannot be in one mesh are left out, which the report says; none are generated.
- A material without a name in the options gets a datablock. It has textures when the options have `textureRoot` (a VFS folder to
  write to) and `textureGroup` (a resource group that has the folder as a location). The textures are pictures of at most 2048
  pixels, not block compressed. Without the two options the datablock has the factors of the material only.

## Materials

| Material | Datablock |
|---|---|
| lit | PBS, metallic workflow; the specular workflow for a dielectric with another reflectance (`KHR_materials_ior`, `KHR_materials_specular`) |
| unlit, decals that multiply or add | Unlit |
| unlit on a skinned mesh | PBS that only emits, because the Unlit has no skinning |
| hidden faces | PBS that writes no colour and no depth |

- The PBS reads roughness and metalness from the red channel of a texture each: they are derived from the metal-roughness
  texture of glTF. A channel that is the same everywhere becomes the value of the material, without a texture.
- The PBS has no transform for its texture coordinates (except those of detail maps): it is applied to the UV sets of the
  mesh, with an extra set for a second transform of the same coordinates. The Unlit has a matrix for it.
- The PBS of OgreNext has no slot for an occlusion texture. A datablock carries it in `detail_diffuse3` with a weight of 0, and its strength in
  the offset of that slot. `COgreNextHlmsPbs` of `pluginglueOGRENEXT` applies it to the light of the environment; the stock PBS draws the
  material without it. An occlusion strength above 1 is 1.
- A material with a graph is a PBS datablock with the member `gucef`, which names the graph file and the values of its parameters.
  `COgreNextHlmsPbs` makes the shader when the material is loaded. A graph that it cannot draw is reported with the reason, and the datablock
  has the plain values of the material.
- A mesh gets the UV sets, the tangents and the colours that the graphs of its materials read.
- The vertex colours that belong to the base colour (`CAssetSubMesh::coloursAreBaseColour`) are in the mesh, where the HLMS of GUCEF
  multiplies them in. Other colours are in it when a material graph reads them, and left out with an entry in the report when none does.
- A material without a graph whose extensions the datablock cannot hold (textures of the clear coat, of the sheen and of the specular extension, refraction
  of a transmission) gets a graph from `CMaterialGraphTemplateBuilder`, when the asset is converted. What neither has is in the report.
- `alphaToCoverage`: masked materials spread their edge over the samples of a target with multisampling.
- The members of a document are sorted by name, so the same materials give the same bytes.

## Textures

- The roughness of a material with a normal map is a texture with the relief that the smaller levels of the map lose. The roughness factor is in
  its texels and the datablock has 1; a track of the factor is scaled for that. The two maps have to share UV set and wrap modes.
- `desktop` writes BC7 for colours, BC5 for normals and BC4 for masks: the datablock reads one channel of a mask.
- The PBS reads a BC3 normal map as one with x in alpha, and BC1 has too few bits for normals: a profile with these has BC5
  normals here, and BC4 for masks in BC1 (`CMaterialTextureDeriver::AdaptFormats()`).
- A cube texture is one `.cube.dds` file with its six faces when the format is one of DDS, else six PNG files: OgreNext does not look for the faces of a
  DDS or KTX file.
- The sky texture of an environment is cooked like any texture and named by `environment.skyTextureFiles` of the scene's
  `.scene.gucef.json` (one file, also for a cube in one, or the six faces of a cube). The application shows it, as it does the rest of the environment:
  `SceneManager::setSky()` takes an equirectangular picture as it is and needs a cube texture assembled from the faces.
- OgreNext samples the textures of the colour slots as sRGB, also those of KTX files, which name the linear format.
- `tests/assetcookerOGRENEXT_TestApp` draws the textures of every preset with OpenGL and no display, and compares them with the
  pictures. ASTC needs a driver that has it, such as the software renderer of Mesa.

The PBS normalises normal and tangent per pixel, so the cooker answers true to `UsesNormalisedTangentFrame()` and takes the `normalisedNormalTexture` of a material that has one: normal maps that `TransferSurface` bakes for this
cooker have to be made for that frame.

## Relation to the other modules

- `assetcookerOGRE` is the cooker for Ogre 1.x. The two write different formats, each the best its engine takes; equal output
  is not a goal. Both plugins load in one process.
- `assetcookerOGRECOMMON` holds the names and plans that both cookers use, `AssetConverterLib` what every cooker can use.
- Meshes and skeletons are written with `CIOAccessToOgreDataStream` of `pluginglueOGRECOMMON` over a `CDynamicBufferAccess`.

## Rules

- The module is compiled with the define `Ogre=OgreNext`. No identifier of its own is the bare word `Ogre`.
- `COgreNextCooker::Version` is part of the cache key: raise it when the files for the same intermediate change.
