# audiodriverWASAPI

gucefAUDIO output driver "wasapi" for Windows (shared mode, event driven).

## Main classes

`CWasapiAudioDriver`, `CWasapiAudioDevice`.

## Dependencies and users

- Built as: shared library for mswin.
- Depends on: gucefMT, gucefCORE, gucefAUDIO, ole32.
- Loaded at run time through the plugin system by the application that wants it.
