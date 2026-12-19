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

#ifndef GUCEF_ANIMATION_CANIMATIONPLAYER_H
#define GUCEF_ANIMATION_CANIMATIONPLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_ANIMATION_CCLIPBINDING_H
#include "gucefANIMATION_CClipBinding.h"
#define GUCEF_ANIMATION_CCLIPBINDING_H
#endif /* GUCEF_ANIMATION_CCLIPBINDING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H
#include "gucefANIMATION_CAnimationEventBuffer.h"
#define GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H
#endif /* GUCEF_ANIMATION_CANIMATIONEVENTBUFFER_H ? */

#ifndef GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H
#include "gucefANIMATION_CRootMotionAccumulator.h"
#define GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H
#endif /* GUCEF_ANIMATION_CROOTMOTIONACCUMULATOR_H ? */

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
 *  Plays one bound clip: a play position in a range of the clip under a loop mode and a
 *  speed, the events crossed, root motion and the pose. An instance: one owner thread at a time (checked in debug
 *  builds), never shared. Bind() allocates; everything else is realtime-safe, and once bound and advanced once the
 *  player allocates nothing.
 *
 *  Time: the position is clip-local, in seconds, within the range (the whole clip unless SetRange() narrows it), kept
 *  as a Float64. Advance() moves it by dt times the speed; a negative speed plays backward. Loop wraps; ping-pong turns
 *  at both ends; once stops at the end it plays towards and has then ended; clamp-forever stops there without ending.
 *
 *  Events: Advance() collects the events crossed, (t0, t1] forward and [t1, t0) backward, split at wraps so an event
 *  at a wrap fires once; the first Advance() after Bind() or Restart() also takes events at the start position.
 *  They are written to the given buffer when the weight of the player is at least its trigger weight, with the
 *  weight and the source id. SetTime() is a scrub and fires no events unless a buffer is given.
 *
 *  Root motion: the delta of each Advance() is the rigid motion of the clip's root motion track over the move, in
 *  the frame of the root at the start of it, scaled to the skeleton for role space clips (hip height ratio). A wrap
 *  adds the net motion of the range once per loop in closed form, so playing many loops does not drift.
 *  The mode decides what happens with it:
 *    - IN_PLACE: discarded.
 *    - EXTRACT: added to the given CRootMotionAccumulator with the weight, for the character controller (default).
 *    - APPLY_TO_ROOT: the player composes the deltas and Evaluate() applies the total to the root bones (preview).
 *  The player keeps the composed total in every mode (GetRootMotionTotal()), for captures that want it.
 *
 *  EvaluateAt( t ) is a pure function of t: the pose at play time t seconds after the start of the
 *  range, playing forward at speed 1 under the loop mode, and for APPLY_TO_ROOT the root motion from the start of the
 *  range to that time. It does not change the play state; the sampling cursors only make it faster, never different.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationPlayer
{
    public:

    /** The event trigger weight of a player that states none */
    static const Float32 DefaultEventTriggerWeight;

    CAnimationPlayer( void );
    ~CAnimationPlayer();

    /**
     *  Binds a clip and restarts: the whole clip as range, at its start. Sizes the cursors, work poses and the event
     *  scratch; allocates.
     *
     *  @return false, unbound, for a NULL or unbound binding
     */
    bool Bind( const TClipBindingPtr& binding );

    void Unbind( void );

    bool IsBound( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    const TClipBindingPtr& GetBinding( void ) const;

    /** The most events one Advance() can collect; sized at Bind() to the default event buffer capacity. Allocates */
    void SetEventScratchCapacity( UInt32 capacity );

    /** To the start of the range (its end when the speed is negative), not ended, events at that position included */
    void Restart( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Moves the position without playing (a scrub): no root motion, and no events unless 'events' is given, which
     *  then receives the events between the old and the new position as for a move without wrapping.
     */
    void SetTime( Float64 seconds, CAnimationEventBuffer* events = GUCEF_NULL ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The clip-local position in seconds */
    Float64 GetTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The position as a share of the range, 0 at its start and 1 at its end */
    Float32 GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Debug builds: forgets the owner thread, so the next thread that mutates the player becomes its owner (see
     *  CAnimationGraphInstance::ReleaseOwnerThread()). No effect in release builds.
     */
    void ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetSpeed( Float32 speed ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    Float32 GetSpeed( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetLoopMode( TAnimationLoopMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    TAnimationLoopMode GetLoopMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** False, changing nothing, unless 0 <= start < end <= duration; the position is brought into the range */
    bool SetRange( Float32 start, Float32 end ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    Float32 GetRangeStart( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    Float32 GetRangeEnd( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetRootMotionMode( TRootMotionMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    TRootMotionMode GetRootMotionMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetRotationBlendMode( TRotationBlendMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Events fire when the weight given to Advance() is at least this */
    void SetEventTriggerWeight( Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    Float32 GetEventTriggerWeight( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The source id of the event records of this player */
    void SetSourceId( UInt32 source ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetSourceId( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Plays for 'dt' seconds of wall time.
     *
     *  @param events       receives the events crossed, may be NULL
     *  @param rootMotion   receives the root motion delta in the mode EXTRACT, may be NULL
     *  @param weight       the weight of this player in a blend, for events and root motion
     */
    void Advance( Float32 dt                                    ,
                  CAnimationEventBuffer* events                 ,
                  CRootMotionAccumulator* rootMotion            ,
                  Float32 weight = 1.0f                         ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether a once player reached the end it plays towards */
    bool HasEnded( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The pose at the position: every bone of the skeleton, the driven ones flagged. With APPLY_TO_ROOT the root
     *  motion total is applied to the root bones.
     *
     *  @return false, writing nothing, when unbound or the pose has another bone count than the skeleton
     */
    bool Evaluate( CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Evaluate() that also gives the values of the scalar tracks of the clip and the root motion it applied.
     *
     *  @param scalarValues receives one value per track entry of the clip (CAnimationClip::GetTrackCount(), the
     *                      entries of the scalar tracks are written); NULL for none
     *  @param applied      receives the root motion applied to the root bones, zero when none is; may be NULL
     */
    bool Evaluate( CPose& out, Float32* scalarValues, SRootMotionSample* applied ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Moves a point of the model space of the skeleton like Evaluate() moves the root bones for a root motion sample */
    MATH::TFloat32Vector3D ApplyRootMotion( const SRootMotionSample& motion, const MATH::TFloat32Vector3D& point ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The pose at play time 't' after the start of the range; see the class description. Changes no play state */
    bool EvaluateAt( Float64 t, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The clip-local position EvaluateAt() uses for play time 't' */
    Float64 GetPositionAt( Float64 t ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The root motion from the start of the range to play time 't' as EvaluateAt() applies it */
    SRootMotionSample GetRootMotionAt( Float64 t ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The root motion delta of the last Advance() */
    const SRootMotionSample& GetLastRootMotionDelta( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The composed root motion of every Advance() since Bind(), Restart() or ResetRootMotion() */
    SRootMotionSample GetRootMotionTotal( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void ResetRootMotion( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The root motion sample of the clip at a clip-local time, scaled to the skeleton for role space clips */
    SRootMotionSample SampleRootMotion( Float64 time ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CAnimationPlayer( const CAnimationPlayer& src );                /**< not implemented: instances are not copied */
    CAnimationPlayer& operator=( const CAnimationPlayer& src );     /**< not implemented */

    /** The motion from the start of the range to 'position' after 'loops' whole loops */
    SRootMotionSample RootMotionFromStart( Float64 position, Float64 loops ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    bool Sample( Float64 position, const SRootMotionSample* root, CPose& out, Float32* scalarValues = GUCEF_NULL ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    void AddEvents( UInt32 found, CAnimationEventBuffer& events, UInt32 capacity, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    void CheckOwner( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    TClipBindingPtr m_binding;
    mutable CClipBinding::SState m_state;       /**< cursors and work poses; cursors change on const sampling */
    TUInt32Vector m_eventScratch;
    TUInt32Vector m_rootBones;
    MATH::TFloat32Quaternion m_rootFrame;       /**< from the root motion frame to the model space of the skeleton */
    CRootMotionAccumulator m_rootTotal;
    SRootMotionSample m_lastDelta;
    Float64 m_position;
    Float32 m_rangeStart;
    Float32 m_rangeEnd;
    Float32 m_speed;
    Float32 m_eventTriggerWeight;
    UInt32 m_source;
    Int32 m_direction;                          /**< ping-pong: +1 forward, -1 backward */
    TAnimationLoopMode m_loopMode;
    TRootMotionMode m_rootMotionMode;
    TRotationBlendMode m_blendMode;
    bool m_includeStart;
    bool m_hasRootMotion;
    mutable GUCEF::TThreadId m_owner;           /**< debug builds: the thread that mutates the instance */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONPLAYER_H ? */
