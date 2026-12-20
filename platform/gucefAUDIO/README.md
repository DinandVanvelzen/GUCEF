# gucefAUDIO

Audio playback, capture, mixing and decoding: clips and streams, a bus tree with effects and sends, spatial sound, resampling, the capture path with echo cancellation and noise suppression, voice packets, codec and driver registries and codec plugins with a C interface.

## Main classes

`CAudioEngine`, `CAudioMixer`, `CAudioBus`, `CAudioVoice`; `CAudioClip`, `CAudioStream`, `CAudioBuffer`; `CAudioCodecRegistry`, `CAudioCodecPluginManager`; `CAudioDriverRegistry`, `CAudioDriver`, `CAudioDevice`; `CAudioFxPlayer`; `CAudioCapturePath`, `CAcousticEchoCanceller`; `CRtpVoicePacketCodec`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH.
- Used by: AssetConverter, AssetConverterLib, AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT, Launcher, animpluginOGRENEXT and 34 more; also test applications such as AssetConverterLib_TestApp, AssetWorkbenchLib_TestApp, AssetWorkbenchStageConformance_TestApp.
