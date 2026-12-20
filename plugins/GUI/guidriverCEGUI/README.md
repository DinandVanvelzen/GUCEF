# guidriverCEGUI

gucefGUI driver for CEGUI, the part shared by its renderer drivers: contexts, form backend, input adapter and resource and XML adapters on the VFS. The per widget source files are fully commented out, so gucefGUI widgets are not mapped to CEGUI widgets.

## Main classes

`CCEGUIDriver`, `CGUIContext`, `CFormBackendImp`, `VfsResourceProvider`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefVFS, gucefINPUT, gucefGUI, gucefCORE, gucefMT, freetype, CEGUI, CEGUI.Includes.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: guidriverCEGUIOgre, guidriverCEGUIOpenGL.
