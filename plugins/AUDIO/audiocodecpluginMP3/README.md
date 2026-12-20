# audiocodecpluginMP3

gucefAUDIO codec plugin that decodes MP3 (dr_mp3), with ID3 tags and sample exact seeking. It does not encode.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefAUDIO, dr_libs.
- Loaded at run time through the plugin system by the application that wants it.
