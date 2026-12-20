# guidriverRmlUI

gucefGUI driver for RmlUi, the part shared by its renderer drivers: widgets as RmlUi elements, and loading of RML documents as forms.

## Main classes

`CRmlUIDriver`, `CRmlUIContext`, `CRmlUIFormBackend`.

## Dependencies and users

- Built as: shared library.
- Depends on: RmlUI_Core, gucefGUI, gucefIMAGE, gucefVFS, gucefINPUT, gucefCORE, gucefMT.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: guidriverRmlUIOgre, guidriverRmlUIOgreNext, guidriverRmlUIOpenGL; also the test application(s) gucefGUI_TestApp, guidriverRmlUIOgreNext_TestApp, guidriverRmlUIOgre_TestApp.
