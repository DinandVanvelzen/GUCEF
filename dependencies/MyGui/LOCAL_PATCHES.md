Local patches of MyGUI in GUCEF
==============================

The vendored MyGUI (3.5.4) differs from upstream in these places, each marked with a `DV edit` comment. Parts of the
upstream tree that are left out, the hand written `MyGUIEngine/include/MyGUI_Config.h` and the kept `_CMakeLists.txt`
files are described in `dependencies/README.txt`.

1. **OpenGL functions from glew on Windows** (`Platforms/OpenGLPlatform/include/MyGUI_GL.h` and
   `Platforms/OpenGL3Platform/include/MyGUI_GL.h`, the `_WIN32` branch): the header includes `<GL/glew.h>` instead of
   the glad loader of upstream. glew is part of this code base, glad is not.
   Marker: `// DV edit: glew, which is part of this code base, instead of glad`.

Users: `plugins/GUI/guidriverMyGUI`, `guidriverMyGUIOpenGL` and `guidriverMyGUIOgre`; `tests/guidriverMyGUI_TestApp`.
