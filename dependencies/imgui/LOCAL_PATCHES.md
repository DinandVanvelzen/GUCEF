Local patches of Dear ImGui in GUCEF
===================================

The vendored Dear ImGui (1.93.0 of the master line, no docking, no multi viewports) differs from upstream in these
places, each marked with a `DV edit` comment. The sources of upstream (`imgui*.cpp`, `imgui.h`, `imgui_internal.h`, the
backends) are unchanged.

1. **The GUCEF configuration** (`imconfig.h`, the block at the end; option A of upstream, the file is kept on an update):
   - `IMGUI_API` exports on Windows when `IMGUI_BUILD_MODULE` is defined and gives default visibility elsewhere, since
     imgui is a shared library (a static library on the web) so that the application, `guidriverImGui` and its renderer
     plugins share one context (`GImGui`), one allocator and one set of globals; `IMGUI_IMPL_API` is empty (the backends
     are compiled into the plugins).
   - `ImDrawIdx` is `unsigned int` (32-bit indices), `IMGUI_USE_WCHAR32`.
   - `IMGUI_DISABLE_OBSOLETE_FUNCTIONS`, `IMGUI_DISABLE_STB_TRUETYPE` (the gucefGUI font rasterizers make the glyphs),
     `IMGUI_DISABLE_FILE_FUNCTIONS` (files go through the VFS), `IMGUI_DISABLE_DEFAULT_SHELL_FUNCTIONS`,
     `IMGUI_DISABLE_WIN32_FUNCTIONS`, and `IMGUI_DISABLE_DEMO_WINDOWS` when `NDEBUG` is defined unless
     `GUCEF_IMGUI_KEEP_DEMO` is.
   - `IM_ASSERT()` and `IMGUI_DEBUG_PRINTF()` call `GucefImGui_AssertFailed()` and `GucefImGui_DebugPrintf()` (item 2).

   Marker: `// DV edit: the configuration of Dear ImGui in GUCEF (option A above: this file is kept on update).`
2. **Assert and debug print hooks** (`imgui_gucef.h` and `imgui_gucef.cpp`, added files): `GucefImGui_AssertFailed()`
   and `GucefImGui_DebugPrintf()` forward to handlers that `guidriverImGui` sets, which write to the GUCEF log. The
   imgui module has no link to the GUCEF libraries. Markers: `*  DV edit: added to Dear ImGui. imconfig.h routes IM_ASSERT() and IMGUI_DEBUG_PRINTF() to GucefImGui_AssertFailed()`
   (`imgui_gucef.h`) and `*  DV edit: added to Dear ImGui, see imgui_gucef.h` (`imgui_gucef.cpp`).

On an upgrade keep `imconfig.h`, `imgui_gucef.h` and `imgui_gucef.cpp`, and check the internal API that
`guidriverImGui` uses (listed in `dependencies/README.txt`). Tests: `tests/guidriverImGui_TestApp`,
`tests/guidriverImGuiOpenGL_TestApp`, `tests/guidriverImGuiOgre_TestApp`.
