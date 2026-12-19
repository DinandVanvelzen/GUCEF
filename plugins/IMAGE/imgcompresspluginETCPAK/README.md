# imgcompresspluginETCPAK

Image compressor for the ETC2 and EAC texture formats of OpenGL ES 3 and Vulkan on mobile GPUs, with etcpak.

## Formats

| Format | Block | Channels |
|---|---|---|
| `ETC2_RGB` | 8 bytes | red, green, blue |
| `ETC2_RGBA` | 16 bytes | red, green, blue and alpha |
| `EAC_R11` | 8 bytes | red, unsigned |
| `EAC_RG11` | 16 bytes | red and green, unsigned |

etcpak has no encoder for ETC2 with punch-through alpha and none for the signed EAC formats. It reads 8 bits per channel, so
the EAC formats do not get the 11 bits of precision they can hold.

## Use

The plugin registers the compressor `etcpak` with the `CImageCompressorRegistry` of `CImageGlobal` when it is loaded. It is
found by name with `Get()` or by block format with `FindByFormat()`:

```cpp
CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginFromDir( "$MODULEDIR$/imgcompresspluginETCPAK", "imgcompressplugin", true );

IMAGE::CImageCompressor* compressor = IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( "ETC2_RGB" );
if ( GUCEF_NULL != compressor )
    compressor->Compress( level, "ETC2_RGB", 0.6f, IMAGE::COLOURSPACE_SRGB, blocks, GUCEF_NULL );
```

`Compress()` takes one level of a mip chain, of any size: beyond the edge the last column and row of pixels are repeated
to fill the blocks. The pixels are encoded as they are stored, the colour space does not change them.

## Quality and colour space

etcpak picks the mode of a colour block by the contrast of the block. From a quality of 0.5 on the block is also encoded in the
planar mode and the result with the smallest error is kept. A block with one colour always uses the planar mode, which is
off by 2 of 255 at most; etcpak itself holds such a block with 5 bits per channel. The alpha and the EAC blocks are the same at
every quality. The error weights of etcpak are fixed, so the colour space makes no difference to the blocks.

The work is done on the thread of the caller: a program that has several levels or textures to compress gives each its
own task. One compressor can be used from several threads at the same time.

## Operating system packages

None: etcpak (`dependencies/etcpak`) is part of `dependencies/`.

## Licence

Apache License 2.0. etcpak has the BSD-3-Clause licence.
