# vfspluginLIBARCHIVE

gucefVFS archive and archive writer for the formats libarchive handles (tar, zip, 7-Zip, RAR, cpio and others).

## Main classes

`CLibArchiveArchive`, `CLibArchiveWriter`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, libarchive.
- Loaded at run time through the plugin system by the application that wants it.
