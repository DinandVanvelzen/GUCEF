/*
 *  AssetConverterLib: conversion of asset packs into an engine-neutral intermediate and its cooking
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSOR_H
#include "gucefIMAGE_CImageCompressor.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSOR_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSOR_H ? */

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#include "gucefIMAGE_CImageCompressorRegistry.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_IMAGE_CNORMALVARIANCE_H
#include "gucefIMAGE_CNormalVariance.h"
#define GUCEF_IMAGE_CNORMALVARIANCE_H
#endif /* GUCEF_IMAGE_CNORMALVARIANCE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#include "gucefIMAGE_CPixelMapChannelAccess.h"
#define GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#endif /* GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#ifndef GUCEF_IMAGE_CKTX1IMAGECODEC_H
#include "gucefIMAGE_CKtx1ImageCodec.h"
#define GUCEF_IMAGE_CKTX1IMAGECODEC_H
#endif /* GUCEF_IMAGE_CKTX1IMAGECODEC_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODEWORK_H
#include "AssetConverterLib_CTextureEncodeWork.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODEWORK_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODEWORK_H ? */

#include "AssetConverterLib_CTextureEncoder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CTextureEncodeWork::TBufferVector TBufferVector;

/*-------------------------------------------------------------------------*/

/** What a name that starts with 'prefix' is. A struct: a table with aggregate initialisation */
struct SFormatFamily
{
    const char* prefix;
    bool isWholeName;
    UInt32 channels;
    const char* plugin;
    const char* container;      /**< NULL: any */
};

const SFormatFamily FormatFamilies[] =
{
    { "BC1"      , true , 3, "imgcompresspluginSQUISH" , GUCEF_NULL },
    { "BC3"      , true , 4, "imgcompresspluginSQUISH" , GUCEF_NULL },
    { "BC4"      , true , 1, "imgcompresspluginSQUISH" , "dds" },
    { "BC5"      , true , 2, "imgcompresspluginSQUISH" , "dds" },
    { "BC6H"     , true , 3, "imgcompresspluginBC7ENC" , "dds" },
    { "BC7"      , true , 4, "imgcompresspluginBC7ENC" , "dds" },
    { "ETC2_RGB" , true , 3, "imgcompresspluginETCPAK" , "ktx" },
    { "ETC2_RGBA", true , 4, "imgcompresspluginETCPAK" , "ktx" },
    { "EAC_R11"  , true , 1, "imgcompresspluginETCPAK" , "ktx" },
    { "EAC_RG11" , true , 2, "imgcompresspluginETCPAK" , "ktx" },
    { "ASTC_"    , false, 4, "imgcompresspluginASTCENC", "ktx" }
};

/*-------------------------------------------------------------------------*/

const SFormatFamily*
FindFamily( const CORE::CString& format )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) ( sizeof( FormatFamilies ) / sizeof( FormatFamilies[ 0 ] ) ); ++i )
    {
        const SFormatFamily& family = FormatFamilies[ i ];
        if ( family.isWholeName ? format == family.prefix : 0 == format.HasSubstr( family.prefix ) )
            return &family;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

IMAGE::CDdsFile::TFormat
GetDdsFormat( const CORE::CString& format, bool isSrgb )
{GUCEF_TRACE;

    if ( "BC1" == format )
        return isSrgb ? IMAGE::CDdsFile::FORMAT_BC1_SRGB : IMAGE::CDdsFile::FORMAT_BC1;
    if ( "BC3" == format )
        return isSrgb ? IMAGE::CDdsFile::FORMAT_BC3_SRGB : IMAGE::CDdsFile::FORMAT_BC3;
    if ( "BC4" == format )
        return IMAGE::CDdsFile::FORMAT_BC4;
    if ( "BC5" == format )
        return IMAGE::CDdsFile::FORMAT_BC5;
    if ( "BC6H" == format )
        return IMAGE::CDdsFile::FORMAT_BC6H;
    if ( "BC7" == format )
        return isSrgb ? IMAGE::CDdsFile::FORMAT_BC7_SRGB : IMAGE::CDdsFile::FORMAT_BC7;
    return IMAGE::CDdsFile::FORMAT_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

/** The size with which a BC texture can be made on every render system */
UInt32
ToBlockMultiple( UInt32 size )
{GUCEF_TRACE;

    return ( size + 3 ) / 4 * 4;
}

/*-------------------------------------------------------------------------*/

/** How the pixels are filtered when they are made smaller. A mask gets no ringing, so data has a filter without negative weights */
IMAGE::CMipChainSettings
GetMipSettings( const CTextureEncodeSettings& settings )
{GUCEF_TRACE;

    IMAGE::CMipChainSettings mips;
    mips.colourSpace = settings.m_colourSpace;
    mips.content = settings.m_content;
    mips.wrapMode = settings.m_wrapMode;
    if ( IMAGE::IMAGECONTENT_DATA == settings.m_content )
        mips.filter = IMAGE::CPixelMapResampler::GetFilterWithoutRinging( mips.filter );
    return mips;
}

/*-------------------------------------------------------------------------*/

/** The picture as RGBA with 8 bits per channel. A format without alpha gets an opaque picture: BC1 makes transparent texels black */
bool
ToRgba( const IMAGE::CPixelMap& picture, bool keepsAlpha, IMAGE::TPixelMapPtr& rgba )
{GUCEF_TRACE;

    rgba = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( picture ) );
    if ( 0 == picture.GetPixelCount() || !rgba->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) )
        return false;
    UInt8* pixels = static_cast< UInt8* >( rgba->GetDataPtr() );
    const UInt32 count = rgba->GetPixelCount();
    for ( UInt32 p=0; p<count && !keepsAlpha; ++p )
        pixels[ (size_t) p * 4 + 3 ] = 255;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
WriteDds( const CTextureEncodeSettings& settings, bool isOpaque, UInt32 width, UInt32 height, const TBufferVector& blocks, CORE::CIOAccess& output )
{GUCEF_TRACE;

    const IMAGE::CDdsFile::TFormat format = GetDdsFormat( settings.m_format, IMAGE::COLOURSPACE_SRGB == settings.m_colourSpace );
    IMAGE::CDdsFile dds;
    if ( !dds.Create( format, width, height, 1, (UInt32) blocks.size(), 1, false ) )
        return false;
    for ( UInt32 l=0; l<(UInt32) blocks.size(); ++l )
        if ( !dds.SetLevelData( 0, l, blocks[ l ].GetConstBufferPtr(), blocks[ l ].GetDataSize() ) )
            return false;
    if ( isOpaque )
        dds.SetAlphaMode( IMAGE::CDdsFile::ALPHAMODE_OPAQUE );
    return dds.Save( output );
}

/*-------------------------------------------------------------------------*/

/** The first level of the file that is not larger than 'maxSize', 0 for any size; the count of levels when there is none */
UInt32
FindFirstLevel( const IMAGE::CDdsFile& source, UInt32 maxSize )
{GUCEF_TRACE;

    UInt32 level = 0;
    while ( maxSize > 0 && level < source.GetMipCount() && ( source.GetLevelWidth( level ) > maxSize || source.GetLevelHeight( level ) > maxSize ) )
        ++level;
    return level;
}

/*-------------------------------------------------------------------------*/

bool
WriteKtx( const CTextureEncodeSettings& settings, UInt32 width, UInt32 height, const TBufferVector& blocks, CORE::CIOAccess& output )
{GUCEF_TRACE;

    IMAGE::CKtx1ImageCodec::TLevelBufferVector levels;
    for ( size_t l=0; l<blocks.size(); ++l )
        levels.push_back( &blocks[ l ] );
    CORE::CValueList params;
    params.Set( "colourSpace", "linear" );
    return IMAGE::CKtx1ImageCodec::WriteBlockLevels( settings.m_format, width, height, levels, output, params );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CTextureEncoder::Version = 3;
/*-------------------------------------------------------------------------*/

bool
CTextureEncoder::IsBlockFormat( const CORE::CString& format )
{GUCEF_TRACE;

    return GUCEF_NULL != FindFamily( format );
}
/*-------------------------------------------------------------------------*/

bool
CTextureEncoder::IsAvailable( const CORE::CString& format )
{GUCEF_TRACE;

    return IsBlockFormat( format ) && GUCEF_NULL != IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( format );
}
/*-------------------------------------------------------------------------*/

UInt32
CTextureEncoder::GetCacheVersion( UInt32 cookerVersion )
{GUCEF_TRACE;

    static const char* const probes[] = { "BC1", "BC7", "ETC2_RGB", "ASTC_4x4" };      // one per plugin
    const UInt32 probeCount = (UInt32) ( sizeof( probes ) / sizeof( probes[ 0 ] ) );
    UInt32 available = 0;
    for ( UInt32 i=0; i<probeCount; ++i )
        if ( IsAvailable( probes[ i ] ) )
            available |= (UInt32) 1 << i;
    if ( 0 == available )
        return cookerVersion;
    return cookerVersion + 1000 * ( Version * ( (UInt32) 1 << probeCount ) + available );
}
/*-------------------------------------------------------------------------*/

CORE::CString
CTextureEncoder::GetPluginName( const CORE::CString& format )
{GUCEF_TRACE;

    const SFormatFamily* family = FindFamily( format );
    return GUCEF_NULL != family ? CORE::CString( family->plugin ) : CORE::CString::Empty;
}
/*-------------------------------------------------------------------------*/

UInt32
CTextureEncoder::GetChannelCount( const CORE::CString& format )
{GUCEF_TRACE;

    const SFormatFamily* family = FindFamily( format );
    return GUCEF_NULL != family ? family->channels : 0;
}
/*-------------------------------------------------------------------------*/

CORE::CString
CTextureEncoder::GetContainer( const CORE::CString& format, const CORE::CString& preferred )
{GUCEF_TRACE;

    const SFormatFamily* family = FindFamily( format );
    if ( GUCEF_NULL != family && GUCEF_NULL != family->container )
        return family->container;
    return preferred.Equals( "ktx", false ) ? "ktx" : "dds";
}
/*-------------------------------------------------------------------------*/

bool
CTextureEncoder::HasAlphaBlocks( const CORE::CString& format )
{GUCEF_TRACE;

    return "BC3" == format || "ETC2_RGBA" == format;
}

/*-------------------------------------------------------------------------*/

bool
CTextureEncoder::IsOpaque( const IMAGE::CPixelMap& picture )
{GUCEF_TRACE;

    if ( !picture.GetHasAlpha() )
        return true;
    IMAGE::TPixelMapPtr rgba( GUCEF_NEW IMAGE::CPixelMap( picture ) );
    if ( !rgba->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) )
        return false;
    const UInt8* pixels = static_cast< const UInt8* >( rgba->GetDataPtr() );
    const UInt32 count = rgba->GetPixelCount();
    for ( UInt32 p=0; p<count; ++p )
        if ( 255 != pixels[ (size_t) p * 4 + 3 ] )
            return false;
    return true;
}
/*-------------------------------------------------------------------------*/

CORE::CString
CTextureEncoder::GetCopyFormat( const IMAGE::CDdsFile& source, const CTextureEncodeSettings& settings, UInt32 maxSize, bool isOpaque )
{GUCEF_TRACE;

    CORE::CString format;
    switch ( source.GetFormat() )
    {
        case IMAGE::CDdsFile::FORMAT_BC1:
        case IMAGE::CDdsFile::FORMAT_BC1_SRGB: format = "BC1"; break;
        case IMAGE::CDdsFile::FORMAT_BC3:
        case IMAGE::CDdsFile::FORMAT_BC3_SRGB: format = "BC3"; break;
        case IMAGE::CDdsFile::FORMAT_BC4:      format = "BC4"; break;
        case IMAGE::CDdsFile::FORMAT_BC5:      format = "BC5"; break;
        case IMAGE::CDdsFile::FORMAT_BC7:
        case IMAGE::CDdsFile::FORMAT_BC7_SRGB: format = "BC7"; break;
        default: return CORE::CString::Empty;
    }
    const bool isFormat = format == settings.m_format || ( "BC7" == settings.m_format && ( "BC1" == format || "BC3" == format ) );
    // render systems differ in whether BC1 has an alpha
    if ( !isFormat || "dds" != settings.m_container || ( "BC1" == format && !isOpaque ) )
        return CORE::CString::Empty;
    if ( settings.m_isNormalInAlpha || !source.IsValid() || source.IsVolume() || source.GetSliceCount() != 1 || ( settings.m_generateMips && settings.m_isAlphaOpacity && settings.m_alphaCutoff >= 0.0f ) )
        return CORE::CString::Empty;
    const UInt32 first = FindFirstLevel( source, maxSize );
    if ( first >= source.GetMipCount() || 0 != source.GetLevelWidth( first ) % 4 || 0 != source.GetLevelHeight( first ) % 4 )
        return CORE::CString::Empty;
    if ( settings.m_generateMips && source.GetMipCount() != IMAGE::CDdsFile::GetFullMipCount( source.GetWidth(), source.GetHeight(), 1 ) )
        return CORE::CString::Empty;
    return format;
}

/*-------------------------------------------------------------------------*/

bool
CTextureEncoder::CopyBlocks( const IMAGE::CDdsFile& source, const CTextureEncodeSettings& settings, UInt32 maxSize, bool isOpaque, CORE::CDynamicBuffer& file )
{GUCEF_TRACE;

    file.Clear();
    if ( settings.m_format != GetCopyFormat( source, settings, maxSize, isOpaque ) )
        return false;
    const UInt32 first = FindFirstLevel( source, maxSize );
    const UInt32 count = settings.m_generateMips ? source.GetMipCount() - first : 1;
    TBufferVector blocks( count );
    for ( UInt32 l=0; l<count; ++l )
        blocks[ l ].Append( source.GetLevelData( 0, first + l ), (UInt32) source.GetLevelSize( first + l ) );
    CORE::CDynamicBufferAccess output( &file, false );
    return WriteDds( settings, isOpaque, source.GetLevelWidth( first ), source.GetLevelHeight( first ), blocks, output );
}

/*-------------------------------------------------------------------------*/

bool
CTextureEncoder::MakeLevels( const IMAGE::CPixelMap& picture, const CTextureEncodeSettings& settings, IMAGE::CMipChainGenerator::TPixelMapPtrVector& levels, CORE::CString& problem )
{GUCEF_TRACE;

    levels.clear();
    IMAGE::CMipChainSettings mips = GetMipSettings( settings );
    if ( !settings.m_generateMips )
    {
        levels.push_back( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( picture ) ) );
        return true;
    }
    if ( !IMAGE::CMipChainGenerator::Generate( picture, mips, levels ) || levels.empty() )
    {
        problem = "the mipmaps cannot be made";
        return false;
    }
    if ( !settings.m_isAlphaOpacity || IMAGE::IMAGECONTENT_COLOUR != settings.m_content )
        return true;

    // the colour of what is visible; texels that cover nothing keep the plain average, so that the filter of the sampler
    // finds no black beside an edge
    IMAGE::CMipChainGenerator::TPixelMapPtrVector weighted;
    mips.alphaWeighted = true;
    mips.alphaCoverageCutoff = settings.m_alphaCutoff;
    if ( !IMAGE::CMipChainGenerator::Generate( picture, mips, weighted ) || weighted.size() != levels.size() )
    {
        problem = "the mipmaps weighted by the opacity cannot be made";
        return false;
    }
    for ( size_t l=1; l<levels.size(); ++l )
    {
        const UInt8* plain = static_cast< const UInt8* >( levels[ l ]->GetDataPtr() );
        UInt8* visible = static_cast< UInt8* >( weighted[ l ]->GetDataPtr() );
        const UInt32 count = weighted[ l ]->GetPixelCount();
        for ( UInt32 p=0; p<count; ++p )
            if ( 0 == visible[ (size_t) p * 4 + 3 ] )
                for ( UInt32 c=0; c<3; ++c )
                    visible[ (size_t) p * 4 + c ] = plain[ (size_t) p * 4 + c ];
    }
    levels.swap( weighted );
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CTextureEncoder::Resize( const IMAGE::CPixelMap& picture, UInt32 width, UInt32 height, const CTextureEncodeSettings& settings, IMAGE::TPixelMapPtr& resized )
{GUCEF_TRACE;

    IMAGE::CMipChainSettings mips = GetMipSettings( settings );
    mips.alphaWeighted = settings.m_isAlphaOpacity;
    return IMAGE::CMipChainGenerator::Resize( picture, width, height, mips, resized ) && !resized.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
CTextureEncoder::Encode( const IMAGE::CPixelMap& picture         ,
                         const CTextureEncodeSettings& settings  ,
                         CORE::CDynamicBuffer& file              ,
                         CORE::CString& problem                  )
{GUCEF_TRACE;

    file.Clear();
    problem.Clear();
    const SFormatFamily* family = FindFamily( settings.m_format );
    if ( !IsAvailable( settings.m_format ) )
    {
        problem = "there is no image compressor for the format " + settings.m_format;
        return false;
    }
    if ( settings.m_container != GetContainer( settings.m_format, settings.m_container ) )
    {
        problem = "the format " + settings.m_format + " does not go into a file of the format " + settings.m_container;
        return false;
    }

    IMAGE::TPixelMapPtr rgba;
    if ( !ToRgba( picture, family->channels >= 4, rgba ) )
    {
        problem = "the picture cannot be brought to RGBA";
        return false;
    }
    if ( 0 == settings.m_format.HasSubstr( "BC" ) )
    {
        const UInt32 width = ToBlockMultiple( rgba->GetWidthInPixels() );
        const UInt32 height = ToBlockMultiple( rgba->GetHeightInPixels() );
        if ( width != rgba->GetWidthInPixels() || height != rgba->GetHeightInPixels() )
        {
            IMAGE::TPixelMapPtr resampled;
            if ( !Resize( *rgba, width, height, settings, resampled ) )
            {
                problem = "the picture cannot be brought to a size of whole blocks";
                return false;
            }
            rgba = resampled;
        }
    }

    IMAGE::CMipChainGenerator::TPixelMapPtrVector levels;
    if ( !MakeLevels( *rgba, settings, levels, problem ) )
        return false;
    for ( size_t l=0; l<levels.size() && settings.m_isNormalInAlpha; ++l )
    {
        UInt8* pixels = static_cast< UInt8* >( levels[ l ]->GetDataPtr() );
        const UInt32 count = levels[ l ]->GetPixelCount();
        for ( UInt32 p=0; p<count; ++p, pixels+=4 )
        {
            pixels[ 3 ] = pixels[ 0 ];
            pixels[ 0 ] = 255;
            pixels[ 2 ] = 0;
        }
    }
    return EncodeLevels( levels, settings, file, problem );
}
/*-------------------------------------------------------------------------*/

bool
CTextureEncoder::MakeRoughnessLevels( const IMAGE::CPixelMap& surface                        ,
                                      UInt32 roughnessChannel                                ,
                                      const IMAGE::CPixelMap& normals                        ,
                                      Float32 normalScale                                    ,
                                      UInt32 width                                           ,
                                      UInt32 height                                          ,
                                      const CTextureEncodeSettings& settings                 ,
                                      IMAGE::CMipChainGenerator::TPixelMapPtrVector& levels  ,
                                      Float32& largestGain                                   ,
                                      CORE::CString& problem                                 )
{GUCEF_TRACE;

    levels.clear();
    problem.Clear();
    if ( 0 == settings.m_format.HasSubstr( "BC" ) )
    {
        width = ToBlockMultiple( width );
        height = ToBlockMultiple( height );
    }

    // the channels in the order red, green, blue, alpha, with the values as they are
    const bool isSingle = 1 == surface.GetNumberOfChannelsPerPixel();
    IMAGE::TPixelMapPtr ordered;
    const IMAGE::CPixelMap* roughness = &surface;
    if ( IMAGE::PSF_BGR == surface.GetPixelStorageFormat() || IMAGE::PSF_BGRA == surface.GetPixelStorageFormat() )
    {
        if ( !ToRgba( surface, true, ordered ) )
        {
            problem = "the picture with the roughness cannot be brought to RGBA";
            return false;
        }
        roughness = ordered.GetPointerAlways();
    }
    const bool isNormalSigned = IMAGE::CPixelMapChannelAccess::IsSignedInteger( normals.GetPixelComponentDataType() );
    IMAGE::CNormalVariance::TPixelMapPtrVector widened;
    if ( !IMAGE::CNormalVariance::MakeRoughnessLevels( normals, isNormalSigned, normalScale, roughness, roughnessChannel, 1.0f, settings.m_wrapMode, width, height,
                                                       settings.m_generateMips ? IMAGE::CMipChainGenerator::GetLevelCount( width, height, 1 ) : 1, widened, largestGain ) )
    {
        problem = "the roughness cannot be made of its picture and the normal map";
        return false;
    }

    const SFormatFamily* family = FindFamily( settings.m_format );
    const bool keepsAlpha = GUCEF_NULL == family || family->channels >= 4;
    IMAGE::CMipChainGenerator::TPixelMapPtrVector made;
    if ( isSingle )
    {
        for ( size_t l=0; l<widened.size(); ++l )
        {
            IMAGE::TPixelMapPtr level;
            if ( !ToRgba( *widened[ l ], keepsAlpha, level ) )
            {
                problem = "a level of the roughness cannot be brought to RGBA";
                return false;
            }
            made.push_back( level );
        }
        levels.swap( made );
        return true;
    }

    CTextureEncodeSettings data( settings );
    data.m_content = IMAGE::IMAGECONTENT_DATA;
    data.m_colourSpace = IMAGE::COLOURSPACE_LINEAR;
    data.m_isAlphaOpacity = false;
    IMAGE::TPixelMapPtr rgba;
    bool ok = ToRgba( surface, keepsAlpha, rgba );
    if ( ok && ( width != rgba->GetWidthInPixels() || height != rgba->GetHeightInPixels() ) )
    {
        IMAGE::TPixelMapPtr resized;
        ok = Resize( *rgba, width, height, data, resized );
        rgba = resized;
    }
    if ( !ok || !MakeLevels( *rgba, data, made, problem ) || made.size() != widened.size() )
    {
        problem = "the levels of the channels beside the roughness cannot be made";
        return false;
    }
    for ( size_t l=0; l<made.size(); ++l )
    {
        UInt8* texels = static_cast< UInt8* >( made[ l ]->GetDataPtr() );
        const UInt8* values = static_cast< const UInt8* >( widened[ l ]->GetDataPtr() );
        const size_t count = (size_t) made[ l ]->GetPixelCount();
        for ( size_t p=0; p<count; ++p )
            texels[ p * 4 + roughnessChannel ] = values[ p ];
    }
    levels.swap( made );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextureEncoder::EncodeLevels( const IMAGE::CMipChainGenerator::TPixelMapPtrVector& levels ,
                               const CTextureEncodeSettings& settings                      ,
                               CORE::CDynamicBuffer& file                                  ,
                               CORE::CString& problem                                      )
{GUCEF_TRACE;

    file.Clear();
    problem.Clear();
    const SFormatFamily* family = FindFamily( settings.m_format );
    IMAGE::CImageCompressor* compressor = GUCEF_NULL != family ? IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( settings.m_format ) : GUCEF_NULL;
    if ( GUCEF_NULL == compressor )
    {
        problem = "there is no image compressor for the format " + settings.m_format;
        return false;
    }
    if ( settings.m_container != GetContainer( settings.m_format, settings.m_container ) )
    {
        problem = "the format " + settings.m_format + " does not go into a file of the format " + settings.m_container;
        return false;
    }
    if ( levels.empty() || levels[ 0 ].IsNULL() )
    {
        problem = "there are no levels";
        return false;
    }
    const bool isOpaque = family->channels < 4 || IsOpaque( *levels[ 0 ] );
    TBufferVector blocks;
    UInt32 failedLevel = 0;
    CTextureEncodeWork work( levels, settings );
    if ( !work.Encode( blocks, failedLevel ) )
    {
        problem = "the compressor " + compressor->GetName() + " cannot make the level " + CORE::UInt32ToString( failedLevel ) + " of the format " + settings.m_format;
        return false;
    }

    CORE::CDynamicBufferAccess output( &file, false );
    const UInt32 width = levels[ 0 ]->GetWidthInPixels();
    const UInt32 height = levels[ 0 ]->GetHeightInPixels();
    const bool ok = "ktx" == settings.m_container ? WriteKtx( settings, width, height, blocks, output )
                                                : WriteDds( settings, isOpaque, width, height, blocks, output );
    if ( !ok )
    {
        file.Clear();
        problem = "the " + settings.m_container + " file of the format " + settings.m_format + " cannot be made";
    }
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
