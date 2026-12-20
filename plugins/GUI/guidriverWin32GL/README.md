# guidriverWin32GL

Window backend for Win32 windows with an OpenGL (WGL) context.

## Main classes

`CWin32GLWindowManagerImp`, `CWin32GLWindowContext`.

## Dependencies and users

- Built as: shared library for mswin.
- Depends on: gucefGUI, gucefCORE, gucefMT, Opengl32.
- Loaded at run time through the plugin system by the application that wants it.
