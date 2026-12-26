# pluginglueOGRE

Support library of the Ogre 1.x plugin set (`OgrePlugin_GucefVFS`, `OgreCodec_GucefIMAGE`, the GUI drivers, `animpluginOGRE`,
`assetcookerOGRE`) and of applications that draw with Ogre 1.x. It has no third party dependency besides the modules of
`dependencies/Ogre`, and needs no operating system packages of its own; those of a render system are in the documentation of that module.

| Classes | Role |
|---|---|
| `COgreGlobal` | access to the parts below |
| `COgreRootSetup` | makes the Root without files of its own, selects the render system, declares the resource groups, starts the shader generator |
| `COgrePluginManager`, `COgrePluginAdapter`, `COgreLogAdapter` | Ogre plugins from the bootstrap configuration, the Ogre log in the GUCEF logs |
| `COgreTaskWorkQueue` and the other work queue classes | the background work of Ogre on GUCEF thread pools |
| `COgreShaderExtensions`, `C...SubRenderState` | the stages that this library adds to the shader generator |
| `COgreShaderTechniqueResolver`, `COgreShaderGeneratorSceneTracker` | techniques with generated shaders for every material and scene |
| `CVertexColourSubRenderState` | the colours of the vertices times the base colour, in linear light: the line `gucef_vertex_colour on` or `alpha` |
| `CSurfaceFactorSubRenderState` | the diffuse colour of the pass times the colour of an unlit surface: the line `gucef_surface_factor on`. With `emissive <texture unit>` the emissive colour of the pass times that unit, also above 1 |
| `CTwoSidedSubRenderState` | the back of a surface with the metal roughness lighting lit from its own side: the line `gucef_two_sided on` beside `lighting_stage metal_roughness` |
| `CMaterialFactors` | the plain values of a material (base colour, emission, metalness, roughness) by name, for the tracks of a sequence |
| `CSubMeshMaterials` | gives a material that replaces that of a submesh what belongs to its vertices: their colours and the skinning |
| `CSceneWarmUp` | draws a scene once with all of its objects, so the programs are made while it loads |
| `CHardwareSkinningSetup` | the bone limit and the shadow casters of the skinning of Ogre |
| `CSkinningLayout`, `CSkinningPaletteTexture`, `CGucefSkinningSubRenderState` | skinning with 5 to 16 influences from a texture of bone matrices |
| `CMaterialGraph...` | material graphs as shader code |
| `CScene...`, `CSky...`, `CAtmosphere...`, `CScreenSpace...`, `CSubsurface...`, `CVolumetricFog...`, `CHdr...` | the look of a scene and its compositors |
| `CTerrain...`, `CGup...`, `CGrass...`, `CInstance...`, `CImpostor...`, `CRuntimeVirtualTexture` | terrain, foliage, instances, impostors |
| `CBakedLighting...`, `CLightProfile...` | baked light, light profiles, reflection probes |
| `CEffect...`, `CSpecialEffectPlayer`, `CGas...`, `CDecal...`, `CLevelSequence...` | effects, gas, decals and sequences |

Lightmaps: a page with a dominant direction (Unreal, or a direction map) also gives specular light with the metal roughness lighting, that of a
directional light with the light and the direction of the texel; `directionalSpecular` of the `.gupbake` file is its factor. A sky occlusion map adds the light
of the sky along its bent normal, and an ambient occlusion mask lowers the reflections and that specular light.

The sources of the effects (`CEffect...`, `CSpecialEffectPlayer`, `CGasGrid`, `CGasGridSolver`), of the level sequences (`CLevelSequencePlayer` and its events) are also compiled into
`pluginglueOGRENEXT`, in its namespace. `pluginglueOGRE_ogreline.h` selects the namespace and the export macro, and the internal classes
`CEffectLine` and `CLevelSequenceLine` hold what the two lines do differently: a change of these sources has to build and pass its tests for both.

The definitions and the models that need no engine are in `gucefMATERIAL` (look, sky, clouds, exposure, baked light, light profiles) and
`gucefSFX` (effects, foliage, impostors, instance batches, level sequences).

Material graphs: `CMaterialGraphCompiler` says which nodes a program can have. The sun, the exposure and the light vector are those of the scene look
(`CHeightFogSubRenderState::SetSharedSun()`); `dynamicParameter` is the custom parameter `CTransformSubRenderState::DynamicParameterIndex` + group of the
renderable; array textures need `GucefMaterialGraphArray.glsl` and a render system that has them. A graph of the domain `decal` is the surface of a
`CDecalObject`. The scene textures are the colour, the depth, the normal and the ambient occlusion of the opaque scene; those of the values of its materials are
refused, because no pass keeps them. Passes that multiply what is behind them have no exposure and no fog.

`CSceneLoaderHooks::ApplyScene()` can be called before the scene was drawn for the first time. Ogre keeps the templates of particle systems when a resource
group is destroyed: `ParticleSystemManager::removeTemplatesByResourceGroup()` removes them, without it the scripts are refused when they are loaded again.

Runtime virtual textures: `CRuntimeVirtualTexture` has mipmaps (`SetMipCount()`, 4 by default; `mips=` in the user data `rvt` of a scene), so a level
that is finer than the pixels shows its mean and does not flicker. A level is then drawn into textures of its own and copied into the atlas. The Vulkan render
system has no copy on the graphics card and gets no mipmaps. The atlases are not compressed on any render system of Ogre 1.x, as none copies a
render target into compressed blocks; `pluginglueOGRENEXT` does that.

## Configuration

`COgreRootSetup` reads the section `Ogre` of the global configuration. All settings are listed in
`include/pluginglueOGRE_COgreRootSetup.h`; these decide on skinning and filtering:

| Setting | Default | Meaning |
|---|---|---|
| `hardwareSkinning` | `true` | materials with a `hardware_skinning` line are skinned by the GPU; `false`: by the CPU |
| `hardwareSkinningBones` | `0` | the most bones of such a material; 0 takes what the constants of the render system hold, 256 at most |
| `normalisedBlendWeights` | `true` | the blend weights that Ogre compiles are 4 bytes per vertex instead of 4 floats |
| `textureFiltering` | `Anisotropic` | the filter of texture units that set none: `Anisotropic`, `Trilinear`, `Bilinear` or `None` |
| `textureAnisotropy` | `8`, `2` on phones | the samples of `Anisotropic` |
| `programCache` | `true` | the compiled programs of the graphics driver are kept beside the shader cache and loaded at the next start; another driver, GPU or Ogre discards them |

## Shaders of full screen passes

A program file that has its own `main` starts with `OGRE_NATIVE_GLSL_VERSION_DIRECTIVE`, and what the vertex program hands over has the same
name in the fragment program: OpenGL ES links the two by name and only when both have the same version, and version 1.00 of its language
has no volume textures and no function that reads a level. The look of a scene therefore needs OpenGL ES 3. Fragment programs that calculate with
distances ask for `precision highp float` there.

## Trees and levels that fade

An instance batch (`CInstancedCellRenderable`, made by `CInstanceBatchBuilder`) draws a tree as its card mesh, its cluster cards or its impostor, each with its own material:

- Within a band around the change both levels are drawn, each in the pixels of its part of a fixed pattern (`SetLodDitherBand()`): every pixel has exactly one of
  them. Meshes with levels of their own have the band `DefaultLevelMeshDitherBand`; other batches change at once unless the band is set. The fade follows the distance only: it
  has no shortest time.
- One level casts the shadows of all (`GetShadowLevel()`), so the shadow does not change with the levels.
- `sway` of the sub render state of the transform bends all levels alike in the wind.

## Skinning

- A material asks for the skinning by the GPU with `hardware_skinning <bones> <weights>` in its `rtshader_system` section. Without
  the line, or with more bones than the limit, Ogre skins on the CPU and uploads the vertices every frame.
- One material of an entity that does not skin puts the whole entity on the CPU. Submeshes without bone assignments do not count.
- Morph targets are blended on the CPU and skinned by the GPU.
- Skinned materials without a shadow caster of their own get `GUCEF/SkinnedShadowCaster1` to `4`, which are opaque and cull. A material
  with a cut out texture or both sides has to name a caster with the same `hardware_skinning` line.

`tests/pluginglueOGRE_TestApp` has a benchmark of a generated character with 850 bones and 600 morph targets
(`TestSkinningBenchmark.cpp`). It runs with `GUCEF_TEST_SELECT=performance` and logs the CPU time of a frame per way of skinning.
