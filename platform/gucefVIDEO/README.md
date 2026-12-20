# gucefVIDEO

Video decoding, playback and transcoding with a codec registry and codec plugins with a C interface; sound plays through gucefAUDIO and stays in step with the pictures.

## Main classes

`CVideoCodecRegistry`, `CVideoCodecPluginManager`, `CIVideoCodec`; `IVideoSource`, `IVideoSink`; `CVideoDemuxer`, `CVideoPlayer`, `CVideoTranscoder`, `CVideoFrame`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefIMAGE, gucefAUDIO.
- Used by: Launcher, gucefAUTHGUI, gucefDRNUTILSGUI, gucefGAMEGUI, gucefGUI, gucefPRODMANGUI, videocodecpluginSMK, videocodecpluginWEBM; also test applications such as Launcher_TestApp, gucefAUTHGUI_TestApp, gucefDRNUTILSGUI_TestApp.
