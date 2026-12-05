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

#include "TestClipQuality.h"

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
typedef CClipQualityAnalyzer TAnalyzer;

static const Float32 Pi = 3.14159265f;

/*-------------------------------------------------------------------------*/

template < typename T >
static CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

/** A horizontal tail of 'count' bones along -Z from a root at 0.5 m */
static TSkeletonDefinitionPtr
MakeTail( UInt32 count )
{
    CTestRig rig;
    rig.AddAt( "root", "", TVector( 0.0f, 0.5f, 0.0f ), TQuaternion() );
    CORE::CString parent = "root";
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString name = "tail" + CORE::ToString( i );
        rig.AddAt( name, parent, TVector( 0.0f, 0.5f, -0.1f * static_cast< Float32 >( i ) ), TQuaternion() );
        parent = name;
    }
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    const TSkeletonDefinitionPtr skeletonPtr = Share( skeleton );
    if ( !rig.Build( *skeleton, "test/qualitytail" ) )
        return TSkeletonDefinitionPtr();
    return skeletonPtr;
}

/*-------------------------------------------------------------------------*/

/** A humanoid with legs whose bones are named after their roles, and its humanoid mapping with the reference corrections */
static TSkeletonDefinitionPtr
MakeHumanoid( TRigMappingPtr& mappingPtr )
{
    STestBodyOptions options;
    options.fingers = false;
    CTestRig rig;
    TTestRoleMap bones;
    AddTestBody( rig, options, bones );
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    const TSkeletonDefinitionPtr skeletonPtr = Share( skeleton );
    if ( !rig.Build( *skeleton, "test/qualitybody" ) )
        return TSkeletonDefinitionPtr();
    CRigMapping* mapping = GUCEF_NEW CRigMapping();
    mappingPtr = Share( mapping );
    mapping->SetSkeleton( *skeleton );
    CRigMapping::SBinding& binding = mapping->GetOrAddBinding( "humanoid" );
    for ( TTestRoleMap::const_iterator i = bones.begin(); i != bones.end(); ++i )
        if ( skeleton->FindBone( (*i).second ) >= 0 )
            binding.roles[ (*i).first ] = (*i).second;
    if ( !CReferencePoseSolver().Solve( *skeleton, CAnimationGlobal::Instance()->GetRigProfileRegistry(), *mapping ) )
        return TSkeletonDefinitionPtr();
    return skeletonPtr;
}

/*-------------------------------------------------------------------------*/

/** A skeleton space clip of 'seconds' at 30 samples per second */
static CAnimationClip*
MakeClip( const char* name, Float32 seconds, bool loop )
{
    CAnimationClip* clip = GUCEF_NEW CAnimationClip();
    clip->GetInfo().name = name;
    clip->GetInfo().duration = seconds;
    clip->GetInfo().frameRate = 30.0f;
    clip->GetInfo().loop = loop;
    clip->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
    return clip;
}

/*-------------------------------------------------------------------------*/

/** Turns a bone from its bind rotation about a model axis, linearly from 0 to 'degrees' over 'samples' samples */
static bool
AddTurn( CAnimationClip& clip, const CSkeletonDefinition& skeleton, const CORE::CString& bone, const TVector& axis, Float32 degrees, UInt32 samples )
{
    const Int32 index = skeleton.FindBone( bone );
    if ( index < 0 )
        return false;
    const TQuaternion bind = skeleton.GetBone( (UInt32) index ).bindLocal.rotation;
    GUCEF::vector< TQuaternion > values( samples );
    for ( UInt32 f=0; f<samples; ++f )
        values[ f ] = bind * CProceduralSetup::AxisAngle( axis.Normalized(), degrees * Pi / 180.0f * static_cast< Float32 >( f ) / static_cast< Float32 >( samples - 1 ) );
    CRotationTrack track;
    return track.SetUniform( 30.0f, &values[ 0 ], samples ) && clip.AddRotationTrack( bone, track );
}

/*-------------------------------------------------------------------------*/

/** Moves a bone from its bind place by 'offset' over 'samples' samples, linearly */
static bool
AddMove( CAnimationClip& clip, const CSkeletonDefinition& skeleton, const CORE::CString& bone, const TVector& offset, UInt32 samples )
{
    const Int32 index = skeleton.FindBone( bone );
    if ( index < 0 )
        return false;
    const TVector bind = skeleton.GetBone( (UInt32) index ).bindLocal.position;
    GUCEF::vector< TVector > values( samples );
    for ( UInt32 f=0; f<samples; ++f )
        values[ f ] = bind + offset * ( static_cast< Float32 >( f ) / static_cast< Float32 >( samples - 1 ) );
    CVectorTrack track;
    return track.SetUniform( 30.0f, &values[ 0 ], samples ) && clip.AddTranslationTrack( bone, track );
}

/*-------------------------------------------------------------------------*/

/** Root motion from 0 to (x, z, yaw) over 'samples' samples, linearly */
static bool
SetRootMotion( CAnimationClip& clip, Float32 x, Float32 z, Float32 yaw, UInt32 samples )
{
    GUCEF::vector< Float32 > xz( samples * 2 ), y( samples, 0.0f ), turn( samples );
    for ( UInt32 f=0; f<samples; ++f )
    {
        const Float32 share = static_cast< Float32 >( f ) / static_cast< Float32 >( samples - 1 );
        xz[ f * 2 ] = x * share;
        xz[ f * 2 + 1 ] = z * share;
        turn[ f ] = yaw * share;
    }
    return clip.GetRootMotion().Set( 30.0f, samples, &xz[ 0 ], &y[ 0 ], &turn[ 0 ], CRootMotionTrack::ROOTMOTIONFLAG_ALL & ~CRootMotionTrack::ROOTMOTIONFLAG_LOCK_FIRST_FRAME );
}

/*-------------------------------------------------------------------------*/

static const TAnalyzer::SFinding*
Find( const TAnalyzer::SResult& result, const char* code )
{
    for ( size_t i=0; i<result.findings.size(); ++i )
        if ( result.findings[ i ].code == code )
            return &result.findings[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

static bool
WasSkipped( const TAnalyzer::SResult& result, const char* code )
{
    for ( size_t i=0; i<result.skipped.size(); ++i )
        if ( 0 == result.skipped[ i ].HasSubstr( code ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformClipQualityTests( void )
{GUCEF_TRACE;

    const CRigProfileRegistry& profiles = CAnimationGlobal::Instance()->GetRigProfileRegistry();

    GUCEF_TESTFW_TESTCASE( "Clip quality: the check codes parse both ways; a baked slither loops without a pop or drift; a planted pop is found with its joint and angle, "
                           "within the threshold it is not; checks that need a mapping are skipped with the reason; a role space clip without a mapping is refused" )
    try
    {
        ASSERT_TRUE( CSerpentSlitherGenerator::TypeName == CORE::CString( "serpentSlither" ) );
        TAnalyzer::ECheck check;
        ASSERT_TRUE( TAnalyzer::ParseCheckCode( "foot-sliding", check ) && TAnalyzer::CHECK_FOOT_SLIDING == check );
        ASSERT_TRUE( CORE::CString( "root-drift" ) == TAnalyzer::GetCheckCode( TAnalyzer::CHECK_ROOT_DRIFT ) );
        ASSERT_FALSE( TAnalyzer::ParseCheckCode( "no-such-check", check ) );

        const TSkeletonDefinitionPtr tail = MakeTail( 10 );
        ASSERT_TRUE( !tail.IsNULL() );
        const TAnalyzer analyzer( profiles );
        TAnalyzer::SResult result;

        // a slither of the whole tail: the last frame is the first, the root moves by root motion only
        CORE::CDataNode settings;
        CORE::CDataNode* bones = settings.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        for ( UInt32 i=0; i<10; ++i )
            bones->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( "tail" + CORE::ToString( i ) ) );
        CSerpentSlitherGenerator slither;
        CAnimationClip* slithered = GUCEF_NEW CAnimationClip();
        const TAnimationClipPtr slitherPtr = Share( slithered );
        ASSERT_TRUE( slither.LoadConfig( settings ) && slither.Generate( tail.GetPointerAlways(), GUCEF_NULL, GUCEF_NULL, *slithered ) );
        ASSERT_TRUE( analyzer.Analyze( slitherPtr, tail, TRigMappingPtr(), TAnalyzer::SSettings(), result ) );
        ASSERT_TRUE( result.findings.empty() && result.samples > 10 && 1.0f == result.height );
        ASSERT_TRUE( WasSkipped( result, "joint-limit" ) && WasSkipped( result, "foot-sliding" ) );

        // a loop whose tail3 ends 30 degrees from where it starts
        CAnimationClip* popped = MakeClip( "pop", 1.0f, true );
        const TAnimationClipPtr poppedPtr = Share( popped );
        ASSERT_TRUE( AddTurn( *popped, *tail, "tail3", TVector( 0.0f, 1.0f, 0.0f ), 30.0f, 31 ) );
        ASSERT_TRUE( analyzer.Analyze( poppedPtr, tail, TRigMappingPtr(), TAnalyzer::SSettings(), result ) );
        const TAnalyzer::SFinding* pop = Find( result, "loop-pop" );
        ASSERT_TRUE( GUCEF_NULL != pop && "error" == pop->severity && !pop->joints.empty() && "tail3" == pop->joints[ 0 ] );
        ASSERT_TRUE( fabsf( pop->value - 30.0f ) < 0.1f && 5.0f == pop->limit && "degrees" == pop->unit && 2 == pop->times.size() );
        // the joints below move with it, but only the joint that pops is named
        ASSERT_TRUE( 1 == pop->joints.size() );
        TAnalyzer::SSettings lenient;
        lenient.loopPopDegrees = 45.0f;
        lenient.loopPopRelative = 2.0f;
        ASSERT_TRUE( analyzer.Analyze( poppedPtr, tail, TRigMappingPtr(), lenient, result ) && GUCEF_NULL == Find( result, "loop-pop" ) );
        // only the checks asked for
        TAnalyzer::SSettings onlyDrift;
        onlyDrift.checks = TAnalyzer::CHECK_ROOT_DRIFT;
        ASSERT_TRUE( analyzer.Analyze( poppedPtr, tail, TRigMappingPtr(), onlyDrift, result ) && result.findings.empty() && result.skipped.empty() );
        // the same clip as a one-shot has no loop to pop
        popped->GetInfo().loop = false;
        ASSERT_TRUE( analyzer.Analyze( poppedPtr, tail, TRigMappingPtr(), TAnalyzer::SSettings(), result ) && GUCEF_NULL == Find( result, "loop-pop" ) && WasSkipped( result, "loop-pop" ) );

        CAnimationClip* role = MakeClip( "role", 1.0f, true );
        role->GetInfo().space = ANIMATIONCLIPSPACE_ROLE;
        role->GetInfo().profileId = "serpent";
        ASSERT_FALSE( analyzer.Analyze( Share( role ), tail, TRigMappingPtr(), TAnalyzer::SSettings(), result ) );
        ASSERT_TRUE( !result.problem.IsNULLOrEmpty() );
        ASSERT_FALSE( analyzer.Analyze( TAnimationClipPtr(), tail, TRigMappingPtr(), TAnalyzer::SSettings(), result ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Clip quality: an in place clip whose root wanders drifts, a looping clip with root motion that turns drifts in heading, a straight one does not" )
    try
    {
        const TSkeletonDefinitionPtr tail = MakeTail( 4 );
        ASSERT_TRUE( !tail.IsNULL() );
        const TAnalyzer analyzer( profiles );
        TAnalyzer::SResult result;
        CAnimationClip* wander = MakeClip( "wander", 1.0f, false );
        const TAnimationClipPtr wanderPtr = Share( wander );
        ASSERT_TRUE( AddMove( *wander, *tail, "root", TVector( 0.3f, 0.2f, 0.4f ), 31 ) );
        ASSERT_TRUE( analyzer.Analyze( wanderPtr, tail, TRigMappingPtr(), TAnalyzer::SSettings(), result ) );
        const TAnalyzer::SFinding* drift = Find( result, "root-drift" );
        // along the ground only: the rise of 0.2 does not count
        ASSERT_TRUE( GUCEF_NULL != drift && "root" == drift->joints[ 0 ] && fabsf( drift->value - 0.5f ) < 1.0e-3f && "units" == drift->unit );

        CAnimationClip* turning = MakeClip( "turning", 1.0f, true );
        const TAnimationClipPtr turningPtr = Share( turning );
        ASSERT_TRUE( SetRootMotion( *turning, 0.0f, 1.0f, 0.5f, 31 ) );
        ASSERT_TRUE( analyzer.Analyze( turningPtr, tail, TRigMappingPtr(), TAnalyzer::SSettings(), result ) );
        drift = Find( result, "root-drift" );
        ASSERT_TRUE( GUCEF_NULL != drift && "degrees" == drift->unit && fabsf( drift->value - 0.5f * 180.0f / Pi ) < 0.1f );

        CAnimationClip* straight = MakeClip( "straight", 1.0f, true );
        const TAnimationClipPtr straightPtr = Share( straight );
        ASSERT_TRUE( SetRootMotion( *straight, 0.0f, 1.0f, 0.0f, 31 ) );
        ASSERT_TRUE( analyzer.Analyze( straightPtr, tail, TRigMappingPtr(), TAnalyzer::SSettings(), result ) && result.findings.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Clip quality: a foot that slides while the hips move in place is found, the same motion with matching root motion is not; "
                           "a foot turned past the swing limit of its role is found by bone and role, a small turn is not, a bind pose outside a limit that the clip does not touch is not" )
    try
    {
        TRigMappingPtr mapping;
        const TSkeletonDefinitionPtr body = MakeHumanoid( mapping );
        ASSERT_TRUE( !body.IsNULL() && !mapping.IsNULL() );
        CRigMapping::TStringVector feet;
        ASSERT_TRUE( mapping->GetBonesOfRole( "humanoid", "LeftFoot", feet ) && 1 == feet.size() );
        const CORE::CString leftFoot = feet[ 0 ];
        CRigMapping::TStringVector hips;
        ASSERT_TRUE( mapping->GetBonesOfRole( "humanoid", "Hips", hips ) && 1 == hips.size() );
        const TAnalyzer analyzer( profiles );
        TAnalyzer::SResult result;

        // the whole body glides forward 0.4 m: both feet slide in their contact
        CAnimationClip* glide = MakeClip( "glide", 1.0f, false );
        const TAnimationClipPtr glidePtr = Share( glide );
        ASSERT_TRUE( AddMove( *glide, *body, hips[ 0 ], TVector( 0.0f, 0.0f, 0.4f ), 31 ) );
        ASSERT_TRUE( analyzer.Analyze( glidePtr, body, mapping, TAnalyzer::SSettings(), result ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestClipQuality: the body is " << result.height << " high" );
        ASSERT_TRUE( result.height > 1.0f && result.height < 2.5f );
        const TAnalyzer::SFinding* slide = Find( result, "foot-sliding" );
        ASSERT_TRUE( GUCEF_NULL != slide && 2 == slide->joints.size() && fabsf( slide->value - 0.4f ) < 1.0e-3f && !slide->times.empty() && 0.0f == slide->times[ 0 ] );
        ASSERT_TRUE( GUCEF_NULL != Find( result, "root-drift" ) );
        ASSERT_FALSE( WasSkipped( result, "foot-sliding" ) );

        // root motion that takes the body back keeps the feet where they are
        CAnimationClip* walk = MakeClip( "walk", 1.0f, false );
        const TAnimationClipPtr walkPtr = Share( walk );
        ASSERT_TRUE( AddMove( *walk, *body, hips[ 0 ], TVector( 0.0f, 0.0f, 0.4f ), 31 ) && SetRootMotion( *walk, 0.0f, -0.4f, 0.0f, 31 ) );
        ASSERT_TRUE( analyzer.Analyze( walkPtr, body, mapping, TAnalyzer::SSettings(), result ) && GUCEF_NULL == Find( result, "foot-sliding" ) );

        // the foot turned 100 degrees about the side axis leaves its swing cone of 50 by 30 degrees, not at the start
        CAnimationClip* kick = MakeClip( "kick", 1.0f, false );
        const TAnimationClipPtr kickPtr = Share( kick );
        ASSERT_TRUE( AddTurn( *kick, *body, leftFoot, TVector( 1.0f, 0.0f, 0.0f ), 100.0f, 31 ) );
        ASSERT_TRUE( analyzer.Analyze( kickPtr, body, mapping, TAnalyzer::SSettings(), result ) );
        const TAnalyzer::SFinding* limit = Find( result, "joint-limit" );
        ASSERT_TRUE( GUCEF_NULL != limit && "warning" == limit->severity && !limit->joints.empty() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestClipQuality: joint-limit " << limit->joints[ 0 ] << " of " << limit->joints.size() << " by " << limit->value << " degrees, first at " << limit->times.front() << " s" );
        ASSERT_TRUE( 1 == limit->joints.size() );
        ASSERT_TRUE( limit->joints[ 0 ] == leftFoot + " (humanoid.LeftFoot)" && limit->value > 20.0f && limit->value < 100.0f );
        ASSERT_TRUE( !limit->times.empty() && limit->times.front() > 0.1f && limit->times.size() <= 8 );
        CAnimationClip* tap = MakeClip( "tap", 1.0f, false );
        const TAnimationClipPtr tapPtr = Share( tap );
        ASSERT_TRUE( AddTurn( *tap, *body, leftFoot, TVector( 1.0f, 0.0f, 0.0f ), 10.0f, 31 ) );
        ASSERT_TRUE( analyzer.Analyze( tapPtr, body, mapping, TAnalyzer::SSettings(), result ) && GUCEF_NULL == Find( result, "joint-limit" ) );
        ASSERT_FALSE( WasSkipped( result, "joint-limit" ) );

        // a bind pose that lies outside a limit is not the clip's doing: only the roles whose bones the clip turns are judged
        CRigMapping* turnedMapping = GUCEF_NEW CRigMapping( *mapping );
        const TRigMappingPtr turnedMappingPtr = Share( turnedMapping );
        turnedMapping->referenceCorrections[ leftFoot ] = CProceduralSetup::AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), 100.0f * Pi / 180.0f );
        ASSERT_TRUE( analyzer.Analyze( kickPtr, body, turnedMappingPtr, TAnalyzer::SSettings(), result ) && GUCEF_NULL != Find( result, "joint-limit" ) );
        CAnimationClip* other = MakeClip( "other", 1.0f, false );
        const TAnimationClipPtr otherPtr = Share( other );
        CRigMapping::TStringVector rightFoot;
        ASSERT_TRUE( mapping->GetBonesOfRole( "humanoid", "RightFoot", rightFoot ) && 1 == rightFoot.size() );
        ASSERT_TRUE( AddTurn( *other, *body, rightFoot[ 0 ], TVector( 1.0f, 0.0f, 0.0f ), 10.0f, 31 ) );
        ASSERT_TRUE( analyzer.Analyze( otherPtr, body, turnedMappingPtr, TAnalyzer::SSettings(), result ) && GUCEF_NULL == Find( result, "joint-limit" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
