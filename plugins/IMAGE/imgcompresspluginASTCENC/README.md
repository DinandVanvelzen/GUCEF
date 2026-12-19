# imgcompresspluginASTCENC

Image compressor for the ASTC texture formats of mobile GPUs, with the Arm ASTC encoder.

## Formats

The 14 two dimensional block sizes, every block 16 bytes, all with red, green, blue and alpha in low dynamic range:

`ASTC_4x4` (8 bits per pixel), `ASTC_5x4`, `ASTC_5x5`, `ASTC_6x5`, `ASTC_6x6` (3.56 bits), `ASTC_8x5`, `ASTC_8x6`, `ASTC_8x8`
(2 bits), `ASTC_10x5`, `ASTC_10x6`, `ASTC_10x8`, `ASTC_10x10`, `ASTC_12x10`, `ASTC_12x12` (0.89 bits)

## Use

The plugin registers the compressor `astcenc` with the `CImageCompressorRegistry` of `CImageGlobal` when it is loaded. It is
found by name with `Get()` or by block format with `FindByFormat()`:

```cpp
CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginFromDir( "$MODULEDIR$/imgcompresspluginASTCENC", "imgcompressplugin", true );

IMAGE::CImageCompressor* compressor = IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( "ASTC_6x6" );
if ( GUCEF_NULL != compressor )
    compressor->Compress( level, "ASTC_6x6", 0.6f, IMAGE::COLOURSPACE_SRGB, blocks, GUCEF_NULL );
```

`Compress()` takes one level of a mip chain, of any size: beyond the edge the last column and row of pixels are repeated
to fill the blocks. The pixels are encoded as they are stored, the colour space does not change them.

## Quality and colour space

The quality times 100 is the quality of the encoder: 0.1 is its preset "fast", 0.6 "medium", 0.98 "thorough" and 1.0
"exhaustive", which takes many times longer than "thorough" for little gain. The colour space selects the sRGB or the linear
profile: the texture has to be used with the matching sRGB or UNORM format.

The work is done on the thread of the caller: a program that has several levels or textures to compress gives each its
own task. One compressor can be used from several threads at the same time.

## Decoding

`CImageCompressor::Decompress()` decodes a level to RGBA pixels with 8 bits per channel. The KTX codec of gucefIMAGE and the texture
view of the asset workbench use it: they read ASTC while this plugin is loaded. `CAstcImageCompressor::DecompressLevel()` is the
same without a pixel map. Programs that load the plugin at run time use the exported C function `imgcompresspluginASTCENC_DecompressLevel`.

## Operating system packages

None: astcenc (`dependencies/astc-encoder`) is part of `dependencies/`.

## Licence

Apache License 2.0. astcenc has the Apache License 2.0 as well.
