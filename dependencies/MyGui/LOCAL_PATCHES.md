Local patches of MyGUI in GUCEF
==============================

The vendored MyGUI (3.5.4) differs from upstream in these places, each marked with a `DV edit` comment. Parts of the
upstream tree that are left out, the hand written `MyGUIEngine/include/MyGUI_Config.h` and the kept `_CMakeLists.txt`
files are described in `dependencies/README.txt`.

1. **OpenGL functions from glew on Windows** (`Platforms/OpenGLPlatform/include/MyGUI_GL.h` and
   `Platforms/OpenGL3Platform/include/MyGUI_GL.h`, the `_WIN32` branch): the header includes `<GL/glew.h>` instead of
   the glad loader of upstream. glew is part of this code base, glad is not.
   Marker: `// DV edit: glew, which is part of this code base, instead of glad`.
2. **`MYGUI_OBSOLETE` with gcc before 13** (`MyGUIEngine/include/MyGUI_Diagnostic.h`): the macro is
   `__attribute__((deprecated(text)))` there. Those compilers do not parse the `[[deprecated(text)]]` of upstream next to
   the `__attribute__((visibility("default")))` of `MYGUI_EXPORT`, as in the declaration of `RotatingSkin`.
   Marker: `// DV edit: gcc before 13 cannot parse a [[...]] attribute next to an __attribute__ one`.

Users: `plugins/GUI/guidriverMyGUI`, `guidriverMyGUIOpenGL` and `guidriverMyGUIOgre`; `tests/guidriverMyGUI_TestApp`.
