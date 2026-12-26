/*
 *  gucefVIDEO: GUCEF module providing video decoding and playback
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

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#ifndef GUCEF_IMAGE_CIMAGECONVERTER_H
#include "gucefIMAGE_CImageConverter.h"
#define GUCEF_IMAGE_CIMAGECONVERTER_H
#endif /* GUCEF_IMAGE_CIMAGECONVERTER_H ? */

#ifndef GUCEF_VIDEO_CVIDEOGLOBAL_H
#include "gucefVIDEO_CVideoGlobal.h"
#define GUCEF_VIDEO_CVIDEOGLOBAL_H
#endif /* GUCEF_VIDEO_CVIDEOGLOBAL_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCODECREGISTRY_H
#include "gucefVIDEO_CVideoCodecRegistry.h"
#define GUCEF_VIDEO_CVIDEOCODECREGISTRY_H
#endif /* GUCEF_VIDEO_CVIDEOCODECREGISTRY_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCODECCAPABILITIES_H
#include "gucefVIDEO_CVideoCodecCapabilities.h"
#define GUCEF_VIDEO_CVIDEOCODECCAPABILITIES_H
#endif /* GUCEF_VIDEO_CVIDEOCODECCAPABILITIES_H ? */

#ifndef GUCEF_VIDEO_CFITTEDVIDEOSOURCE_H
#include "gucefVIDEO_CFittedVideoSource.h"
#define GUCEF_VIDEO_CFITTEDVIDEOSOURCE_H
#endif /* GUCEF_VIDEO_CFITTEDVIDEOSOURCE_H ? */

#ifndef GUCEF_VIDEO_CIMAGEVIDEOSOURCE_H
#include "gucefVIDEO_CImageVideoSource.h"
#define GUCEF_VIDEO_CIMAGEVIDEOSOURCE_H
#endif /* GUCEF_VIDEO_CIMAGEVIDEOSOURCE_H ? */

#include "gucefVIDEO_CVideoConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VIDEO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
CleanFormatToken( const CORE::CString& type )
{GUCEF_TRACE;

    CORE::CString cleaned = type.Lowercase();
    if ( 0 == cleaned.HasChar( '.' ) )
        cleaned = cleaned.CutChars( 1, true );
    return cleaned;
}

/*-------------------------------------------------------------------------*/

static bool
EncodeFromSource( TVideoSourcePtr source                    ,
                  CORE::CIOAccess& output                   ,
                  const CORE::CString& targetContainer      ,
                  const CORE::CString& targetEncoding       ,
                  CVideoCodecRegistry::TVideoCodecPtr writer,
                  const CVideoConversionSettings& settings  ,
                  CVideoConversionResult& result            ,
                  CIVideoTranscodeProgress* progress        )
{GUCEF_TRACE;

    if ( source.IsNULL() || !source->GetFormat().IsValid() )
    {
        result.SetFailed( "the video source is invalid" );
        return false;
    }
    if ( writer.IsNULL() || !writer->CanEncode() )
    {
        result.SetFailed( "the codec for ." + targetContainer + " videos does not support encoding" );
        return false;
    }

    const CVideoFormat sourceFormat = source->GetFormat();
    UInt32 width = sourceFormat.GetWidth();
    UInt32 height = sourceFormat.GetHeight();
    CFittedVideoSource::FitSize( width, height, settings.GetMaxWidth(), settings.GetMaxHeight() );

    UInt32 divisor = 1;
    const Float64 maxFps = settings.GetMaxFps();
    while ( maxFps > 0.0 && divisor < 1000 && sourceFormat.GetFrameRate() / divisor > maxFps * 1.001 )
        ++divisor;

    if ( width != sourceFormat.GetWidth() || height != sourceFormat.GetHeight() || divisor > 1 )
    {
        if ( width != sourceFormat.GetWidth() || height != sourceFormat.GetHeight() )
        {
            result.AddNote( "resized from " + CORE::UInt32ToString( sourceFormat.GetWidth() ) + "x" + CORE::UInt32ToString( sourceFormat.GetHeight() ) +
                            " to " + CORE::UInt32ToString( width ) + "x" + CORE::UInt32ToString( height ), true );
        }
        if ( divisor > 1 )
        {
            result.AddNote( "frame rate divided by " + CORE::UInt32ToString( divisor ), true );
        }
        source = TVideoSourcePtr( GUCEF_NEW CFittedVideoSource( source, width, height, divisor ) ); // GUCEF_ALLOC_JUSTIFIED: owned by TVideoSourcePtr
    }

    const CVideoFormat fittedFormat = source->GetFormat();
    const UInt32 factor = ( !settings.GetUpscaler().IsNULLOrEmpty() && settings.GetUpscaleFactor() >= 2 )
        ? settings.GetUpscaleFactor()
        : 1;
    const CVideoFormat sinkFormat( fittedFormat.GetWidth() * factor,
                                   fittedFormat.GetHeight() * factor,
                                   IMAGE::PSF_RGBA,
                                   fittedFormat.GetFrameRateNumerator(),
                                   fittedFormat.GetFrameRateDenominator(),
                                   fittedFormat.GetFrameCount() );

    CIVideoCodec::TAudioFormatVector tracks;
    for ( UInt32 t=0; t<source->GetAudioTrackCount(); ++t )
    {
        AUDIO::CAudioFormat track;
        if ( source->GetAudioTrackFormat( t, track ) )
            tracks.push_back( track );
    }

    CORE::CValueList options;
    settings.BuildCodecOptions( options );
    if ( !targetEncoding.IsNULLOrEmpty() )
        options.Set( "codec", targetEncoding );

    TVideoSinkPtr sink;
    if ( !writer->OpenSink( output, sinkFormat, tracks, sink, options ) || sink.IsNULL() )
    {
        result.SetFailed( "the encoder of ." + targetContainer + " does not accept a video of " +
                          CORE::UInt32ToString( sinkFormat.GetWidth() ) + "x" + CORE::UInt32ToString( sinkFormat.GetHeight() ) );
        return false;
    }

    const bool isDone = CVideoTranscoder::Transcode( source, sink, settings.GetUpscaler(), factor, progress );
    const UInt64 frames = sink->GetFramesWritten();
    sink.Unlink();
    if ( !isDone || source->HasFailed() )
    {
        result.SetFailed( "the video could not be transcoded" );
        return false;
    }

    const Float64 fps = sinkFormat.GetFrameRate();
    const Float64 seconds = fps > 0.0 ? (Float64) frames / fps : 0.0;
    result.SetWidth( sinkFormat.GetWidth() );
    result.SetHeight( sinkFormat.GetHeight() );
    result.SetFramesWritten( frames );
    result.SetFramesPerSecond( fps );
    result.SetAudioTracks( (UInt32) tracks.size() );
    result.SetDurationInMs( (UInt64) ( seconds * 1000.0 + 0.5 ) );
    result.SetSuccess();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVideoConverter::CVideoConverter( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVideoConverter::CVideoConverter( const CVideoConverter& src )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVideoConverter::~CVideoConverter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVideoConverter&
CVideoConverter::operator=( const CVideoConverter& src )
{GUCEF_TRACE;

    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CVideoConverter::Convert( CORE::CIOAccess& input                    ,
                          const CORE::CString& fromType             ,
                          CORE::CIOAccess& output                   ,
                          const CORE::CString& toType               ,
                          const CVideoConversionSettings& settings  ,
                          CVideoConversionResult& result            ,
                          CIVideoTranscodeProgress* progress        ) const
{GUCEF_TRACE;

    result.Clear();
    const CORE::CString sourceType = CleanFormatToken( fromType );
    CORE::CString targetContainer;
    CORE::CString targetEncoding;
    CVideoCodecCapabilities::ParseFormat( toType, targetContainer, targetEncoding );

    if ( sourceType.IsNULLOrEmpty() || targetContainer.IsNULLOrEmpty() )
    {
        result.SetFailed( "the source or target format is empty" );
        return false;
    }

    CVideoCodecRegistry& videoRegistry = CVideoGlobal::Instance()->GetVideoCodecRegistry();
    CVideoCodecRegistry::TVideoCodecPtr videoReader;
    CVideoCodecRegistry::TVideoCodecPtr videoWriter;
    const bool isVideoSource = videoRegistry.TryFindCodec( sourceType, videoReader ) && !videoReader.IsNULL();
    const bool isVideoTarget = videoRegistry.TryFindCodec( targetContainer, videoWriter ) && !videoWriter.IsNULL();

    IMAGE::CImageCodecCapabilities::SImageCodecInfo imageSourceInfo;
    IMAGE::CImageCodecCapabilities::SImageCodecInfo imageTargetInfo;
    const bool isImageSource = !isVideoSource && IMAGE::CImageCodecCapabilities::TryGetCodec( sourceType, imageSourceInfo ) && imageSourceInfo.canDecode;
    const bool isImageTarget = !isVideoTarget && targetEncoding.IsNULLOrEmpty() && IMAGE::CImageCodecCapabilities::TryGetCodec( targetContainer, imageTargetInfo ) && imageTargetInfo.canEncode;

    if ( isVideoSource && isVideoTarget )
    {
        TVideoSourcePtr source;
        if ( !videoReader->OpenSource( input, source ) || source.IsNULL() || !source->GetFormat().IsValid() )
        {
            result.SetFailed( "the input could not be read as ." + sourceType + " video" );
            return false;
        }
        return EncodeFromSource( source, output, targetContainer, targetEncoding, videoWriter, settings, result, progress );
    }

    if ( isImageSource && isVideoTarget )
    {
        IMAGE::CImage image;
        if ( !image.Load( input, sourceType, true, false ) || !image.HasFrames() )
        {
            result.SetFailed( "the input could not be read as ." + sourceType + " image" );
            return false;
        }
        return ConvertFromImage( image, output, toType, settings, result, progress );
    }

    if ( isVideoSource && isImageTarget )
    {
        IMAGE::CImage decoded;
        if ( !DecodeToImage( input, sourceType, decoded, result ) )
            return false;

        IMAGE::CImageConversionSettings imgSettings;
        const UInt32 maxSide = settings.GetMaxWidth() > settings.GetMaxHeight() ? settings.GetMaxWidth() : settings.GetMaxHeight();
        imgSettings.SetMaxSize( maxSide );
        imgSettings.SetAllowLossyConversion( settings.GetAllowLossyConversion() );
        imgSettings.GetEncoderParams() = settings.GetEncoderParams();

        IMAGE::CImageConversionResult imgResult;
        if ( !IMAGE::CImageConverter().ConvertImage( decoded, output, targetContainer, imgSettings, imgResult ) )
        {
            result.SetFailed( imgResult.GetProblem() );
            return false;
        }
        const CORE::CString::StringVector& notes = imgResult.GetNotes();
        for ( size_t i=0; i<notes.size(); ++i )
            result.AddNote( notes[ i ], imgResult.HasLoss() );
        result.SetFramesWritten( imgResult.GetWrittenFrameCount() );
        IMAGE::TPixelMapPtr first;
        if ( decoded.TryGetPixelMap( 0, 0, first ) && !first.IsNULL() )
        {
            result.SetWidth( first->GetWidthInPixels() );
            result.SetHeight( first->GetHeightInPixels() );
        }
        result.SetSuccess();
        return true;
    }

    if ( !isVideoSource && !isImageSource )
        result.SetFailed( "no video or image codec can read ." + sourceType );
    else
        result.SetFailed( "no video or image codec can write ." + targetContainer );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CVideoConverter::ConvertFromImage( const IMAGE::CImage& image                ,
                                   CORE::CIOAccess& output                   ,
                                   const CORE::CString& toType               ,
                                   const CVideoConversionSettings& settings  ,
                                   CVideoConversionResult& result            ,
                                   CIVideoTranscodeProgress* progress        ) const
{GUCEF_TRACE;

    result.Clear();
    if ( !image.HasFrames() )
    {
        result.SetFailed( "the image has no frames" );
        return false;
    }

    CORE::CString targetContainer;
    CORE::CString targetEncoding;
    CVideoCodecCapabilities::ParseFormat( toType, targetContainer, targetEncoding );
    if ( targetContainer.IsNULLOrEmpty() )
    {
        result.SetFailed( "the target video format is empty" );
        return false;
    }

    CVideoCodecCapabilities::CVideoCodecInfo codecInfo;
    if ( !CVideoCodecCapabilities::TryGetCodec( targetContainer, codecInfo ) )
    {
        result.SetFailed( "no codec for ." + targetContainer + " videos is loaded" );
        return false;
    }

    CVideoCodecRegistry::TVideoCodecPtr writer;
    if ( !CVideoGlobal::Instance()->GetVideoCodecRegistry().TryFindCodec( targetContainer, writer ) || writer.IsNULL() || !codecInfo.m_canEncode )
    {
        result.SetFailed( "the codec for ." + targetContainer + " videos does not support encoding" );
        return false;
    }

    CImageVideoSource* rawSource = GUCEF_NEW CImageVideoSource( image, settings.GetDefaultFps(), settings.GetMaxFps() ); // GUCEF_ALLOC_JUSTIFIED: owned by TVideoSourcePtr
    const bool hasAlpha = rawSource->HasNonOpaqueAlpha();
    TVideoSourcePtr source( rawSource );
    if ( !source->GetFormat().IsValid() )
    {
        result.SetFailed( "the image frames could not be converted into a video source" );
        return false;
    }

    if ( hasAlpha && !codecInfo.m_supportsAlpha )
    {
        if ( !settings.GetAllowLossyConversion() )
        {
            result.SetFailed( "the image contains transparency and the video format \"" + targetContainer + "\" does not support an alpha channel" );
            return false;
        }
        result.AddNote( "the alpha channel is dropped because the video format \"" + targetContainer + "\" is opaque", true );
    }

    return EncodeFromSource( source, output, targetContainer, targetEncoding, writer, settings, result, progress );
}

/*-------------------------------------------------------------------------*/

bool
CVideoConverter::DecodeToImage( CORE::CIOAccess& input         ,
                                const CORE::CString& fromType  ,
                                IMAGE::CImage& outputImage     ,
                                CVideoConversionResult& result ,
                                UInt32 maxFrames               ) const
{GUCEF_TRACE;

    result.Clear();
    outputImage.Clear();

    const CORE::CString sourceType = CleanFormatToken( fromType );
    CVideoCodecRegistry::TVideoCodecPtr reader;
    if ( sourceType.IsNULLOrEmpty() || !CVideoGlobal::Instance()->GetVideoCodecRegistry().TryFindCodec( sourceType, reader ) || reader.IsNULL() )
    {
        result.SetFailed( "no codec for ." + sourceType + " videos is loaded" );
        return false;
    }

    TVideoSourcePtr source;
    if ( !reader->OpenSource( input, source ) || source.IsNULL() || !source->GetFormat().IsValid() )
    {
        result.SetFailed( "the input could not be read as ." + sourceType + " video" );
        return false;
    }

    const CVideoFormat format = source->GetFormat();
    const Float64 fps = format.GetFrameRate();
    const UInt32 defaultDurationMs = fps > 0.0 ? (UInt32) ( 1000.0 / fps + 0.5 ) : 40;

    CVideoFrame frame;
    IMAGE::TPixelMapPtr rgba;
    GUCEF::vector< UInt64 > timestampsUs;
    UInt32 decodedCount = 0;

    while ( ( 0 == maxFrames || decodedCount < maxFrames ) && source->DecodeNextFrame( frame, GUCEF_NULL ) )
    {
        if ( !frame.ConvertTo32Bit( IMAGE::PSF_RGBA, rgba ) || rgba.IsNULL() )
        {
            outputImage.Clear();
            result.SetFailed( "a decoded video frame could not be converted to RGBA8" );
            return false;
        }
        IMAGE::TPixelMapPtr copy( GUCEF_NEW IMAGE::CPixelMap( *rgba ) ); // GUCEF_ALLOC_JUSTIFIED: owned by TPixelMapPtr
        outputImage.AddFrame( copy, defaultDurationMs > 0 ? defaultDurationMs : 1 );
        timestampsUs.push_back( frame.GetTimeInMicroSeconds() );
        ++decodedCount;
    }

    if ( source->HasFailed() )
    {
        outputImage.Clear();
        result.SetFailed( "decoding failed while reading ." + sourceType + " video" );
        return false;
    }
    if ( 0 == decodedCount )
    {
        result.SetFailed( "the ." + sourceType + " video contained no frames" );
        return false;
    }

    UInt64 totalDurationMs = 0;
    for ( size_t i=0; i<timestampsUs.size(); ++i )
    {
        UInt32 durationMs = defaultDurationMs > 0 ? defaultDurationMs : 1;
        if ( i + 1 < timestampsUs.size() && timestampsUs[ i + 1 ] > timestampsUs[ i ] )
        {
            durationMs = (UInt32) ( ( timestampsUs[ i + 1 ] - timestampsUs[ i ] + 500 ) / 1000 );
            if ( 0 == durationMs )
                durationMs = 1;
        }
        outputImage.SetFrameDurationInMs( (UInt32) i, durationMs );
        totalDurationMs += durationMs;
    }

    result.SetWidth( format.GetWidth() );
    result.SetHeight( format.GetHeight() );
    result.SetFramesWritten( decodedCount );
    result.SetFramesPerSecond( fps );
    result.SetAudioTracks( source->GetAudioTrackCount() );
    result.SetDurationInMs( totalDurationMs );
    result.SetSuccess();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VIDEO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
