# AssetStoreConverterHook

Connects the asset converter pipeline to gucefASSETSTORE as its conversion step, and runs captures of assets (contact sheets) in a separate process.

## Main classes

`CPipelineConverterHook`, the `CPipeline...Operations` classes, `CWorkbenchProcessRenderHook`, `CCaptureProcess`.

A conversion cooks for one or more cook targets, each into the cooked area of its target. The references and the sizes of the cooked
files of a pack (`references.json`, `sizes.json`) are of one target and lie in the area of that target.

Pack projects: `CStorePackSourceResolver` finds the sources of a pack project in a store, `CStorePackConnection` opens a store for a
program without a store service of its own, `CPackProjectHookOperations` and `CPackProjectHookHost` carry out the operations of
AssetConverterLib on pack projects for the store service.

## Sources of a pack project in a store

- `CStorePackSourceResolver` reads the files through the VFS and asks the service for the revision, the licence and what the catalogue
  knows of an original that is gone. For a remote service it needs the files as they are mounted here (`SetRemoteFiles()`).
- A picked intermediate or cooked file is traced through the cache entries of the converter. A file that no entry names, or that several
  assets share, is refused with the reason. Source packs in the older layout of one folder per pack are not traced.
- `Fetch()` runs the store job `pack_redownload_original`, `MakeIntermediate()` the job `asset_regenerate_intermediate`. The store decides,
  also by the licence of the source pack; its refusal is the reason in the result, and the build then converts in its own cache.
- A local service moves its jobs on by the pulses of the program: calls of the resolver belong in a task while the program pulses.
- `CStorePackConnection` opens a store for pack builds only: it starts no downloads, resumes no ingests and converts past the licence rules of
  the store, which the report of the conversion notes. A catalogue in files (`vfstables`) has one writer: a store that another program
  has open is used through its service, by address.

## Pack projects for the store service

`CPackProjectHookOperations` serves the operations that arrive through `RunPipelineOperation()`, of a tool or of a remote device. The settings
are those of the pipeline operations (`CPipelineOperationSettings`):

| Setting | Meaning |
|---|---|
| `roots` | projects are read below the roots of the kinds for them; a write needs a `writable` root |
| `packKeyFolder`, `packKeyFiles` | where keys are, by name; no answer has a key or a path of one |
| `packReleaseKeys` | the names of keys a build may use although they are no development keys; empty by default |
| `packOutputVfsFolder`, `packCacheVfsFolder` | the finished packs and the build cache; empty for the folders `build` and `.packcache` next to the project |
| `packPublishFolder` | a folder of the disk that is a storage location, for `packproject_publish` and `packproject_receive`; empty for the default location of the store |

- Answers have rooted paths (`<root id>:<path>`). Notes of a project and descriptions of a store are marked as untrusted text.
- One build of a project runs at a time; another one is refused as busy.
- A program with open projects gives them with `CPipelineConverterHook::GetPackProjectOperations().SetOpenProjects()`. Reads and changes of an
  open project then go to the program, others to the file.

Every cook of the process takes `CCookPhaseLock` of AssetConverterLib, also those of the operations here.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefMATH, gucefGEOMETRY, gucefCOMCORE, gucefCOM, gucefWEB, gucefAUTH, gucefASSETSTORE, AssetConverterLib.
- Used by: AssetStoreService, AssetToolsMcp, AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT; also test applications such as AssetStoreConverterHook_TestApp, AssetWorkbenchLib_TestApp, AssetWorkbenchStageConformance_TestApp.
