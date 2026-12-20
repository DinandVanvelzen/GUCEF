# guidriverWin32

Window backend with plain Win32 windows without a graphics context, for renderers that make their own swap chain or context on the window handle.

## Main classes

`CWin32WindowManagerImp`, `CWin32WindowContext`.

## Dependencies and users

- Built as: shared library for mswin.
- Depends on: gucefGUI, gucefCORE, gucefMT.
- Loaded at run time through the plugin system by the application that wants it.
