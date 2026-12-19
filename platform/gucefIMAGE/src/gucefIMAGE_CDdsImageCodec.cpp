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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMGCODEC_H
#include "gucefIMAGE_CIMGCodec.h"
#define GUCEF_IMAGE_CIMGCODEC_H
#endif /* GUCEF_IMAGE_CIMGCODEC_H ? */

#ifndef GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H
#include "gucefIMAGE_CTextureContainerSource.h"
#define GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H
#endif /* GUCEF_IMAGE_CTEXTURECONTAINERSOURCE_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_MATH_CFLOAT16_H
#include "gucefMATH_CFloat16.h"
#define GUCEF_MATH_CFLOAT16_H
#endif /* GUCEF_MATH_CFLOAT16_H ? */

#ifndef GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#include "gucefIMAGE_CBlockCompression.h"
#define GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#endif /* GUCEF_IMAGE_CBLOCKCOMPRESSION_H ? */

#include "gucefIMAGE_CDdsImageCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CDdsImageCodec::CodecFamilyName = "ImageCodec";
const CString CDdsImageCodec::CodecTypeName = "dds";
const CString CDdsImageCodec::HeaderParamName = "header";
const CString CDdsImageCodec::HeaderDx10 = "dx10";
const CString CDdsImageCodec::HeaderLegacy = "legacy";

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
const UInt32 DdsdDepth = 0x800000;

/** DDS_PIXELFORMAT::dwFlags */
const UInt32 DdpfAlphaPixels = 0x1;
const UInt32 DdpfFourCC = 0x4;
const UInt32 DdpfRgb = 0x40;

/** DDS_HEADER::dwCaps and dwCaps2 */
const UInt32 DdsCapsComplex = 0x8;
const UInt32 DdsCapsTexture = 0x1000;
const UInt32 DdsCapsMipMap = 0x400000;
const UInt32 DdsCaps2CubeMapBits = 0xFE00;
const UInt32 DdsCaps2Volume = 0x200000;

const UInt32 FourCCDx10 = 0x30315844;       /* "DX10" */

const UInt32 DxgiFormatR8G8B8A8Unorm = 28;
const UInt32 DxgiFormatR8G8B8A8UnormSrgb = 29;
const UInt32 DxgiFormatB8G8R8A8Unorm = 87;
const UInt32 DxgiFormatB8G8R8A8UnormSrgb = 91;

const UInt32 D3D10ResourceDimensionTexture2D = 3;
const UInt32 D3D10ResourceMiscTextureCube = 0x4;

/** DDS_HEADER_DXT10::miscFlags2, the alpha mode */
const UInt32 DdsAlphaModeMask = 0x7;
const UInt32 DdsAlphaModeStraight = 1;
const UInt32 DdsAlphaModePremultiplied = 2;
const UInt32 DdsAlphaModeOpaque = 3;

const UInt32 RedMaskRgba = 0x000000FF;
const UInt32 GreenMask = 0x0000FF00;
const UInt32 BlueMaskRgba = 0x00FF0000;
const UInt32 RedMaskBgra = 0x00FF0000;
const UInt32 BlueMaskBgra = 0x000000FF;
const UInt32 AlphaMask = 0xFF000000;

/*-------------------------------------------------------------------------*/

/** What the headers of a file say */
struct SDdsInfo
{
    UInt32 width;
    UInt32 height;
    UInt32 levelCount;
    TPixelStorageFormat format;
    bool alphaIsUnused;             /**< the fourth byte holds nothing: it is read as 255 */
    bool hasColourSpace;
    TColourSpace colourSpace;
    CString alphaMode;              /**< empty when the file does not say */
    bool isOtherFormat;             /**< the file is not uncompressed 32 bit RGBA or BGRA: the container reader may know the format */
};

/*-------------------------------------------------------------------------*/

CString
FourCCToString( UInt32 fourCC )
{GUCEF_TRACE;

    char text[ 4 ];
    for ( UInt32 i=0; i<4; ++i )
    {
        const char c = (char) ( ( fourCC >> ( i * 8 ) ) & 0xFF );
        text[ i ] = ( c >= 0x20 && c < 0x7F ) ? c : '?';
    }
    CString result;
    result.Set( text, 4 );
    return result;
}

/*-------------------------------------------------------------------------*/

/** Reads the magic and the headers, which leaves the input at the pixels of level 0. False with the reason in 'problem' */
bool
ReadDdsHeaders( CORE::CIOAccess& input, SDdsInfo& info, CString& problem )
{GUCEF_TRACE;

    info.isOtherFormat = false;
    UInt8 bytes[ 4 + DdsHeaderSize ];
    if ( 1 != input.Read( bytes, sizeof( bytes ), 1 ) )
    {
        problem = "the input is too short to be a DDS file";
        return false;
    }
    if ( 0 != memcmp( bytes, DdsMagic, sizeof( DdsMagic ) ) )
    {
        problem = "the input is not a DDS file";
        return false;
    }

    CORE::CBinaryWireReader reader( bytes + 4, DdsHeaderSize );
    UInt32 size = 0, flags = 0, pitch = 0, depth = 0, mipMapCount = 0;
    reader.ReadFixed32( size );
    reader.ReadFixed32( flags );
    reader.ReadFixed32( info.height );
    reader.ReadFixed32( info.width );
    reader.ReadFixed32( pitch );
    reader.ReadFixed32( depth );
    reader.ReadFixed32( mipMapCount );
    reader.SkipBytes( 11 * 4 );
    UInt32 formatSize = 0, formatFlags = 0, fourCC = 0, bitCount = 0, redMask = 0, greenMask = 0, blueMask = 0, alphaMask = 0;
    reader.ReadFixed32( formatSize );
    reader.ReadFixed32( formatFlags );
    reader.ReadFixed32( fourCC );
    reader.ReadFixed32( bitCount );
    reader.ReadFixed32( redMask );
    reader.ReadFixed32( greenMask );
    reader.ReadFixed32( blueMask );
    reader.ReadFixed32( alphaMask );
    UInt32 caps = 0, caps2 = 0;
    reader.ReadFixed32( caps );
    reader.ReadFixed32( caps2 );

    if ( reader.HasFailed() || DdsHeaderSize != size || DdsPixelFormatSize != formatSize )
    {
        problem = "the header of the DDS file does not have the sizes of a DDS header";
        return false;
    }
    if ( 0 != ( caps2 & DdsCaps2CubeMapBits ) )
    {
        problem = "cubemaps are not read";
        return false;
    }
    if ( 0 != ( caps2 & DdsCaps2Volume ) || ( 0 != ( flags & DdsdDepth ) && depth > 1 ) )
    {
        problem = "volume textures are not read";
        return false;
    }
    info.levelCount = ( 0 != ( flags & DdsdMipMapCount ) && mipMapCount > 0 ) ? mipMapCount : 1;
    info.isOtherFormat = false;
    info.alphaIsUnused = false;
    info.hasColourSpace = false;
    info.colourSpace = COLOURSPACE_SRGB;
    info.alphaMode.Clear();

    if ( 0 != ( formatFlags & DdpfFourCC ) )
    {
        if ( FourCCDx10 != fourCC )
        {
            info.isOtherFormat = true;
            problem = "the pixel format \"" + FourCCToString( fourCC ) + "\" is not read";
            return false;
        }
        UInt8 extension[ DdsDx10HeaderSize ];
        if ( 1 != input.Read( extension, sizeof( extension ), 1 ) )
        {
            problem = "the DX10 header of the DDS file is incomplete";
            return false;
        }
        CORE::CBinaryWireReader dx10( extension, DdsDx10HeaderSize );
        UInt32 dxgiFormat = 0, dimension = 0, miscFlag = 0, arraySize = 0, miscFlags2 = 0;
        dx10.ReadFixed32( dxgiFormat );
        dx10.ReadFixed32( dimension );
        dx10.ReadFixed32( miscFlag );
        dx10.ReadFixed32( arraySize );
        dx10.ReadFixed32( miscFlags2 );

        switch ( dxgiFormat )
        {
            case DxgiFormatR8G8B8A8Unorm : info.format = PSF_RGBA; info.colourSpace = COLOURSPACE_LINEAR; break;
            case DxgiFormatR8G8B8A8UnormSrgb : info.format = PSF_RGBA; info.colourSpace = COLOURSPACE_SRGB; break;
            case DxgiFormatB8G8R8A8Unorm : info.format = PSF_BGRA; info.colourSpace = COLOURSPACE_LINEAR; break;
            case DxgiFormatB8G8R8A8UnormSrgb : info.format = PSF_BGRA; info.colourSpace = COLOURSPACE_SRGB; break;
            default :
            {
                info.isOtherFormat = true;
                problem = "the DXGI format " + CORE::UInt32ToString( dxgiFormat ) + " is not read";
                return false;
            }
        }
        info.hasColourSpace = true;
        if ( D3D10ResourceDimensionTexture2D != dimension )
        {
            problem = "only two dimensional textures are read";
            return false;
        }
        if ( 0 != ( miscFlag & D3D10ResourceMiscTextureCube ) )
        {
            problem = "cubemaps are not read";
            return false;
        }
        if ( 1 != arraySize )
        {
            problem = "texture arrays are not read, the file has an array size of " + CORE::UInt32ToString( arraySize );
            return false;
        }
        switch ( miscFlags2 & DdsAlphaModeMask )
        {
            case DdsAlphaModeStraight : info.alphaMode = CTextureContainerSource::AlphaModeStraight; break;
            case DdsAlphaModePremultiplied : info.alphaMode = CTextureContainerSource::AlphaModePremultiplied; break;
            case DdsAlphaModeOpaque : info.alphaMode = CTextureContainerSource::AlphaModeOpaque; break;
            default : break;
        }
    }
    else
    {
        if ( 0 == ( formatFlags & DdpfRgb ) || 32 != bitCount || GreenMask != greenMask )
        {
            info.isOtherFormat = true;
            problem = "the pixel format with " + CORE::UInt32ToString( bitCount ) + " bits is not read";
            return false;
        }
        if ( RedMaskRgba == redMask && BlueMaskRgba == blueMask )
            info.format = PSF_RGBA;
        else
        if ( RedMaskBgra == redMask && BlueMaskBgra == blueMask )
            info.format = PSF_BGRA;
        else
        {
            problem = "the colour masks of the DDS file are neither those of RGBA nor those of BGRA";
            return false;
        }
        if ( 0 != ( formatFlags & DdpfAlphaPixels ) )
        {
            if ( AlphaMask != alphaMask )
            {
                problem = "the alpha mask of the DDS file is not that of the fourth byte";
                return false;
            }
        }
        else
        {
            info.alphaIsUnused = true;
            info.alphaMode = CTextureContainerSource::AlphaModeOpaque;
        }
    }
    return CTextureContainerSource::CheckChain( info.width, info.height, info.levelCount, problem );
}

/*-------------------------------------------------------------------------*/

void
SetDdsMetaData( const SDdsInfo& info, CORE::CValueList& metaData )
{GUCEF_TRACE;

    if ( info.hasColourSpace )
        metaData.Set( CTextureContainerSource::ColourSpaceKey, CORE::CVariant( ToString( info.colourSpace ) ) );
    if ( !info.alphaMode.IsNULLOrEmpty() )
        metaData.Set( CTextureContainerSource::AlphaModeKey, CORE::CVariant( info.alphaMode ) );
}

/*-------------------------------------------------------------------------*/

/** The block compression format of a format of CDdsFile, FORMAT_UNKNOWN for the others */
CBlockCompression::TFormat
GetBlockFormat( CDdsFile::TFormat format )
{GUCEF_TRACE;

    switch ( format )
    {
        case CDdsFile::FORMAT_BC1 : case CDdsFile::FORMAT_BC1_SRGB : return CBlockCompression::FORMAT_BC1;
        case CDdsFile::FORMAT_BC2 : case CDdsFile::FORMAT_BC2_SRGB : return CBlockCompression::FORMAT_BC2;
        case CDdsFile::FORMAT_BC3 : case CDdsFile::FORMAT_BC3_SRGB : return CBlockCompression::FORMAT_BC3;
        case CDdsFile::FORMAT_BC4 : return CBlockCompression::FORMAT_BC4_UNORM;
        case CDdsFile::FORMAT_BC5 : return CBlockCompression::FORMAT_BC5_UNORM;
        case CDdsFile::FORMAT_BC6H : return CBlockCompression::FORMAT_BC6H_UFLOAT;
        case CDdsFile::FORMAT_BC7 : case CDdsFile::FORMAT_BC7_SRGB : return CBlockCompression::FORMAT_BC7;
        default : return CBlockCompression::FORMAT_UNKNOWN;
    }
}

/*-------------------------------------------------------------------------*/

bool
IsSrgbFormat( CDdsFile::TFormat format )
{GUCEF_TRACE;

    return CDdsFile::FORMAT_BC1_SRGB == format || CDdsFile::FORMAT_BC2_SRGB == format || CDdsFile::FORMAT_BC3_SRGB == format || CDdsFile::FORMAT_BC7_SRGB == format;
}

/*-------------------------------------------------------------------------*/

/**
 *  Reads a file of a block compressed format with the container reader, from the position 'fileStart' of the input. False with
 *  the reason in 'problem' for any other file: a cubemap, a volume, an array, or a format that is not block compressed
 */
bool
ReadBlockCompressedFile( CORE::CIOAccess& input, UInt64 fileStart, CDdsFile& file, CBlockCompression::TFormat& format, CString& problem )
{GUCEF_TRACE;

    if ( 0 != input.Setpos( fileStart ) || !file.Load( input ) )
    {
        // the reason is in the log
        return false;
    }
    format = GetBlockFormat( file.GetFormat() );
    if ( CBlockCompression::FORMAT_UNKNOWN == format )
    {
        problem = "the pixel format of the file is not read";
        return false;
    }
    if ( file.IsCube() )
    {
        problem = "cubemaps are not read";
        return false;
    }
    if ( file.IsVolume() )
    {
        problem = "volume textures are not read";
        return false;
    }
    if ( file.GetArraySize() > 1 )
    {
        problem = "texture arrays are not read, the file has an array size of " + CORE::UInt32ToString( file.GetArraySize() );
        return false;
    }
    return CTextureContainerSource::CheckChain( file.GetWidth(), file.GetHeight(), file.GetMipCount(), problem );
}

/*-------------------------------------------------------------------------*/

/** Whether the format holds one or four floating point channels per pixel, as a pixel map of 32 bit floats holds them */
bool
IsReadFloatFormat( CDdsFile::TFormat format )
{GUCEF_TRACE;

    return CDdsFile::FORMAT_R16F == format || CDdsFile::FORMAT_RGBA16F == format || CDdsFile::FORMAT_R32F == format || CDdsFile::FORMAT_RGBA32F == format;
}

/*-------------------------------------------------------------------------*/

/**
 *  Reads a file of an uncompressed floating point format with the container reader, from the position 'fileStart' of the
 *  input. False with an empty 'problem' for a file of another format (the caller goes on), false with the reason in 'problem'
 *  for a cubemap, a volume or an array of such a format
 */
bool
ReadFloatFile( CORE::CIOAccess& input, UInt64 fileStart, CDdsFile& file, CString& problem )
{GUCEF_TRACE;

    if ( 0 != input.Setpos( fileStart ) || !file.Load( input ) )
        return false;
    if ( !IsReadFloatFormat( file.GetFormat() ) )
        return false;
    if ( file.IsCube() )
    {
        problem = "cubemaps are not read";
        return false;
    }
    if ( file.IsVolume() )
    {
        problem = "volume textures are not read";
        return false;
    }
    if ( file.GetArraySize() > 1 )
    {
        problem = "texture arrays are not read, the file has an array size of " + CORE::UInt32ToString( file.GetArraySize() );
        return false;
    }
    return CTextureContainerSource::CheckChain( file.GetWidth(), file.GetHeight(), file.GetMipCount(), problem );
}

/*-------------------------------------------------------------------------*/

/** The pixel map of 32 bit floats of one level of a file of a format that IsReadFloatFormat() accepts */
bool
DecodeFloatLevel( CDdsFile::TFormat format, const UInt8* data, UInt64 size, UInt32 width, UInt32 height, TPixelMapPtr& pixels, CString& problem )
{GUCEF_TRACE;

    const bool half = CDdsFile::FORMAT_R16F == format || CDdsFile::FORMAT_RGBA16F == format;
    const UInt32 channels = CDdsFile::FORMAT_R16F == format || CDdsFile::FORMAT_R32F == format ? 1 : 4;
    const UInt64 values = (UInt64) width * height * channels;
    if ( GUCEF_NULL == data || size < values * ( half ? 2 : 4 ) )
    {
        problem = "the level is truncated";
        return false;
    }
    pixels = TPixelMapPtr( GUCEF_NEW CPixelMap( GUCEF_NULL, width, height, 1 == channels ? PSF_SINGLE_CHANNEL_GRAYSCALE : PSF_RGBA, DATATYPE_LE_FLOAT32 ) );
    Float32* out = static_cast< Float32* >( pixels->GetDataPtr() );
    if ( half )
    {
        for ( UInt64 i=0; i<values; ++i )
            out[ i ] = MATH::CFloat16::FromBits( (UInt16) ( (UInt32) data[ i * 2 ] | ( (UInt32) data[ i * 2 + 1 ] << 8 ) ) ).ToFloat32();
    }
    else
    {
        memcpy( out, data, (size_t) ( values * 4 ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
SetBlockCompressedMetaData( const CDdsFile& file, CORE::CValueList& metaData )
{GUCEF_TRACE;

    metaData.Set( CTextureContainerSource::ColourSpaceKey, CORE::CVariant( ToString( IsSrgbFormat( file.GetFormat() ) ? COLOURSPACE_SRGB : COLOURSPACE_LINEAR ) ) );
    switch ( file.GetAlphaMode() )
    {
        case CDdsFile::ALPHAMODE_STRAIGHT : metaData.Set( CTextureContainerSource::AlphaModeKey, CORE::CVariant( CTextureContainerSource::AlphaModeStraight ) ); break;
        case CDdsFile::ALPHAMODE_PREMULTIPLIED : metaData.Set( CTextureContainerSource::AlphaModeKey, CORE::CVariant( CTextureContainerSource::AlphaModePremultiplied ) ); break;
        case CDdsFile::ALPHAMODE_OPAQUE : metaData.Set( CTextureContainerSource::AlphaModeKey, CORE::CVariant( CTextureContainerSource::AlphaModeOpaque ) ); break;
        default : break;
    }
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDdsImageCodec::CDdsImageCodec( void )
    : CIImageCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDdsImageCodec::CDdsImageCodec( const CDdsImageCodec& src )
    : CIImageCodec( src )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDdsImageCodec::~CDdsImageCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDdsImageCodec&
CDdsImageCodec::operator=( const CDdsImageCodec& src )
{GUCEF_TRACE;

    if ( &src != this )
        CIImageCodec::operator=( src );
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDdsImageCodec::Write( CTextureContainerSource& source ,
                       CORE::CIOAccess& output         ,
                       const CORE::CValueList& params  ,
                       CString& problem                )
{GUCEF_TRACE;

    const CString headerKind = params.GetValueAlways( HeaderParamName, CORE::CVariant( HeaderDx10 ) ).AsString( HeaderDx10 );
    const bool legacy = headerKind.Equals( HeaderLegacy, false );
    if ( !legacy && !headerKind.Equals( HeaderDx10, false ) )
    {
        problem = "\"" + headerKind + "\" is not a DDS header, it is \"" + HeaderDx10 + "\" or \"" + HeaderLegacy + "\"";
        return false;
    }
    TColourSpace colourSpace = COLOURSPACE_SRGB;
    CString alphaMode;
    if ( !source.GetSemantics( params, colourSpace, alphaMode, problem ) )
        return false;

    if ( source.GetFrameCount() > 1 )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: A DDS file holds one picture: the first of the " << source.GetFrameCount() << " frames is written" );
    }
    if ( legacy && CTextureContainerSource::AlphaModePremultiplied == alphaMode )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: The legacy DDS header cannot state that the alpha is premultiplied" );
    }

    const UInt32 levelCount = source.GetLevelCount();
    const bool mipMapped = levelCount > 1;

    CORE::CDynamicBuffer header;
    CORE::CBinaryWireWriter writer( header );
    writer.WriteBytes( DdsMagic, sizeof( DdsMagic ) );
    writer.WriteFixed32( DdsHeaderSize );
    writer.WriteFixed32( DdsdCaps | DdsdHeight | DdsdWidth | DdsdPitch | DdsdPixelFormat | ( mipMapped ? DdsdMipMapCount : 0 ) );
    writer.WriteFixed32( source.GetHeight( 0 ) );
    writer.WriteFixed32( source.GetWidth( 0 ) );
    writer.WriteFixed32( source.GetWidth( 0 ) * 4 );
    writer.WriteFixed32( 0 );                       // depth
    writer.WriteFixed32( levelCount );
    for ( UInt32 i=0; i<11; ++i )
        writer.WriteFixed32( 0 );
    writer.WriteFixed32( DdsPixelFormatSize );
    writer.WriteFixed32( legacy ? ( DdpfRgb | DdpfAlphaPixels ) : DdpfFourCC );
    writer.WriteFixed32( legacy ? 0 : FourCCDx10 );
    writer.WriteFixed32( legacy ? 32 : 0 );
    writer.WriteFixed32( legacy ? RedMaskRgba : 0 );
    writer.WriteFixed32( legacy ? GreenMask : 0 );
    writer.WriteFixed32( legacy ? BlueMaskRgba : 0 );
    writer.WriteFixed32( legacy ? AlphaMask : 0 );
    writer.WriteFixed32( DdsCapsTexture | ( mipMapped ? ( DdsCapsComplex | DdsCapsMipMap ) : 0 ) );
    for ( UInt32 i=0; i<4; ++i )
        writer.WriteFixed32( 0 );                   // caps 2 to 4 and reserved

    if ( !legacy )
    {
        UInt32 ddsAlphaMode = DdsAlphaModeStraight;
        if ( CTextureContainerSource::AlphaModePremultiplied == alphaMode )
            ddsAlphaMode = DdsAlphaModePremultiplied;
        else
        if ( CTextureContainerSource::AlphaModeOpaque == alphaMode )
            ddsAlphaMode = DdsAlphaModeOpaque;
        writer.WriteFixed32( COLOURSPACE_SRGB == colourSpace ? DxgiFormatR8G8B8A8UnormSrgb : DxgiFormatR8G8B8A8Unorm );
        writer.WriteFixed32( D3D10ResourceDimensionTexture2D );
        writer.WriteFixed32( 0 );                   // misc flag
        writer.WriteFixed32( 1 );                   // array size
        writer.WriteFixed32( ddsAlphaMode );
    }
    if ( writer.HasFailed() || 1 != output.Write( header.GetConstBufferPtr(), header.GetDataSize(), 1 ) )
    {
        problem = "the header cannot be written to the output";
        return false;
    }

    CORE::CDynamicBuffer scratch;
    for ( UInt32 level=0; level<levelCount; ++level )
    {
        const UInt8* pixels = GUCEF_NULL;
        if ( !source.GetLevel( level, scratch, pixels, problem ) )
            return false;
        if ( 1 != output.Write( pixels, source.GetLevelSize( level ), 1 ) )
        {
            problem = "level " + CORE::UInt32ToString( level ) + " cannot be written to the output";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDdsImageCodec::Encode( const CImage& inputImage       ,
                        CORE::CIOAccess& encodedOutput )
{GUCEF_TRACE;

    return Encode( inputImage, encodedOutput, CORE::CValueList() );
}

/*-------------------------------------------------------------------------*/

bool
CDdsImageCodec::Encode( const CImage& inputImage       ,
                        CORE::CIOAccess& encodedOutput ,
                        const CORE::CValueList& params )
{GUCEF_TRACE;

    CTextureContainerSource source;
    CString problem;
    if ( source.Attach( inputImage, problem ) && Write( source, encodedOutput, params, problem ) )
        return true;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: The image cannot be encoded: " << problem );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDdsImageCodec::Decode( CORE::CIOAccess& encodedInput ,
                        CImage& outputImage           )
{GUCEF_TRACE;

    const UInt64 fileStart = encodedInput.Tell();
    SDdsInfo info;
    CString problem;
    if ( !ReadDdsHeaders( encodedInput, info, problem ) )
    {
        if ( info.isOtherFormat )
        {
            // the container reader knows the floating point formats
            CDdsFile floatFile;
            CString floatProblem;
            if ( ReadFloatFile( encodedInput, fileStart, floatFile, floatProblem ) )
            {
                CImage::TMipMapList floatLevels;
                for ( UInt32 level=0; level<floatFile.GetMipCount(); ++level )
                {
                    TPixelMapPtr pixels;
                    if ( !DecodeFloatLevel( floatFile.GetFormat(), floatFile.GetLevelData( 0, level ), floatFile.GetLevelSize( level ), floatFile.GetLevelWidth( level ),
                                            floatFile.GetLevelHeight( level ), pixels, floatProblem ) )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: Level " << level << ": " << floatProblem );
                        return false;
                    }
                    floatLevels.push_back( pixels );
                }
                outputImage.Clear();
                outputImage.AddFrame( floatLevels );
                SetBlockCompressedMetaData( floatFile, outputImage.GetMetaData() );
                return true;
            }
            if ( !floatProblem.IsNULLOrEmpty() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: " << floatProblem );
                return false;
            }

            // the container reader knows the block compressed formats
            CDdsFile file;
            CBlockCompression::TFormat blockFormat = CBlockCompression::FORMAT_UNKNOWN;
            CString blockProblem;
            if ( ReadBlockCompressedFile( encodedInput, fileStart, file, blockFormat, blockProblem ) )
            {
                CImage::TMipMapList blockLevels;
                for ( UInt32 level=0; level<file.GetMipCount(); ++level )
                {
                    TPixelMapPtr pixels;
                    if ( !CBlockCompression::DecodeLevel( blockFormat, file.GetLevelData( 0, level ), file.GetLevelSize( level ), file.GetLevelWidth( level ),
                                                          file.GetLevelHeight( level ), pixels, blockProblem ) )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: Level " << level << ": " << blockProblem );
                        return false;
                    }
                    blockLevels.push_back( pixels );
                }
                outputImage.Clear();
                outputImage.AddFrame( blockLevels );
                SetBlockCompressedMetaData( file, outputImage.GetMetaData() );
                return true;
            }
            if ( !blockProblem.IsNULLOrEmpty() )
                problem = blockProblem;
        }
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: " << problem );
        return false;
    }

    // a truncated file is refused before anything is allocated for its pixels
    UInt64 pixelBytes = 0;
    for ( UInt32 level=0; level<info.levelCount; ++level )
        pixelBytes += (UInt64) CTextureContainerSource::GetLevelSide( info.width, level ) * CTextureContainerSource::GetLevelSide( info.height, level ) * 4;
    const UInt64 inputSize = encodedInput.GetSize();
    const UInt64 position = encodedInput.Tell();
    if ( inputSize >= position && inputSize > 0 && inputSize - position < pixelBytes )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: The file is truncated: its levels take " << pixelBytes << " bytes and " << ( inputSize - position ) << " are there" );
        return false;
    }

    CImage::TMipMapList levels;
    for ( UInt32 level=0; level<info.levelCount; ++level )
    {
        const UInt32 width = CTextureContainerSource::GetLevelSide( info.width, level );
        const UInt32 height = CTextureContainerSource::GetLevelSide( info.height, level );
        const UInt32 levelSize = width * height * 4;
        TPixelMapPtr pixels( GUCEF_NEW CPixelMap( GUCEF_NULL, width, height, info.format, DATATYPE_UINT8 ) );
        if ( 1 != encodedInput.Read( pixels->GetDataPtr(), levelSize, 1 ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: The file is truncated in level " << level );
            return false;
        }
        if ( info.alphaIsUnused )
        {
            UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
            for ( UInt32 i=3; i<levelSize; i+=4 )
                data[ i ] = 255;
        }
        levels.push_back( pixels );
    }

    outputImage.Clear();
    outputImage.AddFrame( levels );
    SetDdsMetaData( info, outputImage.GetMetaData() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDdsImageCodec::DecodeMetaData( CORE::CIOAccess& encodedInput ,
                                CORE::CValueList& metaData    )
{GUCEF_TRACE;

    metaData.Clear();
    const UInt64 fileStart = encodedInput.Tell();
    SDdsInfo info;
    CString problem;
    if ( !ReadDdsHeaders( encodedInput, info, problem ) )
    {
        if ( info.isOtherFormat )
        {
            CDdsFile floatFile;
            CString floatProblem;
            if ( ReadFloatFile( encodedInput, fileStart, floatFile, floatProblem ) )
            {
                SetBlockCompressedMetaData( floatFile, metaData );
                return true;
            }
            if ( !floatProblem.IsNULLOrEmpty() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: " << floatProblem );
                return false;
            }
            CDdsFile file;
            CBlockCompression::TFormat blockFormat = CBlockCompression::FORMAT_UNKNOWN;
            CString blockProblem;
            if ( ReadBlockCompressedFile( encodedInput, fileStart, file, blockFormat, blockProblem ) )
            {
                SetBlockCompressedMetaData( file, metaData );
                return true;
            }
            if ( !blockProblem.IsNULLOrEmpty() )
                problem = blockProblem;
        }
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: " << problem );
        return false;
    }
    SetDdsMetaData( info, metaData );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDdsImageCodec::Encode( CORE::CIOAccess& source ,
                        CORE::CIOAccess& dest   )
{GUCEF_TRACE;

    return Encode( source, dest, CORE::CValueList() );
}

/*-------------------------------------------------------------------------*/

bool
CDdsImageCodec::Decode( CORE::CIOAccess& source ,
                        CORE::CIOAccess& dest   )
{GUCEF_TRACE;

    CImage image;
    return Decode( source, image ) && CIMGCodec::SerializeImage( image, dest );
}

/*-------------------------------------------------------------------------*/

bool
CDdsImageCodec::Encode( CORE::CIOAccess& source          ,
                        CORE::CIOAccess& dest            ,
                        const CORE::CValueList& params   )
{GUCEF_TRACE;

    CTextureContainerSource input;
    CString problem;
    if ( input.AttachSerialized( source, problem ) && Write( input, dest, params, problem ) )
    {
        SetLastStatus( CORE::GUCEF_CODEC_STATUS_OK );
        return true;
    }

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DdsImageCodec: The image cannot be encoded: " << problem );
    SetLastStatus( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT, problem.C_String() );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDdsImageCodec::Decode( CORE::CIOAccess& source          ,
                        CORE::CIOAccess& dest            ,
                        const CORE::CValueList& params   )
{GUCEF_TRACE;

    if ( Decode( source, dest ) )
    {
        SetLastStatus( CORE::GUCEF_CODEC_STATUS_OK );
        return true;
    }
    SetLastStatus( CORE::GUCEF_CODEC_STATUS_INVALID_INPUT, "The input cannot be read as DDS" );
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CDdsImageCodec::GetCapabilities( void ) const
{GUCEF_TRACE;

    return GUCEF_CODEC_CAPABILITY_ENCODE | GUCEF_CODEC_CAPABILITY_DECODE | GUCEF_CODEC_CAPABILITY_DETERMINISTIC | GUCEF_CODEC_CAPABILITY_MIP_LEVELS;
}

/*-------------------------------------------------------------------------*/

UInt32
CDdsImageCodec::GetImageCapabilities( void ) const
{GUCEF_TRACE;

    return IMAGECAPABILITY_MIP_LEVELS;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDdsImageCodec::GetType( void ) const
{GUCEF_TRACE;

    return CodecTypeName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDdsImageCodec::GetFamilyName( void ) const
{GUCEF_TRACE;

    return CodecFamilyName;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CDdsImageCodec::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CDdsImageCodec( *this );
}

/*-------------------------------------------------------------------------*/

const CString&
CDdsImageCodec::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::IMAGE::CDdsImageCodec";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
