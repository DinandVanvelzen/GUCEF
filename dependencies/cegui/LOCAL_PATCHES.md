Local patches of CEGUI in GUCEF
==============================

The vendored CEGUI (0.8.3 according to `dependencies/README.txt`) differs from upstream in these places, each marked with
a `DV edit` comment:

1. **iconv input buffer on glibc and macOS** (`cegui/include/CEGUI/Config.h`, `CEGUI_ICONV_USES_CONST_INBUF`): defined only when
   neither `__linux__` nor `__APPLE__` is defined. The `iconv()` of glibc and of macOS takes a non-const input buffer, those of other systems a const one,
   and CEGUI selects the type of the argument it passes with this define.
   Marker: `// DV edit: the iconv of glibc and of macOS takes a non-const input buffer, those of other systems a const one`
2. **`min` and `max` macros in the Direct3D 11 renderer** (`cegui/src/RendererModules/Direct3D11/GeometryBuffer.cpp`,
   after the includes): `#undef min` and `#undef max`, the macros of the Windows headers, so that the code that follows
   compiles. The marker comment has no text and the history of this edit does not state more; that is what can be
   verified from the file. Marker: `// DV edit:`
3. **Size of the pbuffer** (`cegui/src/RendererModules/OpenGL/GLXPBTextureTarget.cpp`, `initialisePBuffer`): the float
   width and height are cast to int, since C++11 does not narrow them in an initializer list and clang refuses it.
   Marker: `// DV edit: casts, a float is not narrowed to an int in a C++11 initializer list`
