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

#ifndef GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#include "gucefIMAGE_CImageCodecCapabilities.h"
#define GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H
#endif /* GUCEF_IMAGE_CIMAGECODECCAPABILITIES_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCODECCAPABILITIES_H
#include "gucefVIDEO_CVideoCodecCapabilities.h"
#define GUCEF_VIDEO_CVIDEOCODECCAPABILITIES_H
#endif /* GUCEF_VIDEO_CVIDEOCODECCAPABILITIES_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCODECCPLUGIN_H
#include "gucefVIDEO_CVideoCodecCPlugin.h"
#define GUCEF_VIDEO_CVIDEOCODECCPLUGIN_H
#endif /* GUCEF_VIDEO_CVIDEOCODECCPLUGIN_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCODECPLUGINMANAGER_H
#include "gucefVIDEO_CVideoCodecPluginManager.h"
#define GUCEF_VIDEO_CVIDEOCODECPLUGINMANAGER_H
#endif /* GUCEF_VIDEO_CVIDEOCODECPLUGINMANAGER_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCONVERSIONRESULT_H
#include "gucefVIDEO_CVideoConversionResult.h"
#define GUCEF_VIDEO_CVIDEOCONVERSIONRESULT_H
#endif /* GUCEF_VIDEO_CVIDEOCONVERSIONRESULT_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCONVERSIONSETTINGS_H
#include "gucefVIDEO_CVideoConversionSettings.h"
#define GUCEF_VIDEO_CVIDEOCONVERSIONSETTINGS_H
#endif /* GUCEF_VIDEO_CVIDEOCONVERSIONSETTINGS_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCONVERTER_H
#include "gucefVIDEO_CVideoConverter.h"
#define GUCEF_VIDEO_CVIDEOCONVERTER_H
#endif /* GUCEF_VIDEO_CVIDEOCONVERTER_H ? */

#ifndef GUCEF_VIDEO_CVIDEOGLOBAL_H
#include "gucefVIDEO_CVideoGlobal.h"
#define GUCEF_VIDEO_CVIDEOGLOBAL_H
#endif /* GUCEF_VIDEO_CVIDEOGLOBAL_H ? */

#ifndef GUCEF_VIDEO_CVIDEOTRANSCODER_H
#include "gucefVIDEO_CVideoTranscoder.h"
#define GUCEF_VIDEO_CVIDEOTRANSCODER_H
#endif /* GUCEF_VIDEO_CVIDEOTRANSCODER_H ? */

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

/** Fixed thread count for deterministic pack output across machines */
static const UInt32 PackVideoEncoderThreads = 4;

/*-------------------------------------------------------------------------*/

/** Stops a transcode when the build is cancelled */
class CCancelVideoProgress : public VIDEO::CIVideoTranscodeProgress
{
    public:

    explicit CCancelVideoProgress( CIPackBuildObserver* observer )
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
static CORE::CString
GetVideoCodecModule( const CORE::CString& type )
{GUCEF_TRACE;

    if ( "webm" == type || "mkv" == type )
        return "videocodecpluginWEBM";
    if ( "smk" == type )
        return "videocodecpluginSMK";
    return "for ." + type;
}

/*-------------------------------------------------------------------------*/

/** "<container>" or "<container>:<encoding>"; the container of the input when the settings name none */
static void
GetVideoTarget( const CORE::CDataNode& settings, const CORE::CString& input, CORE::CString& container, CORE::CString& encoding )
{GUCEF_TRACE;

    const CORE::CString format = CPackProject::ReadText( settings, "format" );
    if ( format.IsNULLOrEmpty() )
    {
        container = CVfsPaths::ExtensionOf( input ).Lowercase();
        encoding.Clear();
    }
    else
    {
        VIDEO::CVideoCodecCapabilities::ParseFormat( format, container, encoding );
    }
}

/*-------------------------------------------------------------------------*/

static void
AddVideoCodecVersion( const CORE::CString& type, CORE::CDataNode& versions )
{GUCEF_TRACE;

    if ( type.IsNULLOrEmpty() )
        return;
    VIDEO::CVideoCodecPluginManager::TVideoCodecCPluginPtr plugin = VIDEO::CVideoGlobal::Instance()->GetVideoCodecPluginManager().GetPluginForCodecType( type );
    if ( plugin.IsNULL() )
        versions.SetAttribute( GetVideoCodecModule( type ), CORE::CString( "not loaded" ) );
    else
        versions.SetAttribute( GetVideoCodecModule( type ), CORE::VersionToString( plugin->GetVersion() ) );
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
    GetVideoTarget( GetSettings( context ), input, container, encoding );

    VIDEO::CVideoCodecCapabilities::CVideoCodecInfo targetInfo;
    VIDEO::CVideoCodecCapabilities::CVideoCodecInfo sourceVideoInfo;
    IMAGE::CImageCodecCapabilities::SImageCodecInfo sourceImageInfo;
    const bool hasSourceVideo = VIDEO::CVideoCodecCapabilities::TryGetCodec( sourceType, sourceVideoInfo ) && sourceVideoInfo.m_canDecode;
    const bool hasSourceImage = !hasSourceVideo && IMAGE::CImageCodecCapabilities::TryGetCodec( sourceType, sourceImageInfo ) && sourceImageInfo.canDecode;

    if ( !container.IsNULLOrEmpty() && !VIDEO::CVideoCodecCapabilities::TryGetCodec( container, targetInfo ) )
        reason = "No codec for ." + container + " videos is loaded, plugin " + GetVideoCodecModule( container );
    else
    if ( !container.IsNULLOrEmpty() && !VIDEO::CVideoCodecCapabilities::CanEncodeFormat( container, encoding ) )
        reason = "The codec for ." + container + " videos does not write " + ( encoding.IsNULLOrEmpty() ? container : encoding ) + ", plugin " + GetVideoCodecModule( container );
    else
    if ( !sourceType.IsNULLOrEmpty() && !hasSourceVideo && !hasSourceImage )
        reason = "No codec that reads ." + sourceType + " videos is loaded, plugin " + GetVideoCodecModule( sourceType );
    return !reason.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CPackBuildVideoStepExecutor::GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const
{GUCEF_TRACE;

    versions.Clear();
    const CORE::CString input = GetInputPath( context );
    const CORE::CString sourceType = CVfsPaths::ExtensionOf( input ).Lowercase();
    CORE::CString container;
    CORE::CString encoding;
    GetVideoTarget( GetSettings( context ), input, container, encoding );

    VIDEO::CVideoCodecCapabilities::CVideoCodecInfo sourceVideoInfo;
    if ( VIDEO::CVideoCodecCapabilities::TryGetCodec( sourceType, sourceVideoInfo ) )
        AddVideoCodecVersion( sourceType, versions );
    else
    if ( !sourceType.IsNULLOrEmpty() )
        versions.SetAttribute( "read." + sourceType, CORE::CString( "gucefIMAGE" ) );
    AddVideoCodecVersion( container, versions );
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
    GetVideoTarget( settings, input, container, encoding );
    if ( sourceType.IsNULLOrEmpty() || container.IsNULLOrEmpty() )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step names no format or the input has no extension", result );

    VIDEO::CVideoConversionSettings videoSettings;
    videoSettings.SetThreads( PackVideoEncoderThreads );
    videoSettings.SetCodec( encoding );
    videoSettings.SetMaxWidth( (UInt32) CPackProject::ReadNumber( settings, "maxWidth", 0 ) );
    videoSettings.SetMaxHeight( (UInt32) CPackProject::ReadNumber( settings, "maxHeight", 0 ) );
    videoSettings.SetMaxFps( ReadReal( settings, "maxFps", 0.0 ) );
    const UInt32 defaultFps = (UInt32) CPackProject::ReadNumber( settings, "defaultFps", 0 );
    if ( defaultFps > 0 )
        videoSettings.SetDefaultFps( defaultFps );
    const CORE::CVariant& quality = settings.GetAttributeValueOrChildValueByName( "quality" );
    if ( quality.IsInitialized() )
        videoSettings.SetQuality( quality.AsFloat64( 0.75 ) );
    const Float64 kilobits = settings.GetAttributeValueOrChildValueByName( "kilobitsPerSecond" ).AsFloat64( 0.0 );
    if ( kilobits > 0.0 )
        videoSettings.SetVideoBitrate( (UInt32) ( kilobits * 1000.0 + 0.5 ) );
    const Float64 audioKilobits = settings.GetAttributeValueOrChildValueByName( "audioKilobitsPerSecond" ).AsFloat64( 0.0 );
    if ( audioKilobits > 0.0 )
        videoSettings.SetAudioBitrate( (UInt32) ( audioKilobits * 1000.0 + 0.5 ) );
    if ( settings.GetAttributeValueOrChildValueByName( "speed" ).IsInitialized() )
        videoSettings.SetSpeed( (Int32) CPackProject::ReadNumber( settings, "speed", 5 ) );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::TBasicVfsResourcePtr resource = vfs.GetFile( input, "rb", false );
    if ( resource.IsNULL() || resource->GetAccess().IsNULL() )
        return Fail( context, CPackProjectProblem::CodeUnreadable, "The video cannot be read", result );

    vfs.CreateDir( context.GetOutputVfsFolder() );
    const CORE::CString name = MakeResultName( context, container );
    const CORE::CString path = CVfsPaths::Join( context.GetOutputVfsFolder(), name );
    const CORE::CString toType = encoding.IsNULLOrEmpty() ? container : ( container + ":" + encoding );
    VIDEO::CVideoConversionResult videoResult;
    {
        VFS::TBasicVfsResourcePtr target = vfs.GetFile( path, "wb", true );
        if ( target.IsNULL() || target->GetAccess().IsNULL() )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The result cannot be written to \"" + path + "\"", result );
        CCancelVideoProgress progress( context.GetObserver() );
        const bool isDone = VIDEO::CVideoConverter().Convert( *resource->GetAccess(), sourceType, *target->GetAccess(), toType, videoSettings, videoResult, &progress );
        if ( !isDone )
        {
            target.Unlink();
            vfs.DeleteFile( path, true );
            const CORE::CString problem = IsCancelRequested( context )
                ? CORE::CString( "The step was cancelled" )
                : ( videoResult.GetProblem().IsNULLOrEmpty() ? CORE::CString( "The video cannot be transcoded" ) : videoResult.GetProblem() );
            return Fail( context, CPackProjectProblem::CodeStepFailed, problem, result );
        }
    }

    const CORE::CString::StringVector& notes = videoResult.GetNotes();
    for ( size_t i=0; i<notes.size(); ++i )
    {
        CPackProjectProblem note = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_NOTE, CPackProjectProblem::CodeStepFailed, notes[ i ], context.GetStep()->GetItemId() );
        note.SetPath( input );
        result.GetProblems().push_back( note );
    }

    const Float64 fps = videoResult.GetFramesPerSecond();
    const Float64 seconds = fps > 0.0 ? (Float64) videoResult.GetFramesWritten() / fps : 0.0;
    const UInt64 size = vfs.GetFileSize( path );
    result.GetDetails().SetAttribute( "width", videoResult.GetWidth() );
    result.GetDetails().SetAttribute( "height", videoResult.GetHeight() );
    result.GetDetails().SetAttribute( "frames", videoResult.GetFramesWritten() );
    result.GetDetails().SetAttribute( "framesPerSecond", CORE::CVariant( fps ) );
    result.GetDetails().SetAttribute( "audioTracks", videoResult.GetAudioTracks() );
    result.GetDetails().SetAttribute( "durationInMs", videoResult.GetDurationInMs() );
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
