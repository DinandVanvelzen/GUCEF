# guidriverMyGUI

gucefGUI driver for MyGUI, the part shared by its renderer drivers: widget mapping and MyGUI data, images and logging through GUCEF.

## Main classes

`CMyGUIDriver`, `CMyGUIContext`, `CMyGUIDataManager`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefVFS, gucefIMAGE, gucefGUI, gucefCORE, gucefMT, MyGUI.Engine.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: guidriverMyGUIOgre, guidriverMyGUIOpenGL; also the test application(s) guidriverMyGUI_TestApp.
