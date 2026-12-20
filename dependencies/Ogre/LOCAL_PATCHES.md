Local patches of Ogre in GUCEF
==============================

The vendored Ogre (14.6.3, Ogre 1.x, not Ogre-Next) differs from upstream in these places, each marked with a `DV edit`
comment. The parts of the release that are left out, the layout change of the media, the hand written equivalents of
the headers that the upstream CMake build generates (in `include/`), the Wayland module directories and the kept
`_CMakeLists.txt` files are described in `dependencies/README.txt`, which also has an upgrade checklist for the Vulkan
render system and the glslang plugin. The `DescriptionDetails` of `PlugIns/GLSLang/ModuleInfo.xml` and
`Tools/AssimpConverter/ModuleInfo.xml` (GUCEF files) summarize the edits of those modules.

Ogre core (OgreMain)
--------------------

1. **CPU features on Android without cpufeatures** (`OgreMain/src/OgrePlatformInformation.cpp`): the NDK library
   cpufeatures (`cpu-features.h`, `android_getCpuFeatures`, `android_getCpuFamily`) is not part of the build of this code
   base. The CPU features and family come from the target architecture at compile time: every 64-bit ARM CPU has NEON
   and VFP, the 32-bit ARM ABI of the NDK (armeabi-v7a) requires them, and the x86 ABIs have SSE up to SSE3.
   Markers: `/* DV edit: the NDK library cpufeatures (cpu-features.h) is not part of the build of this code base, the CPU is determined`
   and `/* DV edit: android_getCpuFeatures and android_getCpuFamily of the NDK library cpufeatures are replaced by the target architecture`
2. **No file access of its own** (`GUCEF_OGRE_NO_NATIVE_ARCHIVES`): Ogre does not read or write files by itself in this
   code base; resources are read through gucefVFS by the archive factories of `OgrePlugin_GucefVFS`. All of these are
   active when `GUCEF_OGRE_NO_NATIVE_ARCHIVES` is defined, which `include/OgreBuildSettings.h` (hand written) and the
   `ModuleInfo.xml` files of OgreMain and the BSPSceneManager plugin do.
   - `include/OgreBuildSettings.h` defines it. Marker: `/* DV edit: Ogre does not read or write files by itself in this code base. The archive factories for the`
   - `OgreMain/src/OgreRoot.cpp`: the FileSystem and Zip archive factories are not registered (the EmbeddedZip factory
     reads from memory only and stays), and the default log is created without a log file.
     Markers: `// DV edit: the file system and ZIP archive factories read from disk by themselves. With` and
     `// DV edit: the log goes to the application's logging, Ogre does not write a log file by itself`
   - `OgreMain/include/OgreRoot.h`: the plugin, configuration and log file names of the `Root` constructor default to
     empty, so a default constructed `Root` does not read or write files.
     Marker: `// DV edit: no plugin, configuration and log file names by default, so that a default constructed`
   - `PlugIns/BSPSceneManager/src/OgreQuake3Level.cpp`: debug builds do not write `Quake3Level.log` in the current
     directory (`dumpContents()`). Marker: `// DV edit: dumpContents writes Quake3Level.log in the current directory`
3. **Archive factories can be removed** (`OgreMain/include/OgreArchiveManager.h`, `OgreMain/src/OgreArchiveManager.cpp`):
   `removeArchiveFactory()` removes a factory when it is the one registered for its type, and `hasArchiveFactory()` tells
   whether an archive type is taken, so a plugin that registered an archive factory can take it out again when it is
   uninstalled. Archives the factory made that are still loaded must be unloaded before.
   Markers: `// DV edit: a plugin that registered an archive factory can take it out again when it is uninstalled.` and
   `// DV edit: see OgreArchiveManager.h` (twice)
4. **Skeletons with more bones than a submesh can address**: `OGRE_MAX_NUM_BONES` (256) is the limit of what one submesh
   addresses through its blend index map; a skeleton can have more bones.
   - `OgreMain/include/OgreConfig.h`: `OGRE_MAX_SKELETON_BONES` (1024), the limit of the bones of a skeleton.
     Marker: `// DV edit: the limit of the bones of a skeleton. The 256 above is the limit of what one submesh can address: it indexes the bones it uses`
   - `OgreMain/src/OgreSkeleton.cpp` (bone handle check) and `OgreMain/src/OgreEntity.cpp` (`boneHasVerts`, indexed by
     bone handle) use it. Markers: `// DV edit: OGRE_MAX_SKELETON_BONES, see OgreConfig.h` and
     `// DV edit: indexed by bone handle, not by blend index, so the size of a skeleton`
   - `OgreMain/src/OgreMesh.cpp`: a submesh that uses more than 256 bones is refused with an assertion message instead of
     getting wrong 8-bit blend indices; the mesh producers split such submeshes by bone subsets.
     Marker: `// DV edit: the blend indices are 8 bits, a submesh that uses more bones than that would silently get wrong indices`
   - `PlugIns/Assimp/src/AssimpLoader.cpp` (in `_load()` and in the prepare mode of item 8): `aiProcess_SplitByBoneCount`
     with a limit of `OGRE_MAX_NUM_BONES`, so Assimp splits such a mesh into one mesh per bone subset.
     Markers: `// DV edit: a submesh addresses its bones with 8 bits: a mesh that uses more bones than that is split by bone subsets`
     and `// DV edit: see _load()`

Assimp plugin (OgreCodec_Assimp, `PlugIns/Assimp/src/AssimpLoader.cpp`)
-----------------------------------------------------------------------

5. **Seeking from the current position and from the end** (`OgreIOStream::Seek()`): upstream seeks only from the start.
   The offset is taken as signed, as the stdio stream of Assimp does. The zip reader of Assimp seeks from the end to find
   the central directory of zip based formats (3MF).
   Marker: `// DV edit: also from the current position and from the end, with the offset taken as signed as the stdio`
6. **Buffer usage and shadow buffers of the mesh**: the vertex and index buffers take the usage and shadow settings of
   the mesh (`MeshManager::load()`, `setVertexBufferPolicy()`), as the mesh serializer does, instead of always static
   write only without a shadow; the defaults are the same. A shadow buffer lets tools read the geometry back on every
   render system. Markers: `// DV edit: the buffer usage and the shadow buffer that the mesh asks for (MeshManager::load(), setVertexBufferPolicy()),`
   and `mMesh->getIndexBufferUsage(), mMesh->isIndexBufferShadowed()); // DV edit` (twice)
7. **Tangents for normal maps** (not handled by upstream 14.6.3): the loader leaves `aiProcess_CalcTangentSpace` out for
   speed, but the NormalMap stage of the RTSS needs tangents, and without them a normal mapped surface renders almost
   black. `generateNormalMapTangents()` runs the step when a normal mapped mesh has no tangents; the tangents are written
   as `VET_FLOAT4` with the handedness in `w` (the shaders make the bitangent as `cross(normal, tangent) * w`) and go
   through the node transform as the positions do; `hasTangentsForMaterial()` gives a material whose meshes cannot have
   tangents (no UVs or normals) no NormalMap stage.
   Markers: `// DV edit: the loader leaves aiProcess_CalcTangentSpace out for speed, but the NormalMap stage of the RTSS needs tangents:`,
   `// DV edit: true when every mesh of the material has what the NormalMap stage needs; no tangents can be made without UVs`,
   `// DV edit: only with tangents (hasTangentsForMaterial())`, `// DV edit: the tangent goes through the node transform as the position does, and w carries the handedness: the`,
   and the short `// DV edit` markers at the `ReadFile` call, `bitang`, the `VES_TANGENT` element (`// DV edit: with parity`)
   and `normal` (`// DV edit: kept for the tangent`).
8. **Prepare mode** (`AssimpCodec::prepare()`, `_load()`): when `AssimpCodec::decode()` is given an `Any*`, it reads and
   post processes the file only (with the same options as a plain load) and stores the result (`PreparedImport`, the
   importer owns the scene) in it; it touches no Ogre object, so it can run on any thread. The caller binds the result
   as `_AssimpPrepared` in the user object bindings of the mesh, and `_load()` uses that scene instead of reading the
   file again, so only the creation of the Ogre objects stays on the thread of Ogre. The logger of Assimp is global and
   each loader makes and kills it; a counter of active prepares under a mutex keeps a loader that starts or ends from
   touching it while a prepare on another thread logs through it.
   Markers: `// DV edit: what the prepare mode of the codec makes of a file: the importer owns the scene`,
   `// DV edit: the logger of Assimp is global and a loader makes and kills it. While a file is read ahead on another thread (the`,
   `// DV edit: a file that was read ahead on another thread (the prepare mode of AssimpCodec::decode()) is used as it is: the`,
   `// DV edit: not while a file is being read ahead on another thread, which logs through it`,
   `// DV edit: the prepare mode. The output is an Any* that holds the resource group (a String) on the way in; the import of`
   Users: `tools/AssetWorkbenchLib` (`CModelView`, `CShowcaseView`).

AssimpConverter tool (OgreAssimpConverter, `Tools/AssimpConverter/main.cpp`)
----------------------------------------------------------------------------

9. **Linked plugin and FileSystem archives**: the converter is linked with `OgreCodec_Assimp` and installs its plugin
   object (`AssimpPlugin`) with `Root::installPlugin()` instead of loading `Codec_Assimp` from the PluginFolder of a
   `plugins.cfg`: the plugin libraries of this code base are named after their module (with the suffix `_d` in debug
   builds) and there is no `plugins.cfg`. Because of item 2 the Ogre core does not register the FileSystem archive
   factory, so the converter, which reads plain files, makes a `FileSystemArchiveFactory` and registers it with the
   `ArchiveManager` before it adds its resource location. Both objects are made before the `Root`, since the archives are
   destroyed with the `Root`.
   Markers: `#include "OgreAssimpLoader.h" // DV edit: the plugin object of OgreCodec_Assimp`,
   `#include "OgreFileSystem.h" // DV edit: FileSystemArchiveFactory`,
   `// DV edit: the converter is linked with the module OgreCodec_Assimp and installs its plugin object itself,`,
   `// DV edit: the Ogre core of this code base does not register the FileSystem archive factory by itself (the`,
   `root.installPlugin(&assimpPlugin); // DV edit: was root.loadPlugin(pluginDir + "/Codec_Assimp")` and
   `ArchiveManager::getSingleton().addArchiveFactory(&fileSystemArchiveFactory); // DV edit`

glslang plugin (OgrePlugin_GLSLangProgramManager, `PlugIns/GLSLang/src/OgreGLSLang.cpp`)
---------------------------------------------------------------------------------------

10. **glslang from its source tree** (`dependencies/glslang`):
    - `GlslangToSpv.h` is included as `SPIRV/GlslangToSpv.h`: in the source tree `SPIRV` is next to the directory
      `glslang`, not in `glslang/SPIRV` as in an installed glslang.
      Marker: `// DV edit: glslang is its source tree in this code base (dependencies/glslang), where GlslangToSpv.h is in SPIRV next to`
    - The default resource limits come from glslang (`GetDefaultResources()` of `glslang/Public/ResourceLimits.h`), which
      fills every field of `TBuiltInResource`, instead of a table completed with limits of 1 by `memset` and a size check
      for one layout of the structure.
      Marker: `// DV edit: the default limits of the glslang that is built with this plugin (glslang/Public/ResourceLimits.h), which`
    - The layout location of a uniform is read through `glslang::TType` of `glslang/Include/Types.h` instead of copies of
      the private layouts of `glslang::TQualifier` and `glslang::TType` of one glslang version.
      Markers: `// DV edit: the copies of the layouts of glslang::TQualifier and glslang::TType that were here read the layout location`
      and `const glslang::TType* utype = program.getUniformTType(i); // DV edit: the type of glslang itself, see above`

Vulkan render system (OgreRenderSystem_Vulkan, `RenderSystems/Vulkan`)
----------------------------------------------------------------------

Items 11 to 16 are items (1) to (6) of `dependencies/README.txt`, which also names the tests that fail without them.
Tests: `tests/guidriverOgre_TestApp` with `GUCEF_TEST_OGRE_RENDERER=Vulkan` and `tests/AssetWorkbenchLib_TestApp`, run on
lavapipe.

11. **No Vulkan device** (`src/OgreVulkanRenderSystem.cpp`, `initConfigOptions()`): upstream took `front()` of the empty
    list of devices when a Vulkan instance lists no device (a Vulkan driver whose GPU is not there), which is undefined;
    the option "Device" then has no value and no possible values.
    Marker: `// DV edit: without a Vulkan device (a Vulkan driver whose GPU is not there) the list is empty, and front() of an`
12. **Vertical sync of a window** (`include/OgreVulkanWindow.h`, `src/OgreVulkanWindow.cpp`): the window overrides
    `RenderWindow::setVSyncEnabled()` and `isVSyncEnabled()`, which it did not, so vsync could not be changed after the
    window was made and was reported off. `setVSync()` does not destroy the swap chain at once (with an image acquired
    that crashed the driver in the frames after) but sets `mSwapchainRecreationPending`, and `acquireNextImage()` makes
    it again, as for a swap chain that is out of date.
    Markers: `// DV edit: the vertical sync of the RenderWindow interface, which this window did not override, so that it could`,
    `///< DV edit: setVSync() or resize() asked for a new swap chain, made in acquireNextImage()`,
    `// DV edit: a new swap chain asked for by setVSync(), made as for one that is out of date (below)`,
    `// DV edit: the swap chain is made again with the next image it gives, in acquireNextImage(), as when it is out of`
13. **Clears and render passes** (`include/OgreVulkanRenderPassDescriptor.h`, `src/OgreVulkanRenderPassDescriptor.cpp`,
    `include/OgreVulkanRenderSystem.h`, `src/OgreVulkanRenderSystem.cpp`, `src/OgreVulkanWindow.cpp`,
    `src/OgreVulkanQueue.cpp`, `src/OgreVulkanTextureGpu.cpp`): upstream every render pass cleared its attachments when
    it began, and a clear only stored the values for the next pass, so a viewport that clears and draws nothing was
    never cleared, a pass after an earlier one on the same target in a frame (the GUI after the scene) wiped what was
    drawn before, and a draw after a change of target without the end of a frame went into the pass of the other target.
    - Every framebuffer has a second render pass that loads the attachments (`VulkanFrameBufferDescValue::mRenderPassLoad`,
      compatible with the clearing one, destroyed with it); the pass clears only when a clear is pending
      (`mClearPending`, `_setClearPending()`: new attachments, a swap chain image just acquired, a clear of the whole
      target asked for); depth is stored; both passes have a dependency on earlier writes to the attachments, for
      windows as well.
    - `VulkanRenderSystem::clearFrameBuffer()` begins the pass with the clear, or clears the area of the viewport inside
      the open pass with `vkCmdClearAttachments`, within the render area (`_getTargetWidth()`, `_getTargetHeight()`: a
      resized window keeps the size of its swap chain until it is made again); `_getClearColour()` gives the clear value
      for the format.
    - The render system ends the open pass of another target before it draws (`mOpenRenderPassDescriptor`,
      `beginRenderPassOfCurrentTarget()`).
    - A copy while a render pass is open (`VulkanQueue::getCopyEncoder()`, both overloads) and a texture made while a pass
      is open (`VulkanTextureGpu::createInternalResourcesImpl()`, `endAllEncoders()`) end the pass, which the next draw begins again with the loading
      render pass; upstream refused the copy, since a pass that began again cleared the target.
    Markers: the `/// DV edit:` comments at `mRenderPassLoad`, `mClearPending`, `_setClearPending()`,
    `_getTargetWidth()` and `_getClearColour()`; `// DV edit: stored, so that a later pass on the target this frame (mRenderPassLoad) has the depth of the earlier ones`;
    `// DV edit: the writes of an earlier pass on the attachments are done and visible before this pass loads, writes`;
    `// DV edit: attachmentDependency for all targets, the upstream dependencies of render textures after it`;
    `// DV edit: the render pass that loads the attachments, starting in the layout the passes leave them in; the`;
    `// DV edit: the render pass that loads the attachments`; `// DV edit: new attachments have no defined contents`;
    `// DV edit: the pass clears the attachments when a clear is pending (new contents), it loads them otherwise, so`;
    `/// DV edit: the render pass descriptor whose pass is open while the graphics encoder is open`;
    `/// DV edit: opens the pass of the current render target unless it is open, ending the open pass of another target first`;
    `// DV edit: the pass of the current target, also when the pass of another target is open (the upstream code`;
    `mOpenRenderPassDescriptor = ...; // DV edit` (twice); `// DV edit: upstream only stored the clear values for the next pass, which clears when it begins. A viewport that`;
    `// DV edit: the image just acquired has no defined contents for this frame: its first pass clears it`;
    `// DV edit: a copy while a render pass is open (a GUI that makes geometry while it draws) ends the pass, which the` (twice);
    `// DV edit: a texture made while a render pass is open ends the pass, which the next draw begins again with the`
14. **Dynamic viewport** (`src/OgreVulkanRenderSystem.cpp`, `getPipeline()` and the draw): the viewport is dynamic
    pipeline state, set with `vkCmdSetViewport` after the pipeline is bound (upstream master made the same change
    later). The pipeline cache is keyed by the handle of the render pass and not by the viewport, and the handle of the
    render pass of a destroyed render texture can come back for that of a new texture of another size, which then drew
    with the viewport of the old one.
    Markers: `// DV edit: the viewport is dynamic state, as upstream later made it, and is set when the pipeline is bound. The`
    and `vkCmdSetViewport( cmdBuffer, 0u, 1u, &mVkViewport ); // DV edit: see getPipeline`
15. **Framebuffers, render passes and pipelines destroyed after the frame** (`include/OgreVulkanQueue.h`,
    `src/OgreVulkanQueue.cpp`, `src/OgreVulkanRenderPassDescriptor.cpp`, `include/OgreVulkanRenderSystem.h`,
    `src/OgreVulkanRenderSystem.cpp`): `VulkanRenderPassDescriptor::destroyFbo()` destroyed the framebuffers, image views
    and render passes of a render target at once, also while command buffers that were recorded or submitted and not yet
    executed used them, which crashes lavapipe in its execution thread. They go to the graveyard of the frame
    (`queueFramebufferForDeletion()`, `queueRenderPassForDeletion()`, `queueForDeletion()`). `clearPipelineCache()`
    queues the pipelines (`queuePipelineForDeletion()`) instead of destroying them, and the cache keeps the render pass
    of every pipeline (`mPipelineCache` holds a pair), so that the pipelines of a destroyed render pass are dropped
    (`notifyRenderPassDestroyed()`); upstream kept them, and a new render pass with the same handle, also one with other
    attachment formats, was given the pipeline of the old one. Upstream master (after 14.6.3) queues framebuffers, image
    views and render passes, but does not drop the cached pipelines of a destroyed render pass and destroys them at once
    in `clearPipelineCache()`, so this edit has to be carried over on an upgrade.
    Markers: `///< DV edit: as the samplers` (framebuffer, render pass and pipeline graveyards), the `/// DV edit:`
    comments at `queueFramebufferForDeletion()`, `queueRenderPassForDeletion()` and `queuePipelineForDeletion()`,
    `// DV edit: see the declaration` at their definitions,
    `// DV edit: pipelines, framebuffers before the views they are made of, and the render passes`,
    `// DV edit: pipelines are cached by the handle of the render pass they were made for`,
    `// DV edit: the objects go when the work of the frame is done: command buffers that are recorded or submitted`,
    `/// DV edit: with the render pass each pipeline was made for (see notifyRenderPassDestroyed)`,
    `/// DV edit: a render pass goes: the cached pipelines made for it are dropped and go with the frame, as a new render`,
    `// DV edit: the pipelines go when the work of the frame is done, as command buffers that are recorded or submitted`
16. **Depth and stencil state in the pipeline hash** (`src/OgreVulkanRenderSystem.cpp`, `getPipeline()`): upstream did
    not hash the depth and stencil state, so a pass was given the pipeline of an earlier pass with another depth test.
    Marker: `// DV edit: the depth and stencil state are part of the pipeline: without them a pass drew with the depth test of`
17. **Images, image views and samplers destroyed after the frame** (`include/OgreVulkanQueue.h`,
    `src/OgreVulkanQueue.cpp`, `src/OgreVulkanTextureGpu.cpp`, `src/OgreVulkanTextureGpuManager.cpp`,
    `include/OgreVulkanRenderSystem.h`, `src/OgreVulkanRenderSystem.cpp`): upstream destroyed the image and view of a
    texture and a sampler at once, also while frames that use them were still to be executed. They go to the graveyard
    of the frame (`PerFrameData::ImageGrave`, `mSamplerGraveyard`, `queueForDeletion()`, `queueSamplerForDeletion()`),
    and the render system drops the descriptor sets made with them, since a new view or sampler can get the same handle
    (`notifyImageViewDestroyed()`, `retireSampler()`, `dropDescriptorSets()`: the descriptor pool is made anew and the
    old one goes with the frame). Without a Vulkan render system with a device (at shutdown) a sampler is destroyed at
    once, as upstream. Not listed in `dependencies/README.txt`.
    Markers: `/// DV edit: images and their views that go when the work of the frame is done, as the buffers`,
    `///< DV edit: samplers that go when the work of the frame is done`, the `/// DV edit:` comments at
    `queueForDeletion()`, `queueSamplerForDeletion()`, `notifyImageViewDestroyed()`, `retireSampler()` and
    `dropDescriptorSets()`, `// DV edit: see the declaration` at their definitions,
    `// DV edit: and the images and their views (see queueForDeletion)`,
    `// DV edit: the view and the image go when the work submitted so far is done (the comment above assumed so, the`,
    `#include "OgreVulkanRenderSystem.h" // DV edit: retireVulkanSampler()`,
    `// DV edit: a sampler that goes is destroyed when the work of the frame is done, through the render system, which drops`
    and `retireVulkanSampler( mDevice, mVkSampler ); // DV edit: see above`
18. **Texture read back waits for the copy** (`src/OgreVulkanTextureGpu.cpp`, after `vkCmdCopyImageToBuffer`): the
    device is stalled (submit and wait until idle) before the staging buffer is read. Upstream only submitted, so the
    pixels read were at times those from before the copy (the draws of the frame missing, or the old contents of the
    buffer). Not listed in `dependencies/README.txt`.
    Marker: `// DV edit: the copy, and the work before it that drew into the texture, are done before the staging buffer is`
19. **Window resize and read back** (`src/OgreVulkanWindow.cpp`, `resize()` and `copyContentsToMemory()`): the swap
    chain gets the new size at once when the window is between frames (an image acquired, nothing drawn into it yet),
    with the next image otherwise; upstream waited until it was out of date, so frames after a resize had the old size
    while the window reported the new one. `copyContentsToMemory()` throws `ERR_INVALIDPARAMS` for a box outside the
    image of the swap chain; upstream copied outside the image, which crashed the driver. Not listed in
    `dependencies/README.txt`.
    Markers: `// DV edit: the swap chain gets the new size at once when the window is between frames (an image acquired,`
    and `// DV edit: the box must be inside the image of the swap chain, which has the size of the window only once the`

Tests: `tests/guidriverOgre_TestApp` (OpenGL and Vulkan), `tests/AssetWorkbenchLib_TestApp` (Vulkan runs on lavapipe),
`tests/OgreTools_TestApp` (the tools, the Assimp codec and its prepare mode, the glTF round trips).

Build settings header (`include/OgreBuildSettings.h`)
-----------------------------------------------------

20. **Guard against the OgreNext define** (`include/OgreBuildSettings.h`, a GUCEF made file and not an upstream file): the
    file begins with an `#error` when the macro `Ogre` is defined. The OgreNext line is compiled with `Ogre=OgreNext`
    (its namespace is renamed); a module that sees the headers of this line with that define would bind to symbols of the
    wrong line. `OgreConfig.h` (and so `OgrePrerequisites.h`) includes `OgreBuildSettings.h`, so the guard fires for any
    module that mixes the two lines.
    Marker: `/* DV edit: Ogre 1.x headers are compiled without the define Ogre. The OgreNext line is compiled with Ogre=OgreNext, which`

Skinning (OgreMain and Components/RTShaderSystem)
-------------------------------------------------

21. **Skinning and vertex animation decided apart** (`OgreMain/include/OgreEntity.h`, `OgreMain/src/OgreEntity.cpp`,
    `OgreMain/src/OgreSubEntity.cpp`): `Entity::calcVertexProcessing()` gives a `VertexProcessing` instead of a bool. An
    entity with morphs or poses whose programs skin and do not blend poses has the poses blended by the CPU and the bones
    by the GPU; upstream put all of it on the CPU. A program that skins and is used while the CPU skins (another
    material of the entity does not skin) gets the transform of the node for every bone it can address; upstream passed
    one matrix, so the others were those of the renderable drawn before. A sub mesh without bone assignments gets the
    transform of the node, and its program is not asked whether it skins.
    Markers: `// DV edit: where the bones and the morphs or poses are blended, see calcVertexProcessing()`,
    `/// DV edit: the vertex processing of the current active scheme`, the `// DV edit` ends of lines and
    `// DV edit: the vertex programs can skip the morphs or poses and still skin` in `Entity::updateAnimation()`,
    `// DV edit: skinning and morph or pose animation are counted apart, upstream had one answer for both, so a program`,
    `// DV edit: the program of a sub mesh without bone assignments has nothing to skin; upstream asked it to`,
    `// hardware morph animation, or DV edit: morphs of the CPU that the vertex program skins`,
    `// DV edit: a sub mesh without bone assignments has no bones to pass; upstream passed nothing then, so its`,
    `// DV edit: the vertices are skinned already, a program that skins must not move them again: every bone it` and
    `// DV edit: see getWorldTransforms()`
22. **Normals of overlapping poses** (`OgreMain/src/OgreEntity.cpp`, `finalisePoseNormals()`): where the weights of the poses
    of a vertex add up to more than one, the surplus of the normal of the mesh is taken away, so the changes of the
    poses add up as their position offsets do. Upstream only normalised the sum, which averaged the poses.
    Marker: `// DV edit: poses whose weights add up to more than one take the surplus of the base normal away again, so that`
23. **Normalised blend weights on the CPU** (`OgreMain/src/OgreMesh.cpp`, `softwareVertexBlend()`): weights of the types
    `VET_UBYTE4_NORM` and `VET_USHORT4_NORM` or `VET_USHORT2_NORM`, which `MeshManager::setBlendWeightsBaseElementType()`
    selects, are converted to floats in blocks; upstream read their bytes as floats.
    Markers: `// DV edit: the skinning functions read floats, normalised integers (MeshManager::setBlendWeightsBaseElementType())`
    and `// DV edit: see above; in blocks, so the converted weights need no buffer of the size of the mesh`
24. **256 bones and skinned tangents in the shader generator** (`Components/RTShaderSystem/src/OgreShaderExHardwareSkinning.cpp`,
    `OgreShaderExHardwareSkinningTechnique.h`, `OgreShaderExHardwareSkinningTechnique.cpp`, `OgreShaderExLinearSkinning.h`,
    `OgreShaderExLinearSkinning.cpp`, `OgreShaderExDualQuaternionSkinning.h`, `OgreShaderExDualQuaternionSkinning.cpp`):
    `hardware_skinning` takes 256 bones, upstream refused the limit itself. The tangents turn with the bones when the pass has a normal
    map stage, or with the word `tangents` after the type; upstream left them in the binding pose.
    Markers: `// DV edit: the limit itself is allowed, 8 bit indices address 256 bones`,
    `// DV edit: a normal map of the pass reads the tangents`,
    `// DV edit: "tangents" after the type: the tangents are skinned without a normal map stage`,
    `// DV edit: a stage other than the normal map reads the tangent`, `// DV edit: the tangent of a normal map turns with the bones`,
    `/// DV edit: whether the tangents are skinned: the parameter "tangents" asks for it, a normal map needs it`,
    `/** DV edit: adds the calculations for the tangent, the handedness in w stays as it is */`,
    `/// DV edit: whether the script asked for the tangents`, `// DV edit: as the normal`,
    `// DV edit: the tangent lies in the surface, it follows the rotation` and the `// DV edit` ends of lines

Compressed textures (RenderSystems/GL3Plus and RenderSystems/GLES2)
-------------------------------------------------------------------

25. **Upload of compressed sRGB textures** (`RenderSystems/GL3Plus/src/OgreGL3PlusTextureBuffer.cpp`,
    `RenderSystems/GLES2/src/OgreGLES2HardwarePixelBuffer.cpp`, `RenderSystems/GLES2/src/OgreGLES2Texture.cpp`): the format of the
    upload is the one that the texture was made with. Upstream passed the linear format, so OpenGL refused the data of a
    BC7 texture with hardware gamma and the texture stayed empty.
    Markers: `// DV edit: the format the texture was made with. Upstream left the sRGB of the texture out: with` and
    `// DV edit: the internal format, with the sRGB of the texture, as for the other types`
26. **sRGB formats of compressed textures** (`RenderSystems/GL3Plus/src/OgreGL3PlusPixelFormat.cpp`,
    `RenderSystems/GLES2/src/OgreGLES2PixelFormat.cpp`, `RenderSystems/Vulkan/src/OgreVulkanMappings.cpp`): ETC2 (all three), S3TC
    (GLES2, where the driver has the extension) and BC7 and ASTC (Vulkan) take their sRGB format for a texture with hardware
    gamma. Upstream gave the linear format, so the colours of such a texture were too light. The edit of
    Vulkan is not covered by a test.
    Markers: `// DV edit: ETC2 with its sRGB formats, upstream left them out`,
    `// DV edit: S3TC with its sRGB formats, which are an extension of their own; upstream left them out`, `// DV edit: S3TC, as above`,
    `// DV edit: the sRGB formats of S3TC are an extension` and
    `// DV edit: BC7, ETC2 and ASTC with their sRGB formats, upstream gave the linear ones`
27. **ETC2 as a capability of OpenGL ES** (`RenderSystems/GLES2/src/OgreGLES2RenderSystem.cpp`): OpenGL ES 3 has ETC2 without any
    extension, and WebGL has it only with one. Upstream looked for it after it had found another compression extension, and
    took it for granted in WebGL 2. The case of WebGL is not covered by a test.
    Markers: `// DV edit: ETC2 is part of OpenGL ES 3, also where none of the extensions exists; in WebGL it is an extension` and
    `// DV edit: see above`
31. **Hardware gamma of BGRA textures in OpenGL ES** (`RenderSystems/GLES2/src/OgreGLES2Texture.cpp`): a texture with pixels in
    the BGRA order and hardware gamma is made as RGBA. Upstream made it in the linear BGRA format, because there is no sRGB one,
    so its colours were too light.
    Marker: `// DV edit: OpenGL ES has no sRGB format in the BGRA order`

Normal maps of two channels (Components/RTShaderSystem)
-------------------------------------------------------

28. **Normal maps with x and y only** (`Components/RTShaderSystem/src/OgreShaderExNormalMapLighting.h`,
    `Components/RTShaderSystem/src/OgreShaderExNormalMapLighting.cpp`, `Components/RTShaderSystem/data/SGXLib_NormalMap.glsl`):
    `normal_map tangent_space two_channel true` computes z from x and y, which BC5 textures need. Upstream reads the blue
    channel, which is 0 in them. x is red times alpha: BC5 has an alpha of 1, and a BC3 texture with x in alpha and red at 1 is
    read by the same stage.
    Markers: `// DV edit: textures with x and y only`, `// DV edit: a texture with x and y only has no z to read`,
    `/** DV edit: whether the texture holds x and y only (BC5): z is computed from them */`, `/// DV edit: see isTwoChannel()` and
    `// DV edit: a texture that holds x and y only (BC5), z is computed from them`
29. **Parameters of a normal map stage** (`Components/RTShaderSystem/src/OgreShaderExNormalMapLighting.cpp`): the name and the
    value of a parameter of `normal_map` are read one after the other. Upstream read both in the arguments of one call, whose
    order is not specified: the value was taken for the name with GCC, and every parameter was refused.
    Marker: `// DV edit: the order in which the arguments of a call are evaluated is not specified`
30. **BC1, BC2 and BC3 in DDS files with the DX10 header** (`OgreMain/src/OgreDDSCodec.cpp`): upstream knew their DXGI codes
    only from the older FourCC header and refused the file. As with BC7 the sRGB code is read as the linear one: hardware
    gamma comes from the material.
    Marker: `// DV edit: BC1, BC2 and BC3 with the DX10 header`

Packed vertices (OgreMain)
--------------------------

32. **Static geometry of packed meshes** (`OgreMain/src/OgreStaticGeometry.cpp`): normals and tangents of the type
    `VET_INT_10_10_10_2_NORM`, which the asset cooker and the MeshUpgrader of Ogre write, are turned with the geometry in that type.
    Upstream read three floats from the 4 bytes of the element, and wrote as many.
    Marker: `// DV edit: normals and tangents with 10 bits per component`

Lighting with metalness and roughness (RT Shader System)
--------------------------------------------------------

33. **Emissive and ambient colour** (`Components/RTShaderSystem/src/OgreShaderCookTorranceLighting.cpp`): upstream multiplied
    the derived scene colour, emissive included, by the diffuse colour of the surface, so a black surface did not glow, and
    wrote black when the render state has no light. The emissive colour is added as it is and the ambient light falls on the
    surface with and without lights. Test: `tests/AssetWorkbenchStageConformance_TestApp`
    (`TestAssetWorkbenchRenderComparison.cpp`).
    Marker: `// DV edit: the emissive colour is added as it is`

34. **The map of the metal and roughness lighting in a texture unit** (`Components/RTShaderSystem/src/OgreShaderCookTorranceLighting.h`
    and `.cpp`): `lighting_stage metal_roughness texture_unit <name> [occlusion]` reads the map from the texture unit of that name of
    the pass, with its texture coordinate set and its transform; with `occlusion` the red channel weakens the ambient light.
    Upstream has `lighting_stage metal_roughness texture <file>` only, which always reads the first set without a transform.
    Test: `tests/assetcookerOGRE_TestApp` (`TestCookedRendering.cpp`).
    Markers: `// DV edit: the map in a texture unit of the pass`, `// DV edit: transformed coordinates are not those of the set`,
    `// DV edit: the transform of the texture unit`

Texture units and alpha test (RT Shader System)
-----------------------------------------------

35. **The transform of the normal map** (`Components/RTShaderSystem/src/OgreShaderExNormalMapLighting.h` and `.cpp`): the
    normal map stage reads its coordinates with the scale, scroll and rotation of its texture unit. Upstream left them out, so the
    normals did not follow the base colour. Test: `tests/assetcookerOGRE_TestApp` (`TestCookedRendering.cpp`).
    Markers: `// DV edit: the transform of the texture unit`,
    `// DV edit: the coordinates with the transform of the texture unit are not those of the set`

36. **Alpha to coverage** (`Components/RTShaderSystem/src/OgreShaderFFPAlphaTest.h` and `.cpp`,
    `data/FFPLib_AlphaTest.glsl`): for a pass with `alpha_to_coverage` on a target with samples the alpha is spread to a ramp
    of one pixel around the alpha test value, so that the samples follow the edge. Without samples, and for functions that do not keep the
    larger alpha, the test cuts off as upstream does. Test: `tests/assetcookerOGRE_TestApp` (`TestCookedRendering.cpp`).
    Markers: `// DV edit: the edge of the mask in the samples of the pixel`,
    `// DV edit: without samples the mask is cut off as without alpha to coverage`

37. **The filter of a clamped texture unit** (`OgreMain/src/OgreTextureUnitState.cpp`): a unit that sets its addressing mode and no
    filter keeps the filter of the default sampler. Upstream gave it a sampler of its own with the filter of a new sampler,
    whatever the default of the application was. Test: `tests/pluginglueOGRE_TestApp` (`TestTextureSampling.cpp`).
    Marker: `// DV edit: the filter of the default sampler stays until the unit sets one`

38. **Linear colours without the metal and roughness lighting** (`Components/RTShaderSystem/src/OgreShaderFFPColour.h` and `.cpp`):
    `colour_stage ffp linear` makes the programs of a pass work with linear colours and encode the result for a target that does not
    take linear ones. Upstream only does so with `lighting_stage metal_roughness`, so an unlit pass with a `gamma` texture is
    drawn too dark. Test: `tests/assetcookerOGRE_TestApp` (`TestCookedRendering.cpp`).
    Markers: `// DV edit: linear colours`, `// DV edit: 'colour_stage ffp linear'`

39. **Anisotropy only with the anisotropic filter** (`RenderSystems/GL3Plus/src/OgreGL3PlusTextureManager.cpp`,
    `RenderSystems/GL/src/OgreGLRenderSystem.cpp`, `RenderSystems/GLES2/src/OgreGLES2RenderSystem.cpp`,
    `RenderSystems/Vulkan/src/OgreVulkanTextureGpuManager.cpp`): a sampler with a point, bilinear or trilinear filter sets an anisotropy
    of 1, as the Direct3D 11 render system does. Upstream passes the default anisotropy on, so a unit that asks for the bilinear filter
    is sampled with it. The software rasteriser of Mesa then blurs a texture with a point filter, and takes minutes for the clouds of
    the sky: it walks the whole footprint of a sample, which has no bound inside a loop of a shader, where the texture coordinates of
    neighbour pixels are unrelated. Tests: `tests/pluginglueOGRE_TestApp` (`TestMaterialGraphPixelStage.cpp`, `TestSky.cpp`),
    `tests/AssetWorkbenchStageOGRE_TestApp`.
    Marker: `// DV edit: anisotropy only with the anisotropic filter`

40. **EGL display shared with other users** (`RenderSystems/GLSupport/include/EGL/OgreEGLSupport.h`,
    `RenderSystems/GLSupport/src/EGL/OgreEGLSupport.cpp`): `eglTerminate()` ends the display of an EGL device for every user of it in
    the process (OgreNext on the same device, or the driver itself). The support asks for a display that counts its users
    (`EGL_TRACK_REFERENCES_KHR`). Drivers without this give the ordinary display, which stays initialised; the EGL library then
    stays loaded too, because threads of the driver can still run its code after the module of the render system is gone.
    Markers: `// DV edit: prefer a display that counts its users`, `// DV edit: a display that counts its users`,
    `// DV edit: a device display that does not count its users`, `// DV edit: a display that stays initialised`

41. **The DotScene plugin installed more than once** (`PlugIns/DotScene/include/OgreDotSceneLoader.h`,
    `PlugIns/DotScene/src/DotSceneLoader.cpp`): the module has one plugin object, and loading the module under a second name
    installs that object again. Upstream then makes a second codec, fails to register it, and deletes it twice when the plugin is
    taken out. The installs are counted: the first registers the codec and the last removes it. Test: `tests/OgreTools_TestApp`
    (`TestDotScene.cpp`).
    Markers: `// DV edit: the module has one plugin object`, `// DV edit: one codec for all installs`,
    `// DV edit: the codec goes with the last install`

42. **Debug groups with several windows** (`RenderSystems/GL3Plus/include/OgreGL3PlusRenderSystem.h`,
    `RenderSystems/GL3Plus/src/OgreGL3PlusRenderSystem.cpp`): the debug groups of OpenGL belong to a context. A render target opens
    its group before its own context is current, so upstream leaves the group open in the context of the window before and closes
    one that the new context does not have (`GL_STACK_UNDERFLOW`). The open groups move along with a change of the context.
    Markers: `/// DV edit: the names of the open debug groups`, `// DV edit: debug groups belong to a context`,
    `// DV edit: see _switchContext`

43. **Programs deleted while another window is current** (`RenderSystems/GL3Plus`: `OgreGL3PlusRenderSystem.h` / `.cpp`,
    `OgreGL3PlusStateCacheManager.h` / `.cpp`, `src/GLSL/src/OgreGLSLShader.cpp`, `src/GLSL/src/OgreGLSLMonolithicProgram.cpp`):
    with a driver that has shaders per context (the software rasteriser), Mesa frees the shaders that a context has of a program
    deleted in another context at the next flush of the context and unbinds its shaders for it, but its cache takes the shader
    that was drawn with last for bound. The next draw with that shader has none and crashes (seen with Mesa 22.3 and 23.2, not
    with 26.2). Every context is told of deletions elsewhere; when it is current again it flushes and draws a discarded point
    with another program first. Only with Mesa. Test: `tests/AssetWorkbenchStageConformance_TestApp`
    (`TestAssetWorkbenchCrossTarget.cpp`) with such a Mesa.
    Markers: `/// DV edit: a program was deleted while another context was current`, `// DV edit: added, see the header`,
    `// DV edit: see GL3PlusRenderSystem::_rebindDriverShaders`

44. **The ambient light in linear programs** (`OgreMain/src/OgreGpuProgramParams.cpp`): programs with linear colours decode the colours
    of the pass, and upstream decodes the ambient light of the scene with them, while the colours of the lights are taken as they are.
    An ambient light of 0.5 then gives less than half of the light of a directional light of 0.5. The ambient light is linear as the
    other lights are, and only the colours of the pass are decoded.
    Test: `tests/AssetWorkbenchStageConformance_TestApp` (`TestAssetWorkbenchRenderComparison.cpp`).
    Marker: `// DV edit: the ambient light is linear as the other lights are`

45. **Values of any type across plugins** (`OgreMain/include/OgreAny.h`, `PlugIns/Assimp/src/AssimpLoader.cpp`): `any_cast()` compares the names of the types.
    Upstream uses `type_info::operator==`, which clang 14 reduces to a comparison of the addresses in C++23 (`if consteval` in the
    standard library), and a plugin that is loaded with symbols of its own has `type_info` objects of its own: every value that
    crosses into a codec or loader plugin then throws `std::bad_cast`.
    Tests: `tests/OgreTools_TestApp` (`TestAssimpCodec.cpp`), `tests/assetcookerOGRE_TestApp`.
    Marker: `// DV edit: types are compared by name`

46. **The platform of the EGL display** (`RenderSystems/GLSupport/include/EGL/OgreEGLSupport.h`,
    `RenderSystems/GLSupport/src/EGL/OgreEGLSupport.cpp`, `RenderSystems/GLSupport/src/EGL/X11/OgreX11EGLSupport.cpp`,
    `RenderSystems/GLSupport/src/EGL/Wayland/OgreWaylandEGLSupport.cpp`): upstream passes the connection to `eglGetDisplay()`, which
    takes it for one of the platform that the environment variable `EGL_PLATFORM` names. Desktops of Wayland can set it to `wayland`:
    the driver then uses an X11 connection as one of Wayland and crashes. `eglGetPlatformDisplay()` is told the platform.
    Markers: `// DV edit: the platform that mNativeDisplay is of`, `// DV edit: eglGetDisplay() takes the native display`,
    `// DV edit: EGL_PLATFORM_X11_KHR`, `// DV edit: EGL_PLATFORM_WAYLAND_KHR`
47. **The first EGL device that works** (`RenderSystems/GLSupport/src/EGL/OgreEGLSupport.cpp`, `getGLDisplay()`): without a
    display, upstream takes the first EGL device that is listed and fails when it cannot be initialized. Mesa lists the cards
    in `/dev/dri` before its software renderer, also those that the user has no permission for, so drawing in software was not
    possible on such a machine. The devices are tried in their order and the first that initializes is used; a device display
    already initialized in the loop is not initialized a second time.
    Marker: `// DV edit: a listed device can be one that this user may not open; the next one, such as the software renderer,`

48. **Factories of a particle plugin that is unloaded while Root lives** (`OgreMain`: `OgreParticleSystemManager.h` / `.cpp`,
    `OgreParticleSystem.h` / `.cpp`; `PlugIns/ParticleFX/src/OgreParticleFXPlugin.cpp`): upstream can only add emitter, affector and
    renderer factories. The manager kept the addresses of the deleted ones, and the templates and particle systems their emitters,
    affectors and renderers. `removeEmitterFactory()`, `removeAffectorFactory()` and `removeRendererFactory()` destroy what the
    factory made in all templates and systems and forget it. A system without a renderer is not drawn.
    Test: `tests/pluginglueOGRE_TestApp` (`TestLiveRootPlugins.cpp`).
    Markers: `/** DV edit: added. Takes a factory out again`, `DV edit: added. Internal, for ParticleSystemManager`,
    `/// DV edit: the templates and the particle systems`, `// DV edit: for getAllSystems()`,
    `DV edit: which a system can be without`, `// DV edit: the manager is told`, `// DV edit: added, see the header`

49. **The render system of a plugin that is unloaded** (`OgreMain`: `OgreRoot.h` / `.cpp`; the plugin sources of
    `RenderSystems/Direct3D9`, `Direct3D11`, `GL`, `GL3Plus`, `GLES2`, `Vulkan`): upstream deletes the render system and leaves its
    address in `Root::getAvailableRenderers()`, where the next search by name reads it. The plugins call
    `Root::removeRenderSystem()` first.
    Test: `tests/pluginglueOGRE_TestApp` (`TestLiveRootPlugins.cpp`, GL3Plus and Vulkan).
    Markers: `/** DV edit: added. Takes a render system out`, `// DV edit: Root is told, it kept the address in its list`

50. **Reading a Vulkan buffer that was filled by a copy** (`RenderSystems/Vulkan/src/OgreVulkanHardwareBuffer.cpp`, `copyData()`):
    upstream records a copy on the GPU only. A buffer with a shadow buffer is read from the shadow buffer, which kept what the memory
    held before (NaN or arbitrary numbers, for example the vertex positions of a mesh whose buffers were reorganised), and a
    buffer of the usage `HBU_GPU_TO_CPU` is read before the copy is done. The shadow buffer gets the data as well, and a buffer
    that is read back is written by the CPU, as `writeData()` does.
    Test: `tests/guidriverOgre_TestApp` (`TestOgreWindow.cpp`, with `GUCEF_TEST_OGRE_RENDERER=Vulkan`).
    Markers: `// DV edit: a buffer that is read back`, `// DV edit: what is read from this buffer is read from the shadow buffer`

51. **Windows after the last one was closed** (`RenderSystems/GLSupport`: `OgreGLContext.h`, `OgreGLRenderSystemCommon.h` / `.cpp`,
    the GLX and EGL contexts, `createResting()`; the shutdown and `_switchContext()` of `GL`, `GL3Plus` and `GLES2`): the context of the
    last window left with its textures, buffers and programs, and the next window crashed in `_switchContext()`. A context without a
    window, which shares the objects, is the main context from then on. It needs OpenGL 3.0 with GLX and
    `EGL_KHR_surfaceless_context` with EGL. Without it (Windows and macOS have none here) the next window draws, and what was loaded
    before has to be loaded again. A context is unregistered before its native context is destroyed.
    Test: `tests/guidriverOgre_TestApp` (`TestOgreWindow.cpp`).
    Markers: `DV edit: added. A context without a window`, `// DV edit: first, because the resting context`,
    `destroyRestingContext(); // DV edit`, `// DV edit: there is no context to unbind them from`

52. **The last mipmap level of a texture on OpenGL ES** (`RenderSystems/GLES2/src/OgreGLES2Texture.cpp`, `_createGLTexResource()`):
    `GL_TEXTURE_MAX_LEVEL` was the number of mipmaps plus one, a level that the texture does not have. A compressed texture whose
    mipmaps end before the size of 1 is incomplete then and reads black, such as the atlas of an impostor. It is the number of the
    last level, as in `GL3Plus`. Test: `tests/assetcookerOGRE_TestApp` with `GUCEF_TEST_OGRE_GLES2=1`.
    Marker: `// DV edit: the number of the last level`

Tests: `tests/pluginglueOGRE_TestApp` (`TestHardwareSkinning.cpp`, `TestTextureSampling.cpp`) and
`tests/assetcookerOGRE_TestApp` (`TestCookedRendering.cpp`; with `GUCEF_TEST_OGRE_GLES2=1` and the plugin `OgreRenderSystem_GLES2`
beside the others it draws with OpenGL ES, without a display as well).
