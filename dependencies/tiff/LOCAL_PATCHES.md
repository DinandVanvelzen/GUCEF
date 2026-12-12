Local patches of libtiff in GUCEF
================================

The vendored libtiff (4.0.7) differs from upstream in this place, marked with a `DV edit` comment:

1. **Platform specific configuration values** (`libtiff/tif_config.h`): the configuration header, which the upstream
   build generates, defined `HAVE_IO_H` and `HAVE_SETMODE` for every platform. They are defined only on Windows
   (`_WIN32`); other platforms get `HAVE_UNISTD_H` and `HAVE_SNPRINTF` instead, since `io.h` and `setmode()` exist only
   on Windows. Marker: `/* DV edit: io.h and setmode() only exist on Windows, POSIX systems have unistd.h */`
