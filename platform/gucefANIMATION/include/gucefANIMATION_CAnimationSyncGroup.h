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

#ifndef GUCEF_ANIMATION_CANIMATIONSYNCGROUP_H
#define GUCEF_ANIMATION_CANIMATIONSYNCGROUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONPLAYER_H
#include "gucefANIMATION_CAnimationPlayer.h"
#define GUCEF_ANIMATION_CANIMATIONPLAYER_H
#endif /* GUCEF_ANIMATION_CANIMATIONPLAYER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Players that advance in step: the samples of a blend space, or players of several
 *  graph nodes that share a named group. Every update the members are added with their weights; Advance() then plays
 *  the leader, the member of the highest weight (the first of equal ones), for dt at its own speed, and moves every
 *  follower to the phase of the leader:
 *  - by sync markers, when the leader is between two markers and the follower has a marker of the name of the first
 *    followed by one of the name of the second: the follower takes the same share of its own interval between those
 *    markers (of several such intervals the one nearest ahead of it), so feet stay in step across clips of different
 *    lengths and rhythms;
 *  - else by normalised time: the same share of its range as the leader.
 *  A follower with a weight above 0 plays the move from its position to that phase within dt (with its events and its
 *  root motion, at its weight); for a looping follower the move is the one, of the wraps that reach the phase, closest
 *  to the leader's own move scaled to the follower's length. A follower of weight 0 is put at the phase without events.
 *  The speed of a follower is left as it was. Markers outside the range of a player are not used.
 *  Reserve() allocates; everything else is realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationSyncGroup
{
    public:

    CAnimationSyncGroup( void );

    /** The most members; allocates */
    void Reserve( UInt32 capacity );

    UInt32 GetCapacity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Forgets the members, for the next update */
    void Clear( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** False when the group is full or the player is not bound; negative weights count as 0 */
    bool AddMember( CAnimationPlayer& player, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetMemberCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The member that leads, -1 without members */
    Int32 GetLeader( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether marker phases are used when both clips have them (default true); else normalised time only */
    void SetUseSyncMarkers( bool useMarkers ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool GetUseSyncMarkers( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Plays the leader for 'dt' seconds and brings the followers to its phase.
     *
     *  @param events       receives the events crossed, may be NULL
     *  @param rootMotion   receives the root motion deltas of the members in the mode EXTRACT, may be NULL
     *  @param weightScale  multiplies the member weights for events and root motion (the weight of the owner)
     */
    void Advance( Float32 dt                            ,
                  CAnimationEventBuffer* events         ,
                  CRootMotionAccumulator* rootMotion    ,
                  Float32 weightScale = 1.0f            ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The marker phase of a player at a position: the ids of the markers before and after it and the share of the
     *  interval between them that lies behind the position. False when its clip has no markers in its range or, unless
     *  it loops, the position is not between two of them.
     */
    static bool GetMarkerPhase( const CAnimationPlayer& player  ,
                                Float64 position                ,
                                UInt32& fromMarkerId            ,
                                UInt32& toMarkerId              ,
                                Float64& phase                  ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The position of a player at a marker phase: in an interval between a marker 'fromMarkerId' and the next marker,
     *  which must be 'toMarkerId', the one nearest to 'near' in the direction 'direction' (+1 ahead, -1 behind).
     *  False when the clip has no such interval.
     */
    static bool FindMarkerPosition( const CAnimationPlayer& player  ,
                                    UInt32 fromMarkerId             ,
                                    UInt32 toMarkerId               ,
                                    Float64 phase                   ,
                                    Float64 near                    ,
                                    Int32 direction                 ,
                                    Float64& position               ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The position a follower takes for the leader where it is now (by markers when 'useMarkers' and possible) */
    static Float64 GetSyncPosition( const CAnimationPlayer& leader      ,
                                    const CAnimationPlayer& follower    ,
                                    bool useMarkers                     ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    struct SMember
    {
        CAnimationPlayer* player;
        Float32 weight;
    };
    typedef GUCEF::vector< SMember > TMemberVector;

    TMemberVector m_members;        /**< sized to the capacity once */
    UInt32 m_count;
    bool m_useMarkers;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONSYNCGROUP_H ? */
