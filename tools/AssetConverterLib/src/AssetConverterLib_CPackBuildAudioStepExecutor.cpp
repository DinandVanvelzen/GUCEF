/*
 *  AssetConverterLib: converts a sound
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H
#include "AssetConverterLib_CPackBuildMediaInput.h"
#define ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDMEDIAINPUT_H ? */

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

#ifndef GUCEF_AUDIO_CAUDIOBUFFER_H
#include "gucefAUDIO_CAudioBuffer.h"
#define GUCEF_AUDIO_CAUDIOBUFFER_H
#endif /* GUCEF_AUDIO_CAUDIOBUFFER_H ? */

#ifndef GUCEF_AUDIO_CAUDIOCODECCPLUGIN_H
#include "gucefAUDIO_CAudioCodecCPlugin.h"
#define GUCEF_AUDIO_CAUDIOCODECCPLUGIN_H
#endif /* GUCEF_AUDIO_CAUDIOCODECCPLUGIN_H ? */

#ifndef GUCEF_AUDIO_CAUDIOCODECPLUGINMANAGER_H
#include "gucefAUDIO_CAudioCodecPluginManager.h"
#define GUCEF_AUDIO_CAUDIOCODECPLUGINMANAGER_H
#endif /* GUCEF_AUDIO_CAUDIOCODECPLUGINMANAGER_H ? */

#ifndef GUCEF_AUDIO_CAUDIOCODECREGISTRY_H
#include "gucefAUDIO_CAudioCodecRegistry.h"
#define GUCEF_AUDIO_CAUDIOCODECREGISTRY_H
#endif /* GUCEF_AUDIO_CAUDIOCODECREGISTRY_H ? */

#ifndef GUCEF_AUDIO_CAUDIOCONVERTER_H
#include "gucefAUDIO_CAudioConverter.h"
#define GUCEF_AUDIO_CAUDIOCONVERTER_H
#endif /* GUCEF_AUDIO_CAUDIOCONVERTER_H ? */

#ifndef GUCEF_AUDIO_CAUDIOGLOBAL_H
#include "gucefAUDIO_CAudioGlobal.h"
#define GUCEF_AUDIO_CAUDIOGLOBAL_H
#endif /* GUCEF_AUDIO_CAUDIOGLOBAL_H ? */

#ifndef GUCEF_AUDIO_CIAUDIOCODEC_H
#include "gucefAUDIO_CIAudioCodec.h"
#define GUCEF_AUDIO_CIAUDIOCODEC_H
#endif /* GUCEF_AUDIO_CIAUDIOCODEC_H ? */

#ifndef GUCEF_AUDIO_CSINCRESAMPLER_H
#include "gucefAUDIO_CSincResampler.h"
#define GUCEF_AUDIO_CSINCRESAMPLER_H
#endif /* GUCEF_AUDIO_CSINCRESAMPLER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "AssetConverterLib_CPackBuildAudioStepExecutor.h"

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

const UInt32 OpusSampleRate = 48000;
const char* const StreamNumber = "1196770114";     /**< of an Ogg stream: fixed, so that the same sound gives the same bytes */

/*-------------------------------------------------------------------------*/

/** The plugin with the codec of a file type; the library itself for the built-in types */
CORE::CString
GetCodecModule( const CORE::CString& type )
{GUCEF_TRACE;

    if ( "ogg" == type || "oga" == type || "opus" == type )
        return "audiocodecpluginOGG";
    if ( "flac" == type )
        return "audiocodecpluginFLAC";
    if ( "mp3" == type )
        return "audiocodecpluginMP3";
    if ( "au" == type || "snd" == type )
        return "audiocodecpluginAU";
    return "gucefAUDIO";
}

/*-------------------------------------------------------------------------*/

bool
IsLossy( const CORE::CString& type )
{GUCEF_TRACE;

    return "ogg" == type || "oga" == type || "opus" == type || "mp3" == type;
}

/*-------------------------------------------------------------------------*/

bool
FindCodec( const CORE::CString& type, AUDIO::CAudioCodecRegistry::TAudioCodecPtr& codec )
{GUCEF_TRACE;

    return !type.IsNULLOrEmpty() && AUDIO::CAudioGlobal::Instance()->GetAudioCodecRegistry().TryFindCodec( type, codec ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetTargetType( const CORE::CDataNode& settings, const CORE::CString& input )
{GUCEF_TRACE;

    const CORE::CString format = CPackProject::ReadText( settings, "format" ).Lowercase();
    return format.IsNULLOrEmpty() ? CVfsPaths::ExtensionOf( input ).Lowercase() : format;
}

/*-------------------------------------------------------------------------*/

void
AddVersion( const CORE::CString& type, CORE::CDataNode& versions )
{GUCEF_TRACE;

    if ( type.IsNULLOrEmpty() )
        return;
    AUDIO::CAudioCodecPluginManager::TAudioCodecCPluginPtr plugin = AUDIO::CAudioGlobal::Instance()->GetAudioCodecPluginManager().GetPluginForCodecType( type );
    if ( plugin.IsNULL() )
        versions.SetAttribute( GetCodecModule( type ), CORE::CString( "built in" ) );
    else
        versions.SetAttribute( GetCodecModule( type ), CORE::VersionToString( plugin->GetVersion() ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetContentClass( const CORE::CString& usage )
{GUCEF_TRACE;

    return "music" == usage || "speech" == usage ? usage : CORE::CString( "effect" );
}

/*-------------------------------------------------------------------------*/

/** The rate of a file in kilobits per second */
Float64
GetRate( UInt64 bytes, Float64 seconds )
{GUCEF_TRACE;

    return seconds > 0.0 ? ( (Float64) bytes * 8.0 ) / ( seconds * 1000.0 ) : 0.0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildAudioStepExecutor::CPackBuildAudioStepExecutor( void )
    : CIPackBuildStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildAudioStepExecutor::~CPackBuildAudioStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildAudioStepExecutor::GetOperation( void ) const
{GUCEF_TRACE;

    return CPackBuildStep::OperationAudio;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackBuildAudioStepExecutor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildAudioStepExecutor::IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    const CORE::CString input = CPackBuildMediaInput::IsConverted( context ) ? CORE::CString::Empty : GetInputPath( context );
    const CORE::CString sourceType = CVfsPaths::ExtensionOf( input ).Lowercase();
    const CORE::CString targetType = GetTargetType( GetSettings( context ), input );
    AUDIO::CAudioCodecRegistry::TAudioCodecPtr codec;
    if ( !targetType.IsNULLOrEmpty() && !FindCodec( targetType, codec ) )
        reason = "No codec for ." + targetType + " sounds is loaded, plugin " + GetCodecModule( targetType );
    else
    if ( !targetType.IsNULLOrEmpty() && targetType != sourceType && !codec->CanEncode() )
        reason = "The codec for ." + targetType + " sounds only reads them, plugin " + GetCodecModule( targetType );
    else
    if ( !sourceType.IsNULLOrEmpty() && !FindCodec( sourceType, codec ) )
        reason = "No codec that reads ." + sourceType + " sounds is loaded, plugin " + GetCodecModule( sourceType );
    return !reason.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CPackBuildAudioStepExecutor::GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const
{GUCEF_TRACE;

    // the sound of an intermediate has no loss: what it is made of tells all there is to its codec
    versions.Clear();
    const CORE::CString input = CPackBuildMediaInput::IsConverted( context ) ? CORE::CString::Empty : GetInputPath( context );
    AddVersion( CVfsPaths::ExtensionOf( input ).Lowercase(), versions );
    AddVersion( GetTargetType( GetSettings( context ), input ), versions );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildAudioStepExecutor::Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result )
{GUCEF_TRACE;

    result = CPackBuildStepResult();
    CORE::CString reason;
    if ( IsBlocked( context, reason ) )
        return Fail( context, CPackProjectProblem::CodeCodecMissing, reason, result );
    if ( IsCancelRequested( context ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step was cancelled", result );

    const CORE::CDataNode& settings = GetSettings( context );
    CORE::CString input = GetInputPath( context );
    if ( CPackBuildMediaInput::IsConverted( context ) && !CPackBuildMediaInput::FindSound( context, input, reason ) )
        return Fail( context, CPackProjectProblem::CodeUnreadable, reason, result );
    const CORE::CString sourceType = CVfsPaths::ExtensionOf( input ).Lowercase();
    const CORE::CString targetType = GetTargetType( settings, input );
    result.SetContentClass( GetContentClass( CPackProject::ReadText( settings, "usage" ) ) );
    if ( targetType.IsNULLOrEmpty() )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step names no format and the input has no extension", result );

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, input, "rb" ) )
        return Fail( context, CPackProjectProblem::CodeUnreadable, "The sound cannot be read", result );
    CORE::CDynamicBufferAccess encoded( &bytes, false );
    AUDIO::CAudioCodecRegistry::TAudioCodecPtr codec;
    if ( !FindCodec( sourceType, codec ) && ( !AUDIO::CAudioGlobal::Instance()->GetAudioCodecRegistry().TryFindCodecForData( encoded, codec ) || codec.IsNULL() ) )
        return Fail( context, CPackProjectProblem::CodeCodecMissing, "No codec that is loaded knows the format of the sound", result );
    AUDIO::CAudioBuffer sound;
    if ( !codec->DecodeAll( encoded, sound ) || sound.IsEmpty() )
        return Fail( context, CPackProjectProblem::CodeUnreadable, "The sound cannot be decoded", result );

    // the rate and the channels of the settings are the most, never a reason to add what is not in the sound
    const bool isOpus = "opus" == targetType;
    const UInt32 maxSampleRate = (UInt32) CPackProject::ReadNumber( settings, "sampleRate", 0 );
    const UInt32 maxChannels = (UInt32) CPackProject::ReadNumber( settings, "channels", 0 );
    const Float64 kilobits = ReadReal( settings, "kilobitsPerSecond", 0.0 );
    const bool hasQuality = settings.GetAttributeValueOrChildValueByName( "quality" ).IsInitialized();
    const AUDIO::CAudioFormat sourceFormat = sound.GetFormat();
    AUDIO::CAudioFormat format = sourceFormat;
    if ( maxChannels > 0 && format.GetChannelCount() > maxChannels )
        format.SetChannelCount( maxChannels );
    if ( isOpus )
        format.SetSampleRate( OpusSampleRate );
    else
    if ( maxSampleRate > 0 && format.GetSampleRate() > maxSampleRate )
        format.SetSampleRate( maxSampleRate );

    if ( sourceType == targetType && format == sourceFormat )
    {
        const Float64 sourceRate = GetRate( bytes.GetDataSize(), sound.GetDurationInSeconds() );
        if ( !IsLossy( targetType ) || kilobits <= 0.0 || sourceRate <= kilobits * 1.15 )
        {
            result.GetDetails().SetAttribute( "copied", true );
            result.GetDetails().SetAttribute( "sampleRate", format.GetSampleRate() );
            result.GetDetails().SetAttribute( "channels", format.GetChannelCount() );
            result.GetDetails().SetAttribute( "durationInMs", (UInt64) ( sound.GetDurationInSeconds() * 1000.0 + 0.5 ) );
            result.SetReachedRate( sourceRate );
            return StoreResult( context, MakeResultName( context, targetType ), bytes, result );
        }
    }
    if ( !FindCodec( targetType, codec ) || !codec->CanEncode() )
        return Fail( context, CPackProjectProblem::CodeCodecMissing, "No codec that writes ." + targetType + " sounds is loaded, plugin " + GetCodecModule( targetType ), result );
    if ( IsLossy( sourceType ) && IsLossy( targetType ) )
        Warn( context, CPackProjectProblem::CodeStepFailed, "The sound is compressed with loss twice: the source is ." + sourceType + " already", result );

    if ( format != sourceFormat )
    {
        AUDIO::CSincResampler resampler;
        AUDIO::CAudioBuffer converted;
        if ( !AUDIO::CAudioConverter::Convert( sound, format, converted, &resampler ) )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The sound cannot be converted from " + sourceFormat.ToString() + " to " + format.ToString(), result );
        sound = converted;
    }

    // Vorbis has a quality, Opus only a bit rate
    CORE::CValueList options;
    options.Set( "serial", CORE::CString( StreamNumber ) );
    const bool usesQuality = hasQuality && !isOpus;
    if ( hasQuality && isOpus )
        Warn( context, CPackProjectProblem::CodeStepFailed, "Opus has no quality but a bit rate, \"kilobitsPerSecond\": the setting \"quality\" does nothing", result );
    if ( usesQuality )
        options.Set( "quality", CORE::ToString( ReadReal( settings, "quality", 0.5 ) ) );
    else
    if ( kilobits > 0.0 )
        options.Set( "bitrate", CORE::ToString( (UInt32) ( kilobits * 1000.0 + 0.5 ) ) );

    CORE::CDynamicBuffer file;
    CORE::CDynamicBufferAccess access( &file, false );
    bool isEncoded = codec->Encode( sound, access, options );
    if ( !isEncoded && !usesQuality && kilobits > 0.0 && IsLossy( targetType ) )
    {
        // Vorbis refuses the rates that its modes for the sample rate and the channels do not reach
        CORE::CValueList plain;
        plain.Set( "serial", CORE::CString( StreamNumber ) );
        file.Clear();
        CORE::CDynamicBufferAccess again( &file, false );
        isEncoded = codec->Encode( sound, again, plain );
        if ( isEncoded )
            Warn( context, CPackProjectProblem::CodeStepFailed, "The encoder of ." + targetType + " does not reach " + CORE::ToString( (UInt32) ( kilobits + 0.5 ) ) + " kbit/s for " + format.ToString() + ": its default quality is used", result );
    }
    if ( !isEncoded || 0 == file.GetDataSize() )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The sound (" + format.ToString() + ") cannot be written as ." + targetType, result );

    result.GetDetails().SetAttribute( "sampleRate", format.GetSampleRate() );
    result.GetDetails().SetAttribute( "channels", format.GetChannelCount() );
    result.GetDetails().SetAttribute( "durationInMs", (UInt64) ( sound.GetDurationInSeconds() * 1000.0 + 0.5 ) );
    result.SetReachedRate( GetRate( file.GetDataSize(), sound.GetDurationInSeconds() ) );
    return StoreResult( context, MakeResultName( context, targetType ), file, result );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
