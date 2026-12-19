/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#include "gucefANIMATION_CAnimationSyncGroup.h"

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Markers this close outside the range still count as inside it, and positions this close to a marker as at it */
static const Float64 MarkerTolerance = 1.0e-6;

/*-------------------------------------------------------------------------*/

/** The markers of the clip of a player that lie in its range: [ first, last ], false when there are none */
static GUCEF_ANIMATION_REALTIME_CONTEXT bool
GetMarkersInRange( const CAnimationPlayer& player, const CSyncMarkerTrack*& markers, UInt32& first, UInt32& last )
{
    if ( !player.IsBound() )
        return false;
    const TAnimationClipPtr& clip = player.GetBinding()->GetClip();
    if ( clip.IsNULL() )
        return false;
    markers = &clip->GetSyncMarkers();
    const UInt32 count = markers->GetMarkerCount();
    const Float64 start = player.GetRangeStart() - MarkerTolerance;
    const Float64 end = player.GetRangeEnd() + MarkerTolerance;
    first = 0;
    while ( first < count && markers->GetMarker( first ).time < start )
        ++first;
    if ( first >= count || markers->GetMarker( first ).time > end )
        return false;
    last = first;
    while ( last + 1 < count && markers->GetMarker( last + 1 ).time <= end )
        ++last;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The length of the interval from marker 'a' to marker 'b' ( b follows a, maybe through a wrap ) */
static GUCEF_ANIMATION_REALTIME_CONTEXT Float64
IntervalLength( const CSyncMarkerTrack& markers, UInt32 a, UInt32 b, Float64 range )
{
    if ( a == b )
        return range;
    Float64 length = static_cast< Float64 >( markers.GetMarker( b ).time ) - markers.GetMarker( a ).time;
    if ( length <= 0.0 )
        length += range;
    return length;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAnimationSyncGroup::CAnimationSyncGroup( void )
    : m_members()
    , m_count( 0 )
    , m_useMarkers( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAnimationSyncGroup::Reserve( UInt32 capacity )
{GUCEF_TRACE;

    SMember empty;
    empty.player = GUCEF_NULL;
    empty.weight = 0.0f;
    m_members.assign( capacity, empty );
    m_count = 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationSyncGroup::GetCapacity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_members.size() );
}

/*-------------------------------------------------------------------------*/

void
CAnimationSyncGroup::Clear( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_count = 0;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationSyncGroup::AddMember( CAnimationPlayer& player, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_count >= m_members.size() || !player.IsBound() )
        return false;
    SMember& member = m_members[ m_count ];
    member.player = &player;
    member.weight = weight > 0.0f ? weight : 0.0f;
    ++m_count;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationSyncGroup::GetMemberCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_count;
}

/*-------------------------------------------------------------------------*/

Int32
CAnimationSyncGroup::GetLeader( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( 0 == m_count )
        return -1;
    UInt32 leader = 0;
    for ( UInt32 i=1; i<m_count; ++i )
    {
        if ( m_members[ i ].weight > m_members[ leader ].weight )
            leader = i;
    }
    return static_cast< Int32 >( leader );
}

/*-------------------------------------------------------------------------*/

void
CAnimationSyncGroup::SetUseSyncMarkers( bool useMarkers ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_useMarkers = useMarkers;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationSyncGroup::GetUseSyncMarkers( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_useMarkers;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationSyncGroup::GetMarkerPhase( const CAnimationPlayer& player  ,
                                     Float64 position                ,
                                     UInt32& fromMarkerId            ,
                                     UInt32& toMarkerId              ,
                                     Float64& phase                  ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const CSyncMarkerTrack* markers = GUCEF_NULL;
    UInt32 first = 0;
    UInt32 last = 0;
    if ( !GetMarkersInRange( player, markers, first, last ) )
        return false;
    const bool loops = ANIMATIONLOOPMODE_LOOP == player.GetLoopMode();
    const Float64 range = static_cast< Float64 >( player.GetRangeEnd() ) - player.GetRangeStart();

    // the last marker at or before the position
    Int32 a = -1;
    for ( UInt32 k=first; k<=last; ++k )
    {
        if ( markers->GetMarker( k ).time <= position + MarkerTolerance )
            a = static_cast< Int32 >( k );
        else
            break;
    }
    if ( a < 0 )
    {
        if ( !loops )
            return false;
        a = static_cast< Int32 >( last );
    }
    UInt32 b = static_cast< UInt32 >( a ) + 1;
    if ( static_cast< UInt32 >( a ) >= last )
    {
        if ( !loops )
            return false;
        b = first;
    }

    const Float64 length = IntervalLength( *markers, static_cast< UInt32 >( a ), b, range );
    Float64 elapsed = position - markers->GetMarker( static_cast< UInt32 >( a ) ).time;
    if ( elapsed < -MarkerTolerance )
        elapsed += range;               // behind the first marker of a loop: since the last marker of the previous one
    else
    if ( elapsed < 0.0 )
        elapsed = 0.0;                  // at the marker within the tolerance
    phase = length > 0.0 ? elapsed / length : 0.0;
    phase = phase < 0.0 ? 0.0 : ( phase > 1.0 ? 1.0 : phase );
    fromMarkerId = markers->GetMarker( static_cast< UInt32 >( a ) ).id;
    toMarkerId = markers->GetMarker( b ).id;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationSyncGroup::FindMarkerPosition( const CAnimationPlayer& player  ,
                                         UInt32 fromMarkerId             ,
                                         UInt32 toMarkerId               ,
                                         Float64 phase                   ,
                                         Float64 near                    ,
                                         Int32 direction                 ,
                                         Float64& position               ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const CSyncMarkerTrack* markers = GUCEF_NULL;
    UInt32 first = 0;
    UInt32 last = 0;
    if ( !GetMarkersInRange( player, markers, first, last ) )
        return false;
    const bool loops = ANIMATIONLOOPMODE_LOOP == player.GetLoopMode();
    const Float64 start = player.GetRangeStart();
    const Float64 end = player.GetRangeEnd();
    const Float64 range = end - start;

    bool found = false;
    Float64 bestDistance = 0.0;
    for ( UInt32 k=first; k<=last; ++k )
    {
        if ( markers->GetMarker( k ).id != fromMarkerId )
            continue;
        UInt32 next = k + 1;
        if ( k >= last )
        {
            if ( !loops )
                continue;
            next = first;
        }
        if ( markers->GetMarker( next ).id != toMarkerId )
            continue;

        Float64 candidate = markers->GetMarker( k ).time + phase * IntervalLength( *markers, k, next, range );
        if ( loops && candidate >= end && range > 0.0 )
            candidate -= range;
        Float64 distance = candidate - near;
        if ( loops && range > 0.0 )
        {
            if ( direction >= 0 )
            {
                while ( distance < 0.0 )
                    distance += range;
            }
            else
            {
                while ( distance > 0.0 )
                    distance -= range;
            }
        }
        distance = fabs( distance );
        if ( !found || distance < bestDistance )
        {
            found = true;
            bestDistance = distance;
            position = candidate;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

Float64
CAnimationSyncGroup::GetSyncPosition( const CAnimationPlayer& leader      ,
                                      const CAnimationPlayer& follower    ,
                                      bool useMarkers                     ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( useMarkers )
    {
        UInt32 fromId = 0;
        UInt32 toId = 0;
        Float64 phase = 0.0;
        Float64 position = 0.0;
        if ( GetMarkerPhase( leader, leader.GetTime(), fromId, toId, phase ) &&
             FindMarkerPosition( follower, fromId, toId, phase, follower.GetTime(), leader.GetSpeed() < 0.0f ? -1 : 1, position ) )
            return position;
    }
    const Float64 start = follower.GetRangeStart();
    return start + leader.GetNormalizedTime() * ( static_cast< Float64 >( follower.GetRangeEnd() ) - start );
}

/*-------------------------------------------------------------------------*/

void
CAnimationSyncGroup::Advance( Float32 dt                            ,
                              CAnimationEventBuffer* events         ,
                              CRootMotionAccumulator* rootMotion    ,
                              Float32 weightScale                   ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Int32 leaderIndex = GetLeader();
    if ( leaderIndex < 0 )
        return;
    const SMember& leaderMember = m_members[ static_cast< UInt32 >( leaderIndex ) ];
    CAnimationPlayer& leader = *leaderMember.player;
    leader.Advance( dt, events, rootMotion, leaderMember.weight * weightScale );

    // the move of the leader as a share of its range, to pick the wrap of looping followers
    const Float64 leaderRange = static_cast< Float64 >( leader.GetRangeEnd() ) - leader.GetRangeStart();
    const Float64 normalizedMove = leaderRange > 0.0 ? static_cast< Float64 >( leader.GetSpeed() ) * dt / leaderRange : 0.0;

    for ( UInt32 i=0; i<m_count; ++i )
    {
        if ( static_cast< Int32 >( i ) == leaderIndex )
            continue;
        const SMember& member = m_members[ i ];
        CAnimationPlayer& follower = *member.player;
        const Float64 target = GetSyncPosition( leader, follower, m_useMarkers );
        if ( !( member.weight > 0.0f ) || !( dt > 0.0f ) )
        {
            follower.SetTime( target );
            continue;
        }

        const Float64 current = follower.GetTime();
        Float64 move = target - current;
        if ( ANIMATIONLOOPMODE_LOOP == follower.GetLoopMode() )
        {
            const Float64 range = static_cast< Float64 >( follower.GetRangeEnd() ) - follower.GetRangeStart();
            if ( range > 0.0 )
            {
                const Float64 expected = normalizedMove * range;
                move += floor( ( expected - move ) / range + 0.5 ) * range;
            }
        }
        const Float32 speed = follower.GetSpeed();
        follower.SetSpeed( static_cast< Float32 >( move / dt ) );
        follower.Advance( dt, events, rootMotion, member.weight * weightScale );
        follower.SetSpeed( speed );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
