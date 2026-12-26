/*
 *  gucefVIDEO_TestApp: GUCEF test application for the VIDEO module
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

#include <math.h>
#include <string.h>

#ifndef GUCEFVIDEO_H
#include "gucefVIDEO.h"
#define GUCEFVIDEO_H
#endif /* GUCEFVIDEO_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestVideoConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const ConverterTestPluginGroup = "videocodecpluginwebm_converter";

static bool
EnsureWebmLoadedForConverterTests( void )
{GUCEF_TRACE;

    VIDEO::TVideoCodecPtr codec;
    if ( VIDEO::CVideoGlobal::Instance()->GetVideoCodecRegistry().TryFindCodec( "webm", codec ) )
        return true;

    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString first = "$MODULEDIR$/videocodecpluginWEBM_d";
    const CORE::CString second = "$MODULEDIR$/videocodecpluginWEBM";
    #else
    const CORE::CString first = "$MODULEDIR$/videocodecpluginWEBM";
    const CORE::CString second = "$MODULEDIR$/videocodecpluginWEBM_d";
    #endif

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( first, ConverterTestPluginGroup, true ) ||
           pluginControl.AddPluginFromDir( second, ConverterTestPluginGroup, true );
}

/*-------------------------------------------------------------------------*/

static IMAGE::TPixelMapPtr
MakeTestRgbaFrame( UInt32 width, UInt32 height, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr pixels( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) ); // GUCEF_ALLOC_JUSTIFIED: owned by TPixelMapPtr
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    const UInt32 count = width * height;
    for ( UInt32 i=0; i<count; ++i )
    {
        data[ (size_t) i * 4 + 0 ] = (UInt8) ( ( r + ( i % width ) ) & 255 );
        data[ (size_t) i * 4 + 1 ] = (UInt8) ( ( g + ( i / width ) ) & 255 );
        data[ (size_t) i * 4 + 2 ] = b;
        data[ (size_t) i * 4 + 3 ] = a;
    }
    return pixels;
}

/*-------------------------------------------------------------------------*/

static bool
NotesContainText( const CORE::CString::StringVector& notes, const char* text )
{GUCEF_TRACE;

    for ( size_t i=0; i<notes.size(); ++i )
    {
        if ( notes[ i ].HasSubstr( text, false ) >= 0 )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestFormatParsingAndFitSize( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "video converter: ParseFormat splits container and encoding cleanly" )
        try
        {
            CORE::CString container;
            CORE::CString encoding;

            VIDEO::CVideoCodecCapabilities::ParseFormat( "webm:vp9", container, encoding );
            ASSERT_TRUE( "webm" == container && "vp9" == encoding );

            VIDEO::CVideoCodecCapabilities::ParseFormat( ".MKV:VP9", container, encoding );
            ASSERT_TRUE( "mkv" == container && "vp9" == encoding );

            VIDEO::CVideoCodecCapabilities::ParseFormat( ".WEBM", container, encoding );
            ASSERT_TRUE( "webm" == container && encoding.IsNULLOrEmpty() );

            VIDEO::CVideoCodecCapabilities::ParseFormat( "", container, encoding );
            ASSERT_TRUE( container.IsNULLOrEmpty() && encoding.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "video converter: FitSize enforces even dimensions and aspect ratio limits" )
        try
        {
            UInt32 w = 256, h = 128;
            VIDEO::CFittedVideoSource::FitSize( w, h, 128, 128 );
            ASSERT_TRUE( 128 == w && 64 == h );

            w = 7; h = 5;
            VIDEO::CFittedVideoSource::FitSize( w, h, 0, 0 );
            ASSERT_TRUE( 8 == w && 6 == h );

            w = 1; h = 1;
            VIDEO::CFittedVideoSource::FitSize( w, h, 0, 0 );
            ASSERT_TRUE( 2 == w && 2 == h );

            w = 5; h = 5;
            VIDEO::CFittedVideoSource::FitSize( w, h, 5, 5 );
            ASSERT_TRUE( 4 == w && 4 == h );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestImageVideoSourceAndSettings( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "video converter: CImageVideoSource handles empty, uniform, variable, alpha and seeking" )
        try
        {
            // empty image
            IMAGE::CImage empty;
            VIDEO::CImageVideoSource emptySource( empty );
            ASSERT_TRUE( emptySource.HasFailed() && emptySource.IsEndOfStream() && !emptySource.GetFormat().IsValid() );

            // uniform 4 frames x 50 ms = 20 fps
            IMAGE::CImage uniform( MakeTestRgbaFrame( 16, 12, 10, 20, 30, 255 ) );
            for ( UInt32 i=1; i<4; ++i )
            {
                IMAGE::TPixelMapPtr frame = MakeTestRgbaFrame( 16, 12, (UInt8) ( 10 + i * 30 ), 20, 30, 255 );
                uniform.AddFrame( frame, 50 );
            }
            uniform.SetFrameDurationInMs( 0, 50 );

            VIDEO::CImageVideoSource uniformSource( uniform );
            ASSERT_TRUE( uniformSource.GetFormat().IsValid() && !uniformSource.HasNonOpaqueAlpha() );
            ASSERT_TRUE( 4 == uniformSource.GetFormat().GetFrameCount() );
            ASSERT_TRUE( fabs( uniformSource.GetFormat().GetFrameRate() - 20.0 ) < 0.001 );
            ASSERT_TRUE( 0 == uniformSource.GetAudioTrackCount() && uniformSource.IsSeekable() );

            VIDEO::CVideoFrame decoded;
            UInt32 count = 0;
            while ( uniformSource.DecodeNextFrame( decoded, GUCEF_NULL ) )
                ++count;
            ASSERT_TRUE( 4 == count && uniformSource.IsEndOfStream() && !uniformSource.HasFailed() );

            ASSERT_TRUE( uniformSource.SeekToFrame( 2 ) && !uniformSource.IsEndOfStream() );
            ASSERT_TRUE( uniformSource.DecodeNextFrame( decoded, GUCEF_NULL ) && 2 == decoded.GetFrameIndex() );

            // variable durations: [50, 100, 50] -> GCD 50ms -> 20fps, 4 frames
            IMAGE::CImage variable( MakeTestRgbaFrame( 16, 12, 10, 20, 30, 255 ) );
            IMAGE::TPixelMapPtr f1 = MakeTestRgbaFrame( 16, 12, 80, 20, 30, 128 );
            IMAGE::TPixelMapPtr f2 = MakeTestRgbaFrame( 16, 12, 150, 20, 30, 255 );
            variable.AddFrame( f1, 100 );
            variable.AddFrame( f2, 50 );
            variable.SetFrameDurationInMs( 0, 50 );

            VIDEO::CImageVideoSource variableSource( variable );
            ASSERT_TRUE( variableSource.GetFormat().IsValid() && variableSource.HasNonOpaqueAlpha() );
            ASSERT_TRUE( 4 == variableSource.GetFormat().GetFrameCount() );
            ASSERT_TRUE( fabs( variableSource.GetFormat().GetFrameRate() - 20.0 ) < 0.001 );

            // high-rate variable durations exceeding 60fps cap: [10, 15] -> capped at 60fps
            IMAGE::CImage fast( MakeTestRgbaFrame( 8, 8, 10, 20, 30, 255 ) );
            IMAGE::TPixelMapPtr fast2 = MakeTestRgbaFrame( 8, 8, 50, 20, 30, 255 );
            fast.AddFrame( fast2, 15 );
            fast.SetFrameDurationInMs( 0, 10 );
            VIDEO::CImageVideoSource fastSource( fast, 24, 60.0 );
            ASSERT_TRUE( fastSource.GetFormat().IsValid() && fastSource.GetFormat().GetFrameRate() <= 60.001 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "video converter: CVideoConversionSettings BuildCodecOptions maps and overrides fields" )
        try
        {
            VIDEO::CVideoConversionSettings settings;
            settings.GetEncoderParams().Set( "custom", CORE::CString( "yes" ) );
            settings.GetEncoderParams().Set( "threads", CORE::CString( "9" ) );
            settings.SetThreads( 4 );
            settings.SetCodec( "vp9" );
            settings.SetQuality( 0.75 );
            settings.SetVideoBitrate( 300000 );
            settings.SetAudioBitrate( 64000 );
            settings.SetSpeed( 6 );
            settings.SetKeyFrameInterval( 30 );

            CORE::CValueList options;
            settings.BuildCodecOptions( options );
            ASSERT_TRUE( "yes" == options.GetValueAlways( "custom" ).AsString() );
            ASSERT_TRUE( "4" == options.GetValueAlways( "threads" ).AsString() );
            ASSERT_TRUE( "vp9" == options.GetValueAlways( "codec" ).AsString() );
            ASSERT_TRUE( "75" == options.GetValueAlways( "quality" ).AsString() );
            ASSERT_TRUE( "300000" == options.GetValueAlways( "videoBitrate" ).AsString() );
            ASSERT_TRUE( "64000" == options.GetValueAlways( "audioBitrate" ).AsString() );
            ASSERT_TRUE( "6" == options.GetValueAlways( "speed" ).AsString() );
            ASSERT_TRUE( "30" == options.GetValueAlways( "keyFrameInterval" ).AsString() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestWebmImageRoundTrip( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "video converter: flipbook encodes to webm:vp9 and decodes back to image, with alpha policy" )
        try
        {
            if ( !EnsureWebmLoadedForConverterTests() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "TestVideoConverter: videocodecpluginWEBM not available, skipping WebM round-trip test" );
                return;
            }

            VIDEO::CVideoCodecCapabilities::CVideoCodecInfo info;
            ASSERT_TRUE( VIDEO::CVideoCodecCapabilities::TryGetCodec( "webm", info ) );
            ASSERT_TRUE( info.m_canDecode && info.m_canEncode );
            ASSERT_TRUE( VIDEO::CVideoCodecCapabilities::CanEncodeFormat( "webm", "vp9" ) );
            ASSERT_FALSE( VIDEO::CVideoCodecCapabilities::CanEncodeFormat( "webm", "vp8" ) );

            // opaque 64x48 6-frame flipbook -> webm:vp9 -> CImage
            IMAGE::CImage flipbook( MakeTestRgbaFrame( 64, 48, 20, 40, 120, 255 ) );
            for ( UInt32 i=1; i<6; ++i )
            {
                IMAGE::TPixelMapPtr frame = MakeTestRgbaFrame( 64, 48, (UInt8) ( 20 + i * 35 ), 40, 120, 255 );
                flipbook.AddFrame( frame, 50 );
            }
            flipbook.SetFrameDurationInMs( 0, 50 );

            VIDEO::CVideoConversionSettings settings;
            settings.SetThreads( 4 );
            settings.SetSpeed( 8 );
            settings.SetQuality( 0.8 );

            CORE::CDynamicBuffer webmBytes;
            CORE::CDynamicBufferAccess webmOut( &webmBytes, false );
            VIDEO::CVideoConversionResult encodeResult;
            VIDEO::CVideoConverter converter;
            ASSERT_TRUE( converter.ConvertFromImage( flipbook, webmOut, "webm:vp9", settings, encodeResult ) );
            ASSERT_TRUE( encodeResult.IsSuccess() && 64 == encodeResult.GetWidth() && 48 == encodeResult.GetHeight() );
            ASSERT_TRUE( 6 == encodeResult.GetFramesWritten() && webmBytes.GetDataSize() > 0 );

            IMAGE::CImage decoded;
            VIDEO::CVideoConversionResult decodeResult;
            CORE::CDynamicBufferAccess webmIn( &webmBytes, false );
            webmIn.Setpos( 0 );
            ASSERT_TRUE( converter.DecodeToImage( webmIn, "webm", decoded, decodeResult ) );
            ASSERT_TRUE( decodeResult.IsSuccess() && 6 == decoded.GetFrameCount() );
            ASSERT_TRUE( 64 == decoded.GetPixelMap( 0, 0 )->GetWidthInPixels() && 48 == decoded.GetPixelMap( 0, 0 )->GetHeightInPixels() );

            // translucent flipbook: refused when allowLossyConversion is false, noted when true
            IMAGE::CImage alphaFlip( MakeTestRgbaFrame( 32, 32, 100, 150, 200, 128 ) );
            IMAGE::TPixelMapPtr alpha2 = MakeTestRgbaFrame( 32, 32, 140, 150, 200, 128 );
            alphaFlip.AddFrame( alpha2, 50 );
            alphaFlip.SetFrameDurationInMs( 0, 50 );

            CORE::CDynamicBuffer refused;
            CORE::CDynamicBufferAccess refusedOut( &refused, false );
            settings.SetAllowLossyConversion( false );
            ASSERT_FALSE( converter.ConvertFromImage( alphaFlip, refusedOut, "webm:vp9", settings, encodeResult ) );
            ASSERT_TRUE( !encodeResult.IsSuccess() && encodeResult.GetProblem().HasSubstr( "alpha", false ) >= 0 );

            CORE::CDynamicBuffer lossyOutBytes;
            CORE::CDynamicBufferAccess lossyOut( &lossyOutBytes, false );
            settings.SetAllowLossyConversion( true );
            ASSERT_TRUE( converter.ConvertFromImage( alphaFlip, lossyOut, "webm:vp9", settings, encodeResult ) );
            ASSERT_TRUE( encodeResult.IsSuccess() && encodeResult.HasLoss() && NotesContainText( encodeResult.GetNotes(), "alpha" ) );

            // stream round-trip: gupimg -> webm:vp9 -> gupimg
            CORE::CDynamicBuffer gupInBytes;
            CORE::CDynamicBufferAccess gupInWrite( &gupInBytes, false );
            ASSERT_TRUE( flipbook.Save( gupInWrite, "gupimg" ) );

            CORE::CDynamicBuffer streamWebmBytes;
            CORE::CDynamicBufferAccess gupInRead( &gupInBytes, false );
            CORE::CDynamicBufferAccess streamWebmOut( &streamWebmBytes, false );
            gupInRead.Setpos( 0 );
            ASSERT_TRUE( converter.Convert( gupInRead, "gupimg", streamWebmOut, "webm:vp9", settings, encodeResult ) );
            ASSERT_TRUE( encodeResult.IsSuccess() && 6 == encodeResult.GetFramesWritten() );

            CORE::CDynamicBuffer gupOutBytes;
            CORE::CDynamicBufferAccess streamWebmIn( &streamWebmBytes, false );
            CORE::CDynamicBufferAccess gupOutWrite( &gupOutBytes, false );
            streamWebmIn.Setpos( 0 );
            ASSERT_TRUE( converter.Convert( streamWebmIn, "webm", gupOutWrite, "gupimg", settings, decodeResult ) );
            ASSERT_TRUE( decodeResult.IsSuccess() && 6 == decodeResult.GetFramesWritten() );

            IMAGE::CImage reloaded;
            CORE::CDynamicBufferAccess gupOutRead( &gupOutBytes, false );
            gupOutRead.Setpos( 0 );
            ASSERT_TRUE( reloaded.Load( gupOutRead, "gupimg", true, false ) && 6 == reloaded.GetFrameCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformVideoConverterTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVIDEO.VideoConverter" );

    TestFormatParsingAndFitSize();
    TestImageVideoSourceAndSettings();
    TestWebmImageRoundTrip();
}

/*-------------------------------------------------------------------------*/
