/*
 *  gucefIMAGE: GUCEF module providing image utilities
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#define GUCEF_IMAGE_CDDSFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_IMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEF_IMAGE_MACROS_H
#endif /* GUCEF_IMAGE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A DDS texture file as a container of raw level bytes: 2D textures, cube maps, volume (3D) textures and arrays of
 *  those, each with a mip chain, in the pixel formats of lightmaps, probes and reflection cubes (and the block
 *  compressed formats, which are carried as they are). The pixel bytes are neither converted nor interpreted: the
 *  caller fills and reads the levels in the layout of the format (for example IEEE half floats for FORMAT_RGBA16F).
 *
 *  Layout in memory and in the file: slice after slice, in each slice level 0 to the last level, no padding.
 *  A slice is one array element of a 2D or 3D texture, or one face of a cube map; the faces of cube i are the slices
 *  6 i + 0 ... 5 in the order +X, -X, +Y, -Y, +Z, -Z. Rows of a level run top to bottom as stored in the file,
 *  tightly packed; the depth slices of a volume level follow each other inside the level.
 *  Level L measures max( 1, size >> L ) in every dimension; block compressed levels round up to whole 4x4 blocks.
 *
 *  Write: the DX10 header (default), which states every format, the colour space of the sRGB variants, the cube flag,
 *  the array size and the alpha mode; or the legacy header (SetHeaderStyle) for the formats that have a legacy
 *  description (FourCC codes of D3DFMT for the float and block compressed formats, bit masks for the 8 bit formats),
 *  which cannot hold arrays of textures, sRGB, R11G11B10 or BC6H and BC7: Save fails for those. Saving what Load read
 *  gives the same bytes as the input when the input was written by this class.
 *
 *  Read: legacy headers (FourCC D3DFMT 111 ... 116, DXT1 ... DXT5, ATI1, ATI2, BC4U, BC5U, 32 bit RGB masks of RGBA and
 *  BGRA order with or without alpha, 8 bit luminance) and DX10 headers of every format of EFormat, cube maps, volumes
 *  and arrays. Formats outside of EFormat, one dimensional textures and truncated files are refused with a reason in the
 *  log; the object is only touched when the whole file was read. A file with a mip count of 0 or no mip count flag has
 *  one level.
 *
 *  Not thread safe for concurrent changes; const members may run concurrently.
 */
class GUCEF_IMAGE_EXPORT_CPP CDdsFile
{
    public:

    /** The pixel formats; the comment names the DXGI_FORMAT */
    enum EFormat
    {
        FORMAT_UNKNOWN = 0 ,
        FORMAT_G8          ,    /**< R8_UNORM, one 8 bit channel */
        FORMAT_RGBA8       ,    /**< R8G8B8A8_UNORM, bytes r g b a */
        FORMAT_RGBA8_SRGB  ,    /**< R8G8B8A8_UNORM_SRGB */
        FORMAT_BGRA8       ,    /**< B8G8R8A8_UNORM, bytes b g r a */
        FORMAT_BGRA8_SRGB  ,    /**< B8G8R8A8_UNORM_SRGB */
        FORMAT_R16F        ,    /**< R16_FLOAT, one IEEE half float */
        FORMAT_RG16F       ,    /**< R16G16_FLOAT */
        FORMAT_RGBA16F     ,    /**< R16G16B16A16_FLOAT: half floats r g b a */
        FORMAT_R32F        ,    /**< R32_FLOAT */
        FORMAT_RG32F       ,    /**< R32G32_FLOAT */
        FORMAT_RGBA32F     ,    /**< R32G32B32A32_FLOAT */
        FORMAT_R11G11B10F  ,    /**< R11G11B10_FLOAT: one 32 bit word, red in the low 11 bits, green 11, blue 10 */
        FORMAT_BC1         ,    /**< BC1_UNORM (DXT1), 8 bytes per 4x4 block */
        FORMAT_BC1_SRGB    ,
        FORMAT_BC2         ,    /**< BC2_UNORM (DXT3), 16 bytes per block */
        FORMAT_BC2_SRGB    ,
        FORMAT_BC3         ,    /**< BC3_UNORM (DXT5), 16 bytes per block */
        FORMAT_BC3_SRGB    ,
        FORMAT_BC4         ,    /**< BC4_UNORM, 8 bytes per block */
        FORMAT_BC5         ,    /**< BC5_UNORM, 16 bytes per block */
        FORMAT_BC6H        ,    /**< BC6H_UF16, 16 bytes per block */
        FORMAT_BC7         ,    /**< BC7_UNORM, 16 bytes per block */
        FORMAT_BC7_SRGB    ,

        FORMAT_COUNT
    };
    typedef enum EFormat TFormat;

    /** What the header of a written file looks like */
    enum EHeaderStyle
    {
        HEADER_DX10 = 0 ,   /**< with the DX10 extension */
        HEADER_LEGACY       /**< without it, where the format has a legacy description */
    };
    typedef enum EHeaderStyle THeaderStyle;

    /** The alpha mode of the DX10 header */
    enum EAlphaMode
    {
        ALPHAMODE_UNKNOWN = 0 ,
        ALPHAMODE_STRAIGHT    ,
        ALPHAMODE_PREMULTIPLIED ,
        ALPHAMODE_OPAQUE      ,
        ALPHAMODE_CUSTOM
    };
    typedef enum EAlphaMode TAlphaMode;

    CDdsFile( void );

    CDdsFile( const CDdsFile& src );

    ~CDdsFile();

    CDdsFile& operator=( const CDdsFile& src );

    /** Back to the empty state: no texture */
    void Clear( void );

    /**
     *  Makes a zero filled texture. 'depth' > 1 makes a volume texture (not together with a cube or an array of more
     *  than one); 'mipCount' 0 gives the full chain down to 1x1x1; 'arraySize' is the number of array elements, or
     *  the number of cube maps when 'isCube' is set (cubes need width == height). False with the reason in the log
     *  for zero sizes, a mip count above the full chain, or sizes whose bytes do not fit the address space.
     */
    bool Create( TFormat format  ,
                 UInt32 width    ,
                 UInt32 height   ,
                 UInt32 depth    ,
                 UInt32 mipCount ,
                 UInt32 arraySize ,
                 bool isCube     );

    /** Whether the object holds a texture */
    bool IsValid( void ) const;

    TFormat GetFormat( void ) const;

    /** Size of level 0 */
    UInt32 GetWidth( void ) const;
    UInt32 GetHeight( void ) const;
    UInt32 GetDepth( void ) const;

    /** Size of the level: max( 1, size >> level ) */
    UInt32 GetLevelWidth( UInt32 level ) const;
    UInt32 GetLevelHeight( UInt32 level ) const;
    UInt32 GetLevelDepth( UInt32 level ) const;

    UInt32 GetMipCount( void ) const;

    /** Array elements, or cube maps for a cube */
    UInt32 GetArraySize( void ) const;

    bool IsCube( void ) const;

    /** Whether the depth is above 1 */
    bool IsVolume( void ) const;

    /** 6 slices for a cube map, 1 otherwise, per array element */
    UInt32 GetFaceCount( void ) const;

    /** GetArraySize() * GetFaceCount() */
    UInt32 GetSliceCount( void ) const;

    /** The bytes of one level of one slice; 0 for a level that does not exist */
    UInt64 GetLevelSize( UInt32 level ) const;

    /** The bytes of all levels of one slice */
    UInt64 GetSliceSize( void ) const;

    /** All pixel bytes */
    UInt64 GetTotalSize( void ) const;

    /** The bytes of a level of a slice: GetLevelSize( level ) bytes, GUCEF_NULL when the slice or level does not exist */
    UInt8* GetLevelData( UInt32 slice, UInt32 level );
    const UInt8* GetLevelData( UInt32 slice, UInt32 level ) const;

    /** Copies GetLevelSize( level ) bytes into the level; false when the level does not exist or 'size' differs */
    bool SetLevelData( UInt32 slice, UInt32 level, const void* data, UInt64 size );

    void SetHeaderStyle( THeaderStyle style );
    THeaderStyle GetHeaderStyle( void ) const;

    void SetAlphaMode( TAlphaMode mode );
    TAlphaMode GetAlphaMode( void ) const;

    /** Writes the file from the current position; false with the reason in the log */
    bool Save( CORE::CIOAccess& output ) const;

    /** Writes the file to 'path', which is replaced */
    bool Save( const CORE::CString& path ) const;

    /** Reads a file from the current position; the object is unchanged when this fails (reason in the log) */
    bool Load( CORE::CIOAccess& input );

    bool Load( const CORE::CString& path );

    /** Bytes per pixel of an uncompressed format, 0 for the block compressed formats and FORMAT_UNKNOWN */
    static UInt32 GetBytesPerPixel( TFormat format );

    /** Whether the format is block compressed */
    static bool IsBlockCompressed( TFormat format );

    /** The DXGI_FORMAT value of the format, 0 for FORMAT_UNKNOWN */
    static UInt32 GetDxgiFormat( TFormat format );

    /** The format of a DXGI_FORMAT value, FORMAT_UNKNOWN when it is not one of EFormat */
    static TFormat GetFormatOfDxgi( UInt32 dxgiFormat );

    /** The levels of the full chain of a texture of this size: floor( log2( max side ) ) + 1 */
    static UInt32 GetFullMipCount( UInt32 width, UInt32 height, UInt32 depth );

    /** The bytes of one level of one slice for the sizes of that level; 0 for FORMAT_UNKNOWN or zero sizes */
    static UInt64 GetLevelSize( TFormat format, UInt32 width, UInt32 height, UInt32 depth );

    private:

    void UpdateLayout( void );

    UInt32 m_width;
    UInt32 m_height;
    UInt32 m_depth;
    UInt32 m_mipCount;
    UInt32 m_arraySize;
    bool m_isCube;
    TFormat m_format;
    THeaderStyle m_headerStyle;
    TAlphaMode m_alphaMode;
    GUCEF::vector< UInt64 > m_levelOffsets;     /**< offset of each level inside a slice, one more entry: the slice size */
    GUCEF::vector< UInt8 > m_data;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_IMAGE_CDDSFILE_H ? */
