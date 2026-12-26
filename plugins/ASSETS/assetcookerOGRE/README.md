# assetcookerOGRE

The plugin of the asset converter (`tools/AssetConverterLib`) that cooks its engine-neutral intermediate for Ogre 1.x. It
registers the cooker `ogre` and an alias of it, the name of its cooked area in an asset store. The rules, names and text formats that it shares with
the cooker for OgreNext are in `assetcookerOGRECOMMON`. It needs no operating system packages of its own.

| Class | Role |
|---|---|
| `COgreCooker` | the cooker: its names, its version, `Cook()` and the build of meshes in memory |
| `CAssetCook` | the cook of one asset |
| `COgreCookEnvironment` | Ogre for a cook, without a window |
| `CMeshCooker`, `CSkeletonCooker` | the `.mesh` and `.skeleton` files |
| `CVertexPacker` | the small vertex types of a mesh |
| `CLodCooker`, `CMeshDeviation` | the levels of detail of a mesh |
| `CMaterialScriptWriter` | the `.material` script for the shader generator (RTSS) |
| `CDotSceneWriter` | the scene and the prefabs as DotScene files |
| `CTerrainCooker`, `CInstanceExpansionCook`, `CRuntimeVirtualTextureCook` | terrain, instance batches, runtime virtual textures |
| `CImpostorCook`, `CImpostorBaker` | impostors |
| `CStaticInstanceCollector` | the static objects of a scene that are drawn as instance batches |

The cooks of material graphs, foliage, the look, the baked light, the reflections and the sequences are in `assetcookerOGRECOMMON`.

The syntax of the scripts is described in `include/assetcookerOGRE_CMaterialScriptWriter.h`, the content of the meshes in
`include/assetcookerOGRE_CMeshCooker.h`.

## Skinning

The settings are those of the cook profile (`CCookProfile` of `AssetConverterLib`).

| Influences of a vertex, after `maxInfluences` | Skinned by | Material variant |
|---|---|---|
| up to 4 | the shader generator of Ogre | `<material>/hwskin=<bones>x<weights>` with a `hardware_skinning` line |
| up to 4, `hardwareSkinning` false | the CPU | none |
| 5 to 16 in a vertex of the mesh | the palette texture of `pluginglueOGRE` | `<material>/skinned=<influences>x<uv sets>` with a `gucef_skinning` line |

- `maxInfluences` removes the weakest influences first; the report has the largest weight that was removed.
- A submesh that uses more bones than `maxBonesPerSubMesh` is split, except with the palette texture. A skeleton can have up to
  1024 bones, a submesh addresses at most 256.
- The bones of a `hardware_skinning` line are rounded up to a multiple of 16, up to the limit of the profile, so that meshes share
  programs. A runtime with a lower limit skins on the CPU.
- The material without a suffix is in the script as well, for meshes without a skin.
- A variant of a masked or two sided material names a shadow caster `<material>/caster`. The others take the caster that
  `CHardwareSkinningSetup` of `pluginglueOGRE` makes.
- Meshes built in memory keep the names of the materials: there is no script for them, so the CPU skins them.

## Vertices and indices

- `packVertices`: normals and tangents become 10 bits per component (8 bytes for 28), texture coordinates from -1 to 1 16 bits
  each (4 bytes for 8). Texture coordinates beyond keep their floats, and so do positions. Meshes with a skeleton or morph targets keep
  the floats of their normals, which the CPU reads when it skins or blends.
- `optimiseIndices`: the triangles of a submesh and of its levels are in the order of the vertex cache, its vertices in the order of
  their first use (`CIndexOrderOptimiser` of `AssetConverterLib`).

## Levels of detail

- `minLod` of the profile, or the MinLod of the LOD settings of an asset, leaves out the first levels. Of a mesh with generated levels the
  reduced level takes the place of the full detail, and the vertices that no level uses are not written. `minLod` of the
  `.meshlod.json` file says how many levels are missing.
- The levels that a source does not have are made by the mesh simplifier of `AssetConverterLib` (`CMeshSimplifier`): it weighs the normals, the texture
  coordinates, the skin and the morph targets beside the surface, keeps seams and the borders between materials closed, and merges the leaf
  cards of foliage into larger ones. `"method": "engine"` in the rules `generator` of the `lod` settings asks for the generator of Ogre instead, and so
  does an option that only that generator has. The weights of the simplifier are in the child `simplifier`.
- The mesh LOD generator of Ogre picks triangles between the vertices of the mesh, by position. A triangle that then has its corners in different
  islands of the texture gets the texture coordinates of the island that fits the surface below it best (`CLevelTextureFitter` of
  `AssetConverterLib`). Corners that have no vertex of that island get one more vertex of the submesh; triangles and levels share them. The
  number of triangles and their places stay those of the generator, and a mesh whose levels lie over no seam keeps its vertices. A coarse
  triangle over many small islands shows one of them, so a texture of fewer, larger islands gives better levels.
- The other rules `generator` of the `lod` settings hold for the mesh LOD generator of Ogre; `minimumSaving` (0.2) leaves out a level of a reduction table that saves
  less than that part of the triangles. They are described in `assetcookerOGRECOMMON_CLodGeneratorSettings.h`.

## Materials

- The wrap mode, UV set, offset, tiling and rotation of every texture are read, also those of the normal map and the metal-roughness
  texture. The occlusion strength, the scale of the normal map and the factors of these textures are folded into derived textures.
- `alphaToCoverage`: masked materials spread their edge over the samples of a target with multisampling. Their mipmaps keep the
  covered area.
- `colour_stage ffp linear` in unlit materials encodes the colour for the target, as the metal roughness stage does. It is an edit
  of the Ogre in `dependencies/Ogre`: another Ogre draws them too dark.
- The colour factor of an unlit material and the emission, also above 1, are values of the pass (`gucef_surface_factor`), so a material track of a sequence
  moves them. Metalness and roughness that are folded into a texture cannot be moved, which is reported.
- A material without a graph gets one from `CMaterialGraphTemplateBuilder` for the clear coat, sheen and specular extensions of glTF, when the asset is
  converted.
- `materialTier` `basic` is for hardware of the OpenGL ES 2.0 class: the base colour, lit per vertex, without highlights, normal map,
  metal-roughness, occlusion, emissive texture or material graph. `reduced` has the materials of `full`.

## Static objects

Nodes that stand still and show the same mesh with the same materials and flags become one instance batch (`.gupinst`) when there
are at least `staticInstanceMinimum` of them (cook setting, 8). 0 turns this off. A tree is always in a batch, however few there
are: the batch fades between the cards, the cluster cards and the impostor, bends them alike in the wind and casts one shadow for all
levels, which an entity of Ogre cannot.

- The nodes stay in the scene file, without their entities: code that looks for an entity by name does not find it.
- `CSceneLoaderHooks` of `pluginglueOGRE` makes the batches, or entities where the hardware has no instancing. The scene loader of
  Ogre alone does not show them.
- Not collected: animated and skinned objects, scenes with impostors, sequences or baked light, scenes with more than 4 lights that
  are not directional, and the material tier `basic`.

## Textures

| Texture | Formats of `desktop` | Read by |
|---|---|---|
| colour | BC7 | a texture unit with `gamma` |
| normal map | BC5 | the normal map stage with `two_channel true` |
| metal-roughness | BC7, because the stage reads two of its channels | the `metal_roughness` stage |

- A cube texture is one `.cube.dds` file with its six faces when the format is one of DDS, else six files in the format of its usage.
- The other presets have the formats of the table in `tools/AssetConverterLib/README.md`. Names end in what the texture was made
  for, such as `.opacity.dds` or `.normal.dds`.
- The roughness of a material with a normal map has the relief that the smaller levels of the map lose. The two have to share UV set, transform
  and wrap modes. A material without a metal-roughness texture gets one when the relief is worth it, unless a sequence moves its factors.
  The surface slices of terrain layers have the relief of the normals of the layer.
- `tests/assetcookerOGRE_TestApp` draws the textures of every preset and compares them with the pictures. A desktop driver often
  has no ASTC in OpenGL. The software renderer of Mesa has it: `__EGL_VENDOR_LIBRARY_FILENAMES=<path of 50_mesa.json>
  LIBGL_ALWAYS_SOFTWARE=1`. `GUCEF_TEST_OGRE_GLES2=1` draws with OpenGL ES, when the plugin `OgreRenderSystem_GLES2` is beside the
  others.

## Limits

- Vertex colours tint the material only when the canonical mesh says that they belong to the base colour (`coloursAreBaseColour`, as for
  glTF): the submesh uses the variant `<material>/vertexColour`. Other colours are in the mesh (`VES_DIFFUSE`) for material graphs.
  A material that replaces the one of such a submesh gets the tint from `CSubMeshMaterials` of `pluginglueOGRE`, unless it has a graph.
- Morph targets carry positions and normals, no tangents.
- A normal map in a format with two channels (BC5) needs `two_channel true` on its `normal_map` line, which is an edit of the Ogre in
  `dependencies/Ogre`: another Ogre draws such a material without its relief. The `web` preset has normals in BC3 with x
  in the alpha channel, which has 8 bits.
- The layers of a terrain are pictures with compressed copies of one size beside them (`terrainLayerSlices`, on), which the runtime
  prefers. The blend maps of a terrain and the textures of looks are pictures.
- Lightmaps, reflection cubes and sky cubes of floating point faces have the `hdr` format of the profile: BC6H with the desktop
  preset, R11G11B10F or RGBA16F. Light with negative colours or an alpha is RGBA16F, and so is light whose size is no multiple of 4
  where the profile has BC6H. Lightmaps have no mipmaps. Their direction, sky occlusion and ambient occlusion maps keep their size.
- The atlases of impostors have the block formats of the profile and mipmaps down to frames of 16 texels.
- A tinted submesh has no clear coat, sheen and specular extension: its material keeps the lighting stage that multiplies the vertex colours.
