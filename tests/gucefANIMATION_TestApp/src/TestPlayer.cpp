/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#include "TestAllocationCounter.h"
#include "TestRigSupport.h"

#include "TestPlayer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

static const Float32 Pi = 3.14159265f;
static const UInt32 Frames = 31;

/* the events of the test clip: at its start (the wrap point of a loop) and two steps */
static const Float32 EventTimes[] = { 0.0f, 0.25f, 0.75f };
static const UInt32 EventCount = 3;

/*-------------------------------------------------------------------------*/

template < typename T >
static CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

static TQuaternion
AxisAngle( const TVector& axis, Float32 radians )
{
    const TVector a = axis.Normalized();
    const Float32 s = sinf( 0.5f * radians );
    return TQuaternion::FromXYZW( a.x * s, a.y * s, a.z * s, cosf( 0.5f * radians ) );
}

/*-------------------------------------------------------------------------*/

enum ETestRootMotion
{
    TESTROOT_NONE = 0,
    TESTROOT_STRAIGHT,      /**< 2 m along +X per second */
    TESTROOT_TURNING        /**< 1 m along +Z and a quarter turn per second */
};

/**
 *  A skeleton of three bones and a clip of one second on it: the middle bone turns about +X by 60 degrees per second,
 *  so its angle tells the clip time; the events of EventTimes; root motion per 'root'.
 */
static TClipBindingPtr
MakeBinding( ETestRootMotion root, TSkeletonDefinitionPtr& skeletonPtr )
{
    CTestRig rig;
    rig.AddAt( "root", "", TVector( 0.0f, 1.0f, 0.0f ), TQuaternion() );
    rig.AddAt( "spine", "root", TVector( 0.0f, 1.5f, 0.0f ), TQuaternion() );
    rig.AddAt( "head", "spine", TVector( 0.0f, 2.0f, 0.0f ), TQuaternion() );
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    skeletonPtr = Share( skeleton );
    if ( !rig.Build( *skeleton ) )
        return TClipBindingPtr();

    CAnimationClip* clip = GUCEF_NEW CAnimationClip();
    const TAnimationClipPtr clipPtr( Share( clip ) );
    clip->GetInfo().name = "player-test";
    clip->GetInfo().duration = 1.0f;
    clip->GetInfo().frameRate = 30.0f;
    clip->GetInfo().loop = true;
    clip->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
    TQuaternion rotations[ Frames ];
    Float32 xz[ 2 * Frames ];
    Float32 y[ Frames ];
    Float32 yaw[ Frames ];
    for ( UInt32 f=0; f<Frames; ++f )
    {
        const Float32 t = static_cast< Float32 >( f ) / 30.0f;
        rotations[ f ] = AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), t * Pi / 3.0f );
        xz[ 2 * f ] = TESTROOT_STRAIGHT == root ? 2.0f * t : 0.0f;
        xz[ 2 * f + 1 ] = TESTROOT_TURNING == root ? t : 0.0f;
        y[ f ] = 0.0f;
        yaw[ f ] = TESTROOT_TURNING == root ? 0.5f * Pi * t : 0.0f;
    }
    CRotationTrack track;
    if ( !track.SetUniform( 30.0f, rotations, Frames ) || !clip->AddRotationTrack( "spine", track ) )
        return TClipBindingPtr();
    if ( !clip->GetEvents().AddEvent( EventTimes[ 0 ], "start" ) ||
         !clip->GetEvents().AddEvent( EventTimes[ 1 ], "step", 1 ) ||
         !clip->GetEvents().AddEvent( EventTimes[ 2 ], "step", 2, 0.5f, "sound" ) )
        return TClipBindingPtr();
    if ( TESTROOT_NONE != root &&
         !clip->GetRootMotion().Set( 30.0f, Frames, xz, y, yaw, CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_XZ | CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_Y | CRootMotionTrack::ROOTMOTIONFLAG_EXTRACT_YAW ) )
        return TClipBindingPtr();

    CClipBinding* binding = GUCEF_NEW CClipBinding();
    const TClipBindingPtr bindingPtr( Share( binding ) );
    if ( !binding->Bind( clipPtr, skeletonPtr ) )
        return TClipBindingPtr();
    return bindingPtr;
}

/*-------------------------------------------------------------------------*/

/** The clip time the pose shows, from the angle of the middle bone */
static Float32
PoseTime( const CPose& pose )
{
    const TQuaternion& q = pose.GetRotation( 1 );
    const Float32 angle = 2.0f * atan2f( sqrtf( q.x * q.x + q.y * q.y + q.z * q.z ), fabsf( q.w ) );
    return angle * 3.0f / Pi;
}

/*-------------------------------------------------------------------------*/

/**
 *  The event crossings of a looping one second clip for a move of the unwrapped position from u0 to u1: every
 *  e + k with e of EventTimes in (u0, u1] forward or [u1, u0) backward, plus those at u0 with 'includeStart'.
 */
static UInt32
LoopCrossings( Float64 u0, Float64 u1, bool includeStart )
{
    UInt32 count = 0;
    const Float64 low = u0 < u1 ? u0 : u1;
    const Float64 high = u0 < u1 ? u1 : u0;
    for ( Int32 k=static_cast< Int32 >( floor( low ) ) - 1; k<=static_cast< Int32 >( ceil( high ) ) + 1; ++k )
    {
        for ( UInt32 e=0; e<EventCount; ++e )
        {
            const Float64 t = EventTimes[ e ] + k;
            const bool atStart = fabs( t - u0 ) < 1.0e-9;
            if ( atStart )
                count += includeStart ? 1 : 0;
            else
            if ( u1 > u0 ? ( t > u0 && t <= u1 ) : ( t >= u1 && t < u0 ) )
                ++count;
        }
    }
    return count;
}

/*-------------------------------------------------------------------------*/

/** Plays 'updates' updates of 'dt' and returns the events collected */
static UInt32
Play( CAnimationPlayer& player, Float32 dt, UInt32 updates, CAnimationEventBuffer& events, CRootMotionAccumulator* root = GUCEF_NULL )
{
    UInt32 total = 0;
    for ( UInt32 i=0; i<updates; ++i )
    {
        events.Clear();
        if ( GUCEF_NULL != root )
            root->Begin();
        player.Advance( dt, &events, root );
        if ( GUCEF_NULL != root )
            root->End();
        total += events.GetCount();
    }
    return total;
}

/*-------------------------------------------------------------------------*/

void
PerformPlayerTests( void )
{GUCEF_TRACE;

    TSkeletonDefinitionPtr skeleton;
    const TClipBindingPtr plain = MakeBinding( TESTROOT_NONE, skeleton );
    TSkeletonDefinitionPtr straightSkeleton;
    const TClipBindingPtr straight = MakeBinding( TESTROOT_STRAIGHT, straightSkeleton );
    TSkeletonDefinitionPtr turningSkeleton;
    const TClipBindingPtr turning = MakeBinding( TESTROOT_TURNING, turningSkeleton );
    const bool ready = !plain.IsNULL() && !straight.IsNULL() && !turning.IsNULL();

    GUCEF_TESTFW_TESTCASE( "Player: Loop forward and backward fires every event once per crossing, also at the wrap and for dt longer than the clip" )
    try
    {
        ASSERT_TRUE( ready );
        CAnimationEventBuffer events;
        CAnimationPlayer player;
        ASSERT_FALSE( player.Bind( TClipBindingPtr() ) );
        ASSERT_TRUE( player.Bind( plain ) );
        ASSERT_TRUE( ANIMATIONLOOPMODE_LOOP == player.GetLoopMode() );

        // small steps: 2.5 loops
        ASSERT_TRUE( LoopCrossings( 0.0, 2.5, true ) == Play( player, 0.1f, 25, events ) );
        ASSERT_TRUE( fabs( player.GetTime() - 0.5 ) < 1.0e-6 );
        CPose pose( skeleton->GetBoneCount() );
        ASSERT_TRUE( player.Evaluate( pose ) );
        ASSERT_TRUE( fabsf( PoseTime( pose ) - 0.5f ) < 1.0e-3f );

        // one step longer than the clip; the order of the crossings
        player.Restart();
        events.Clear();
        player.Advance( 2.5f, &events, GUCEF_NULL );
        ASSERT_TRUE( LoopCrossings( 0.0, 2.5, true ) == events.GetCount() );
        static const Float32 forward[] = { 0.0f, 0.25f, 0.75f, 0.0f, 0.25f, 0.75f, 0.0f, 0.25f };
        for ( UInt32 i=0; i<events.GetCount() && i<8; ++i )
            ASSERT_TRUE( events.GetRecord( i ).time == forward[ i ] );
        ASSERT_TRUE( events.GetString( events.GetRecord( 2 ) ) == "sound" );
        ASSERT_TRUE( 2 == events.GetRecord( 2 ).intValue && 0.5f == events.GetRecord( 2 ).floatValue );
        ASSERT_TRUE( events.GetString( events.GetRecord( 1 ) ).IsNULLOrEmpty() );

        // backward from the end, where no event lies
        player.SetSpeed( -1.0f );
        player.Restart();
        ASSERT_TRUE( 1.0 == player.GetTime() );
        ASSERT_TRUE( LoopCrossings( 1.0, -1.5, false ) == Play( player, 0.1f, 25, events ) );
        ASSERT_TRUE( fabs( player.GetTime() - 0.5 ) < 1.0e-6 );
        player.Restart();
        events.Clear();
        player.Advance( 1.6f, &events, GUCEF_NULL );
        static const Float32 backward[] = { 0.75f, 0.25f, 0.0f, 0.75f };
        ASSERT_TRUE( LoopCrossings( 1.0, -0.6, false ) == events.GetCount() );
        ASSERT_TRUE( 4 == events.GetCount() );
        for ( UInt32 i=0; i<events.GetCount() && i<4; ++i )
            ASSERT_TRUE( events.GetRecord( i ).time == backward[ i ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Player: Once, ping-pong, clamp-forever and ranges" )
    try
    {
        ASSERT_TRUE( ready );
        CAnimationEventBuffer events;
        CAnimationPlayer player;
        ASSERT_TRUE( player.Bind( plain ) );

        player.SetLoopMode( ANIMATIONLOOPMODE_ONCE );
        ASSERT_TRUE( 3 == Play( player, 0.4f, 5, events ) );          // 0, 0.25 and 0.75 once
        ASSERT_TRUE( 1.0 == player.GetTime() );
        ASSERT_TRUE( player.HasEnded() );
        ASSERT_TRUE( 0 == Play( player, 0.4f, 3, events ) );
        ASSERT_TRUE( 1.0f == player.GetNormalizedTime() );
        player.SetSpeed( -2.0f );
        player.Restart();
        ASSERT_FALSE( player.HasEnded() );
        ASSERT_TRUE( 3 == Play( player, 0.4f, 2, events ) );          // 0.75, 0.25, 0
        ASSERT_TRUE( 0.0 == player.GetTime() && player.HasEnded() );

        // ping-pong turns at the end: forward 0, 0.25, 0.75, then back over 0.75
        player.SetSpeed( 1.0f );
        player.SetLoopMode( ANIMATIONLOOPMODE_PINGPONG );
        player.Restart();
        events.Clear();
        player.Advance( 1.5f, &events, GUCEF_NULL );
        ASSERT_TRUE( 4 == events.GetCount() );
        ASSERT_TRUE( fabs( player.GetTime() - 0.5 ) < 1.0e-6 );
        ASSERT_FALSE( player.HasEnded() );
        CPose pose( skeleton->GetBoneCount() );
        ASSERT_TRUE( player.Evaluate( pose ) && fabsf( PoseTime( pose ) - 0.5f ) < 1.0e-3f );
        player.Advance( 0.7f, &events, GUCEF_NULL );                  // turns at the start
        ASSERT_TRUE( fabs( player.GetTime() - 0.2 ) < 1.0e-6 );

        // clamp-forever stays at the end without ending
        player.SetLoopMode( ANIMATIONLOOPMODE_CLAMPFOREVER );
        player.Restart();
        player.Advance( 3.0f, GUCEF_NULL, GUCEF_NULL );
        ASSERT_TRUE( 1.0 == player.GetTime() );
        ASSERT_FALSE( player.HasEnded() );

        // a range: loops between 0.2 and 0.8, so the event at 0 never fires
        player.SetLoopMode( ANIMATIONLOOPMODE_LOOP );
        ASSERT_FALSE( player.SetRange( 0.8f, 0.2f ) );
        ASSERT_FALSE( player.SetRange( 0.2f, 1.5f ) );
        ASSERT_TRUE( player.SetRange( 0.2f, 0.8f ) );
        player.Restart();
        ASSERT_TRUE( fabs( player.GetTime() - 0.2 ) < 1.0e-6 );
        ASSERT_TRUE( 6 == Play( player, 0.1f, 18, events ) );          // three loops of 0.25 and 0.75
        ASSERT_TRUE( player.GetTime() >= player.GetRangeStart() && player.GetTime() <= player.GetRangeEnd() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Player: Scrubbing fires no events unless asked; weights, sources and overflow" )
    try
    {
        ASSERT_TRUE( ready );
        CAnimationEventBuffer events;
        CAnimationPlayer player;
        ASSERT_TRUE( player.Bind( plain ) );
        events.Clear();
        player.SetTime( 0.8 );
        player.Advance( 0.0f, &events, GUCEF_NULL );
        ASSERT_TRUE( 0 == events.GetCount() );
        player.SetTime( 0.1, &events );                                 // back over 0.75 and 0.25
        ASSERT_TRUE( 2 == events.GetCount() );
        player.SetTime( 5.0 );
        ASSERT_TRUE( 1.0 == player.GetTime() );

        // a source below the trigger weight fires nothing; above it the records carry weight and source
        player.Restart();
        player.SetSourceId( 7 );
        events.Clear();
        player.Advance( 0.5f, &events, GUCEF_NULL, 0.4f );
        ASSERT_TRUE( 0 == events.GetCount() );
        player.Restart();
        player.Advance( 0.5f, &events, GUCEF_NULL, 0.6f );
        ASSERT_TRUE( 2 == events.GetCount() );
        ASSERT_TRUE( 0.6f == events.GetRecord( 0 ).weight && 7 == events.GetRecord( 0 ).source );
        ASSERT_TRUE( events.GetRecord( 0 ).clip == plain->GetClip().GetPointerAlways() );
        ASSERT_TRUE( CAnimationGlobal::Instance()->GetNameTable().GetName( events.GetRecord( 1 ).id ) == "step" );

        // a full buffer counts the rest and never grows
        CAnimationEventBuffer small( 2 );
        player.Restart();
        player.Advance( 10.4f, &small, GUCEF_NULL );
        ASSERT_TRUE( 2 == small.GetCount() && 2 == small.GetCapacity() );
        ASSERT_TRUE( small.GetOverflowCount() == LoopCrossings( 0.0, 10.4, true ) - 2 );
        ASSERT_TRUE( small.GetTotalOverflowCount() == small.GetOverflowCount() );
        small.Clear();
        ASSERT_TRUE( 0 == small.GetOverflowCount() && 0 == small.GetCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Player: Root motion over 1000 loops equals loops times the net motion without drift" )
    try
    {
        ASSERT_TRUE( ready );
        CAnimationEventBuffer events;
        CRootMotionAccumulator root;
        CAnimationPlayer player;
        ASSERT_TRUE( player.Bind( straight ) );
        ASSERT_TRUE( ROOTMOTIONMODE_EXTRACT == player.GetRootMotionMode() );
        Play( player, 1.0f / 30.0f, 30000, events, &root );
        const SRootMotionSample total = root.GetTotal();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestPlayer: 1000 loops in 30000 updates: x " << total.x << " m (2000 expected), z " << total.z );
        ASSERT_TRUE( fabsf( total.x - 2000.0f ) < 1.0e-2f && fabsf( total.z ) < 1.0e-3f && fabsf( total.yaw ) < 1.0e-6f );
        ASSERT_TRUE( fabsf( player.GetRootMotionTotal().x - 2000.0f ) < 1.0e-2f );

        // one update of 1000 loops and a quarter
        player.Restart();
        root.ResetTotal();
        root.Begin();
        player.Advance( 1000.25f, GUCEF_NULL, &root );
        root.End();
        ASSERT_TRUE( fabsf( root.GetTotal().x - 2000.5f ) < 1.0e-3f );
        ASSERT_TRUE( fabsf( player.GetLastRootMotionDelta().x - 2000.5f ) < 1.0e-3f );

        // backward plays the motion backward
        player.SetSpeed( -1.0f );
        player.Restart();
        player.Advance( 3.5f, GUCEF_NULL, GUCEF_NULL );
        ASSERT_TRUE( fabsf( player.GetRootMotionTotal().x + 7.0f ) < 1.0e-4f );

        // in place reports nothing, the total is still kept
        player.SetSpeed( 1.0f );
        player.Restart();
        player.SetRootMotionMode( ROOTMOTIONMODE_IN_PLACE );
        root.Begin();
        player.Advance( 0.5f, GUCEF_NULL, &root );
        ASSERT_FALSE( root.HasDelta() );
        ASSERT_TRUE( fabsf( player.GetRootMotionTotal().x - 1.0f ) < 1.0e-5f );

        // a turning clip: four loops are a full circle and come back to the start
        ASSERT_TRUE( player.Bind( turning ) );
        Play( player, 1.0f / 60.0f, 240, events );
        SRootMotionSample circle = player.GetRootMotionTotal();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestPlayer: four quarter-turn loops end at x " << circle.x << " z " << circle.z << " yaw " << circle.yaw );
        ASSERT_TRUE( fabsf( circle.x ) < 1.0e-3f && fabsf( circle.z ) < 1.0e-3f && fabsf( circle.yaw - 2.0f * Pi ) < 1.0e-4f );
        player.Restart();
        player.Advance( 4.0f, GUCEF_NULL, GUCEF_NULL );
        circle = player.GetRootMotionTotal();
        ASSERT_TRUE( fabsf( circle.x ) < 1.0e-4f && fabsf( circle.z ) < 1.0e-4f );
        const SRootMotionSample at = player.GetRootMotionAt( 1.0 );         // one loop: 1 m forward, turned a quarter
        ASSERT_TRUE( fabsf( at.z - 1.0f ) < 1.0e-5f && fabsf( at.x ) < 1.0e-5f && fabsf( at.yaw - 0.5f * Pi ) < 1.0e-5f );
        const SRootMotionSample two = player.GetRootMotionAt( 2.0 );        // then 1 m along +X
        ASSERT_TRUE( fabsf( two.z - 1.0f ) < 1.0e-5f && fabsf( two.x - 1.0f ) < 1.0e-5f );

        // the accumulator blends deltas by weight and repeats in closed form
        SRootMotionSample a;
        a.x = 1.0f;
        SRootMotionSample b;
        b.z = 2.0f;
        b.yaw = 1.0f;
        root.Begin();
        root.Add( a, 0.25f );
        root.Add( b, 0.75f );
        root.Add( b, 0.0f );
        const SRootMotionSample blend = root.GetDelta();
        ASSERT_TRUE( fabsf( blend.x - 0.25f ) < 1.0e-6f && fabsf( blend.z - 1.5f ) < 1.0e-6f && fabsf( blend.yaw - 0.75f ) < 1.0e-6f );
        const SRootMotionSample repeated = CRootMotionAccumulator::Repeat( b, 7.0 );
        SRootMotionSample composed;
        for ( UInt32 i=0; i<7; ++i )
            composed = CRootMotionAccumulator::Compose( composed, b );
        ASSERT_TRUE( fabsf( repeated.x - composed.x ) < 1.0e-4f && fabsf( repeated.z - composed.z ) < 1.0e-4f && fabsf( repeated.yaw - composed.yaw ) < 1.0e-5f );
        const SRootMotionSample back = CRootMotionAccumulator::Compose( repeated, CRootMotionAccumulator::Repeat( b, -7.0 ) );
        ASSERT_TRUE( fabsf( back.x ) < 1.0e-4f && fabsf( back.z ) < 1.0e-4f && fabsf( back.yaw ) < 1.0e-5f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Player: Apply to root moves the root bones; EvaluateAt is a pure function of t" )
    try
    {
        ASSERT_TRUE( ready );
        CAnimationPlayer player;
        ASSERT_TRUE( player.Bind( straight ) );
        player.SetRootMotionMode( ROOTMOTIONMODE_APPLY_TO_ROOT );
        player.Advance( 2.25f, GUCEF_NULL, GUCEF_NULL );
        const UInt32 boneCount = straightSkeleton->GetBoneCount();
        CPose pose( boneCount );
        ASSERT_TRUE( player.Evaluate( pose ) );
        ASSERT_TRUE( fabsf( pose.GetTranslation( 0 ).x - 4.5f ) < 1.0e-4f && fabsf( pose.GetTranslation( 0 ).y - 1.0f ) < 1.0e-5f );
        ASSERT_TRUE( fabsf( pose.GetTranslation( 1 ).x ) < 1.0e-6f );
        ASSERT_TRUE( player.EvaluateAt( 2.25, pose ) && fabsf( pose.GetTranslation( 0 ).x - 4.5f ) < 1.0e-4f );
        player.SetRootMotionMode( ROOTMOTIONMODE_EXTRACT );
        ASSERT_TRUE( player.Evaluate( pose ) && fabsf( pose.GetTranslation( 0 ).x ) < 1.0e-6f );

        // pure in t: the same pose for any order of calls, with warm or fresh cursors, and the pose of playing there
        static const Float64 times[] = { 0.37, 3.91, 0.02, 0.37, 2.5, 1.999, 0.37 };
        CAnimationPlayer fresh;
        CPose a( boneCount );
        CPose b( boneCount );
        CPose first( boneCount );
        ASSERT_TRUE( player.EvaluateAt( 0.37, first ) );
        for ( UInt32 i=0; i<sizeof( times ) / sizeof( times[ 0 ] ); ++i )
        {
            ASSERT_TRUE( fresh.Bind( straight ) );
            ASSERT_TRUE( player.EvaluateAt( times[ i ], a ) );
            ASSERT_TRUE( fresh.EvaluateAt( times[ i ], b ) );
            for ( UInt32 k=0; k<boneCount; ++k )
            {
                const TQuaternion& qa = a.GetRotation( k );
                const TQuaternion& qb = b.GetRotation( k );
                ASSERT_TRUE( qa.x == qb.x && qa.y == qb.y && qa.z == qb.z && qa.w == qb.w );
            }
            if ( 0.37 == times[ i ] )
                ASSERT_TRUE( a.GetRotation( 1 ).x == first.GetRotation( 1 ).x && a.GetRotation( 1 ).w == first.GetRotation( 1 ).w );
        }
        ASSERT_TRUE( fabs( player.GetTime() - 0.25 ) < 1.0e-6 );        // the play state did not change

        // EvaluateAt( t ) equals advancing to t, also with root motion applied
        CAnimationPlayer ticking;
        ASSERT_TRUE( ticking.Bind( straight ) );
        ticking.SetRootMotionMode( ROOTMOTIONMODE_APPLY_TO_ROOT );
        for ( UInt32 i=0; i<77; ++i )
            ticking.Advance( 0.031f, GUCEF_NULL, GUCEF_NULL );
        const Float64 t = 77.0 * static_cast< Float64 >( 0.031f );
        ASSERT_TRUE( ticking.Evaluate( a ) );
        ASSERT_TRUE( ticking.EvaluateAt( t, b ) );
        ASSERT_TRUE( fabsf( PoseTime( a ) - PoseTime( b ) ) < 1.0e-4f );
        ASSERT_TRUE( ( a.GetTranslation( 0 ) - b.GetTranslation( 0 ) ).GetLength() < 1.0e-4f );

        // ping-pong and once positions
        ticking.SetLoopMode( ANIMATIONLOOPMODE_PINGPONG );
        ASSERT_TRUE( fabs( ticking.GetPositionAt( 1.25 ) - 0.75 ) < 1.0e-9 && fabs( ticking.GetPositionAt( 2.25 ) - 0.25 ) < 1.0e-9 );
        ticking.SetLoopMode( ANIMATIONLOOPMODE_ONCE );
        ASSERT_TRUE( 1.0 == ticking.GetPositionAt( 7.0 ) && 0.0 == ticking.GetPositionAt( -1.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Player: Playing with events and root motion allocates nothing once warm" )
    try
    {
        ASSERT_TRUE( ready );
        CAnimationEventBuffer events;
        CRootMotionAccumulator root;
        CAnimationPlayer players[ 3 ];
        ASSERT_TRUE( players[ 0 ].Bind( straight ) );
        ASSERT_TRUE( players[ 1 ].Bind( turning ) );
        ASSERT_TRUE( players[ 2 ].Bind( plain ) );
        players[ 1 ].SetRootMotionMode( ROOTMOTIONMODE_APPLY_TO_ROOT );
        players[ 2 ].SetLoopMode( ANIMATIONLOOPMODE_PINGPONG );
        players[ 2 ].SetSpeed( -1.3f );
        CPose pose( skeleton->GetBoneCount() );
        bool ok = true;
        UInt32 fired = 0;
        UInt32 allocations = 0;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            if ( 1 == pass )
                StartCountingAllocations();
            for ( UInt32 i=0; i<1000; ++i )
            {
                events.Clear();
                root.Begin();
                for ( UInt32 p=0; p<3; ++p )
                {
                    players[ p ].Advance( 0.0173f * static_cast< Float32 >( 1 + i % 5 ), &events, &root, 0.5f + 0.25f * static_cast< Float32 >( p ) );
                    ok = ok && players[ p ].Evaluate( pose );
                    ok = ok && players[ p ].EvaluateAt( 0.011 * static_cast< Float64 >( i ), pose );
                }
                root.End();
                fired += events.GetCount();
                if ( 0 == i % 100 )
                    players[ 0 ].SetTime( 0.9, &events );
            }
            if ( 1 == pass )
                allocations = StopCountingAllocations();
        }
        ASSERT_TRUE( ok );
        ASSERT_TRUE( fired > 0 );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestPlayer: allocations while playing warm: " << allocations << " (" << fired << " events)" );
        ASSERT_TRUE( 0 == allocations );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
