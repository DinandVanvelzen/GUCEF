Local patches of glslang in GUCEF
================================

The vendored glslang (16.6.0, the directories `glslang` and `SPIRV`) differs from upstream in this place, marked with a
`DV edit` comment. Which parts of the release are built (no HLSL front end, no C interface, no SPIR-V optimiser) is set
by `ProjectGenInstructions.xml` files and described in `dependencies/README.txt`; the upstream `CMakeLists.txt` files are
kept as `_CMakeLists.txt`.

1. **Generated `build_info.h`** (`glslang/build_info.h`, added file): the upstream CMake build generates it from
   `build_info.h.tmpl` with `build_info.py` out of `CHANGES.md`. GUCEF builds glslang with the ProjectGenerator build
   files, so the file holds that result for 16.6.0, with an empty flavor. On an upgrade write it again with the new
   version. Marker: `// DV edit: added file. The upstream CMake build generates it from build_info.h.tmpl with build_info.py out of`

Users: `OgrePlugin_GLSLangProgramManager` (`dependencies/Ogre/PlugIns/GLSLang`, which carries its own edits for this
source layout, see `dependencies/Ogre/LOCAL_PATCHES.md`) for the Ogre Vulkan render system; the Vulkan run of
`tests/guidriverOgre_TestApp`.
