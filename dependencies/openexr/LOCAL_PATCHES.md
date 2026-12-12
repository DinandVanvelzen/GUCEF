Local patches of OpenEXR in GUCEF
================================

The vendored OpenEXR and IlmBase (2.2.0) differ from upstream in these places, each marked with a `DV edit` or
`GUCEF local patch` comment. The build uses the configuration headers of the `config.windows` directories on every
platform, so those headers carry the values for the other platforms as well.

1. **pthreads outside Windows** (`IlmBase/config.windows/IlmBaseConfig.h`, `HAVE_PTHREAD`): undefined for MSVC and
   MinGW, defined as 1 elsewhere. The Win32 thread sources (`IlmThreadMutexWin32.cpp`, `IlmThreadSemaphoreWin32.cpp`,
   `IlmThreadWin32.cpp`) are only part of the Windows build (`IlmBase/IlmThread/ProjectGenInstructions.xml`).
   Marker: `// DV edit: POSIX systems use pthreads, the Win32 threading code is for Windows`
2. **POSIX semaphores on Linux** (`IlmBase/config.windows/IlmBaseConfig.h`, `HAVE_POSIX_SEMAPHORES`): defined as 1 on
   Linux, undefined on Windows and the other platforms (which use the own semaphore implementation of OpenEXR).
   Marker: `// DV edit`
3. **Processor count through sysconf()** (`OpenEXR/config.windows/OpenEXRConfig.h`,
   `OPENEXR_IMF_HAVE_SYSCONF_NPROCESSORS_ONLN`): defined as 1 outside MSVC and MinGW, so the number of processors is
   read with `sysconf(_SC_NPROCESSORS_ONLN)`. Marker: `// DV edit: POSIX systems can tell the number of processors`
4. **Exported API on GCC and Clang** (`IlmBase/Half/halfExport.h`, `IlmBase/Iex/IexExport.h`,
   `IlmBase/IlmThread/IlmThreadExport.h`, `IlmBase/Imath/ImathExport.h`, `OpenEXR/IlmImf/ImfExport.h`): a branch for
   GCC 4 or later outside Windows defines the export macros (`HALF_EXPORT`, `IEX_EXPORT`, `ILMTHREAD_EXPORT`,
   `IMATH_EXPORT`, `IMF_EXPORT`) as `__attribute__((visibility("default")))` and the `*_EXPORT_CONST` macros to match.
   GUCEF compiles with `-fvisibility=hidden`, so without it the shared library exported none of its API. The Windows
   definitions are those of upstream. Marker:
   `// GUCEF local patch: GUCEF compiles with -fvisibility=hidden, the API needs default visibility to be exported from the shared library`
