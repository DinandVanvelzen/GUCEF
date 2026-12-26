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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CIMGCODEC_H
#include "gucefIMAGE_CIMGCodec.h"
#define GUCEF_IMAGE_CIMGCODEC_H
#endif /* GUCEF_IMAGE_CIMGCODEC_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECREGISTRY_H
#include "gucefIMAGE_CImageCodecRegistry.h"
#define GUCEF_IMAGE_CIMAGECODECREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGECODECREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#include "gucefIMAGE_CMipChainGenerator.h"
#define GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#endif /* GUCEF_IMAGE_CMIPCHAINGENERATOR_H ? */

#include "gucefIMAGE_CImageConverter.h"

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

typedef GUCEF::vector< UInt32 > TFrameIndexVector;

/*-------------------------------------------------------------------------*/

/** Reads the image of the input, and its meta-data when the format has it */
bool
LoadSource( CORE::CIOAccess& input, const CORE::CString& fromType, CImage& image, CImageConversionResult& result )
{GUCEF_TRACE;

    CImageCodecCapabilities::SImageCodecInfo info;
    if ( !CImageCodecCapabilities::TryGetCodec( fromType, info ) )
    {
        result.SetFailed( "there is no image codec for the format \"" + fromType + "\"" );
        return false;
    }
    if ( !info.canDecode )
    {
        result.SetFailed( "the format \"" + fromType + "\" can be written but not read" );
        return false;
    }

    const UInt64 start = input.Tell();
    if ( !image.Load( input, fromType, true, false ) || !image.HasFrames() )
    {
        result.SetFailed( "the input could not be read as \"" + fromType + "\"" );
        return false;
    }

    // the meta-data is a bonus: a codec that cannot give it does not fail the conversion
    if ( 0 == input.Setpos( start ) )
    {
        CImage withMetaData;
        if ( withMetaData.Load( input, fromType, false, true ) )
            image.GetMetaData() = withMetaData.GetMetaData();
    }
    result.SetSourceFrameCount( image.GetFrameCount() );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The frames to convert, false with the reason in the result when the settings name a frame the image does not have */
bool
SelectFrames( const CImage& image, const CImageConversionSettings& settings, TFrameIndexVector& indices, CImageConversionResult& result )
{GUCEF_TRACE;

    indices.clear();
    if ( settings.IsAllFrames() )
    {
        for ( UInt32 f=0; f<image.GetFrameCount(); ++f )
            indices.push_back( f );
        return true;
    }
    if ( settings.GetFrameIndex() >= image.GetFrameCount() )
    {
        result.SetFailed( "frame " + CORE::UInt32ToString( settings.GetFrameIndex() ) + " was asked for, the image has " +
                          CORE::UInt32ToString( image.GetFrameCount() ) + " frames" );
        return false;
    }
    indices.push_back( settings.GetFrameIndex() );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The image with only the given frames (and their first mipmap level only when asked), sharing the pixel maps of the source */
void
BuildImage( const CImage& source, const TFrameIndexVector& indices, size_t from, size_t count, bool firstLevelOnly, CImage& target )
{GUCEF_TRACE;

    target.Clear();
    for ( size_t i=from; i<from+count; ++i )
    {
        CImage::TMipMapList levels = source.GetFrame( indices[ i ] );
        if ( firstLevelOnly && levels.size() > 1 )
            levels.resize( 1 );
        target.AddFrame( levels, source.GetFrameDurationInMs( indices[ i ] ) );
    }
    target.SetLoopCount( source.GetLoopCount() );
    target.GetMetaData() = source.GetMetaData();
}

/*-------------------------------------------------------------------------*/

/**
 *  Scales the frames of the image that are larger than the largest size of the settings down to it, without their smaller
 *  levels. False with the reason in the result when a picture cannot be scaled
 */
bool
FitImage( CImage& image, const CImageConversionSettings& settings, CImageConversionResult& result )
{GUCEF_TRACE;

    const UInt32 maxSize = settings.GetMaxSize();
    if ( 0 == maxSize )
        return true;
    for ( UInt32 f=0; f<image.GetFrameCount(); ++f )
    {
        CImage::TMipMapList levels = image.GetFrame( f );
        if ( levels.empty() || levels[ 0 ].IsNULL() )
            continue;
        const UInt32 width = levels[ 0 ]->GetWidthInPixels();
        const UInt32 height = levels[ 0 ]->GetHeightInPixels();
        const UInt32 largest = width > height ? width : height;
        if ( largest <= maxSize )
            continue;

        // the resampler has no use for palette indices
        TPixelMapPtr source = levels[ 0 ];
        if ( PSF_PALETTE_INDICES == source->GetPixelStorageFormat() &&
             ( !levels[ 0 ]->ConvertFormatTo( PSF_RGBA, DATATYPE_UINT8, source ) || source.IsNULL() ) )
        {
            result.SetFailed( "a picture with a palette could not be scaled to the largest size" );
            return false;
        }
        UInt32 newWidth = (UInt32) ( ( (UInt64) width * maxSize + largest / 2 ) / largest );
        UInt32 newHeight = (UInt32) ( ( (UInt64) height * maxSize + largest / 2 ) / largest );
        if ( 0 == newWidth ) newWidth = 1;
        if ( 0 == newHeight ) newHeight = 1;
        const bool isFloat = DATATYPE_LE_FLOAT32 == source->GetPixelComponentDataType() || DATATYPE_LE_FLOAT64 == source->GetPixelComponentDataType();
        const TColourSpace colourSpace = isFloat ? COLOURSPACE_LINEAR : settings.GetColourSpace();
        CMipChainSettings fit;
        fit.colourSpace = colourSpace;
        fit.content = COLOURSPACE_SRGB == colourSpace ? IMAGECONTENT_COLOUR : IMAGECONTENT_DATA;
        fit.wrapMode = WRAPMODE_CLAMP;
        fit.alphaWeighted = true;
        TPixelMapPtr scaled;
        if ( !CMipChainGenerator::Resize( *source, newWidth, newHeight, fit, scaled ) || scaled.IsNULL() )
        {
            result.SetFailed( "a picture could not be scaled to the largest size" );
            return false;
        }
        CImage::TMipMapList fitted;
        fitted.push_back( scaled );
        image.SetFrame( fitted, f );
        result.AddNote( "scaled from " + CORE::UInt32ToString( width ) + "x" + CORE::UInt32ToString( height ) + " to " +
                        CORE::UInt32ToString( newWidth ) + "x" + CORE::UInt32ToString( newHeight ), true );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Converts every pixel map of the image to the format, false when one cannot be converted */
bool
ConvertImageFormat( const CImage& source, TPixelStorageFormat format, TBuildinDataType type, CImage& target )
{GUCEF_TRACE;

    target.Clear();
    for ( UInt32 f=0; f<source.GetFrameCount(); ++f )
    {
        const CImage::TMipMapList& levels = source.GetFrame( f );
        CImage::TMipMapList converted;
        for ( size_t l=0; l<levels.size(); ++l )
        {
            TPixelMapPtr pixels = levels[ l ];
            if ( pixels->GetPixelStorageFormat() != format || pixels->GetPixelComponentDataType() != type )
            {
                TPixelMapPtr result;
                if ( !pixels->ConvertFormatTo( format, type, result ) || result.IsNULL() )
                    return false;
                pixels = result;
            }
            converted.push_back( pixels );
        }
        target.AddFrame( converted, source.GetFrameDurationInMs( f ) );
    }
    target.SetLoopCount( source.GetLoopCount() );
    target.GetMetaData() = source.GetMetaData();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsLossyConversion( const CImage& source, TPixelStorageFormat format, TBuildinDataType type, CORE::CString& reason )
{GUCEF_TRACE;

    bool narrowed = false;
    bool alphaDropped = false;
    for ( UInt32 f=0; f<source.GetFrameCount(); ++f )
    {
        const CImage::TMipMapList& levels = source.GetFrame( f );
        for ( size_t l=0; l<levels.size(); ++l )
        {
            const TPixelMapPtr& pixels = levels[ l ];
            if ( CPixelMap::GetPixelChannelSize( pixels->GetPixelComponentDataType() ) > CPixelMap::GetPixelChannelSize( type ) ||
                 ( pixels->GetPixelComponentDataType() != type && ( DATATYPE_LE_FLOAT32 == pixels->GetPixelComponentDataType() ||
                                                                    DATATYPE_LE_FLOAT64 == pixels->GetPixelComponentDataType() ) ) )
                narrowed = true;
            if ( pixels->GetHasAlpha() && !CPixelMap::GetHasAlpha( format ) )
                alphaDropped = true;
        }
    }
    if ( narrowed )
        reason = "the channels are reduced to a narrower type";
    if ( alphaDropped )
        reason += ( reason.IsNULLOrEmpty() ? "" : ", " ) + CORE::CString( "the alpha channel is dropped" );
    return narrowed || alphaDropped;
}

/*-------------------------------------------------------------------------*/

/** Strips redundant all-opaque alpha channels from 8-bit RGBA/BGRA frames (lossless) */
void
StripOpaqueAlpha( CImage& image, CImageConversionResult& result )
{GUCEF_TRACE;

    bool hasStrippableAlpha = false;
    for ( UInt32 f=0; f<image.GetFrameCount(); ++f )
    {
        const CImage::TMipMapList& levels = image.GetFrame( f );
        for ( size_t l=0; l<levels.size(); ++l )
        {
            const TPixelMapPtr& pixels = levels[ l ];
            if ( pixels.IsNULL() || !pixels->GetHasAlpha() )
                continue;
            const TPixelStorageFormat format = pixels->GetPixelStorageFormat();
            const TBuildinDataType dataType = pixels->GetPixelComponentDataType();
            if ( ( PSF_RGBA != format && PSF_BGRA != format ) || DATATYPE_UINT8 != dataType )
                return;
            const UInt32 count = pixels->GetPixelCount();
            const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() );
            if ( GUCEF_NULL == data )
                return;
            for ( UInt32 i=0; i<count; ++i )
            {
                if ( 255 != data[ (size_t) i * 4 + 3 ] )
                    return;
            }
            hasStrippableAlpha = true;
        }
    }

    if ( !hasStrippableAlpha )
        return;

    bool strippedAny = false;
    for ( UInt32 f=0; f<image.GetFrameCount(); ++f )
    {
        const CImage::TMipMapList& levels = image.GetFrame( f );
        CImage::TMipMapList updated;
        updated.reserve( levels.size() );
        bool frameChanged = false;
        for ( size_t l=0; l<levels.size(); ++l )
        {
            TPixelMapPtr pixels = levels[ l ];
            if ( !pixels.IsNULL() && DATATYPE_UINT8 == pixels->GetPixelComponentDataType() &&
                 ( PSF_RGBA == pixels->GetPixelStorageFormat() || PSF_BGRA == pixels->GetPixelStorageFormat() ) )
            {
                const TPixelStorageFormat targetFormat = PSF_RGBA == pixels->GetPixelStorageFormat() ? PSF_RGB : PSF_BGR;
                TPixelMapPtr converted;
                if ( pixels->ConvertFormatTo( targetFormat, DATATYPE_UINT8, converted ) && !converted.IsNULL() )
                {
                    pixels = converted;
                    frameChanged = true;
                }
            }
            updated.push_back( pixels );
        }
        if ( frameChanged )
        {
            image.SetFrame( updated, f );
            strippedAny = true;
        }
    }
    if ( strippedAny )
        result.AddNote( "stripped redundant opaque alpha channel", false );
}

/*-------------------------------------------------------------------------*/

/** Writes the image with the writer of the format: the image codec registry first, the codec registry second, as CImage::Save() does */
bool
EncodeWithCodec( CImage& image, const CORE::CString& toType, const CORE::CValueList& params, CORE::CDynamicBuffer& encoded )
{GUCEF_TRACE;

    encoded.Clear();
    CORE::CDynamicBufferAccess access( &encoded, false );
    bool success = false;
    CImageCodecRegistry::TImageCodecPtr imageCodec;
    if ( CImageGlobal::Instance()->GetImageCodecRegistry().TryLookup( toType, imageCodec, false ) && !imageCodec.IsNULL() )
    {
        success = imageCodec->Encode( image, access, params );
    }
    else
    {
        CORE::CCodecRegistry::TCodecFamilyRegistryPtr codecRegistry;
        CORE::CCodecRegistry::TICodecPtr codec;
        if ( CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryLookup( "ImageCodec", codecRegistry, true ) &&
             codecRegistry->TryLookup( toType, codec, false ) && !codec.IsNULL() )
        {
            CIMGCodec codecUtil( codec );
            success = codecUtil.Encode( image, access, params );
        }
        else
        {
            success = image.Save( access, toType );
        }
    }
    return success && encoded.GetDataSize() > 0;
}

/*-------------------------------------------------------------------------*/

/**
 *  Writes the image to a buffer as a file of the format. When the writer does not take the image as it is, RGBA8 and then
 *  RGB8 are tried and what that changes is noted in the result
 */
bool
EncodeNegotiated( CImage& image                              ,
                  const CORE::CString& toType                ,
                  const CImageConversionSettings& settings   ,
                  CORE::CDynamicBuffer& encoded              ,
                  CImageConversionResult& result             )
{GUCEF_TRACE;

    if ( EncodeWithCodec( image, toType, settings.GetEncoderParams(), encoded ) )
        return true;

    // what is tried when the writer does not take the image as it is: 8 bit pictures first, floating point ones for the formats that hold those
    struct SCandidate { TPixelStorageFormat format; TBuildinDataType type; const char* name; };
    const SCandidate candidates[] =
    {
        { PSF_RGBA, DATATYPE_UINT8, "RGBA 8 bit" }, { PSF_RGB, DATATYPE_UINT8, "RGB 8 bit" },
        { PSF_RGBA, DATATYPE_LE_FLOAT32, "RGBA floating point" }, { PSF_RGB, DATATYPE_LE_FLOAT32, "RGB floating point" }
    };
    CORE::CString refusedForLoss;
    for ( size_t c=0; c<sizeof( candidates ) / sizeof( candidates[ 0 ] ); ++c )
    {
        CORE::CString reason;
        const bool lossy = IsLossyConversion( image, candidates[ c ].format, candidates[ c ].type, reason );
        if ( lossy && !settings.GetAllowLossyConversion() )
        {
            refusedForLoss = reason;
            continue;
        }

        CImage converted;
        if ( !ConvertImageFormat( image, candidates[ c ].format, candidates[ c ].type, converted ) )
            continue;
        if ( EncodeWithCodec( converted, toType, settings.GetEncoderParams(), encoded ) )
        {
            CORE::CString note = "the pixel format was converted to " + CORE::CString( candidates[ c ].name ) + " because the format \"" + toType + "\" cannot hold the image as it is";
            if ( lossy )
                note += ": " + reason;
            result.AddNote( note, lossy );
            return true;
        }
    }

    if ( !refusedForLoss.IsNULLOrEmpty() )
        result.SetFailed( "the format \"" + toType + "\" cannot hold the image without losing information (" + refusedForLoss + ")" );
    else
        result.SetFailed( "the format \"" + toType + "\" could not write the image" );
    return false;
}

/*-------------------------------------------------------------------------*/

/** Validates that the target format can be written */
bool
PrepareTarget( const CORE::CString& toType                       ,
               CImageConversionResult& result                    ,
               CImageCodecCapabilities::SImageCodecInfo& target  )
{GUCEF_TRACE;

    result.Clear();
    if ( !CImageCodecCapabilities::TryGetCodec( toType, target ) )
    {
        result.SetFailed( "there is no image codec for the format \"" + toType + "\"" );
        return false;
    }
    if ( !target.canEncode )
    {
        result.SetFailed( "the format \"" + toType + "\" can be read but not written" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Everything both conversions share until the image is encoded: the target, the source, the frames */
bool
Prepare( CORE::CIOAccess& input                    ,
         const CORE::CString& fromType             ,
         const CORE::CString& toType               ,
         const CImageConversionSettings& settings  ,
         CImageConversionResult& result            ,
         CImageCodecCapabilities::SImageCodecInfo& target ,
         CImage& source                            ,
         TFrameIndexVector& indices                )
{GUCEF_TRACE;

    return PrepareTarget( toType, result, target ) && LoadSource( input, fromType, source, result ) && SelectFrames( source, settings, indices, result );
}

/*-------------------------------------------------------------------------*/

/** Encodes the selected frames of a loaded image into a single output file */
bool
EncodeSingleOutput( const CImage& source                                    ,
                    const TFrameIndexVector& indices                        ,
                    const CImageCodecCapabilities::SImageCodecInfo& target  ,
                    CORE::CIOAccess& output                                 ,
                    const CORE::CString& toType                             ,
                    const CImageConversionSettings& settings                ,
                    CImageConversionResult& result                          )
{GUCEF_TRACE;

    if ( indices.size() > 1 && !target.multipleFrames )
    {
        result.SetFailed( "the format \"" + toType + "\" holds one picture and the image has " + CORE::UInt32ToString( (UInt32) indices.size() ) +
                          " frames: choose a frame or ask for the frames as separate files" );
        return false;
    }

    CImage selected;
    BuildImage( source, indices, 0, indices.size(), !target.mipLevels, selected );
    CORE::CDynamicBuffer encoded;
    if ( !FitImage( selected, settings, result ) )
        return false;
    if ( settings.GetStripOpaqueAlpha() )
        StripOpaqueAlpha( selected, result );
    if ( !EncodeNegotiated( selected, toType, settings, encoded, result ) )
        return false;

    if ( 1 != output.Write( encoded.GetConstBufferPtr(), encoded.GetDataSize(), 1 ) )
    {
        result.SetFailed( "the converted image could not be written to the output" );
        return false;
    }
    result.SetWrittenFrameCount( (UInt32) indices.size() );
    result.SetSuccess();
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImageConverter::CImageConverter( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImageConverter::CImageConverter( const CImageConverter& src )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImageConverter::~CImageConverter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImageConverter&
CImageConverter::operator=( const CImageConverter& src )
{GUCEF_TRACE;

    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CImageConverter::Convert( CORE::CIOAccess& input                     ,
                          const CORE::CString& fromType              ,
                          CORE::CIOAccess& output                    ,
                          const CORE::CString& toType                ,
                          const CImageConversionSettings& settings   ,
                          CImageConversionResult& result             ) const
{GUCEF_TRACE;

    CImageCodecCapabilities::SImageCodecInfo target;
    CImage source;
    TFrameIndexVector indices;
    if ( !Prepare( input, fromType, toType, settings, result, target, source, indices ) )
        return false;

    return EncodeSingleOutput( source, indices, target, output, toType, settings, result );
}

/*-------------------------------------------------------------------------*/

bool
CImageConverter::ConvertImage( const CImage& source                     ,
                               CORE::CIOAccess& output                  ,
                               const CORE::CString& toType              ,
                               const CImageConversionSettings& settings ,
                               CImageConversionResult& result           ) const
{GUCEF_TRACE;

    CImageCodecCapabilities::SImageCodecInfo target;
    if ( !PrepareTarget( toType, result, target ) )
        return false;

    if ( !source.HasFrames() )
    {
        result.SetFailed( "the image has no frames" );
        return false;
    }
    result.SetSourceFrameCount( source.GetFrameCount() );

    TFrameIndexVector indices;
    if ( !SelectFrames( source, settings, indices, result ) )
        return false;

    return EncodeSingleOutput( source, indices, target, output, toType, settings, result );
}

/*-------------------------------------------------------------------------*/

bool
CImageConverter::ConvertToFrames( CORE::CIOAccess& input                     ,
                                  const CORE::CString& fromType              ,
                                  const CORE::CString& toType                ,
                                  const CImageConversionSettings& settings   ,
                                  CImageConversionResult& result             ,
                                  TEncodedFrameVector& frames                ) const
{GUCEF_TRACE;

    frames.clear();
    CImageCodecCapabilities::SImageCodecInfo target;
    CImage source;
    TFrameIndexVector indices;
    if ( !Prepare( input, fromType, toType, settings, result, target, source, indices ) )
        return false;

    TEncodedFrameVector encodedFrames;
    for ( size_t i=0; i<indices.size(); ++i )
    {
        CImage single;
        BuildImage( source, indices, i, 1, !target.mipLevels, single );
        SEncodedFrame frame;
        frame.frameIndex = indices[ i ];
        if ( !FitImage( single, settings, result ) )
            return false;
        if ( settings.GetStripOpaqueAlpha() )
            StripOpaqueAlpha( single, result );
        if ( !EncodeNegotiated( single, toType, settings, frame.data, result ) )
            return false;
        encodedFrames.push_back( frame );
    }

    frames = encodedFrames;
    result.SetWrittenFrameCount( (UInt32) frames.size() );
    result.SetSuccess();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
