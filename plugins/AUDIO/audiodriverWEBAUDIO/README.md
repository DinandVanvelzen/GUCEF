# audiodriverWEBAUDIO

gucefAUDIO output driver "webaudio" for browsers (Emscripten), driven by the callback of the Web Audio API.

## Main classes

`CWebAudioDriver`, `CWebAudioDevice`.

## Dependencies and users

- Built as: static library for emscripten.
- Depends on: gucefMT, gucefCORE, gucefAUDIO.
- Loaded at run time through the plugin system by the application that wants it.
