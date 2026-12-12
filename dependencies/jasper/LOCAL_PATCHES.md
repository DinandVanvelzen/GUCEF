Local patches of JasPer in GUCEF
================================

The vendored JasPer (2.0.9, the `JAS_VERSION` the configuration states) differs from upstream in this place, marked with
a `DV edit` comment:

1. **Configuration header without CMake** (`src/libjasper/include/jasper/jas_config.h`, the `JAS_CONFIGURE` branch):
   upstream ships this file as a CMake template with `@...@` and `#cmakedefine` lines, which CMake fills in. GUCEF builds
   JasPer from the ProjectGenerator build files and uses the file as it is, so the branch holds fixed values of a POSIX
   system: the version, `fcntl.h`, `unistd.h`, `sys/time.h`, `sys/types.h`, `gettimeofday()`, `getrusage()` and
   `snprintf()`. MSVC builds take the other branch (`JAS_CONFIGURE` is undefined for `_MSC_VER`), as upstream.
   Marker: `/* DV edit: this file is used as is, it is not run through cmake which would fill in the @...@ and #cmakedefine lines.`

Users: DevIL (JPEG 2000 images).
