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
