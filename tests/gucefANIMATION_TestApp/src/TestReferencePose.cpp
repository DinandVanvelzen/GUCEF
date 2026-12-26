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

#include "TestReferencePose.h"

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

/*-------------------------------------------------------------------------*/

static TVector
JointOf( const CSkeletonDefinition& skeleton, const CReferencePoseSolver::TTransformVector& model, const CORE::CString& bone )
{
    const Int32 index = skeleton.FindBone( bone );
    if ( index < 0 )
        return TVector();
    return TVector( model[ index ].position.x, model[ index ].position.y, model[ index ].position.z );
}

/*-------------------------------------------------------------------------*/

static Float32
DegreesBetween( const TVector& a, const TVector& b )
{
    const Float32 lengths = a.GetLength() * b.GetLength();
    if ( lengths <= 0.0f )
        return 180.0f;
    Float32 cosine = a.Dot( b ) / lengths;
    cosine = cosine > 1.0f ? 1.0f : ( cosine < -1.0f ? -1.0f : cosine );
    return acosf( cosine ) * 180.0f / 3.14159265f;
}

/*-------------------------------------------------------------------------*/

/** The direction from the joint of one bone to the joint (or mean of joints) of others is within 'degrees' of 'want' */
static bool
PointsAlong( const CSkeletonDefinition& skeleton, const CReferencePoseSolver::TTransformVector& model, const TTestRoleMap& bones,
             const char* from, const char* const* to, UInt32 toCount, const TVector& want, Float32 degrees )
{
    TVector target;
    for ( UInt32 i=0; i<toCount; ++i )
        target += JointOf( skeleton, model, (*bones.find( to[ i ] )).second );
    target = target / static_cast< Float32 >( toCount );
    const Float32 angle = DegreesBetween( target - JointOf( skeleton, model, (*bones.find( from )).second ), want );
    if ( angle <= degrees )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestReferencePose: \"" << from << "\" points " << angle << " degrees off its role direction" );
    return false;
}

/*-------------------------------------------------------------------------*/

static bool
AllUnit( const CRigMapping::TCorrectionMap& corrections )
{
    CRigMapping::TCorrectionMap::const_iterator i = corrections.begin();
    while ( i != corrections.end() )
    {
        const MATH::TFloat32Quaternion& q = (*i).second;
        if ( fabsf( q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w - 1.0f ) > 1.0e-4f )
            return false;
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A humanoid mapping of the bones of a body made by AddTestBody() */
static void
MapBody( const CSkeletonDefinition& skeleton, const TTestRoleMap& bones, CRigMapping& mapping )
{
    mapping.Clear();
    mapping.SetSkeleton( skeleton );
    CRigMapping::SBinding& binding = mapping.GetOrAddBinding( "humanoid" );
    TTestRoleMap::const_iterator i = bones.begin();
    while ( i != bones.end() )
    {
        binding.roles[ (*i).first ] = (*i).second;
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

/** The same skeleton, turned half a turn about +Y as a whole: it faces -Z and its left side is at -X */
static bool
TurnAround( const CSkeletonDefinition& skeleton, CSkeletonDefinition& turned )
{
    const MATH::TFloat32Quaternion halfTurn = MATH::TFloat32Quaternion::FromXYZW( 0.0f, 1.0f, 0.0f, 0.0f );
    CSkeletonDefinitionBuilder builder;
    builder.SetId( "test/turned" );
    for ( UInt32 b=0; b<skeleton.GetBoneCount(); ++b )
    {
        const CSkeletonDefinition::SBone& bone = skeleton.GetBone( b );
        MATH::TFloat32Transform3D local = bone.bindLocal;
        if ( bone.parent < 0 )
        {
            MATH::TFloat32Transform3D turn;
            turn.rotation = halfTurn;
            local = MATH::TFloat32Transform3D::Combine( turn, local );
        }
        builder.AddBone( bone.name, bone.parent, local );
    }
    return builder.Build( turned );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformReferencePoseTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ReferencePose: An A-pose humanoid with turned bone frames and rolled hands is corrected to the T-pose within 0.5 degrees" )
    try
    {
        const CRigProfileRegistry registry;
        const CReferencePoseSolver solver;
        STestBodyOptions options;
        options.generic = false;
        options.armDrop = 40.0f;
        options.handRoll = 50.0f;
        options.turnedFrames = true;
        CTestRig rig;
        TTestRoleMap bones;
        AddTestBody( rig, options, bones );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMapping mapping;
        MapBody( skeleton, bones, mapping );
        ASSERT_TRUE( mapping.ValidateAgainst( registry, skeleton ) );
        ASSERT_TRUE( solver.Solve( skeleton, registry, mapping ) );
        ASSERT_FALSE( mapping.referenceCorrections.empty() );
        ASSERT_TRUE( AllUnit( mapping.referenceCorrections ) );
        ASSERT_TRUE( mapping.Validate() );

        CReferencePoseSolver::TTransformVector model;
        CReferencePoseSolver::GetReferenceModelPose( skeleton, mapping.referenceCorrections, model );
        const Float32 tolerance = 0.5f;
        for ( UInt32 s=0; s<2; ++s )
        {
            const bool left = 0 == s;
            const TVector out( left ? 1.0f : -1.0f, 0.0f, 0.0f );
            const char* const lower[ 1 ] = { left ? "LeftLowerArm" : "RightLowerArm" };
            const char* const hand[ 1 ] = { left ? "LeftHand" : "RightHand" };
            const char* const fingers[ 4 ] = { left ? "LeftIndexProximal" : "RightIndexProximal", left ? "LeftMiddleProximal" : "RightMiddleProximal",
                                               left ? "LeftRingProximal" : "RightRingProximal", left ? "LeftLittleProximal" : "RightLittleProximal" };
            ASSERT_TRUE( PointsAlong( skeleton, model, bones, left ? "LeftUpperArm" : "RightUpperArm", lower, 1, out, tolerance ) );
            ASSERT_TRUE( PointsAlong( skeleton, model, bones, left ? "LeftLowerArm" : "RightLowerArm", hand, 1, out, tolerance ) );
            ASSERT_TRUE( PointsAlong( skeleton, model, bones, left ? "LeftHand" : "RightHand", fingers, 4, out, tolerance ) );

            // palm down: the index finger lies forward of the little finger
            const TVector across = JointOf( skeleton, model, (*bones.find( fingers[ 0 ] )).second ) - JointOf( skeleton, model, (*bones.find( fingers[ 3 ] )).second );
            const TVector flat = across - out * across.Dot( out );
            const Float32 roll = DegreesBetween( flat, TVector( 0.0f, 0.0f, 1.0f ) );
            if ( roll > tolerance )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestReferencePose: the palm is turned " << roll << " degrees" );
            ASSERT_TRUE( roll <= tolerance );

            const char* const lowerLeg[ 1 ] = { left ? "LeftLowerLeg" : "RightLowerLeg" };
            const char* const foot[ 1 ] = { left ? "LeftFoot" : "RightFoot" };
            const char* const toes[ 1 ] = { left ? "LeftToes" : "RightToes" };
            ASSERT_TRUE( PointsAlong( skeleton, model, bones, left ? "LeftUpperLeg" : "RightUpperLeg", lowerLeg, 1, TVector( 0.0f, -1.0f, 0.0f ), tolerance ) );
            ASSERT_TRUE( PointsAlong( skeleton, model, bones, left ? "LeftLowerLeg" : "RightLowerLeg", foot, 1, TVector( 0.0f, -1.0f, 0.0f ), tolerance ) );
            ASSERT_TRUE( PointsAlong( skeleton, model, bones, left ? "LeftFoot" : "RightFoot", toes, 1, TVector( 0.0f, 0.0f, 1.0f ), tolerance ) );
        }
        const char* const chest[ 1 ] = { "Chest" };
        ASSERT_TRUE( PointsAlong( skeleton, model, bones, "Spine", chest, 1, TVector( 0.0f, 1.0f, 0.0f ), tolerance ) );

        // the hips and the head have no direction to correct
        ASSERT_TRUE( mapping.referenceCorrections.find( bones[ "Hips" ] ) == mapping.referenceCorrections.end() );
        ASSERT_TRUE( mapping.referenceCorrections.find( bones[ "Head" ] ) == mapping.referenceCorrections.end() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ReferencePose: A body that faces -Z gets the corrections of the same body that faces +Z" )
    try
    {
        const CRigProfileRegistry registry;
        const CReferencePoseSolver solver;
        STestBodyOptions options;
        options.generic = false;
        options.armDrop = 40.0f;
        options.handRoll = 50.0f;
        options.turnedFrames = true;
        CTestRig rig;
        TTestRoleMap bones;
        AddTestBody( rig, options, bones );
        CSkeletonDefinition skeleton;
        CSkeletonDefinition turned;
        ASSERT_TRUE( rig.Build( skeleton ) && TurnAround( skeleton, turned ) );

        CSkeletonTopologyAnalyzer::SAnalysis analysis;
        ASSERT_TRUE( CSkeletonTopologyAnalyzer().Analyze( skeleton, analysis ) );
        ASSERT_TRUE( analysis.axesFromConvention && analysis.forward.z > 0.99f && analysis.left.x > 0.99f );
        ASSERT_TRUE( CSkeletonTopologyAnalyzer().Analyze( turned, analysis ) );
        ASSERT_TRUE( !analysis.axesFromConvention && analysis.forward.z < -0.99f && analysis.left.x < -0.99f && analysis.up.y > 0.99f );
        ASSERT_TRUE( ROLESIDE_LEFT == analysis.sides[ turned.FindBone( bones[ "LeftHand" ] ) ] );

        CRigMapping mapping;
        MapBody( skeleton, bones, mapping );
        CRigMapping turnedMapping;
        MapBody( turned, bones, turnedMapping );
        ASSERT_TRUE( solver.Solve( skeleton, registry, mapping ) && solver.Solve( turned, registry, turnedMapping ) );
        // the corrections are in the frames of the bones, which turned along
        ASSERT_TRUE( !mapping.referenceCorrections.empty() && mapping.referenceCorrections.size() == turnedMapping.referenceCorrections.size() );
        CRigMapping::TCorrectionMap::const_iterator i = mapping.referenceCorrections.begin();
        while ( i != mapping.referenceCorrections.end() )
        {
            CRigMapping::TCorrectionMap::const_iterator t = turnedMapping.referenceCorrections.find( (*i).first );
            ASSERT_TRUE( t != turnedMapping.referenceCorrections.end() );
            const MATH::TFloat32Quaternion& q = (*i).second;
            const MATH::TFloat32Quaternion& r = (*t).second;
            ASSERT_TRUE( fabsf( q.x * r.x + q.y * r.y + q.z * r.z + q.w * r.w ) > 0.99999f );
            ++i;
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ReferencePose: A tail on the ground does not turn a body without toes around" )
    try
    {
        const MATH::TFloat32Quaternion none;
        CTestRig rig;
        rig.AddAt( "hips", "", TVector( 0.0f, 1.0f, 0.0f ), none );
        rig.AddAt( "chest", "hips", TVector( 0.0f, 1.5f, 0.0f ), none );
        rig.AddAt( "arm_a", "chest", TVector( 0.6f, 1.5f, 0.0f ), none );
        rig.AddAt( "arm_b", "chest", TVector( -0.6f, 1.5f, 0.0f ), none );
        rig.AddAt( "leg_a", "hips", TVector( 0.2f, 0.0f, 0.0f ), none );
        rig.AddAt( "leg_b", "hips", TVector( -0.2f, 0.0f, 0.0f ), none );
        rig.AddAt( "tail_a", "hips", TVector( 0.0f, 0.1f, -0.5f ), none );
        rig.AddAt( "tail_b", "tail_a", TVector( 0.0f, 0.0f, -1.5f ), none );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CSkeletonTopologyAnalyzer::SAnalysis analysis;
        ASSERT_TRUE( CSkeletonTopologyAnalyzer().Analyze( skeleton, analysis ) );
        ASSERT_TRUE( analysis.axesFromConvention && analysis.forward.z > 0.99f && analysis.left.x > 0.99f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ReferencePose: A T-pose needs no corrections of spine and arms" )
    try
    {
        const CRigProfileRegistry registry;
        const CReferencePoseSolver solver;
        STestBodyOptions options;
        options.generic = false;
        options.turnedFrames = true;
        CTestRig rig;
        TTestRoleMap bones;
        AddTestBody( rig, options, bones );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMapping mapping;
        MapBody( skeleton, bones, mapping );
        ASSERT_TRUE( solver.Solve( skeleton, registry, mapping ) );
        const char* const unchanged[] = { "Spine", "Chest", "UpperChest", "Neck", "LeftShoulder", "LeftUpperArm", "LeftLowerArm", "LeftHand",
                                          "RightShoulder", "RightUpperArm", "RightLowerArm", "RightHand", "LeftUpperLeg", "RightUpperLeg" };
        for ( size_t i=0; i<sizeof( unchanged ) / sizeof( unchanged[ 0 ] ); ++i )
        {
            if ( mapping.referenceCorrections.find( bones[ unchanged[ i ] ] ) != mapping.referenceCorrections.end() )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestReferencePose: \"" << unchanged[ i ] << "\" got a correction in a T-pose" );
            ASSERT_TRUE( mapping.referenceCorrections.find( bones[ unchanged[ i ] ] ) == mapping.referenceCorrections.end() );
        }
        // the lower leg leans back a little and the foot points down to its toes
        ASSERT_TRUE( mapping.referenceCorrections.find( bones[ "LeftLowerLeg" ] ) != mapping.referenceCorrections.end() );
        ASSERT_TRUE( mapping.referenceCorrections.find( bones[ "LeftFoot" ] ) != mapping.referenceCorrections.end() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ReferencePose: A tail chain of a composite mapping is straightened; unknown profiles and bones are refused" )
    try
    {
        const CRigProfileRegistry registry;
        const CRigAutoMapper mapper( registry );
        const CReferencePoseSolver solver;
        STestBodyOptions options;
        options.legs = false;
        options.tail = 10;
        options.armDrop = 40.0f;
        CTestRig rig;
        TTestRoleMap bones;
        CORE::CString::StringVector tail;
        AddTestBody( rig, options, bones, &tail );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( rig.Build( skeleton ) );
        CRigMappingProposal proposal;
        ASSERT_TRUE( mapper.Propose( skeleton, proposal ) );
        ASSERT_TRUE( 2 == proposal.mapping.bindings.size() );
        CRigMapping mapping = proposal.mapping;
        ASSERT_TRUE( solver.Solve( skeleton, registry, mapping ) );
        CReferencePoseSolver::TTransformVector model;
        CReferencePoseSolver::GetReferenceModelPose( skeleton, mapping.referenceCorrections, model );
        for ( size_t i=0; i+1<tail.size(); ++i )
        {
            const Float32 angle = DegreesBetween( JointOf( skeleton, model, tail[ i + 1 ] ) - JointOf( skeleton, model, tail[ i ] ), TVector( 0.0f, 0.0f, -1.0f ) );
            if ( angle > 0.5f )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestReferencePose: tail bone " << static_cast< UInt32 >( i ) << " points " << angle << " degrees off" );
            ASSERT_TRUE( angle <= 0.5f );
        }
        const TVector upperArm = JointOf( skeleton, model, bones[ "LeftLowerArm" ] ) - JointOf( skeleton, model, bones[ "LeftUpperArm" ] );
        ASSERT_TRUE( DegreesBetween( upperArm, TVector( 1.0f, 0.0f, 0.0f ) ) <= 0.5f );

        // refusals leave the mapping as it was
        const CRigMapping::TCorrectionMap before = mapping.referenceCorrections;
        CRigMapping bad = mapping;
        bad.GetOrAddBinding( "centaur" ).roles[ "Hips" ] = bones[ "Hips" ];
        ASSERT_FALSE( solver.Solve( skeleton, registry, bad ) );
        ASSERT_TRUE( bad.referenceCorrections == before );
        bad = mapping;
        bad.bindings[ 0 ].roles[ "Head" ] = "NoSuchBone";
        ASSERT_FALSE( solver.Solve( skeleton, registry, bad ) );
        ASSERT_TRUE( bad.referenceCorrections == before );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
