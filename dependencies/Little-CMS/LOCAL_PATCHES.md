Local patches of Little-CMS in GUCEF
===================================

The vendored Little-CMS (2.8) differs from upstream in these places, each marked with a `GUCEF local patch` comment:

1. **Exported API on GCC and Clang** (`include/lcms2.h`, definition of `CMSAPI`): upstream (2.8) defines `CMSAPI` empty
   outside Windows and relies on the default symbol visibility. GUCEF compiles with `-fvisibility=hidden`
   (`projects/CMake/GUCEFBuildSetup.cmake`), which left the shared `lcms2` library without any exported `cms*`
   symbols, so `DevIL2` and `libmng` had unresolved `cms*` references. On GCC 4 or later outside Windows, when
   `CMS_DLL_BUILD` (the library build, set by `ModuleInfo.xml`) or `CMS_DLL` is defined, `CMSAPI` is
   `__attribute__((visibility("default")))`; `CMSEXPORT` stays empty. This matches what later upstream versions do
   with `HAVE_FUNC_ATTRIBUTE_VISIBILITY`. The Windows definitions are those of upstream.
