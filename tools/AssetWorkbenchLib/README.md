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

What a backend can do is in its `CStageCapabilities`. A backend without `directSourceImport` shows a source model through
`CSourceModelReader` and `CIStageModel::LoadBuilt()`, for which the cooker of its cook target must be loaded.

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
