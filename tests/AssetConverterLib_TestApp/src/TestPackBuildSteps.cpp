/*
 *  AssetConverterLib_TestApp: Tests of the image, texture, audio, video and copy steps of a pack build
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

#include <exception>

#include <math.h>

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_AUDIO_CAUDIOBUFFER_H
#include "gucefAUDIO_CAudioBuffer.h"
#define GUCEF_AUDIO_CAUDIOBUFFER_H
#endif /* GUCEF_AUDIO_CAUDIOBUFFER_H ? */

#ifndef GUCEF_AUDIO_CAUDIOCODECREGISTRY_H
#include "gucefAUDIO_CAudioCodecRegistry.h"
#define GUCEF_AUDIO_CAUDIOCODECREGISTRY_H
#endif /* GUCEF_AUDIO_CAUDIOCODECREGISTRY_H ? */

#ifndef GUCEF_AUDIO_CAUDIOGLOBAL_H
#include "gucefAUDIO_CAudioGlobal.h"
#define GUCEF_AUDIO_CAUDIOGLOBAL_H
#endif /* GUCEF_AUDIO_CAUDIOGLOBAL_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VIDEO_CIVIDEOCODEC_H
#include "gucefVIDEO_CIVideoCodec.h"
#define GUCEF_VIDEO_CIVIDEOCODEC_H
#endif /* GUCEF_VIDEO_CIVIDEOCODEC_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCODECREGISTRY_H
#include "gucefVIDEO_CVideoCodecRegistry.h"
#define GUCEF_VIDEO_CVIDEOCODECREGISTRY_H
#endif /* GUCEF_VIDEO_CVIDEOCODECREGISTRY_H ? */

#ifndef GUCEF_VIDEO_CVIDEOFRAME_H
#include "gucefVIDEO_CVideoFrame.h"
#define GUCEF_VIDEO_CVIDEOFRAME_H
#endif /* GUCEF_VIDEO_CVIDEOFRAME_H ? */

#ifndef GUCEF_VIDEO_CVIDEOGLOBAL_H
#include "gucefVIDEO_CVideoGlobal.h"
#define GUCEF_VIDEO_CVIDEOGLOBAL_H
#endif /* GUCEF_VIDEO_CVIDEOGLOBAL_H ? */

#ifndef GUCEF_VIDEO_IVIDEOSINK_H
#include "gucefVIDEO_IVideoSink.h"
#define GUCEF_VIDEO_IVIDEOSINK_H
#endif /* GUCEF_VIDEO_IVIDEOSINK_H ? */

#ifndef GUCEF_VIDEO_IVIDEOSOURCE_H
#include "gucefVIDEO_IVideoSource.h"
#define GUCEF_VIDEO_IVIDEOSOURCE_H
#endif /* GUCEF_VIDEO_IVIDEOSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#include "AssetConverterLib_CIPackBuildStepExecutor.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#include "AssetConverterLib_CPackBuildStep.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#include "AssetConverterLib_CPackBuildStepContext.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H
#include "AssetConverterLib_CPackBuildStepRegistry.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#include "AssetConverterLib_CPackBuildStepResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#include "AssetConverterLib_CPlatformProfile.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#include "AssetConverterLib_CPlatformProfileRegistry.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#include "AssetConverterLib_CPlatformProfileResolver.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#include "TestAssetConverterSupport.h"
#define ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H
#endif /* ASSETCONVERTERLIB_TESTAPP_TESTSUPPORT_H ? */

#include "TestPackBuildSteps.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const CodecPluginGroup = "packbuildsteptests";
const Float64 Pi = 3.14159265358979;

/*-------------------------------------------------------------------------*/

bool
LoadStepPlugins( void )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const char* const plugins[] = { "imgcompresspluginSQUISH", "imgcompresspluginBC7ENC", "imgcompresspluginETCPAK", "imgcompresspluginASTCENC",
                                    "audiocodecpluginOGG", "audiocodecpluginFLAC", "audiocodecpluginMP3", "videocodecpluginWEBM" };
    bool isLoaded = true;
    for ( size_t i=0; i<sizeof( plugins ) / sizeof( plugins[ 0 ] ); ++i )
    {
        const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + plugins[ i ];
        if ( !pluginControl.AddPluginFromDir( path + "_d", CodecPluginGroup, true ) && !pluginControl.AddPluginFromDir( path, CodecPluginGroup, true ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "PackBuildStepTests: The plugin " << plugins[ i ] << " cannot be loaded" );
            isLoaded = false;
        }
    }
    return isLoaded;
}

/*-------------------------------------------------------------------------*/

/** Asks for a cancel after a number of questions */
class CCountingObserver : public CIPackBuildObserver
{
    public:

    explicit CCountingObserver( UInt32 allowed )
        : CIPackBuildObserver()
        , m_allowed( allowed )
    {GUCEF_TRACE;

    }

    virtual bool IsCancelRequested( void ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( 0 == m_allowed )
            return true;
        --m_allowed;
        return false;
    }

    virtual void OnStepStateChanged( const CORE::CString& stepId, EPackBuildStepState state, const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    virtual void OnProgress( UInt32 stepsDone, UInt32 stepsTotal, const CORE::CString& activity ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    private:

    UInt32 m_allowed;
};

/*-------------------------------------------------------------------------*/

/** Runs a step with the executor of the process. 'settings' is a JSON object */
bool
RunStep( const CORE::CString& operation, const CORE::CString& settings, const CORE::CString& input, const CORE::CString& outputFolder, CPackBuildStepResult& result, CIPackBuildObserver* observer = GUCEF_NULL )
{GUCEF_TRACE;

    TIPackBuildStepExecutorPtr executor = CAssetConverterGlobal::Instance()->GetPackBuildStepRegistry().Find( operation );
    CPackBuildStep step;
    step.SetOperation( operation );
    step.SetItemId( "article" );
    if ( executor.IsNULL() || !CCanonicalJson::Parse( settings, step.GetSettings() ) )
        return false;
    CPackBuildStepContext context;
    context.SetStep( &step );
    context.GetInputPaths().push_back( input );
    MakeWorkFolder( outputFolder );
    context.SetOutputVfsFolder( "work/" + outputFolder );
    context.SetObserver( observer );
    result = CPackBuildStepResult();
    const bool isDone = executor->Execute( context, result );
    for ( size_t i=0; i<result.GetProblems().size(); ++i )
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildStepTests: " << operation << " " << settings << ": " << result.GetProblems()[ i ].GetText() );
    return isDone && result.IsSuccess() && !result.GetMainFile().IsNULLOrEmpty() && 1 == result.GetFiles().size() && result.GetFiles()[ 0 ] == result.GetMainFile();
}

/*-------------------------------------------------------------------------*/

/** The reason a step is blocked, empty when it is not */
CORE::CString
GetBlockedReason( const CORE::CString& operation, const CORE::CString& settings, const CORE::CString& input )
{GUCEF_TRACE;

    CPackBuildStep step;
    CCanonicalJson::Parse( settings, step.GetSettings() );
    step.GetInputFiles().push_back( input );
    CPackBuildStepContext context;
    context.SetStep( &step );
    CORE::CString reason;
    TIPackBuildStepExecutorPtr executor = CAssetConverterGlobal::Instance()->GetPackBuildStepRegistry().Find( operation );
    if ( executor.IsNULL() )
        return "no executor";
    return executor->IsBlocked( context, reason ) ? reason : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
IsBlockedBy( const CORE::CString& operation, const CORE::CString& settings, const CORE::CString& input, const CORE::CString& plugin )
{GUCEF_TRACE;

    CPackBuildStepResult result;
    return GetBlockedReason( operation, settings, input ).HasSubstr( plugin, true ) >= 0 &&
           !RunStep( operation, settings, input, "steps-blocked", result ) && 1 == result.GetProblems().size() &&
           CPackProjectProblem::CodeCodecMissing == result.GetProblems()[ 0 ].GetCode() && result.GetProblems()[ 0 ].GetText().HasSubstr( plugin, true ) >= 0 &&
           "article" == result.GetProblems()[ 0 ].GetItemId();
}

/*-------------------------------------------------------------------------*/

/** The same step in two folders gives the same bytes. The path of the first result */
bool
RunTwice( const CORE::CString& operation, const CORE::CString& settings, const CORE::CString& input, CPackBuildStepResult& result, CORE::CString& path )
{GUCEF_TRACE;

    CPackBuildStepResult again;
    if ( !RunStep( operation, settings, input, "steps-first", result ) || !RunStep( operation, settings, input, "steps-second", again ) )
        return false;
    path = "work/steps-first/" + result.GetMainFile();
    const CORE::CString first = CContentHash::HashFile( path );
    return 64 == first.Length() && first == CContentHash::HashFile( "work/steps-second/" + again.GetMainFile() );
}

/*-------------------------------------------------------------------------*/

UInt32
GetDetail( const CPackBuildStepResult& result, const CORE::CString& name )
{GUCEF_TRACE;

    return result.GetDetails().GetAttributeValueOrChildValueByName( name ).AsUInt32( 0xFFFFFFFF );
}

/*-------------------------------------------------------------------------*/

bool
IsNearRatio( Float64 value, Float64 wanted, Float64 tolerance )
{GUCEF_TRACE;

    return value > wanted * ( 1.0 - tolerance ) && value < wanted * ( 1.0 + tolerance );
}

/*-------------------------------------------------------------------------*/

IMAGE::TPixelMapPtr
MakeGradient( UInt32 width, UInt32 height, bool isOpaque )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, width, height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
    UInt8* texel = static_cast< UInt8* >( picture->GetDataPtr() );
    for ( UInt32 y=0; y<height; ++y )
    {
        for ( UInt32 x=0; x<width; ++x, texel += 4 )
        {
            texel[ 0 ] = (UInt8) ( ( x * 255 ) / width );
            texel[ 1 ] = (UInt8) ( ( y * 255 ) / height );
            texel[ 2 ] = 128;
            texel[ 3 ] = isOpaque ? 255 : (UInt8) ( 255 - ( x * 200 ) / width );
        }
    }
    return picture;
}

/*-------------------------------------------------------------------------*/

/** The mean difference of the colours of two pictures, 255 when they do not have the same size */
Float64
GetMeanDifference( const IMAGE::CPixelMap& a, const IMAGE::CPixelMap& b, UInt32 channels )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr first( GUCEF_NEW IMAGE::CPixelMap( a ) );
    IMAGE::TPixelMapPtr second( GUCEF_NEW IMAGE::CPixelMap( b ) );
    if ( a.GetWidthInPixels() != b.GetWidthInPixels() || a.GetHeightInPixels() != b.GetHeightInPixels() ||
         !first->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) || !second->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) )
        return 255.0;
    const UInt8* p = static_cast< const UInt8* >( first->GetDataPtr() );
    const UInt8* q = static_cast< const UInt8* >( second->GetDataPtr() );
    const UInt32 count = first->GetPixelCount();
    Float64 sum = 0.0;
    for ( UInt32 i=0; i<count; ++i )
        for ( UInt32 c=0; c<channels; ++c )
            sum += fabs( (Float64) p[ i * 4 + c ] - (Float64) q[ i * 4 + c ] );
    return sum / ( (Float64) count * channels );
}

/*-------------------------------------------------------------------------*/

/** The first picture of a file by the real codec */
bool
LoadImageFile( const CORE::CString& path, const CORE::CString& type, IMAGE::CImage& image, IMAGE::TPixelMapPtr& picture )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, path, "rb" ) )
        return false;
    CORE::CDynamicBufferAccess access( &bytes, false );
    return image.Load( access, type, true, false ) && image.HasFrames() && image.TryGetPixelMap( 0, 0, picture ) && !picture.IsNULL();
}

/*-------------------------------------------------------------------------*/

/** A tone with a second, quieter one, as a file of the type */
bool
WriteTone( const CORE::CString& name, const CORE::CString& type, UInt32 sampleRate, UInt32 channels, UInt32 milliseconds )
{GUCEF_TRACE;

    AUDIO::CAudioBuffer sound( AUDIO::CAudioFormat( sampleRate, channels, AUDIO::SAMPLETYPE_INT16 ), (UInt32) ( (UInt64) sampleRate * milliseconds / 1000 ) );
    for ( UInt32 i=0; i<sound.GetFrameCount(); ++i )
        for ( UInt32 c=0; c<channels; ++c )
            sound.SetSampleFromFloat( i, c, (Float32) ( 0.4 * sin( 2.0 * Pi * ( 440.0 + 110.0 * c ) * i / sampleRate ) + 0.1 * sin( 2.0 * Pi * 1970.0 * i / sampleRate ) ) );
    AUDIO::CAudioCodecRegistry::TAudioCodecPtr codec;
    CORE::CDynamicBuffer file;
    CORE::CDynamicBufferAccess access( &file, false );
    return AUDIO::CAudioGlobal::Instance()->GetAudioCodecRegistry().TryFindCodec( type, codec ) && codec->Encode( sound, access ) &&
           VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( "work/" + name, file, 0, true );
}

/*-------------------------------------------------------------------------*/

bool
DecodeSound( const CORE::CString& path, const CORE::CString& type, AUDIO::CAudioBuffer& sound )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    AUDIO::CAudioCodecRegistry::TAudioCodecPtr codec;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, path, "rb" ) || !AUDIO::CAudioGlobal::Instance()->GetAudioCodecRegistry().TryFindCodec( type, codec ) )
        return false;
    CORE::CDynamicBufferAccess access( &bytes, false );
    return codec->DecodeAll( access, sound ) && !sound.IsEmpty();
}

/*-------------------------------------------------------------------------*/

/** The loudest sample, as a sign that there is a sound */
Float32
GetPeak( const AUDIO::CAudioBuffer& sound )
{GUCEF_TRACE;

    Float32 peak = 0.0f;
    for ( UInt32 i=0; i<sound.GetFrameCount(); ++i )
    {
        const Float32 value = sound.GetSampleAsFloat( i, 0 );
        peak = value > peak ? value : peak;
    }
    return peak;
}

/*-------------------------------------------------------------------------*/

/** A video of a moving pattern with a tone */
bool
WriteTestVideo( const CORE::CString& name, UInt32 width, UInt32 height, UInt32 framesPerSecond, UInt32 frameCount )
{GUCEF_TRACE;

    VIDEO::CVideoCodecRegistry::TVideoCodecPtr codec;
    if ( !VIDEO::CVideoGlobal::Instance()->GetVideoCodecRegistry().TryFindCodec( "webm", codec ) )
        return false;
    CORE::CDynamicBuffer file;
    {
        CORE::CDynamicBufferAccess access( &file, false );
        CORE::CValueList options;
        options.Set( "quality", CORE::CString( "90" ) );
        options.Set( "speed", CORE::CString( "8" ) );
        VIDEO::CIVideoCodec::TAudioFormatVector tracks;
        tracks.push_back( AUDIO::CAudioFormat( 48000, 1, AUDIO::SAMPLETYPE_FLOAT32 ) );
        const VIDEO::CVideoFormat format( width, height, IMAGE::PSF_RGBA, framesPerSecond, 1, frameCount );
        VIDEO::TVideoSinkPtr sink;
        if ( !codec->OpenSink( access, format, tracks, sink, options ) || sink.IsNULL() )
            return false;
        VIDEO::CVideoFrame frame;
        if ( !frame.Prepare( format ) )
            return false;
        GUCEF::vector< Float32 > tone( 48000 / framesPerSecond );
        for ( UInt32 n=0; n<frameCount; ++n )
        {
            UInt8* pixels = static_cast< UInt8* >( frame.GetPicture().GetDataPtr() );
            for ( UInt32 y=0; y<height; ++y )
            {
                for ( UInt32 x=0; x<width; ++x )
                {
                    UInt8* pixel = pixels + (size_t) y * frame.GetPitch() + (size_t) x * 4;
                    const UInt32 noise = ( ( x * 7919 + y * 104729 + n * 1299709 ) >> 3 ) & 63;
                    pixel[ 0 ] = (UInt8) ( ( ( x + n * 3 ) * 180 ) / width % 180 + noise );
                    pixel[ 1 ] = (UInt8) ( ( y * 180 ) / height + noise );
                    pixel[ 2 ] = 90;
                    pixel[ 3 ] = 255;
                }
            }
            frame.SetFrameIndex( n );
            for ( size_t i=0; i<tone.size(); ++i )
                tone[ i ] = (Float32) ( 0.4 * sin( 2.0 * Pi * 440.0 * ( n * tone.size() + i ) / 48000.0 ) );
            if ( !sink->WriteFrame( frame ) || !sink->WriteAudio( 0, &tone[ 0 ], (UInt32) tone.size() ) )
                return false;
        }
        if ( !sink->Finish() )
            return false;
    }
    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( "work/" + name, file, 0, true );
}

/*-------------------------------------------------------------------------*/

/** Counts the sound of a video */
class CSoundCounter : public VIDEO::IVideoAudioSink
{
    public:

    CSoundCounter( void )
        : VIDEO::IVideoAudioSink()
        , frames( 0 )
    {GUCEF_TRACE;

    }

    virtual void OnVideoAudio( UInt32 track, const void* data, UInt32 frameCount ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( 0 == track )
            frames += frameCount;
    }

    UInt64 frames;
};

/*-------------------------------------------------------------------------*/

/** Decodes a video to its end */
bool
DecodeVideo( const CORE::CString& path, VIDEO::CVideoFormat& format, UInt32& pictures, Float64& soundSeconds )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    VIDEO::CVideoCodecRegistry::TVideoCodecPtr codec;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, path, "rb" ) || !VIDEO::CVideoGlobal::Instance()->GetVideoCodecRegistry().TryFindCodec( "webm", codec ) )
        return false;
    CORE::CDynamicBufferAccess access( &bytes, false );
    VIDEO::TVideoSourcePtr source;
    if ( !codec->OpenSource( access, source ) || source.IsNULL() )
        return false;
    format = source->GetFormat();
    CSoundCounter sound;
    VIDEO::CVideoFrame frame;
    pictures = 0;
    while ( source->DecodeNextFrame( frame, &sound ) )
        ++pictures;
    AUDIO::CAudioFormat track;
    soundSeconds = source->GetAudioTrackFormat( 0, track ) ? (Float64) sound.frames / track.GetSampleRate() : 0.0;
    return !source->HasFailed();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
TestBlocked( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "a codec that is not loaded blocks the step with the name of its plugin" )
        try
        {
            MakeWorkFolder( "steps" );
            ASSERT_TRUE( WriteTestPng( "work/steps/small.png", 8, 8, 10, 20, 30, 255 ) );
            ASSERT_TRUE( WriteTone( "steps/short.wav", "wav", 48000, 1, 100 ) );
            ASSERT_TRUE( IsBlockedBy( CPackBuildStep::OperationTexture, "{\"format\":\"ktx:astc_6x6\"}", "work/steps/small.png", "imgcompresspluginASTCENC" ) );
            ASSERT_TRUE( IsBlockedBy( CPackBuildStep::OperationTexture, "{\"format\":\"dds:bc7\"}", "work/steps/small.png", "imgcompresspluginBC7ENC" ) );
            ASSERT_TRUE( IsBlockedBy( CPackBuildStep::OperationTexture, "{\"format\":\"auto\",\"bitsPerPixel\":4,\"textureFamilies\":[\"etc2\"]}", "work/steps/small.png", "imgcompresspluginETCPAK" ) );
            ASSERT_TRUE( IsBlockedBy( CPackBuildStep::OperationAudio, "{\"format\":\"opus\"}", "work/steps/short.wav", "audiocodecpluginOGG" ) );
            ASSERT_TRUE( IsBlockedBy( CPackBuildStep::OperationAudio, "{\"format\":\"flac\"}", "work/steps/short.wav", "audiocodecpluginFLAC" ) );
            ASSERT_TRUE( IsBlockedBy( CPackBuildStep::OperationVideo, "{\"format\":\"webm:vp9\"}", "work/steps/a.webm", "videocodecpluginWEBM" ) );
            ASSERT_TRUE( IsBlockedBy( CPackBuildStep::OperationImage, "{\"format\":\"unknownpicture\"}", "work/steps/small.png", "imgpluginFreeImage" ) );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestCopyStep( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "a copy has the bytes of the input and the result reads back" )
        try
        {
            MakeWorkFolder( "steps" );
            ASSERT_TRUE( WriteWorkFile( "steps/readme.txt", "a text" ) );
            CPackBuildStepResult result;
            CORE::CString path;
            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationCopy, "{}", "work/steps/readme.txt", result, path ) );
            ASSERT_TRUE( "readme.txt" == result.GetMainFile() && "data" == result.GetContentClass() && "a text" == ReadVfsText( path ) );
            ASSERT_FALSE( RunStep( CPackBuildStep::OperationCopy, "{}", "work/steps/absent.txt", "steps-first", result ) );
            ASSERT_TRUE( 1 == result.GetProblems().size() && CPackProjectProblem::CodeUnreadable == result.GetProblems()[ 0 ].GetCode() );

            result.SetReachedRate( 3.5 );
            result.GetDetails().SetAttribute( "width", (UInt32) 7 );
            CORE::CDataNode node;
            CORE::CDataNode again;
            CPackBuildStepResult read;
            ASSERT_TRUE( result.Serialize( node ) && read.Deserialize( node ) && read.Serialize( again ) );
            ASSERT_TRUE( CCanonicalJson::ToJson( node ) == CCanonicalJson::ToJson( again ) );
            ASSERT_TRUE( 7 == GetDetail( read, "width" ) && Near( (Float32) read.GetReachedRate(), 3.5f ) && 1 == read.GetProblems().size() );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestImageStep( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "a picture gets the format and the largest size, and stays the picture" )
        try
        {
            MakeWorkFolder( "steps" );
            IMAGE::TPixelMapPtr original = MakeGradient( 200, 100, true );
            ASSERT_TRUE( CTextureBaker::SavePng( "work/steps/picture.png", *original ) );
            CPackBuildStepResult result;
            CORE::CString path;
            IMAGE::CImage image;
            IMAGE::TPixelMapPtr picture;
            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationImage, "{\"format\":\"png\",\"maxSize\":50}", "work/steps/picture.png", result, path ) );
            ASSERT_TRUE( "picture.png" == result.GetMainFile() && "colour" == result.GetContentClass() && 50 == GetDetail( result, "width" ) && 25 == GetDetail( result, "height" ) );
            ASSERT_TRUE( LoadImageFile( path, "png", image, picture ) && 50 == picture->GetWidthInPixels() && 25 == picture->GetHeightInPixels() );

            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationImage, "{\"format\":\"jpg\"}", "work/steps/picture.png", result, path ) );
            ASSERT_TRUE( "picture.jpg" == result.GetMainFile() && LoadImageFile( path, "jpg", image, picture ) );
            ASSERT_TRUE( GetMeanDifference( *original, *picture, 3 ) < 4.0 );
            ASSERT_TRUE( IsNearRatio( result.GetReachedRate(), VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( path ) * 8.0 / 20000.0, 0.001 ) );

            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationImage, "{\"format\":\"png\",\"maxSize\":200}", "work/steps/picture.png", result, path ) );
            ASSERT_TRUE( CContentHash::HashFile( path ) == CContentHash::HashFile( "work/steps/picture.png" ) );

            // optional optimization settings bypass fast-copy and reach encoders
            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationImage, "{\"format\":\"gupimg\",\"stripOpaqueAlpha\":true,\"compression\":\"none\"}", "work/steps/picture.png", result, path ) );
            ASSERT_TRUE( "picture.gupimg" == result.GetMainFile() && LoadImageFile( path, "gupimg", image, picture ) );
            ASSERT_TRUE( !picture->GetHasAlpha() && ( IMAGE::PSF_RGB == picture->GetPixelStorageFormat() || IMAGE::PSF_BGR == picture->GetPixelStorageFormat() ) );

            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationImage, "{\"format\":\"png\",\"pngFilter\":\"adaptive\"}", "work/steps/picture.png", result, path ) );
            ASSERT_TRUE( "picture.png" == result.GetMainFile() && LoadImageFile( path, "png", image, picture ) );
            ASSERT_TRUE( 200 == picture->GetWidthInPixels() && 100 == picture->GetHeightInPixels() );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a damaged picture is an error of the item" )
        try
        {
            MakeWorkFolder( "steps" );
            ASSERT_TRUE( WriteWorkFile( "steps/damaged.png", "no picture" ) );
            CPackBuildStepResult result;
            ASSERT_FALSE( RunStep( CPackBuildStep::OperationImage, "{\"format\":\"jpg\"}", "work/steps/damaged.png", "steps-first", result ) );
            ASSERT_TRUE( 1 == result.GetProblems().size() && PACKPROBLEMSEVERITY_ERROR == result.GetProblems()[ 0 ].GetSeverity() && "article" == result.GetProblems()[ 0 ].GetItemId() && "work/steps/damaged.png" == result.GetProblems()[ 0 ].GetPath() );
            ASSERT_FALSE( RunStep( CPackBuildStep::OperationTexture, "{\"format\":\"dds:bc7\"}", "work/steps/damaged.png", "steps-first", result ) );
            ASSERT_FALSE( result.GetProblems().empty() );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestTextureStep( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "a texture has the block format nearest to the rate and decodes to the picture" )
        try
        {
            MakeWorkFolder( "steps" );
            IMAGE::TPixelMapPtr opaque = MakeGradient( 256, 256, true );
            IMAGE::TPixelMapPtr clear = MakeGradient( 256, 256, false );
            ASSERT_TRUE( CTextureBaker::SavePng( "work/steps/opaque.png", *opaque ) );
            ASSERT_TRUE( CTextureBaker::SavePng( "work/steps/clear.png", *clear ) );

            /** A struct as the rows of a constant table that the compiler initialises as an aggregate */
            struct STextureCase { const char* settings; bool isOpaque; const char* format; const char* type; Float64 rate; UInt32 channels; };
            const STextureCase cases[] =
            {
                { "{\"format\":\"auto\",\"bitsPerPixel\":3.56,\"textureFamilies\":[\"astc\",\"etc2\"]}", false, "ktx:astc_6x6", "ktx", 3.56, 4 } ,
                { "{\"format\":\"auto\",\"bitsPerPixel\":5.12,\"textureFamilies\":[\"astc\",\"etc2\"]}", true, "ktx:astc_5x5", "ktx", 5.12, 3 } ,
                { "{\"format\":\"auto\",\"bitsPerPixel\":4,\"textureFamilies\":[\"etc2\"]}", true, "ktx:etc2_rgb", "ktx", 4.0, 3 } ,
                { "{\"format\":\"auto\",\"bitsPerPixel\":4,\"textureFamilies\":[\"etc2\"]}", false, "ktx:etc2_rgba", "ktx", 8.0, 4 } ,
                { "{\"format\":\"ktx:etc2\"}", false, "ktx:etc2_rgba", "ktx", 8.0, 4 } ,
                { "{\"format\":\"dds:bc7\",\"quality\":0.2}", false, "dds:bc7", "dds", 8.0, 4 } ,
                { "{\"format\":\"dds\",\"bitsPerPixel\":4,\"textureFamilies\":[\"astc\",\"s3tc\"]}", true, "dds:bc1", "dds", 4.0, 3 }
            };
            for ( size_t i=0; i<sizeof( cases ) / sizeof( cases[ 0 ] ); ++i )
            {
                CPackBuildStepResult result;
                CORE::CString path;
                ASSERT_TRUE( RunTwice( CPackBuildStep::OperationTexture, cases[ i ].settings, cases[ i ].isOpaque ? "work/steps/opaque.png" : "work/steps/clear.png", result, path ) );
                ASSERT_TRUE( result.GetDetails().GetAttributeValueOrChildValueByName( "format" ).AsString() == cases[ i ].format );
                ASSERT_TRUE( IsNearRatio( result.GetReachedRate(), cases[ i ].rate, 0.05 ) );
                IMAGE::CImage image;
                IMAGE::TPixelMapPtr picture;
                ASSERT_TRUE( LoadImageFile( path, cases[ i ].type, image, picture ) );
                ASSERT_TRUE( 9 == image.GetMipmapLevels( 0 ) );
                ASSERT_TRUE( GetMeanDifference( cases[ i ].isOpaque ? *opaque : *clear, *picture, cases[ i ].channels ) < 4.0 );
            }
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a texture is scaled to its largest size, and blocks that fit are taken over" )
        try
        {
            MakeWorkFolder( "steps" );
            ASSERT_TRUE( CTextureBaker::SavePng( "work/steps/wide.png", *MakeGradient( 150, 50, true ) ) );
            CPackBuildStepResult result;
            CORE::CString path;
            IMAGE::CImage image;
            IMAGE::TPixelMapPtr picture;
            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationTexture, "{\"format\":\"dds:bc7\",\"maxSize\":100,\"mipmaps\":false,\"quality\":0.2}", "work/steps/wide.png", result, path ) );
            ASSERT_TRUE( LoadImageFile( path, "dds", image, picture ) && 100 == picture->GetWidthInPixels() && 36 == picture->GetHeightInPixels() );
            ASSERT_TRUE( 1 == image.GetMipmapLevels( 0 ) && 100 == GetDetail( result, "width" ) && 36 == GetDetail( result, "height" ) );

            VFS::CVfsGlobal::Instance()->GetVfs().CopyFileContent( path, "work/steps/blocks.dds", true );
            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationTexture, "{\"format\":\"dds:bc7\",\"mipmaps\":false}", "work/steps/blocks.dds", result, path ) );
            ASSERT_TRUE( result.GetDetails().GetAttributeValueOrChildValueByName( "copied" ).AsBool( false ) );
            IMAGE::TPixelMapPtr again;
            ASSERT_TRUE( LoadImageFile( path, "dds", image, again ) && GetMeanDifference( *picture, *again, 4 ) < 0.001 );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "normals get a format with two precise channels and settings without a format are refused" )
        try
        {
            CPackBuildStepResult result;
            CORE::CString path;
            ASSERT_TRUE( WriteTestPng( "work/steps/normals.png", 64, 64, 128, 128, 255, 255 ) );
            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationTexture, "{\"usage\":\"normalmap\",\"bitsPerPixel\":8,\"textureFamilies\":[\"bptc\",\"s3tc\"]}", "work/steps/normals.png", result, path ) );
            ASSERT_TRUE( "normal" == result.GetContentClass() && "dds:bc5" == result.GetDetails().GetAttributeValueOrChildValueByName( "format" ).AsString() );
            ASSERT_FALSE( RunStep( CPackBuildStep::OperationTexture, "{\"format\":\"auto\"}", "work/steps/normals.png", "steps-first", result ) );
            ASSERT_FALSE( RunStep( CPackBuildStep::OperationTexture, "{\"format\":\"ktx:bc7\"}", "work/steps/normals.png", "steps-first", result ) );
            ASSERT_FALSE( RunStep( CPackBuildStep::OperationTexture, "{\"format\":\"dds:none\"}", "work/steps/normals.png", "steps-first", result ) );
            ASSERT_TRUE( 1 == result.GetProblems().size() && CPackProjectProblem::CodeStepFailed == result.GetProblems()[ 0 ].GetCode() );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestAudioStep( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "a sound gets the format, the sample rate, the channels and the bit rate" )
        try
        {
            MakeWorkFolder( "steps" );
            ASSERT_TRUE( WriteTone( "steps/tone.wav", "wav", 48000, 2, 4000 ) );

            /** A struct as the rows of a constant table that the compiler initialises as an aggregate */
            struct SAudioCase { const char* settings; const char* type; UInt32 sampleRate; UInt32 channels; const char* contentClass; Float64 rate; };
            const SAudioCase cases[] =
            {
                { "{\"format\":\"opus\",\"usage\":\"music\",\"sampleRate\":48000,\"kilobitsPerSecond\":96}", "opus", 48000, 2, "music", 96.0 } ,
                { "{\"format\":\"opus\",\"usage\":\"speech\",\"sampleRate\":24000,\"channels\":1,\"kilobitsPerSecond\":32}", "opus", 48000, 1, "speech", 32.0 } ,
                { "{\"format\":\"ogg\",\"usage\":\"effect\",\"sampleRate\":44100,\"quality\":0.5}", "ogg", 44100, 2, "effect", 0.0 } ,
                { "{\"format\":\"ogg\",\"sampleRate\":96000,\"channels\":6,\"kilobitsPerSecond\":112}", "ogg", 48000, 2, "effect", 0.0 } ,
                { "{\"format\":\"flac\",\"sampleRate\":24000,\"channels\":1}", "flac", 24000, 1, "effect", 0.0 } ,
                { "{\"format\":\"wav\",\"sampleRate\":22050}", "wav", 22050, 2, "effect", 705.6 }
            };
            for ( size_t i=0; i<sizeof( cases ) / sizeof( cases[ 0 ] ); ++i )
            {
                CPackBuildStepResult result;
                CORE::CString path;
                ASSERT_TRUE( RunTwice( CPackBuildStep::OperationAudio, cases[ i ].settings, "work/steps/tone.wav", result, path ) );
                AUDIO::CAudioBuffer sound;
                ASSERT_TRUE( DecodeSound( path, cases[ i ].type, sound ) );
                ASSERT_TRUE( cases[ i ].sampleRate == sound.GetFormat().GetSampleRate() && cases[ i ].channels == sound.GetFormat().GetChannelCount() );
                ASSERT_TRUE( IsNearRatio( sound.GetDurationInSeconds(), 4.0, 0.01 ) && IsNearRatio( GetDetail( result, "durationInMs" ), 4000.0, 0.01 ) );
                ASSERT_TRUE( GetPeak( sound ) > 0.3f && GetPeak( sound ) < 0.7f );
                ASSERT_TRUE( result.GetContentClass() == cases[ i ].contentClass );
                const Float64 fileRate = VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( path ) * 8.0 / 4000.0;
                ASSERT_TRUE( IsNearRatio( result.GetReachedRate(), fileRate, 0.01 ) );
                if ( cases[ i ].rate > 0.0 )
                    ASSERT_TRUE( IsNearRatio( result.GetReachedRate(), cases[ i ].rate, 0.35 ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildStepTests: " << cases[ i ].settings << " reached " << result.GetReachedRate() << " kbit/s" );
            }
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a sound that fits is copied and a second lossy compression is reported" )
        try
        {
            CPackBuildStepResult result;
            CORE::CString path;
            ASSERT_TRUE( WriteTone( "steps/tone.ogg", "ogg", 44100, 1, 1000 ) );
            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationAudio, "{\"format\":\"ogg\",\"sampleRate\":44100,\"quality\":0.3}", "work/steps/tone.ogg", result, path ) );
            ASSERT_TRUE( CContentHash::HashFile( path ) == CContentHash::HashFile( "work/steps/tone.ogg" ) && result.GetProblems().empty() );
            ASSERT_TRUE( RunStep( CPackBuildStep::OperationAudio, "{\"format\":\"opus\",\"kilobitsPerSecond\":64}", "work/steps/tone.ogg", "steps-first", result ) );
            ASSERT_TRUE( 1 == result.GetProblems().size() && PACKPROBLEMSEVERITY_WARNING == result.GetProblems()[ 0 ].GetSeverity() );
            ASSERT_TRUE( IsBlockedBy( CPackBuildStep::OperationAudio, "{\"format\":\"mp3\"}", "work/steps/tone.ogg", "audiocodecpluginMP3" ) );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestVideoStep( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "a video gets the size, the pictures per second and the bit rate, and keeps its sound" )
        try
        {
            MakeWorkFolder( "steps" );
            ASSERT_TRUE( WriteTestVideo( "steps/video.webm", 256, 128, 50, 100 ) );
            CPackBuildStepResult result;
            CORE::CString path;
            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationVideo, "{\"format\":\"webm:vp9\",\"maxWidth\":128,\"maxHeight\":128,\"maxFps\":30,\"kilobitsPerSecond\":300,\"speed\":4}", "work/steps/video.webm", result, path ) );
            ASSERT_TRUE( "video.webm" == result.GetMainFile() && "video" == result.GetContentClass() );
            VIDEO::CVideoFormat format;
            UInt32 pictures = 0;
            Float64 soundSeconds = 0.0;
            ASSERT_TRUE( DecodeVideo( path, format, pictures, soundSeconds ) );
            ASSERT_TRUE( 128 == format.GetWidth() && 64 == format.GetHeight() && IsNearRatio( format.GetFrameRate(), 25.0, 0.001 ) );
            ASSERT_TRUE( 50 == pictures && 50 == GetDetail( result, "frames" ) && 2000 == GetDetail( result, "durationInMs" ) );
            ASSERT_TRUE( IsNearRatio( soundSeconds, 2.0, 0.05 ) );
            ASSERT_TRUE( IsNearRatio( result.GetReachedRate(), VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( path ) * 8.0 / 2000.0, 0.001 ) );

            CPackBuildStepResult small;
            ASSERT_TRUE( RunStep( CPackBuildStep::OperationVideo, "{\"format\":\"webm:vp9\",\"maxWidth\":128,\"maxFps\":30,\"kilobitsPerSecond\":60,\"audioKilobitsPerSecond\":24,\"speed\":4}", "work/steps/video.webm", "steps-first", small ) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackBuildStepTests: the video reached " << result.GetReachedRate() << " kbit/s of 300 + 96 and " << small.GetReachedRate() << " kbit/s of 60 + 24" );
            ASSERT_TRUE( small.GetReachedRate() < result.GetReachedRate() * 0.6 );
            ASSERT_TRUE( IsNearRatio( result.GetReachedRate(), 396.0, 0.35 ) );

            ASSERT_TRUE( RunStep( CPackBuildStep::OperationVideo, "{\"format\":\"webm\",\"maxWidth\":1920,\"maxHeight\":1080,\"maxFps\":60,\"quality\":0.5,\"speed\":8}", "work/steps/video.webm", "steps-first", result ) );
            ASSERT_TRUE( DecodeVideo( "work/steps-first/video.webm", format, pictures, soundSeconds ) && 256 == format.GetWidth() && 128 == format.GetHeight() && 100 == pictures );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a flipbook image converts to webm:vp9 deterministically and decodes back" )
        try
        {
            MakeWorkFolder( "steps" );
            IMAGE::TPixelMapPtr first = MakeGradient( 64, 48, true );
            IMAGE::CImage flipbook( first );
            flipbook.SetFrameDurationInMs( 0, 50 );
            for ( UInt32 i=1; i<6; ++i )
            {
                IMAGE::TPixelMapPtr next = MakeGradient( 64, 48, true );
                UInt8* data = static_cast< UInt8* >( next->GetDataPtr() );
                for ( UInt32 p=0; p<next->GetPixelCount(); ++p )
                    data[ (size_t) p * 4 + 0 ] = (UInt8) ( ( data[ (size_t) p * 4 + 0 ] + i * 35 ) & 255 );
                flipbook.AddFrame( next, 50 );
            }
            CORE::CDynamicBuffer gupBytes;
            CORE::CDynamicBufferAccess gupAccess( &gupBytes, false );
            ASSERT_TRUE( flipbook.Save( gupAccess, "gupimg" ) );
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( "work/steps/flip.gupimg", gupBytes, 0, true ) );

            CPackBuildStepResult result;
            CORE::CString path;
            ASSERT_TRUE( RunTwice( CPackBuildStep::OperationVideo, "{\"format\":\"webm:vp9\",\"speed\":8,\"quality\":0.8}", "work/steps/flip.gupimg", result, path ) );
            ASSERT_TRUE( "flip.webm" == result.GetMainFile() && "video" == result.GetContentClass() );
            VIDEO::CVideoFormat format;
            UInt32 pictures = 0;
            Float64 soundSeconds = 0.0;
            ASSERT_TRUE( DecodeVideo( path, format, pictures, soundSeconds ) );
            ASSERT_TRUE( 64 == format.GetWidth() && 48 == format.GetHeight() && 6 == pictures );
            ASSERT_TRUE( IsNearRatio( format.GetFrameRate(), 20.0, 0.001 ) );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "an encoding the plugin cannot write is blocked, and a cancel leaves no file" )
        try
        {
            ASSERT_TRUE( IsBlockedBy( CPackBuildStep::OperationVideo, "{\"format\":\"webm:vp8\"}", "work/steps/video.webm", "videocodecpluginWEBM" ) );
            CCountingObserver observer( 5 );
            CPackBuildStepResult result;
            ASSERT_FALSE( RunStep( CPackBuildStep::OperationVideo, "{\"format\":\"webm:vp9\",\"speed\":8}", "work/steps/video.webm", "steps-cancelled", result, &observer ) );
            ASSERT_FALSE( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( "work/steps-cancelled/video.webm" ) );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "gucefVIDEO is included by one class of the library" )
        try
        {
            CORE::CString root = CORE::RelativePath( "$MODULEDIR$" );
            for ( UInt32 i=0; i<8 && !CORE::DirExists( CORE::CombinePath( root, "tools/AssetConverterLib/src" ) ); ++i )
                root = CORE::CombinePath( root, ".." );
            const CORE::CString folder = CORE::CombinePath( root, "tools/AssetConverterLib" );
            if ( !CORE::DirExists( CORE::CombinePath( folder, "src" ) ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "PackBuildStepTests: The sources are not on this machine: their includes are not looked at" );
            }
            else
            {
                VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
                ASSERT_TRUE( vfs.MountArchive( "stepsources", folder, VFS::CVFS::FileSystemArchiveTypeName, "stepsources", false, false, folder ) );
                CORE::CString::StringVector files;
                vfs.GetFileList( files, "stepsources/src", false, true, "*.cpp" );
                CORE::CString::StringVector headers;
                vfs.GetFileList( headers, "stepsources/include", false, true, "*.h" );
                ASSERT_TRUE( files.size() > 100 && headers.size() > 100 );
                files.insert( files.end(), headers.begin(), headers.end() );
                UInt32 count = 0;
                bool isRightClass = true;
                for ( size_t i=0; i<files.size(); ++i )
                {
                    const CORE::CString text = ReadVfsText( files[ i ] );
                    if ( text.HasSubstr( "#include \"gucefVIDEO", true ) >= 0 || text.HasSubstr( "#include \"CGUCEFVIDEO", true ) >= 0 )
                    {
                        ++count;
                        isRightClass = isRightClass && files[ i ].HasSubstr( "CPackBuildVideoStepExecutor.cpp", true ) >= 0;
                    }
                }
                vfs.UnmountArchiveByName( "stepsources" );
                ASSERT_TRUE( 1 == count && isRightClass );
            }
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestShippedDefaults( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "with the plugins loaded no default of a shipped profile is blocked" )
        try
        {
            CPlatformProfileRegistry registry;
            TPackProjectProblemVector problems;
            ASSERT_TRUE( registry.LoadShipped( problems ) > 0 );
            const CPlatformProfileResolver resolver( registry );
            CORE::CString::StringVector ids;
            registry.GetIds( ids, false );
            for ( size_t i=0; i<ids.size(); ++i )
            {
                CPlatformProfile profile;
                CORE::CString digest;
                ASSERT_TRUE( resolver.Resolve( ids[ i ], profile, digest, problems ) );
                const char* const sounds[ 3 ] = { "music", "speech", "effect" };
                for ( UInt32 s=0; s<3; ++s )
                {
                    const CORE::CDataNode* sound = profile.GetDefaults().FindChild( "audio" )->FindChild( sounds[ s ] );
                    ASSERT_TRUE( GUCEF_NULL != sound );
                    ASSERT_TRUE( GetBlockedReason( CPackBuildStep::OperationAudio, CCanonicalJson::ToJson( *sound ), "a.wav" ).IsNULLOrEmpty() );
                }
                const CORE::CDataNode* video = profile.GetDefaults().FindChild( "video" );
                ASSERT_TRUE( GUCEF_NULL != video || "headless" == ids[ i ] );
                if ( GUCEF_NULL != video )
                    ASSERT_TRUE( GetBlockedReason( CPackBuildStep::OperationVideo, CCanonicalJson::ToJson( *video ), "a.webm" ).IsNULLOrEmpty() );

                CORE::CVariant ui;
                CORE::CVariant photo;
                CORE::CVariant rate;
                CORE::CString::StringVector families;
                ASSERT_TRUE( CPlatformProfileResolver::FindValue( profile.GetDefaults(), "image.ui", ui ) && CPlatformProfileResolver::FindValue( profile.GetDefaults(), "image.photo", photo ) );
                ASSERT_TRUE( CPlatformProfileResolver::FindValue( profile.GetRatios(), "colour.bitsPerPixel", rate ) && CPlatformProfileResolver::FindList( profile.GetFacts(), "gpu.textureFamilies", families ) );
                CORE::CString texture = "{\"format\":\"" + photo.AsString() + "\",\"bitsPerPixel\":" + CCanonicalJson::FormatFloat64( rate.AsFloat64() ) + ",\"textureFamilies\":[";
                for ( size_t f=0; f<families.size(); ++f )
                    texture += CORE::CString( 0 == f ? "\"" : ",\"" ) + families[ f ] + "\"";
                texture += "]}";
                ASSERT_TRUE( GetBlockedReason( CPackBuildStep::OperationTexture, texture, "a.png" ).IsNULLOrEmpty() );
                ASSERT_TRUE( GetBlockedReason( CPackBuildStep::OperationImage, "{\"format\":\"" + ui.AsString() + "\"}", "a.png" ).IsNULLOrEmpty() );
            }
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the versions of the plugins that do the work are known" )
        try
        {
            CPackBuildStep step;
            CPackBuildStepContext context;
            context.SetStep( &step );
            context.GetInputPaths().push_back( "a.wav" );
            CORE::CDataNode versions;
            CPackBuildStepRegistry& steps = CAssetConverterGlobal::Instance()->GetPackBuildStepRegistry();
            ASSERT_TRUE( CCanonicalJson::Parse( "{\"format\":\"opus\"}", step.GetSettings() ) );
            steps.Find( CPackBuildStep::OperationAudio )->GetPluginVersions( context, versions );
            ASSERT_TRUE( versions.GetAttributeValue( "audiocodecpluginOGG" ).AsString().HasSubstr( ".", true ) > 0 && "built in" == versions.GetAttributeValue( "gucefAUDIO" ).AsString() );
            ASSERT_TRUE( CCanonicalJson::Parse( "{\"format\":\"webm:vp9\"}", step.GetSettings() ) );
            steps.Find( CPackBuildStep::OperationVideo )->GetPluginVersions( context, versions );
            ASSERT_TRUE( versions.GetAttributeValue( "videocodecpluginWEBM" ).AsString().HasSubstr( ".", true ) > 0 );
            ASSERT_TRUE( CCanonicalJson::Parse( "{\"format\":\"dds:bc7\"}", step.GetSettings() ) );
            steps.Find( CPackBuildStep::OperationTexture )->GetPluginVersions( context, versions );
            ASSERT_TRUE( "imgcompresspluginBC7ENC" == versions.GetAttributeValue( "BC7" ).AsString() );
        }
        catch( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Exception: " << e.what() );
            ERRORHERE;
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------*/

void
PerformPackBuildStepTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.PackBuildSteps" );

    TestBlocked();
    TestCopyStep();
    TestImageStep();

    if ( !LoadStepPlugins() )
        ERRORHERE;
    TestTextureStep();
    TestAudioStep();
    TestVideoStep();
    TestShippedDefaults();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( CodecPluginGroup );
}

/*-------------------------------------------------------------------------*/
