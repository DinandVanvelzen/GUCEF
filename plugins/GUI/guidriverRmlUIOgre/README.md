# guidriverRmlUIOgre

gucefGUI driver "RmlUiOgre": RmlUi drawn through Ogre over the 3D scene of an Ogre window.

## Main classes

`CRmlUIOgreGuiDriver`, `CRmlUIOgreContext`, `CRmlUIOgreRenderInterface`.

## Dependencies and users

- Built as: shared library.
- Depends on: guidriverRmlUI, RmlUI_Core, guidriverOgre, pluginglueOGRE, gucefGUI, gucefINPUT, gucefIMAGE, gucefVFS, gucefCORE, gucefMT, Ogre.CommonInclude, Ogre.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) guidriverRmlUIOgre_TestApp.
