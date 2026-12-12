Local patches of zlib in GUCEF
=============================

The vendored zlib (1.3.2) differs from upstream in these places in `zconf.h`, each marked with a `DV edit` comment:

1. **Exported API on GCC** (before the default definitions of `ZEXTERN`, `ZEXPORT` and `ZEXPORTVA`): with GCC 4 or later,
   when `ZLIB_DLL` and `ZLIB_INTERNAL` are defined (building the shared library), `ZEXTERN` is
   `extern __attribute__ ((__visibility__("default")))`. GUCEF compiles with `-fvisibility=hidden`, which otherwise
   leaves the shared zlib without exported functions. Users of the header (no `ZLIB_INTERNAL`) get the plain `extern`
   of upstream. Marker: `/* DV edit: for later GCC versions we have to explicitly export */`.
2. **`Z_HAVE_UNISTD_H` without configure** (the `HAVE_UNISTD_H` test before `HAVE_STDARG_H`): upstream ships
   `#if HAVE_UNISTD_H-0` and its `./configure` rewrites that line to `#if 1` on Unix like platforms. GUCEF does not run
   configure, so the test also checks `__unix__`, `__unix` and `__APPLE__`, so that zlib and every user of the header
   agree on `z_off_t` (the marker comment states this reason).
   Marker: `/* DV edit: we do not run ./configure, which sets the line below to #if 1 on unix like platforms.`
