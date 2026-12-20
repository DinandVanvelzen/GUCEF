# vfspluginGUPPACK

gucefVFS archive and archive writer for guppack packs, delta packs and layered packs. The format itself is implemented by gucefGUPPACK; the specification is `docs/GuppackFormatSpecification.md`.

## Main classes

`CGupPackArchive`, `CGupPackArchiveWriter`, `CGupPackDeltaArchive`, `CGupPackLayeredArchive`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefGUPPACK.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) vfspluginGUPPACK_TestApp.
