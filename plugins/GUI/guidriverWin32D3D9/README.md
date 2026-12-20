# guidriverWin32D3D9

Window backend for Win32 windows with a Direct3D 9 context.

## Main classes

`CWin32D3D9WindowManagerImp`, `CWin32D3D9WindowContext`.

## Dependencies and users

- Built as: shared library for mswin.
- Depends on: gucefGUI, gucefCORE, gucefMT, Direct3D9, D3DX.
- Loaded at run time through the plugin system by the application that wants it.
