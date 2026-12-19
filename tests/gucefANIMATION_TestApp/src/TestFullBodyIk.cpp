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

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestFullBodyIk.h"

#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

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

// bone indices of the body of BuildBody()
enum
{
    PELVIS = 0, SPINE, CHEST, UPPERARM_L, LOWERARM_L, HAND_L, UPPERARM_R, LOWERARM_R, HAND_R,
    THIGH_L, CALF_L, FOOT_L, TOE_L, THIGH_R, CALF_R, FOOT_R, BONE_COUNT
};

/*-------------------------------------------------------------------------*/

static Float32
Distance( const TVector& a, const TVector& b )
{
    return ( a - b ).GetLength();
}

/*-------------------------------------------------------------------------*/

static void
AddBone( CSkeletonDefinitionBuilder& builder, const char* name, Int32 parent, Float32 x, Float32 y, Float32 z )
{
    MATH::TFloat32Transform3D transform;
    transform.position = TVector( x, y, z );
    builder.AddBone( name, parent, transform );
}

/*-------------------------------------------------------------------------*/

/**
 *  A body 1 m above the origin: spine and chest up, arms to the sides, legs down. The legs are bent forward (+z) at
 *  the knee a little, or straight. A toe below the left foot is not part of any goal.
 */
static bool
BuildBody( CSkeletonDefinition& skeleton, bool straightLegs )
{
    const Float32 bend = straightLegs ? 0.0f : 0.06f;
    CSkeletonDefinitionBuilder builder;
    AddBone( builder, "pelvis", -1, 0.0f, 1.0f, 0.0f );
    AddBone( builder, "spine", PELVIS, 0.0f, 0.2f, 0.0f );
    AddBone( builder, "chest", SPINE, 0.0f, 0.3f, 0.0f );
    AddBone( builder, "upperarm_l", CHEST, 0.2f, 0.2f, 0.0f );
    AddBone( builder, "lowerarm_l", UPPERARM_L, 0.3f, 0.0f, 0.0f );
    AddBone( builder, "hand_l", LOWERARM_L, 0.3f, 0.0f, 0.0f );
    AddBone( builder, "upperarm_r", CHEST, -0.2f, 0.2f, 0.0f );
    AddBone( builder, "lowerarm_r", UPPERARM_R, -0.3f, 0.0f, 0.0f );
    AddBone( builder, "hand_r", LOWERARM_R, -0.3f, 0.0f, 0.0f );
    AddBone( builder, "thigh_l", PELVIS, 0.1f, -0.1f, 0.0f );
    AddBone( builder, "calf_l", THIGH_L, 0.0f, -0.44f, bend );
    AddBone( builder, "foot_l", CALF_L, 0.0f, -0.44f, -bend );
    AddBone( builder, "toe_l", FOOT_L, 0.0f, -0.1f, 0.1f );
    AddBone( builder, "thigh_r", PELVIS, -0.1f, -0.1f, 0.0f );
    AddBone( builder, "calf_r", THIGH_R, 0.0f, -0.44f, bend );
    AddBone( builder, "foot_r", CALF_R, 0.0f, -0.44f, -bend );
    return builder.Build( skeleton );
}

/*-------------------------------------------------------------------------*/

static void
AddGoal( CORE::CDataNode& goals, const char* name, const char* bone )
{
    CORE::CDataNode* goal = goals.AddChild( "goal", GUCEF_DATATYPE_OBJECT );
    goal->SetAttribute( "goal", name );
    goal->SetAttribute( "bone", bone );
}

/*-------------------------------------------------------------------------*/

static CORE::CDataNode*
AddBoneSettings( CORE::CDataNode& settings, const char* bone )
{
    CORE::CDataNode* bones = settings.FindOrAddChild( "bones", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* node = bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
    node->SetAttribute( "bone", bone );
    return node;
}

/*-------------------------------------------------------------------------*/

/** The settings of a solver with the two feet as goals; 'hands' adds the two hands */
static void
MakeSettings( CORE::CDataNode& settings, const char* rootBehavior, bool hands )
{
    settings.Clear();
    settings.SetNodeType( GUCEF_DATATYPE_OBJECT );
    settings.SetAttribute( "type", "fullBodyIK" );
    settings.SetAttribute( "rootBone", "pelvis" );
    settings.SetAttribute( "rootBehavior", rootBehavior );
    CORE::CDataNode* goals = settings.AddChild( "goals", GUCEF_DATATYPE_ARRAY );
    AddGoal( *goals, "foot_l", "foot_l" );
    AddGoal( *goals, "foot_r", "foot_r" );
    if ( hands )
    {
        AddGoal( *goals, "hand_l", "hand_l" );
        AddGoal( *goals, "hand_r", "hand_r" );
    }
}

/*-------------------------------------------------------------------------*/

static bool
ToModel( const CSkeletonDefinition& skeleton, const CPose& local, CModelSpacePose& model )
{
    if ( model.GetBoneCount() != skeleton.GetBoneCount() )
        model.Reserve( skeleton.GetBoneCount() );
    return CTransformHierarchySolver::LocalToModel( skeleton, local, model );
}

/*-------------------------------------------------------------------------*/

/** The bind pose as local and model space poses */
static bool
MakeBindPoses( const CSkeletonDefinition& skeleton, CPose& local, CModelSpacePose& model )
{
    skeleton.GetBindPose( local );
    return ToModel( skeleton, local, model );
}

/*-------------------------------------------------------------------------*/

static bool
BitEqual( const CPose& a, const CPose& b )
{
    if ( a.GetBoneCount() != b.GetBoneCount() )
        return false;
    for ( UInt32 i=0; i<a.GetBoneCount(); ++i )
    {
        const TQuaternion& p = a.GetRotation( i );
        const TQuaternion& q = b.GetRotation( i );
        const TVector s = a.GetTranslation( i );
        const TVector t = b.GetTranslation( i );
        if ( p.x != q.x || p.y != q.y || p.z != q.z || p.w != q.w || s.x != t.x || s.y != t.y || s.z != t.z )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The goal of the slot of a solver, moved to a position */
static CFullBodyIkSolver::SGoal
MakeGoal( const CFullBodyIkSolver& solver, const char* name, const TVector& position )
{
    CFullBodyIkSolver::SGoal goal;
    solver.GetGoalDefaults( static_cast< UInt32 >( solver.FindGoalSlot( name ) ), goal );
    goal.position = position;
    goal.enabled = true;
    return goal;
}

/*-------------------------------------------------------------------------*/

/** Whether the model pose follows from the local pose, for the whole skeleton */
static bool
IsConsistent( const CSkeletonDefinition& skeleton, const CPose& local, const CModelSpacePose& model )
{
    CModelSpacePose expected;
    if ( !ToModel( skeleton, local, expected ) )
        return false;
    for ( UInt32 i=0; i<skeleton.GetBoneCount(); ++i )
    {
        if ( Distance( expected.GetTranslation( i ), model.GetTranslation( i ) ) > 1.0e-4f )
            return false;
        const TQuaternion& p = expected.GetRotation( i );
        const TQuaternion& q = model.GetRotation( i );
        if ( fabsf( p.x * q.x + p.y * q.y + p.z * q.z + p.w * q.w ) < 0.99999f )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformFullBodyIkTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FullBodyIk: Bind finds the goal slots and refuses settings that cannot work" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildBody( skeleton, false ) );
        CORE::CDataNode settings;
        MakeSettings( settings, "pinToInput", true );
        CFullBodyIkSolver solver;
        CORE::CString problem;
        ASSERT_FALSE( solver.IsBound() );
        ASSERT_TRUE( solver.Bind( skeleton, settings, problem ) && solver.IsBound() );
        ASSERT_TRUE( 4 == solver.GetGoalSlotCount() );
        ASSERT_TRUE( 0 == solver.FindGoalSlot( "foot_l" ) && 1 == solver.FindGoalSlot( "foot_r" ) && 3 == solver.FindGoalSlot( "hand_r" ) && -1 == solver.FindGoalSlot( "nothing" ) );
        ASSERT_TRUE( PELVIS == solver.GetRootBone() );

        CFullBodyIkSolver::SGoal goal;
        ASSERT_TRUE( solver.GetGoalDefaults( 2, goal ) );
        ASSERT_TRUE( HAND_L == goal.bone && !goal.enabled && Distance( goal.position, TVector( 0.8f, 1.7f, 0.0f ) ) < 1.0e-4f );
        ASSERT_TRUE( 1.0f == goal.strengthAlpha && 1.0f == goal.pullChainAlpha && 1.0f == goal.pinRotation && 0 == goal.chainDepth );
        ASSERT_FALSE( solver.GetGoalDefaults( 4, goal ) );

        // the bodies: the pelvis, the spine and chest, the arms and the legs; the toe is not a body
        UInt32 count = 0;
        const UInt32* bodies = solver.GetBodyBones( count );
        ASSERT_TRUE( 15 == count && PELVIS == bodies[ 0 ] );
        for ( UInt32 i=0; i<count; ++i )
            ASSERT_TRUE( TOE_L != bodies[ i ] );
        const UInt32* updated = solver.GetUpdatedBones( count );
        ASSERT_TRUE( BONE_COUNT == count && PELVIS == updated[ 0 ] );

        // a goal on a bone the skeleton lacks is left out with a warning
        CORE::CDataNode withMissing;
        MakeSettings( withMissing, "pinToInput", false );
        AddGoal( *withMissing.FindChild( "goals" ), "wing", "wing_l" );
        CFullBodyIkSolver partial;
        ASSERT_TRUE( partial.Bind( skeleton, withMissing, problem ) );
        ASSERT_TRUE( 3 == partial.GetGoalSlotCount() && 1 == partial.GetBindWarnings().size() );
        ASSERT_TRUE( partial.GetGoalDefaults( 2, goal ) && -1 == goal.bone );

        // a root that is not a bone, goals that are not below the root, settings that are out of range
        CORE::CDataNode bad;
        MakeSettings( bad, "pinToInput", false );
        bad.SetAttribute( "rootBone", "nothing" );
        CFullBodyIkSolver refused;
        problem = CORE::CString::Empty;
        ASSERT_FALSE( refused.Bind( skeleton, bad, problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        ASSERT_FALSE( refused.IsBound() );
        MakeSettings( bad, "pinToInput", false );
        bad.SetAttribute( "rootBone", "toe_l" );
        ASSERT_FALSE( refused.Bind( skeleton, bad, problem ) );
        MakeSettings( bad, "sideways", false );
        ASSERT_FALSE( refused.Bind( skeleton, bad, problem ) );
        MakeSettings( bad, "pinToInput", false );
        bad.SetAttribute( "overRelaxation", 2.5f );
        ASSERT_FALSE( refused.Bind( skeleton, bad, problem ) );

        // the solver does nothing without being bound, and for a pose of another size
        CPose local;
        CModelSpacePose model;
        ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
        CPose before( local );
        CFullBodyIkSolver::SGoal moved = MakeGoal( solver, "foot_l", TVector( 0.5f, 0.0f, 0.0f ) );
        refused.Solve( model, local, &moved, 1 );
        CPose small( 3 );
        CModelSpacePose smallModel( 3 );
        solver.Solve( smallModel, small, &moved, 1 );
        ASSERT_TRUE( BitEqual( before, local ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FullBodyIk: Reachable goals are reached in 20 iterations and the bone lengths and the rest of the body hold" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildBody( skeleton, false ) );
        CORE::CDataNode settings;
        MakeSettings( settings, "pinToInput", true );
        CFullBodyIkSolver solver;
        CORE::CString problem;
        ASSERT_TRUE( solver.Bind( skeleton, settings, problem ) );

        CPose local;
        CModelSpacePose model;
        ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
        const CModelSpacePose bind( model );
        const TVector footLeft = bind.GetTranslation( FOOT_L ) + TVector( 0.12f, 0.2f, 0.15f );
        const TVector footRight = bind.GetTranslation( FOOT_R ) + TVector( -0.05f, 0.1f, 0.05f );
        const TVector handLeft = bind.GetTranslation( HAND_L ) + TVector( -0.1f, 0.15f, 0.2f );
        const TVector handRight = bind.GetTranslation( HAND_R ) + TVector( 0.0f, -0.2f, 0.1f );
        CFullBodyIkSolver::SGoal goals[ 4 ];
        goals[ 0 ] = MakeGoal( solver, "foot_l", footLeft );
        goals[ 1 ] = MakeGoal( solver, "foot_r", footRight );
        goals[ 2 ] = MakeGoal( solver, "hand_l", handLeft );
        goals[ 3 ] = MakeGoal( solver, "hand_r", handRight );
        // one goal: the other limbs keep the rotations they have
        solver.Solve( model, local, goals, 1 );
        ASSERT_TRUE( Distance( model.GetTranslation( FOOT_L ), footLeft ) < 5.0e-4f );
        ASSERT_TRUE( Distance( model.GetTranslation( FOOT_R ), bind.GetTranslation( FOOT_R ) ) < 1.0e-4f );

        // all four, from the bind pose again
        ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
        solver.Solve( model, local, goals, 4 );
        ASSERT_TRUE( Distance( model.GetTranslation( FOOT_L ), footLeft ) < 5.0e-4f );
        ASSERT_TRUE( Distance( model.GetTranslation( FOOT_R ), footRight ) < 5.0e-4f );
        ASSERT_TRUE( Distance( model.GetTranslation( HAND_L ), handLeft ) < 5.0e-4f );
        ASSERT_TRUE( Distance( model.GetTranslation( HAND_R ), handRight ) < 5.0e-4f );

        // the bone lengths of every limb, from the model pose
        const UInt32 limbs[ 4 ][ 3 ] = { { THIGH_L, CALF_L, FOOT_L }, { THIGH_R, CALF_R, FOOT_R }, { UPPERARM_L, LOWERARM_L, HAND_L }, { UPPERARM_R, LOWERARM_R, HAND_R } };
        for ( int l=0; l<4; ++l )
        {
            for ( int j=0; j<2; ++j )
            {
                const Float32 before = Distance( bind.GetTranslation( limbs[ l ][ j ] ), bind.GetTranslation( limbs[ l ][ j + 1 ] ) );
                const Float32 after = Distance( model.GetTranslation( limbs[ l ][ j ] ), model.GetTranslation( limbs[ l ][ j + 1 ] ) );
                ASSERT_TRUE( fabsf( before - after ) < 1.0e-4f );
            }
        }

        // the pelvis is pinned, the toe follows the foot rigidly, the model pose is that of the local pose
        ASSERT_TRUE( Distance( model.GetTranslation( PELVIS ), bind.GetTranslation( PELVIS ) ) < 1.0e-6f );
        ASSERT_TRUE( model.GetRotation( PELVIS ).Dot( bind.GetRotation( PELVIS ) ) > 0.999999f );
        const TVector toeInFoot = model.GetRotation( FOOT_L ).Conjugate().Rotate( model.GetTranslation( TOE_L ) - model.GetTranslation( FOOT_L ) );
        const TVector toeInFootBind = bind.GetRotation( FOOT_L ).Conjugate().Rotate( bind.GetTranslation( TOE_L ) - bind.GetTranslation( FOOT_L ) );
        ASSERT_TRUE( Distance( toeInFoot, toeInFootBind ) < 1.0e-4f );
        ASSERT_TRUE( IsConsistent( skeleton, local, model ) );
        // the local translations did not change: no stretching
        CPose bindLocal;
        skeleton.GetBindPose( bindLocal );
        for ( UInt32 i=0; i<skeleton.GetBoneCount(); ++i )
            ASSERT_TRUE( Distance( local.GetTranslation( i ), bindLocal.GetTranslation( i ) ) < 1.0e-6f );
        ASSERT_TRUE( 0 != ( local.GetFlags( CALF_L ) & CPose::POSEFLAG_WRITTEN ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FullBodyIk: A locked axis never rotates, a limited axis stays inside its range" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildBody( skeleton, false ) );
        CFullBodyIkSolver::SGoal goals[ 2 ];

        // the knee is a hinge about x, the right thigh does not rotate at all
        CORE::CDataNode hinge;
        MakeSettings( hinge, "pinToInput", false );
        CORE::CDataNode* knee = AddBoneSettings( hinge, "calf_l" );
        knee->SetAttribute( "x", "free" );
        knee->SetAttribute( "y", "locked" );
        knee->SetAttribute( "z", "locked" );
        CORE::CDataNode* thigh = AddBoneSettings( hinge, "thigh_r" );
        thigh->SetAttribute( "x", "locked" );
        thigh->SetAttribute( "y", "locked" );
        thigh->SetAttribute( "z", "locked" );
        CFullBodyIkSolver solver;
        CORE::CString problem;
        ASSERT_TRUE( solver.Bind( skeleton, hinge, problem ) );
        CPose local;
        CModelSpacePose model;
        ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
        CModelSpacePose bind( model );
        goals[ 0 ] = MakeGoal( solver, "foot_l", bind.GetTranslation( FOOT_L ) + TVector( 0.0f, 0.25f, 0.2f ) );
        goals[ 1 ] = MakeGoal( solver, "foot_r", bind.GetTranslation( FOOT_R ) + TVector( 0.1f, 0.15f, -0.1f ) );
        solver.Solve( model, local, goals, 2 );
        const TQuaternion& kneeRotation = local.GetRotation( CALF_L );
        ASSERT_TRUE( fabsf( kneeRotation.y ) < 1.0e-4f && fabsf( kneeRotation.z ) < 1.0e-4f );
        ASSERT_TRUE( fabsf( kneeRotation.x ) > 0.01f );
        const TQuaternion& thighRotation = local.GetRotation( THIGH_R );
        ASSERT_TRUE( fabsf( thighRotation.x ) < 1.0e-5f && fabsf( thighRotation.y ) < 1.0e-5f && fabsf( thighRotation.z ) < 1.0e-5f );
        ASSERT_TRUE( IsConsistent( skeleton, local, model ) );

        // a range of 5 degrees about x on the left knee that has to bend further
        CORE::CDataNode limited;
        MakeSettings( limited, "pinToInput", false );
        CORE::CDataNode* range = AddBoneSettings( limited, "calf_l" );
        range->SetAttribute( "x", "limited" );
        range->SetAttribute( "minX", -5.0f );
        range->SetAttribute( "maxX", 5.0f );
        CFullBodyIkSolver limitedSolver;
        ASSERT_TRUE( limitedSolver.Bind( skeleton, limited, problem ) );
        ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
        goals[ 0 ] = MakeGoal( limitedSolver, "foot_l", bind.GetTranslation( FOOT_L ) + TVector( 0.0f, 0.35f, 0.0f ) );
        limitedSolver.Solve( model, local, goals, 1 );
        Float32 x = 0.0f, y = 0.0f, z = 0.0f;
        CFullBodyIkSolver::ToEulerDegrees( local.GetRotation( CALF_L ), x, y, z );
        ASSERT_TRUE( x >= -5.01f && x <= 5.01f );
        // the same goal without the range is reached
        CORE::CDataNode free;
        MakeSettings( free, "pinToInput", false );
        CFullBodyIkSolver freeSolver;
        ASSERT_TRUE( freeSolver.Bind( skeleton, free, problem ) );
        CPose freeLocal;
        CModelSpacePose freeModel;
        ASSERT_TRUE( MakeBindPoses( skeleton, freeLocal, freeModel ) );
        freeSolver.Solve( freeModel, freeLocal, goals, 1 );
        ASSERT_TRUE( Distance( freeModel.GetTranslation( FOOT_L ), goals[ 0 ].position ) < 5.0e-4f );
        ASSERT_TRUE( Distance( model.GetTranslation( FOOT_L ), goals[ 0 ].position ) > 0.002f );

        // the euler conversion is its own inverse
        const TQuaternion q = CFullBodyIkSolver::FromEulerDegrees( 20.0f, -35.0f, 70.0f );
        CFullBodyIkSolver::ToEulerDegrees( q, x, y, z );
        ASSERT_TRUE( fabsf( x - 20.0f ) < 1.0e-3f && fabsf( y + 35.0f ) < 1.0e-3f && fabsf( z - 70.0f ) < 1.0e-3f );
        ASSERT_TRUE( fabsf( q.Dot( CFullBodyIkSolver::FromEulerDegrees( x, y, z ) ) ) > 0.99999f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FullBodyIk: A pinned root does not move, a free root and a pre-pulled root move to the goals" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildBody( skeleton, false ) );
        const char* const behaviors[ 3 ] = { "pinToInput", "free", "prePull" };
        TVector pelvis[ 3 ];
        Float32 miss[ 3 ] = { 0.0f, 0.0f, 0.0f };
        for ( int b=0; b<3; ++b )
        {
            CORE::CDataNode settings;
            MakeSettings( settings, behaviors[ b ], false );
            CFullBodyIkSolver solver;
            CORE::CString problem;
            ASSERT_TRUE( solver.Bind( skeleton, settings, problem ) );
            CPose local;
            CModelSpacePose model;
            ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
            const CModelSpacePose bind( model );
            CFullBodyIkSolver::SGoal goals[ 2 ];
            goals[ 0 ] = MakeGoal( solver, "foot_l", bind.GetTranslation( FOOT_L ) + TVector( 0.3f, 0.0f, 0.0f ) );
            goals[ 1 ] = MakeGoal( solver, "foot_r", bind.GetTranslation( FOOT_R ) + TVector( 0.3f, 0.0f, 0.0f ) );
            solver.Solve( model, local, goals, 2 );
            pelvis[ b ] = model.GetTranslation( PELVIS );
            miss[ b ] = Distance( model.GetTranslation( FOOT_L ), goals[ 0 ].position ) + Distance( model.GetTranslation( FOOT_R ), goals[ 1 ].position );
            ASSERT_TRUE( IsConsistent( skeleton, local, model ) );
            if ( 0 == b )
            {
                ASSERT_TRUE( Distance( pelvis[ b ], bind.GetTranslation( PELVIS ) ) < 1.0e-6f );
                ASSERT_TRUE( 0 == ( local.GetFlags( PELVIS ) & CPose::POSEFLAG_WRITTEN ) );
            }
        }
        // pinned: the feet cannot get there; free and pre-pulled: they get there, the free root follows only in part, the pre-pulled root all the way
        ASSERT_TRUE( miss[ 0 ] > 0.05f );
        ASSERT_TRUE( miss[ 1 ] < 2.0e-3f && pelvis[ 1 ].x > 0.05f && pelvis[ 1 ].x < 0.29f );
        ASSERT_TRUE( miss[ 2 ] < 2.0e-3f && fabsf( pelvis[ 2 ].x - 0.3f ) < 1.0e-3f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FullBodyIk: Preferred angles decide the direction a straight knee bends in" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildBody( skeleton, true ) );
        const Float32 angles[ 2 ] = { 30.0f, -30.0f };
        for ( int a=0; a<2; ++a )
        {
            CORE::CDataNode settings;
            MakeSettings( settings, "pinToInput", false );
            CORE::CDataNode* knee = AddBoneSettings( settings, "calf_l" );
            knee->SetAttribute( "usePreferredAngles", true );
            const Float32 preferred[ 3 ] = { angles[ a ], 0.0f, 0.0f };
            ASSERT_TRUE( WriteFloat32ArrayMember( *knee, "preferredAngles", preferred, 3 ) );
            CFullBodyIkSolver solver;
            CORE::CString problem;
            ASSERT_TRUE( solver.Bind( skeleton, settings, problem ) );
            CPose local;
            CModelSpacePose model;
            ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
            const CModelSpacePose bind( model );
            CFullBodyIkSolver::SGoal goal = MakeGoal( solver, "foot_l", bind.GetTranslation( FOOT_L ) + TVector( 0.0f, 0.06f, 0.0f ) );
            solver.Solve( model, local, &goal, 1 );
            ASSERT_TRUE( Distance( model.GetTranslation( FOOT_L ), goal.position ) < 1.0e-3f );
            const Float32 kneeZ = model.GetTranslation( CALF_L ).z - bind.GetTranslation( CALF_L ).z;
            ASSERT_TRUE( 0 == a ? kneeZ > 0.005f : kneeZ < -0.005f );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FullBodyIk: The same input gives the same output, and goals that are off change nothing" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildBody( skeleton, false ) );
        CORE::CDataNode settings;
        MakeSettings( settings, "free", true );
        CFullBodyIkSolver solver;
        CORE::CString problem;
        ASSERT_TRUE( solver.Bind( skeleton, settings, problem ) );
        CPose bindLocal;
        CModelSpacePose bindModel;
        ASSERT_TRUE( MakeBindPoses( skeleton, bindLocal, bindModel ) );
        CFullBodyIkSolver::SGoal goals[ 4 ];
        goals[ 0 ] = MakeGoal( solver, "foot_l", bindModel.GetTranslation( FOOT_L ) + TVector( 0.2f, 0.1f, 0.1f ) );
        goals[ 1 ] = MakeGoal( solver, "foot_r", bindModel.GetTranslation( FOOT_R ) + TVector( 0.1f, 0.2f, -0.1f ) );
        goals[ 2 ] = MakeGoal( solver, "hand_l", bindModel.GetTranslation( HAND_L ) + TVector( 0.0f, 0.2f, 0.3f ) );
        goals[ 3 ] = MakeGoal( solver, "hand_r", bindModel.GetTranslation( HAND_R ) + TVector( -0.1f, 0.0f, 0.2f ) );

        CPose firstLocal( bindLocal );
        CModelSpacePose firstModel( bindModel );
        solver.Solve( firstModel, firstLocal, goals, 4 );
        CPose secondLocal( bindLocal );
        CModelSpacePose secondModel( bindModel );
        solver.Solve( secondModel, secondLocal, goals, 4 );
        ASSERT_TRUE( BitEqual( firstLocal, secondLocal ) && BitEqual( firstModel, secondModel ) );
        ASSERT_FALSE( BitEqual( firstLocal, bindLocal ) );

        // a second solver bound from the same settings does the same
        CFullBodyIkSolver other;
        ASSERT_TRUE( other.Bind( skeleton, settings, problem ) );
        CPose thirdLocal( bindLocal );
        CModelSpacePose thirdModel( bindModel );
        other.Solve( thirdModel, thirdLocal, goals, 4 );
        ASSERT_TRUE( BitEqual( firstLocal, thirdLocal ) );

        // disabled goals, goals without strength and goals on bones that are not bodies change nothing
        CPose untouched( bindLocal );
        CModelSpacePose untouchedModel( bindModel );
        goals[ 0 ].enabled = false;
        goals[ 1 ].strengthAlpha = 0.0f;
        goals[ 1 ].pinRotation = 0.0f;
        goals[ 2 ].bone = TOE_L;
        goals[ 3 ].bone = -1;
        solver.Solve( untouchedModel, untouched, goals, 4 );
        ASSERT_TRUE( BitEqual( bindLocal, untouched ) && BitEqual( bindModel, untouchedModel ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FullBodyIk: A goal that is out of reach straightens the limb towards it, unless it may stretch" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildBody( skeleton, true ) );
        CORE::CString problem;
        CPose local;
        CModelSpacePose model;
        ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
        const CModelSpacePose bind( model );
        const TVector hip = bind.GetTranslation( THIGH_L );
        const TVector far( 0.5f, 2.5f, 0.3f );

        CORE::CDataNode settings;
        MakeSettings( settings, "pinToInput", false );
        CFullBodyIkSolver solver;
        ASSERT_TRUE( solver.Bind( skeleton, settings, problem ) );
        CFullBodyIkSolver::SGoal goal = MakeGoal( solver, "foot_l", far );
        solver.Solve( model, local, &goal, 1 );
        const Float32 reach = Distance( bind.GetTranslation( THIGH_L ), bind.GetTranslation( CALF_L ) ) + Distance( bind.GetTranslation( CALF_L ), bind.GetTranslation( FOOT_L ) );
        const TVector toFoot = model.GetTranslation( FOOT_L ) - hip;
        const TVector toGoal = far - hip;
        ASSERT_TRUE( fabsf( toFoot.GetLength() - reach ) < 2.0e-3f );
        ASSERT_TRUE( toFoot.Normalized().Dot( toGoal.Normalized() ) > 0.9995f );
        ASSERT_TRUE( Distance( model.GetTranslation( THIGH_L ), hip ) < 1.0e-5f );
        for ( int j=0; j<2; ++j )
        {
            const UInt32 from = j == 0 ? THIGH_L : CALF_L;
            const UInt32 to = j == 0 ? CALF_L : FOOT_L;
            ASSERT_TRUE( fabsf( Distance( model.GetTranslation( from ), model.GetTranslation( to ) ) - Distance( bind.GetTranslation( from ), bind.GetTranslation( to ) ) ) < 1.0e-4f );
        }

        // with stretching allowed the foot gets to the goal, with bones longer than they are
        CORE::CDataNode stretching;
        MakeSettings( stretching, "pinToInput", false );
        stretching.SetAttribute( "allowStretch", true );
        CFullBodyIkSolver stretchy;
        ASSERT_TRUE( stretchy.Bind( skeleton, stretching, problem ) );
        ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
        goal = MakeGoal( stretchy, "foot_l", TVector( 0.1f, 0.0f, 0.0f ) + hip + TVector( 0.0f, -1.2f, 0.0f ) );
        stretchy.Solve( model, local, &goal, 1 );
        ASSERT_TRUE( Distance( model.GetTranslation( FOOT_L ), goal.position ) < 1.0e-3f );
        ASSERT_TRUE( Distance( model.GetTranslation( THIGH_L ), model.GetTranslation( FOOT_L ) ) > reach + 0.1f );
        ASSERT_TRUE( IsConsistent( skeleton, local, model ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FullBodyIk: The rotation of a goal is taken with pinRotation, a joint turns at most MaxAngle per iteration" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildBody( skeleton, false ) );
        CORE::CString problem;
        CORE::CDataNode settings;
        MakeSettings( settings, "pinToInput", false );
        CFullBodyIkSolver solver;
        ASSERT_TRUE( solver.Bind( skeleton, settings, problem ) );
        const TQuaternion turned = TQuaternion::FromXYZW( 0.0f, 0.70710678f, 0.0f, 0.70710678f );
        const Float32 pins[ 3 ] = { 1.0f, 0.0f, 0.5f };
        for ( int p=0; p<3; ++p )
        {
            CPose local;
            CModelSpacePose model;
            ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
            const CModelSpacePose bind( model );
            CFullBodyIkSolver::SGoal goal = MakeGoal( solver, "foot_l", bind.GetTranslation( FOOT_L ) + TVector( 0.0f, 0.05f, 0.0f ) );
            goal.rotation = turned;
            goal.pinRotation = pins[ p ];
            solver.Solve( model, local, &goal, 1 );
            ASSERT_TRUE( Distance( model.GetTranslation( FOOT_L ), goal.position ) < 1.0e-3f );
            const Float32 dot = fabsf( model.GetRotation( FOOT_L ).Dot( turned ) );
            const Float32 angle = 2.0f * acosf( dot < 1.0f ? dot : 1.0f ) * 180.0f / 3.14159265f;
            if ( 0 == p )
                ASSERT_TRUE( angle < 0.5f );
            else
            if ( 1 == p )
                ASSERT_TRUE( angle > 80.0f );
            else
                ASSERT_TRUE( angle > 38.0f && angle < 52.0f );
        }

        CORE::CDataNode slow;
        MakeSettings( slow, "pinToInput", false );
        slow.SetAttribute( "iterations", static_cast< UInt32 >( 1 ) );
        slow.SetAttribute( "maxAngle", 5.0f );
        CFullBodyIkSolver slowSolver;
        ASSERT_TRUE( slowSolver.Bind( skeleton, slow, problem ) );
        CPose local;
        CModelSpacePose model;
        ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
        const CModelSpacePose bind( model );
        CFullBodyIkSolver::SGoal goal = MakeGoal( slowSolver, "foot_l", bind.GetTranslation( FOOT_L ) + TVector( 0.4f, 0.4f, 0.0f ) );
        slowSolver.Solve( model, local, &goal, 1 );
        for ( UInt32 i=0; i<skeleton.GetBoneCount(); ++i )
        {
            const Float32 w = fabsf( local.GetRotation( i ).w );
            ASSERT_TRUE( 2.0f * acosf( w < 1.0f ? w : 1.0f ) * 180.0f / 3.14159265f < 5.02f );
        }
        ASSERT_TRUE( Distance( model.GetTranslation( FOOT_L ), goal.position ) > 0.1f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FullBodyIk: The fullBodyIK modifier takes its goals from parameters and blends with the weight" )
    try
    {
        CAnimationGlobal& global = *CAnimationGlobal::Instance();
        CPoseModifierRegistry& modifiers = global.GetPoseModifierRegistry();
        ASSERT_TRUE( modifiers.IsRegistered( "fullBodyIK" ) );

        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildBody( skeleton, false ) );
        CAnimationParameterBlock parameters;
        CAnimationParameterBlock::SParameterInfo info;
        info.name = "footTarget";
        info.type = ANIMATIONPARAMETERTYPE_VECTOR3;
        const UInt32 targetIndex = parameters.AddParameter( info );
        info.name = "footActive";
        info.type = ANIMATIONPARAMETERTYPE_BOOL;
        const UInt32 activeIndex = parameters.AddParameter( info );

        CORE::CDataNode settings;
        MakeSettings( settings, "pinToInput", false );
        CORE::CDataNode* goals = settings.FindChild( "goals" );
        CORE::CDataNode::const_iterator first = goals->ConstBegin();
        const_cast< CORE::CDataNode* >( *first )->SetAttribute( "positionParameter", "footTarget" );
        const_cast< CORE::CDataNode* >( *first )->SetAttribute( "enabledParameter", "footActive" );

        CORE::CString problem;
        CPoseModifierRegistry::TProductPtr product = modifiers.CreateConfigured( "fullBodyIK", settings, problem );
        ASSERT_FALSE( product.IsNULL() );
        ASSERT_FALSE( product->IsStateful() );
        ASSERT_TRUE( product->BindParameters( parameters, problem ) && product->Bind( skeleton, GUCEF_NULL, problem ) );

        CPose local;
        CModelSpacePose model;
        ASSERT_TRUE( MakeBindPoses( skeleton, local, model ) );
        const CModelSpacePose bind( model );
        const TVector target = bind.GetTranslation( FOOT_L ) + TVector( 0.1f, 0.2f, 0.1f );
        parameters.SetVector3( targetIndex, target.x, target.y, target.z );
        parameters.SetBool( activeIndex, true );
        product->Update( 0.016f, parameters );
        product->Apply( local, model, 1.0f );
        ASSERT_TRUE( Distance( model.GetTranslation( FOOT_L ), target ) < 5.0e-4f );
        // the second goal has no parameter and no position: the right foot stays
        ASSERT_TRUE( Distance( model.GetTranslation( FOOT_R ), bind.GetTranslation( FOOT_R ) ) < 1.0e-4f );
        ASSERT_TRUE( IsConsistent( skeleton, local, model ) );

        // half the weight: in between
        CPose halfLocal;
        CModelSpacePose halfModel;
        ASSERT_TRUE( MakeBindPoses( skeleton, halfLocal, halfModel ) );
        product->Apply( halfLocal, halfModel, 0.5f );
        const Float32 halfMiss = Distance( halfModel.GetTranslation( FOOT_L ), target );
        ASSERT_TRUE( halfMiss > 0.01f && halfMiss < Distance( bind.GetTranslation( FOOT_L ), target ) );
        ASSERT_TRUE( IsConsistent( skeleton, halfLocal, halfModel ) );

        // weight 0 and a switched off goal leave the pose
        CPose offLocal;
        CModelSpacePose offModel;
        ASSERT_TRUE( MakeBindPoses( skeleton, offLocal, offModel ) );
        product->Apply( offLocal, offModel, 0.0f );
        parameters.SetBool( activeIndex, false );
        product->Update( 0.016f, parameters );
        product->Apply( offLocal, offModel, 1.0f );
        CPose bindLocal;
        skeleton.GetBindPose( bindLocal );
        ASSERT_TRUE( BitEqual( bindLocal, offLocal ) );

        // the settings come back, the parameters of the settings must exist, a root and goals are required
        CORE::CDataNode saved;
        ASSERT_TRUE( product->SaveConfig( saved ) );
        ASSERT_TRUE( saved.GetAttributeValueOrChildValueByName( "rootBone" ).AsString( "", true ) == "pelvis" );
        CAnimationParameterBlock empty;
        CPoseModifierRegistry::TProductPtr lacking = modifiers.CreateConfigured( "fullBodyIK", settings, problem );
        ASSERT_FALSE( lacking.IsNULL() );
        ASSERT_FALSE( lacking->BindParameters( empty, problem ) );
        CORE::CDataNode noRoot;
        MakeSettings( noRoot, "pinToInput", false );
        noRoot.SetAttribute( "rootBone", "" );
        ASSERT_TRUE( modifiers.CreateConfigured( "fullBodyIK", noRoot, problem ).IsNULL() );
        CORE::CDataNode noGoals( "settings", GUCEF_DATATYPE_OBJECT );
        noGoals.SetAttribute( "rootBone", "pelvis" );
        ASSERT_TRUE( modifiers.CreateConfigured( "fullBodyIK", noGoals, problem ).IsNULL() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
