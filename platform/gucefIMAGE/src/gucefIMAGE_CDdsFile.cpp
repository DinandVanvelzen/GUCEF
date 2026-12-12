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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefIMAGE_CDdsFile.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt8 DdsMagic[ 4 ] = { 'D', 'D', 'S', ' ' };
const UInt32 DdsHeaderSize = 124;
const UInt32 DdsPixelFormatSize = 32;
const UInt32 DdsDx10HeaderSize = 20;

/** DDS_HEADER::dwFlags */
const UInt32 DdsdCaps = 0x1;
const UInt32 DdsdHeight = 0x2;
const UInt32 DdsdWidth = 0x4;
const UInt32 DdsdPitch = 0x8;
const UInt32 DdsdPixelFormat = 0x1000;
const UInt32 DdsdMipMapCount = 0x20000;
const UInt32 DdsdLinearSize = 0x80000;
const UInt32 DdsdDepth = 0x800000;

/** DDS_PIXELFORMAT::dwFlags */
const UInt32 DdpfAlphaPixels = 0x1;
const UInt32 DdpfFourCC = 0x4;
const UInt32 DdpfRgb = 0x40;
const UInt32 DdpfLuminance = 0x20000;

/** DDS_HEADER::dwCaps and dwCaps2 */
const UInt32 DdsCapsComplex = 0x8;
const UInt32 DdsCapsTexture = 0x1000;
const UInt32 DdsCapsMipMap = 0x400000;
const UInt32 DdsCaps2CubeMap = 0x200;
const UInt32 DdsCaps2AllFaces = 0xFC00;
const UInt32 DdsCaps2Volume = 0x200000;

const UInt32 D3D10ResourceDimensionTexture1D = 2;
const UInt32 D3D10ResourceDimensionTexture2D = 3;
const UInt32 D3D10ResourceDimensionTexture3D = 4;
const UInt32 D3D10ResourceMiscTextureCube = 0x4;
const UInt32 DdsAlphaModeMask = 0x7;

const UInt32 FourCCDx10 = 0x30315844;       /* "DX10" */
const UInt32 FourCCDxt1 = 0x31545844;
const UInt32 FourCCDxt2 = 0x32545844;
const UInt32 FourCCDxt3 = 0x33545844;
const UInt32 FourCCDxt4 = 0x34545844;
const UInt32 FourCCDxt5 = 0x35545844;
const UInt32 FourCCAti1 = 0x31495441;
const UInt32 FourCCAti2 = 0x32495441;
const UInt32 FourCCBc4u = 0x55344342;
const UInt32 FourCCBc5u = 0x55354342;

/** D3DFMT values of the float formats, used as FourCC */
const UInt32 D3dFmtR16F = 111;
const UInt32 D3dFmtG16R16F = 112;
const UInt32 D3dFmtA16B16G16R16F = 113;
const UInt32 D3dFmtR32F = 114;
const UInt32 D3dFmtG32R32F = 115;
const UInt32 D3dFmtA32B32G32R32F = 116;

/** The sizes beyond which a texture is refused (the sum of its bytes has to be addressable) */
const UInt64 MaxTextureBytes = ( (UInt64) 1 ) << 62;

/** The format table: DXGI value, bytes per pixel or per block, block compressed */
struct SFormatInfo
{
    UInt32 dxgi;
    UInt32 bytes;
    bool isBlock;
};

const SFormatInfo FormatTable[ CDdsFile::FORMAT_COUNT ] =
{
    { 0, 0, false },                                // FORMAT_UNKNOWN
    { 61, 1, false },                               // FORMAT_G8
    { 28, 4, false },                               // FORMAT_RGBA8
    { 29, 4, false },                               // FORMAT_RGBA8_SRGB
    { 87, 4, false },                               // FORMAT_BGRA8
    { 91, 4, false },                               // FORMAT_BGRA8_SRGB
    { 54, 2, false },                               // FORMAT_R16F
    { 34, 4, false },                               // FORMAT_RG16F
    { 10, 8, false },                               // FORMAT_RGBA16F
    { 41, 4, false },                               // FORMAT_R32F
    { 16, 8, false },                               // FORMAT_RG32F
    { 2, 16, false },                               // FORMAT_RGBA32F
    { 26, 4, false },                               // FORMAT_R11G11B10F
    { 71, 8, true },                                // FORMAT_BC1
    { 72, 8, true },                                // FORMAT_BC1_SRGB
    { 74, 16, true },                               // FORMAT_BC2
    { 75, 16, true },                               // FORMAT_BC2_SRGB
    { 77, 16, true },                               // FORMAT_BC3
    { 78, 16, true },                               // FORMAT_BC3_SRGB
    { 80, 8, true },                                // FORMAT_BC4
    { 83, 16, true },                               // FORMAT_BC5
    { 95, 16, true },                               // FORMAT_BC6H
    { 98, 16, true },                               // FORMAT_BC7
    { 99, 16, true }                                // FORMAT_BC7_SRGB
};

/*-------------------------------------------------------------------------*/

bool
MultiplyChecked( UInt64 a, UInt64 b, UInt64& result )
{GUCEF_TRACE;

    if ( 0 != a && b > MaxTextureBytes / a )
        return false;
    result = a * b;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
GetSide( UInt32 size, UInt32 level )
{GUCEF_TRACE;

    const UInt32 side = level >= 32 ? 0 : ( size >> level );
    return side > 0 ? side : 1;
}

/*-------------------------------------------------------------------------*/

/** The description of a format in a legacy pixel format block; false when there is none */
bool
GetLegacyPixelFormat( CDdsFile::TFormat format, UInt32& flags, UInt32& fourCC, UInt32& bitCount, UInt32 ( &masks )[ 4 ] )
{GUCEF_TRACE;

    flags = 0; fourCC = 0; bitCount = 0;
    masks[ 0 ] = masks[ 1 ] = masks[ 2 ] = masks[ 3 ] = 0;
    switch ( format )
    {
        case CDdsFile::FORMAT_G8 : flags = DdpfLuminance; bitCount = 8; masks[ 0 ] = 0xFF; return true;
        case CDdsFile::FORMAT_RGBA8 :
            flags = DdpfRgb | DdpfAlphaPixels; bitCount = 32;
            masks[ 0 ] = 0x000000FF; masks[ 1 ] = 0x0000FF00; masks[ 2 ] = 0x00FF0000; masks[ 3 ] = 0xFF000000;
            return true;
        case CDdsFile::FORMAT_BGRA8 :
            flags = DdpfRgb | DdpfAlphaPixels; bitCount = 32;
            masks[ 0 ] = 0x00FF0000; masks[ 1 ] = 0x0000FF00; masks[ 2 ] = 0x000000FF; masks[ 3 ] = 0xFF000000;
            return true;
        case CDdsFile::FORMAT_R16F : flags = DdpfFourCC; fourCC = D3dFmtR16F; return true;
        case CDdsFile::FORMAT_RG16F : flags = DdpfFourCC; fourCC = D3dFmtG16R16F; return true;
        case CDdsFile::FORMAT_RGBA16F : flags = DdpfFourCC; fourCC = D3dFmtA16B16G16R16F; return true;
        case CDdsFile::FORMAT_R32F : flags = DdpfFourCC; fourCC = D3dFmtR32F; return true;
        case CDdsFile::FORMAT_RG32F : flags = DdpfFourCC; fourCC = D3dFmtG32R32F; return true;
        case CDdsFile::FORMAT_RGBA32F : flags = DdpfFourCC; fourCC = D3dFmtA32B32G32R32F; return true;
        case CDdsFile::FORMAT_BC1 : flags = DdpfFourCC; fourCC = FourCCDxt1; return true;
        case CDdsFile::FORMAT_BC2 : flags = DdpfFourCC; fourCC = FourCCDxt3; return true;
        case CDdsFile::FORMAT_BC3 : flags = DdpfFourCC; fourCC = FourCCDxt5; return true;
        case CDdsFile::FORMAT_BC4 : flags = DdpfFourCC; fourCC = FourCCAti1; return true;
        case CDdsFile::FORMAT_BC5 : flags = DdpfFourCC; fourCC = FourCCAti2; return true;
        default : return false;
    }
}

/*-------------------------------------------------------------------------*/

/** The format of a legacy pixel format block; FORMAT_UNKNOWN when it is not one of CDdsFile */
CDdsFile::TFormat
GetFormatOfLegacy( UInt32 flags, UInt32 fourCC, UInt32 bitCount, const UInt32 ( &masks )[ 4 ], bool& isPremultiplied )
{GUCEF_TRACE;

    isPremultiplied = false;
    if ( 0 != ( flags & DdpfFourCC ) )
    {
        switch ( fourCC )
        {
            case D3dFmtR16F : return CDdsFile::FORMAT_R16F;
            case D3dFmtG16R16F : return CDdsFile::FORMAT_RG16F;
            case D3dFmtA16B16G16R16F : return CDdsFile::FORMAT_RGBA16F;
            case D3dFmtR32F : return CDdsFile::FORMAT_R32F;
            case D3dFmtG32R32F : return CDdsFile::FORMAT_RG32F;
            case D3dFmtA32B32G32R32F : return CDdsFile::FORMAT_RGBA32F;
            case FourCCDxt1 : return CDdsFile::FORMAT_BC1;
            case FourCCDxt2 : isPremultiplied = true; return CDdsFile::FORMAT_BC2;
            case FourCCDxt3 : return CDdsFile::FORMAT_BC2;
            case FourCCDxt4 : isPremultiplied = true; return CDdsFile::FORMAT_BC3;
            case FourCCDxt5 : return CDdsFile::FORMAT_BC3;
            case FourCCAti1 :
            case FourCCBc4u : return CDdsFile::FORMAT_BC4;
            case FourCCAti2 :
            case FourCCBc5u : return CDdsFile::FORMAT_BC5;
            default : return CDdsFile::FORMAT_UNKNOWN;
        }
    }
    if ( 0 != ( flags & DdpfLuminance ) )
        return ( 8 == bitCount && 0xFF == masks[ 0 ] && 0 == ( flags & DdpfAlphaPixels ) ) ? CDdsFile::FORMAT_G8 : CDdsFile::FORMAT_UNKNOWN;
    if ( 0 != ( flags & DdpfRgb ) && 32 == bitCount && 0x0000FF00 == masks[ 1 ] )
    {
        if ( 0x000000FF == masks[ 0 ] && 0x00FF0000 == masks[ 2 ] )
            return CDdsFile::FORMAT_RGBA8;
        if ( 0x00FF0000 == masks[ 0 ] && 0x000000FF == masks[ 2 ] )
            return CDdsFile::FORMAT_BGRA8;
    }
    return CDdsFile::FORMAT_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

UInt32
AlphaModeToDds( CDdsFile::TAlphaMode mode )
{GUCEF_TRACE;

    return (UInt32) mode;
}

/*-------------------------------------------------------------------------*/

void
LogProblem( const CORE::CString& problem )
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsFile: " << problem );
}

/*-------------------------------------------------------------------------*/

bool
WriteChunked( CORE::CIOAccess& output, const UInt8* data, UInt64 size )
{GUCEF_TRACE;

    const UInt64 chunk = 16 * 1024 * 1024;
    UInt64 done = 0;
    while ( done < size )
    {
        const UInt64 count = size - done < chunk ? size - done : chunk;
        if ( 1 != output.Write( data + done, (UInt32) count, 1 ) )
            return false;
        done += count;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDdsFile::CDdsFile( void )
    : m_width( 0 )
    , m_height( 0 )
    , m_depth( 0 )
    , m_mipCount( 0 )
    , m_arraySize( 0 )
    , m_isCube( false )
    , m_format( FORMAT_UNKNOWN )
    , m_headerStyle( HEADER_DX10 )
    , m_alphaMode( ALPHAMODE_UNKNOWN )
    , m_levelOffsets()
    , m_data()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDdsFile::CDdsFile( const CDdsFile& src )
    : m_width( src.m_width )
    , m_height( src.m_height )
    , m_depth( src.m_depth )
    , m_mipCount( src.m_mipCount )
    , m_arraySize( src.m_arraySize )
    , m_isCube( src.m_isCube )
    , m_format( src.m_format )
    , m_headerStyle( src.m_headerStyle )
    , m_alphaMode( src.m_alphaMode )
    , m_levelOffsets( src.m_levelOffsets )
    , m_data( src.m_data )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDdsFile::~CDdsFile()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDdsFile&
CDdsFile::operator=( const CDdsFile& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_width = src.m_width;
        m_height = src.m_height;
        m_depth = src.m_depth;
        m_mipCount = src.m_mipCount;
        m_arraySize = src.m_arraySize;
        m_isCube = src.m_isCube;
        m_format = src.m_format;
        m_headerStyle = src.m_headerStyle;
        m_alphaMode = src.m_alphaMode;
        m_levelOffsets = src.m_levelOffsets;
        m_data = src.m_data;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CDdsFile::Clear( void )
{GUCEF_TRACE;

    m_width = m_height = m_depth = m_mipCount = m_arraySize = 0;
    m_isCube = false;
    m_format = FORMAT_UNKNOWN;
    m_headerStyle = HEADER_DX10;
    m_alphaMode = ALPHAMODE_UNKNOWN;
    m_levelOffsets.clear();
    m_data.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CDdsFile::GetBytesPerPixel( TFormat format )
{GUCEF_TRACE;

    if ( (UInt32) format >= (UInt32) FORMAT_COUNT || FormatTable[ format ].isBlock )
        return 0;
    return FormatTable[ format ].bytes;
}

/*-------------------------------------------------------------------------*/

bool
CDdsFile::IsBlockCompressed( TFormat format )
{GUCEF_TRACE;

    return (UInt32) format < (UInt32) FORMAT_COUNT && FormatTable[ format ].isBlock;
}

/*-------------------------------------------------------------------------*/

UInt32
CDdsFile::GetDxgiFormat( TFormat format )
{GUCEF_TRACE;

    return (UInt32) format < (UInt32) FORMAT_COUNT ? FormatTable[ format ].dxgi : 0;
}

/*-------------------------------------------------------------------------*/

CDdsFile::TFormat
CDdsFile::GetFormatOfDxgi( UInt32 dxgiFormat )
{GUCEF_TRACE;

    if ( 0 == dxgiFormat )
        return FORMAT_UNKNOWN;
    for ( UInt32 i=1; i<(UInt32) FORMAT_COUNT; ++i )
        if ( FormatTable[ i ].dxgi == dxgiFormat )
            return (TFormat) i;
    return FORMAT_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

UInt32
CDdsFile::GetFullMipCount( UInt32 width, UInt32 height, UInt32 depth )
{GUCEF_TRACE;

    UInt32 largest = width > height ? width : height;
    if ( depth > largest )
        largest = depth;
    UInt32 count = 0;
    while ( largest > 0 )
    {
        ++count;
        largest >>= 1;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt64
CDdsFile::GetLevelSize( TFormat format, UInt32 width, UInt32 height, UInt32 depth )
{GUCEF_TRACE;

    if ( (UInt32) format >= (UInt32) FORMAT_COUNT || FORMAT_UNKNOWN == format || 0 == width || 0 == height || 0 == depth )
        return 0;

    const SFormatInfo& info = FormatTable[ format ];
    UInt64 columns = width;
    UInt64 rows = height;
    if ( info.isBlock )
    {
        columns = ( (UInt64) width + 3 ) / 4;
        rows = ( (UInt64) height + 3 ) / 4;
    }
    UInt64 size = 0;
    if ( !MultiplyChecked( columns, rows, size ) ||
         !MultiplyChecked( size, depth, size ) ||
         !MultiplyChecked( size, info.bytes, size ) )
        return 0;
    return size;
}

/*-------------------------------------------------------------------------*/

void
CDdsFile::UpdateLayout( void )
{GUCEF_TRACE;

    m_levelOffsets.clear();
    UInt64 offset = 0;
    for ( UInt32 level=0; level<m_mipCount; ++level )
    {
        m_levelOffsets.push_back( offset );
        offset += GetLevelSize( m_format, GetSide( m_width, level ), GetSide( m_height, level ), GetSide( m_depth, level ) );
    }
    m_levelOffsets.push_back( offset );
}

/*-------------------------------------------------------------------------*/

bool
CDdsFile::Create( TFormat format   ,
                  UInt32 width     ,
                  UInt32 height    ,
                  UInt32 depth     ,
                  UInt32 mipCount  ,
                  UInt32 arraySize ,
                  bool isCube      )
{GUCEF_TRACE;

    if ( (UInt32) format >= (UInt32) FORMAT_COUNT || FORMAT_UNKNOWN == format )
    {
        LogProblem( "cannot create a texture without a pixel format" );
        return false;
    }
    if ( 0 == width || 0 == height || 0 == depth || 0 == arraySize )
    {
        LogProblem( "cannot create a texture with a size of 0" );
        return false;
    }
    if ( isCube && ( width != height || depth != 1 ) )
    {
        LogProblem( "a cube map needs equal width and height and a depth of 1" );
        return false;
    }
    if ( depth > 1 && arraySize > 1 )
    {
        LogProblem( "an array of volume textures cannot be made" );
        return false;
    }
    const UInt32 fullChain = GetFullMipCount( width, height, depth );
    if ( 0 == mipCount )
        mipCount = fullChain;
    else
    if ( mipCount > fullChain )
    {
        LogProblem( "the mip count is above the full chain of the texture" );
        return false;
    }

    CDdsFile created;
    created.m_format = format;
    created.m_width = width;
    created.m_height = height;
    created.m_depth = depth;
    created.m_mipCount = mipCount;
    created.m_arraySize = arraySize;
    created.m_isCube = isCube;
    created.m_headerStyle = m_headerStyle;
    created.m_alphaMode = m_alphaMode;

    for ( UInt32 level=0; level<mipCount; ++level )
    {
        if ( 0 == GetLevelSize( format, GetSide( width, level ), GetSide( height, level ), GetSide( depth, level ) ) )
        {
            LogProblem( "the level sizes of the texture are too large" );
            return false;
        }
    }
    created.UpdateLayout();
    UInt64 total = 0;
    if ( !MultiplyChecked( created.m_levelOffsets.back(), (UInt64) arraySize * ( isCube ? 6 : 1 ), total ) ||
         total > (UInt64) created.m_data.max_size() )
    {
        LogProblem( "the texture is too large to be held in memory" );
        return false;
    }
    created.m_data.assign( (size_t) total, 0 );
    *this = created;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDdsFile::IsValid( void ) const
{GUCEF_TRACE;

    return FORMAT_UNKNOWN != m_format && m_mipCount > 0;
}

/*-------------------------------------------------------------------------*/

CDdsFile::TFormat CDdsFile::GetFormat( void ) const { return m_format; }
UInt32 CDdsFile::GetWidth( void ) const { return m_width; }
UInt32 CDdsFile::GetHeight( void ) const { return m_height; }
UInt32 CDdsFile::GetDepth( void ) const { return m_depth; }
UInt32 CDdsFile::GetMipCount( void ) const { return m_mipCount; }
UInt32 CDdsFile::GetArraySize( void ) const { return m_arraySize; }
bool CDdsFile::IsCube( void ) const { return m_isCube; }
bool CDdsFile::IsVolume( void ) const { return m_depth > 1; }
UInt32 CDdsFile::GetFaceCount( void ) const { return m_isCube ? 6 : 1; }
UInt32 CDdsFile::GetSliceCount( void ) const { return m_arraySize * GetFaceCount(); }
UInt32 CDdsFile::GetLevelWidth( UInt32 level ) const { return level < m_mipCount ? GetSide( m_width, level ) : 0; }
UInt32 CDdsFile::GetLevelHeight( UInt32 level ) const { return level < m_mipCount ? GetSide( m_height, level ) : 0; }
UInt32 CDdsFile::GetLevelDepth( UInt32 level ) const { return level < m_mipCount ? GetSide( m_depth, level ) : 0; }

/*-------------------------------------------------------------------------*/

UInt64
CDdsFile::GetLevelSize( UInt32 level ) const
{GUCEF_TRACE;

    if ( level >= m_mipCount )
        return 0;
    return m_levelOffsets[ level + 1 ] - m_levelOffsets[ level ];
}

/*-------------------------------------------------------------------------*/

UInt64
CDdsFile::GetSliceSize( void ) const
{GUCEF_TRACE;

    return m_levelOffsets.empty() ? 0 : m_levelOffsets.back();
}

/*-------------------------------------------------------------------------*/

UInt64
CDdsFile::GetTotalSize( void ) const
{GUCEF_TRACE;

    return (UInt64) m_data.size();
}

/*-------------------------------------------------------------------------*/

UInt8*
CDdsFile::GetLevelData( UInt32 slice, UInt32 level )
{GUCEF_TRACE;

    if ( level >= m_mipCount || slice >= GetSliceCount() )
        return GUCEF_NULL;
    return &m_data[ (size_t) ( (UInt64) slice * GetSliceSize() + m_levelOffsets[ level ] ) ];
}

/*-------------------------------------------------------------------------*/

const UInt8*
CDdsFile::GetLevelData( UInt32 slice, UInt32 level ) const
{GUCEF_TRACE;

    if ( level >= m_mipCount || slice >= GetSliceCount() )
        return GUCEF_NULL;
    return &m_data[ (size_t) ( (UInt64) slice * GetSliceSize() + m_levelOffsets[ level ] ) ];
}

/*-------------------------------------------------------------------------*/

bool
CDdsFile::SetLevelData( UInt32 slice, UInt32 level, const void* data, UInt64 size )
{GUCEF_TRACE;

    UInt8* target = GetLevelData( slice, level );
    if ( GUCEF_NULL == target || GUCEF_NULL == data || size != GetLevelSize( level ) )
        return false;
    memcpy( target, data, (size_t) size );
    return true;
}

/*-------------------------------------------------------------------------*/

void CDdsFile::SetHeaderStyle( THeaderStyle style ) { m_headerStyle = style; }
CDdsFile::THeaderStyle CDdsFile::GetHeaderStyle( void ) const { return m_headerStyle; }
void CDdsFile::SetAlphaMode( TAlphaMode mode ) { m_alphaMode = mode; }
CDdsFile::TAlphaMode CDdsFile::GetAlphaMode( void ) const { return m_alphaMode; }

/*-------------------------------------------------------------------------*/

bool
CDdsFile::Save( CORE::CIOAccess& output ) const
{GUCEF_TRACE;

    if ( !IsValid() )
    {
        LogProblem( "there is no texture to save" );
        return false;
    }

    const bool isLegacy = HEADER_LEGACY == m_headerStyle;
    UInt32 formatFlags = DdpfFourCC, fourCC = FourCCDx10, bitCount = 0;
    UInt32 masks[ 4 ] = { 0, 0, 0, 0 };
    if ( isLegacy )
    {
        if ( !GetLegacyPixelFormat( m_format, formatFlags, fourCC, bitCount, masks ) )
        {
            LogProblem( "the pixel format has no legacy header, the DX10 header is needed" );
            return false;
        }
        if ( m_arraySize > 1 )
        {
            LogProblem( "the legacy header cannot hold an array of textures, the DX10 header is needed" );
            return false;
        }
    }

    const bool isVolume = IsVolume();
    const bool isBlock = IsBlockCompressed( m_format );
    UInt32 flags = DdsdCaps | DdsdHeight | DdsdWidth | DdsdPixelFormat | ( isBlock ? DdsdLinearSize : DdsdPitch );
    if ( m_mipCount > 1 )
        flags |= DdsdMipMapCount;
    if ( isVolume )
        flags |= DdsdDepth;

    const UInt64 level0Slice = GetLevelSize( m_format, m_width, m_height, 1 );
    const UInt32 pitchOrLinearSize = (UInt32) ( isBlock ? level0Slice : (UInt64) m_width * GetBytesPerPixel( m_format ) );
    const UInt32 caps = DdsCapsTexture | ( ( m_mipCount > 1 || m_isCube || isVolume ) ? DdsCapsComplex : 0 ) | ( m_mipCount > 1 ? DdsCapsMipMap : 0 );
    const UInt32 caps2 = m_isCube ? ( DdsCaps2CubeMap | DdsCaps2AllFaces ) : ( isVolume ? DdsCaps2Volume : 0 );

    CORE::CDynamicBuffer header;
    CORE::CBinaryWireWriter writer( header );
    writer.WriteBytes( DdsMagic, sizeof( DdsMagic ) );
    writer.WriteFixed32( DdsHeaderSize );
    writer.WriteFixed32( flags );
    writer.WriteFixed32( m_height );
    writer.WriteFixed32( m_width );
    writer.WriteFixed32( pitchOrLinearSize );
    writer.WriteFixed32( isVolume ? m_depth : 0 );
    writer.WriteFixed32( m_mipCount > 1 ? m_mipCount : 0 );
    for ( UInt32 i=0; i<11; ++i )
        writer.WriteFixed32( 0 );
    writer.WriteFixed32( DdsPixelFormatSize );
    writer.WriteFixed32( formatFlags );
    writer.WriteFixed32( fourCC );
    writer.WriteFixed32( bitCount );
    for ( UInt32 i=0; i<4; ++i )
        writer.WriteFixed32( masks[ i ] );
    writer.WriteFixed32( caps );
    writer.WriteFixed32( caps2 );
    for ( UInt32 i=0; i<3; ++i )
        writer.WriteFixed32( 0 );                   // caps 3, caps 4 and reserved
    if ( !isLegacy )
    {
        writer.WriteFixed32( GetDxgiFormat( m_format ) );
        writer.WriteFixed32( isVolume ? D3D10ResourceDimensionTexture3D : D3D10ResourceDimensionTexture2D );
        writer.WriteFixed32( m_isCube ? D3D10ResourceMiscTextureCube : 0 );
        writer.WriteFixed32( m_arraySize );
        writer.WriteFixed32( AlphaModeToDds( m_alphaMode ) );
    }
    if ( writer.HasFailed() || 1 != output.Write( header.GetConstBufferPtr(), header.GetDataSize(), 1 ) )
    {
        LogProblem( "the header cannot be written to the output" );
        return false;
    }
    if ( !WriteChunked( output, m_data.empty() ? GUCEF_NULL : &m_data[ 0 ], (UInt64) m_data.size() ) )
    {
        LogProblem( "the pixels cannot be written to the output" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDdsFile::Save( const CORE::CString& path ) const
{GUCEF_TRACE;

    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
    {
        LogProblem( "cannot open \"" + path + "\" for writing" );
        return false;
    }
    return Save( file );
}

/*-------------------------------------------------------------------------*/

bool
CDdsFile::Load( CORE::CIOAccess& input )
{GUCEF_TRACE;

    UInt8 bytes[ 4 + 124 ];
    if ( 1 != input.Read( bytes, sizeof( bytes ), 1 ) )
    {
        LogProblem( "the input is too short to be a DDS file" );
        return false;
    }
    if ( 0 != memcmp( bytes, DdsMagic, sizeof( DdsMagic ) ) )
    {
        LogProblem( "the input is not a DDS file" );
        return false;
    }

    CORE::CBinaryWireReader reader( bytes + 4, DdsHeaderSize );
    UInt32 size = 0, flags = 0, height = 0, width = 0, pitch = 0, depth = 0, mipMapCount = 0;
    reader.ReadFixed32( size );
    reader.ReadFixed32( flags );
    reader.ReadFixed32( height );
    reader.ReadFixed32( width );
    reader.ReadFixed32( pitch );
    reader.ReadFixed32( depth );
    reader.ReadFixed32( mipMapCount );
    reader.SkipBytes( 11 * 4 );
    UInt32 formatSize = 0, formatFlags = 0, fourCC = 0, bitCount = 0;
    UInt32 masks[ 4 ] = { 0, 0, 0, 0 };
    reader.ReadFixed32( formatSize );
    reader.ReadFixed32( formatFlags );
    reader.ReadFixed32( fourCC );
    reader.ReadFixed32( bitCount );
    for ( UInt32 i=0; i<4; ++i )
        reader.ReadFixed32( masks[ i ] );
    UInt32 caps = 0, caps2 = 0;
    reader.ReadFixed32( caps );
    reader.ReadFixed32( caps2 );
    if ( reader.HasFailed() || DdsHeaderSize != size || DdsPixelFormatSize != formatSize )
    {
        LogProblem( "the header of the DDS file does not have the sizes of a DDS header" );
        return false;
    }
    if ( 0 == width || 0 == height )
    {
        LogProblem( "the DDS file has a size of 0" );
        return false;
    }

    CDdsFile loaded;
    bool isCube = 0 != ( caps2 & DdsCaps2CubeMap );
    bool isVolume = 0 != ( caps2 & DdsCaps2Volume );
    UInt32 arraySize = 1;
    if ( isCube && ( DdsCaps2AllFaces != ( caps2 & DdsCaps2AllFaces ) ) )
    {
        LogProblem( "the cube map in the DDS file does not have all six faces" );
        return false;
    }

    if ( 0 != ( formatFlags & DdpfFourCC ) && FourCCDx10 == fourCC )
    {
        UInt8 extension[ 20 ];
        if ( 1 != input.Read( extension, sizeof( extension ), 1 ) )
        {
            LogProblem( "the DX10 header of the DDS file is incomplete" );
            return false;
        }
        CORE::CBinaryWireReader dx10( extension, DdsDx10HeaderSize );
        UInt32 dxgiFormat = 0, dimension = 0, miscFlag = 0, miscFlags2 = 0;
        dx10.ReadFixed32( dxgiFormat );
        dx10.ReadFixed32( dimension );
        dx10.ReadFixed32( miscFlag );
        dx10.ReadFixed32( arraySize );
        dx10.ReadFixed32( miscFlags2 );
        loaded.m_format = GetFormatOfDxgi( dxgiFormat );
        if ( FORMAT_UNKNOWN == loaded.m_format )
        {
            LogProblem( "the DXGI format " + CORE::ToString( dxgiFormat ) + " is not read" );
            return false;
        }
        if ( D3D10ResourceDimensionTexture1D == dimension )
        {
            LogProblem( "one dimensional textures are not read" );
            return false;
        }
        if ( D3D10ResourceDimensionTexture2D != dimension && D3D10ResourceDimensionTexture3D != dimension )
        {
            LogProblem( "the resource dimension " + CORE::ToString( dimension ) + " is not read" );
            return false;
        }
        isCube = 0 != ( miscFlag & D3D10ResourceMiscTextureCube );
        isVolume = D3D10ResourceDimensionTexture3D == dimension;
        if ( 0 == arraySize )
        {
            LogProblem( "the DDS file has an array size of 0" );
            return false;
        }
        const UInt32 alphaMode = miscFlags2 & DdsAlphaModeMask;
        loaded.m_alphaMode = alphaMode <= (UInt32) ALPHAMODE_CUSTOM ? (TAlphaMode) alphaMode : ALPHAMODE_UNKNOWN;
        loaded.m_headerStyle = HEADER_DX10;
    }
    else
    {
        bool isPremultiplied = false;
        loaded.m_format = GetFormatOfLegacy( formatFlags, fourCC, bitCount, masks, isPremultiplied );
        if ( FORMAT_UNKNOWN == loaded.m_format )
        {
            LogProblem( "the pixel format of the DDS file (flags " + CORE::ToString( formatFlags ) + ", FourCC " + CORE::ToString( fourCC ) +
                        ", " + CORE::ToString( bitCount ) + " bits) is not read" );
            return false;
        }
        loaded.m_alphaMode = isPremultiplied ? ALPHAMODE_PREMULTIPLIED : ALPHAMODE_UNKNOWN;
        loaded.m_headerStyle = HEADER_LEGACY;
    }

    loaded.m_width = width;
    loaded.m_height = height;
    loaded.m_depth = ( isVolume && 0 != ( flags & DdsdDepth ) && depth > 0 ) ? depth : 1;
    loaded.m_isCube = isCube;
    loaded.m_arraySize = arraySize;
    if ( isCube && width != height )
    {
        LogProblem( "the cube map in the DDS file is not square" );
        return false;
    }
    if ( isCube && loaded.m_depth != 1 )
    {
        LogProblem( "the cube map in the DDS file has a depth" );
        return false;
    }
    if ( loaded.m_depth > 1 && arraySize > 1 )
    {
        LogProblem( "arrays of volume textures are not read" );
        return false;
    }
    loaded.m_mipCount = ( 0 != ( flags & DdsdMipMapCount ) && mipMapCount > 0 ) ? mipMapCount : 1;
    if ( loaded.m_mipCount > GetFullMipCount( width, height, loaded.m_depth ) )
    {
        LogProblem( "the DDS file has more levels than the full chain" );
        return false;
    }
    for ( UInt32 level=0; level<loaded.m_mipCount; ++level )
    {
        if ( 0 == GetLevelSize( loaded.m_format, GetSide( width, level ), GetSide( height, level ), GetSide( loaded.m_depth, level ) ) )
        {
            LogProblem( "the level sizes of the DDS file are too large" );
            return false;
        }
    }
    loaded.UpdateLayout();
    UInt64 total = 0;
    if ( !MultiplyChecked( loaded.m_levelOffsets.back(), (UInt64) arraySize * ( isCube ? 6 : 1 ), total ) ||
         total > (UInt64) loaded.m_data.max_size() )
    {
        LogProblem( "the DDS file is too large to be held in memory" );
        return false;
    }

    // a truncated file is refused before anything is allocated for its pixels
    const UInt64 inputSize = input.GetSize();
    const UInt64 position = input.Tell();
    if ( inputSize > 0 && inputSize >= position && inputSize - position < total )
    {
        LogProblem( "the file is truncated: its pixels take " + CORE::ToString( total ) + " bytes and " + CORE::ToString( inputSize - position ) + " are there" );
        return false;
    }

    // read in blocks so that an input of unknown size cannot make a huge allocation before it proves to hold the data
    const UInt64 chunk = 16 * 1024 * 1024;
    UInt64 done = 0;
    while ( done < total )
    {
        const UInt64 count = total - done < chunk ? total - done : chunk;
        loaded.m_data.resize( (size_t) ( done + count ) );
        if ( 1 != input.Read( &loaded.m_data[ (size_t) done ], (UInt32) count, 1 ) )
        {
            LogProblem( "the file is truncated: " + CORE::ToString( done ) + " of " + CORE::ToString( total ) + " pixel bytes could be read" );
            return false;
        }
        done += count;
    }
    *this = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDdsFile::Load( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CFileAccess file( path, "rb" );
    if ( !file.IsValid() )
    {
        LogProblem( "cannot open \"" + path + "\" for reading" );
        return false;
    }
    return Load( file );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
