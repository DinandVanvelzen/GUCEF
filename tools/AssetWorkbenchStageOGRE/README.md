# AssetWorkbenchStageOGRE

The stage backend of the asset workbench for Ogre 1.x: the plugin implements the stage interfaces of `tools/AssetWorkbenchLib`
(`CIWorkbenchStageBackend` and what it makes) and registers itself for the cook target `ogre`. The backend for OgreNext is
`tools/AssetWorkbenchStageOGRENEXT`; both can be loaded in one process.

| Class | Role |
|---|---|
| `COgreStageBackend`, `COgreWorkbenchStage` | the backend, and a scene with its camera, views, lights and render texture |
| `COgreStageModel` | a mesh file, a source model that Ogre imports, or a model that the cooker builds in memory |
| `COgreStageDeformedSurface` | the triangles of sub meshes with vertices that are written every time: the cloth of a model |
| `COgreStageScene`, `COgreStageMaterialPreview` | a scene file and a material on a shape |
| `COgreStageEffectsFeature`, `COgreStageParticlePreview`, `COgreStageEffectPreview`, `COgreStageCaptureEffects` | particles and effects on the stage and in a capture |

The sources of the effects are compiled into the OgreNext backend too, in the namespace of that module
(`AssetWorkbenchStageOGRE_ogreline.h`). What the lines do differently goes into `CStageEffectLine`, of which each module has its own
source file, so a change of the shared sources is built and tested for both lines.

With both backends in one process the lines share the thread that renders, which has one current graphics context. Every
call of a stage and of its objects that can make, change or destroy a resource of the graphics API activates the context of
its line first (`COgreRenderContextScope`; `TStageLineRenderContextScope` in the shared sources), also outside a frame.
