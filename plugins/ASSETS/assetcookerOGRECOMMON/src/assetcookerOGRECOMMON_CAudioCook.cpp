/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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

#include "CDataNode.h"
#include "CDynamicBuffer.h"
#include "CDynamicBufferAccess.h"
#include "CValueList.h"
#include "dvcppstringutils.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"
#include "gucefAUDIO_CAudioClip.h"
#include "gucefAUDIO_CAudioGlobal.h"
#include "gucefAUDIO_CAudioCodecRegistry.h"
#include "gucefAUDIO_CIAudioCodec.h"
#include "gucefAUDIO_CAudioFxDefinition.h"
#include "gucefAUDIO_CAudioFxPlayer.h"
#include "gucefSFX_CSpecialEffectDefinition.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "AssetConverterLib_CCanonicalJson.h"

#include "assetcookerOGRECOMMON_CAudioCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CAudioCook::QualitySetting = "audioQuality";

/** How many seeds the length of an effect is taken over: random effects differ per play, the longest counts */
static const UInt32 LengthSeeds = 32;

namespace {

/** The lengths of the cooked clips, by their source path, for the length of an effect */
class CClipLengths : public AUDIO::CIAudioFxClipLoader
{
    public:

    GUCEF::map< CORE::CString, Float32 > lengths;

    CClipLengths( void ) : lengths() {}

    virtual bool LoadClip( const CORE::CString& path, AUDIO::TAudioClipPtr& clip ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return false;
    }

    virtual bool GetClipLength( const CORE::CString& path, Float32& seconds ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        GUCEF::map< CORE::CString, Float32 >::const_iterator i = lengths.find( path );
        if ( i == lengths.end() )
            return false;
        seconds = (*i).second;
        return true;
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SCookedAudioEffect::SCookedAudioEffect( void )
    : id()
    , fileName()
    , duration( 0.0f )
    , endless( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioCook::CAudioCook( const ASSETCONVERTER::CCookSettings& settings   ,
                        const CORE::CString& reportSource               ,
                        const CORE::CString& profileDir                 ,
                        COutputNames& names                             ,
                        ASSETCONVERTER::CConversionReport& report       )
    : m_settings( settings )
    , m_reportSource( reportSource )
    , m_profileDir( ASSETCONVERTER::CVfsPaths::Normalize( profileDir ) )
    , m_names( names )
    , m_report( report )
    , m_clips()
    , m_warnedNoEncoder( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioCook::~CAudioCook()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAudioCook::ToVfsPath( const CORE::CString& name ) const
{GUCEF_TRACE;

    return ASSETCONVERTER::CVfsPaths::Join( m_profileDir, COutputNames::ToOutputPath( name, m_settings.m_resourcePath ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAudioCook::CookClip( const CORE::CString& source, Float32& duration )
{GUCEF_TRACE;

    duration = 0.0f;
    const CORE::CString key = ASSETCONVERTER::CVfsPaths::Normalize( source );
    TClipMap::const_iterator found = m_clips.find( key );
    if ( found != m_clips.end() )
    {
        duration = found->second.duration;
        return found->second.fileName;
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDynamicBuffer bytes;
    if ( !vfs.LoadFile( bytes, key ) )
    {
        m_report.AddError( m_reportSource, key, "the audio file cannot be read" );
        return CORE::CString::Empty;
    }

    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( key ).Lowercase();
    const CORE::CString stem = ASSETCONVERTER::CVfsPaths::StemOf( key );

    // the audio: decoded for its length and to encode it
    AUDIO::TAudioClipPtr clip;
    bool isEmpty = false;
    {
        CORE::CDynamicBufferAccess input( &bytes, false );
        if ( !AUDIO::CAudioClip::Decode( extension, input, clip ) || clip.IsNULL() )
            clip = AUDIO::TAudioClipPtr();
        else
        if ( clip->IsEmpty() )
        {
            isEmpty = true;
            clip = AUDIO::TAudioClipPtr();
        }
    }
    if ( isEmpty )
        m_report.AddWarning( m_reportSource, key, "the audio file holds no samples: it is copied as it is" );
    else
    if ( clip.IsNULL() )
        m_report.AddWarning( m_reportSource, key, "the audio file cannot be decoded (is the codec of '" + extension + "' loaded?): it is copied as it is" );
    else
        duration = (Float32) clip->GetDurationInSeconds();

    // Ogg Vorbis when the codec writes it; a file that is Ogg already stays as it is
    CORE::CDynamicBuffer encoded;
    bool isEncoded = false;
    if ( !clip.IsNULL() && "ogg" != extension )
    {
        AUDIO::CAudioCodecRegistry::TAudioCodecPtr codec;
        if ( AUDIO::CAudioGlobal::Instance()->GetAudioCodecRegistry().TryFindCodec( "ogg", codec ) && codec != GUCEF_NULL && codec->CanEncode() )
        {
            CORE::CValueList options;
            const Float32 quality = m_settings.m_settings.GetAttributeValueOrChildValueByName( QualitySetting ).AsFloat32( 0.6f );
            options.Set( "quality", CORE::FloatToString( quality ) );
            CORE::CDynamicBufferAccess output( &encoded, false );
            isEncoded = codec->Encode( clip->GetBuffer(), output, options ) && encoded.GetDataSize() > 0;
            if ( !isEncoded )
                m_report.AddWarning( m_reportSource, key, "the audio cannot be written as Ogg Vorbis: it is copied as it is" );
        }
        else
        if ( !m_warnedNoEncoder )
        {
            m_warnedNoEncoder = true;
            m_report.AddWarning( m_reportSource, key, "the 'ogg' audio codec is not available to encode: the audio files are copied as they are" );
        }
    }

    SCookedClip cooked;
    cooked.duration = duration;
    cooked.fileName = m_names.MakeFileName( stem, isEncoded ? CORE::CString( "ogg" ) : extension, "sound" );
    const CORE::CString path = ToVfsPath( cooked.fileName );
    vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    if ( !vfs.StoreAsFile( path, isEncoded ? encoded : bytes, 0, true ) )
    {
        m_report.AddError( m_reportSource, path, "the file cannot be written" );
        return CORE::CString::Empty;
    }
    m_report.AddOutputFile( path, CORE::CString::StringVector(), m_settings.m_profile.m_name );
    m_clips[ key ] = cooked;
    return cooked.fileName;
}

/*-------------------------------------------------------------------------*/

bool
CAudioCook::CookEffects( const ASSETCONVERTER::CAssetAudioEffect::TAudioEffectVector& effects, TCookedAudioEffectVector& cooked )
{GUCEF_TRACE;

    cooked.clear();
    bool ok = true;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( size_t e=0; e<effects.size(); ++e )
    {
        SCookedAudioEffect result;
        AUDIO::CAudioFxDefinition definition = effects[ e ].definition;
        const CORE::CString name = effects[ e ].name.IsNULLOrEmpty() ? "sound" + CORE::UInt32ToString( (UInt32) e ) : effects[ e ].name;
        definition.id = m_names.MakeMaterialName( name, "audio" + CORE::UInt32ToString( (UInt32) e ), "audio:" + CORE::UInt32ToString( (UInt32) e ) );
        result.id = definition.id;

        CORE::CString::StringVector clipFiles;
        GUCEF::vector< CORE::CString > sources;
        definition.GetClips( sources );
        CClipLengths lengths;
        bool clipsOk = !sources.empty();
        GUCEF::map< CORE::CString, CORE::CString > cookedNames;
        for ( size_t c=0; c<sources.size(); ++c )
        {
            Float32 length = 0.0f;
            const CORE::CString file = CookClip( sources[ c ], length );
            if ( file.IsNULLOrEmpty() )
            {
                clipsOk = false;
                continue;
            }
            // next to the ".gupafx": the file name is the reference
            cookedNames[ sources[ c ] ] = ASSETCONVERTER::CVfsPaths::NameOf( file );
            lengths.lengths[ sources[ c ] ] = length;
            clipFiles.push_back( file );
        }
        if ( !clipsOk )
        {
            m_report.AddError( m_reportSource, name, "an audio file of the audio effect could not be cooked: no .gupafx" );
            ok = false;
            cooked.push_back( result );
            continue;
        }

        // the length of the effect, over the graph, before the clips are renamed
        {
            CORE::CTSharedPtr< AUDIO::CAudioFxDefinition, MT::CMutex > copy( GUCEF_NEW AUDIO::CAudioFxDefinition( definition ) );
            AUDIO::CAudioFxPlayer measure;
            const Float32 length = measure.GetLongestLength( AUDIO::TAudioFxDefinitionPtr( copy ), LengthSeeds, &lengths );
            result.endless = length < 0.0f;
            result.duration = result.endless ? 0.0f : length;
        }
        // through placeholders: a cooked name may be the source name of another clip
        UInt32 placeholder = 0;
        for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator n = cookedNames.begin(); n != cookedNames.end(); ++n, ++placeholder )
            definition.ReplaceClip( (*n).first, CORE::CString( "\x01" ) + CORE::UInt32ToString( placeholder ) );
        placeholder = 0;
        for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator n = cookedNames.begin(); n != cookedNames.end(); ++n, ++placeholder )
            definition.ReplaceClip( CORE::CString( "\x01" ) + CORE::UInt32ToString( placeholder ), (*n).second );

        CORE::CString problem;
        CORE::CDataNode document;
        const CORE::CString fileName = m_names.MakeFileName( name, "gupafx", "audio" );
        if ( !definition.Validate( problem ) || !definition.Serialize( document, CORE::CDataNodeSerializableSettings() ) )
        {
            m_report.AddError( m_reportSource, fileName, "the audio effect cannot be made: " + problem );
            ok = false;
        }
        else
        {
            const CORE::CString path = ToVfsPath( fileName );
            vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
            if ( ASSETCONVERTER::CCanonicalJson::Store( path, document ) )
            {
                CORE::CString::StringVector references;
                for ( size_t c=0; c<clipFiles.size(); ++c )
                    references.push_back( ToVfsPath( clipFiles[ c ] ) );
                m_report.AddOutputFile( path, references, m_settings.m_profile.m_name );
                result.fileName = fileName;
            }
            else
            {
                m_report.AddError( m_reportSource, fileName, "the audio effect cannot be written" );
                ok = false;
            }
        }
        cooked.push_back( result );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CAudioCook::CookSpecialEffect( const CORE::CString& name                                                    ,
                               const ASSETCONVERTER::CAssetSoundEmitter::TSoundEmitterVector& emitters      ,
                               const TCookedAudioEffectVector& cooked                                       ,
                               const CORE::CString& visualEffectId                                          ,
                               const CORE::CString& visualEffectFile                                        ,
                               Float32 visualDuration                                                       ,
                               const CORE::CString::StringVector& systemLayers                              ,
                               CORE::CString& specialEffectFile                                             )
{GUCEF_TRACE;

    specialEffectFile = CORE::CString::Empty;
    SFX::CSpecialEffectDefinition effect;
    CORE::CString::StringVector references;
    bool endless = false;
    Float32 length = 0.0f;

    if ( !visualEffectId.IsNULLOrEmpty() )
    {
        SFX::SSpecialEffectPart part;
        part.name = "visual";
        part.kind = SFX::SPECIALEFFECTPART_VFX;
        part.effect = visualEffectId;
        effect.parts.push_back( part );
        if ( !visualEffectFile.IsNULLOrEmpty() )
            references.push_back( ToVfsPath( visualEffectFile ) );
        if ( visualDuration > 0.0f )
            length = visualDuration;
        else
            endless = true;
    }

    CORE::CString::StringVector used;
    for ( size_t e=0; e<emitters.size(); ++e )
    {
        const ASSETCONVERTER::CAssetSoundEmitter& emitter = emitters[ e ];
        if ( (size_t) emitter.audioEffect >= cooked.size() || cooked[ emitter.audioEffect ].fileName.IsNULLOrEmpty() )
        {
            m_report.AddSkipped( m_reportSource, emitter.name, "the sound emitter plays an audio effect that was not cooked" );
            continue;
        }
        const SCookedAudioEffect& played = cooked[ emitter.audioEffect ];
        SFX::SSpecialEffectPart part;
        const CORE::CString baseName = emitter.name.IsNULLOrEmpty() ? CORE::CString( "sound" ) : emitter.name;
        part.name = baseName;
        for ( UInt32 suffix=2; effect.FindPart( part.name ) != GUCEF_NULL; ++suffix )
            part.name = baseName + "_" + CORE::UInt32ToString( suffix );
        part.kind = SFX::SPECIALEFFECTPART_AFX;
        part.effect = played.id;
        part.startTime = emitter.startTime < 0.0f ? 0.0f : emitter.startTime;
        part.attach = SFX::EFFECTATTACH_SOCKET;
        part.volume = emitter.volume;
        part.pitch = emitter.pitch;
        part.follow = emitter.follow;
        part.clipStart = emitter.clipStart < 0.0f ? 0.0f : emitter.clipStart;
        part.volumeOverTime = emitter.volumeOverTime;
        part.pitchOverTime = emitter.pitchOverTime;
        part.volumeAfterStop = emitter.volumeAfterStop;
        part.overrideAttenuation = emitter.overrideAttenuation;
        part.attenuation = emitter.attenuation;
        part.overrideConcurrency = emitter.overrideConcurrency;
        part.maxInstances = emitter.maxInstances;
        part.resolution = emitter.resolution;

        // a sound of a particle system plays with the layer of that system: at it, or with its particles
        const CORE::CString layer = emitter.particleSystem >= 0 && (size_t) emitter.particleSystem < systemLayers.size() ? systemLayers[ (size_t) emitter.particleSystem ] : CORE::CString::Empty;
        if ( !layer.IsNULLOrEmpty() )
        {
            part.vfxPart = "visual";
            part.layer = layer;
            switch ( emitter.trigger )
            {
                case ASSETCONVERTER::SOUNDEMITTERTRIGGER_PER_PARTICLE:
                    part.trigger = SFX::SPECIALEFFECTTRIGGER_PER_PARTICLE;
                    part.maxPlaysPerUpdate = emitter.maxPlaysPerUpdate;
                    break;
                case ASSETCONVERTER::SOUNDEMITTERTRIGGER_PERSISTENT:
                    part.trigger = SFX::SPECIALEFFECTTRIGGER_PERSISTENT;
                    part.volumeOverAge = emitter.volumeOverAge;
                    part.pitchOverAge = emitter.pitchOverAge;
                    break;
                default:
                    part.trigger = SFX::SPECIALEFFECTTRIGGER_START;
                    break;
            }
        }
        else
        if ( ASSETCONVERTER::SOUNDEMITTERTRIGGER_START != emitter.trigger )
            m_report.AddApproximation( m_reportSource, emitter.name, "the sound plays for the particles of a system that is no layer of the visual effect: it plays once per start" );
        effect.parts.push_back( part );
        references.push_back( ToVfsPath( played.fileName ) );

        // the length: a sound of the particles can start until the visual effect ends
        const Float32 lastStart = SFX::SPECIALEFFECTTRIGGER_START == part.trigger ? part.startTime : ( visualDuration > 0.0f ? visualDuration : 0.0f );
        if ( played.endless || ( SFX::SPECIALEFFECTTRIGGER_START != part.trigger && visualDuration <= 0.0f ) )
            endless = true;
        else
        if ( lastStart + played.duration > length )
            length = lastStart + played.duration;
    }

    if ( effect.parts.empty() )
        return false;
    // a visual effect that plays until stopped makes the whole one so; looping needs a length, so it stays off
    effect.duration = endless ? 0.0f : length;
    effect.looping = false;
    effect.id = m_names.MakeMaterialName( "special", "special", "special" );

    CORE::CString problem;
    CORE::CDataNode document;
    const CORE::CString fileName = m_names.MakeFileName( name, "gupsfx", "asset.special" );
    if ( !effect.Validate( problem ) || !effect.Serialize( document, CORE::CDataNodeSerializableSettings() ) )
    {
        m_report.AddError( m_reportSource, fileName, "the special effect cannot be made: " + problem );
        return false;
    }
    const CORE::CString path = ToVfsPath( fileName );
    VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
    if ( !ASSETCONVERTER::CCanonicalJson::Store( path, document ) )
    {
        m_report.AddError( m_reportSource, fileName, "the special effect cannot be written" );
        return false;
    }
    m_report.AddOutputFile( path, references, m_settings.m_profile.m_name );
    specialEffectFile = fileName;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
