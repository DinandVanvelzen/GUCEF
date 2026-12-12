Local patches of libjpeg in GUCEF
================================

The vendored IJG libjpeg (9b) differs from upstream in these places, each marked with a `GUCEF local patch` or
`DV Edit` comment:

1. **Exports on Windows** (`jmorecfg.h`, `GLOBAL` and `EXTERN`, `DV Edit for Windows exports`): with `WIN32` or
   `_WINDOWS` and `LIBJPEG_EXPORTS` defined, `GLOBAL` and `EXTERN` carry `__declspec(dllexport)`.
2. **Exported API on GCC and Clang** (`jmorecfg.h`, `GLOBAL` and `EXTERN`): upstream defines them without any export
   attribute and relies on the default symbol visibility. GUCEF compiles with `-fvisibility=hidden`
   (`projects/CMake/GUCEFBuildSetup.cmake`), which left the shared `libjpeg` library without any exported `jpeg_*`
   symbols, so `DevIL2`, `jasper` and `libmng` had unresolved `jpeg_*` references. On GCC 4 or later outside Windows
   and Cygwin, when `LIBJPEG_EXPORTS` is defined (set by `ModuleInfo.xml` for the library build only), `GLOBAL` and
   `EXTERN` carry `__attribute__((visibility("default")))`. Consumers see the upstream definitions.
