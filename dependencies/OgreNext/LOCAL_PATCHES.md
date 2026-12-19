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
    `src/windowing/EGL/PBuffer/OgreEglPBufferSupport.cpp`, `initDevice()` and `destroyDevice()`): the support probes every
    EGL device when it is made and terminates the display of each. `eglTerminate()` ends the display for every user of
    the same device in the process, so a display that was initialised before (by Ogre 1.x on the same device) is left
    initialised. Marker: `DV edit`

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
