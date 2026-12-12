/*
 *  gucefAUDIO: GUCEF module providing audio playback and processing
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_AUDIO_CAUDIOENGINE_H
#include "gucefAUDIO_CAudioEngine.h"
#define GUCEF_AUDIO_CAUDIOENGINE_H
#endif /* GUCEF_AUDIO_CAUDIOENGINE_H ? */

#include "gucefAUDIO_CAudioFxPlayer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUDIO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const DataStoreCodecType = "json";

/*-------------------------------------------------------------------------*/

bool
LookupJsonCodec( CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{GUCEF_TRACE;

    if ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( DataStoreCodecType, codec, false ) && !codec.IsNULL() )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: No data store codec for \"" << DataStoreCodecType << "\" is registered" );
    return false;
}

/*-------------------------------------------------------------------------*/

/** The first node of the tree, the given one included, that has the format member with this value */
const CORE::CDataNode*
FindDocumentNode( const CORE::CDataNode& node, const CString& format )
{GUCEF_TRACE;

    if ( node.GetAttributeValueOrChildValueByName( "format" ).AsString( CString::Empty, true ) == format )
        return &node;

    CORE::CDataNode::const_iterator i = node.ConstBegin();
    while ( i != node.ConstEnd() )
    {
        const CORE::CDataNode* found = FindDocumentNode( *(*i), format );
        if ( GUCEF_NULL != found )
            return found;
        ++i;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
IsEnded( const TAudioVoicePtr& voice )
{GUCEF_TRACE;

    return voice.IsNULL() || AUDIOVOICESTATE_ENDED == voice->GetState();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CIAudioFxClipLoader                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CIAudioFxClipLoader::~CIAudioFxClipLoader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CAudioFxFileClipLoader                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAudioFxFileClipLoader::LoadClip( const CString& path, TAudioClipPtr& clip )
{GUCEF_TRACE;

    CString codecType = CORE::ExtractFileExtention( path ).Lowercase();
    if ( codecType.Length() > 0 && '.' == codecType.C_String()[ 0 ] )
        codecType = codecType.CutChars( 1, true );
    if ( codecType.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxFileClipLoader: The file " << path << " has no extension to pick a codec by" );
        return false;
    }

    CORE::CFileAccess file( path, "rb" );
    if ( !file.IsValid() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxFileClipLoader: The file " << path << " cannot be opened" );
        return false;
    }
    TAudioClipPtr decoded;
    if ( !CAudioClip::Decode( codecType, file, decoded, CORE::CValueList(), path ) || decoded.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxFileClipLoader: The file " << path << " cannot be decoded as \"" << codecType << "\"" );
        return false;
    }
    clip = decoded;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CAudioFxPlayer                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAudioFxPlayer::SPlayParams::SPlayParams( void )
    : startAge( 0.0f )
    , seed( 0 )
    , volume( 1.0f )
    , pitch( 1.0f )
    , hasPosition( false )
    , position( 0.0f, 0.0f, 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioFxPlayer::SStats::SStats( void )
    : plays( 0 )
    , voices( 0 )
    , refused( 0 )
    , stolen( 0 )
    , failedClips( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioFxPlayer::CAudioFxPlayer( void )
    : m_engine( GUCEF_NULL )
    , m_loader( GUCEF_NULL )
    , m_fileLoader()
    , m_bus( GUCEF_NULL )
    , m_plays()
    , m_clips()
    , m_failedClips()
    , m_nextHandle( 1 )
    , m_nextOrder( 0 )
    , m_muted( false )
    , m_stats()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioFxPlayer::~CAudioFxPlayer()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::Initialize( CAudioEngine* engine, CIAudioFxClipLoader* loader, CAudioBus* bus )
{GUCEF_TRACE;

    if ( GUCEF_NULL == engine )
        return false;

    Shutdown();
    m_engine = engine;
    m_loader = GUCEF_NULL != loader ? loader : &m_fileLoader;
    m_bus = bus;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::Shutdown( void )
{GUCEF_TRACE;

    StopAll();
    m_engine = GUCEF_NULL;
    m_loader = GUCEF_NULL;
    m_bus = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::IsInitialized( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_engine;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::GetClip( const CString& path, TAudioClipPtr& clip )
{GUCEF_TRACE;

    TClipMap::const_iterator i = m_clips.find( path );
    if ( i != m_clips.end() )
    {
        clip = (*i).second;
        return true;
    }
    if ( m_failedClips.find( path ) != m_failedClips.end() || GUCEF_NULL == m_loader )
        return false;

    TAudioClipPtr loaded;
    if ( !m_loader->LoadClip( path, loaded ) || loaded.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxPlayer: The clip " << path << " cannot be loaded" );
        m_failedClips.insert( path );
        return false;
    }
    m_clips[ path ] = loaded;
    clip = loaded;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::StartVariation( SPlay& play, UInt32 variation, Float32 offsetSeconds, UInt32 loopCount )
{GUCEF_TRACE;

    const SAudioFxVariation& source = play.definition->variations[ variation ];
    TAudioClipPtr clip;
    if ( !GetClip( source.clip, clip ) )
        return false;

    const UInt64 length = clip->GetFrameCount();
    if ( 0 == length )
        return true;

    // the repeats that are over at the start age are not played, and the first one starts part way in
    UInt64 frame = 0;
    UInt32 plays = loopCount;
    if ( offsetSeconds > 0.0f )
    {
        frame = (UInt64) ( (Float64) offsetSeconds * (Float64) clip->GetFormat().GetSampleRate() );
        if ( 1 == loopCount )
        {
            if ( frame >= length )
                return true;
        }
        else
        {
            const UInt64 pass = frame / length;
            if ( 0 != loopCount && pass >= loopCount )
                return true;
            frame %= length;
            if ( 0 != loopCount )
                plays = loopCount - (UInt32) pass;
        }
    }

    TAudioSourcePtr audioSource = clip->CreateSource();
    if ( audioSource.IsNULL() )
        return false;
    if ( frame > 0 )
        audioSource->SeekToFrame( frame );

    TAudioVoicePtr voice = m_engine->CreateVoice( audioSource, m_bus );
    if ( voice.IsNULL() )
        return false;

    voice->SetVolume( m_muted ? 0.0f : play.volume * source.volume );
    voice->SetPlaybackRate( play.pitch * source.pitch );
    voice->SetLoopCount( plays );
    if ( !play.emitter.IsNULL() )
        voice->SetEmitter( play.emitter );

    m_engine->Start( voice );
    play.voices.push_back( voice );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::StartDue( SPlay& play )
{GUCEF_TRACE;

    const CAudioFxDefinition& definition = *play.definition;
    const UInt32 count = (UInt32) definition.variations.size();

    if ( play.started )
    {
        // the next sound of a sequence, once the one before it ended
        if ( AUDIOFXPLAYMODE_SEQUENCE != definition.playMode )
            return;
        for ( UInt32 attempt=0; attempt<2; ++attempt )
        {
            while ( play.nextInSequence < count )
            {
                const size_t before = play.voices.size();
                StartVariation( play, play.nextInSequence, 0.0f, 1 );
                ++play.nextInSequence;
                if ( play.voices.size() > before )
                    return;
            }
            ++play.loopsDone;
            if ( 0 != definition.loopCount && play.loopsDone >= definition.loopCount )
                return;
            play.nextInSequence = 0;
        }
        return;
    }

    play.started = true;
    const Float32 offset = play.age > definition.delay ? play.age - definition.delay : 0.0f;

    switch ( definition.playMode )
    {
        case AUDIOFXPLAYMODE_RANDOM:
        {
            if ( play.variation >= 0 )
                StartVariation( play, (UInt32) play.variation, offset, definition.loopCount );
            break;
        }
        case AUDIOFXPLAYMODE_ALL:
        {
            for ( UInt32 i=0; i<count; ++i )
                StartVariation( play, i, offset, definition.loopCount );
            break;
        }
        case AUDIOFXPLAYMODE_SEQUENCE:
        {
            GUCEF::vector< Float64 > lengths( count, 0.0 );
            Float64 total = 0.0;
            for ( UInt32 i=0; i<count; ++i )
            {
                TAudioClipPtr clip;
                if ( GetClip( definition.variations[ i ].clip, clip ) )
                {
                    lengths[ i ] = clip->GetDurationInSeconds();
                    total += lengths[ i ];
                }
            }
            play.nextInSequence = count;
            if ( total <= 0.0 )
                break;

            UInt32 pass = 0;
            Float64 remainder = offset;
            if ( offset > 0.0f )
            {
                pass = (UInt32) floor( (Float64) offset / total );
                remainder = (Float64) offset - (Float64) pass * total;
            }
            play.loopsDone = pass;
            if ( 0 != definition.loopCount && pass >= definition.loopCount )
                break;

            UInt32 k = 0;
            while ( k < count && ( lengths[ k ] <= 0.0 || remainder >= lengths[ k ] ) )
            {
                remainder -= lengths[ k ];
                ++k;
            }
            if ( k < count )
            {
                StartVariation( play, k, (Float32) ( remainder > 0.0 ? remainder : 0.0 ), 1 );
                play.nextInSequence = k + 1;
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::StopPlay( SPlay& play )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_engine )
    {
        for ( size_t i=0; i<play.voices.size(); ++i )
            if ( !IsEnded( play.voices[ i ] ) )
                m_engine->Stop( play.voices[ i ] );
    }
    play.voices.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CAudioFxPlayer::CountPlaysOf( const CAudioFxDefinition* definition, THandle& oldest ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    UInt64 oldestOrder = 0;
    oldest = 0;
    TPlayMap::const_iterator i = m_plays.begin();
    while ( i != m_plays.end() )
    {
        const SPlay& play = (*i).second;
        if ( play.definition.GetPointerAlways() == definition || play.definition->id == definition->id )
        {
            if ( 0 == count || play.order < oldestOrder )
            {
                oldestOrder = play.order;
                oldest = (*i).first;
            }
            ++count;
        }
        ++i;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

CAudioFxPlayer::THandle
CAudioFxPlayer::Play( const TAudioFxDefinitionPtr& definition, const SPlayParams& params )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_engine || definition.IsNULL() )
        return 0;

    CString problem;
    if ( !definition->Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxPlayer: Not played, invalid " << problem );
        return 0;
    }

    // the clips the play needs are loaded first: a play without sound is no play, and does not steal one
    const UInt32 count = (UInt32) definition->variations.size();
    const Int32 picked = AUDIOFXPLAYMODE_RANDOM == definition->playMode ? definition->PickVariation( params.seed ) : -1;
    bool anyClip = false;
    TAudioClipPtr clip;
    if ( AUDIOFXPLAYMODE_RANDOM == definition->playMode )
    {
        anyClip = picked >= 0 && GetClip( definition->variations[ picked ].clip, clip );
    }
    else
    {
        for ( UInt32 i=0; i<count; ++i )
            if ( GetClip( definition->variations[ i ].clip, clip ) )
                anyClip = true;
    }
    if ( !anyClip )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxPlayer: Not played, no clip of audio effect \"" << definition->id << "\" could be loaded" );
        return 0;
    }

    if ( definition->maxInstances > 0 )
    {
        THandle oldest = 0;
        if ( CountPlaysOf( definition.GetPointerAlways(), oldest ) >= definition->maxInstances )
        {
            if ( !definition->stealOldest || 0 == oldest )
            {
                ++m_stats.refused;
                return 0;
            }
            TPlayMap::iterator victim = m_plays.find( oldest );
            if ( victim != m_plays.end() )
            {
                StopPlay( (*victim).second );
                m_plays.erase( victim );
                ++m_stats.stolen;
            }
        }
    }

    SPlay play;
    play.definition = definition;
    play.params = params;
    play.age = params.startAge > 0.0f ? params.startAge : 0.0f;
    play.variation = picked;
    play.nextInSequence = 0;
    play.loopsDone = 0;
    play.started = false;
    play.order = m_nextOrder;
    ++m_nextOrder;

    Float32 volume = 1.0f;
    Float32 pitch = 1.0f;
    definition->PickVolumeAndPitch( params.seed, volume, pitch );
    play.volume = volume * params.volume;
    play.pitch = pitch * params.pitch;

    if ( definition->spatial && params.hasPosition )
    {
        play.emitter = m_engine->CreateEmitter();
        if ( !play.emitter.IsNULL() )
        {
            play.emitter->SetMode( AUDIOSPATIAL_3D );
            play.emitter->SetAttenuation( definition->attenuation );
            play.emitter->SetPosition( params.position );
        }
    }

    const THandle handle = m_nextHandle;
    ++m_nextHandle;
    SPlay& stored = m_plays[ handle ] = play;
    if ( stored.age >= definition->delay )
        StartDue( stored );
    return handle;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::SetPosition( THandle handle, const TPoint3& position )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() || (*i).second.emitter.IsNULL() )
        return false;
    (*i).second.params.position = position;
    return (*i).second.emitter->SetPosition( position );
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::Stop( THandle handle )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return false;
    StopPlay( (*i).second );
    m_plays.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::StopAll( void )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.begin();
    while ( i != m_plays.end() )
    {
        StopPlay( (*i).second );
        ++i;
    }
    m_plays.clear();
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::SetMuted( bool muted )
{GUCEF_TRACE;

    m_muted = muted;
    TPlayMap::iterator i = m_plays.begin();
    while ( i != m_plays.end() )
    {
        SPlay& play = (*i).second;
        const CAudioFxDefinition& definition = *play.definition;
        UInt32 allIndex = 0;
        for ( size_t v=0; v<play.voices.size(); ++v )
        {
            // the variation a voice plays follows from the mode: the picked one, the one of the sequence now, or the n-th loaded one
            Int32 variation = 0;
            if ( AUDIOFXPLAYMODE_RANDOM == definition.playMode )
            {
                variation = play.variation;
            }
            else if ( AUDIOFXPLAYMODE_SEQUENCE == definition.playMode )
            {
                variation = play.nextInSequence > 0 ? (Int32) play.nextInSequence - 1 : 0;
            }
            else
            {
                while ( allIndex < definition.variations.size() && m_failedClips.find( definition.variations[ allIndex ].clip ) != m_failedClips.end() )
                    ++allIndex;
                variation = (Int32) allIndex;
                ++allIndex;
            }
            if ( variation < 0 || variation >= (Int32) definition.variations.size() )
                variation = 0;
            if ( !IsEnded( play.voices[ v ] ) )
                play.voices[ v ]->SetVolume( m_muted ? 0.0f : play.volume * definition.variations[ variation ].volume );
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::IsMuted( void ) const
{GUCEF_TRACE;

    return m_muted;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( deltaSeconds < 0.0f )
        deltaSeconds = 0.0f;

    TPlayMap::iterator i = m_plays.begin();
    while ( i != m_plays.end() )
    {
        SPlay& play = (*i).second;
        play.age += deltaSeconds;

        if ( !play.started )
        {
            if ( play.age >= play.definition->delay )
                StartDue( play );
            ++i;
            continue;
        }

        size_t kept = 0;
        for ( size_t v=0; v<play.voices.size(); ++v )
        {
            if ( !IsEnded( play.voices[ v ] ) )
            {
                if ( kept != v )
                    play.voices[ kept ] = play.voices[ v ];
                ++kept;
            }
        }
        play.voices.resize( kept );

        if ( play.voices.empty() && AUDIOFXPLAYMODE_SEQUENCE == play.definition->playMode )
            StartDue( play );

        if ( play.voices.empty() )
        {
            TPlayMap::iterator done = i;
            ++i;
            m_plays.erase( done );
            continue;
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxPlayer::IsPlaying( THandle handle ) const
{GUCEF_TRACE;

    return m_plays.find( handle ) != m_plays.end();
}

/*-------------------------------------------------------------------------*/

Float32
CAudioFxPlayer::GetAge( THandle handle ) const
{GUCEF_TRACE;

    TPlayMap::const_iterator i = m_plays.find( handle );
    return i == m_plays.end() ? -1.0f : (*i).second.age;
}

/*-------------------------------------------------------------------------*/

Int32
CAudioFxPlayer::GetVariation( THandle handle ) const
{GUCEF_TRACE;

    TPlayMap::const_iterator i = m_plays.find( handle );
    if ( i == m_plays.end() || AUDIOFXPLAYMODE_RANDOM != (*i).second.definition->playMode )
        return -1;
    return (*i).second.variation;
}

/*-------------------------------------------------------------------------*/

UInt32
CAudioFxPlayer::GetVoices( THandle handle, GUCEF::vector< TAudioVoicePtr >& voices ) const
{GUCEF_TRACE;

    voices.clear();
    TPlayMap::const_iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return 0;
    voices = (*i).second.voices;
    return (UInt32) voices.size();
}

/*-------------------------------------------------------------------------*/

CAudioFxPlayer::SStats
CAudioFxPlayer::GetStats( void ) const
{GUCEF_TRACE;

    SStats stats = m_stats;
    stats.plays = (UInt32) m_plays.size();
    stats.voices = 0;
    TPlayMap::const_iterator i = m_plays.begin();
    while ( i != m_plays.end() )
    {
        stats.voices += (UInt32) (*i).second.voices.size();
        ++i;
    }
    stats.failedClips = (UInt32) m_failedClips.size();
    return stats;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxPlayer::ClearClipCache( void )
{GUCEF_TRACE;

    m_clips.clear();
    m_failedClips.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CAudioFxLibrary                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

CAudioFxLibrary::CAudioFxLibrary( void )
    : m_definitions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioFxLibrary::~CAudioFxLibrary()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::Add( const CAudioFxDefinition& definition, bool* replaced )
{GUCEF_TRACE;

    if ( GUCEF_NULL != replaced )
        *replaced = false;

    CString problem;
    if ( !definition.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: Not added, invalid " << problem );
        return false;
    }

    // the shared pointer of a const type is made from one of the plain type
    CORE::CTSharedPtr< CAudioFxDefinition, MT::CMutex > copy( GUCEF_NEW CAudioFxDefinition( definition ) );
    if ( GUCEF_NULL != replaced )
        *replaced = Contains( definition.id );
    m_definitions[ definition.id ] = TAudioFxDefinitionPtr( copy );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::Remove( const CString& id )
{GUCEF_TRACE;

    TDefinitionMap::iterator i = m_definitions.find( id );
    if ( i == m_definitions.end() )
        return false;
    m_definitions.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxLibrary::Clear( void )
{GUCEF_TRACE;

    m_definitions.clear();
}

/*-------------------------------------------------------------------------*/

TAudioFxDefinitionPtr
CAudioFxLibrary::Find( const CString& id ) const
{GUCEF_TRACE;

    TDefinitionMap::const_iterator i = m_definitions.find( id );
    if ( i == m_definitions.end() )
        return TAudioFxDefinitionPtr();
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::Contains( const CString& id ) const
{GUCEF_TRACE;

    return m_definitions.find( id ) != m_definitions.end();
}

/*-------------------------------------------------------------------------*/

void
CAudioFxLibrary::GetIds( TStringVector& ids ) const
{GUCEF_TRACE;

    ids.clear();
    TDefinitionMap::const_iterator i = m_definitions.begin();
    while ( i != m_definitions.end() )
    {
        ids.push_back( (*i).first );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::LoadFile( const CString& path, bool* replaced )
{GUCEF_TRACE;

    if ( GUCEF_NULL != replaced )
        *replaced = false;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;

    CORE::CDataNode tree;
    {
        CORE::CFileAccess file( path, "rb" );
        if ( !file.IsValid() || !codec->BuildDataTree( &tree, &file ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: The file " << path << " cannot be read as " << DataStoreCodecType );
            return false;
        }
    }

    CAudioFxDefinition definition;
    if ( !ReadDefinition( tree, definition ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: The file " << path << " is no valid audio effect definition" );
        return false;
    }
    ResolveClips( definition, CORE::StripFilename( path ) );

    bool existed = false;
    if ( !Add( definition, &existed ) )
        return false;
    if ( GUCEF_NULL != replaced )
        *replaced = existed;
    if ( existed )
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "AudioFxLibrary: The file " << path << " replaced the audio effect \"" << definition.id << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::ReadDefinition( const CORE::CDataNode& document, CAudioFxDefinition& definition )
{GUCEF_TRACE;

    const CORE::CDataNode* node = FindDocumentNode( document, CString( CAudioFxDefinition::FormatName ) );
    if ( GUCEF_NULL == node )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: The data is no audio effect definition, no member \"format\" with value \"" << CAudioFxDefinition::FormatName << "\"" );
        return false;
    }

    CAudioFxDefinition parsed;
    CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( *node, settings ) )
        return false;
    definition = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::ReadDefinitionFromJson( const CString& json, CAudioFxDefinition& definition )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;

    CORE::CDataNode tree;
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( json.ByteSize() - 1, json.C_String() );
    CORE::CDynamicBufferAccess access( buffer );
    if ( !codec->BuildDataTree( &tree, &access ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AudioFxLibrary: The text is not valid JSON" );
        return false;
    }
    return ReadDefinition( tree, definition );
}

/*-------------------------------------------------------------------------*/

bool
CAudioFxLibrary::WriteDefinitionToJson( const CAudioFxDefinition& definition, CString& json )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;

    CORE::CDataNode document( "audiofx", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    if ( !definition.Serialize( document, settings ) )
        return false;

    CORE::CDynamicBuffer buffer;
    {
        CORE::CDynamicBufferAccess access( &buffer, false );
        if ( !codec->StoreDataTree( &document, &access ) )
            return false;
    }

    UInt32 size = buffer.GetDataSize();
    const char* data = static_cast< const char* >( buffer.GetConstBufferPtr() );
    while ( size > 0 && '\0' == data[ size-1 ] )
        --size;
    json = CString( data, size );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioFxLibrary::ResolveClips( CAudioFxDefinition& definition, const CString& folder )
{GUCEF_TRACE;

    if ( folder.IsNULLOrEmpty() )
        return;

    for ( size_t i=0; i<definition.variations.size(); ++i )
    {
        CString& clip = definition.variations[ i ].clip;
        if ( !clip.IsNULLOrEmpty() && !CORE::IsAbsolutePath( clip ) )
            clip = CORE::CombinePath( folder, clip );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
