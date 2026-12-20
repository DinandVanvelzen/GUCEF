# guidriverCEGUIOgre

CEGUI driver for gucefGUI that draws through Ogre, on top of guidriverCEGUI.

## Main classes

`CGUIDriverOgre`, `CGUIContextOgre`.

## Dependencies and users

- Built as: shared library for mswin, linux, android, emscripten.
- Depends on: gucefVFS, gucefINPUT, gucefIMAGE, gucefGUI, gucefCORE, gucefMT, CEGUI, CEGUI.Includes, guidriverCEGUI, CEGUI.RendererModule.Ogre, Ogre.
- Loaded at run time through the plugin system by the application that wants it.
