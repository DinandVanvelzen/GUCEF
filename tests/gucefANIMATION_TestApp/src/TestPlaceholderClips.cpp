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

#include "TestRigSupport.h"
#include "TestPlaceholderClips.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

using namespace GUCEF;
using namespace GUCEF::ANIMATION;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

Float32
AngleDegrees( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b )
{
    Float32 dot = fabsf( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w );
    if ( dot > 1.0f )
        dot = 1.0f;
    return 2.0f * acosf( dot ) * 57.2957795f;
}

bool
IsFinite( const CPose& pose )
{
    for ( UInt32 b=0; b<pose.GetBoneCount(); ++b )
    {
        const MATH::TFloat32Quaternion& q = pose.GetRotation( b );
        const MATH::TFloat32Vector3D& p = pose.GetTranslation( b );
        const Float32 sum = q.x + q.y + q.z + q.w + p.x + p.y + p.z;
        if ( sum != sum || sum > 1.0e6f || sum < -1.0e6f )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPlaceholderClipTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "PlaceholderClips: every motion builds a valid humanoid role space clip labelled as a placeholder" )
    try
    {
        ASSERT_TRUE( CHumanoidPlaceholderClips::GetMotionCount() >= 8 );
        const char* const wanted[] = { "idle", "walk", "run", "wave", "dodge", "dodge-roll", "shoot", "jump" };
        for ( UInt32 w=0; w<8; ++w )
            ASSERT_TRUE( CHumanoidPlaceholderClips::FindMotion( wanted[ w ] ) >= 0 );
        ASSERT_TRUE( CHumanoidPlaceholderClips::FindMotion( "clips/humanoid/combat/dodge-roll.gucanim" ) == CHumanoidPlaceholderClips::FindMotion( "dodge-roll" ) );
        ASSERT_TRUE( CHumanoidPlaceholderClips::FindMotion( "Walk" ) == CHumanoidPlaceholderClips::FindMotion( "walk" ) );
        ASSERT_TRUE( CHumanoidPlaceholderClips::FindMotion( "moonwalk" ) < 0 );
        for ( UInt32 m=0; m<CHumanoidPlaceholderClips::GetMotionCount(); ++m )
        {
            CAnimationClip clip;
            ASSERT_TRUE( CHumanoidPlaceholderClips::Build( m, clip ) );
            const CAnimationClipInfo& info = clip.GetInfo();
            ASSERT_TRUE( ANIMATIONCLIPSPACE_ROLE == info.space && info.profileId == "humanoid" );
            ASSERT_TRUE( info.name.HasSubstr( "placeholder" ) >= 0 );
            bool tagged = false;
            for ( size_t t=0; t<info.tags.size(); ++t )
                tagged = tagged || info.tags[ t ] == CHumanoidPlaceholderClips::PlaceholderTag;
            ASSERT_TRUE( tagged );
            ASSERT_TRUE( info.duration > 0.0f && clip.GetTrackCount() >= 5 );
            ASSERT_TRUE( CHumanoidPlaceholderClips::FindMotion( CHumanoidPlaceholderClips::GetLibraryPath( m ) ) == (Int32) m );
            const bool upper = CHumanoidPlaceholderClips::IsUpperBodyMotion( m );
            ASSERT_TRUE( upper == ( clip.FindTrack( "Hips", ANIMATIONTRACKCHANNEL_ROTATION ) < 0 ) );
            ASSERT_TRUE( clip.FindTrack( "Spine", ANIMATIONTRACKCHANNEL_ROTATION ) >= 0 );
        }
        CAnimationClip none;
        ASSERT_TRUE( !CHumanoidPlaceholderClips::Build( CHumanoidPlaceholderClips::GetMotionCount(), none ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PlaceholderClips: the clips play retargeted on a humanoid skeleton: the wave raises the right arm, the walk moves forward, the shoot fires" )
    try
    {
        const CRigProfileRegistry registry;
        STestBodyOptions options;
        options.armDrop = 30.0f;
        CTestRig rig;
        TTestRoleMap expected;
        AddTestBody( rig, options, expected );
        CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
        const CORE::CTSharedPtr< CSkeletonDefinition, MT::CMutex > ownedSkeleton( skeleton );
        const TSkeletonDefinitionPtr skeletonPtr( ownedSkeleton );
        ASSERT_TRUE( rig.Build( *skeleton ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( CRigAutoMapper( registry ).Propose( *skeleton, proposal ) );
        CRigMapping* mapping = GUCEF_NEW CRigMapping( proposal.mapping );
        const CORE::CTSharedPtr< CRigMapping, MT::CMutex > ownedMapping( mapping );
        const TRigMappingPtr mappingPtr( ownedMapping );
        ASSERT_TRUE( CReferencePoseSolver().Solve( *skeleton, registry, *mapping ) );
        CAnimationBindingCache cache( registry );

        const Int32 rightUpperArm = skeleton->FindBone( expected[ "RightUpperArm" ] );
        ASSERT_TRUE( rightUpperArm >= 0 );
        const UInt32 boneCount = skeleton->GetBoneCount();
        CPose start( boneCount );
        CPose middle( boneCount );
        for ( UInt32 m=0; m<CHumanoidPlaceholderClips::GetMotionCount(); ++m )
        {
            const TAnimationClipPtr clip = CHumanoidPlaceholderClips::Create( m );
            ASSERT_TRUE( !clip.IsNULL() );
            TClipBindingPtr binding;
            ASSERT_TRUE( cache.ObtainClipBinding( clip, skeletonPtr, mappingPtr, binding ) );
            CAnimationPlayer player;
            ASSERT_TRUE( player.Bind( binding ) );
            player.SetLoopMode( clip->GetInfo().loop ? ANIMATIONLOOPMODE_LOOP : ANIMATIONLOOPMODE_ONCE );
            player.SetRootMotionMode( ROOTMOTIONMODE_EXTRACT );
            ASSERT_TRUE( player.EvaluateAt( 0.0, start ) && IsFinite( start ) );
            ASSERT_TRUE( player.EvaluateAt( 0.5 * clip->GetInfo().duration, middle ) && IsFinite( middle ) );
            const CORE::CString name = CHumanoidPlaceholderClips::GetMotionName( m );
            if ( "wave" == name )
            {
                // the arm is up at the middle of the wave and down at its start
                const Float32 turn = AngleDegrees( start.GetRotation( (UInt32) rightUpperArm ), middle.GetRotation( (UInt32) rightUpperArm ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestPlaceholderClips: wave turns the right upper arm by " << turn << " degrees" );
                ASSERT_TRUE( turn > 60.0f );
            }
            if ( "walk" == name || "run" == name )
            {
                const SRootMotionSample root = player.GetRootMotionAt( clip->GetInfo().duration );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestPlaceholderClips: " << name << " moves " << root.z << " m forward per cycle" );
                ASSERT_TRUE( root.z > 0.5f );
            }
            if ( "shoot" == name )
            {
                CAnimationEventBuffer events;
                player.Restart();
                player.Advance( clip->GetInfo().duration, &events, GUCEF_NULL );
                ASSERT_TRUE( events.GetCount() >= 1 );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
