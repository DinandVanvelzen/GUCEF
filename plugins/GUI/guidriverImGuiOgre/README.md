# guidriverImGuiOgre

gucefGUI driver "ImGuiOgre": Dear ImGui drawn through Ogre over the 3D scene of an Ogre window.

## Main classes

`CImGuiOgreDriver`, `CImGuiOgreContext`, `CImGuiOgreRenderer`.

## Dependencies and users

- Built as: shared library.
- Depends on: guidriverImGui, imgui, guidriverOgre, pluginglueOGRE, gucefGUI, gucefINPUT, gucefIMAGE, gucefVFS, gucefCORE, gucefMT, Ogre.CommonInclude, Ogre.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: AssetWorkbenchStageOGRE; also the test application(s) AssetWorkbenchStageOGRE_TestApp, guidriverImGuiOgre_TestApp.
