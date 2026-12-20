# AssetConverterLib

The asset converter as a library: it reads source assets into a neutral scene, normalises them, writes the engine-neutral intermediate
(glTF with a sidecar) and has it cooked for each engine. Importers, exporters and cookers are plugins (`plugins/ASSETS`) that
register in `CAssetPluginRegistry`. The command line tool is `tools/AssetConverter`. The library needs no operating system packages.

| Classes | Role |
|---|---|
| `CAssetConverterGlobal`, `CAssetPluginRegistry`, `CAssetConverterApp` | the global of the library, the registered plugins, the command line |
| `CAssetPackManifest`, `CAssetPreset`, `CPluginStackEntry` | the document of a pack: its files, rules, plugins and cook profiles |
| `CAssetPipeline`, `CAssetConversionJob`, `CAssetPackPlan` | what has to be converted, and the conversion |
| `CAssetScene`, `CAssetMesh`, `CAssetMaterial` and the other `CAsset...` classes | the neutral scene |
| `CIAssetImporter`, `CIAssetExporter`, `CIAssetPostProcessor`, `CIAssetValidator`, `CIAssetCooker` | the interfaces of the plugins |
| `CMeshPreparation`, `CIndexOrderOptimiser`, `CBoneSubsetSplitter`, `CTextureCooker`, `CTextureBaker` | what the cookers share |
| `CTextureEncoder`, `CTextureEncodeSettings`, `CEncodedTextureLedger` | block compressed texture files with their mipmaps |
| `CCookProfile`, `CCookSettings` | the settings of a cook |
| `CConversionReport`, `CConversionSidecar` | what a conversion tells, and the data beside an intermediate |
| `CPackIndex...` | the index of a pack |
| `CRigEdit...`, `CSkinWeight...`, `CRig...` | edits of rigs and skin weights |

## Cook profiles

`cookProfiles` of a pack manifest lists the profiles to cook; each has its own output folder. A profile starts with a preset:
the one that has its name, the one that `preset` names, or `desktop`. It replaces the settings that it lists.

```json
"cookProfiles": [
    { "name": "desktop" },
    { "name": "console", "preset": "desktop", "maxTextureSize": 4096, "textureFormats": { "normal": "png" } }
]
```

| Preset | Textures | Largest side | Bones of a submesh | Influences | Materials |
|---|---|---|---|---|---|
| `desktop` | BC7 colour, BC5 normals, BC4 masks, DDS | no limit | 70 | 16 | full |
| `desktop-legacy` | BC1 and BC3 colour, BC5 normals, BC4 masks, DDS | 2048 | 70 | 4 | reduced |
| `mobile` | ASTC 6x6, 5x5 with alpha, 4x4 normals, KTX | 2048 | 70 | 4 | full |
| `mobile-es3` | ETC2, KTX | 1024 | 60 | 4 | reduced |
| `mobile-es2` | PNG | 1024 | 60, skinned by the CPU | 4 | basic |
| `web` | BC1 and BC3, DDS | 1024 | 60 | 4 | reduced |
| `web-etc2` | ETC2, KTX | 1024 | 60 | 4 | reduced |

All settings are in `include/AssetConverterLib_CCookProfile.h`. The materials of `reduced` are those of `full`. Only the cooker for Ogre 1.x
reads `materialTier` and `alphaToCoverage`. Light (lightmaps, reflection cubes, sky cubes of EXR or HDR faces) is BC6H with
`desktop`, one byte per texel, RGBA16F with `desktop-legacy`, eight bytes, and R11G11B10F, four bytes, with the others that compress. Light
with alpha or negative values stays RGBA16F, and for BC6H also light whose size is no multiple of 4. No preset has ASTC in high dynamic range, which
`imgcompresspluginASTCENC` can encode: many phones cannot sample it, and neither Ogre line has pixel formats for it.

Generated tangents follow the rules of MikkTSpace (`CMeshPreparation::GenerateTangents`): vertices are split where the texture is mirrored.

The colours of a submesh belong to the base colour of its material only when `CAssetSubMesh::coloursAreBaseColour` is set, as the importer of
glTF does for `COLOR_0`. An importer whose source keeps other data there (wind weights, blend masks) leaves it off: the colours are carried, and only
material graphs read them.

## Compressed textures

- `CTextureCooker` writes a texture in the block format of the profile, with all its mipmaps, when the cooker says how the texture
  is read (`TReader`). Without that it writes a picture: look-up tables and terrain are read by the CPU.
- The reader decides which formats fit. One that reads every channel gets BC7 or the colour format where the profile has BC4 or BC5.
- A cube is one `.cube.dds` file when the format is one of DDS. A DDS or KTX source whose blocks have the format that the profile asks for is written with its
  own blocks when nothing changes its texels; other sources are decoded and encoded.
- The rows of blocks of a level are encoded in parallel on the thread pool of the process. The result does not depend on the number of threads.
- The encoders are the plugins `imgcompresspluginSQUISH` (BC1, BC3, BC4, BC5), `imgcompresspluginBC7ENC` (BC7, BC6H), `imgcompresspluginETCPAK`
  (ETC2) and `imgcompresspluginASTCENC`. A program that cooks loads them. Without the one that a format needs the texture
  becomes a PNG, and the report has an info entry with the name of the plugin.
- The set of loaded encoders is part of the version of a cooker in the cache: a pack that was cooked without them is cooked again
  with them.
- DDS files name the sRGB format for colours. KTX files (version 1) always name the linear format, because the readers of the engines do
  not know the sRGB codes: the material asks for sRGB sampling.
- The mipmaps of colours are made in linear light, those of cut-outs without the colour of invisible texels, those of normals are
  normalised.

## Files of an earlier cook

The cache entry of an asset records the files that were cooked for it. A cooked file that a later cook of the same target does
not write again (a mesh or a material that got another name) is removed once that cook succeeded, when it lies in the output
folder of the run, in a folder that the run cooked files of the target into, and no asset of the pack lists or references it. Files the entries do not record, files of targets that the
run does not cook and files in another output folder stay, as do the files of assets that are no longer in the source.
