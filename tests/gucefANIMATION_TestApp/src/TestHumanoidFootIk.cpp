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

#ifndef GUCEF_ANIMATION_CHUMANOIDFOOTIK_H
#include "gucefANIMATION_CHumanoidFootIk.h"
#define GUCEF_ANIMATION_CHUMANOIDFOOTIK_H
#endif /* GUCEF_ANIMATION_CHUMANOIDFOOTIK_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#include "TestRigSupport.h"

#include "TestHumanoidFootIk.h"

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

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Quaternion TQuaternion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Float32 kPi = 3.14159265358979f;

template < typename T >
static CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

/** The test humanoid, its mapping, a role space clip with two foot goal tracks and the binding of that clip */
struct SFootIkFixture
{
    TSkeletonDefinitionPtr skeleton;
    TRigMappingPtr mapping;
    TRetargetBindingPtr retarget;
    TAnimationClipPtr clipWithGoals;
    TAnimationClipPtr clipWithoutGoals;
    TClipBindingPtr bindingWithGoals;
    TClipBindingPtr bindingWithoutGoals;
    TVector rootReference;
    TVector leftFootRest;
    TVector rightFootRest;
    Float32 roleScale;                  /**< the model space length of one unit of role space offset */
    TVector leftGoalStart;              /**< model space targets: the left foot goal moves from start to end over the clip */
    TVector leftGoalEnd;
    TVector rightGoal;

    SFootIkFixture( void ) : skeleton(), mapping(), retarget(), clipWithGoals(), clipWithoutGoals(), bindingWithGoals(), bindingWithoutGoals(),
                             rootReference(), leftFootRest(), rightFootRest(), roleScale( 1.0f ), leftGoalStart(), leftGoalEnd(), rightGoal() {}
};

/*-------------------------------------------------------------------------*/

/** Role space offset that ScaleRoleOffset() turns into the model space point 'target' */
static TVector
ToRoleOffset( const SFootIkFixture& fixture, const TVector& target )
{
    return ( target - fixture.rootReference ) * ( 1.0f / fixture.roleScale );
}

/*-------------------------------------------------------------------------*/

static bool
AddGoalTracks( CAnimationClip& clip, bool isLeft, const TVector& start, const TVector& end )
{
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float32 values[ 2 ] = { c == 0 ? start.x : ( c == 1 ? start.y : start.z ), c == 0 ? end.x : ( c == 1 ? end.y : end.z ) };
        CScalarTrack track;
        if ( !track.SetUniform( 1.0f, values, 2 ) || !clip.AddScalarTrack( CHumanoidFootIk::GetGoalTrackName( isLeft, c ), track ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
MakeFixture( SFootIkFixture& fixture )
{
    CTestRig rig;
    STestBodyOptions options;
    options.generic = false;
    options.fingers = false;
    TTestRoleMap bones;
    AddTestBody( rig, options, bones );
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    fixture.skeleton = Share( skeleton );
    if ( !rig.Build( *skeleton, "test/footik" ) )
        return false;
    CRigMapping* mapping = GUCEF_NEW CRigMapping();
    fixture.mapping = Share( mapping );
    mapping->SetSkeleton( *skeleton );
    CRigMapping::SBinding& binding = mapping->GetOrAddBinding( "humanoid" );
    TTestRoleMap::const_iterator i = bones.begin();
    while ( i != bones.end() )
    {
        if ( skeleton->FindBone( (*i).second ) >= 0 )
            binding.roles[ (*i).first ] = (*i).second;
        ++i;
    }
    const CRigProfileRegistry registry;
    if ( !CReferencePoseSolver().Solve( *skeleton, registry, *mapping ) )
        return false;
    fixture.retarget = CRetargeter( registry ).Bind( "humanoid", *skeleton, *mapping );
    if ( fixture.retarget.IsNULL() )
        return false;

    // the reference pose: the origin of the goals
    CPose rest( skeleton->GetBoneCount() );
    fixture.retarget->GetRestPose( rest );
    CModelSpacePose restModel( skeleton->GetBoneCount() );
    if ( !CTransformHierarchySolver::LocalToModel( *skeleton, rest, restModel ) )
        return false;
    const Int32 hips = skeleton->FindBone( bones[ "Hips" ] );
    const Int32 leftFoot = skeleton->FindBone( bones[ "LeftFoot" ] );
    const Int32 rightFoot = skeleton->FindBone( bones[ "RightFoot" ] );
    if ( hips < 0 || leftFoot < 0 || rightFoot < 0 )
        return false;
    fixture.rootReference = restModel.GetTranslation( (UInt32) hips );
    fixture.leftFootRest = restModel.GetTranslation( (UInt32) leftFoot );
    fixture.rightFootRest = restModel.GetTranslation( (UInt32) rightFoot );
    fixture.roleScale = fixture.retarget->ScaleRoleOffset( TVector( 1.0f, 0.0f, 0.0f ) ).GetLength();
    if ( !( fixture.roleScale > 0.0f ) )
        return false;
    fixture.leftGoalStart = fixture.leftFootRest + TVector( 0.0f, 0.05f, 0.03f );
    fixture.leftGoalEnd = fixture.leftFootRest + TVector( 0.0f, 0.15f, 0.03f );
    fixture.rightGoal = fixture.rightFootRest + TVector( 0.0f, 0.1f, -0.02f );

    // a skeleton space clip that bends the left leg, converted to role space
    CAnimationClip source;
    CAnimationClipInfo& info = source.GetInfo();
    info.name = "footik";
    info.duration = 1.0f;
    info.frameRate = 1.0f;
    info.loop = true;
    info.space = ANIMATIONCLIPSPACE_SKELETON;
    info.skeletonId = skeleton->GetId();
    info.skeletonHash = skeleton->GetContentHash();
    static const char* const legRoles[] = { "LeftUpperLeg", "LeftLowerLeg" };
    static const Float32 legDegrees[] = { -20.0f, 30.0f };
    for ( UInt32 l=0; l<2; ++l )
    {
        const Int32 bone = skeleton->FindBone( bones[ legRoles[ l ] ] );
        if ( bone < 0 )
            return false;
        const TQuaternion local = ( CProceduralSetup::AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), legDegrees[ l ] * kPi / 180.0f ) *
                                    skeleton->GetBone( (UInt32) bone ).bindLocal.rotation ).Normalized();
        const TQuaternion values[ 2 ] = { local, local };
        CRotationTrack track;
        if ( !track.SetUniform( 1.0f, values, 2 ) || !source.AddRotationTrack( skeleton->GetBone( (UInt32) bone ).name, track ) )
            return false;
    }
    CAnimationClip roleClip;
    if ( !CRetargeter( registry ).ToRoleSpace( source, *skeleton, *mapping, "", roleClip ) )
        return false;
    fixture.clipWithoutGoals = Share( GUCEF_NEW CAnimationClip( roleClip ) );
    if ( !AddGoalTracks( roleClip, true, ToRoleOffset( fixture, fixture.leftGoalStart ), ToRoleOffset( fixture, fixture.leftGoalEnd ) ) ||
         !AddGoalTracks( roleClip, false, ToRoleOffset( fixture, fixture.rightGoal ), ToRoleOffset( fixture, fixture.rightGoal ) ) ||
         !roleClip.Validate() )
        return false;
    fixture.clipWithGoals = Share( GUCEF_NEW CAnimationClip( roleClip ) );

    CClipBinding* withGoals = GUCEF_NEW CClipBinding();
    fixture.bindingWithGoals = Share( withGoals );
    CClipBinding* withoutGoals = GUCEF_NEW CClipBinding();
    fixture.bindingWithoutGoals = Share( withoutGoals );
    return withGoals->Bind( fixture.clipWithGoals, fixture.skeleton, fixture.retarget ) &&
           withoutGoals->Bind( fixture.clipWithoutGoals, fixture.skeleton, fixture.retarget );
}

/*-------------------------------------------------------------------------*/

static Int32
BoneOfRole( const CSkeletonDefinition& skeleton, const CRigMapping& mapping, const char* role )
{
    const CRigMapping::SBinding* binding = mapping.FindBinding( "humanoid" );
    if ( GUCEF_NULL == binding )
        return -1;
    CRigMapping::TRoleToBoneMap::const_iterator i = binding->roles.find( role );
    return i == binding->roles.end() ? -1 : skeleton.FindBone( (*i).second );
}

/*-------------------------------------------------------------------------*/

static Float32
Distance( const TVector& a, const TVector& b )
{
    return ( a - b ).GetLength();
}

/*-------------------------------------------------------------------------*/

static bool
SameRotation( const TQuaternion& a, const TQuaternion& b )
{
    return fabsf( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w ) >= 1.0f - 1.0e-5f;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const FootIkGraphText =
    "{ \"format\": \"animgraph\", \"version\": 1, \"profile\": \"humanoid\", \"root\": \"c\","
    "  \"nodes\": [ { \"id\": \"c\", \"kind\": \"clip\", \"clip\": \"clips/footik.gucanim\", \"footIK\": FOOTIK } ] }";

static TAnimationGraphDefinitionPtr
MakeFootIkGraph( bool footIk, const TAnimationClipPtr& clip, CORE::CString& problem )
{
    CORE::CString text( FootIkGraphText );
    text = text.ReplaceSubstr( "FOOTIK", footIk ? "true" : "false" );
    CAnimationGraphDefinition* graph = GUCEF_NEW CAnimationGraphDefinition();
    TAnimationGraphDefinitionPtr graphPtr = Share( graph );
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( text.ByteSize() - 1, text.C_String() );
    CORE::CDynamicBufferAccess access( buffer );
    if ( !CAnimationJsonCodec().ReadGraph( access, *graph, &problem ) )
        return TAnimationGraphDefinitionPtr();
    graph->SetClip( "clips/footik.gucanim", clip );
    return graphPtr;
}

/*-------------------------------------------------------------------------*/

void
PerformHumanoidFootIkTests( void )
{GUCEF_TRACE;

    SFootIkFixture fixture;
    const bool ready = MakeFixture( fixture );
    if ( !ready )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestHumanoidFootIk: the fixture could not be made" );

    GUCEF_TESTFW_TESTCASE( "HumanoidFootIk: Bind finds both legs and the goal tracks, a clip without goal tracks does not bind" )
    try
    {
        ASSERT_TRUE( ready );
        ASSERT_TRUE( CORE::CString( "LeftFootGoal.x" ) == CHumanoidFootIk::GetGoalTrackName( true, 0 ) );
        ASSERT_TRUE( CORE::CString( "RightFootGoal.z" ) == CHumanoidFootIk::GetGoalTrackName( false, 2 ) );
        CHumanoidFootIk ik;
        ASSERT_FALSE( ik.IsBound() );
        ASSERT_TRUE( GUCEF_NULL == ik.GetScalarValues() );
        CORE::CString problem;
        ASSERT_FALSE( ik.Bind( fixture.bindingWithoutGoals, problem ) );
        ASSERT_FALSE( ik.IsBound() );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        ASSERT_FALSE( ik.Bind( TClipBindingPtr(), problem ) );
        ASSERT_TRUE( ik.Bind( fixture.bindingWithGoals, problem ) );
        ASSERT_TRUE( ik.IsBound() );
        ASSERT_TRUE( 2 == ik.GetLegCount() );
        ASSERT_TRUE( GUCEF_NULL != ik.GetScalarValues() );
        ik.Unbind();
        ASSERT_FALSE( ik.IsBound() );
        ASSERT_TRUE( 0 == ik.GetLegCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HumanoidFootIk: The feet reach the goals sampled from the clip, the bone lengths and the foot rotation stay" )
    try
    {
        ASSERT_TRUE( ready );
        CHumanoidFootIk ik;
        CORE::CString problem;
        ASSERT_TRUE( ik.Bind( fixture.bindingWithGoals, problem ) );
        CAnimationPlayer player;
        ASSERT_TRUE( player.Bind( fixture.bindingWithGoals ) );
        player.SetTime( 0.5 );
        const CSkeletonDefinition& skeleton = *fixture.skeleton;
        CPose posed( skeleton.GetBoneCount() );
        SRootMotionSample applied;
        ASSERT_TRUE( player.Evaluate( posed, ik.GetScalarValues(), &applied ) );
        CPose solved( posed );
        CModelSpacePose before( skeleton.GetBoneCount() );
        CModelSpacePose after( skeleton.GetBoneCount() );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, posed, before ) );
        ik.Apply( solved, player, applied, 1.0f );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, solved, after ) );

        const TVector leftTarget = fixture.leftGoalStart + ( fixture.leftGoalEnd - fixture.leftGoalStart ) * 0.5f;
        const Int32 leftFoot = BoneOfRole( skeleton, *fixture.mapping, "LeftFoot" );
        const Int32 rightFoot = BoneOfRole( skeleton, *fixture.mapping, "RightFoot" );
        const Int32 leftUpper = BoneOfRole( skeleton, *fixture.mapping, "LeftUpperLeg" );
        const Int32 leftLower = BoneOfRole( skeleton, *fixture.mapping, "LeftLowerLeg" );
        ASSERT_TRUE( leftFoot >= 0 && rightFoot >= 0 && leftUpper >= 0 && leftLower >= 0 );
        // the pose alone does not stand on the goals, the solved pose does
        ASSERT_TRUE( Distance( before.GetTranslation( (UInt32) leftFoot ), leftTarget ) > 0.01f );
        ASSERT_TRUE( Distance( after.GetTranslation( (UInt32) leftFoot ), leftTarget ) < 1.0e-3f );
        ASSERT_TRUE( Distance( after.GetTranslation( (UInt32) rightFoot ), fixture.rightGoal ) < 1.0e-3f );

        const Float32 upperLength = Distance( before.GetTranslation( (UInt32) leftUpper ), before.GetTranslation( (UInt32) leftLower ) );
        const Float32 lowerLength = Distance( before.GetTranslation( (UInt32) leftLower ), before.GetTranslation( (UInt32) leftFoot ) );
        ASSERT_TRUE( fabsf( Distance( after.GetTranslation( (UInt32) leftUpper ), after.GetTranslation( (UInt32) leftLower ) ) - upperLength ) < 1.0e-4f );
        ASSERT_TRUE( fabsf( Distance( after.GetTranslation( (UInt32) leftLower ), after.GetTranslation( (UInt32) leftFoot ) ) - lowerLength ) < 1.0e-4f );
        ASSERT_TRUE( Distance( after.GetTranslation( (UInt32) leftUpper ), before.GetTranslation( (UInt32) leftUpper ) ) < 1.0e-5f );
        ASSERT_TRUE( SameRotation( after.GetRotation( (UInt32) leftFoot ), before.GetRotation( (UInt32) leftFoot ) ) );
        ASSERT_TRUE( SameRotation( after.GetRotation( (UInt32) rightFoot ), before.GetRotation( (UInt32) rightFoot ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HumanoidFootIk: The weight blends the foot to the goal and a goal out of reach gives the straight leg" )
    try
    {
        ASSERT_TRUE( ready );
        CHumanoidFootIk ik;
        CORE::CString problem;
        ASSERT_TRUE( ik.Bind( fixture.bindingWithGoals, problem ) );
        CAnimationPlayer player;
        ASSERT_TRUE( player.Bind( fixture.bindingWithGoals ) );
        player.SetTime( 0.0 );
        const CSkeletonDefinition& skeleton = *fixture.skeleton;
        CPose posed( skeleton.GetBoneCount() );
        SRootMotionSample applied;
        ASSERT_TRUE( player.Evaluate( posed, ik.GetScalarValues(), &applied ) );
        CModelSpacePose before( skeleton.GetBoneCount() );
        CModelSpacePose after( skeleton.GetBoneCount() );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, posed, before ) );
        const Int32 leftFoot = BoneOfRole( skeleton, *fixture.mapping, "LeftFoot" );
        const Int32 leftUpper = BoneOfRole( skeleton, *fixture.mapping, "LeftUpperLeg" );
        const Int32 leftLower = BoneOfRole( skeleton, *fixture.mapping, "LeftLowerLeg" );
        ASSERT_TRUE( leftFoot >= 0 && leftUpper >= 0 && leftLower >= 0 );

        CPose untouched( posed );
        ik.Apply( untouched, player, applied, 0.0f );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, untouched, after ) );
        ASSERT_TRUE( Distance( after.GetTranslation( (UInt32) leftFoot ), before.GetTranslation( (UInt32) leftFoot ) ) < 1.0e-6f );

        CPose halfway( posed );
        ik.Apply( halfway, player, applied, 0.5f );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, halfway, after ) );
        const TVector start = before.GetTranslation( (UInt32) leftFoot );
        const TVector expected = start + ( fixture.leftGoalStart - start ) * 0.5f;
        ASSERT_TRUE( Distance( after.GetTranslation( (UInt32) leftFoot ), expected ) < 2.0e-3f );

        // a goal a few metres away: the leg stretches towards it
        CHumanoidFootIk farIk;
        CClipBinding* farBinding = GUCEF_NEW CClipBinding();
        TClipBindingPtr farPtr = Share( farBinding );
        CAnimationClip farClip( *fixture.clipWithoutGoals );
        const TVector farTarget = fixture.leftFootRest + TVector( 3.0f, 0.0f, 0.0f );
        ASSERT_TRUE( AddGoalTracks( farClip, true, ToRoleOffset( fixture, farTarget ), ToRoleOffset( fixture, farTarget ) ) );
        ASSERT_TRUE( AddGoalTracks( farClip, false, ToRoleOffset( fixture, fixture.rightGoal ), ToRoleOffset( fixture, fixture.rightGoal ) ) );
        ASSERT_TRUE( farBinding->Bind( Share( GUCEF_NEW CAnimationClip( farClip ) ), fixture.skeleton, fixture.retarget ) );
        ASSERT_TRUE( farIk.Bind( farPtr, problem ) );
        CAnimationPlayer farPlayer;
        ASSERT_TRUE( farPlayer.Bind( farPtr ) );
        CPose farPose( skeleton.GetBoneCount() );
        SRootMotionSample farApplied;
        ASSERT_TRUE( farPlayer.Evaluate( farPose, farIk.GetScalarValues(), &farApplied ) );
        farIk.Apply( farPose, farPlayer, farApplied, 1.0f );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, farPose, after ) );
        const TVector hip = after.GetTranslation( (UInt32) leftUpper );
        const TVector knee = after.GetTranslation( (UInt32) leftLower );
        const TVector foot = after.GetTranslation( (UInt32) leftFoot );
        const Float32 legLength = Distance( hip, knee ) + Distance( knee, foot );
        ASSERT_TRUE( fabsf( Distance( hip, foot ) - legLength ) < 1.0e-3f );
        ASSERT_TRUE( ( foot - hip ).Dot( farTarget - hip ) / ( ( foot - hip ).GetLength() * ( farTarget - hip ).GetLength() ) > 0.999f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HumanoidFootIk: A graph clip node with footIK puts the feet on the goals, one without leaves the pose" )
    try
    {
        ASSERT_TRUE( ready );
        CORE::CString problem;
        TAnimationGraphDefinitionPtr withIk = MakeFootIkGraph( true, fixture.clipWithGoals, problem );
        ASSERT_TRUE( !withIk.IsNULL() );
        TAnimationGraphDefinitionPtr withoutIk = MakeFootIkGraph( false, fixture.clipWithGoals, problem );
        ASSERT_TRUE( !withoutIk.IsNULL() );
        const CSkeletonDefinition& skeleton = *fixture.skeleton;
        const Int32 leftFoot = BoneOfRole( skeleton, *fixture.mapping, "LeftFoot" );
        const Int32 rightFoot = BoneOfRole( skeleton, *fixture.mapping, "RightFoot" );
        ASSERT_TRUE( leftFoot >= 0 && rightFoot >= 0 );
        const TVector leftTarget = fixture.leftGoalStart + ( fixture.leftGoalEnd - fixture.leftGoalStart ) * 0.5f;

        CAnimationGraphInstance solved;
        CAnimationGraphInstance plain;
        ASSERT_TRUE( solved.Instantiate( withIk, fixture.skeleton, fixture.mapping, GUCEF_NULL, &problem ) );
        ASSERT_TRUE( plain.Instantiate( withoutIk, fixture.skeleton, fixture.mapping, GUCEF_NULL, &problem ) );
        solved.Update( 0.5f );
        plain.Update( 0.5f );
        CPose solvedPose( skeleton.GetBoneCount() );
        CPose plainPose( skeleton.GetBoneCount() );
        ASSERT_TRUE( solved.Evaluate( solvedPose ) );
        ASSERT_TRUE( plain.Evaluate( plainPose ) );
        CModelSpacePose solvedModel( skeleton.GetBoneCount() );
        CModelSpacePose plainModel( skeleton.GetBoneCount() );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, solvedPose, solvedModel ) );
        ASSERT_TRUE( CTransformHierarchySolver::LocalToModel( skeleton, plainPose, plainModel ) );
        ASSERT_TRUE( Distance( solvedModel.GetTranslation( (UInt32) leftFoot ), leftTarget ) < 1.0e-3f );
        ASSERT_TRUE( Distance( solvedModel.GetTranslation( (UInt32) rightFoot ), fixture.rightGoal ) < 1.0e-3f );
        ASSERT_TRUE( Distance( plainModel.GetTranslation( (UInt32) leftFoot ), leftTarget ) > 0.01f );
        ASSERT_TRUE( Distance( plainModel.GetTranslation( (UInt32) rightFoot ), fixture.rightGoal ) > 0.01f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
