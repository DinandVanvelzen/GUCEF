Local patches of DevIL in GUCEF
==============================

The vendored DevIL (1.8.0) differs from upstream in these places, each marked with a `GUCEF local patch` or `DV edit`
comment:

1. **Exported API on GCC and Clang** (`include/IL/il.h`, definition of `ILAPI`): upstream defines `ILAPI` empty outside
   Windows and Apple and relies on the default symbol visibility. GUCEF compiles with `-fvisibility=hidden`
   (`projects/CMake/GUCEFBuildSetup.cmake`), which left the shared `DevIL2` library without any exported `il*` or `ilu*`
   symbols, so `imgpluginDEVIL` could not be loaded (unresolved `ilInit`, `ilSaveF`, ...). On GCC 4 or later outside
   Windows and Apple, `ILAPI` is `__attribute__((visibility("default")))` unless `IL_STATIC_LIB` is defined. `ilu.h` and
   `ilut.h` use `ILAPI` as well. The Windows (`dllexport`/`dllimport`) and Apple (`extern`) definitions are those of
   upstream.
2. **Linux configuration** (`include/IL/linux/DevILconfig.h`, `DV edit`): the configuration for Linux; `IL_NO_WDP`
   (JPEG XR is not part of the build), squish instead of nvtt for DXTC.
3. **Library specific file name** (`src-IL/include/il_internal.h`, `DV edit`).
4. **Ambiguous call** (`src-ILU/src/ilu_rotate.cpp`, `DV edit`).
