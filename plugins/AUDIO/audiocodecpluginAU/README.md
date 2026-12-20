# audiocodecpluginAU

gucefAUDIO codec plugin that reads and writes Sun/NeXT `.au` audio, plain and G.711 encodings. It uses only the C plugin interface and serves as the reference for writing an audio codec plugin.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefAUDIO.
- Loaded at run time through the plugin system by the application that wants it.
