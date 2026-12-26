# gucefIMAGE

Images and textures: pixel maps, image containers, the codec registry and codec plugins, built in codecs (GUPIMG, PNG, DDS, KTX), block compression and decoding, resampling, mipmaps, compositing, cube map prefiltering, sprite sheets and upscaling.

## Main classes

`CImage`, `CPixelMap`; `CImageCodecRegistry`, `CImageCodecPluginManager`, `CIImageCodec`; `CImageCompressorRegistry`, `CImageCompressor`, `CBcBlockDecoder`; `CImageConverter`; `CPixelMapResampler`, `CContentResampler`, `CMipChainGenerator`, `CNormalVariance`; `CSpriteSheet`; `CImageUpscalerRegistry`.

`CMipChainGenerator` makes mipmaps and resizes (`Resize`) by what a picture is: linear light for sRGB, colour weighted by opacity, normals of unit length with the depth made anew for maps of two channels, perceptual roughness averaged as the variance of its slopes.

`CContentResampler` resizes a picture once by the same rules. `CNormalVariance` gives the roughness for the relief that the levels of a normal map lose: `MakeRoughnessLevels` makes the mipmaps of a roughness map that belongs to that normal map, from the normals of full size at every level.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH.
- Used by: AssetConverter, AssetConverterLib, AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE and 59 more; also test applications such as AssetConverterLib_TestApp, AssetStoreConverterHook_TestApp, AssetWorkbenchLib_TestApp.
