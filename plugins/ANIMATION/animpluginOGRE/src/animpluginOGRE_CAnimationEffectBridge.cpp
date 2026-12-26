/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H
#include "gucefANIMATION_CAnimationEventBuffer.h"
#define GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H
#endif /* GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONNAMETABLE_H
#include "gucefANIMATION_CAnimationNameTable.h"
#define GUCEF_ANIMATION_CANIMATIONNAMETABLE_H
#endif /* GUCEF_ANIMATION_CANIMATIONNAMETABLE_H ? */

#ifndef GUCEF_SFX_CEFFECTDEFINITION_H
#include "gucefSFX_CEffectDefinition.h"
#define GUCEF_SFX_CEFFECTDEFINITION_H
#endif /* GUCEF_SFX_CEFFECTDEFINITION_H ? */

#ifndef GUCEF_SFX_CEFFECTLIBRARY_H
#include "gucefSFX_CEffectLibrary.h"
#define GUCEF_SFX_CEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CEFFECTLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTLINE_H
#include "pluginglueOGRE_CEffectLine.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTLINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTLINE_H ? */

#include "animpluginOGRE_CAnimationEffectBridge.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CAnimationEffectBridge::PlayEventName = "fx.play";
const char* const CAnimationEffectBridge::StopEventName = "fx.stop";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The name table ids of the event names; ids of a name never change while the module is loaded */
UInt32 g_playEventId = ANIMATION::CAnimationNameTable::InvalidId;
UInt32 g_stopEventId = ANIMATION::CAnimationNameTable::InvalidId;

void
ResolveEventIds( void )
{GUCEF_TRACE;

    if ( ANIMATION::CAnimationNameTable::InvalidId != g_playEventId && ANIMATION::CAnimationNameTable::InvalidId != g_stopEventId )
        return;
    ANIMATION::CAnimationNameTable& names = ANIMATION::CAnimationGlobal::Instance()->GetNameTable();
    g_playEventId = names.GetOrAddId( CAnimationEffectBridge::PlayEventName );
    g_stopEventId = names.GetOrAddId( CAnimationEffectBridge::StopEventName );
}

/*-------------------------------------------------------------------------*/

/** The age of an event's effect at a clip time; across the loop point of a looping clip the event was in the cycle before */
Float32
AgeAt( const ANIMATION::CAnimationClip* clip, Float32 eventTime, Float32 clipTime )
{GUCEF_TRACE;

    Float32 age = clipTime - eventTime;
    if ( age < 0.0f && GUCEF_NULL != clip && clip->GetInfo().loop && clip->GetInfo().duration > 0.0f )
        age += clip->GetInfo().duration;
    return age > 0.0f ? age : 0.0f;
}

}   /* namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationEffectBridge::CAnimationEffectBridge( void )
    : m_player( GUCEF_NULL )
    , m_target( 0 )
    , m_minimumWeight( 0.5f )
    , m_slots()
    , m_started()
{GUCEF_TRACE;

    ResolveEventIds();
    m_started.reserve( 32 );
}

/*-------------------------------------------------------------------------*/

CAnimationEffectBridge::~CAnimationEffectBridge()
{GUCEF_TRACE;

    // the effects belong to the player; the bridge only forgets them
}

/*-------------------------------------------------------------------------*/

void
CAnimationEffectBridge::SetPlayer( PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CEffectPlayer* player )
{GUCEF_TRACE;

    // the effects stay with the player they were started on, which may be gone already: they are only forgotten
    if ( player == m_player )
        return;
    m_started.clear();
    m_slots.clear();
    m_player = player;
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CEffectPlayer*
CAnimationEffectBridge::GetPlayer( void ) const
{GUCEF_TRACE;

    return m_player;
}

/*-------------------------------------------------------------------------*/

void
CAnimationEffectBridge::SetTarget( PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectTargetId target )
{GUCEF_TRACE;

    // the effects stay on the target they were started on (ReleaseTarget() stops them): they are only forgotten
    if ( target == m_target )
        return;
    m_started.clear();
    m_slots.clear();
    m_target = target;
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectTargetId
CAnimationEffectBridge::GetTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

void
CAnimationEffectBridge::SetMinimumWeight( Float32 weight )
{GUCEF_TRACE;

    m_minimumWeight = weight;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationEffectBridge::ParsePayload( const CORE::CString& payload, CORE::CString& effectId, CORE::CString& socket )
{GUCEF_TRACE;

    const Int32 at = payload.HasChar( '@' );
    if ( at < 0 )
    {
        effectId = payload;
        socket = CORE::CString::Empty;
    }
    else
    {
        effectId = payload.SubstrFromRange( 0, (UInt32) at );
        socket = payload.SubstrFromRange( (UInt32) at + 1, payload.Length() );
    }
    return !effectId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationEffectBridge::MakeSeed( const CORE::CString& clipName, UInt32 eventIndex )
{GUCEF_TRACE;

    // FNV-1a over the bytes of the name and of the index, then a final mix
    UInt32 hash = 2166136261u;
    const char* bytes = clipName.C_String();
    const UInt32 byteCount = GUCEF_NULL != bytes ? clipName.ByteSize() : 0;
    for ( UInt32 i=0; i+1<byteCount; ++i )
    {
        hash ^= (UInt8) bytes[ i ];
        hash *= 16777619u;
    }
    for ( UInt32 i=0; i<4; ++i )
    {
        hash ^= ( eventIndex >> ( 8 * i ) ) & 0xFFu;
        hash *= 16777619u;
    }
    hash ^= hash >> 16;
    hash *= 0x7FEB352Du;
    hash ^= hash >> 15;
    hash *= 0x846CA68Bu;
    hash ^= hash >> 16;
    // 0 asks the player for its default seed
    return 0 != hash ? hash : 1u;
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectHandle
CAnimationEffectBridge::PlayFromPayload( const CORE::CString& payload, Int32 source, Int32 slot, Float32 startAge, UInt32 seed )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_player )
        return 0;
    CORE::CString effectId;
    CORE::CString socket;
    if ( !ParsePayload( payload, effectId, socket ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CAnimationEffectBridge: the \"" << PlayEventName << "\" event payload \"" << payload << "\" names no effect" );
        return 0;
    }

    // a play into a slot replaces what the slot plays
    if ( 0 != slot )
        StopSlot( source, slot, false );

    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::CEffectPlayer::SPlayParams params;
    params.startAge = startAge > 0.0f ? startAge : 0.0f;
    params.seed = seed;
    params.socketOverride = socket.IsNULLOrEmpty() ? GUCEF_NULL : socket.C_String();
    // an event whose effect is unknown, or found long after it ended, starts nothing: the library says so before Play()
    const SFX::CEffectLibrary* library = m_player->GetLibrary();
    if ( GUCEF_NULL != library && params.startAge > 0.0f )
    {
        const SFX::TEffectDefinitionPtr definition = library->Find( effectId );
        if ( definition.IsNULL() )
            return 0;
        // GetLength() excludes the particle tail: allow the longest particle lifetime the stepping supports past it
        if ( !definition->m_looping && definition->m_duration > 0.0f &&
             params.startAge >= definition->GetLength() + PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectParticleStepping::MaxLengthInSeconds )
            return 0;
    }

    // an effect played past its duration has faded and ended like in continuous play: then it is not playing
    PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE::TEffectHandle handle = m_player->Play( effectId, m_target, params );
    if ( 0 == handle || !m_player->IsPlaying( handle ) )
        return 0;

    if ( 0 != slot )
        m_slots[ TSlotKey( source, slot ) ] = handle;
    m_started.push_back( handle );
    return handle;
}

/*-------------------------------------------------------------------------*/

void
CAnimationEffectBridge::StopSlot( Int32 source, Int32 slot, bool immediate )
{GUCEF_TRACE;

    TSlotMap::iterator i = m_slots.find( TSlotKey( source, slot ) );
    if ( i == m_slots.end() )
        return;
    if ( GUCEF_NULL != m_player )
        m_player->Stop( (*i).second, immediate );
    m_slots.erase( i );
}

/*-------------------------------------------------------------------------*/

void
CAnimationEffectBridge::Prune( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_player )
    {
        m_started.clear();
        m_slots.clear();
        return;
    }

    size_t kept = 0;
    for ( size_t i=0; i<m_started.size(); ++i )
    {
        if ( m_player->IsPlaying( m_started[ i ] ) )
            m_started[ kept++ ] = m_started[ i ];
    }
    m_started.resize( kept );

    TSlotMap::iterator s = m_slots.begin();
    while ( s != m_slots.end() )
    {
        if ( m_player->IsPlaying( (*s).second ) )
            ++s;
        else
            m_slots.erase( s++ );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationEffectBridge::Consume( const ANIMATION::CAnimationEventBuffer& events, Float32 clipTime )
{GUCEF_TRACE;

    Prune();
    if ( GUCEF_NULL == m_player )
        return 0;

    UInt32 started = 0;
    const UInt32 count = events.GetCount();
    for ( UInt32 e=0; e<count; ++e )
    {
        const ANIMATION::CAnimationEventBuffer::SRecord& record = events.GetRecord( e );
        const Int32 source = (Int32) record.source;
        if ( record.id == g_stopEventId )
        {
            // stops apply whatever the weight
            if ( 0 != record.intValue )
                StopSlot( source, record.intValue, record.floatValue > 0.0f );
            continue;
        }
        if ( record.id != g_playEventId || record.weight < m_minimumWeight )
            continue;

        const Float32 age = AgeAt( record.clip, record.time, clipTime );
        const UInt32 seed = MakeSeed( GUCEF_NULL != record.clip ? record.clip->GetInfo().name : CORE::CString::Empty, record.eventIndex );
        if ( 0 != PlayFromPayload( events.GetString( record ), source, record.intValue, age, seed ) )
            ++started;
    }
    return started;
}

/*-------------------------------------------------------------------------*/

void
CAnimationEffectBridge::OnClipEnded( Int32 source, bool immediate )
{GUCEF_TRACE;

    TSlotMap::iterator i = m_slots.begin();
    while ( i != m_slots.end() )
    {
        if ( source >= 0 && (*i).first.first != source )
        {
            ++i;
            continue;
        }
        if ( GUCEF_NULL != m_player )
            m_player->Stop( (*i).second, immediate );
        m_slots.erase( i++ );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationEffectBridge::SeekTo( const ANIMATION::CAnimationClip& clip, Float32 clipTime, Int32 source )
{GUCEF_TRACE;

    Reset( true );
    if ( GUCEF_NULL == m_player )
        return 0;

    // only the current cycle of a looping clip
    const ANIMATION::CAnimationClipInfo& info = clip.GetInfo();
    if ( info.loop && info.duration > 0.0f && clipTime > info.duration )
        clipTime = fmodf( clipTime, info.duration );

    const ANIMATION::CAnimationEventTrack& track = clip.GetEvents();
    const UInt32 eventCount = track.GetEventCount();
    UInt32 started = 0;
    for ( UInt32 i=0; i<eventCount; ++i )
    {
        const ANIMATION::CAnimationEventTrack::SEvent& event = track.GetEvent( i );
        if ( event.time > clipTime )
            break;
        if ( event.id != g_playEventId )
            continue;

        // a later stop or play of the same slot before the time ended this effect: it is not started at all, so a
        // scrub makes no effect that it stops at once
        if ( 0 != event.intValue )
        {
            bool ended = false;
            for ( UInt32 j=i+1; j<eventCount && !ended; ++j )
            {
                const ANIMATION::CAnimationEventTrack::SEvent& later = track.GetEvent( j );
                if ( later.time > clipTime )
                    break;
                ended = later.intValue == event.intValue && ( later.id == g_stopEventId || later.id == g_playEventId );
            }
            if ( ended )
                continue;
        }

        if ( 0 != PlayFromPayload( track.GetEventString( i ), source, event.intValue, clipTime - event.time, MakeSeed( info.name, i ) ) )
            ++started;
    }
    return started;
}

/*-------------------------------------------------------------------------*/

void
CAnimationEffectBridge::Reset( bool immediate )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_player )
    {
        for ( size_t i=0; i<m_started.size(); ++i )
        {
            if ( m_player->IsPlaying( m_started[ i ] ) )
                m_player->Stop( m_started[ i ], immediate );
        }
    }
    m_started.clear();
    m_slots.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
