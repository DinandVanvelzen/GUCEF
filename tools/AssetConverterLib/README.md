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
| `CConversionReport`, `CConversionSidecar` | what a conversion tells, and the data beside an intermediate |
| `CPackIndex...` | the index of a pack |
| `CRigEdit...`, `CSkinWeight...`, `CRig...` | edits of rigs and skin weights |
| `CCookPhaseLock` | one cook at a time in the process, for pipeline runs and for code that calls a cooker directly |
| `CPackProject...`, `CPlatformProfile...`, `CPackBuild...` | pack projects: what a product needs, and the packs that are built from it |
| `CMeshSimplifier`, `CMeshSimplifySettings`, `CMeshSimplifyLevel` | a mesh with fewer triangles: to a number, to a part or as far as the surface may move. It wraps the simplifier of meshoptimizer (`dependencies/meshoptimizer`, MIT) |
| `CFoliageCardReducer` | the loose cards of foliage: two near ones become a larger one, so that a crown stays dense |
| `CSimplifyMeshesPostProcessor` | the post-processor `SimplifyMeshes`: reduces the meshes of an asset when the rules, a preset, an override or the command line give it a target |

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
| `audio` | `format` (`ogg`, `opus`, `flac`, `wav`), `sampleRate` and `channels` as the most, `quality` (0 to 1, Vorbis), `kilobitsPerSecond` (Opus, and Vorbis without a quality), `usage` |
| `video` | `format` (`webm:vp9`), `maxWidth`, `maxHeight`, `maxFps`, `kilobitsPerSecond`, `quality` (0 to 1), `audioKilobitsPerSecond`, `speed` (0 to 10) |
| `copy` | `contentClass` for the record |

- `usage` is that of the item: `ui`, `normalmap`, `music`, `effect` or `speech`. Normals are scaled as linear data and get a format with two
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
  normalised.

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
for. `triangles` (for the whole asset), `ratio` and `maxDeviation` (a part of the largest side of the mesh) end the reduction; the other settings are
described in `AssetConverterLib_CMeshSimplifySettings.h`. The largest deviation of the settings is a limit that every vertex of the source is measured against, and normals and texture count towards it too; the result reports the measured distance. Small separate parts go when the target needs it, `removeParts` set to false keeps them. The source files are not written: the intermediate has the reduced meshes.

- The vertices that stay are vertices of the source, so their normals, texture coordinates, skin weights and morph targets are exact.
- Texture seams, hard edges and borders between materials stay closed. When the target cannot be met with the seams kept, `crossSeams` lets edges
  collapse over them, and the triangles there get the texture coordinates of one side.
- The skin is weighed by where two poses put the vertices, so that the bends of a character keep their triangles.
- Many small loose cards with a masked, blended or double sided material are reduced as foliage. `"foliage": "off"` is right for fences and signs.
