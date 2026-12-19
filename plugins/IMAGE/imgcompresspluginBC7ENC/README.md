# imgcompresspluginBC7ENC

Image compressor for the BC7 texture format of desktop GPUs, with the portable encoder of bc7enc_rdo.

## Formats

| Format | Block | Channels |
|---|---|---|
| `BC7` | 16 bytes | red, green, blue and alpha |

The encoder uses the modes 1, 5, 6 and 7 of the format. There is no `BC6H` and no rate distortion optimisation.

## Use

The plugin registers the compressor `bc7enc` with the `CImageCompressorRegistry` of `CImageGlobal` when it is loaded. It is
found by name with `Get()` or by block format with `FindByFormat()`:

```cpp
CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginFromDir( "$MODULEDIR$/imgcompresspluginBC7ENC", "imgcompressplugin", true );

IMAGE::CImageCompressor* compressor = IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( "BC7" );
if ( GUCEF_NULL != compressor )
    compressor->Compress( level, "BC7", 0.6f, IMAGE::COLOURSPACE_SRGB, blocks, GUCEF_NULL );
```

`Compress()` takes one level of a mip chain, of any size: beyond the edge the last column and row of pixels are repeated
to fill the blocks. The pixels are encoded as they are stored, the colour space does not change them.

## Quality and colour space

The quality sets how many partitions of a block are tried (0 to 64) and how far the endpoints are refined (level 0 to 4). For
sRGB content the errors are measured in luminance and chrominance, for linear content (masks, normal maps) every channel
weighs the same.

The work is done on the thread of the caller: a program that has several levels or textures to compress gives each its
own task. One compressor can be used from several threads at the same time.

## Operating system packages

None: bc7enc_rdo (`dependencies/bc7enc_rdo`) is part of `dependencies/`.

## Licence

Apache License 2.0. bc7enc has the MIT licence or is in the public domain, at the option of the user.
