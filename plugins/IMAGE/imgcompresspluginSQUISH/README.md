# imgcompresspluginSQUISH

Image compressor for the BC1, BC3, BC4 and BC5 texture formats of desktop GPUs, with libsquish.

## Formats

| Format | Block | Channels |
|---|---|---|
| `BC1` | 8 bytes | red, green, blue and one bit of alpha: pixels with an alpha below 128 become transparent black |
| `BC3` | 16 bytes | red, green, blue and alpha |
| `BC4` | 8 bytes | red, unsigned |
| `BC5` | 16 bytes | red and green, unsigned |

A picture whose alpha channel is not an opacity has to be made opaque before it is compressed to `BC1`.

## Use

The plugin registers the compressor `squish` with the `CImageCompressorRegistry` of `CImageGlobal` when it is loaded. It is
found by name with `Get()` or by block format with `FindByFormat()`:

```cpp
CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginFromDir( "$MODULEDIR$/imgcompresspluginSQUISH", "imgcompressplugin", true );

IMAGE::CImageCompressor* compressor = IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( "BC1" );
if ( GUCEF_NULL != compressor )
    compressor->Compress( level, "BC1", 0.6f, IMAGE::COLOURSPACE_SRGB, blocks, GUCEF_NULL );
```

`Compress()` takes one level of a mip chain, of any size: beyond the edge the last column and row of pixels are repeated
to fill the blocks. The pixels are encoded as they are stored, the colour space does not change them.

## Quality and colour space

The quality selects the colour fit of `BC1` and `BC3`: below 1/3 a range fit, below 2/3 a cluster fit, from there on an
iterative cluster fit. `BC4` and `BC5` are the same at every quality. For sRGB content the errors of the colour channels are
weighed by their luminance, for linear content (masks, normal maps) they weigh the same.

The work is done on the thread of the caller: a program that has several levels or textures to compress gives each its
own task. One compressor can be used from several threads at the same time.

## Operating system packages

None: libsquish (`dependencies/libsquish`) is part of `dependencies/`.

## Licence

Apache License 2.0. libsquish has the MIT licence.
