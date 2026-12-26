/*
 *  AssetConverterLib: converts a video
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#include "AssetConverterLib_CPackBuildStep.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#include "AssetConverterLib_CPackBuildStepContext.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#include "AssetConverterLib_CPackBuildStepResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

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

#ifndef GUCEF_VIDEO_CVIDEOCODECCPLUGIN_H
#include "gucefVIDEO_CVideoCodecCPlugin.h"
#define GUCEF_VIDEO_CVIDEOCODECCPLUGIN_H
#endif /* GUCEF_VIDEO_CVIDEOCODECCPLUGIN_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCODECPLUGINMANAGER_H
#include "gucefVIDEO_CVideoCodecPluginManager.h"
#define GUCEF_VIDEO_CVIDEOCODECPLUGINMANAGER_H
#endif /* GUCEF_VIDEO_CVIDEOCODECPLUGINMANAGER_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCODECREGISTRY_H
#include "gucefVIDEO_CVideoCodecRegistry.h"
#define GUCEF_VIDEO_CVIDEOCODECREGISTRY_H
#endif /* GUCEF_VIDEO_CVIDEOCODECREGISTRY_H ? */

#ifndef GUCEF_VIDEO_CVIDEOFORMAT_H
#include "gucefVIDEO_CVideoFormat.h"
#define GUCEF_VIDEO_CVIDEOFORMAT_H
#endif /* GUCEF_VIDEO_CVIDEOFORMAT_H ? */

#ifndef GUCEF_VIDEO_CVIDEOFRAME_H
#include "gucefVIDEO_CVideoFrame.h"
#define GUCEF_VIDEO_CVIDEOFRAME_H
#endif /* GUCEF_VIDEO_CVIDEOFRAME_H ? */

#ifndef GUCEF_VIDEO_CVIDEOGLOBAL_H
#include "gucefVIDEO_CVideoGlobal.h"
#define GUCEF_VIDEO_CVIDEOGLOBAL_H
#endif /* GUCEF_VIDEO_CVIDEOGLOBAL_H ? */

#ifndef GUCEF_VIDEO_CVIDEOTRANSCODER_H
#include "gucefVIDEO_CVideoTranscoder.h"
#define GUCEF_VIDEO_CVIDEOTRANSCODER_H
#endif /* GUCEF_VIDEO_CVIDEOTRANSCODER_H ? */

#ifndef GUCEF_VIDEO_IVIDEOSOURCE_H
#include "gucefVIDEO_IVideoSource.h"
#define GUCEF_VIDEO_IVIDEOSOURCE_H
#endif /* GUCEF_VIDEO_IVIDEOSOURCE_H ? */

#include "AssetConverterLib_CPackBuildVideoStepExecutor.h"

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

/** The threads of the encoder change its output, so the number is the same on every machine */
const char* const EncoderThreads = "4";

/*-------------------------------------------------------------------------*/

/** The pictures of another source in another size and with fewer pictures per second; all of its sound */
class CFittedVideoSource : public VIDEO::IVideoSource
{
    public:

    CFittedVideoSource( const VIDEO::TVideoSourcePtr& source, UInt32 width, UInt32 height, UInt32 divisor )
        : m_source( source )
        , m_format()
        , m_divisor( divisor )
        , m_position( 0 )
        , m_isAtEnd( false )
        , m_hasFailed( false )
        , m_sourceFrame()
        , m_picture()
    {GUCEF_TRACE;

        const VIDEO::CVideoFormat& format = source->GetFormat();
        const UInt64 frames = GUCEF_VIDEO_FRAMECOUNT_UNKNOWN == format.GetFrameCount() ? format.GetFrameCount() : ( format.GetFrameCount() + divisor - 1 ) / divisor;
        m_format = VIDEO::CVideoFormat( width, height, IMAGE::PSF_RGBA, format.GetFrameRateNumerator(), format.GetFrameRateDenominator() * divisor, frames );
    }

    virtual ~CFittedVideoSource() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    virtual const VIDEO::CVideoFormat& GetFormat( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_format;
    }

    virtual UInt32 GetAudioTrackCount( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_source->GetAudioTrackCount();
    }

    virtual bool GetAudioTrackFormat( UInt32 track, AUDIO::CAudioFormat& format ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_source->GetAudioTrackFormat( track, format );
    }

    virtual bool DecodeNextFrame( VIDEO::CVideoFrame& frame, VIDEO::IVideoAudioSink* audioSink ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( m_isAtEnd || m_hasFailed )
            return false;
        if ( !DecodeSourceFrame( audioSink ) )
            return false;
        if ( !m_sourceFrame.ConvertTo32Bit( IMAGE::PSF_RGBA, m_picture ) || m_picture.IsNULL() || !frame.Prepare( m_format ) )
        {
            m_hasFailed = true;
            return false;
        }

        IMAGE::TPixelMapPtr fitted = m_picture;
        if ( m_picture->GetWidthInPixels() != m_format.GetWidth() || m_picture->GetHeightInPixels() != m_format.GetHeight() )
        {
            if ( !IMAGE::CPixelMapResampler::Resample( *m_picture, m_format.GetWidth(), m_format.GetHeight(), IMAGE::RESAMPLEFILTER_TRIANGLE, IMAGE::COLOURSPACE_SRGB, IMAGE::WRAPMODE_CLAMP, fitted ) || fitted.IsNULL() )
            {
                m_hasFailed = true;
                return false;
            }
        }
        const UInt32 rowBytes = m_format.GetWidth() * 4;
        const UInt8* source = static_cast< const UInt8* >( fitted->GetDataPtr() );
        UInt8* target = static_cast< UInt8* >( frame.GetPicture().GetDataPtr() );
        for ( UInt32 y=0; y<m_format.GetHeight(); ++y )
            memcpy( target + (size_t) y * frame.GetPitch(), source + (size_t) y * rowBytes, rowBytes );
        frame.SetPaletteChanged( false );
        frame.SetFrameIndex( m_position );
        frame.SetTimeInMicroSeconds( m_format.GetFrameTimeInMicroSeconds( m_position ) );
        ++m_position;

        // the pictures in between only give their sound. Formats with delta frames need them drawn as well
        for ( UInt32 i=1; i<m_divisor && !m_isAtEnd && !m_hasFailed; ++i )
            DecodeSourceFrame( audioSink );
        return true;
    }

    virtual bool IsEndOfStream( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_isAtEnd || m_source->IsEndOfStream();
    }

    virtual bool HasFailed( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_hasFailed;
    }

    virtual UInt64 GetPositionInFrames( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_position;
    }

    private:

    bool DecodeSourceFrame( VIDEO::IVideoAudioSink* audioSink )
    {GUCEF_TRACE;

        if ( m_source->DecodeNextFrame( m_sourceFrame, audioSink ) )
            return true;
        if ( m_source->HasFailed() )
            m_hasFailed = true;
        else
            m_isAtEnd = true;
        return false;
    }

    CFittedVideoSource( const CFittedVideoSource& src );              /**< not implemented */
    CFittedVideoSource& operator=( const CFittedVideoSource& src );   /**< not implemented */

    VIDEO::TVideoSourcePtr m_source;
    VIDEO::CVideoFormat m_format;
    UInt32 m_divisor;                   /**< of this many pictures of the source one is kept */
    UInt64 m_position;
    bool m_isAtEnd;
    bool m_hasFailed;
    VIDEO::CVideoFrame m_sourceFrame;
    IMAGE::TPixelMapPtr m_picture;
};

/*-------------------------------------------------------------------------*/

/** Stops a transcode when the build is cancelled */
class CCancelProgress : public VIDEO::CIVideoTranscodeProgress
{
    public:

    explicit CCancelProgress( CIPackBuildObserver* observer )
        : VIDEO::CIVideoTranscodeProgress()
        , m_observer( observer )
    {GUCEF_TRACE;

    }

    virtual bool OnTranscodeProgress( UInt64 framesDone, UInt64 framesTotal ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL == m_observer || !m_observer->IsCancelRequested();
    }

    private:

    CIPackBuildObserver* m_observer;    /**< not owned */
};

/*-------------------------------------------------------------------------*/

/** The plugin with the codec of a file type */
CORE::CString
GetCodecModule( const CORE::CString& type )
{GUCEF_TRACE;

    if ( "webm" == type || "mkv" == type )
        return "videocodecpluginWEBM";
    if ( "smk" == type )
        return "videocodecpluginSMK";
    return "for ." + type;
}

/*-------------------------------------------------------------------------*/

bool
FindCodec( const CORE::CString& type, VIDEO::CVideoCodecRegistry::TVideoCodecPtr& codec )
{GUCEF_TRACE;

    return !type.IsNULLOrEmpty() && VIDEO::CVideoGlobal::Instance()->GetVideoCodecRegistry().TryFindCodec( type, codec ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

/** "<container>" or "<container>:<encoding>"; the container of the input when the settings name none */
void
GetTarget( const CORE::CDataNode& settings, const CORE::CString& input, CORE::CString& container, CORE::CString& encoding )
{GUCEF_TRACE;

    const CORE::CString format = CPackProject::ReadText( settings, "format" ).Lowercase();
    encoding.Clear();
    if ( format.IsNULLOrEmpty() )
        container = CVfsPaths::ExtensionOf( input ).Lowercase();
    else
    {
        const CORE::CString::StringVector parts = format.ParseElements( ':', false );
        container = parts.empty() ? CORE::CString::Empty : parts.front();
        if ( parts.size() > 1 )
            encoding = parts.back();
    }
}

/*-------------------------------------------------------------------------*/

void
SetOptions( const CORE::CDataNode& settings, const CORE::CString& encoding, CORE::CValueList& options )
{GUCEF_TRACE;

    options.Set( "threads", CORE::CString( EncoderThreads ) );
    if ( !encoding.IsNULLOrEmpty() )
        options.Set( "codec", encoding );
    const CORE::CVariant& quality = settings.GetAttributeValueOrChildValueByName( "quality" );
    if ( quality.IsInitialized() )
        options.Set( "quality", CORE::ToString( (Int32) ( quality.AsFloat64( 0.75 ) * 100.0 + 0.5 ) ) );
    const Float64 kilobits = settings.GetAttributeValueOrChildValueByName( "kilobitsPerSecond" ).AsFloat64( 0.0 );
    if ( kilobits > 0.0 )
        options.Set( "videoBitrate", CORE::ToString( (UInt32) ( kilobits * 1000.0 + 0.5 ) ) );
    const Float64 audioKilobits = settings.GetAttributeValueOrChildValueByName( "audioKilobitsPerSecond" ).AsFloat64( 0.0 );
    if ( audioKilobits > 0.0 )
        options.Set( "audioBitrate", CORE::ToString( (UInt32) ( audioKilobits * 1000.0 + 0.5 ) ) );
    if ( settings.GetAttributeValueOrChildValueByName( "speed" ).IsInitialized() )
        options.Set( "speed", CORE::ToString( (UInt32) CPackProject::ReadNumber( settings, "speed", 5 ) ) );
}

/*-------------------------------------------------------------------------*/

/** Whether the codec writes the encoding, found out by opening an output of the smallest size */
bool
CanWrite( VIDEO::CVideoCodecRegistry::TVideoCodecPtr codec, const CORE::CString& encoding )
{GUCEF_TRACE;

    if ( !codec->CanEncode() )
        return false;
    if ( encoding.IsNULLOrEmpty() )
        return true;
    CORE::CValueList options;
    options.Set( "codec", encoding );
    options.Set( "threads", CORE::CString( "1" ) );
    CORE::CDynamicBuffer bytes;
    CORE::CDynamicBufferAccess access( &bytes, false );
    VIDEO::TVideoSinkPtr sink;
    return codec->OpenSink( access, VIDEO::CVideoFormat( 16, 16, IMAGE::PSF_RGBA, 25, 1 ), VIDEO::CIVideoCodec::TAudioFormatVector(), sink, options ) && !sink.IsNULL();
}

/*-------------------------------------------------------------------------*/

void
AddVersion( const CORE::CString& type, CORE::CDataNode& versions )
{GUCEF_TRACE;

    if ( type.IsNULLOrEmpty() )
        return;
    VIDEO::CVideoCodecPluginManager::TVideoCodecCPluginPtr plugin = VIDEO::CVideoGlobal::Instance()->GetVideoCodecPluginManager().GetPluginForCodecType( type );
    if ( plugin.IsNULL() )
        versions.SetAttribute( GetCodecModule( type ), CORE::CString( "not loaded" ) );
    else
        versions.SetAttribute( GetCodecModule( type ), CORE::VersionToString( plugin->GetVersion() ) );
}

/*-------------------------------------------------------------------------*/

/** An even size that fits in the limits with the proportions of the picture; 0 is no limit */
void
FitSize( UInt32& width, UInt32& height, UInt32 maxWidth, UInt32 maxHeight )
{GUCEF_TRACE;

    Float64 factor = 1.0;
    if ( maxWidth > 0 && width > maxWidth )
        factor = (Float64) maxWidth / width;
    if ( maxHeight > 0 && height * factor > maxHeight )
        factor = (Float64) maxHeight / height;
    if ( factor >= 1.0 )
        return;
    width = (UInt32) ( width * factor * 0.5 + 0.5 ) * 2;
    height = (UInt32) ( height * factor * 0.5 + 0.5 ) * 2;
    if ( maxWidth > 0 && width > maxWidth )
        width -= 2;
    if ( maxHeight > 0 && height > maxHeight )
        height -= 2;
    width = width < 2 ? 2 : width;
    height = height < 2 ? 2 : height;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildVideoStepExecutor::CPackBuildVideoStepExecutor( void )
    : CIPackBuildStepExecutor()
{GUCEF_TRACE;

    // the codec registry and the plugin manager have to be there before the plugins are loaded
    VIDEO::CVideoGlobal::Instance();
}

/*-------------------------------------------------------------------------*/

CPackBuildVideoStepExecutor::~CPackBuildVideoStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildVideoStepExecutor::GetOperation( void ) const
{GUCEF_TRACE;

    return CPackBuildStep::OperationVideo;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackBuildVideoStepExecutor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildVideoStepExecutor::IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    const CORE::CString input = GetInputPath( context );
    const CORE::CString sourceType = CVfsPaths::ExtensionOf( input ).Lowercase();
    CORE::CString container;
    CORE::CString encoding;
    GetTarget( GetSettings( context ), input, container, encoding );
    VIDEO::CVideoCodecRegistry::TVideoCodecPtr codec;
    if ( !container.IsNULLOrEmpty() && !FindCodec( container, codec ) )
        reason = "No codec for ." + container + " videos is loaded, plugin " + GetCodecModule( container );
    else
    if ( !container.IsNULLOrEmpty() && !CanWrite( codec, encoding ) )
        reason = "The codec for ." + container + " videos does not write " + ( encoding.IsNULLOrEmpty() ? container : encoding ) + ", plugin " + GetCodecModule( container );
    else
    if ( !sourceType.IsNULLOrEmpty() && !FindCodec( sourceType, codec ) )
        reason = "No codec that reads ." + sourceType + " videos is loaded, plugin " + GetCodecModule( sourceType );
    return !reason.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CPackBuildVideoStepExecutor::GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const
{GUCEF_TRACE;

    versions.Clear();
    const CORE::CString input = GetInputPath( context );
    CORE::CString container;
    CORE::CString encoding;
    GetTarget( GetSettings( context ), input, container, encoding );
    AddVersion( CVfsPaths::ExtensionOf( input ).Lowercase(), versions );
    AddVersion( container, versions );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildVideoStepExecutor::Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result )
{GUCEF_TRACE;

    result = CPackBuildStepResult();
    result.SetContentClass( "video" );
    CORE::CString reason;
    if ( IsBlocked( context, reason ) )
        return Fail( context, CPackProjectProblem::CodeCodecMissing, reason, result );
    if ( IsCancelRequested( context ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step was cancelled", result );

    const CORE::CDataNode& settings = GetSettings( context );
    const CORE::CString input = GetInputPath( context );
    const CORE::CString sourceType = CVfsPaths::ExtensionOf( input ).Lowercase();
    CORE::CString container;
    CORE::CString encoding;
    GetTarget( settings, input, container, encoding );
    VIDEO::CVideoCodecRegistry::TVideoCodecPtr reader;
    VIDEO::CVideoCodecRegistry::TVideoCodecPtr writer;
    if ( !FindCodec( sourceType, reader ) || !FindCodec( container, writer ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step names no format or the input has no extension", result );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::TBasicVfsResourcePtr resource = vfs.GetFile( input, "rb", false );
    VIDEO::TVideoSourcePtr source;
    if ( resource.IsNULL() || resource->GetAccess().IsNULL() || !reader->OpenSource( *resource->GetAccess(), source ) || source.IsNULL() || !source->GetFormat().IsValid() )
        return Fail( context, CPackProjectProblem::CodeUnreadable, "The video cannot be read", result );

    const VIDEO::CVideoFormat sourceFormat = source->GetFormat();
    UInt32 width = sourceFormat.GetWidth();
    UInt32 height = sourceFormat.GetHeight();
    FitSize( width, height, (UInt32) CPackProject::ReadNumber( settings, "maxWidth", 0 ), (UInt32) CPackProject::ReadNumber( settings, "maxHeight", 0 ) );
    UInt32 divisor = 1;
    const Float64 maxFps = ReadReal( settings, "maxFps", 0.0 );
    while ( maxFps > 0.0 && divisor < 1000 && sourceFormat.GetFrameRate() / divisor > maxFps * 1.001 )
        ++divisor;
    if ( width != sourceFormat.GetWidth() || height != sourceFormat.GetHeight() || divisor > 1 )
        source = VIDEO::TVideoSourcePtr( GUCEF_NEW CFittedVideoSource( source, width, height, divisor ) );
    const VIDEO::CVideoFormat format = source->GetFormat();

    VIDEO::CIVideoCodec::TAudioFormatVector tracks;
    for ( UInt32 t=0; t<source->GetAudioTrackCount(); ++t )
    {
        AUDIO::CAudioFormat track;
        if ( source->GetAudioTrackFormat( t, track ) )
            tracks.push_back( track );
    }
    CORE::CValueList options;
    SetOptions( settings, encoding, options );

    vfs.CreateDir( context.GetOutputVfsFolder() );
    const CORE::CString name = MakeResultName( context, container );
    const CORE::CString path = CVfsPaths::Join( context.GetOutputVfsFolder(), name );
    UInt64 frames = 0;
    {
        VFS::TBasicVfsResourcePtr target = vfs.GetFile( path, "wb", true );
        if ( target.IsNULL() || target->GetAccess().IsNULL() )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The result cannot be written to \"" + path + "\"", result );
        VIDEO::TVideoSinkPtr sink;
        if ( !writer->OpenSink( *target->GetAccess(), format, tracks, sink, options ) || sink.IsNULL() )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The encoder of ." + container + " does not take a video of " + CORE::ToString( width ) + "x" + CORE::ToString( height ), result );
        CCancelProgress progress( context.GetObserver() );
        const bool isDone = VIDEO::CVideoTranscoder::Transcode( source, sink, CORE::CString::Empty, 1, &progress );
        frames = sink->GetFramesWritten();
        if ( !isDone || source->HasFailed() )
        {
            sink.Unlink();
            target.Unlink();
            vfs.DeleteFile( path, true );
            return Fail( context, CPackProjectProblem::CodeStepFailed, IsCancelRequested( context ) ? "The step was cancelled" : "The video cannot be transcoded", result );
        }
    }

    const Float64 seconds = frames / format.GetFrameRate();
    const UInt64 size = vfs.GetFileSize( path );
    result.GetDetails().SetAttribute( "width", width );
    result.GetDetails().SetAttribute( "height", height );
    result.GetDetails().SetAttribute( "frames", frames );
    result.GetDetails().SetAttribute( "framesPerSecond", CORE::CVariant( format.GetFrameRate() ) );
    result.GetDetails().SetAttribute( "audioTracks", (UInt32) tracks.size() );
    result.GetDetails().SetAttribute( "durationInMs", (UInt64) ( seconds * 1000.0 + 0.5 ) );
    result.SetReachedRate( seconds > 0.0 ? ( (Float64) size * 8.0 ) / ( seconds * 1000.0 ) : 0.0 );
    SetResult( name, result );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
