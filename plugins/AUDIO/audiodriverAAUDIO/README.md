# audiodriverAAUDIO

gucefAUDIO output driver "aaudio" for Android. The AAudio library is loaded at run time.

## Main classes

`CAAudioDriver`, `CAAudioDevice`, `CAAudioApi`.

## Dependencies and users

- Built as: shared library for android.
- Depends on: gucefMT, gucefCORE, gucefAUDIO.
- Loaded at run time through the plugin system by the application that wants it.
