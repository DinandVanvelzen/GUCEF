# codecspluginZLIB

gucefCORE codec plugin for zlib, gzip and deflate compression and the crc32 and adler32 checksums.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE.
- Additionally on Emscripten: zlib.
- Additionally on android: z.
- Additionally on linux, mswin, osx: zlib.
- Loaded at run time through the plugin system by the application that wants it.
