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

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestChainRetarget.h"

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

/*-------------------------------------------------------------------------*/

template < typename T >
static CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

static bool
Near( Float32 a, Float32 b, Float32 tolerance )
{
    return fabsf( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

static Float32
Distance( const TVector& a, const TVector& b )
{
    return ( a - b ).GetLength();
}

/*-------------------------------------------------------------------------*/

static bool
SameRotation( const TQuaternion& a, const TQuaternion& b, Float32 tolerance )
{
    return fabsf( a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w ) >= 1.0f - tolerance;
}

/*-------------------------------------------------------------------------*/

static TQuaternion
RotX( Float32 degrees )
{
    return CProceduralSetup::AxisAngle( TVector( 1.0f, 0.0f, 0.0f ), degrees * kPi / 180.0f );
}

/*-------------------------------------------------------------------------*/

/** The angle in degrees of a rotation about x */
static Float32
AngleX( const TQuaternion& q )
{
    return 2.0f * atan2f( q.x, q.w ) * 180.0f / kPi;
}

/*-------------------------------------------------------------------------*/

static void
AddBone( CSkeletonDefinitionBuilder& builder, const CORE::CString& name, Int32 parent, Float32 x, Float32 y, Float32 z )
{
    MATH::TFloat32Transform3D transform;
    transform.position = TVector( x, y, z );
    builder.AddBone( name, parent, transform );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
SpineName( UInt32 index )
{
    return CORE::CString( "spine_0" ) + CORE::ToString( index + 1 );
}

/*-------------------------------------------------------------------------*/

/**
 *  A character standing on the origin: a pelvis at the height of the legs, a spine of 'spineCount' bones of 0.45 m in
 *  all, two arms and two legs. The legs are 'legScale' times as long as those of the unit character. The knees bend a
 *  little to +z, or to -z with 'kneeSign' -1. The feet are on the ground (y = 0).
 */
static bool
BuildBody( CSkeletonDefinition& skeleton, Float32 legScale, UInt32 spineCount, Float32 kneeSign = 1.0f )
{
    CSkeletonDefinitionBuilder builder;
    AddBone( builder, "pelvis", -1, 0.0f, legScale, 0.0f );
    Int32 parent = 0;
    for ( UInt32 s=0; s<spineCount; ++s )
    {
        AddBone( builder, SpineName( s ), parent, 0.0f, 0.45f / static_cast< Float32 >( spineCount ), 0.0f );
        parent = static_cast< Int32 >( 1 + s );
    }
    const Int32 chest = parent;
    const char* const sides[] = { "_l", "_r" };
    const Float32 signs[] = { 1.0f, -1.0f };
    for ( int side=0; side<2; ++side )
    {
        const CORE::CString suffix( sides[ side ] );
        AddBone( builder, "upperarm" + suffix, chest, 0.15f * signs[ side ], 0.1f, 0.0f );
        const Int32 upper = static_cast< Int32 >( builder.GetBoneCount() - 1 );
        AddBone( builder, "lowerarm" + suffix, upper, 0.25f * signs[ side ], 0.0f, 0.0f );
        AddBone( builder, "hand" + suffix, upper + 1, 0.25f * signs[ side ], 0.0f, 0.0f );
        AddBone( builder, "thigh" + suffix, 0, 0.1f * signs[ side ], -0.1f * legScale, 0.0f );
        const Int32 thigh = static_cast< Int32 >( builder.GetBoneCount() - 1 );
        AddBone( builder, "calf" + suffix, thigh, 0.0f, -0.45f * legScale, 0.02f * legScale * kneeSign );
        AddBone( builder, "foot" + suffix, thigh + 1, 0.0f, -0.45f * legScale, -0.02f * legScale * kneeSign );
    }
    return builder.Build( skeleton );
}

/*-------------------------------------------------------------------------*/

static TSkeletonDefinitionPtr
MakeBody( Float32 legScale, UInt32 spineCount, Float32 kneeSign = 1.0f )
{
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    if ( !BuildBody( *skeleton, legScale, spineCount, kneeSign ) )
    {
        GUCEF_DELETE skeleton;
        return TSkeletonDefinitionPtr();
    }
    return Share( skeleton );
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

static TVector
ModelPosition( const CSkeletonDefinition& skeleton, const CPose& local, const char* bone )
{
    CModelSpacePose model;
    ToModel( skeleton, local, model );
    return model.GetTranslation( static_cast< UInt32 >( skeleton.FindBone( bone ) ) );
}

/*-------------------------------------------------------------------------*/

static CORE::CDataNode*
AddGoal( CORE::CDataNode& goals, const char* name, const char* bone )
{
    CORE::CDataNode* goal = goals.AddChild( "goal", GUCEF_DATATYPE_OBJECT );
    goal->SetAttribute( "goal", name );
    goal->SetAttribute( "bone", bone );
    return goal;
}

/*-------------------------------------------------------------------------*/

/** The IK rig of a body: the chains spine, leg_l, leg_r, arm_l, arm_r, the two foot goals and a full body IK solver on them */
static bool
MakeRig( const CSkeletonDefinition& skeleton, UInt32 spineCount, CIkRigDefinition& rig )
{
    rig = CIkRigDefinition();
    CPose local;
    skeleton.GetBindPose( local );
    CModelSpacePose model;
    if ( !ToModel( skeleton, local, model ) )
        return false;
    for ( UInt32 b=0; b<skeleton.GetBoneCount(); ++b )
    {
        CIkRigDefinition::SBone bone;
        bone.name = skeleton.GetBone( b ).name;
        bone.parent = skeleton.GetBone( b ).parent;
        bone.refGlobal = model.GetTransform( b );
        rig.bones.push_back( bone );
    }
    rig.retargetRoot = "pelvis";
    CIkRigDefinition::SChain chain;
    chain.name = "spine";
    chain.start = SpineName( 0 );
    chain.end = SpineName( spineCount - 1 );
    rig.chains.push_back( chain );
    chain.name = "leg_l";
    chain.start = "thigh_l";
    chain.end = "foot_l";
    chain.goal = "foot_l_goal";
    rig.chains.push_back( chain );
    chain.name = "leg_r";
    chain.start = "thigh_r";
    chain.end = "foot_r";
    chain.goal = "foot_r_goal";
    rig.chains.push_back( chain );
    chain.goal = CORE::CString::Empty;
    chain.name = "arm_l";
    chain.start = "upperarm_l";
    chain.end = "hand_l";
    rig.chains.push_back( chain );
    chain.name = "arm_r";
    chain.start = "upperarm_r";
    chain.end = "hand_r";
    rig.chains.push_back( chain );
    CIkRigDefinition::SGoal goal;
    goal.name = "foot_l_goal";
    goal.bone = "foot_l";
    rig.goals.push_back( goal );
    goal.name = "foot_r_goal";
    goal.bone = "foot_r";
    rig.goals.push_back( goal );

    CORE::CDataNode solver( "solver", GUCEF_DATATYPE_OBJECT );
    solver.SetAttribute( "type", "fullBodyIK" );
    solver.SetAttribute( "enabled", true );
    solver.SetAttribute( "rootBone", "pelvis" );
    solver.SetAttribute( "rootBehavior", "pinToInput" );
    CORE::CDataNode* goals = solver.AddChild( "goals", GUCEF_DATATYPE_ARRAY );
    AddGoal( *goals, "foot_l_goal", "foot_l" );
    AddGoal( *goals, "foot_r_goal", "foot_r" );
    rig.solvers.push_back( solver );
    CORE::CString problem;
    return rig.Validate( problem );
}

/*-------------------------------------------------------------------------*/

static const char* const ChainNames[] = { "spine", "leg_l", "leg_r", "arm_l", "arm_r" };

/** The op with the chains of the list, each with the given rotation mode; returns the 'chains' node */
static CRetargeterDefinition::SOp&
AddOp( CRetargeterDefinition& retargeter, const char* type, const char* name )
{
    CRetargeterDefinition::SOp op;
    op.type = type;
    op.name = name;
    op.enabled = true;
    retargeter.ops.push_back( op );
    CRetargeterDefinition::SOp& added = retargeter.ops.back();
    added.settings.SetNodeType( GUCEF_DATATYPE_OBJECT );
    return added;
}

/*-------------------------------------------------------------------------*/

static CORE::CDataNode*
AddChain( CRetargeterDefinition::SOp& op, const char* chain )
{
    CORE::CDataNode* chains = op.settings.FindOrAddChild( "chains", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* node = chains->AddChild( "chain", GUCEF_DATATYPE_OBJECT );
    node->SetAttribute( "targetChain", chain );
    return node;
}

/*-------------------------------------------------------------------------*/

/** The base retargeter: all chains mapped by name, a pelvis motion and the forward kinematics of every chain */
static void
MakeRetargeter( CRetargeterDefinition& retargeter, const char* rotationMode = "interpolated" )
{
    retargeter = CRetargeterDefinition();
    retargeter.sourcePose.name = "Default Pose";
    retargeter.targetPose.name = "Default Pose";
    for ( int c=0; c<5; ++c )
    {
        CRetargeterDefinition::SChainPair pair;
        pair.source = ChainNames[ c ];
        pair.target = ChainNames[ c ];
        retargeter.chainMap.push_back( pair );
    }
    CRetargeterDefinition::SOp& pelvis = AddOp( retargeter, "pelvisMotion", "pelvis" );
    pelvis.settings.SetAttribute( "sourcePelvisBone", "pelvis" );
    pelvis.settings.SetAttribute( "targetPelvisBone", "pelvis" );
    CRetargeterDefinition::SOp& fk = AddOp( retargeter, "fkChains", "fk" );
    for ( int c=0; c<5; ++c )
        AddChain( fk, ChainNames[ c ] )->SetAttribute( "rotationMode", rotationMode );
}

/*-------------------------------------------------------------------------*/

static void
AddIkOps( CRetargeterDefinition& retargeter, Float32 blendToSource = 0.0f )
{
    CRetargeterDefinition::SOp& ik = AddOp( retargeter, "ikChains", "ik" );
    AddChain( ik, "leg_l" )->SetAttribute( "blendToSource", blendToSource );
    AddChain( ik, "leg_r" )->SetAttribute( "blendToSource", blendToSource );
    AddOp( retargeter, "runIkRig", "solve" );
}

/*-------------------------------------------------------------------------*/

/** Everything for one retargeting: two bodies, their rigs and a bound processor */
struct SSetup
{
    TSkeletonDefinitionPtr source;
    TSkeletonDefinitionPtr target;
    CIkRigDefinition sourceRig;
    CIkRigDefinition targetRig;
    CRetargeterDefinition retargeter;
    CChainRetargetProcessor processor;
    CORE::CString::StringVector problems;

    bool Make( Float32 targetLegScale, UInt32 sourceSpine, UInt32 targetSpine )
    {
        source = MakeBody( 1.0f, sourceSpine );
        target = MakeBody( targetLegScale, targetSpine );
        return !source.IsNULL() && !target.IsNULL() && MakeRig( *source, sourceSpine, sourceRig ) && MakeRig( *target, targetSpine, targetRig );
    }

    bool Bind( void )
    {
        problems.clear();
        return processor.Bind( source, sourceRig, target, targetRig, retargeter, problems );
    }
};

/*-------------------------------------------------------------------------*/

static bool
Contains( const CORE::CString::StringVector& lines, const char* text )
{
    for ( size_t i=0; i<lines.size(); ++i )
    {
        if ( lines[ i ].HasSubstr( text, true ) >= 0 )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

static void
Rotate( const CSkeletonDefinition& skeleton, CPose& pose, const char* bone, const TQuaternion& rotation )
{
    const UInt32 index = static_cast< UInt32 >( skeleton.FindBone( bone ) );
    pose.SetRotation( index, ( pose.GetRotation( index ) * rotation ).Normalized() );
}

/*-------------------------------------------------------------------------*/

static void
Translate( const CSkeletonDefinition& skeleton, CPose& pose, const char* bone, const TVector& delta )
{
    const UInt32 index = static_cast< UInt32 >( skeleton.FindBone( bone ) );
    pose.SetTranslation( index, pose.GetTranslation( index ) + delta );
}

/*-------------------------------------------------------------------------*/

static Float32
ModelAngleX( const CSkeletonDefinition& skeleton, const CPose& local, const CORE::CString& bone )
{
    CModelSpacePose model;
    ToModel( skeleton, local, model );
    return AngleX( model.GetRotation( static_cast< UInt32 >( skeleton.FindBone( bone ) ) ) );
}

/*-------------------------------------------------------------------------*/

static bool
WriteToVfs( const CORE::CString& path, const CORE::CDynamicBuffer& data )
{
    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( path, data, 0, true );
}

/*-------------------------------------------------------------------------*/

static bool
StoreText( const CORE::CString& path, const char* text )
{
    CORE::CString content( text );
    CORE::CDynamicBuffer data;
    data.CopyFrom( content.ByteSize() - 1, content.C_String() );
    return WriteToVfs( path, data );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformChainRetargetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: Identical rigs with identity retarget poses give the source pose back" )
    try
    {
        SSetup setup;
        ASSERT_TRUE( setup.Make( 1.0f, 3, 3 ) );
        MakeRetargeter( setup.retargeter );
        ASSERT_TRUE( setup.Bind() );
        ASSERT_TRUE( setup.processor.IsBound() && !setup.processor.IsStateful() && 0 == setup.processor.GetSpeedCurveCount() );
        ASSERT_TRUE( setup.processor.GetSourceSkeleton().GetPointerAlways() == setup.source.GetPointerAlways() );

        CPose input;
        setup.source->GetBindPose( input );
        Translate( *setup.source, input, "pelvis", TVector( 0.3f, -0.05f, 0.2f ) );
        Rotate( *setup.source, input, "pelvis", CProceduralSetup::AxisAngle( TVector( 0.0f, 1.0f, 0.0f ), 0.4f ) );
        Rotate( *setup.source, input, "spine_01", RotX( 12.0f ) );
        Rotate( *setup.source, input, "spine_02", RotX( -7.0f ) );
        Rotate( *setup.source, input, "spine_03", CProceduralSetup::AxisAngle( TVector( 0.0f, 0.0f, 1.0f ), 0.2f ) );
        Rotate( *setup.source, input, "thigh_l", RotX( 25.0f ) );
        Rotate( *setup.source, input, "calf_l", RotX( -30.0f ) );
        Rotate( *setup.source, input, "foot_l", RotX( 10.0f ) );
        Rotate( *setup.source, input, "thigh_r", RotX( -15.0f ) );
        Rotate( *setup.source, input, "upperarm_l", CProceduralSetup::AxisAngle( TVector( 0.0f, 0.0f, 1.0f ), -0.5f ) );
        Rotate( *setup.source, input, "lowerarm_l", RotX( 40.0f ) );
        Rotate( *setup.source, input, "upperarm_r", RotX( 20.0f ) );

        CPose output( setup.target->GetBoneCount() );
        setup.processor.Retarget( input, GUCEF_NULL, 1.0f / 30.0f, output );
        for ( UInt32 b=0; b<input.GetBoneCount(); ++b )
        {
            ASSERT_TRUE( SameRotation( input.GetRotation( b ), output.GetRotation( b ), 1.0e-6f ) );
            ASSERT_TRUE( Distance( input.GetTranslation( b ), output.GetTranslation( b ) ) < 1.0e-5f );
            ASSERT_TRUE( 0 != ( output.GetFlags( b ) & CPose::POSEFLAG_WRITTEN ) );
        }

        // the same with the IK on: the goals are where the feet are, the pose stays
        SSetup withIk;
        ASSERT_TRUE( withIk.Make( 1.0f, 3, 3 ) );
        MakeRetargeter( withIk.retargeter );
        AddIkOps( withIk.retargeter );
        ASSERT_TRUE( withIk.Bind() );
        CPose ikOutput( withIk.target->GetBoneCount() );
        withIk.processor.Retarget( input, GUCEF_NULL, 1.0f / 30.0f, ikOutput );
        CModelSpacePose wanted;
        CModelSpacePose got;
        ToModel( *withIk.source, input, wanted );
        ToModel( *withIk.target, ikOutput, got );
        for ( UInt32 b=0; b<wanted.GetBoneCount(); ++b )
            ASSERT_TRUE( Distance( wanted.GetTranslation( b ), got.GetTranslation( b ) ) < 1.0e-3f );

        // a pose of another size is not touched
        CPose small( 2 );
        withIk.processor.Retarget( small, GUCEF_NULL, 0.0f, ikOutput );
        CPose notTouched( 3 );
        withIk.processor.Retarget( input, GUCEF_NULL, 0.0f, notTouched );
        ASSERT_TRUE( 3 == notTouched.GetBoneCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: A target with legs twice as long gets twice the pelvis height and twice the stride" )
    try
    {
        SSetup setup;
        ASSERT_TRUE( setup.Make( 2.0f, 3, 3 ) );
        MakeRetargeter( setup.retargeter );
        AddIkOps( setup.retargeter );
        ASSERT_TRUE( setup.Bind() );

        CPose input;
        setup.source->GetBindPose( input );
        Translate( *setup.source, input, "pelvis", TVector( 0.3f, -0.1f, 0.2f ) );
        Rotate( *setup.source, input, "thigh_l", RotX( 20.0f ) );
        Rotate( *setup.source, input, "thigh_r", RotX( -20.0f ) );
        CPose output( setup.target->GetBoneCount() );
        setup.processor.Retarget( input, GUCEF_NULL, 1.0f / 30.0f, output );

        // the pelvis: the retarget position plus twice the movement
        const TVector pelvis = ModelPosition( *setup.target, output, "pelvis" );
        ASSERT_TRUE( Distance( pelvis, TVector( 0.6f, 1.8f, 0.4f ) ) < 1.0e-4f );

        // the feet: twice the distance from the hip, the height twice that of the source
        const char* const feet[] = { "foot_l", "foot_r" };
        const char* const thighs[] = { "thigh_l", "thigh_r" };
        for ( int f=0; f<2; ++f )
        {
            const TVector sourceFoot = ModelPosition( *setup.source, input, feet[ f ] );
            const TVector sourceThigh = ModelPosition( *setup.source, input, thighs[ f ] );
            const TVector targetFoot = ModelPosition( *setup.target, output, feet[ f ] );
            const TVector targetThigh = ModelPosition( *setup.target, output, thighs[ f ] );
            const TVector expected = targetThigh + ( sourceFoot - sourceThigh ) * 2.0f;
            ASSERT_TRUE( Near( targetFoot.x, expected.x, 2.0e-3f ) && Near( targetFoot.z, expected.z, 2.0e-3f ) );
            ASSERT_TRUE( Near( targetFoot.y, 2.0f * sourceFoot.y, 3.0e-3f ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: An interpolated chain of 3 bones onto 5 follows the arc fractions of the chains" )
    try
    {
        SSetup setup;
        ASSERT_TRUE( setup.Make( 1.0f, 3, 5 ) );
        MakeRetargeter( setup.retargeter, "interpolated" );
        ASSERT_TRUE( setup.Bind() );

        CPose input;
        setup.source->GetBindPose( input );
        Rotate( *setup.source, input, "spine_01", RotX( 10.0f ) );
        Rotate( *setup.source, input, "spine_02", RotX( 10.0f ) );
        Rotate( *setup.source, input, "spine_03", RotX( 10.0f ) );
        CPose output( setup.target->GetBoneCount() );
        setup.processor.Retarget( input, GUCEF_NULL, 0.0f, output );

        // the arc fractions of both chains
        Float32 sourceFractions[ 3 ];
        Float32 targetFractions[ 5 ];
        TVector positions[ 5 ];
        CPose bindSource;
        setup.source->GetBindPose( bindSource );
        CPose bindTarget;
        setup.target->GetBindPose( bindTarget );
        for ( UInt32 b=0; b<3; ++b )
            positions[ b ] = ModelPosition( *setup.source, bindSource, SpineName( b ).C_String() );
        CChainResampler::ComputeArcFractions( positions, 3, sourceFractions );
        for ( UInt32 b=0; b<5; ++b )
            positions[ b ] = ModelPosition( *setup.target, bindTarget, SpineName( b ).C_String() );
        CChainResampler::ComputeArcFractions( positions, 5, targetFractions );

        // the source bones lie at global angles 10, 20 and 30 degrees; the target bones take the angle at their fraction
        const Float32 sourceAngles[ 3 ] = { 10.0f, 20.0f, 30.0f };
        for ( UInt32 b=0; b<5; ++b )
        {
            UInt32 j = 0;
            while ( j < 1 && sourceFractions[ j + 1 ] <= targetFractions[ b ] )
                ++j;
            const Float32 share = ( targetFractions[ b ] - sourceFractions[ j ] ) / ( sourceFractions[ j + 1 ] - sourceFractions[ j ] );
            const Float32 expected = sourceAngles[ j ] + ( sourceAngles[ j + 1 ] - sourceAngles[ j ] ) * share;
            ASSERT_TRUE( Near( ModelAngleX( *setup.target, output, SpineName( b ) ), expected, 0.05f ) );
        }
        ASSERT_TRUE( Near( ModelAngleX( *setup.target, output, SpineName( 1 ) ), 15.0f, 0.05f ) );
        ASSERT_TRUE( Near( ModelAngleX( *setup.target, output, SpineName( 4 ) ), 30.0f, 0.05f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: oneToOne pairs the bones from the start of the chains and oneToOneReversed from the end" )
    try
    {
        const char* const modes[] = { "oneToOne", "oneToOneReversed" };
        const Float32 expected[ 2 ][ 5 ] = { { 10.0f, 20.0f, 30.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 10.0f, 20.0f, 30.0f } };
        for ( int m=0; m<2; ++m )
        {
            SSetup setup;
            ASSERT_TRUE( setup.Make( 1.0f, 3, 5 ) );
            MakeRetargeter( setup.retargeter, modes[ m ] );
            ASSERT_TRUE( setup.Bind() );
            CPose input;
            setup.source->GetBindPose( input );
            Rotate( *setup.source, input, "spine_01", RotX( 10.0f ) );
            Rotate( *setup.source, input, "spine_02", RotX( 10.0f ) );
            Rotate( *setup.source, input, "spine_03", RotX( 10.0f ) );
            CPose output( setup.target->GetBoneCount() );
            setup.processor.Retarget( input, GUCEF_NULL, 0.0f, output );
            for ( UInt32 b=0; b<5; ++b )
                ASSERT_TRUE( Near( ModelAngleX( *setup.target, output, SpineName( b ) ), expected[ m ][ b ], 0.05f ) );
        }

        // copyLocal takes the local rotation of the bone of the same index
        SSetup local;
        ASSERT_TRUE( local.Make( 1.0f, 3, 3 ) );
        MakeRetargeter( local.retargeter, "copyLocal" );
        ASSERT_TRUE( local.Bind() );
        CPose input;
        local.source->GetBindPose( input );
        Rotate( *local.source, input, "spine_02", RotX( 33.0f ) );
        CPose output( local.target->GetBoneCount() );
        local.processor.Retarget( input, GUCEF_NULL, 0.0f, output );
        ASSERT_TRUE( SameRotation( output.GetRotation( 2 ), RotX( 33.0f ), 1.0e-6f ) );

        // none leaves the retarget pose
        SSetup none;
        ASSERT_TRUE( none.Make( 1.0f, 3, 3 ) );
        MakeRetargeter( none.retargeter, "none" );
        ASSERT_TRUE( none.Bind() );
        none.processor.Retarget( input, GUCEF_NULL, 0.0f, output );
        ASSERT_TRUE( SameRotation( output.GetRotation( 2 ), TQuaternion(), 1.0e-6f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: A rotation offset of the target retarget pose shifts the target rest pose by that offset" )
    try
    {
        SSetup setup;
        ASSERT_TRUE( setup.Make( 1.0f, 3, 3 ) );
        MakeRetargeter( setup.retargeter );
        setup.retargeter.targetPose.boneRotationOffsets[ "thigh_l" ] = RotX( 20.0f );
        setup.retargeter.targetPose.boneRotationOffsets[ "wing" ] = RotX( 20.0f );
        ASSERT_TRUE( setup.Bind() );
        ASSERT_TRUE( Contains( setup.problems, "wing" ) );

        CPose input;
        setup.source->GetBindPose( input );
        CPose output( setup.target->GetBoneCount() );
        setup.processor.Retarget( input, GUCEF_NULL, 0.0f, output );
        const UInt32 thigh = static_cast< UInt32 >( setup.target->FindBone( "thigh_l" ) );
        ASSERT_TRUE( SameRotation( output.GetRotation( thigh ), RotX( 20.0f ), 1.0e-6f ) );
        ASSERT_TRUE( SameRotation( output.GetRotation( thigh + 3 ), TQuaternion(), 1.0e-6f ) );

        // the root translation offset moves the retarget root
        SSetup root;
        ASSERT_TRUE( root.Make( 1.0f, 3, 3 ) );
        MakeRetargeter( root.retargeter );
        root.retargeter.targetPose.rootTranslationOffset = TVector( 0.0f, -0.1f, 0.0f );
        ASSERT_TRUE( root.Bind() );
        root.processor.Retarget( input, GUCEF_NULL, 0.0f, output );
        ASSERT_TRUE( Distance( ModelPosition( *root.target, output, "pelvis" ), TVector( 0.0f, 0.9f, 0.0f ) ) < 1.0e-5f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: Blend to source puts the goal of an IK chain at the end of the source chain" )
    try
    {
        // legs twice as long: the foot of the source is out of the way of where the scaled goal would put the target foot
        const Float32 blends[] = { 1.0f, 0.0f };
        for ( int t=0; t<2; ++t )
        {
            SSetup setup;
            ASSERT_TRUE( setup.Make( 2.0f, 3, 3 ) );
            MakeRetargeter( setup.retargeter );
            AddIkOps( setup.retargeter, blends[ t ] );
            ASSERT_TRUE( setup.Bind() );
            CPose input;
            setup.source->GetBindPose( input );
            Rotate( *setup.source, input, "thigh_l", RotX( 30.0f ) );
            CPose output( setup.target->GetBoneCount() );
            setup.processor.Retarget( input, GUCEF_NULL, 1.0f / 30.0f, output );
            const TVector sourceFoot = ModelPosition( *setup.source, input, "foot_l" );
            const TVector targetFoot = ModelPosition( *setup.target, output, "foot_l" );
            if ( 1 == blends[ t ] )
                ASSERT_TRUE( Distance( sourceFoot, targetFoot ) < 4.0e-3f );
            else
                ASSERT_TRUE( Distance( sourceFoot, targetFoot ) > 0.1f );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: Pin bones copy the global transform of a bone of the target or of the source" )
    try
    {
        for ( int side=0; side<2; ++side )
        {
            SSetup setup;
            ASSERT_TRUE( setup.Make( 1.0f, 3, 3 ) );
            MakeRetargeter( setup.retargeter );
            CRetargeterDefinition::SOp& pin = AddOp( setup.retargeter, "pinBones", "pin" );
            pin.settings.SetAttribute( "pinTo", 0 == side ? "target" : "source" );
            CORE::CDataNode* bones = pin.settings.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
            CORE::CDataNode* node = bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
            node->SetAttribute( "bone", "hand_l" );
            node->SetAttribute( "pinToBone", "foot_r" );
            ASSERT_TRUE( setup.Bind() );
            CPose input;
            setup.source->GetBindPose( input );
            Rotate( *setup.source, input, "thigh_r", RotX( 30.0f ) );
            Rotate( *setup.source, input, "calf_r", RotX( -20.0f ) );
            Translate( *setup.source, input, "pelvis", TVector( 0.0f, 0.0f, 0.25f ) );
            CPose output( setup.target->GetBoneCount() );
            setup.processor.Retarget( input, GUCEF_NULL, 0.0f, output );
            CModelSpacePose model;
            ToModel( *setup.target, output, model );
            CModelSpacePose sourceModel;
            ToModel( *setup.source, input, sourceModel );
            const UInt32 hand = static_cast< UInt32 >( setup.target->FindBone( "hand_l" ) );
            const UInt32 foot = static_cast< UInt32 >( setup.target->FindBone( "foot_r" ) );
            // the pin target is the right foot after the earlier operations: in the target model or in the source model
            const CPose& reference = 0 == side ? static_cast< const CPose& >( model ) : static_cast< const CPose& >( sourceModel );
            ASSERT_TRUE( Distance( model.GetTranslation( hand ), reference.GetTranslation( foot ) ) < 1.0e-4f );
            ASSERT_TRUE( SameRotation( model.GetRotation( hand ), reference.GetRotation( foot ), 1.0e-5f ) );
        }

        // with maintainOffset the offset of the retarget pose stays
        SSetup offset;
        ASSERT_TRUE( offset.Make( 1.0f, 3, 3 ) );
        MakeRetargeter( offset.retargeter );
        CRetargeterDefinition::SOp& pin = AddOp( offset.retargeter, "pinBones", "pin" );
        pin.settings.SetAttribute( "maintainOffset", true );
        CORE::CDataNode* bones = pin.settings.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* node = bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "bone", "hand_l" );
        node->SetAttribute( "pinToBone", "foot_r" );
        ASSERT_TRUE( offset.Bind() );
        CPose input;
        offset.source->GetBindPose( input );
        CPose output( offset.target->GetBoneCount() );
        offset.processor.Retarget( input, GUCEF_NULL, 0.0f, output );
        CPose bind;
        offset.target->GetBindPose( bind );
        ASSERT_TRUE( Distance( ModelPosition( *offset.target, output, "hand_l" ), ModelPosition( *offset.target, bind, "hand_l" ) ) < 1.0e-4f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: Speed planting holds the goal while the speed curve is under the threshold and lets it return through a spring" )
    try
    {
        SSetup setup;
        ASSERT_TRUE( setup.Make( 1.0f, 3, 3 ) );
        MakeRetargeter( setup.retargeter );
        CRetargeterDefinition::SOp& ik = AddOp( setup.retargeter, "ikChains", "ik" );
        AddChain( ik, "leg_l" );
        CRetargeterDefinition::SOp& speed = AddOp( setup.retargeter, "speedPlanting", "plant" );
        CORE::CDataNode* chain = AddChain( speed, "leg_l" );
        chain->SetAttribute( "speedCurveName", "speed_l" );
        speed.settings.SetAttribute( "speedThreshold", 15.0f );
        AddOp( setup.retargeter, "runIkRig", "solve" );
        ASSERT_TRUE( setup.Bind() );
        ASSERT_TRUE( setup.processor.IsStateful() && 1 == setup.processor.GetSpeedCurveCount() && "speed_l" == setup.processor.GetSpeedCurveName( 0 ) );

        CPose input;
        setup.source->GetBindPose( input );
        CPose output( setup.target->GetBoneCount() );
        const Float32 dt = 1.0f / 30.0f;
        Float32 curve = 100.0f;
        setup.processor.Retarget( input, &curve, dt, output );
        const TVector rest = ModelPosition( *setup.target, output, "foot_l" );

        // planted: the source foot swings forward and the target foot stays
        Rotate( *setup.source, input, "thigh_l", RotX( 8.0f ) );
        const TVector swung = ModelPosition( *setup.source, input, "foot_l" );
        ASSERT_TRUE( Distance( swung, rest ) > 0.1f );
        curve = 5.0f;
        for ( int frame=0; frame<5; ++frame )
        {
            setup.processor.Retarget( input, &curve, dt, output );
            ASSERT_TRUE( Distance( ModelPosition( *setup.target, output, "foot_l" ), rest ) < 4.0e-3f );
        }

        // released: the foot does not jump to the goal, it gets there
        curve = 100.0f;
        setup.processor.Retarget( input, &curve, dt, output );
        const Float32 first = Distance( ModelPosition( *setup.target, output, "foot_l" ), swung );
        ASSERT_TRUE( first > 0.05f && first < Distance( rest, swung ) );
        for ( int frame=0; frame<150; ++frame )
            setup.processor.Retarget( input, &curve, dt, output );
        ASSERT_TRUE( Distance( ModelPosition( *setup.target, output, "foot_l" ), swung ) < 4.0e-3f );

        // Reset() forgets the planting; without curve values nothing plants
        setup.processor.Reset();
        setup.processor.Retarget( input, GUCEF_NULL, dt, output );
        ASSERT_TRUE( Distance( ModelPosition( *setup.target, output, "foot_l" ), swung ) < 4.0e-3f );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: Stride warping scales the goals along the forward direction and pole vector alignment turns the bend of a chain" )
    try
    {
        // stride warping: the foot goal moves to half the distance from the pelvis along the forward direction
        {
            SSetup setup;
            ASSERT_TRUE( setup.Make( 1.0f, 3, 3 ) );
            MakeRetargeter( setup.retargeter );
            CRetargeterDefinition::SOp& ik = AddOp( setup.retargeter, "ikChains", "ik" );
            AddChain( ik, "leg_l" );
            CRetargeterDefinition::SOp& warp = AddOp( setup.retargeter, "strideWarping", "warp" );
            warp.settings.SetAttribute( "forwardDirection", "z" );
            warp.settings.SetAttribute( "warpForwards", 0.5f );
            AddOp( setup.retargeter, "runIkRig", "solve" );
            ASSERT_TRUE( setup.Bind() );
            CPose input;
            setup.source->GetBindPose( input );
            Rotate( *setup.source, input, "thigh_l", RotX( 10.0f ) );
            CPose output( setup.target->GetBoneCount() );
            setup.processor.Retarget( input, GUCEF_NULL, 0.0f, output );
            const TVector sourceFoot = ModelPosition( *setup.source, input, "foot_l" );
            const TVector foot = ModelPosition( *setup.target, output, "foot_l" );
            ASSERT_TRUE( Near( foot.z, sourceFoot.z * 0.5f, 4.0e-3f ) && Near( foot.x, sourceFoot.x, 4.0e-3f ) );
        }

        // pole vector: the source knees bend to -z, the target knees to +z; aligned they bend the same way
        {
            SSetup setup;
            setup.source = MakeBody( 1.0f, 3, -1.0f );
            setup.target = MakeBody( 1.0f, 3, 1.0f );
            ASSERT_TRUE( !setup.source.IsNULL() && !setup.target.IsNULL() );
            ASSERT_TRUE( MakeRig( *setup.source, 3, setup.sourceRig ) && MakeRig( *setup.target, 3, setup.targetRig ) );
            MakeRetargeter( setup.retargeter );
            CPose input;
            setup.source->GetBindPose( input );
            CPose output( setup.target->GetBoneCount() );

            ASSERT_TRUE( setup.Bind() );
            setup.processor.Retarget( input, GUCEF_NULL, 0.0f, output );
            Float32 bend = ModelPosition( *setup.target, output, "calf_l" ).z - ModelPosition( *setup.target, output, "thigh_l" ).z;
            ASSERT_TRUE( bend > 0.01f );

            CRetargeterDefinition::SOp& align = AddOp( setup.retargeter, "alignPoleVector", "poles" );
            CORE::CDataNode* chain = AddChain( align, "leg_l" );
            chain->SetAttribute( "alignAlpha", 1.0f );
            ASSERT_TRUE( setup.Bind() );
            setup.processor.Retarget( input, GUCEF_NULL, 0.0f, output );
            bend = ModelPosition( *setup.target, output, "calf_l" ).z - ModelPosition( *setup.target, output, "thigh_l" ).z;
            ASSERT_TRUE( bend < -0.01f );
            // the foot has not moved off the line from the hip
            ASSERT_TRUE( Distance( ModelPosition( *setup.target, output, "foot_l" ), ModelPosition( *setup.source, input, "foot_l" ) ) < 1.0e-3f );
            // the right leg has no alignment and keeps its bend
            ASSERT_TRUE( ModelPosition( *setup.target, output, "calf_r" ).z - ModelPosition( *setup.target, output, "thigh_r" ).z > 0.01f );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: Disabled operations and operations of a disabled parent are skipped" )
    try
    {
        SSetup setup;
        ASSERT_TRUE( setup.Make( 1.0f, 3, 3 ) );
        MakeRetargeter( setup.retargeter );
        setup.retargeter.ops[ 1 ].parent = "group";
        CRetargeterDefinition::SOp& group = AddOp( setup.retargeter, "frobnicate", "group" );
        group.enabled = false;
        // the parent has to come first in the list of the retargeter; move it to the front
        CRetargeterDefinition::SOp moved = setup.retargeter.ops.back();
        setup.retargeter.ops.pop_back();
        setup.retargeter.ops.insert( setup.retargeter.ops.begin(), moved );
        ASSERT_TRUE( setup.Bind() );
        ASSERT_TRUE( Contains( setup.problems, "frobnicate" ) );
        CPose input;
        setup.source->GetBindPose( input );
        Rotate( *setup.source, input, "thigh_l", RotX( 20.0f ) );
        Translate( *setup.source, input, "pelvis", TVector( 0.0f, 0.0f, 0.5f ) );
        CPose output( setup.target->GetBoneCount() );
        setup.processor.Retarget( input, GUCEF_NULL, 0.0f, output );
        // the pelvis motion still runs, the forward kinematics (child of the disabled group) does not
        ASSERT_TRUE( Near( ModelPosition( *setup.target, output, "pelvis" ).z, 0.5f, 1.0e-5f ) );
        ASSERT_TRUE( SameRotation( output.GetRotation( static_cast< UInt32 >( setup.target->FindBone( "thigh_l" ) ) ), TQuaternion(), 1.0e-6f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: Bind refuses what cannot work and names what it leaves out" )
    try
    {
        SSetup setup;
        ASSERT_TRUE( setup.Make( 1.0f, 3, 3 ) );
        MakeRetargeter( setup.retargeter );
        CChainRetargetProcessor processor;
        CORE::CString::StringVector problems;
        ASSERT_FALSE( processor.Bind( TSkeletonDefinitionPtr(), setup.sourceRig, setup.target, setup.targetRig, setup.retargeter, problems ) );
        ASSERT_FALSE( problems.empty() );
        ASSERT_FALSE( processor.IsBound() );

        // a rig whose bones the skeleton does not have
        CSkeletonDefinition* odd = GUCEF_NEW CSkeletonDefinition();
        {
            CSkeletonDefinitionBuilder builder;
            AddBone( builder, "other", -1, 0.0f, 0.0f, 0.0f );
            ASSERT_TRUE( builder.Build( *odd ) );
        }
        TSkeletonDefinitionPtr oddPtr = Share( odd );
        problems.clear();
        ASSERT_FALSE( processor.Bind( oddPtr, setup.sourceRig, setup.target, setup.targetRig, setup.retargeter, problems ) );
        ASSERT_TRUE( Contains( problems, "shares no bone" ) );

        // a chain the rig lacks is left out
        CRetargeterDefinition::SChainPair pair;
        pair.source = "tail";
        pair.target = "tail";
        setup.retargeter.chainMap.push_back( pair );
        ASSERT_TRUE( setup.Bind() );
        ASSERT_TRUE( Contains( setup.problems, "tail" ) );

        // a bound processor can be bound again
        ASSERT_TRUE( setup.Bind() && setup.processor.IsBound() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: BakeClip keeps the duration, events, sync markers and extras and matches the live retarget" )
    try
    {
        SSetup setup;
        ASSERT_TRUE( setup.Make( 2.0f, 3, 3 ) );
        MakeRetargeter( setup.retargeter );
        ASSERT_TRUE( setup.Bind() );

        CAnimationClip* made = GUCEF_NEW CAnimationClip();
        TAnimationClipPtr clip = Share( made );
        made->GetInfo().name = "walk";
        made->GetInfo().duration = 1.0f;
        made->GetInfo().frameRate = 30.0f;
        made->GetInfo().loop = true;
        made->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
        {
            const Float32 times[ 3 ] = { 0.0f, 0.5f, 1.0f };
            const TQuaternion rotations[ 3 ] = { TQuaternion(), RotX( 30.0f ), TQuaternion() };
            CRotationTrack rotation;
            ASSERT_TRUE( rotation.SetKeyedLinear( times, rotations, 3 ) );
            ASSERT_TRUE( made->AddRotationTrack( "spine_01", rotation ) );
            const TVector positions[ 3 ] = { TVector( 0.0f, 1.0f, 0.0f ), TVector( 0.2f, 0.9f, 0.0f ), TVector( 0.0f, 1.0f, 0.0f ) };
            CVectorTrack translation;
            ASSERT_TRUE( translation.SetKeyedLinear( times, positions, 3 ) );
            ASSERT_TRUE( made->AddTranslationTrack( "pelvis", translation ) );
            CScalarTrack curve;
            ASSERT_TRUE( curve.SetConstant( 100.0f ) );
            ASSERT_TRUE( made->AddScalarTrack( "speed_l", curve ) );
        }
        ASSERT_TRUE( made->GetEvents().AddEvent( 0.25f, "step", 3, 0.5f, "left" ) );
        ASSERT_TRUE( made->GetSyncMarkers().AddMarker( 0.5f, "plant" ) );
        made->GetExtras().SetAttribute( "note", "kept" );

        CAnimationClip baked;
        ASSERT_TRUE( setup.processor.BakeClip( *clip, 30.0f, baked ) );
        CORE::CString why;
        ASSERT_TRUE( baked.Validate( &why ) );
        ASSERT_TRUE( Near( baked.GetInfo().duration, 1.0f, 1.0e-6f ) && "walk" == baked.GetInfo().name && baked.GetInfo().loop );
        ASSERT_TRUE( ANIMATIONCLIPSPACE_SKELETON == baked.GetInfo().space && baked.GetInfo().skeletonId == setup.target->GetId() );
        ASSERT_TRUE( 1 == baked.GetEvents().GetEventCount() && Near( baked.GetEvents().GetEvent( 0 ).time, 0.25f, 1.0e-6f ) &&
                     "step" == baked.GetEvents().GetEventName( 0 ) && 3 == baked.GetEvents().GetEvent( 0 ).intValue );
        ASSERT_TRUE( 1 == baked.GetSyncMarkers().GetMarkerCount() && "plant" == baked.GetSyncMarkers().GetMarkerName( 0 ) );
        ASSERT_TRUE( baked.GetExtras().GetAttributeValueOrChildValueByName( "note" ).AsString( "", true ) == "kept" );
        ASSERT_TRUE( baked.FindTrack( "speed_l", ANIMATIONTRACKCHANNEL_SCALAR ) >= 0 );
        for ( UInt32 b=0; b<setup.target->GetBoneCount(); ++b )
        {
            ASSERT_TRUE( baked.FindTrack( setup.target->GetBone( b ).name, ANIMATIONTRACKCHANNEL_ROTATION ) >= 0 );
            ASSERT_TRUE( baked.FindTrack( setup.target->GetBone( b ).name, ANIMATIONTRACKCHANNEL_TRANSLATION ) >= 0 );
        }

        // the baked clip at a sample time equals the live retarget of the source clip at that time
        CClipBinding sourceBinding;
        ASSERT_TRUE( sourceBinding.Bind( clip, setup.source ) );
        CClipBinding::SState sourceState;
        sourceBinding.PrepareState( sourceState );
        CPose sourcePose( setup.source->GetBoneCount() );
        CPose live( setup.target->GetBoneCount() );
        TAnimationClipPtr bakedPtr = Share( GUCEF_NEW CAnimationClip( baked ) );
        CClipBinding targetBinding;
        ASSERT_TRUE( targetBinding.Bind( bakedPtr, setup.target ) );
        CClipBinding::SState targetState;
        targetBinding.PrepareState( targetState );
        CPose bakedPose( setup.target->GetBoneCount() );
        const Float32 times[] = { 0.0f, 0.5f, 1.0f / 3.0f };
        for ( int t=0; t<3; ++t )
        {
            ASSERT_TRUE( sourceBinding.Sample( times[ t ], sourceState, sourcePose ) );
            setup.processor.Retarget( sourcePose, GUCEF_NULL, 0.0f, live );
            ASSERT_TRUE( targetBinding.Sample( times[ t ], targetState, bakedPose ) );
            for ( UInt32 b=0; b<live.GetBoneCount(); ++b )
            {
                ASSERT_TRUE( SameRotation( live.GetRotation( b ), bakedPose.GetRotation( b ), 1.0e-5f ) );
                ASSERT_TRUE( Distance( live.GetTranslation( b ), bakedPose.GetTranslation( b ) ) < 1.0e-4f );
            }
        }

        // refusals: a role space clip, a rate that is not positive
        CAnimationClip role( *clip );
        role.GetInfo().space = ANIMATIONCLIPSPACE_ROLE;
        CAnimationClip other;
        ASSERT_FALSE( setup.processor.BakeClip( role, 30.0f, other ) );
        ASSERT_FALSE( setup.processor.BakeClip( *clip, 0.0f, other ) );
        CChainRetargetProcessor unbound;
        ASSERT_FALSE( unbound.BakeClip( *clip, 30.0f, other ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "ChainRetarget: The retarget graph node plays a graph of the source skeleton on the target skeleton" )
    try
    {
        static const char* const Mount = "chainretargettest";
        CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( directory, "gucefANIMATION_TestApp_ChainRetarget" );
        CORE::CreateDirs( directory );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( directory, Mount, true, false, Mount ) );

        SSetup setup;
        ASSERT_TRUE( setup.Make( 2.0f, 3, 3 ) );
        MakeRetargeter( setup.retargeter );
        const CORE::CString prefix = CORE::CString( Mount ) + "/";
        setup.retargeter.sourceIkRig = prefix + "source.ikrig.json";
        setup.retargeter.targetIkRig = prefix + "target.ikrig.json";
        ASSERT_TRUE( setup.Bind() );

        // the files
        CAnimationJsonCodec json;
        CORE::CDynamicBuffer data;
        {
            CORE::CDynamicBufferAccess access( &data, false );
            ASSERT_TRUE( json.WriteIkRig( setup.sourceRig, access ) );
        }
        ASSERT_TRUE( WriteToVfs( setup.retargeter.sourceIkRig, data ) );
        data.Clear();
        {
            CORE::CDynamicBufferAccess access( &data, false );
            ASSERT_TRUE( json.WriteIkRig( setup.targetRig, access ) );
        }
        ASSERT_TRUE( WriteToVfs( setup.retargeter.targetIkRig, data ) );
        data.Clear();
        {
            CORE::CDynamicBufferAccess access( &data, false );
            ASSERT_TRUE( json.WriteRetargeter( setup.retargeter, access ) );
        }
        ASSERT_TRUE( WriteToVfs( prefix + "body.retargeter.json", data ) );

        CAnimationCodecRegistry::TCodecPtr skeletonCodec = CAnimationGlobal::Instance()->GetCodecRegistry().CreateCodec( "gucskel-json" );
        CAnimationCodecRegistry::TCodecPtr clipCodec = CAnimationGlobal::Instance()->GetCodecRegistry().CreateCodec( "gucanim" );
        ASSERT_TRUE( !skeletonCodec.IsNULL() && !clipCodec.IsNULL() );
        data.Clear();
        {
            CORE::CDynamicBufferAccess access( &data, false );
            ASSERT_TRUE( skeletonCodec->WriteSkeleton( *setup.source, access ) );
        }
        ASSERT_TRUE( WriteToVfs( prefix + "source.gucskel.json", data ) );

        CAnimationClip* made = GUCEF_NEW CAnimationClip();
        TAnimationClipPtr clip = Share( made );
        made->GetInfo().name = "swing";
        made->GetInfo().duration = 1.0f;
        made->GetInfo().space = ANIMATIONCLIPSPACE_SKELETON;
        {
            const Float32 times[ 2 ] = { 0.0f, 1.0f };
            const TQuaternion rotations[ 2 ] = { TQuaternion(), RotX( 40.0f ) };
            CRotationTrack rotation;
            ASSERT_TRUE( rotation.SetKeyedLinear( times, rotations, 2 ) );
            ASSERT_TRUE( made->AddRotationTrack( "spine_01", rotation ) );
            const TVector positions[ 2 ] = { TVector( 0.0f, 1.0f, 0.0f ), TVector( 0.0f, 0.8f, 0.3f ) };
            CVectorTrack translation;
            ASSERT_TRUE( translation.SetKeyedLinear( times, positions, 2 ) );
            ASSERT_TRUE( made->AddTranslationTrack( "pelvis", translation ) );
        }
        data.Clear();
        {
            CORE::CDynamicBufferAccess access( &data, false );
            ASSERT_TRUE( clipCodec->WriteClip( *clip, access ) );
        }
        ASSERT_TRUE( WriteToVfs( prefix + "swing.gucanim", data ) );

        ASSERT_TRUE( StoreText( prefix + "source.animgraph.json",
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"c\",\n"
            "  \"nodes\": [ { \"id\": \"c\", \"kind\": \"clip\", \"clip\": \"chainretargettest/swing.gucanim\" } ] }\n" ) );
        static const char* const parentText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"r\",\n"
            "  \"nodes\": [ { \"id\": \"r\", \"kind\": \"retarget\", \"retargeter\": \"chainretargettest/body.retargeter.json\",\n"
            "    \"sourceSkeleton\": \"chainretargettest/source.gucskel.json\", \"sourceGraph\": \"chainretargettest/source.animgraph.json\" } ] }\n";
        CORE::CString problem;
        ASSERT_TRUE( StoreText( prefix + "parent.animgraph.json", parentText ) );
        CAnimationResourceLoader loader;
        TAnimationGraphDefinitionPtr graphPtr;
        ASSERT_TRUE( loader.LoadGraph( prefix + "parent.animgraph.json", graphPtr, &problem ) );

        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( graphPtr, setup.target, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        CRetargetNode* node = static_cast< CRetargetNode* >( instance.FindNode( "r" ) );
        ASSERT_TRUE( GUCEF_NULL != node && GUCEF_NULL != node->GetSourceInstance() && node->GetProcessor().IsBound() );
        instance.Update( 0.5f );
        CPose output( setup.target->GetBoneCount() );
        ASSERT_TRUE( instance.Evaluate( output ) );

        // the same as the processor on the pose of the source graph
        CPose sourcePose( setup.source->GetBoneCount() );
        ASSERT_TRUE( node->GetSourceInstance()->Evaluate( sourcePose ) );
        CPose expected( setup.target->GetBoneCount() );
        setup.processor.Retarget( sourcePose, GUCEF_NULL, 0.5f, expected );
        for ( UInt32 b=0; b<expected.GetBoneCount(); ++b )
        {
            ASSERT_TRUE( SameRotation( expected.GetRotation( b ), output.GetRotation( b ), 1.0e-5f ) );
            ASSERT_TRUE( Distance( expected.GetTranslation( b ), output.GetTranslation( b ) ) < 1.0e-4f );
        }
        // the animation reached the target: the pelvis moved by twice what the source pelvis moved
        const Float32 sourceHeight = sourcePose.GetTranslation( 0 ).y;
        ASSERT_TRUE( sourceHeight < 0.99f );
        ASSERT_TRUE( Near( output.GetTranslation( 0 ).y, 2.0f * sourceHeight, 1.0e-4f ) );

        // refusals: the node needs its three paths and files that exist
        const CORE::CString missingText = CORE::CString( parentText ).ReplaceSubstr( "body.retargeter.json", "none.retargeter.json" );
        ASSERT_TRUE( StoreText( prefix + "missing.animgraph.json", missingText.C_String() ) );
        TAnimationGraphDefinitionPtr missing;
        CAnimationGraphInstance refused;
        ASSERT_FALSE( loader.LoadGraph( prefix + "missing.animgraph.json", missing, &problem ) &&
                      refused.Instantiate( missing, setup.target, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_TRUE( Contains( CORE::CString::StringVector( 1, problem ), "none.retargeter.json" ) );
        const CORE::CString incompleteText = CORE::CString( parentText ).ReplaceSubstr( ",\n    \"sourceSkeleton\"", ",\n    \"unusedKey\"" );
        ASSERT_TRUE( StoreText( prefix + "incomplete.animgraph.json", incompleteText.C_String() ) );
        TAnimationGraphDefinitionPtr incomplete;
        CAnimationGraphInstance refusedAlso;
        ASSERT_FALSE( loader.LoadGraph( prefix + "incomplete.animgraph.json", incomplete, &problem ) &&
                      refusedAlso.Instantiate( incomplete, setup.target, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_TRUE( vfs.UnmountArchiveByName( Mount ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
