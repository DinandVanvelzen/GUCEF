# vfspluginZIP

gucefVFS archive and archive writer for ZIP files.

## Main classes

`CZIPArchive`, `CZipArchiveWriter`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, zziplib, minizip.
- Additionally on android: z.
- Additionally on emscripten: zlib.
- Additionally on linux, mswin, osx: zlib.
- Loaded at run time through the plugin system by the application that wants it.
