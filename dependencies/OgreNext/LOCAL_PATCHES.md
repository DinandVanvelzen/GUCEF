Local patches of OgreNext in GUCEF
==================================

The vendored OgreNext (branch v3-0 at 4c97d03a2c2b94281013d5ba6124dbd7ec375ebd, version 3.0.0, not Ogre 1.x) differs
from upstream in these places, each marked with a `DV edit` comment. The parts of the tree that are left out, the layout
change of the media, the hand written equivalents of the generated headers (in `include/`) and the kept
`_CMakeLists.txt` files are described in `dependencies/README.txt`.

Source archive: https://github.com/OGRECave/ogre-next/archive/4c97d03a2c2b94281013d5ba6124dbd7ec375ebd.tar.gz,
sha256 of the `.tar.gz` 7ce98950058a0be9db0a941be3c0a14a2df3ca3adbafb56797347f520896f5c6. Licence: MIT (`COPYING`).

Switches: `GUCEF_OGRENEXT_NO_NATIVE_FILES` (all platforms) and `GUCEF_OGRENEXT_NO_X_DIALOG` (Linux), both defined in
`include/OgreBuildSettings.h`.

Each entry names the file, the edit and its reason; the `DV edit` comment at the edit is the marker to search for.

OgreNext core (OgreMain)
------------------------

1. **No file access of its own** (`GUCEF_OGRENEXT_NO_NATIVE_FILES`): OgreNext reads and writes no files by itself in this
   code base; resources are read through gucefVFS.
   - `OgreMain/src/OgreRoot.cpp`: no FileSystem archive factory (`mFileSystemArchiveFactory` is set to null explicitly);
     the default log is created without a log file. Marker: `DV edit`
   - `OgreMain/include/OgreRoot.h`: empty default plugin, configuration and log file names of the `Root` constructor.
     Marker: `DV edit`
   - `OgreMain/src/OgreHlms.cpp`: shader debug output is off by default. Marker: `DV edit`
   - `OgreMain/src/OgreMesh.cpp`: no `prepshadow` log files. Marker: `DV edit`
2. **Android log listener with an application-created LogManager** (`OgreMain/src/OgreRoot.cpp`): the default log comes
   from `LogManager::getSingleton().getDefaultLog()`, because `Root::mLogManager` is null when the application created
   the `LogManager`. Marker: `DV edit`
3. **CPU features on Android without cpufeatures** (`OgreMain/src/OgrePlatformInformation.cpp`): the NDK library is not
   part of the build; CPU features and family come from the target ABI at compile time. Marker: `DV edit`
4. **ArchiveManager::removeArchiveFactory and hasArchiveFactory** (`OgreMain/include/OgreArchiveManager.h`,
   `OgreMain/src/OgreArchiveManager.cpp`): a plugin that registered an archive factory can take it out again.
   Marker: `DV edit`
5. **Thread listener** (`OgreMain/include/Threading/OgreThreads.h`, `OgreMain/src/Threading/OgreThreads*.cpp`):
   the class `ThreadListener` with `threadStarted` and `threadStopping`, `Threads::SetThreadListener` and
   `Threads::GetThreadListener`. The `THREAD_DECLARE` wrapper calls the listener that was set when the thread started,
   on that thread, with the thread index. Marker: `DV edit`
6. **No X Athena configuration dialog** (`GUCEF_OGRENEXT_NO_X_DIALOG`, `OgreMain/src/GLX/OgreConfigDialog.cpp`): no
   Xaw, Xt or Xrandr dependency. Marker: `DV edit`

Vulkan render system
--------------------

7. **glslang headers instead of local declarations** (`RenderSystems/Vulkan/src/OgreVulkanProgram.cpp`): the local
   redeclarations of `glslang::SpvOptions`, `GlslangToSpv`, `OutputSpvBin` and `OutputSpvHex` are replaced by the glslang
   headers. Marker: `DV edit`
8. **glslang default resource limits** (`RenderSystems/Vulkan/src/OgreVulkanProgram.cpp`): `TBuiltInResource` starts from
   `*GetDefaultResources()`. Marker: `DV edit`
9. **volk instead of linking the Vulkan loader** (`RenderSystems/Vulkan/include/OgreVulkanPrerequisites.h`,
   `src/OgreVulkanRenderSystem.cpp`, `src/OgreVulkanDevice.cpp`, added `src/volk.c` and `src/volk.h`, the version of
   `dependencies/Ogre`, `VOLK_HEADER_VERSION 285`). Marker: `DV edit`
10. **No Vulkan device** (`RenderSystems/Vulkan/src/OgreVulkanSupport.cpp`, `addConfig()`): no `front()` of an empty
    device list. Marker: `DV edit`

MeshTool
--------

11. **No configuration or log files; NULL render system linked** (`Tools/MeshTool/src/main.cpp`): the log is created
    without a file, the `Root` is created with empty file names, and the NULL render system is added unconditionally.
    Marker: `DV edit`
    The added file `Tools/MeshTool/include/OgreMeshToolIncludeRoot.h` has no content: the project generator puts a
    folder on the include path only when a header is directly in it, and `include` holds only the folder `XML`.

GL3Plus render system
---------------------

12. **EGL display shared with other users** (`RenderSystems/GL3Plus/include/windowing/EGL/PBuffer/OgreEglPBufferSupport.h`,
    `src/windowing/EGL/PBuffer/OgreEglPBufferSupport.cpp`, `initDevice()` and `destroyDevice()`): `eglTerminate()` ends
    the display of an EGL device for every user of it in the process (Ogre 1.x on the same device, or the driver itself).
    The support asks for a display that counts its users (`EGL_TRACK_REFERENCES_KHR`). Drivers without this give the
    ordinary display, which is terminated only right after the probe, when nobody had initialised it before. While such a
    display stays initialised the EGL library stays loaded, because threads of the driver can still run its code.
    Marker: `DV edit`
13. **One native OpenGL context for the windows** (`RenderSystems/GL3Plus/include/OgreGL3PlusRenderSystem.h`,
    `src/OgreGL3PlusRenderSystem.cpp`, `include/windowing/GLX/OgreGLXContext.h`, `src/windowing/GLX/OgreGLXContext.cpp`,
    `include/windowing/GLX/OgreGLXWindow.h`, `src/windowing/GLX/OgreGLXWindow.cpp`,
    `include/windowing/win32/OgreWin32Context.h`,
    `src/windowing/win32/OgreWin32Context.cpp`, `src/windowing/win32/OgreWin32Window.cpp`): vertex array objects,
    framebuffer objects and program pipelines are not shared between contexts, and the render system makes them once. The
    windows therefore use the native context of the first window with their own drawable. A window that OgreNext creates
    takes the framebuffer configuration of that context and draws on a GLX window, because Mesa drops the buffers of a
    plain X window when the context goes to another window. The main context moves to a window that is left when its
    window is closed. Marker: `DV edit`
14. **Closing a pbuffer window keeps the shared context current**
    (`RenderSystems/GL3Plus/src/windowing/EGL/PBuffer/OgreEglPBufferContext.cpp`): the windows have one native context;
    the destructor releases it only when the context of the closed window is the current one. Marker: `DV edit`

Compositor
----------

15. **CompositorManager2::hasWorkspaceBehind** (`OgreMain/include/Compositor/OgreCompositorManager2.h`,
    `OgreMain/src/Compositor/OgreCompositorManager2.cpp`): tells whether a workspace on the same target runs after a given
    one, with the workspaces that are queued and not counted by `getNumWorkspaces()`. Marker: `DV edit`

Skeletons
---------

16. **More than 256 bones in a skeleton** (`OgreMain/include/OgreSkeleton.h`, `OgreMain/src/OgreSkeleton.cpp`):
    `OGRE_MAX_SKELETON_BONES` (1024) is the limit of `v1::Skeleton::createBone()`. The limit of 256 is that of the blend
    indices of one submesh, which has its own map from blend index to bone. The value is that of `dependencies/Ogre`.
    Marker: `DV edit`

Meshes
------

17. **Poses of a mesh with several submeshes** (`OgreMain/src/OgreSubMesh2.cpp`, `SubMesh::importPosesFromV1()`): the
    target of a v1 pose is 0 for the shared geometry and the index of the submesh + 1 for its own, so the import takes the
    poses with that target; and it writes the poses of the submesh, for which its buffer has room, not those of all
    submeshes. Marker: `DV edit`
18. **Blend indices of vertices with fewer than four weights** (`OgreMain/src/OgreMesh.cpp`,
    `v1::Mesh::compileBoneAssignments()`): the vertex buffer has four indices per vertex whatever the number of weights.
    Those without a weight are 0, so that the same mesh gives the same mesh file. Marker: `DV edit`

Texture streaming
-----------------

19. **Commands of the streaming thread that move in memory** (`OgreMain/include/OgreObjCmdBuffer.h`,
    `OgreMain/src/OgreObjCmdBuffer.cpp`): `ObjCmdBuffer` moves its commands with a plain copy of their bytes when it
    grows. `ExceptionThrown` holds a pointer to its exception, not the exception: a short `std::string` points into
    itself, and its destructor frees an address inside the old buffer after such a move, which corrupts the heap when
    several textures fail to load. `TransitionToLoaded` and `NotifyDataIsReady` free the memory and the filters they own
    when they are dropped without being executed, as the end of the `Root` does. Marker: `DV edit`

C++ standards
-------------

20. **C++23** (`RenderSystems/GL3Plus/src/GLSL/OgreGLSLShader.cpp`, `getShaderTypeLabel()`): the label of a shader stage
    that is not known is an empty string; upstream returns 0, and C++23 has no conversion of a null pointer to a
    `std::string`. Marker: `DV edit`

NULL render system
------------------

21. **The window of a window texture** (`RenderSystems/NULL/include/OgreNULLTextureGpu.h`,
    `RenderSystems/NULL/src/OgreNULLTextureGpu.cpp`, `RenderSystems/NULL/include/OgreNULLTextureGpuManager.h`,
    `RenderSystems/NULL/src/OgreNULLTextureGpuManager.cpp`, `RenderSystems/NULL/src/OgreNULLWindow.cpp`,
    `OgreMain/src/OgreRenderSystem.cpp`, `getDepthBufferFor()`): the texture of a window answers the custom attribute
    `Window`, and its passes use the depth buffer of the window. Upstream has no such answer in the NULL render system, and
    `getDepthBufferFor()` then calls a window through a pointer that was never set: a workspace on a window of the NULL
    render system crashes. Test: `tests/pluginglueOGRENEXT_TestApp` (`TestOgreNextPluginLoading.cpp`). Marker: `DV edit`

23. **A texture whose data is ready tells its listeners** (`RenderSystems/NULL/src/OgreNULLTextureGpu.cpp`,
    `notifyDataIsReady()`): `ReadyForRendering` goes to the listeners, as from the other render systems. Upstream does not
    send it in the NULL render system, so a texture that is destroyed while it loads is never destroyed, and
    `waitForStreamingCompletion()` does not return. Test: `tests/AssetWorkbenchStageOGRENEXT_TestApp` (the cooked scene that
    is loaded twice). Marker: `DV edit`

Hlms templates
--------------

22. **A hook in the sampling of the base colour**
    (`Components/Hlms/Pbs/data/Hlms/Pbs/Any/Main/800.PixelShader_piece_ps.any`, piece `SampleDiffuseMap`): the piece
    `custom_ps_posSampleDiffuse` is inserted between the textures of the base colour and the factor of the material, in the
    colour passes and in the shadow maps of materials with an alpha test. Upstream has no hook before the alpha test and the
    metalness, so vertex colours cannot multiply the base colour. A piece that nobody defines inserts nothing. Test:
    `tests/pluginglueOGRENEXT_TestApp` (`TestOgreNextHlmsExtension.cpp`). Marker: `DV edit`

Indirect light
--------------

24. **Point and spot lights in the voxels fade with the distance** (`Components/Hlms/Pbs/src/Vct/OgreVctLighting.cpp`,
    `ShaderVctLight` and `addLight()`; `Components/Hlms/Pbs/data/VCT/LightInjection_piece_cs.any`): the light injection of
    `VctLighting` uses the range and the attenuation factors of the light, with the formula of the PBS. Upstream gives such
    a light its full strength at every distance, so a room has the more indirect light from it the larger it is. Test:
    `tests/pluginglueOGRENEXT_TestApp` (`TestOgreNextIndirectLight.cpp`). Marker: `DV edit`
25. **IrradianceField frees the buffers of its border jobs**
    (`Components/Hlms/Pbs/src/IrradianceField/OgreIrradianceField.cpp`, destructor): upstream leaves two constant buffers
    in the VaoManager for each field. Marker: `DV edit`
26. **The size of an irradiance field in the pass buffer**
    (`Components/Hlms/Pbs/src/IrradianceField/OgreIrradianceField.cpp`, `getConstBufferSize()`): the size of the 24 floats
    that `fillConstBufferData()` writes and the shaders declare. Upstream says 20, so all that follows in the pass buffer,
    the data of a HLMS listener included, is one vector off. Test: `tests/pluginglueOGRENEXT_TestApp`
    (`TestOgreNextIndirectLight.cpp`). Marker: `DV edit`
27. **The radiance of the voxels**
    (`Components/Hlms/Pbs/data/VCT/LightInjection_piece_cs.any`): the light on a voxel times its albedo is divided by pi,
    as the diffuse light of the PBS is. Upstream stores a value pi times too large, so all light between the surfaces is
    too strong by that factor. Marker: `DV edit`
28. **VctLighting without anisotropic mipmaps on OpenGL**
    (`Components/Hlms/Pbs/src/Vct/OgreVctLighting.cpp`, `setupGlslTextureUnits()`): the check whether the texture units
    are set looks at the third parameter and its name. Upstream reads a fourth one that does not exist without
    anisotropic mipmaps. Marker: `DV edit`
29. **The two halves of an anisotropic voxel texture do not mix**
    (`Components/Hlms/Pbs/data/VCT/LightVctBounceInject_piece_cs.any`,
    `Components/Hlms/Pbs/data/Hlms/Pbs/Any/Vct_piece_ps.any`): the light towards -x and +x (y, z) is in the left and the
    right half of one texture. The coordinate stays half a texel within its half; upstream filters over the middle, so
    the edge of the region gets the light of the opposite edge. Marker: `DV edit`
30. **The rays of an irradiance field**
    (`Components/Hlms/Pbs/data/Compute/Algorithms/IrradianceFields/IrradianceFieldGenFromVct_piece_cs.any`): the rays of
    a probe go through the voxels of the first level in steps of half a voxel and end where they leave the region.
    Upstream samples the anisotropic mipmaps beyond the border, so probes see light that is not there. Marker: `DV edit`
31. **The textures of the second step of the anisotropic mipmaps on OpenGL**
    (`Components/Hlms/Pbs/data/VCT/Voxelizer.material.json`, `VCT/AnisotropicMipStep1`): `inLightLowerMip1` and
    `inLightLowerMip2` have the texture units 1 and 2. Upstream gives all three unit 0, so the mipmaps for y and z have
    the light for x and OpenGL shows other light than Vulkan. The file has no comments, so there is no marker.
32. **Mipmaps of reinterpretable sRGB textures on Vulkan**
    (`RenderSystems/Vulkan/src/OgreVulkanTextureGpu.cpp`, `createInternalResourcesImpl()`): the image has the sRGB format
    itself, with the extended usage flag for its storage views, when the device can restrict the usage of a view. Upstream
    creates it with the linear format of the family, so blits average the encoded values and the mipmaps are too dark.
    Marker: `DV edit`
33. **Values of any type across plugins** (`OgreMain/include/OgreAny.h`): `any_cast()` compares the names of the types.
    Upstream uses `type_info::operator==`, which clang 14 reduces to a comparison of the addresses in C++23 (`if consteval` in the
    standard library), and a plugin that is loaded with symbols of its own has `type_info` objects of its own: every value that
    crosses into a codec or loader plugin then throws `std::bad_cast`.
    Marker: `// DV edit: types are compared by name`
34. **Metal windows without a native window and in a view** (`RenderSystems/Metal/include/OgreMetalWindow.h`,
    `RenderSystems/Metal/src/OgreMetalWindow.mm`): a hidden window that is made without a handle has a view and no `NSWindow`.
    Its size is the requested one in pixels and `requestResolution()` changes it; upstream multiplies the size by the scale of
    the main screen, which is 0 without a screen, and resizes it to the bounds of the missing window. A window in a view of the
    application fills that view, not the content of its window, and a move to a screen with another scale changes the
    resolution. Marker: `DV edit`
35. **Build files for macOS** (`OgreMain`, `RenderSystems/Metal`: `ModuleInfo.xml`, `ProjectGenInstructions.xml`,
    `RenderSystems/Metal/ModuleExtras.cmake`, `include/OgreBuildSettings.h`): the Objective-C++ files and the frameworks of
    upstream's `CMakeLists.txt`; the Metal render system is built with automatic reference counting, which it demands. The
    picture and the window file (nib) of the macOS configuration dialog, precompiled headers and the iOS files are not built.
36. **Textures of a datablock in shadow casters** (`Components/Hlms/Pbs/include/OgreHlmsPbs.h`,
    `Components/Hlms/Pbs/src/OgreHlmsPbs.cpp`, `bindsTexturesInCaster()` and `fillBuffersFor()`): a derived class says with a
    virtual function whether the textures and samplers of a datablock are bound in shadow maps. Upstream binds them with an
    alpha test only; a vertex shader that moves the vertices by a texture needs them without one. Marker: `DV edit`
37. **Normals and a random value per billboard** (`OgreMain/include/OgreBillboard.h`, `OgreMain/include/OgreBillboardSet.h`,
    `OgreMain/src/OgreBillboard.cpp`, `OgreMain/src/OgreBillboardSet.cpp`): `Billboard::mRandom`, and with
    `BillboardSet::setShadedVertices()` the texture coordinates have it as their third component and the vertices have a
    normal. The PBS shader writes white for vertices without a normal, and the material graphs of `pluginglueOGRENEXT`
    read the random value. Off by default, the vertices are those of upstream then. Marker: `DV edit`
38. **Texture reads on the NULL render system** (`RenderSystems/NULL/src/OgreNULLAsyncTextureTicket.cpp`, `mapImpl()`): the box
    points to the memory of the ticket. Upstream leaves its address at 0, so every read of a texture into memory crashes.
    Marker: `DV edit`
39. **Metal shaders of the voxels and of the irradiance fields** (`Components/Hlms/Pbs/data/Hlms/Pbs/Any/Vct_piece_ps.any`,
    `Components/Hlms/Pbs/data/Compute/Algorithms/IrradianceFields/IrradianceFieldBorderMirror_cs.metal`): the arrays of voxel
    textures have the name behind the type, and the functions of the border copy get the parameters and the texture as
    arguments. Upstream's Metal text of both does not compile. Marker: `DV edit`
40. **More formats of DDS files** (`OgreMain/src/OgreDDSCodec2.cpp`, `convertDXToOgreFormat()`): files with the header of
    Direct3D 10 can have R11G11B10 floats, 8 bit formats, one and two channel floats and linear BC1 to BC3. Upstream
    refuses them, and the light of the mobile and web profiles of the cookers is in R11G11B10. Marker: `DV edit`
41. **What a cone takes of the voxels** (`Components/Hlms/Pbs/data/Hlms/Pbs/Any/Vct_piece_ps.any`,
    `Components/Hlms/Pbs/data/VCT/LightVctBounceInject_piece_cs.any`, `getVctStep()`): the opacity of a texel is that of a
    way through the whole of it, so a step counts with the way it makes through the texel along each axis, and with the part
    of the texel that is inside the voxels. The first mipmap of the directions has half the resolution of the voxels, so
    its level is one less, the level follows the width of the cone with 4 cones too, and a cone ends when it is outside
    all voxels. Upstream takes a whole texel at every step of half its size and mipmaps that are one too coarse: the light
    of a wall is 2.6 times too bright at a distance. Marker: `DV edit`
42. **The first mipmap of the directions** (`Components/Hlms/Pbs/data/VCT/AnisotropicMipVctStep0_piece_cs.any`): the voxel in
    front hides the one behind it, and a voxel counts with what its surface shows to the direction. Upstream takes the average
    of the eight voxels, so light comes through walls and out of their backs. Marker: `DV edit`
43. **The specular light of the voxels** (`Components/Hlms/Pbs/data/Hlms/Pbs/Any/Vct_piece_ps.any`): it is not divided by pi, as
    the voxels have the radiance. A mirror shows a lit wall as bright as the wall is. Marker: `DV edit`
44. **Items at a given place in the voxels** (`Components/Hlms/Pbs/include/Vct/OgreVctVoxelizer.h`,
    `Components/Hlms/Pbs/src/Vct/OgreVctVoxelizer.cpp`, `addItemAt()`): an Item can be voxelized with a transform that is not that
    of its node, and more than once. `COgreNextIndirectLight` uses it for the instances of a cell and for skinned objects.
    Marker: `DV edit`
45. **The range of the bound images on OpenGL** (`RenderSystems/GL3Plus/src/OgreGL3PlusRenderSystem.cpp`, `_setUavCS()`): the range
    is taken before the loop moves the start. Upstream records slots behind those that it binds, so images stay bound and the
    first ones are never released. Marker: `DV edit`
46. **A resource group per imported scene** (`Components/SceneFormat/include/OgreSceneFormatImporter.h`,
    `src/OgreSceneFormatImporter.cpp`, `setResourceGroup()`): the importer looks the meshes and textures of a scene up in the
    group it is given instead of the fixed group `SceneFormatImporter`, and gives the textures of the decals an alias with the
    name of that group, so that scenes with files of the same names can be open next to each other. Without the call nothing
    changes. Marker: `DV edit`
47. **One branch of `#if`, `#elif` and `#else`** (`RenderSystems/GL3Plus`: `include/GLSL/OgreGLSLPreprocessor.h`,
    `src/GLSL/OgreGLSLPreprocessor.cpp`, `BranchTaken`): the preprocessor remembers for each level whether a branch was taken.
    Upstream keeps the result of the last condition only, so it takes `#else` after a true `#if` with a false `#elif`, and a true
    `#elif` after a true `#if`. Test: `tests/OgreNext_TestApp` (GL6). Marker: `DV edit`
48. **Windows after the last one was closed** (`RenderSystems/GL3Plus`: `OgreGL3PlusContext.h`, `OgreGL3PlusRenderSystem.h` / `.cpp`,
    the GLX and headless EGL contexts, `createResting()`): the native context stays when the last window goes, with a context
    without a window as the main one, and the next window takes over. Upstream has no context left and crashes in
    `_switchContext()`. The global vertex array object is deleted while a context is current.
    Test: `tests/OgreNext_TestApp` (GL7, GL8). Marker: `DV edit`
49. **Pipeline state objects that were set last** (`RenderSystems/GL3Plus/src/OgreGL3PlusRenderSystem.cpp`,
    `_hlmsPipelineStateObjectDestroyed()`, `_hlmsComputePipelineStateObjectDestroyed()`): the render system forgets one that
    is deleted. Upstream keeps its address and reads it at the next change of the context.
    Test: `tests/OgreNext_TestApp` (the GL case of the GUI pass). Marker: `DV edit`
50. **Pixels of a window that is not the current one** (`RenderSystems/GL3Plus`: `OgreGL3PlusAsyncTextureTicket.cpp`,
    `OgreGL3PlusTextureGpu.cpp`): reading and copying a window texture makes the context of its window the current one. Upstream
    reads the window that was drawn last. Test: `tests/OgreNext_TestApp` (GL8). Marker: `DV edit`
51. **No swap interval function** (`RenderSystems/GL3Plus/src/windowing/GLX/OgreGLXWindow.cpp`, `setVSync()`): a driver without any of
    the three GLX extensions for the swap interval is not called through a null pointer. Marker: `DV edit`
52. **Shutdown flag of the texture manager** (`OgreMain/include/OgreTextureGpuManager.h`, `mShuttingDown`): atomic, the streaming
    thread reads it while another thread writes it. Marker: `DV edit`
53. **Animations of another skeleton** (`OgreMain/src/Animation/OgreSkeletonInstance.cpp`, `addAnimationsFromSkeleton()`): the
    definition is looked up before the bone weights are taken out of the animations, so an unknown skeleton changes nothing, and
    the active animations follow the animations to their new addresses. Upstream crashes at the next update in both cases.
    Test: `tests/OgreNext_TestApp` (SK2). Marker: `DV edit`
54. **The updated transform of a bone** (`OgreMain/src/Animation/OgreBone.cpp`, `updateFromParentImpl()`,
    `_getFullTransformUpdated()`): computes the transform of the one bone and its parents. The body is commented out upstream, so
    the function returns the transform of the last update. Test: `tests/OgreNext_TestApp` (SK1). Marker: `DV edit`
55. **Particle factories can be removed** (`OgreMain`: `OgreParticleSystem.h` / `.cpp`, `OgreParticleSystemManager.h` / `.cpp`;
    `PlugIns/ParticleFX/src/OgreParticleFXPlugin.cpp`): `removeEmitterFactory()`, `removeAffectorFactory()` and
    `removeRendererFactory()` take what the factory made out of every particle system and template first, and a particle system can
    be without a renderer. The plugin calls them when it is uninstalled. Upstream keeps pointers into the unloaded plugin.
    Test: `tests/OgreNext_TestApp` (PF1). Marker: `DV edit`
56. **Render systems of an unloaded plugin** (`OgreMain/include/OgreRoot.h`, `OgreMain/src/OgreRoot.cpp`, `removeRenderSystem()`,
    and `uninstall()` of the plugins of the GL3Plus, Vulkan, Metal, Direct3D 11 and NULL render systems): the render system is
    taken out of the list of the `Root` when its plugin deletes it. Test: `tests/OgreNext_TestApp` (RS1). Marker: `DV edit`
57. **Shadow maps without a light** (`OgreMain`: `OgreResourceTransition.h` / `.cpp`, `Compositor/OgreCompositorShadowNode.h` / `.cpp`,
    `Compositor/Pass/PassScene/OgreCompositorPassScene.cpp`, `_isContiguousShadowMapTexActive()`): the atlas of a shadow node that
    no light uses in a frame is made readable without having been drawn, as no shader reads it. Upstream throws for it.
    Test: `tests/OgreNext_TestApp` (VK6). Marker: `DV edit`
58. **The layout of a texture that lost its GPU resource** (`OgreMain/src/OgreTextureGpu.cpp`, `forgetBarriersOf()`): the
    `BarrierSolver` forgets a texture that leaves the GPU. Upstream forgets it only when it is destroyed, so the texture of a
    window whose swap chain was made anew has the layout of the old images on record, and the next transition asserts.
    Test: `tests/guidriverOgreNext_TestApp` (No assert of OgreNext failed in the tests). Marker: `DV edit`
59. **Array uniforms with elements that are not used** (`RenderSystems/GL3Plus/src/GLSL/OgreGLSLProgramManager.cpp`,
    `extractUniformsFromProgram()`): the assert accepts a driver that reports the elements up to the last one that is used.
    Upstream stops a debug build. Tests: `tests/guidriverOgreNext_TestApp`, `tests/guidriverRmlUIOgreNext_TestApp`.
    Marker: `DV edit`

60. **Windows with several samples on the headless interface** (`RenderSystems/GL3Plus/src/OgreGL3PlusRenderPassDescriptor.cpp`,
    `colourEntriesModified()`, `performStoreActions()`): the window of the headless EGL interface is a texture. Upstream takes every
    texture of a window for the back buffer of a window system when the samples are resolved: no framebuffer was made for it and
    the picture stayed black. `isOpenGLRenderWindow()` tells the two apart.
    Test: `tests/guidriverOgreNext_TestApp` (`TestOgreNextGuiMaterial.cpp`, without a display).
    Markers: `// DV edit: the window of the headless interface is a texture`, `// DV edit: see performStoreActions()`,
    `// DV edit: see above`

61. **Coverage from alpha with one sample on Vulkan** (`RenderSystems/Vulkan/src/OgreVulkanRenderSystem.cpp`, creation of the
    pipeline): `alphaToCoverageEnable` is set only with more than one sample. With one sample the driver tests the alpha a second
    time with a limit of its own and masked materials lose texels; OpenGL has no coverage from alpha then.
    Test: `tests/assetcookerOGRENEXT_TestApp`.
    Marker: `// DV edit: with one sample the coverage would be`

62. **Reading a part of a texture on OpenGL** (`RenderSystems/GL3Plus/src/OgreGL3PlusAsyncTextureTicket.cpp`,
    `downloadFromGpu()`): the row length and image height of the texture are set only for `glGetTexImage`, which writes the whole
    texture. `glGetTextureSubImage` and `glReadPixels` write the box alone, rows packed; with the size of the texture upstream the
    rows of a box smaller than the texture are skewed or fall outside of the buffer.
    Tests: `tests/AssetWorkbenchStageOGRENEXT_TestApp` (capture target and tiled photo on OpenGL).
    Marker: `// DV edit: glGetTextureSubImage & glReadPixels write only the box`

63. **Descriptor set of a replaced texture** (`Components/Hlms/Common/include/OgreHlmsTextureBaseClass.inl`, `_setTexture()`,
    `bakeTextures()`): a datablock gives its descriptor set back when a texture of it is replaced, as `HlmsComputeJob` does. Upstream
    keeps the set until the next frame. When the texture before is destroyed and a new one gets its address, the set is taken for
    the one of the new texture and its view is of the destroyed one: a crash in the driver with Vulkan. A datablock whose last
    texture goes also gets a new hash, so that its shader does not ask for a texture.
    Test: `tests/pluginglueOGRENEXT_TestApp` (`TestOgreNextHlmsExtension.cpp`, OpenGL and Vulkan).
    Markers: `// DV edit: the descriptor set of a texture that is replaced goes with it`,
    `// DV edit: also for a datablock whose last texture went`

64. **Levels of detail with a vertex buffer of their own in a mesh file** (`OgreMain/src/OgreMesh2SerializerImpl.cpp`,
    `readSubMeshLod()`, `readVertexBuffer()`, `readSubMesh()` of both versions): `writeSubMeshLod()` writes such a level with its
    geometry, but upstream sets `lodSource` only when the level uses the buffer of another one, so the reader takes it for level 0
    and refuses the file. The geometry sets it. The file format is the same. A level that names a later level, itself or none, a
    vertex buffer without a declaration or beyond the end of the file, and a level without exactly one vertex buffer are
    refused with an exception, and the clean up after it leaves the data that the vertex buffers already took over.
    Test: `tests/OgreNext_TestApp` (`TestOgreNextMesh.cpp`).
    Markers: `// DV edit: a level that has its own vertex buffer`, `// DV edit: the data of these is given to createSubMeshVao()`,
    `// DV edit: see numLodsGivenAway`, `// DV edit: createSubMeshVao() takes one source`, `// DV edit: the source is a level that has been read`,
    `// DV edit: a corrupt file can name a source`, `// DV edit: a corrupt or truncated file`
65. **Signed 16 bit formats of two channels on OpenGL** (`RenderSystems/GL3Plus/src/OgreGL3PlusMappings.cpp`,
    `GL3PlusMappings::get()`): upstream gives `PFG_RG16_SNORM` the integer format `GL_RG16I` and `PFG_RG16_SINT` the format
    `GL_RG16_SNORM`. Uploads to such a texture fail, because the format of the data does not fit, and a shader cannot sample the
    first one. Each has its own format. The mappings of the Vulkan and Direct3D 11 render systems are right.
    Test: `tests/OgreNext_TestApp` (`TestOgreNextWindows.cpp`, GL9).
    Markers: `// DV edit: upstream has the formats of these two the wrong way round`
66. **A renderable that is given no datablock** (`OgreMain/src/OgreRenderable.cpp`, `Renderable::setDatablock( HlmsDatablock* )`):
    upstream tests the argument for null in one place and dereferences it in the next line. Null gives the default datablock, as
    `setDatablock( IdString )` does for an empty or unknown name. `_setNullDatablock()` still takes the datablock away.
    Test: `tests/OgreNext_TestApp` (`TestOgreNextWindows.cpp`, GL10).
    Markers: `// DV edit: no datablock is the default one`
67. **Bone assignments of a mesh without shadow copies** (`OgreMain/src/OgreMesh2SerializerImpl.cpp`, `readSubMesh()`): the bone
    assignments of a submesh are read from the vertices of level 0. `createSubMeshVao()` has freed them by then when the vertex
    buffers of the mesh keep no shadow copy (`Mesh::setVertexBufferPolicy()`), so upstream reads freed memory. `readSubMesh()` keeps
    a copy of them until the assignments are made; a mesh with shadow copies reads them from those.
    Test: `tests/OgreNext_TestApp` (`TestOgreNextMesh.cpp`, MS3).
    Markers: `// DV edit: createSubMeshVao() frees the vertices of level 0`, `// DV edit: see skinnedVertices`
68. **Fences without a context** (`RenderSystems/GL3Plus/src/Vao/OgreGL3PlusStagingBuffer.cpp`, `wait()`,
    `OgreGL3PlusVaoManager.cpp`, `waitFor()`, and `OgreGL3PlusRenderSystem.cpp`, `shutdown()`): the answer 0 of
    `glClientWaitSync()`, which is that of a call without a current context, ends the wait. Upstream asks again for ever, so
    the end of the `Root` hangs when a staging buffer has fences by then. `shutdown()` makes the main context current first,
    so that the fences are waited for and the objects are freed.
    Test: `tests/OgreNext_TestApp` (`TestOgreNextWindows.cpp`, GL11). Marker: `DV edit`
69. **A clustered grid without objects** (`OgreMain/src/OgreForwardClustered.cpp`, `collectLights()`, and
    `OgreMain/include/OgreForwardPlusBase.h`, `CachedGridBuffer::isGridEmpty`): without a light, decal or cubemap probe in
    view the grid is cleared once and kept. Upstream goes through all of its cells every frame, which takes about a
    millisecond of the processor for a grid of 16 x 8 x 24.
    Test: `tests/pluginglueOGRENEXT_TestApp` (`TestOgreNextSceneContent.cpp`, "Clustered light grid"). Marker: `DV edit`
70. **The first frame after a resize with software Mesa** (`RenderSystems/GL3Plus/src/windowing/GLX/OgreGLXWindow.cpp`,
    `windowMovedOrResized()` and `refreshDrawableSize()`): llvmpipe and softpipe take the size of a drawable at its first use
    after a swap and keep it until the next one. A window that was made current between its last swap and the resize draws
    the next frame in buffers of the old size, and the part that it grew by stays black. The buffers are swapped once when
    the size changes. The EGL window of `dependencies/Ogre` has the same edit.
    Test: `tests/OgreNext_TestApp` (`TestOgreNextWindows.cpp`, GL3). Markers: `DV edit: see refreshDrawableSize()`,
    `DV edit: added. Software Mesa takes the size`, `DV edit: added. Makes software Mesa ask`

Upgrade checklist
-----------------

1. Fetch the new commit's archive, record the URL and sha256, and extract it outside any repository.
2. Diff each upstream `CMakeLists.txt` against the kept `_CMakeLists.txt`. Carry new or removed source globs, platform
   directories and link libraries into `ProjectGenInstructions.xml` and `ModuleInfo.xml`.
3. Diff `CMake/Templates/OgreBuildSettings.h.in`, `OgreGL3PlusBuildSettings.h.in` and `OgreVulkanBuildSettings.h.in`
   against the previous templates. Add every new `#cmakedefine` or `@VAR@` to the hand written headers with a decided
   value. Check `OgreAbiUtils.h` for new ABI cookie members.
4. Diff the option defaults in the top-level `CMakeLists.txt` and `CMake/ConfigureBuild.cmake`.
5. Replace the kept directories. Re-apply the prune list and the media moves described in `dependencies/README.txt`.
   Copy the upstream media into the `data/` folders, and check for new media folders that core or component code
   references by name: grep for `findComputeJob`, `getMaterial` and `getDefaultPaths`.
6. Re-apply each DV edit from this file by its marker. Drop edits that upstream made unnecessary: for example, check
   whether upstream fixed the Android `mLogManager` dereference, or whether `OgreVulkanProgram.cpp` includes the glslang
   headers itself.
7. Check glslang compatibility: compare every glslang symbol that `OgreVulkanProgram.cpp` uses with
   `dependencies/glslang`. Check the volk version against `Vulkan-Headers.Includes`.
8. Search the new tree for file writes (`std::ofstream`, `fopen`, `createLog(` without suppression) and thread creation
   (`CreateThread`, `std::thread`) outside the known list.
9. Check for new Python, Java, Objective-C or shell files in kept directories, and for new third-party code (licences).
10. Repeat the checks of the symbol separation on the new tree: every code use of the token `Ogre` (comments and literals
    stripped) is `namespace Ogre` or `Ogre::`; `OgreNext` is still not a code identifier upstream; list new `extern "C"`
    definitions and new `.c` files, and give each the hidden-visibility treatment. Compare the FreeType calls of
    `Components/Overlay` with the GUCEF `freetype` module.
11. Regenerate the build files and build all OgreNext modules on linux and mswin (and android when that toolchain is
    available). Run the `nm -D --defined-only` symbol check on every library, `tests/OgreNext_TestApp`, the coexistence
    test application and the tests of every OgreNext consumer.
12. Update `dependencies/README.txt` (commit, sha256, layout) and this file.
