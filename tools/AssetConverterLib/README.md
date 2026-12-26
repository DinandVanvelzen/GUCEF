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
| `CMeshPreparation`, `CLevelTextureFitter`, `CIndexOrderOptimiser`, `CBoneSubsetSplitter`, `CTextureCooker`, `CTextureBaker` | what the cookers share |
| `CTextureEncoder`, `CTextureEncodeSettings`, `CEncodedTextureLedger` | block compressed texture files with their mipmaps |
| `CCookProfile`, `CCookSettings` | the settings of a cook |
| `CTextureSizeRule` | the size that a texture needs, from the surface it is on and the nearest view |
| `CConversionReport`, `CConversionSidecar` | what a conversion tells, and the data beside an intermediate |
| `CPackIndex...` | the index of a pack |
| `CRigEdit...`, `CSkinWeight...`, `CRig...` | edits of rigs and skin weights |
| `CCookPhaseLock` | one cook at a time in the process, for pipeline runs and for code that calls a cooker directly |
| `CPackProject...`, `CPlatformProfile...`, `CPackBuild...` | pack projects: what a product needs, and the packs that are built from it |
| `CMeshSimplifier`, `CMeshSimplifySettings`, `CMeshSimplifyWeights`, `CMeshSimplifyLevel` | a mesh with fewer triangles: to a number, to a part or as far as the surface may move. It wraps the simplifier of meshoptimizer (`dependencies/meshoptimizer`, MIT) |
| `CMeshSimplifyGuide`, `CSilhouetteFinder` | what the maker of a reduction knows of its use: vertices that have to stay, such as those of the outline from the views of a game, and whether the mesh gets a new texture layout |
| `CHiddenTriangleFinder` | the triangles of a mesh that no view and no light from a lowest elevation reaches |
| `CFoliageCardReducer` | the loose cards of foliage: each gets fewer triangles within its outline, copies of a layer go; no card grows or stands for another |
| `CFoliageClusterBuilder` | puts the leaves of a tree into groups and bakes each onto a few new planes: the cluster cards of the middle distances |
| `CFoliageLevelsPostProcessor` | the post-processor `FoliageLevels`: gives every tree its level of cluster cards, see "Levels of trees" |
| `CSimplifyMeshesPostProcessor` | the post-processor `SimplifyMeshes`: reduces the meshes of an asset when the rules, a preset, an override or the command line give it a target |
| `CTransferSurfacePostProcessor` | the post-processor `TransferSurface`: bakes the surface of a mesh onto what a reduction left of it, see "Baking the surface onto a reduced mesh" |
| `CSurfaceTransferSettings`, `CSurfaceTransferSource` | the settings of `TransferSurface`, and the meshes before their reduction (`CAssetScene::surfaceTransferSource`), for a step that brings the surface of the source onto the reduced mesh |
| `CSurfaceImportance`, `CSurfacePart` | how much the detail of each vertex matters, from the named parts of a model |
| `CSurfaceTuner` | what the colour of a baked texture is multiplied with, by occlusion, height and curvature |
| `CMaterialSurfaceSampler` | what the materials of a mesh show at a point of its surface: colour, opacity, normal, roughness, metalness, occlusion and emission, with texture transforms, wrap modes, vertex colours and the mipmap that fits a footprint; for a bake, an impostor or a comparison by rays |
| `CSurfaceComparison` | how much a mesh looks different from the mesh it was made from: pictures of both by rays, values per view with limits, a contact sheet |

## Pack projects

A pack project (`<name>.packproject.json`) lists the items a product needs, where each comes from and where it goes in a pack, and the
variants of the target platforms. A build gives one output, a guppack or a folder, for every pack and variant.

| Classes | Role |
|---|---|
| `CPackProject` with `CPackProjectItem`, `CPackProjectPlacement`, `CPackProjectLink`, `CPackProjectTarget`, `CPackProjectVariant` | the model |
| `CPackProjectSchema`, `CPackProjectStorage`, `CPackProjectTable` | the JSON schemas, loading and saving, the mapping table as CSV |
| `CPlatformProfile`, `CPlatformProfileRegistry`, `CPlatformProfileResolver` | the facts and the defaults of a class of devices, and the effective values of a variant with their origin |
| `CIPackBuildSourceResolver`, `CPackBuildFolderSourceResolver` | find the original and the files of the stages of a linked asset |
| `CPackBuildPlanner`, `CPackBuildPlan`, `CPackBuildStep`, `CPackBuildCache` | what has to run for the outputs, and the results that can be used again |
| `CIPackBuildStepExecutor`, `CPackBuildStepRegistry` | one executor for each operation; a plugin can replace one |
| `CPackBuildReference...`, `CPackBuildPathMap` | the references of index files, corrected for each variant in a copy; the codecs work on the bytes of a file, so everything else in it stays as it is |
| `CPackBuildStagedContent`, `CIPackBuildOutput`, `CPackBuildGupPackOutput`, `CPackBuildFolderOutput` | the files of an output, independent of the pack format, and what writes them |
| `CIPackBuildKeySource`, `CPackBuildFileKeySource`, `CPackBuildKeyChain` | the keys of a build by name; projects, plans, records and logs hold names only |
| `CPackBuildRun`, `CPackBuildRecord` | the build itself and what it did |
| `CPackProjectOperations`, `CPackProjectOperationSchemas`, `CIPackProjectHost`, `CPackProjectFolderHost` | every action on projects by name, with JSON schemas of the arguments and the results |
| `CPackPublishLayout`, `CPackPublishContent`, `CPackPublisher` | a publication: its paths in a storage location, its files, and the exchange with what is there |
| `CPackProjectLicence` | what a project or one of its folder mounts states about the licence of its own files: a name and the restrictions, where an empty list means none |
| `CIPackPublishReceiver`, `CPackPublishTransfer` | a publication to a store of another machine: the way there, and the request and its check on the other side |
| `CPackProjectScript`, `CPackProjectCommandLine` | the operations from a file and from the command line |

`CPackBuildFolderSourceResolver` traces a picked file of a store layout ("original", "intermediate" and an area per cook target) through the
cache entries of the converter to its original. A file outside of such a layout is its own original. It reads what is there and makes nothing.

`CAssetPipeline` holds `CCookPhaseLock` for every cook. Code that calls `CIAssetCooker::Cook()` itself takes the lock the same way.

`CPackBuildGupPackOutput` is the only class that uses the pack format of gucefGUPPACK, and `CPackBuildVideoStepExecutor` the only one that
uses the codecs of gucefVIDEO. A function
of these classes that is not implemented logs "is not available in this build" and gives failure.

`data/packprojects/example` holds a project with its test articles, profiles, table and script; the tests check it against the schemas.

### Project documents and the mapping table

A project is saved in canonical JSON with the items in the order of their ids, and members of a later version are kept. A load and a
save refuse a member that holds a secret, and a key or the path of one where the name of a key belongs.
`CPackProjectPathRules::Normalise` gives a pack path in the composed normal form of Unicode (NFC).

The table has a line per placement. `TargetFormat` `exclude` is a placement that leaves the item out of its variants, and a line with an
`ItemId` and no `PackPath` is an item without a place. In a merge an empty cell changes nothing; in a replace an empty cell of a column
that the table has clears the value. A column that the table does not have never changes anything.

### Items and their sources

An item names its role, and its placement is where the product finds it. The link goes to the original; what is made from it are the steps.

- A path in `store` picks a file of any stage: the link is to its original, and the converter makes the intermediate when the store has none that fits.
  A container (`.uasset`, `.zip`, ...) can be the source of a model.
- A link to a folder makes an item of the type `folder`: everything in it is packed under the path of the placement. `without` leaves files
  out, by name or by path below the folder, with `*` and `?`. Folder items with one place are put together; two files with one path must be equal.
  With a pinned `texture` step the DDS files of the folder get another size and format on the way into the pack (see Steps); the folder stays as it is.
- `originalMount` and `originalPath` are for content that something outside of the project made: `mount` and `path` are what is packed, the original
  is what it came from. Both are watched for changes.
- `pin` with an `operation` in place of a step id gives settings to a kind of step (`convert`, `cook`, `texture`, ...) of an item, also before
  the item has a workflow. The `rules` of a `convert` step are those of a pack manifest, for this item only: `ArrangeModel` and `SimplifyMeshes` take
  one element out of a large source and give it its size and its levels, and `TransferSurface` gives it textures of its own.
- `parts` of an item say how much the detail of its parts matters for `SimplifyMeshes` and `TransferSurface`, see "The importance of parts".
- `defaults.cook` of a platform profile and the pinned `cook` settings of an item go to the cooker. Sizes of textures have no limit unless one of
  them has `maxTextureSize`, `textureScale` or `pixelSizeAtNearest`.
- `view.pixelSizeAtNearest` of a project is the size of a pixel, in metres, on a surface that faces the camera at the nearest that a product shows it.
  With it the cooks give every texture of a model the size that its surface needs (see "Sizes of textures"). A platform profile and an item can have
  another value in `cook`.
- A cooked model is named after its placement: `props/lamp/lamp.mesh` brings `props/lamp/lamp.material.json` and `props/textures/...`, whatever the
  source is called.

### References in index files

A project declares its index files (`indexes`): the codec, where references stand (`select`), how a value is built (`form`, such as
`{root}:{path}[?{rest}]`, of which only `{path}` changes) and what each root name stands for. `CPackBuildReferenceIndex` reads them
and proposes items for files that are not in the list; `CPackBuildReferenceRewriter` writes the corrected copy of a variant.

| Codec | `select` |
|---|---|
| `json` | member names from the top object, `*` for every child: `entries/*/file` |
| `xml` | element names from the document element; `@name` at the end for an attribute, without it the text of the element |
| `csv` | the name of a column of the header line |
| `lines` | every line that is not empty is a reference |
| `gupvgfx` | none: the fonts and used drawings of a drawing, relative to it; a rewrite step takes it for every `vector` item |

A value without `{root}` uses the root with an empty name, and without one is relative to the folder of the file. Under
`"onMissing": "removeEntry"` the entry of an optional item that a variant leaves out goes: the element at the level of the last `*`.
A root whose `source` starts with `pack:/` stands for a place in the packs: the references are compared with what is packed, and the file is packed as it is.
A plugin registers a codec of its own in `CPackBuildReferenceCodecRegistry`; of two with one name the last one is used.

### Platform profiles

`data/platformprofiles` holds the profiles that come with the library, one `<id>.platformprofile.json` each. The build copies them with
the other data files, and `CPlatformProfileRegistry::LoadShipped()` mounts and loads them; load the folder of a project after it, as the last
profile of an id is used. A tuned number is a change of a data file only.

- `facts` say what the device is, `defaults` what is made for it, `ratios` the wanted rate for each kind of content, and `sources` where a
  value was read. A value without an entry in `sources` is an estimate. All tiers, defaults and rates of the shipped set are estimates.
- `extends` names one parent. Objects merge by member, lists are replaced as a whole. A profile with `base` is only there to be extended.
- `authoringOnly` marks platforms that the framework has no port for: packs can be built for them.
- `"photo": "auto"` in `defaults.image` leaves the block format to `ratios`: `CPlatformProfileResolver::SelectTextureFormat()` takes the format
  of the `textureFamilies` of the device whose bits per pixel are nearest. An explicit format goes before the rate.
- `defaults.video` is VP9 in every shipped profile: the WebM plugin has no VP8 encoder. VP8 stands in the facts of the devices for which it
  would be the better choice.

### Media steps

The settings of a step hold everything that changes its result, as they are part of its key; an executor takes nothing from the profile.
Every number is a limit or an aim: a step never makes a picture larger, adds channels or raises a sample rate. A step whose codec is not
loaded is blocked, with the name of the plugin as the reason. The same input and settings give the same bytes on one kind of machine.

| Operation | Settings |
|---|---|
| `image` | `format` (a file type; that of the input when it is absent), `maxSize`, `usage`, `colourSpace` (`linear` for data) |
| `texture` | `format`: `<container>:<encoding>` such as `dds:bc7`, `ktx:astc_6x6` or `ktx:etc2`, or `auto`, `dds` or `ktx` with `bitsPerPixel` and `textureFamilies`; `maxSize`, `mipmaps` (true), `quality` (0 to 1), `usage`, `colourSpace`, `wrap` (`repeat`, `clamp`), `alphaIsOpacity` (true), `normalInAlpha` (true) |
| `texture` of a folder | `maxSize`, `formats` (`colour`, `alpha`, `normal`, `mask`, `data`, each such as `dds:bc7`; absent: that of the file), `quality`, `shrinkFlat` (true: a texture of one value becomes one of 4x4 texels), `rules` (`match` names or paths with `*` and `?`, and other values for them, or `keep`). The names of the files stay. `CPackBuildFolderTextures` |
| `audio` | `format` (`ogg`, `opus`, `flac`, `wav`), `sampleRate` and `channels` as the most, `quality` (0 to 1, Vorbis), `kilobitsPerSecond` (Opus, and Vorbis without a quality), `usage` |
| `video` | `format` (`webm:vp9`), `maxWidth`, `maxHeight`, `maxFps`, `kilobitsPerSecond`, `quality` (0 to 1), `audioKilobitsPerSecond`, `speed` (0 to 10) |
| `copy` | `contentClass` for the record |

- `usage` is that of the item: `ui`, `normalmap`, `music`, `effect` or `speech`. Normals are scaled as directions and get a format with two
  precise channels. In a format with alpha blocks (BC3, ETC2_RGBA) x is stored in alpha, see `CTextureEncodeSettings::isNormalInAlpha`.
- Whether a picture has alpha is known when it is decoded, so `auto` can give another format of the same file type for it.
- A DDS file is written with sides that are a multiple of 4. Blocks of a DDS source that fit the settings are taken over as they are.
- Opus files always have 48000 Hz. A sound or picture that is in the wanted form already is copied.
- Pictures above `maxFps` are dropped evenly: 50 per second with a limit of 30 becomes 25.
- `reachedRate` of the result is in bits per pixel over all mipmaps, or in kilobits per second of the whole file.

### Plan, cache and build

`CPackBuildPlanner::Plan` says what a build of a project would do and changes no file. The plan has the steps (each after those it needs, one
step for all variants that need the same result), the entries of every output, the status of every item and the problems.

| State of a step | Meaning |
|---|---|
| `exists` | the result is in the cache, or the store has it and it fits |
| `willRun` | the step runs; `reason` says why a result of the store does not fit: another engine, other settings, another version of the cooker, stale, or another path |
| `stale` | the step ran before with other settings, inputs or tools; `reason` names them |
| `missingSource`, `blocked` | there is no original, or a codec or cooker is not loaded |

- The files that a cooker makes name each other by their place in the pack. A cook of a store is used only for the place it was made for; for
  another place the item is cooked again from the intermediate.
- The key of a step is the SHA-256 of its operation, version, settings, input digests and tool versions. A conversion also has the digests of
  the files that it read, which the cache remembers from its last run. The key has the VFS paths of the source pack and of the cache as well.
  Programs mount the folder of a project at `CPackProjectStorage::GetFolderMountPoint`, which depends on the name of the folder only, so the
  command line and the workbench use each other's conversions. A project folder with another name, or a cache in another place, gives other
  keys of conversions; the results are the same.
- `CPackBuildPlanner::UpdateProject` writes the workflows and the digests of the profiles into a project. A plan with `locked` compares them
  and reports a difference as an error; one with `release` refuses development keys and packs without a signature.
- Licences are facts in the build record. They change neither the plan nor the build.

`CPackBuildCache` is a folder with an entry per key. `Peek` looks at names and sizes, for a plan. `Find` reads every file and drops an entry
that is damaged, for a build. `Trim` removes the entries used longest ago above the limit, never those of the build that calls it.

`CPackBuildRun::Run` runs the steps on the thread pool `PackBuild`, and one conversion or cook at a time where it has to. It then puts each
output together, checks the references of its index files, writes it under a temporary name, mounts and compares it, and gives it its name
last. A failure, a cancel or a full disk leaves the output that was there before. It waits for its tasks, so it is called from a task and not
from the thread that pulses when a store service of the same program has to answer. The keys are checked before the first step.

- A failed step of a required item stops its outputs. An optional item is left out with a warning, unless an index file of the pack names it.
- The areas of a store that hold cooked files are never written. A missing intermediate is made by the owner of the store when the resolver
  can ask it to, else in the cache.
- `<output>.build.json` is the build record: the item digests, steps with keys, sizes and rates per content class, the profile, the tools
  and the output. Without its `timing` it is the same for the same input. `CPackBuildRecord::Compare` lists what differs between two.
- `CPackBuildRun::Verify` compares a finished output with its record and follows the references of its index files.

### Operations, script and command line

`CPackProjectOperations::Run` carries out every action on projects by name: the workspace, the script file, the command line and the tools for
agents call the same operations. `CPackProjectOperationSchemas` has the JSON schemas of the arguments and results.

- A host (`CIPackProjectHost`) says which folders projects may be in, where the sources and keys are, and which project is open. It loads and
  stores projects, so an edit of a project that is open in a program goes to that program. `CPackProjectFolderHost` is the host for files.
- A change is a preview until `apply` is true. An apply of an existing project is refused when the project no longer has the `revision` of the
  arguments. The request needs `mayWrite` for whatever writes a file.
- Operations that fail give a code, a message and what there is of the result. A plan with problems is a result, a build with problems fails.
- Keys are named, never given: `packproject_key_create` makes development keys in the folder of the key source and stores names and public
  parts in the project. Whether a build may use a key is the decision of the host (`MayUseKey`).
- `packproject_flow` gives the nodes and connections of the workflow of an item and, when asked, a PNG of them, in a file or as base64 text.

A script (`CPackProjectScript`) is a JSON file with `parameters` and `steps`; `data/packprojects/example/example.packscript.json` is one. A step
has the operation in `op`, its arguments in `with` and may have an `id`, by which later steps use its result as `${id.member}`. A step
whose `unless` is true or a number above 0 is left out. The script stops at the first step that fails.

`CPackProjectCommandLine` has the verbs of AssetConverter. Exit codes: 0 done, 1 wrong use, 2 the project cannot be read, 4 a step or an output
failed, 5 another run holds a lock, 6 open, changed or blocked items or references, 7 a key is missing or wrong, 8 a locked build found a
difference. With `--json` standard output has one JSON document and nothing else.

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

`CLevelTextureFitter` corrects the texture coordinates of reduced levels: a triangle whose corners a reduction left in different islands of the
texture gets the coordinates of the island that fits the surface below it best, and a copy of a vertex where the submesh has none for that.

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
  normalised. Masks are filtered without ringing, and a perceptual roughness is averaged by the width of its highlight.
- A normal map that is made smaller loses relief, and highlights begin to glitter. `CTextureCooker::CookRoughness` puts what every level
  loses into the roughness of that level (`IMAGE::CNormalVariance`). The texture belongs to the pair of a roughness and a normal map: two
  materials with one roughness and two normal maps have two textures. A block compressed source of such a pair is decoded and compressed
  again. A surface with one roughness gets a texture when the relief adds more than 0.02 to it.

### Sizes of textures

A cook profile has these settings beside `maxTextureSize`; in a pack project they stand in `cook`:

| Setting | Meaning |
|---|---|
| `pixelSizeAtNearest` | the size of a pixel of the nearest view on the surface, in metres. 0, the default: textures have no size of their own |
| `texelsPerPixel` | the texels for a pixel at that view, 1 by default |
| `textureScale` | above 0 to 1: makes every texture smaller that has more than 64 texels a side, also one below `maxTextureSize`. The profile of a handheld has 0.5 |

`CTextureSizeRule` measures the triangles of every mesh as the nodes and the instance batches show it. The side of a texture is
`texelsPerPixel * sqrt( surface / cover ) / pixelSizeAtNearest`, to the nearest power of two, where the cover is the part of the texture that the
surface uses, above 1 for a layout that repeats. 3 square metres on 0.7 of a texture with pixels of 8.4 mm need 256 texels at 1 texel per pixel and 512
at 1.5. The place that needs the most counts, and no picture is made larger. The report of the asset has the texels per metre.

A texture keeps the size of the profile when the meshes do not tell what it needs: on terrain, decals, particles and hair, in material graphs,
detail maps and the environment, without texture coordinates, and as a palette, whose triangles cover nothing of it. A texture that is
smaller than the profile asks for has its side in the name of its file (`wall.s512.dds`), as another asset can need the same source larger.

## Files of an earlier cook

The cache entry of an asset records the files that were cooked for it. A cooked file that a later cook of the same target does
not write again (a mesh or a material that got another name) is removed once that cook succeeded, when it lies in the output
folder of the run, in a folder that the run cooked files of the target into, and no asset of the pack lists or references it. Files the entries do not record, files of targets that the
run does not cook and files in another output folder stay, as do the files of assets that are no longer in the source.

## Muscle clips

Clips of humanoid muscle values become role space clips (`CAssetMuscleClipBuilder`). When the source has the avatar the clips were made for, its limits
and its reference pose are used; otherwise those of the muscle table of gucefANIMATION, and the report says so.

## Reducing triangles

`"SimplifyMeshes": { "ratio": 0.25 }` in the `rules` of a pack, in a preset or in an `.import.json` override reduces the meshes of the assets it holds
for. `triangles` (of what is seen of the asset at once: of one with authored levels of detail it is the first level, and the others are reduced by the same part), `ratio` and `maxDeviation` (a part of the largest side of the mesh) end the reduction; the other settings are
described in `AssetConverterLib_CMeshSimplifySettings.h`. The largest deviation of the settings is a limit that every vertex of the source is measured against, and normals and texture count towards it too; the result reports the measured distance. Small separate parts go when the target needs it, `removeParts` set to false keeps them. The source files are not written: the intermediate has the reduced meshes.

- The vertices that stay are vertices of the source, so their normals, texture coordinates, skin weights and morph targets are exact.
  A corner whose normal is more than 60 degrees off its triangle, where the source had one that fits, has that of a face that is gone: it gets a vertex with the normal of the faces that are there.
- Texture seams, hard edges and borders between materials stay closed. When the target cannot be met with the seams kept, `crossSeams` lets edges
  collapse over them, and the triangles there get the texture coordinates of one side.
- A reduction that makes a dent of more than 2 % of the largest side is made again with less weight on the normals, texture coordinates and colours: with few triangles a box
  keeps its sides, and the texture on them is less exact.
- The skin is weighed by where two poses put the vertices, so that the bends of a character keep their triangles.
- Meshes that are only the shape of a collider do not count and stay as they are.
- Many small loose cards with a masked, blended or double sided material are reduced as foliage; when the scene does not have the material the shape decides. Copies of a layer at the same
  place go first, then each card gets fewer triangles within its outline, the front and the back alike. When every card has its fewest triangles the reduction ends above its target:
  no card is left out for another to stand in for it. `"foliage": "off"` is right for fences and signs. `maxCardScale` in older settings is read and has no effect.
- `levels` lists the triangles of the further levels of detail, `"levels": [ 1000, 300 ]`. The cooker makes them from the reduced mesh and computes the
  screen sizes at which they take over from their deviation, unless `screenSizes` gives them: `[ 0.12, 0.05 ]`, shares of the height of the picture. `pixelError` (8 by default) is how many pixels, at 1080
  lines, a level may be off where it takes over: with 2 the change is hard to see and the level takes over further away. `levelWeights`, such as
  `{ "normalWeight": 1, "uvWeight": 1 }`, weighs the reduction of these levels only; the mesh itself keeps the weights beside it. An asset that has levels of its own keeps those and their
  screen sizes: the numbers are then the triangles of its levels after the first, in their order, and a level without a number is reduced by the same part as the first.

An asset whose settings also have `TransferSurface`, with another method than `leave`, keeps the meshes as they were before the reduction in
`CAssetScene::surfaceTransferSource` until the step that takes their surface has run. No file holds them. The reduction then goes by the view of these settings, `seenFrom`:

- Triangles that no view and no light from `lowestElevation` and `lowestLight` (15 degrees above the horizon) or higher reaches go first: the bottom of a box, the inside of a shell. The
  mesh keeps them when a clip or a skeleton moves it, when it has morph targets, or when a collider, a cloth or something else uses its triangles. `"removeHidden": false` keeps them always.
- The vertices of the outline from these views stay longer. `"keepOutlines": false` turns that off.
- A mesh that is certain to get a new texture layout, by `"method": "newLayout"` or as less than 30 % of its triangles stay, loses the old layout first: no seam holds an edge, normals count
  half, and the vertices move to where they fit the source best, with the weights, colours and morph targets of that place. If the new layout fails, the mesh is reduced again with the old one and the
  report has a warning.

## Comparing a mesh with its source

`CSurfaceComparison::Compare()` draws two meshes with their materials from the same directions, at the size they have on a screen at some distances, and
measures how much the pictures differ. It needs no graphics card: the pictures are made by rays on the processor, with one light. The settings have the
elevations, directions and distances, the field of view and height of the screen, the light, and a limit for each of these values:

| Value of a view | Meaning |
|---|---|
| `difference` | the average difference of the pixels that one of the meshes covers, over 16 pixels at least: what covers less hardly shows |
| `localDifference` | the same in the small square that differs most: a lost part that is small against the mesh shows here |
| added flicker | how much more the result changes than the source when the picture moves by half a pixel: what glitters in motion |
| `outlineDifference` | the part of the area that only one of the meshes covers; for information, without a limit |

0 is the same and 1 is as different as can be. `MakeContactSheet()` puts the pictures of all views on one, with a red frame around the views above a limit, and
`Report()` writes the largest values to the conversion report, as a warning when a limit is passed. The default limits are starting values.

## Levels of trees

`FoliageLevels` is in every stack, behind the reduction. A mesh whose leaves are loose cards and whose sphere is at least `minRadius` is a tree:

- The first level loses the cards that no view and no light reaches.
- The second level is made of cluster cards: the leaves are put into at most `maxClusters` groups, and each group is baked onto new planes, with colour, opacity and
  normals in one atlas. The opacity of a plane is set so that its leaves cover on average what they cover in the first level. The trunk is reduced beside them.
- The far level is the impostor that the cooker of the engine makes.
- Further levels that the asset has itself are left out: they show other leaves and pop.

```json
"FoliageLevels": { "enabled": true, "minRadius": 2, "screenRelativeHeight": 0.22, "triangles": 400, "maxClusters": 40, "atlasSize": 1024,
                   "texelsPerUnit": 80, "maxCorners": 8, "lowestElevation": 35, "removeUnseen": true, "matte": true }
```

`"enabled": false` leaves the levels as they are. `matte` takes the mirror reflection off the leaves in all levels: the normals of cards are those of the crown, so many
face away from the camera and would show the sky, each level in its own way. `AssetConverterLib_CFoliageLevelSettings.h` describes every value. A tree whose
material is a graph, or whose leaves glow, gets no cluster level; the report says so.

## Baking the surface onto a reduced mesh

`"TransferSurface": {}` beside `SimplifyMeshes` gives the reduced meshes a texture layout of their own, with textures that rays take from the meshes as
they were before the reduction. It runs behind `ArrangeModel` and `SimplifyMeshes` and before the other steps. The pictures are PNG files in
`embedded/<asset>/` of the intermediate, `surface<mesh>_colour`, `_normal`, `_normal_normalised`, `_surface` (occlusion, roughness, metalness) and `_emission`; the cookers size
and compress them like others.

```json
"TransferSurface": { "method": "auto", "textureSize": 0, "quality": 1.5, "pixelSizeAtNearest": 0.01, "seenFrom": { "lowestElevation": 15, "lowestLight": 15 },
                     "tangentFrame": "auto", "comparison": { "enabled": true, "maxDifference": 0.08 } }
```

| `method` | Layout | Textures |
|---|---|---|
| `auto` | the best of the others, see below | |
| `leave`, `keep` | as it is | as they are |
| `rebake` | as it is, when it is inside the texture and does not overlap | baked |
| `pack` | the islands of all materials of a kind move to one texture | baked |
| `newLayout` | new islands | baked |

`auto` measures what the reduction did to the mesh (`CSurfaceTransferMethodSelector`) and takes the first that holds:

1. `leave` when the texture repeats and the mesh has more than 150 square metres;
2. `keep` when 30 % of the triangles or more are left, no seam was crossed, there is one material, the islands use half of the texture or more, and the
   normals are within 8 degrees of the source for 95 % of the surface. A mesh that was not reduced and has one material without textures is kept too;
3. `rebake` when only the normals are off and the layout neither repeats nor overlaps;
4. `pack` when only the number of materials is too high and the layouts do not repeat;
5. `newLayout` otherwise.

The report names the method and what decided. The limits are starting values; an item for which they choose wrong gets its `method` in its own rules.

- **Kinds of material.** Submeshes share a texture set when their materials are drawn alike: opaque, cut-out, one or two sided, unlit. Blended materials,
  foliage cards, graphs and extensions that a bake cannot carry keep their materials; the report says which.
- **Size.** `textureSize` is the side in texels. With 0 it comes from the surface of the mesh, `quality` (texels per pixel) and `pixelSizeAtNearest`
  (metres). A pack project gives the size from its `view`, or from `cook.pixelSizeAtNearest` of the profile or the item. Without a view the size follows
  the texels of the source, up to 1024, with a note in the report.
- **Tangent frame.** A normal map is right for the frame of the shader that reads it only: `interpolated` for a shader that uses normal, tangent and
  bitangent as they arrive, `normalised` for one that normalises them per pixel, as the PBS of Ogre-Next does. With `"tangentFrame": "auto"`, the default, the material gets a normal map for each
  (`CAssetMaterial::normalisedNormalTexture`), and the cooker takes the one of its engine (`CIAssetCooker::UsesNormalisedTangentFrame()`): the one intermediate of a pack manifest is right for all of its
  cook targets. A pack project cooks a bake for one engine and bakes the frame of that one only.
- **Rays.** They follow a cage around the reduced mesh, up to `maxDistance` of its largest side to both sides, `samplesPerSide` squared per texel. A cut-out lets them
  through, back faces and parts that follow other joints do not count, and a texel without a hit takes the closest point of the source.
- In a new layout sides that face up get 1.3 times the texels per metre of upright ones, and sides that face down half.
- **Hidden triangles.** A mesh that was not reduced loses the triangles that no view of `seenFrom` shows with a new layout, so that they take no texels; see "Reducing triangles".
- **Tuning.** `CSurfaceTuner` changes the colours a little so that a model reads better from above and from afar: `colourOcclusion` (0.35) darkens places that light does not reach,
  `heightGradient` (0.1) darkens the feet by 10 % and lightens the top by 5 %, `curvature` (0.1) lightens edges and darkens creases by 10 %. 0 turns one off, and with
  all at 0 the colours are those of the source. Unlit materials are not tuned. The report and `transferredSurfaces` name the strengths. The comparison with the source counts the tuning as a difference.
- **Masks.** `"masks": [ "team" ]` carries further textures of the source over as data, `surface<mesh>_mask<number>`: a mask of that name of the material (`CAssetMaterial::masks`, in glTF the extension
  `GUCEF_materials_masks`), or the picture that the source material has in a property of that name, where an importer gives its path (Unity, Godot). Submeshes without it get 0. The new material has the masks under
  the same names. The cookers do not read them.
- **Normals.** A reduced mesh that is laid out again gets normals of its own shape, smooth but for edges above 80 degrees: every hard edge is a border of two islands. The normal map has the hard edges
  of the source. Islands lie `textureSize` / 256 texels apart, 2 at least.

After the bake the result is compared with the source, as described above, with up to 64 rays per pixel for a small picture, where few rays would show their own places and not the meshes: `surface<mesh>_comparison.png` is the sheet and `surface<mesh>_comparison.json` holds the
values of every view. A value above a limit is a warning in the report. The files stay in the intermediate and are not cooked. `"comparison": { "enabled": false }` leaves them out.
The conversion report of the asset lists the method, the size, the use of the texture and the part of the rays that missed as `transferredSurfaces`.

A mesh whose vertices a cloth addresses by number keeps its textures.

## The importance of parts

`"SurfaceImportance"` in the same places gives named parts of a model more or less of the detail. An item of a pack project has the list as its `parts`; the planner puts it into the
rules of a conversion with `SimplifyMeshes` or `TransferSurface` that has no `SurfaceImportance` of its own.

```json
"SurfaceImportance": { "parts": [ { "kind": "joint", "name": "head", "importance": 2 }, { "kind": "material", "name": "under*", "importance": 0 } ] }
```

| `kind` | What it names |
|---|---|
| `node` | the meshes of a node and of those below it |
| `submesh` | the number of a submesh, or the name of its mesh, a slash and the number |
| `material` | the submeshes with a material |
| `joint` | what follows a joint of the skeleton or one below it, by the weights of the vertices |

- `importance` goes from 0 to 4; everything else has 1. Where parts overlap the last one counts. In a name `*` stands for any characters, and upper and lower case are the same.
- A reduction keeps the vertices of parts above 1 longer. The number of triangles stays that of `SimplifyMeshes`.
- A new layout gives a part its importance times the texels per metre, and no less than a quarter. A size that follows from the view grows and shrinks with it. The other methods keep the islands as they are.
- Without a list, what follows a joint called head or hand (`Head`, `LeftHand`, `hand_r`) gets 1.5 when the surface is transferred. `"parts": []` turns that off.
- A name that nothing in the asset has is a warning, a value that is not allowed an error.

## Arranging a model

`"ArrangeModel": { ... }` in the same places makes one model of what is wanted of an asset: `nodes`, `withoutNodes`, `withoutMaterials` and `clip`
choose the parts, `turn`, `origin`, `fit`, `scale` and `stretch` place and size them. `AssetConverterLib_CArrangeModelSettings.h` describes each. A name that
nothing has and a member that is not known are errors. It runs before the triangles are reduced.
