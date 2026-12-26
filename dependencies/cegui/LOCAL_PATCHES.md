Local patches of CEGUI in GUCEF
==============================

The vendored CEGUI is version 0.8.7 with the Ogre renderer module of upstream branch `v0-8`, see `dependencies/README.txt`.
It differs from upstream in these places, each marked with a `DV edit` comment:

1. **Configuration** (`cegui/include/CEGUI/Config.h`): the hand written equivalent of the header that the CMake build of
   CEGUI makes from `Config.h.in`. FreeType fonts, the PCRE regular expressions and GLEW are enabled; the bidirectional
   text, minizip and the default logger are not. Not a patch upstream could take.
   * The postfix `_d` of debug modules is not used on macOS and Android, where our build gives none.
   * `CEGUI_ICONV_USES_CONST_INBUF` is defined only when neither `__linux__` nor `__APPLE__` is: the `iconv()` of
     glibc and of macOS takes a non-const input buffer. The CMake build of upstream detects this.
2. **Standard libraries of Lua** (`cegui/src/ScriptModules/Lua/ScriptModule.cpp`): `luaL_requiref()` opens them for Lua
   5.2 and later, whose open functions set no global. Without it a script has no `string`, `math`, `table`, `print` and so
   on. Upstream has no fix.
3. **Ogre 14** (`GeometryBuffer.h`, `GeometryBuffer.cpp`, `Texture.cpp` and `Renderer.cpp` of the Ogre renderer module): a
   sampler for the filtering and addressing of the texture unit, `unload()` in place of the private
   `freeInternalResources()`, and `getProjectionMatrixWithRSDepth()` in place of the removed `getProjectionMatrixRS()`.
   Upstream supports Ogre up to 13 and has no fix.
4. **Memory leak in the Ogre renderer module** (`Texture.cpp`, `loadFromMemory`): the copy of the pixels and the
   `PixelBox` were never freed. Upstream has no fix.
5. **Name of the window renderer module** (`datafiles/schemes/*.scheme`): `CEGUI.WindowRendererSets.Core`, the name of the
   module in our build, in place of `CEGUICoreWindowRendererSet`. Not a patch upstream could take.

Differences without a marker, since they leave files out: the fonts `Tnua-Libre.ttf` (GPL) and `mizufalp.ttf` (personal use
only) with their sections of `datafiles/fonts/Legal.txt`, and the parts of the release named in `dependencies/README.txt`.
What is set by the build instead of by an edit: `NOMINMAX` for the Direct3D and OpenGL renderer modules on Windows, the
default symbol visibility for GCC and clang (`ModuleInfo.xml`), and the exclusion of `minibidi.cpp` and
`MinizipResourceProvider.cpp` (`cegui/src/ProjectGenInstructions.xml`).

6. **Symbol export with hidden visibility** (`cegui/include/CEGUI/Base.h`, `CEGUIEXPORT`): `__attribute__((visibility("default")))` on GCC
   and clang, where it was empty outside Windows. A library built with `-fvisibility=hidden` that links CEGUI then finds its symbols.
   Marker: `// DV edit: GUCEF builds GCC and clang libraries with -fvisibility=hidden, so what the library exports is marked`
