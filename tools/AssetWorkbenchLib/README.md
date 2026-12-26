# AssetWorkbenchLib

The views and controllers of the asset workbench as a library, so that the application `tools/AssetWorkbench`, the test
applications and other tools share them. The library names no render engine: what is drawn goes through the stage interfaces
(`CIWorkbenchStageBackend`, `CIWorkbenchStage`, `CIStageModel`, `CIStageScene`, ...), which the plugins `AssetWorkbenchStageOGRE` and
`AssetWorkbenchStageOGRENEXT` implement. Each plugin registers its backend for a cook target in `CWorkbenchStageBackendRegistry`.

| Class | Role |
|---|---|
| `CWorkbenchShell` | the window of the workbench: its modes, panels and services |
| `CWorkbenchAssetPresenter`, `CAssetLoader` | open an asset: the file work on a thread of a pool, the rest in slices on the thread that renders |
| `CModelView`, `CTextureView`, `CSceneView` | show a model, a picture, a scene |
| `CModelRigFeatures` | the cloth, the hair and the rig logic of a cooked model, for every backend |
| `CSourceModelReader` | reads a model with an importer of the asset converter, for the rig editor and for a backend that builds it in memory |
| `CAssetCapture` | contact sheets and thumbnails, also without a window that is shown |
| `CAssetMounter` | folders and archives of assets in the VFS and in the resource groups of the backend |
| `CPackPresentationJob` | the presentation of a pack: converted, from its cooked output, or as a grid of its models |
| `CPackProjectSession` | the open pack project that all workspaces share; every edit is an operation of `CPackProjectOperations` |
| `CPackWorkspace` with `CPackProjectForm`, `CPackConfigurationForm`, `CPackTargetsForm`, `CPackItemInspectorForm`, `CPackBuildPanelForm` | the workspace "Pack Designer" (Ctrl+7) with the views Table, Tree and Flow, the pages Configuration and Targets, and the build |
| `CPackLinkBar`, `CPackItemPickerForm`, `CPackSavedTrayForm` | link what is open in any workspace to an item of the project |
| `CPackFlowDiagram` | the steps and places of an item as a diagram: it follows the plan and a build that runs, and keeps moved nodes and notes in the project |
| `CPackCredentialKeySource` | the keys of a build from the credential store |
| `CWorkbenchReduction`, `CMeshReductionForm`, `CMeshReductionJob` | a copy of the shown model with fewer triangles |
| `CWorkbenchSurfaceInspection`, `CSurfaceInspectionForm`, `CSurfaceInspectionView`, `CSurfaceInspectionJob`, `CSurfaceInspectionSubject` | the source of a model beside its result, with the views of the surface |
| `CSurfacePainter`, `CInspectedModel` | the views of a surface as vertex colours of a copy of the scene |
| `CSurfaceTransferReport` | what a conversion recorded about the textures it baked and the comparison with the source |
| `CModelPartImportance` | what of a model can be named as a part, and the edits of the parts (`CSurfacePart`) of an item of a pack project |

What a backend can do is in its `CStageCapabilities`. A backend without `directSourceImport` shows a source model through
`CSourceModelReader` and `CIStageModel::LoadBuilt()`, for which the cooker of its cook target must be loaded.

## Cook targets

A model that was converted is shown from the cooked files of the cook target of the window. The setting "Convert for" of the page
General (`cookTargets` of the preferences) names the engines that a conversion cooks for; without a choice it is every engine whose
cooker plugin is loaded. `CWorkbenchTargetWindowSet` holds the windows that show an asset with the backend of another target next to
the main window; the toggle "Target" of such a window changes its line. A model of several meshes is cooked into a scene, which target windows and
captures show as a whole. The photobooth has the field "Engine" for the same choice of a photo.

A large photo is drawn in tiles. The shadow maps are fitted to the whole picture for every tile
(`CIStageCaptureTarget::SetPictureExtents()`), and with the bloom on the tiles overlap by its reach, so the tiles meet without a seam.

## Cloth, hair and rig logic

`CModelRigFeatures` finds the documents that the asset converter writes beside a mesh, in the folder and the resource group of the
mesh, with any data store codec that is loaded:

| Document | Shown as |
|---|---|
| `<name>.gupcloth.<codec>` | the cloth is simulated with `CClothSolver` while a clip plays and takes the place of its sub meshes, through the `CIStageDeformedSurface` of the backend |
| `<name>.guphair.<codec>` | a line per strand that follows the joints; of a groom of more than 200000 points every n-th strand is drawn |
| `<name>.guprig.<codec>` | the controls that the clip has scalar tracks for, and those set by hand, move the joints and the morph targets |

All three are on. The toggles `cloth`, `hair` and `riglogic` of the stage view switch them; a toggle is offered when the model has the
feature. The console has `rig cloth on|off`, `rig hair on|off`, `rig logic on|off`, `rig control <name> <value>` and
`rig control reset`. The inspector of the model lists what was found. The cloth and the hair are hidden while the model is shown
without its materials, such as in the weight display.

## Pack projects

A pack project (`*.packproject.json`) says which assets go into which packs, for which platforms. Its operations, its plan and its
build are in `AssetConverterLib`; this library shows and edits it.

- Every edit is an operation of `CPackProjectOperations` that `CPackProjectSession` carries out: it has one undo history, whatever
  made the edit, and the history names who did it. The file is written by a save only.
- In every other workspace the menus of an asset link it to an item, add it as a new item or keep it for later. The tray of what
  was kept is a preference of the user and stays when the workbench is closed.
- "Publish" puts the built packs, the project and its own sources in the asset store. It asks before it replaces files that differ. With a store
  of another machine the files go to its service, which writes them; `packPublishFolder` of the asset sources names a folder on this computer in its place.
  "Restore the previous publication..." exchanges the publication with the one before it, after a question.
- The console command `pack` opens, saves, undoes, switches the view, links and runs an operation.
- The tools `packproject_*` of the agent access work on the open project: its folder is the tool root `packproject`, and an edit goes
  into the history of the session. This needs the store of the workbench itself; with a remote store in use the tools work on the
  projects of that service.
- The keys of signed and encrypted packs come from the credential store (`CPackCredentialKeySource`); a project has their names only.

## Reducing triangles

Edit, "Reduce triangles..." (with the importance of the parts when the model is the source of an item of the open pack project) opens a form over the 3D view: how many triangles stay (`25%`, `0.25`, `4000`), how far the surface may move,
whether the leaf cards of foliage are kept as cards that only lose triangles, and what happens to the textures (`auto`, `keep`, `rebake`, `newLayout`, or `off`) with their size and the
size of a pixel on the model at the nearest view. `CWorkbenchReduction` converts the source of the shown model with the post-processor `SimplifyMeshes`
of `AssetConverterLib` in the folder `reduce` of the cache and shows the result in the place of the model, with the camera as it is and the triangle
counts of both. The saved rig edits of the model are applied, as in every conversion of it.

- "Show original" and "Show reduced" switch between the two.
- "Save copy..." writes the reduced glTF with its textures into a new folder `<model>_<triangles>`. A folder that exists is refused.
- "Inspect..." opens the inspection of the surface, see below.
- "Keep for asset" puts the reduction into the import settings (`conversion-override`) of an asset of a store pack, in its working copy. It is published
  as a revision like the other changes.

A tree gets its cluster cards in the same conversion (`FoliageLevels` of `AssetConverterLib`): they are in the levels of the reduced model.

The model itself is never written. The console has `reduce <target> [<largest deviation>] [foliage=auto|on|off] [textures=<method>] [size=<texels>] [pixel=<metres>]`, `reduce original|reduced`,
`reduce save [<folder>]`, `reduce keep` and `reduce form|close`. The agent tool `mesh_reduce` reduces, switches the view and saves, into the
folder `reduced-models` of the cache only.

## Inspecting the surface

Edit, "Inspect surface..." shows the source of the model beside its result: that of the last reduction, else that of the last build of the item of
the open pack project whose source it is. Without a result the source stands alone. The two stay side by side while the camera turns.

| View | Shows |
|---|---|
| Shaded | the models as they are |
| Texel density | texels per length against the density that the nearest view needs: blue a quarter or less, green right, yellow twice, red four times or more. Without a pixel size the median of the result is the measure |
| Islands | a colour per connected area of the texture coordinates |
| Missed rays | red where the samples of the bake did not hit the source. It needs the picture `missedPicture` of the records of the conversion |
| Importance | blue 0, green 1, yellow 2.5, red 4. A part that is picked stays bright |

- The camera can be put at the places of `CSurfaceComparison`, from which the conversion compares the two; "Contact sheet" shows its pictures.
- The report gives triangles, density, islands, cover, missed samples and the differences that the conversion measured.
- The console has `surface open [<item>]|close|view|show|camera|part|sheet`, and `pack select <item>` shows the inspector of an item.

The painted models are copies without their animation. The models themselves are never written.

### Importance of parts

An item of a pack project can name parts of its model with an importance from 0 to 4, see `CSurfacePart` of `AssetConverterLib`:

```json
"parts": [ { "kind": "joint", "name": "head", "importance": 2 }, { "kind": "material", "name": "under*", "importance": 0 } ]
```

The view Importance sets it for the part that is picked, when the model is the source of an item of the open project. The inspector of the item lists the
parts that have one, where it can be changed or, with an empty value, taken away. Without a list heads and hands have 1.5. An edit is a step in the history of the project.

The inspector also has the triangles kept, the method and the size of the textures of the item, and, after a build, what was baked and compared.
