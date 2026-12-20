# videocodecpluginWEBM

gucefVIDEO codec plugin for WebM (VP8/VP9 video, Opus audio), reading and writing.

## Dependencies and users

- Built as: shared library for linux, mswin, android.
- Depends on: gucefMT, gucefCORE, gucefAUDIO, gucefVIDEO, libvpx, opus, libwebm.
- Loaded at run time through the plugin system by the application that wants it.
