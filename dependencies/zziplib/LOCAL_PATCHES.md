Local patches of zziplib in GUCEF
================================

The vendored zziplib (0.13.49, the `ZZIP_VERSION` of `zzip/_config.h`) differs from upstream in these places, each
marked with a `DV edit` comment:

1. **Exported API on GCC and Clang** (`zzip/conf.h`, the definition of `_zzip_export` when building the library): with
   GCC 4 or later and no `__declspec`, `_zzip_export` is `extern __attribute__ ((visibility("default")))` instead of the
   plain `extern` of upstream. GUCEF compiles with `-fvisibility=hidden`, so the API has to be marked to be exported.
   Marker: `/* DV edit: GUCEF builds use -fvisibility=hidden with GCC/Clang, as such exports must be explicitly marked */`
2. **`__zzip_aligned4()` static** (`zzip/zip.c`, the declaration and the definition): upstream declares and defines it
   `_zzip_inline` without `static`. A plain C99 inline function has no external definition, so unoptimized builds, which
   do not inline it, failed to link. It is `static` like the other inline helpers.
   Markers: `/* DV edit: static like the other inline helpers, a plain C99 inline function has no external definition in unoptimized builds */`
   at the declaration and `/* DV edit: static, see the declaration */` at the definition.

Users: `plugins/VFS/vfspluginZIP`.
