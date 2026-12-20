# guidriverImGui

The gucefGUI driver library for Dear ImGui, shared by its renderer drivers: a context that is both a gucefGUI and an ImGui context.

## Main classes

`CImGuiDriver`, `CImGuiContext`, `CImGuiDrawListPainter`, `CImGuiInputMapper`, `CImGuiSoftwareRenderer`.

## Dependencies and users

- Built as: shared library.
- Depends on: imgui, gucefGUI, gucefIMAGE, gucefVFS, gucefINPUT, gucefCORE, gucefMT.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: guidriverImGuiOgre, guidriverImGuiOgreNext, guidriverImGuiOpenGL; also test applications such as guidriverImGuiOgreNext_TestApp, guidriverImGuiOgre_TestApp, guidriverImGuiOpenGL_TestApp.
