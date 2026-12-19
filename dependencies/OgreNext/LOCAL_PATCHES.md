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
