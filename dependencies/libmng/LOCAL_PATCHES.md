Local patches of libmng in GUCEF
===============================

The vendored libmng differs from upstream in these places, each marked with a `GUCEF local patch` comment:

1. **Exported API on GCC and Clang** (`libmng_types.h`, definition of `MNG_EXT`): upstream defines `MNG_EXT` empty
   unless `MNG_DLL` and `WIN32` are defined, and relies on the default symbol visibility. GUCEF compiles with
   `-fvisibility=hidden` (`projects/CMake/GUCEFBuildSetup.cmake`), which left the shared `libmng` library without any
   exported `mng_*` symbols, so `DevIL2` had unresolved `mng_*` references. On GCC 4 or later outside Windows, when one
   of `MNG_BUILD_DLL`, `MNG_BUILD_SO`, `MNG_USE_DLL` or `MNG_USE_SO` is defined, `MNG_EXT` is
   `__attribute__((visibility("default")))` and `MNG_DECL` is empty. The Windows definitions are those of upstream.
