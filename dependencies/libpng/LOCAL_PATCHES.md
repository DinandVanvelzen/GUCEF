Local patches of libpng in GUCEF
===============================

The vendored libpng (1.6.26) differs from upstream in these places, each marked with a `GUCEF local patch` comment:

1. **Exported API on GCC and Clang** (`pngpriv.h`, definition of `PNG_IMPEXP` for the library build): upstream leaves
   `PNG_IMPEXP` empty outside Windows and limits the exported symbols with a linker version script, which the GUCEF
   build does not use. GUCEF compiles with `-fvisibility=hidden` (`projects/CMake/GUCEFBuildSetup.cmake`), which left
   the shared `libpng` library without any exported `png_*` symbols, so `DevIL2` had unresolved `png_*` references. On
   GCC 4 or later outside Windows and Cygwin, when `PNG_USE_DLL` is defined (set by `ModuleInfo.xml` for the library
   build) and `PNG_BUILD_DLL` is not, `PNG_IMPEXP` is `__attribute__((visibility("default")))`. It applies to the API
   declared with `PNG_EXPORT` in `png.h`; the internal functions (`PNG_INTERNAL_FUNCTION`) stay hidden. Consumers and
   Windows builds see the upstream definitions.
