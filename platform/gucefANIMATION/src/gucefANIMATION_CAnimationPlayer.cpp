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

#ifndef GUCEF_ANIMATION_CTIMEWINDOWEVENTCOLLECTOR_H
#include "gucefANIMATION_CTimeWindowEventCollector.h"
#define GUCEF_ANIMATION_CTIMEWINDOWEVENTCOLLECTOR_H
#endif /* GUCEF_ANIMATION_CTIMEWINDOWEVENTCOLLECTOR_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#include "gucefANIMATION_CAnimationPlayer.h"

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

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

/*-------------------------------------------------------------------------*/

static bool
IsFinite( Float64 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0.0 == value - value;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 CAnimationPlayer::DefaultEventTriggerWeight = 0.5f;

/*-------------------------------------------------------------------------*/

CAnimationPlayer::CAnimationPlayer( void )
    : m_binding()
    , m_state()
    , m_eventScratch()
    , m_rootBones()
    , m_rootFrame()
    , m_rootTotal()
    , m_lastDelta()
    , m_position( 0.0 )
    , m_rangeStart( 0.0f )
    , m_rangeEnd( 0.0f )
    , m_speed( 1.0f )
    , m_eventTriggerWeight( DefaultEventTriggerWeight )
    , m_source( 0 )
    , m_direction( 1 )
    , m_loopMode( ANIMATIONLOOPMODE_LOOP )
    , m_rootMotionMode( ROOTMOTIONMODE_EXTRACT )
    , m_blendMode( ROTATIONBLENDMODE_NLERP )
    , m_includeStart( true )
    , m_hasRootMotion( false )
    , m_owner( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAnimationPlayer::~CAnimationPlayer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::CheckOwner( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    #ifdef GUCEF_ANIMATION_DEBUG_MODE
    const GUCEF::TThreadId current = MT::GetCurrentThreadID();
    if ( 0 == m_owner )
        m_owner = current;
    GUCEF_ANIMATION_ASSERT( m_owner == current );
    #endif
}

/*-------------------------------------------------------------------------*/

bool
CAnimationPlayer::Bind( const TClipBindingPtr& binding )
{GUCEF_TRACE;

    Unbind();
    if ( binding.IsNULL() || !binding->IsBound() )
        return false;

    const CSkeletonDefinition& skeleton = *binding->GetSkeleton();
    m_rootBones.clear();
    for ( UInt32 b=0; b<skeleton.GetBoneCount(); ++b )
    {
        if ( skeleton.GetBone( b ).parent < 0 )
            m_rootBones.push_back( b );
    }
    const TRetargetBindingPtr& retarget = binding->GetRetargetBinding();
    m_rootFrame = retarget.IsNULL() ? TQuaternion() : retarget->GetAxesRotation().Conjugate();
    binding->PrepareState( m_state );
    if ( m_eventScratch.size() < CAnimationEventBuffer::DefaultCapacity )
        m_eventScratch.resize( CAnimationEventBuffer::DefaultCapacity );

    const CAnimationClip& clip = *binding->GetClip();
    m_binding = binding;
    m_rangeStart = 0.0f;
    m_rangeEnd = clip.GetInfo().duration > 0.0f ? clip.GetInfo().duration : 0.0f;
    m_hasRootMotion = !clip.GetRootMotion().IsEmpty();
    Restart();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::Unbind( void )
{GUCEF_TRACE;

    m_binding = TClipBindingPtr();
    m_rootBones.clear();
    m_position = 0.0;
    m_rangeStart = 0.0f;
    m_rangeEnd = 0.0f;
    m_hasRootMotion = false;
    m_lastDelta = SRootMotionSample();
    m_rootTotal.ResetTotal();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationPlayer::IsBound( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return !m_binding.IsNULL();
}

/*-------------------------------------------------------------------------*/

const TClipBindingPtr&
CAnimationPlayer::GetBinding( void ) const
{GUCEF_TRACE;

    return m_binding;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::SetEventScratchCapacity( UInt32 capacity )
{GUCEF_TRACE;

    m_eventScratch.resize( capacity );
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::Restart( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    m_position = m_speed < 0.0f ? m_rangeEnd : m_rangeStart;
    m_direction = 1;
    m_includeStart = true;
    m_lastDelta = SRootMotionSample();
    m_rootTotal.ResetTotal();
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::SetTime( Float64 seconds, CAnimationEventBuffer* events ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    if ( !IsFinite( seconds ) )
        return;
    Float64 target = seconds < m_rangeStart ? m_rangeStart : ( seconds > m_rangeEnd ? m_rangeEnd : seconds );
    if ( GUCEF_NULL != events && !m_binding.IsNULL() && !m_eventScratch.empty() )
    {
        const CAnimationEventTrack& track = m_binding->GetClip()->GetEvents();
        const UInt32 free = events->GetCapacity() - events->GetCount();
        const UInt32 capacity = free < m_eventScratch.size() ? free : static_cast< UInt32 >( m_eventScratch.size() );
        const UInt32 found = CTimeWindowEventCollector::CollectWindow( track.GetTimes(), track.GetEventCount(), m_position, target, false,
                                                                       &m_eventScratch[ 0 ], capacity );
        AddEvents( found, *events, capacity, 1.0f );
    }
    m_position = target;
    m_includeStart = false;
}

/*-------------------------------------------------------------------------*/

Float64
CAnimationPlayer::GetTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_position;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationPlayer::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float64 length = static_cast< Float64 >( m_rangeEnd ) - m_rangeStart;
    return length > 0.0 ? static_cast< Float32 >( ( m_position - m_rangeStart ) / length ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_owner = 0;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::SetSpeed( Float32 speed ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    m_speed = IsFinite( speed ) ? speed : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationPlayer::GetSpeed( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_speed;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::SetLoopMode( TAnimationLoopMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    if ( mode >= ANIMATIONLOOPMODE_ONCE && mode < ANIMATIONLOOPMODE_COUNT )
        m_loopMode = mode;
}

/*-------------------------------------------------------------------------*/

TAnimationLoopMode
CAnimationPlayer::GetLoopMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_loopMode;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationPlayer::SetRange( Float32 start, Float32 end ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    if ( m_binding.IsNULL() )
        return false;
    const Float32 duration = m_binding->GetClip()->GetInfo().duration;
    if ( !( start >= 0.0f && end > start && end <= duration ) )
        return false;
    m_rangeStart = start;
    m_rangeEnd = end;
    if ( m_position < start )
        m_position = start;
    if ( m_position > end )
        m_position = end;
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationPlayer::GetRangeStart( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rangeStart;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationPlayer::GetRangeEnd( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rangeEnd;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::SetRootMotionMode( TRootMotionMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    if ( mode >= ROOTMOTIONMODE_IN_PLACE && mode < ROOTMOTIONMODE_COUNT )
        m_rootMotionMode = mode;
}

/*-------------------------------------------------------------------------*/

TRootMotionMode
CAnimationPlayer::GetRootMotionMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rootMotionMode;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::SetRotationBlendMode( TRotationBlendMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    m_blendMode = mode;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::SetEventTriggerWeight( Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    if ( IsFinite( weight ) )
        m_eventTriggerWeight = weight;
}

/*-------------------------------------------------------------------------*/

Float32
CAnimationPlayer::GetEventTriggerWeight( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_eventTriggerWeight;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::SetSourceId( UInt32 source ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    m_source = source;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationPlayer::GetSourceId( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_source;
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::AddEvents( UInt32 found, CAnimationEventBuffer& events, UInt32 capacity, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const CAnimationClip& clip = *m_binding->GetClip();
    const UInt32 kept = found < capacity ? found : capacity;
    for ( UInt32 i=0; i<kept; ++i )
        events.AddEvent( clip, m_eventScratch[ i ], weight, m_source );
    events.CountOverflow( found - kept );
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CAnimationPlayer::SampleRootMotion( Float64 time ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !m_hasRootMotion )
        return SRootMotionSample();
    const SRootMotionSample sample = m_binding->GetClip()->GetRootMotion().Sample( static_cast< Float32 >( time ) );
    const CRetargetBinding* retarget = m_binding->GetRetargetBinding().GetPointerAlways();
    return GUCEF_NULL == retarget ? sample : retarget->ScaleRootMotion( sample );
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CAnimationPlayer::RootMotionFromStart( Float64 position, Float64 loops ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const SRootMotionSample start = SampleRootMotion( m_rangeStart );
    const SRootMotionSample within = CRootMotionAccumulator::Difference( start, SampleRootMotion( position ) );
    if ( 0.0 == loops )
        return within;
    const SRootMotionSample loop = CRootMotionAccumulator::Difference( start, SampleRootMotion( m_rangeEnd ) );
    return CRootMotionAccumulator::Compose( CRootMotionAccumulator::Repeat( loop, loops ), within );
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::Advance( Float32 dt                           ,
                           CAnimationEventBuffer* events        ,
                           CRootMotionAccumulator* rootMotion   ,
                           Float32 weight                       ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    m_lastDelta = SRootMotionSample();
    if ( m_binding.IsNULL() || !IsFinite( dt ) )
        return;

    const Float64 from = m_position;
    const Float64 delta = static_cast< Float64 >( dt ) * m_speed;
    const CAnimationEventTrack& track = m_binding->GetClip()->GetEvents();
    const bool fire = GUCEF_NULL != events && weight >= m_eventTriggerWeight && !m_eventScratch.empty();
    UInt32 capacity = 0;
    if ( fire )
    {
        const UInt32 free = events->GetCapacity() - events->GetCount();
        capacity = free < m_eventScratch.size() ? free : static_cast< UInt32 >( m_eventScratch.size() );
    }
    const UInt32 found = CTimeWindowEventCollector::CollectAdvance( track.GetTimes(), track.GetEventCount(),
                                                                    m_rangeStart, m_rangeEnd, m_loopMode,
                                                                    m_position, delta, m_direction,
                                                                    fire ? &m_eventScratch[ 0 ] : GUCEF_NULL, capacity,
                                                                    m_includeStart );
    m_includeStart = false;
    if ( fire )
        AddEvents( found, *events, capacity, weight );

    if ( !m_hasRootMotion )
        return;

    // the rigid motion over the move; a loop adds its net motion per wrap
    SRootMotionSample motion;
    const Float64 length = static_cast< Float64 >( m_rangeEnd ) - m_rangeStart;
    if ( ANIMATIONLOOPMODE_LOOP == m_loopMode && length > 0.0 )
    {
        const Float64 loops = floor( ( from + delta - m_position ) / length + 0.5 );
        motion = CRootMotionAccumulator::Compose( CRootMotionAccumulator::Invert( RootMotionFromStart( from, 0.0 ) ),
                                                  RootMotionFromStart( m_position, loops ) );
    }
    else
    {
        motion = CRootMotionAccumulator::Difference( SampleRootMotion( from ), SampleRootMotion( m_position ) );
    }
    m_lastDelta = motion;
    m_rootTotal.Begin();
    m_rootTotal.Add( motion, 1.0f );
    m_rootTotal.End();
    if ( ROOTMOTIONMODE_EXTRACT == m_rootMotionMode && GUCEF_NULL != rootMotion )
        rootMotion->Add( motion, weight );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationPlayer::HasEnded( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_binding.IsNULL() || ANIMATIONLOOPMODE_ONCE != m_loopMode )
        return false;
    return m_speed < 0.0f ? m_position <= m_rangeStart : m_position >= m_rangeEnd;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationPlayer::Sample( Float64 position, const SRootMotionSample* root, CPose& out, Float32* scalarValues ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_binding.IsNULL() )
        return false;
    if ( !m_binding->Sample( static_cast< Float32 >( position ), m_state, out, scalarValues, m_blendMode ) )
        return false;
    if ( GUCEF_NULL == root )
        return true;

    // the root motion as a rigid motion of the model space of the skeleton, applied to its root bones
    const TVector up = m_rootFrame.Rotate( TVector( 0.0f, 1.0f, 0.0f ) );
    const TVector offset = m_rootFrame.Rotate( TVector( root->x, root->y, root->z ) );
    const TQuaternion turn = CProceduralSetup::AxisAngle( up, root->yaw );
    for ( size_t i=0; i<m_rootBones.size(); ++i )
    {
        const UInt32 bone = m_rootBones[ i ];
        out.SetRotation( bone, ( turn * out.GetRotation( bone ) ).Normalized() );
        out.SetTranslation( bone, offset + turn.Rotate( out.GetTranslation( bone ) ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationPlayer::Evaluate( CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    if ( ROOTMOTIONMODE_APPLY_TO_ROOT == m_rootMotionMode && m_hasRootMotion )
    {
        const SRootMotionSample total = m_rootTotal.GetTotal();
        return Sample( m_position, &total, out );
    }
    return Sample( m_position, GUCEF_NULL, out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationPlayer::Evaluate( CPose& out, Float32* scalarValues, SRootMotionSample* applied ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    if ( GUCEF_NULL != applied )
        *applied = SRootMotionSample();
    if ( ROOTMOTIONMODE_APPLY_TO_ROOT == m_rootMotionMode && m_hasRootMotion )
    {
        const SRootMotionSample total = m_rootTotal.GetTotal();
        if ( !Sample( m_position, &total, out, scalarValues ) )
            return false;
        if ( GUCEF_NULL != applied )
            *applied = total;
        return true;
    }
    return Sample( m_position, GUCEF_NULL, out, scalarValues );
}

/*-------------------------------------------------------------------------*/

MATH::TFloat32Vector3D
CAnimationPlayer::ApplyRootMotion( const SRootMotionSample& motion, const MATH::TFloat32Vector3D& point ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const TVector up = m_rootFrame.Rotate( TVector( 0.0f, 1.0f, 0.0f ) );
    const TVector offset = m_rootFrame.Rotate( TVector( motion.x, motion.y, motion.z ) );
    const TQuaternion turn = CProceduralSetup::AxisAngle( up, motion.yaw );
    return offset + turn.Rotate( point );
}

/*-------------------------------------------------------------------------*/

Float64
CAnimationPlayer::GetPositionAt( Float64 t ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float64 length = static_cast< Float64 >( m_rangeEnd ) - m_rangeStart;
    if ( !( length > 0.0 ) || !IsFinite( t ) )
        return m_rangeStart;
    switch ( m_loopMode )
    {
        case ANIMATIONLOOPMODE_LOOP:
        {
            const Float64 wrapped = t - floor( t / length ) * length;
            return m_rangeStart + ( wrapped < length ? wrapped : 0.0 );
        }
        case ANIMATIONLOOPMODE_PINGPONG:
        {
            Float64 wrapped = t - floor( t / ( 2.0 * length ) ) * 2.0 * length;
            if ( wrapped > length )
                wrapped = 2.0 * length - wrapped;
            return m_rangeStart + wrapped;
        }
        default:
        {
            return t <= 0.0 ? m_rangeStart : ( t >= length ? m_rangeEnd : m_rangeStart + t );
        }
    }
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CAnimationPlayer::GetRootMotionAt( Float64 t ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_binding.IsNULL() || !m_hasRootMotion )
        return SRootMotionSample();
    const Float64 position = GetPositionAt( t );
    const Float64 length = static_cast< Float64 >( m_rangeEnd ) - m_rangeStart;
    Float64 loops = 0.0;
    if ( ANIMATIONLOOPMODE_LOOP == m_loopMode && length > 0.0 && IsFinite( t ) )
        loops = floor( ( t - ( position - m_rangeStart ) ) / length + 0.5 );
    return RootMotionFromStart( position, loops );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationPlayer::EvaluateAt( Float64 t, CPose& out ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    const Float64 position = GetPositionAt( t );
    if ( ROOTMOTIONMODE_APPLY_TO_ROOT == m_rootMotionMode && m_hasRootMotion )
    {
        const SRootMotionSample root = GetRootMotionAt( t );
        return Sample( position, &root, out );
    }
    return Sample( position, GUCEF_NULL, out );
}

/*-------------------------------------------------------------------------*/

const SRootMotionSample&
CAnimationPlayer::GetLastRootMotionDelta( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_lastDelta;
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CAnimationPlayer::GetRootMotionTotal( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rootTotal.GetTotal();
}

/*-------------------------------------------------------------------------*/

void
CAnimationPlayer::ResetRootMotion( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    m_rootTotal.ResetTotal();
    m_lastDelta = SRootMotionSample();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
