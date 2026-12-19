Local patches of FreeImage in GUCEF
===================================

The vendored FreeImage (version 3110 according to `dependencies/README.txt`) differs from upstream in these places, each
marked with a `DV edit` comment:

1. **Declarations the JPEG XR code expects from the Microsoft compiler** (`Source/LibJXR/image/sys/ansi.h`, the block
   before the common defines): includes `wchar.h`, `string.h` and `stdlib.h`, and on little endian targets declares
   `_byteswap_ulong()`, which `strcodec.c` implements for platforms where it is not a compiler intrinsic. Without them
   the LibJXR sources do not compile outside MSVC.
   Marker: `// DV edit: what the Microsoft compiler provides and the JXR code expects`
2. **`wchar.h` in the JPEG XR glue** (`Source/LibJXR/jxrgluelib/JXRGlueJxr.c`, the include list): the file calls
   `wcslen()`, which needs the declaration. Marker: `/* DV edit: declares wcslen(), which this file uses */`
3. **`powf64` renamed `dcraw_powf64`** (`Source/LibRawLite/internal/dcraw_common.cpp`, the static helper and all its
   callers): glibc declares a function `powf64`, which clashes with the static function of that name in LibRaw.
   Marker (at the definition): `// DV edit: named powf64 upstream; glibc declares a function powf64, so the static function and its callers use dcraw_powf64`
4. **The message of a libpng error is reported before the exception is thrown** (`Source/FreeImage/PluginPNG.cpp`,
   `error_handler`; `s_format_id` is declared above it): `png_chunk_error()` passes the message in a buffer on its stack,
   and the handler of the exception read it after that buffer was gone (use of a stack buffer after return for any PNG
   with a damaged chunk). Marker: `// DV edit: libpng passes some messages`

The processor specific WebP code for other architectures is left out of the build by
`Source/LibWebP/src/dsp/ProjectGenInstructions.xml` (no source change).

Users: `plugins/IMAGE/imgpluginFreeImage`; `tests/gucefIMAGE_TestApp` links it.
