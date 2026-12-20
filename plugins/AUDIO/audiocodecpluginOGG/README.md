# audiocodecpluginOGG

gucefAUDIO codec plugin for Ogg Vorbis and Ogg Opus, decoding and encoding, with sample exact seeking.

## Dependencies and users

- Built as: shared library for linux, mswin, android, osx.
- Depends on: gucefMT, gucefCORE, gucefAUDIO, libogg, libvorbis.
- Additionally on linux, mswin, android, osx: opusfile, opus.
- Loaded at run time through the plugin system by the application that wants it.
