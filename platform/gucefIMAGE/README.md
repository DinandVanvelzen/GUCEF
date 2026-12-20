# gucefIMAGE

Images and textures: pixel maps, image containers, the codec registry and codec plugins, built in codecs (GUPIMG, PNG, DDS, KTX), block compression and decoding, resampling, mipmaps, compositing, cube map prefiltering, sprite sheets and upscaling.

## Main classes

`CImage`, `CPixelMap`; `CImageCodecRegistry`, `CImageCodecPluginManager`, `CIImageCodec`; `CImageCompressorRegistry`, `CImageCompressor`, `CBcBlockDecoder`; `CImageConverter`; `CSpriteSheet`; `CImageUpscalerRegistry`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH.
- Used by: AssetConverter, AssetConverterLib, AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE and 59 more; also test applications such as AssetConverterLib_TestApp, AssetStoreConverterHook_TestApp, AssetWorkbenchLib_TestApp.
