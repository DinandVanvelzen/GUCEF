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

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_IMAGE_CKTX1IMAGECODEC_H
#include "gucefIMAGE_CKtx1ImageCodec.h"
#define GUCEF_IMAGE_CKTX1IMAGECODEC_H
#endif /* GUCEF_IMAGE_CKTX1IMAGECODEC_H ? */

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

typedef GUCEF::vector< CORE::CDynamicBuffer > TBufferVector;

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

bool
WriteDds( const CTextureEncodeSettings& settings, bool isOpaque, UInt32 width, UInt32 height, const TBufferVector& blocks, CORE::CIOAccess& output )
{GUCEF_TRACE;

    const IMAGE::CDdsFile::TFormat format = GetDdsFormat( settings.format, IMAGE::COLOURSPACE_SRGB == settings.colourSpace );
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

bool
WriteKtx( const CTextureEncodeSettings& settings, UInt32 width, UInt32 height, const TBufferVector& blocks, CORE::CIOAccess& output )
{GUCEF_TRACE;

    IMAGE::CKtx1ImageCodec::TLevelBufferVector levels;
    for ( size_t l=0; l<blocks.size(); ++l )
        levels.push_back( &blocks[ l ] );
    CORE::CValueList params;
    params.Set( "colourSpace", "linear" );
    return IMAGE::CKtx1ImageCodec::WriteBlockLevels( settings.format, width, height, levels, output, params );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CTextureEncoder::Version = 1;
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

bool
CTextureEncoder::MakeLevels( const IMAGE::CPixelMap& picture, const CTextureEncodeSettings& settings, IMAGE::CMipChainGenerator::TPixelMapPtrVector& levels, CORE::CString& problem )
{GUCEF_TRACE;

    levels.clear();
    IMAGE::CMipChainSettings mips;
    mips.colourSpace = settings.colourSpace;
    mips.content = settings.content;
    mips.wrapMode = settings.wrapMode;
    if ( !settings.generateMips )
    {
        levels.push_back( IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( picture ) ) );
        return true;
    }
    if ( !IMAGE::CMipChainGenerator::Generate( picture, mips, levels ) || levels.empty() )
    {
        problem = "the mipmaps cannot be made";
        return false;
    }
    if ( !settings.isAlphaOpacity || IMAGE::IMAGECONTENT_COLOUR != settings.content )
        return true;

    // the colour of what is visible; texels that cover nothing keep the plain average, so that the filter of the sampler
    // finds no black beside an edge
    IMAGE::CMipChainGenerator::TPixelMapPtrVector weighted;
    mips.alphaWeighted = true;
    mips.alphaCoverageCutoff = settings.alphaCutoff;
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
CTextureEncoder::Encode( const IMAGE::CPixelMap& picture         ,
                         const CTextureEncodeSettings& settings  ,
                         CORE::CDynamicBuffer& file              ,
                         CORE::CString& problem                  )
{GUCEF_TRACE;

    file.Clear();
    problem.Clear();
    const SFormatFamily* family = FindFamily( settings.format );
    if ( !IsAvailable( settings.format ) )
    {
        problem = "there is no image compressor for the format " + settings.format;
        return false;
    }
    if ( settings.container != GetContainer( settings.format, settings.container ) )
    {
        problem = "the format " + settings.format + " does not go into a file of the format " + settings.container;
        return false;
    }

    // RGBA with 8 bits per channel. A format without alpha gets an opaque picture: BC1 makes transparent texels black
    IMAGE::TPixelMapPtr rgba( GUCEF_NEW IMAGE::CPixelMap( picture ) );
    if ( 0 == picture.GetPixelCount() || !rgba->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) )
    {
        problem = "the picture cannot be brought to RGBA";
        return false;
    }
    if ( family->channels < 4 )
    {
        UInt8* pixels = static_cast< UInt8* >( rgba->GetDataPtr() );
        const UInt32 count = rgba->GetPixelCount();
        for ( UInt32 p=0; p<count; ++p )
            pixels[ (size_t) p * 4 + 3 ] = 255;
    }
    if ( 0 == settings.format.HasSubstr( "BC" ) )
    {
        const UInt32 width = ToBlockMultiple( rgba->GetWidthInPixels() );
        const UInt32 height = ToBlockMultiple( rgba->GetHeightInPixels() );
        if ( width != rgba->GetWidthInPixels() || height != rgba->GetHeightInPixels() )
        {
            const IMAGE::TColourSpace space = IMAGE::IMAGECONTENT_COLOUR == settings.content ? settings.colourSpace : IMAGE::COLOURSPACE_LINEAR;
            IMAGE::TPixelMapPtr resampled;
            if ( !IMAGE::CPixelMapResampler::Resample( *rgba, width, height, IMAGE::RESAMPLEFILTER_KAISER, space, settings.wrapMode, resampled ) || resampled.IsNULL() )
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
    return EncodeLevels( levels, settings, file, problem );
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
    const SFormatFamily* family = FindFamily( settings.format );
    IMAGE::CImageCompressor* compressor = GUCEF_NULL != family ? IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().FindByFormat( settings.format ) : GUCEF_NULL;
    if ( GUCEF_NULL == compressor )
    {
        problem = "there is no image compressor for the format " + settings.format;
        return false;
    }
    if ( settings.container != GetContainer( settings.format, settings.container ) )
    {
        problem = "the format " + settings.format + " does not go into a file of the format " + settings.container;
        return false;
    }
    if ( levels.empty() || levels[ 0 ].IsNULL() )
    {
        problem = "there are no levels";
        return false;
    }
    const bool isOpaque = family->channels < 4 || IsOpaque( *levels[ 0 ] );
    TBufferVector blocks( levels.size() );
    for ( size_t l=0; l<levels.size(); ++l )
    {
        if ( !compressor->Compress( *levels[ l ], settings.format, settings.quality, settings.colourSpace, blocks[ l ], GUCEF_NULL ) )
        {
            problem = "the compressor " + compressor->GetName() + " cannot make the level " + CORE::UInt32ToString( (UInt32) l ) + " of the format " + settings.format;
            return false;
        }
    }

    CORE::CDynamicBufferAccess output( &file, false );
    const UInt32 width = levels[ 0 ]->GetWidthInPixels();
    const UInt32 height = levels[ 0 ]->GetHeightInPixels();
    const bool ok = "ktx" == settings.container ? WriteKtx( settings, width, height, blocks, output )
                                                : WriteDds( settings, isOpaque, width, height, blocks, output );
    if ( !ok )
    {
        file.Clear();
        problem = "the " + settings.container + " file of the format " + settings.format + " cannot be made";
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
