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
| `CHardwareSkinningSetup` | the bone limit and the shadow casters of the skinning of Ogre |
| `CSkinningLayout`, `CSkinningPaletteTexture`, `CGucefSkinningSubRenderState` | skinning with 5 to 16 influences from a texture of bone matrices |
| `CMaterialGraph...` | material graphs as shader code |
| `CScene...`, `CSky...`, `CAtmosphere...`, `CScreenSpace...`, `CSubsurface...`, `CVolumetricFog...`, `CHdr...` | the look of a scene and its compositors |
| `CTerrain...`, `CGup...`, `CGrass...`, `CInstance...`, `CImpostor...`, `CRuntimeVirtualTexture` | terrain, foliage, instances, impostors |
| `CBakedLighting...`, `CLightProfile...` | baked light, light profiles, reflection probes |
| `CEffect...`, `CSpecialEffectPlayer`, `CGas...`, `CDecal...`, `CLevelSequence...` | effects, gas, decals and sequences |

The sources of the effects (`CEffect...`, `CSpecialEffectPlayer`, `CGasGrid`, `CGasGridSolver`), of the level sequences (`CLevelSequencePlayer` and its events) are also compiled into
`pluginglueOGRENEXT`, in its namespace. `pluginglueOGRE_ogreline.h` selects the namespace and the export macro, and the internal classes
`CEffectLine` and `CLevelSequenceLine` hold what the two lines do differently: a change of these sources has to build and pass its tests for both.

The definitions and the models that need no engine are in `gucefMATERIAL` (look, sky, clouds, exposure, baked light, light profiles) and
`gucefSFX` (effects, foliage, impostors, instance batches, level sequences).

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

## Skinning

- A material asks for the skinning by the GPU with `hardware_skinning <bones> <weights>` in its `rtshader_system` section. Without
  the line, or with more bones than the limit, Ogre skins on the CPU and uploads the vertices every frame.
- One material of an entity that does not skin puts the whole entity on the CPU. Submeshes without bone assignments do not count.
- Morph targets are blended on the CPU and skinned by the GPU.
- Skinned materials without a shadow caster of their own get `GUCEF/SkinnedShadowCaster1` to `4`, which are opaque and cull. A material
  with a cut out texture or both sides has to name a caster with the same `hardware_skinning` line.

`tests/pluginglueOGRE_TestApp` has a benchmark of a generated character with 850 bones and 600 morph targets
(`TestSkinningBenchmark.cpp`). It runs with `GUCEF_TEST_SELECT=performance` and logs the CPU time of a frame per way of skinning.
