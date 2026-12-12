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

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#include "TestAnimationSupport.h"

#include "TestIkRig.h"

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

static bool
Near( Float32 a, Float32 b )
{
    return fabsf( a - b ) < 1e-4f;
}

/*-------------------------------------------------------------------------*/

static bool
SameTransform( const MATH::TFloat32Transform3D& a, const MATH::TFloat32Transform3D& b )
{
    return Near( a.position.x, b.position.x ) && Near( a.position.y, b.position.y ) && Near( a.position.z, b.position.z ) &&
           Near( a.rotation.x, b.rotation.x ) && Near( a.rotation.y, b.rotation.y ) && Near( a.rotation.z, b.rotation.z ) && Near( a.rotation.w, b.rotation.w ) &&
           Near( a.scale.x, b.scale.x ) && Near( a.scale.y, b.scale.y ) && Near( a.scale.z, b.scale.z );
}

/*-------------------------------------------------------------------------*/

template< typename TDocument >
static bool
DataNodeRoundTrip( const TDocument& in, TDocument& out )
{
    const CORE::CDataNodeSerializableSettings settings;
    CORE::CDataNode tree;
    return in.Serialize( tree, settings ) && out.Deserialize( tree, settings );
}

/*-------------------------------------------------------------------------*/

/** Through the JSON text of the codec: the types that go to disk */
static bool
JsonRoundTrip( const CIkRigDefinition& in, CIkRigDefinition& out )
{
    const CAnimationJsonCodec codec;
    CORE::CDynamicBuffer data;
    {
        CORE::CDynamicBufferAccess access( &data, false );
        if ( !codec.WriteIkRig( in, access ) )
            return false;
    }
    CORE::CDynamicBufferAccess access( data );
    return codec.ReadIkRig( access, out );
}

static bool
JsonRoundTrip( const CRetargeterDefinition& in, CRetargeterDefinition& out )
{
    const CAnimationJsonCodec codec;
    CORE::CDynamicBuffer data;
    {
        CORE::CDynamicBufferAccess access( &data, false );
        if ( !codec.WriteRetargeter( in, access ) )
            return false;
    }
    CORE::CDynamicBufferAccess access( data );
    return codec.ReadRetargeter( access, out );
}

static bool
JsonRoundTrip( const CRigProgramDefinition& in, CRigProgramDefinition& out )
{
    const CAnimationJsonCodec codec;
    CORE::CDynamicBuffer data;
    {
        CORE::CDynamicBufferAccess access( &data, false );
        if ( !codec.WriteRigProgram( in, access ) )
            return false;
    }
    CORE::CDynamicBufferAccess access( data );
    return codec.ReadRigProgram( access, out );
}

static bool
JsonRoundTrip( const CSkeletonDefinition& in, CSkeletonDefinition& out )
{
    const CAnimationJsonCodec codec;
    CORE::CDynamicBuffer data;
    {
        CORE::CDynamicBufferAccess access( &data, false );
        if ( !codec.WriteSkeleton( in, access ) )
            return false;
    }
    CORE::CDynamicBufferAccess access( data );
    return codec.ReadSkeleton( access, out );
}

/*-------------------------------------------------------------------------*/

static CIkRigDefinition::SBone
MakeRigBone( const char* name, Int32 parent, Float32 x, Float32 y, Float32 z )
{
    CIkRigDefinition::SBone bone;
    bone.name = name;
    bone.parent = parent;
    bone.refGlobal.position = MATH::TFloat32Vector3D( x, y, z );
    return bone;
}

/*-------------------------------------------------------------------------*/

/** pelvis, two legs (thigh, calf, foot) and a spine with a hand chain on the left: 0 pelvis, 1 thigh_l, 2 calf_l, 3 foot_l, 4 thigh_r, 5 calf_r, 6 foot_r */
static CIkRigDefinition
MakeRig( void )
{
    CIkRigDefinition rig;
    rig.bones.push_back( MakeRigBone( "pelvis", -1, 0.0f, 1.0f, 0.0f ) );
    rig.bones.push_back( MakeRigBone( "thigh_l", 0, 0.1f, 1.0f, 0.0f ) );
    rig.bones.push_back( MakeRigBone( "calf_l", 1, 0.1f, 0.5f, 0.0f ) );
    rig.bones.push_back( MakeRigBone( "foot_l", 2, 0.1f, 0.0f, 0.0f ) );
    rig.bones.push_back( MakeRigBone( "thigh_r", 0, -0.1f, 1.0f, 0.0f ) );
    rig.bones.push_back( MakeRigBone( "calf_r", 4, -0.1f, 0.5f, 0.0f ) );
    rig.bones.push_back( MakeRigBone( "foot_r", 5, -0.1f, 0.0f, 0.0f ) );
    rig.retargetRoot = "pelvis";

    CIkRigDefinition::SGoal goalLeft;
    goalLeft.name = "foot_l_goal";
    goalLeft.bone = "foot_l";
    CIkRigDefinition::SGoal goalRight;
    goalRight.name = "foot_r_goal";
    goalRight.bone = "foot_r";
    rig.goals.push_back( goalLeft );
    rig.goals.push_back( goalRight );

    CIkRigDefinition::SChain legLeft;
    legLeft.name = "leg_l";
    legLeft.start = "thigh_l";
    legLeft.end = "foot_l";
    legLeft.goal = "foot_l_goal";
    CIkRigDefinition::SChain legRight;
    legRight.name = "leg_r";
    legRight.start = "thigh_r";
    legRight.end = "foot_r";
    legRight.goal = "foot_r_goal";
    CIkRigDefinition::SChain pelvis;
    pelvis.name = "pelvis";
    pelvis.start = "pelvis";
    pelvis.end = "pelvis";
    rig.chains.push_back( legLeft );
    rig.chains.push_back( legRight );
    rig.chains.push_back( pelvis );

    CORE::CDataNode solver( "solver", GUCEF_DATATYPE_OBJECT );
    solver.SetAttribute( "type", "fullBodyIK" );
    solver.SetAttribute( "enabled", true );
    solver.SetAttribute( "rootBone", "pelvis" );
    solver.SetAttribute( "iterations", static_cast< UInt32 >( 30 ) );
    solver.SetAttribute( "rootBehavior", "free" );
    CORE::CDataNode* goals = solver.AddChild( "goals", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* goal = goals->AddChild( "goal", GUCEF_DATATYPE_OBJECT );
    goal->SetAttribute( "goal", "foot_l_goal" );
    goal->SetAttribute( "bone", "foot_l" );
    goal = goals->AddChild( "goal", GUCEF_DATATYPE_OBJECT );
    goal->SetAttribute( "goal", "foot_r_goal" );
    goal->SetAttribute( "bone", "foot_r" );
    rig.solvers.push_back( solver );
    return rig;
}

/*-------------------------------------------------------------------------*/

static bool
SameRigs( const CIkRigDefinition& a, const CIkRigDefinition& b )
{
    if ( a.bones.size() != b.bones.size() || !( a.retargetRoot == b.retargetRoot ) || a.chains.size() != b.chains.size() ||
         a.goals.size() != b.goals.size() || a.solvers.size() != b.solvers.size() )
        return false;
    for ( size_t i=0; i<a.bones.size(); ++i )
    {
        if ( !( a.bones[ i ].name == b.bones[ i ].name ) || a.bones[ i ].parent != b.bones[ i ].parent || !SameTransform( a.bones[ i ].refGlobal, b.bones[ i ].refGlobal ) )
            return false;
    }
    for ( size_t i=0; i<a.chains.size(); ++i )
    {
        if ( !( a.chains[ i ].name == b.chains[ i ].name ) || !( a.chains[ i ].start == b.chains[ i ].start ) ||
             !( a.chains[ i ].end == b.chains[ i ].end ) || !( a.chains[ i ].goal == b.chains[ i ].goal ) )
            return false;
    }
    for ( size_t i=0; i<a.goals.size(); ++i )
    {
        if ( !( a.goals[ i ].name == b.goals[ i ].name ) || !( a.goals[ i ].bone == b.goals[ i ].bone ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
SameSolverGoals( const CIkRigDefinition& a, const CIkRigDefinition& b )
{
    const CORE::CDataNode* goalsA = a.solvers[ 0 ].FindChild( "goals" );
    const CORE::CDataNode* goalsB = b.solvers[ 0 ].FindChild( "goals" );
    if ( GUCEF_NULL == goalsA || GUCEF_NULL == goalsB || goalsA->GetNrOfChildNodes() != goalsB->GetNrOfChildNodes() || 2 != goalsB->GetNrOfChildNodes() )
        return false;
    CORE::CDataNode::const_iterator i = goalsA->ConstBegin();
    CORE::CDataNode::const_iterator j = goalsB->ConstBegin();
    while ( i != goalsA->ConstEnd() )
    {
        if ( !( (*i)->GetAttributeValueOrChildValueByName( "bone" ).AsString( "", true ) == (*j)->GetAttributeValueOrChildValueByName( "bone" ).AsString( "", true ) ) )
            return false;
        ++i;
        ++j;
    }
    return a.solvers[ 0 ].GetAttributeValueOrChildValueByName( "rootBehavior" ).AsString( "", true ) == b.solvers[ 0 ].GetAttributeValueOrChildValueByName( "rootBehavior" ).AsString( "", true ) &&
           30 == b.solvers[ 0 ].GetAttributeValueOrChildValueByName( "iterations" ).AsUInt32( 0, true );
}

/*-------------------------------------------------------------------------*/

static CRetargeterDefinition
MakeRetargeter( void )
{
    CRetargeterDefinition retargeter;
    retargeter.sourceIkRig = "/rigs/source.ikrig.json";
    retargeter.targetIkRig = "/rigs/target.ikrig.json";
    retargeter.sourcePose.name = "Default Pose";
    retargeter.targetPose.name = "A Pose";
    retargeter.targetPose.rootTranslationOffset = MATH::TFloat32Vector3D( 0.0f, 0.25f, -0.5f );
    retargeter.targetPose.boneRotationOffsets[ "thigh_l" ] = MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, 0.70710678f, 0.70710678f );
    retargeter.targetPose.boneRotationOffsets[ "thigh_r" ] = MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.38268343f, 0.0f, 0.92387953f );

    CRetargeterDefinition::SChainPair pair;
    pair.source = "leg_l";
    pair.target = "leg_l";
    retargeter.chainMap.push_back( pair );
    pair.source = "leg_r";
    pair.target = "leg_r";
    retargeter.chainMap.push_back( pair );

    CRetargeterDefinition::SOp pelvis;
    pelvis.type = CRetargeterDefinition::TypePelvisMotion;
    pelvis.name = "Pelvis Motion";
    pelvis.settings.SetAttribute( "sourcePelvisBone", "pelvis" );
    pelvis.settings.SetAttribute( "targetPelvisBone", "pelvis" );
    pelvis.settings.SetAttribute( "scaleVertical", 1.5f );
    retargeter.ops.push_back( pelvis );

    CRetargeterDefinition::SOp fk;
    fk.type = CRetargeterDefinition::TypeFkChains;
    fk.name = "FK Chains";
    fk.parent = "Pelvis Motion";
    CORE::CDataNode* chains = fk.settings.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* chain = chains->AddChild( "chain", GUCEF_DATATYPE_OBJECT );
    chain->SetAttribute( "targetChain", "leg_l" );
    chain->SetAttribute( "rotationMode", "interpolated" );
    chain->SetAttribute( "rotationAlpha", 0.75f );
    chain = chains->AddChild( "chain", GUCEF_DATATYPE_OBJECT );
    chain->SetAttribute( "targetChain", "leg_r" );
    chain->SetAttribute( "rotationMode", "oneToOne" );
    retargeter.ops.push_back( fk );

    CRetargeterDefinition::SOp disabled;
    disabled.type = CRetargeterDefinition::TypeStrideWarping;
    disabled.name = "Stride Warping";
    disabled.enabled = false;
    retargeter.ops.push_back( disabled );

    CRetargeterDefinition::SOp unknown;
    unknown.type = "futureOp";
    retargeter.ops.push_back( unknown );
    return retargeter;
}

/*-------------------------------------------------------------------------*/

static bool
SameRetargeters( const CRetargeterDefinition& a, const CRetargeterDefinition& b )
{
    if ( !( a.sourceIkRig == b.sourceIkRig ) || !( a.targetIkRig == b.targetIkRig ) || !( a.sourcePose.name == b.sourcePose.name ) ||
         !( a.targetPose.name == b.targetPose.name ) || a.chainMap.size() != b.chainMap.size() || a.ops.size() != b.ops.size() ||
         a.targetPose.boneRotationOffsets.size() != b.targetPose.boneRotationOffsets.size() )
        return false;
    if ( !Near( a.targetPose.rootTranslationOffset.y, b.targetPose.rootTranslationOffset.y ) || !Near( a.targetPose.rootTranslationOffset.z, b.targetPose.rootTranslationOffset.z ) )
        return false;
    GUCEF::map< CORE::CString, MATH::TFloat32Quaternion >::const_iterator i = a.targetPose.boneRotationOffsets.begin();
    while ( i != a.targetPose.boneRotationOffsets.end() )
    {
        GUCEF::map< CORE::CString, MATH::TFloat32Quaternion >::const_iterator j = b.targetPose.boneRotationOffsets.find( (*i).first );
        if ( j == b.targetPose.boneRotationOffsets.end() || !Near( (*i).second.z, (*j).second.z ) || !Near( (*i).second.y, (*j).second.y ) || !Near( (*i).second.w, (*j).second.w ) )
            return false;
        ++i;
    }
    for ( size_t n=0; n<a.chainMap.size(); ++n )
    {
        if ( !( a.chainMap[ n ].source == b.chainMap[ n ].source ) || !( a.chainMap[ n ].target == b.chainMap[ n ].target ) )
            return false;
    }
    for ( size_t n=0; n<a.ops.size(); ++n )
    {
        if ( !( a.ops[ n ].type == b.ops[ n ].type ) || !( a.ops[ n ].name == b.ops[ n ].name ) ||
             !( a.ops[ n ].parent == b.ops[ n ].parent ) || a.ops[ n ].enabled != b.ops[ n ].enabled )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static CRigProgramDefinition::SInput
MakeLiteral( const char* pin, const char* literal )
{
    CRigProgramDefinition::SInput input;
    input.pin = pin;
    input.literal = literal;
    return input;
}

static CRigProgramDefinition::SInput
MakeLink( const char* pin, const char* node, const char* outputPin )
{
    CRigProgramDefinition::SInput input;
    input.pin = pin;
    input.node = node;
    input.outputPin = outputPin;
    return input;
}

/*-------------------------------------------------------------------------*/

/** begin -> get the transform of a bone, set its rotation from it, in one sequence */
static CRigProgramDefinition
MakeProgram( void )
{
    CRigProgramDefinition program;
    program.units = "cm";
    program.axes = "unreal";
    CRigProgramDefinition::SVariable variable;
    variable.name = "ZOffset";
    variable.type = "float";
    variable.defaultValue = "0.0";
    program.variables.push_back( variable );
    variable.name = "ShouldTrace";
    variable.type = "bool";
    variable.defaultValue = "True";
    program.variables.push_back( variable );

    CRigProgramDefinition::SNode begin;
    begin.id = "n0";
    begin.unit = "BeginExecution";
    begin.outputs.push_back( "ExecuteContext" );
    program.nodes.push_back( begin );

    CRigProgramDefinition::SNode get;
    get.id = "n1";
    get.unit = "GetTransform";
    get.inputs.push_back( MakeLiteral( "Item", "(Type=Bone,Name=\"thigh_l\")" ) );
    get.inputs.push_back( MakeLiteral( "Space", "GlobalSpace" ) );
    get.outputs.push_back( "Transform" );
    program.nodes.push_back( get );

    CRigProgramDefinition::SNode set;
    set.id = "n2";
    set.unit = "SetRotation";
    set.inputs.push_back( MakeLiteral( "Item", "(Type=Bone,Name=\"calf_l\")" ) );
    set.inputs.push_back( MakeLink( "Value", "n1", "Transform" ) );
    set.inputs.push_back( MakeLiteral( "Weight", "1.000000" ) );
    program.nodes.push_back( set );

    program.events[ CRigProgramDefinition::EventForward ].push_back( "n0" );
    program.events[ CRigProgramDefinition::EventForward ].push_back( "n1" );
    program.events[ CRigProgramDefinition::EventForward ].push_back( "n2" );
    program.events[ CRigProgramDefinition::EventConstruction ];
    return program;
}

/*-------------------------------------------------------------------------*/

static bool
SamePrograms( const CRigProgramDefinition& a, const CRigProgramDefinition& b )
{
    if ( !( a.units == b.units ) || !( a.axes == b.axes ) || a.variables.size() != b.variables.size() || a.nodes.size() != b.nodes.size() ||
         a.events.size() != b.events.size() )
        return false;
    for ( size_t i=0; i<a.variables.size(); ++i )
    {
        if ( !( a.variables[ i ].name == b.variables[ i ].name ) || !( a.variables[ i ].type == b.variables[ i ].type ) || !( a.variables[ i ].defaultValue == b.variables[ i ].defaultValue ) )
            return false;
    }
    for ( size_t n=0; n<a.nodes.size(); ++n )
    {
        const CRigProgramDefinition::SNode& x = a.nodes[ n ];
        const CRigProgramDefinition::SNode& y = b.nodes[ n ];
        if ( !( x.id == y.id ) || !( x.unit == y.unit ) || x.inputs.size() != y.inputs.size() || x.outputs.size() != y.outputs.size() )
            return false;
        for ( size_t i=0; i<x.inputs.size(); ++i )
        {
            const CRigProgramDefinition::SInput* other = y.FindInput( x.inputs[ i ].pin );
            if ( GUCEF_NULL == other || x.inputs[ i ].IsLink() != other->IsLink() || !( x.inputs[ i ].literal == other->literal ) ||
                 !( x.inputs[ i ].node == other->node ) || !( x.inputs[ i ].outputPin == other->outputPin ) )
                return false;
        }
    }
    CRigProgramDefinition::TEventMap::const_iterator e = a.events.begin();
    while ( e != a.events.end() )
    {
        const CORE::CString::StringVector* other = b.FindEvent( (*e).first );
        if ( GUCEF_NULL == other || *other != (*e).second )
            return false;
        ++e;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Root (bone 0), Mid (1, child of Root) and Tip (2, child of Mid), each 1 up of its parent */
static bool
BuildChainSkeleton( CSkeletonDefinition& skeleton )
{
    CSkeletonDefinitionBuilder builder;
    MATH::TFloat32Transform3D transform;
    transform.position.y = 1.0f;
    builder.AddBone( "Root", -1, transform );
    builder.AddBone( "Mid", 0, transform );
    transform.position.y = 2.0f;
    builder.AddBone( "Tip", 1, transform );
    return builder.Build( skeleton );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformIkRigTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "IkRig: The DataNode form round trips and lookups work" )
    try
    {
        const CIkRigDefinition rig = MakeRig();
        CORE::CString problem;
        ASSERT_TRUE( rig.Validate( problem ) );

        CIkRigDefinition read;
        ASSERT_TRUE( DataNodeRoundTrip( rig, read ) );
        ASSERT_TRUE( SameRigs( rig, read ) );
        ASSERT_TRUE( SameSolverGoals( rig, read ) );

        ASSERT_TRUE( GUCEF_NULL != read.FindChain( "leg_r" ) && GUCEF_NULL == read.FindChain( "arm" ) );
        ASSERT_TRUE( GUCEF_NULL != read.FindGoal( "foot_l_goal" ) && GUCEF_NULL == read.FindGoal( "nothing" ) );
        ASSERT_TRUE( 6 == read.FindBone( "foot_r" ) && -1 == read.FindBone( "nothing" ) );
        ASSERT_TRUE( CIkRigDefinition::IsSolverEnabled( read.solvers[ 0 ] ) );

        CIkRigDefinition::TUInt32Vector indices;
        ASSERT_TRUE( read.GetChainBones( *read.FindChain( "leg_l" ), indices ) );
        ASSERT_TRUE( 3 == indices.size() && 1 == indices[ 0 ] && 2 == indices[ 1 ] && 3 == indices[ 2 ] );
        ASSERT_TRUE( read.GetChainBones( *read.FindChain( "pelvis" ), indices ) && 1 == indices.size() && 0 == indices[ 0 ] );

        CORE::CICloneable* cloned = rig.Clone();
        ASSERT_TRUE( GUCEF_NULL != cloned );
        ASSERT_TRUE( SameRigs( rig, *static_cast< CIkRigDefinition* >( cloned ) ) );
        GUCEF_DELETE cloned;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "IkRig: Validate rejects a chain whose end is not below its start" )
    try
    {
        CORE::CString problem;
        CIkRigDefinition rig = MakeRig();
        rig.chains[ 0 ].start = "calf_l";
        rig.chains[ 0 ].end = "thigh_l";
        ASSERT_FALSE( rig.Validate( problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        CIkRigDefinition::TUInt32Vector indices;
        ASSERT_FALSE( rig.GetChainBones( rig.chains[ 0 ], indices ) );
        ASSERT_TRUE( indices.empty() );

        // across the two legs
        rig = MakeRig();
        rig.chains[ 0 ].end = "foot_r";
        ASSERT_FALSE( rig.Validate( problem ) );

        // the DataNode form refuses to be written and read
        const CORE::CDataNodeSerializableSettings settings;
        CORE::CDataNode tree;
        ASSERT_FALSE( rig.Serialize( tree, settings ) );
        CIkRigDefinition valid = MakeRig();
        CORE::CDataNode validTree;
        ASSERT_TRUE( valid.Serialize( validTree, settings ) );
        CORE::CDataNode* chainNode = const_cast< CORE::CDataNode* >( validTree.FindChild( "chains" )->FindChild( "chain" ) );
        ASSERT_TRUE( GUCEF_NULL != chainNode );
        chainNode->SetAttribute( "start", "foot_l" );
        chainNode->SetAttribute( "end", "thigh_l" );
        CIkRigDefinition target = MakeRig();
        target.retargetRoot = "kept";
        ASSERT_FALSE( target.Deserialize( validTree, settings ) );
        ASSERT_TRUE( target.retargetRoot == "kept" );

        // the other rules
        rig = MakeRig();
        rig.bones[ 2 ].parent = 5;
        ASSERT_FALSE( rig.Validate( problem ) );
        rig = MakeRig();
        rig.bones[ 3 ].name = "thigh_l";
        ASSERT_FALSE( rig.Validate( problem ) );
        rig = MakeRig();
        rig.goals[ 0 ].bone = "missing";
        ASSERT_FALSE( rig.Validate( problem ) );
        rig = MakeRig();
        rig.chains[ 1 ].goal = "missing";
        ASSERT_FALSE( rig.Validate( problem ) );
        rig = MakeRig();
        rig.retargetRoot = "missing";
        ASSERT_FALSE( rig.Validate( problem ) );
        rig = MakeRig();
        rig.solvers[ 0 ].SetAttribute( "type", "" );
        ASSERT_FALSE( rig.Validate( problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "IkRig: MapToSkeleton leaves out bones the skeleton lacks" )
    try
    {
        const CIkRigDefinition rig = MakeRig();
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildChainSkeleton( skeleton ) );
        CIkRigDefinition::TInt32Vector indices;
        CORE::CString::StringVector problems;
        ASSERT_FALSE( rig.MapToSkeleton( skeleton, indices, problems ) );
        ASSERT_TRUE( 7 == indices.size() && 7 == problems.size() );

        CIkRigDefinition small;
        small.bones.push_back( MakeRigBone( "Root", -1, 0.0f, 0.0f, 0.0f ) );
        small.bones.push_back( MakeRigBone( "Mid", 0, 0.0f, 1.0f, 0.0f ) );
        small.bones.push_back( MakeRigBone( "VB Hand", 1, 0.0f, 2.0f, 0.0f ) );
        ASSERT_FALSE( small.MapToSkeleton( skeleton, indices, problems ) );
        ASSERT_TRUE( 1 == problems.size() && 0 == indices[ 0 ] && 1 == indices[ 1 ] && -1 == indices[ 2 ] );
        small.bones.pop_back();
        ASSERT_TRUE( small.MapToSkeleton( skeleton, indices, problems ) && problems.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "IkRig: The JSON forms of the rig, retargeter and rig program round trip" )
    try
    {
        if ( !LoadJsonCodecForTests() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestIkRig: The JSON data store codec is not available, skipping" );
        }
        else
        {
            const CIkRigDefinition rig = MakeRig();
            CIkRigDefinition readRig;
            ASSERT_TRUE( JsonRoundTrip( rig, readRig ) );
            ASSERT_TRUE( SameRigs( rig, readRig ) );
            ASSERT_TRUE( SameSolverGoals( rig, readRig ) );

            const CRetargeterDefinition retargeter = MakeRetargeter();
            CRetargeterDefinition readRetargeter;
            ASSERT_TRUE( JsonRoundTrip( retargeter, readRetargeter ) );
            ASSERT_TRUE( SameRetargeters( retargeter, readRetargeter ) );
            // the settings of an operation, with a nested array of objects, come back
            const CRetargeterDefinition::SOp* fk = readRetargeter.FindOp( "FK Chains" );
            ASSERT_TRUE( GUCEF_NULL != fk && "Pelvis Motion" == fk->parent );
            const CORE::CDataNode* chains = fk->settings.FindChild( "chains" );
            ASSERT_TRUE( GUCEF_NULL != chains && 2 == chains->GetNrOfChildNodes() );
            ASSERT_TRUE( chains->ConstBegin() != chains->ConstEnd() );
            ASSERT_TRUE( (*chains->ConstBegin())->GetAttributeValueOrChildValueByName( "targetChain" ).AsString( "", true ) == "leg_l" );
            ASSERT_TRUE( Near( 0.75f, (*chains->ConstBegin())->GetAttributeValueOrChildValueByName( "rotationAlpha" ).AsFloat32( 0.0f, true ) ) );
            const CRetargeterDefinition::SOp* pelvis = readRetargeter.FindOp( "Pelvis Motion" );
            ASSERT_TRUE( GUCEF_NULL != pelvis && Near( 1.5f, pelvis->settings.GetAttributeValueOrChildValueByName( "scaleVertical" ).AsFloat32( 0.0f, true ) ) );
            ASSERT_TRUE( !readRetargeter.FindOp( "Stride Warping" )->enabled );
            ASSERT_TRUE( readRetargeter.ops[ 3 ].type == "futureOp" && !CRetargeterDefinition::IsKnownOpType( "futureOp" ) );
            ASSERT_TRUE( GUCEF_NULL != readRetargeter.FindChainPairForTarget( "leg_r" ) && GUCEF_NULL == readRetargeter.FindChainPairForTarget( "arm" ) );

            const CRigProgramDefinition program = MakeProgram();
            CRigProgramDefinition readProgram;
            ASSERT_TRUE( JsonRoundTrip( program, readProgram ) );
            ASSERT_TRUE( SamePrograms( program, readProgram ) );
            ASSERT_TRUE( readProgram.FindNode( "n2" )->FindInput( "Item" )->literal == "(Type=Bone,Name=\"calf_l\")" );
            ASSERT_TRUE( readProgram.FindNode( "n2" )->FindInput( "Value" )->IsLink() );
            ASSERT_TRUE( readProgram.FindVariable( "ShouldTrace" )->defaultValue == "True" );
            ASSERT_TRUE( GUCEF_NULL != readProgram.FindEvent( "construction" ) && readProgram.FindEvent( "construction" )->empty() );

            // the extensions of the files
            ASSERT_TRUE( CORE::CString( "ikrig.json" ) == CAnimationJsonCodec::IkRigFileExtension );
            ASSERT_TRUE( CORE::CString( "retargeter.json" ) == CAnimationJsonCodec::RetargeterFileExtension );
            ASSERT_TRUE( CORE::CString( "rigprogram.json" ) == CAnimationJsonCodec::RigProgramFileExtension );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "IkRig: The retargeter DataNode form round trips and invalid ones are rejected" )
    try
    {
        const CRetargeterDefinition retargeter = MakeRetargeter();
        CORE::CString problem;
        ASSERT_TRUE( retargeter.Validate( problem ) );
        CRetargeterDefinition read;
        ASSERT_TRUE( DataNodeRoundTrip( retargeter, read ) );
        ASSERT_TRUE( SameRetargeters( retargeter, read ) );

        CRetargeterDefinition invalid = MakeRetargeter();
        CRetargeterDefinition::SChainPair twice;
        twice.source = "other";
        twice.target = "leg_l";
        invalid.chainMap.push_back( twice );
        ASSERT_FALSE( invalid.Validate( problem ) );

        invalid = MakeRetargeter();
        invalid.ops[ 1 ].parent = "No Such Op";
        ASSERT_FALSE( invalid.Validate( problem ) );

        invalid = MakeRetargeter();
        invalid.ops[ 2 ].name = "FK Chains";
        ASSERT_FALSE( invalid.Validate( problem ) );

        invalid = MakeRetargeter();
        invalid.ops[ 0 ].type = "";
        ASSERT_FALSE( invalid.Validate( problem ) );

        invalid = MakeRetargeter();
        invalid.targetPose.boneRotationOffsets[ "thigh_l" ] = MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.0f, 0.0f, 0.0f );
        ASSERT_FALSE( invalid.Validate( problem ) );

        const CORE::CDataNodeSerializableSettings settings;
        CORE::CDataNode tree;
        ASSERT_FALSE( invalid.Serialize( tree, settings ) );
        CRetargeterDefinition target = MakeRetargeter();
        CORE::CDataNode wrong( "doc", GUCEF_DATATYPE_OBJECT );
        wrong.SetAttribute( "format", "ikrig" );
        wrong.SetAttribute( "version", static_cast< UInt32 >( 1 ) );
        ASSERT_FALSE( target.Deserialize( wrong, settings ) );
        ASSERT_TRUE( SameRetargeters( target, retargeter ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "IkRig: The rig program DataNode form round trips and invalid ones are rejected" )
    try
    {
        const CRigProgramDefinition program = MakeProgram();
        CORE::CString problem;
        ASSERT_TRUE( program.Validate( problem ) );
        CRigProgramDefinition read;
        ASSERT_TRUE( DataNodeRoundTrip( program, read ) );
        ASSERT_TRUE( SamePrograms( program, read ) );

        CRigProgramDefinition invalid = MakeProgram();
        invalid.nodes[ 2 ].inputs[ 1 ].node = "n9";
        ASSERT_FALSE( invalid.Validate( problem ) );

        invalid = MakeProgram();
        invalid.nodes[ 2 ].inputs[ 1 ].outputPin = "NoSuchPin";
        ASSERT_FALSE( invalid.Validate( problem ) );

        invalid = MakeProgram();
        invalid.events[ "forward" ].push_back( "n9" );
        ASSERT_FALSE( invalid.Validate( problem ) );

        invalid = MakeProgram();
        invalid.events[ "forward" ].push_back( "n1" );
        ASSERT_FALSE( invalid.Validate( problem ) );

        invalid = MakeProgram();
        invalid.nodes[ 1 ].id = "n0";
        ASSERT_FALSE( invalid.Validate( problem ) );

        invalid = MakeProgram();
        invalid.variables[ 1 ].name = "ZOffset";
        ASSERT_FALSE( invalid.Validate( problem ) );

        invalid = MakeProgram();
        invalid.nodes[ 1 ].unit = "";
        ASSERT_FALSE( invalid.Validate( problem ) );

        invalid = MakeProgram();
        invalid.nodes[ 1 ].inputs.push_back( MakeLiteral( "Item", "again" ) );
        ASSERT_FALSE( invalid.Validate( problem ) );

        // a link to a node that comes later in the list is fine
        CRigProgramDefinition forward = MakeProgram();
        forward.nodes[ 1 ].inputs.push_back( MakeLink( "Late", "n2", "" ) );
        ASSERT_TRUE( forward.Validate( problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: translation retarget modes have names" )
    try
    {
        for ( Int32 i=0; i<TRANSLATIONRETARGET_COUNT; ++i )
        {
            TTranslationRetargetMode mode = TRANSLATIONRETARGET_ANIMATION;
            const TTranslationRetargetMode expected = static_cast< TTranslationRetargetMode >( i );
            ASSERT_TRUE( FromString( ToString( expected ), mode ) && expected == mode );
        }
        TTranslationRetargetMode mode = TRANSLATIONRETARGET_SKELETON;
        ASSERT_TRUE( FromString( "ORIENTANDSCALE", mode ) && TRANSLATIONRETARGET_ORIENTANDSCALE == mode );
        ASSERT_FALSE( FromString( "sideways", mode ) );
        ASSERT_TRUE( TRANSLATIONRETARGET_ORIENTANDSCALE == mode );
        ASSERT_TRUE( CORE::CString( "unknown" ) == ToString( TRANSLATIONRETARGET_COUNT ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: A version 1 file is read with the mode animation everywhere and nothing else" )
    try
    {
        if ( !LoadJsonCodecForTests() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestIkRig: The JSON data store codec is not available, skipping" );
        }
        else
        {
            const char* const text =
                "{ \"format\": \"gucskel\", \"version\": 1, \"id\": \"old\", \"bones\": ["
                "  { \"name\": \"Root\", \"parent\": -1, \"position\": { \"x\": 0, \"y\": 0, \"z\": 0 }, \"rotation\": { \"x\": 0, \"y\": 0, \"z\": 0, \"w\": 1 }, \"scale\": { \"x\": 1, \"y\": 1, \"z\": 1 } },"
                "  { \"name\": \"Mid\", \"parent\": 0, \"position\": { \"x\": 0, \"y\": 1, \"z\": 0 }, \"rotation\": { \"x\": 0, \"y\": 0, \"z\": 0, \"w\": 1 }, \"scale\": { \"x\": 1, \"y\": 1, \"z\": 1 } } ] }";
            CORE::CDataNode tree;
            ASSERT_TRUE( ParseJsonText( text, tree ) );
            CSkeletonDefinition skeleton;
            ASSERT_TRUE( skeleton.Deserialize( tree, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( 2 == skeleton.GetBoneCount() );
            for ( UInt32 i=0; i<skeleton.GetBoneCount(); ++i )
            {
                ASSERT_TRUE( TRANSLATIONRETARGET_ANIMATION == skeleton.GetBone( i ).translationRetarget );
                ASSERT_TRUE( TRANSLATIONRETARGET_ANIMATION == skeleton.GetTranslationRetargetMode( i ) );
            }
            ASSERT_TRUE( skeleton.GetRetargetSources().empty() && 0 == skeleton.GetLodCount() && skeleton.GetVirtualBones().empty() );
            ASSERT_TRUE( skeleton.GetLodRemovedBones( 0 ).empty() && GUCEF_NULL == skeleton.FindRetargetSource( "x" ) );

            // the version after the highest one is refused
            CORE::CDataNode future;
            ASSERT_TRUE( ParseJsonText( "{ \"format\": \"gucskel\", \"version\": 3, \"bones\": [] }", future ) );
            ASSERT_FALSE( skeleton.Deserialize( future, CORE::CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( 2 == skeleton.GetBoneCount() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: Version 2 modes, retarget sources, level of detail bones and virtual bones round trip" )
    try
    {
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( BuildChainSkeleton( skeleton ) );
        ASSERT_TRUE( skeleton.SetTranslationRetargetMode( 1, TRANSLATIONRETARGET_SKELETON ) );
        ASSERT_TRUE( skeleton.SetTranslationRetargetMode( 2, TRANSLATIONRETARGET_ORIENTANDSCALE ) );
        ASSERT_FALSE( skeleton.SetTranslationRetargetMode( 3, TRANSLATIONRETARGET_SKELETON ) );
        ASSERT_TRUE( TRANSLATIONRETARGET_ANIMATION == skeleton.GetTranslationRetargetMode( 0 ) && TRANSLATIONRETARGET_ANIMATION == skeleton.GetTranslationRetargetMode( 7 ) );

        CPose source( 3 );
        source.SetTranslation( 1, MATH::TFloat32Vector3D( 0.0f, 2.0f, 0.0f ) );
        source.SetRotation( 2, MATH::TFloat32Quaternion::FromXYZW( 0.0f, 0.70710678f, 0.0f, 0.70710678f ) );
        ASSERT_TRUE( skeleton.SetRetargetSource( "SKM_Other", source ) );
        ASSERT_FALSE( skeleton.SetRetargetSource( "wrong", CPose( 2 ) ) );
        ASSERT_FALSE( skeleton.SetRetargetSource( "", source ) );

        CSkeletonDefinition::TUInt32Vector removed;
        removed.push_back( 2 );
        removed.push_back( 1 );
        removed.push_back( 2 );
        ASSERT_TRUE( skeleton.SetLodRemovedBones( 1, removed ) );
        ASSERT_TRUE( 2 == skeleton.GetLodCount() && skeleton.GetLodRemovedBones( 0 ).empty() );
        ASSERT_TRUE( 2 == skeleton.GetLodRemovedBones( 1 ).size() && 1 == skeleton.GetLodRemovedBones( 1 )[ 0 ] && 2 == skeleton.GetLodRemovedBones( 1 )[ 1 ] );
        removed.push_back( 9 );
        ASSERT_FALSE( skeleton.SetLodRemovedBones( 2, removed ) );
        ASSERT_TRUE( 2 == skeleton.GetLodCount() );

        CSkeletonDefinition::SVirtualBone virtualBone;
        virtualBone.name = "VB Tip";
        virtualBone.source = "Mid";
        virtualBone.target = "Tip";
        ASSERT_TRUE( skeleton.AddVirtualBone( virtualBone ) );
        ASSERT_FALSE( skeleton.AddVirtualBone( virtualBone ) );
        virtualBone.name = "Mid";
        ASSERT_FALSE( skeleton.AddVirtualBone( virtualBone ) );
        virtualBone.name = "VB Other";
        virtualBone.target = "Missing";
        ASSERT_FALSE( skeleton.AddVirtualBone( virtualBone ) );
        ASSERT_TRUE( 1 == skeleton.GetVirtualBones().size() );

        // the content hash is that of the bones only
        CSkeletonDefinition plain;
        ASSERT_TRUE( BuildChainSkeleton( plain ) );
        ASSERT_TRUE( plain.GetContentHash() == skeleton.GetContentHash() );

        const CORE::CDataNodeSerializableSettings settings;
        CORE::CDataNode tree;
        ASSERT_TRUE( skeleton.Serialize( tree, settings ) );
        ASSERT_TRUE( 2 == tree.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true ) );
        CSkeletonDefinition read;
        ASSERT_TRUE( read.Deserialize( tree, settings ) );

        CSkeletonDefinition copy( skeleton );
        CSkeletonDefinition* candidates[ 2 ] = { &read, &copy };
        for ( int c=0; c<2; ++c )
        {
            const CSkeletonDefinition& check = *candidates[ c ];
            ASSERT_TRUE( 3 == check.GetBoneCount() );
            ASSERT_TRUE( TRANSLATIONRETARGET_ANIMATION == check.GetTranslationRetargetMode( 0 ) );
            ASSERT_TRUE( TRANSLATIONRETARGET_SKELETON == check.GetTranslationRetargetMode( 1 ) );
            ASSERT_TRUE( TRANSLATIONRETARGET_ORIENTANDSCALE == check.GetTranslationRetargetMode( 2 ) );
            const CPose* pose = check.FindRetargetSource( "SKM_Other" );
            ASSERT_TRUE( GUCEF_NULL != pose && 3 == pose->GetBoneCount() );
            ASSERT_TRUE( Near( 2.0f, pose->GetTranslation( 1 ).y ) && Near( 0.0f, pose->GetTranslation( 0 ).y ) && Near( 0.70710678f, pose->GetRotation( 2 ).y ) );
            ASSERT_TRUE( 2 == check.GetLodCount() && 2 == check.GetLodRemovedBones( 1 ).size() );
            ASSERT_TRUE( 1 == check.GetVirtualBones().size() && check.GetVirtualBones()[ 0 ].name == "VB Tip" && check.GetVirtualBones()[ 0 ].source == "Mid" );
        }

        if ( LoadJsonCodecForTests() )
        {
            CSkeletonDefinition viaJson;
            ASSERT_TRUE( JsonRoundTrip( skeleton, viaJson ) );
            ASSERT_TRUE( TRANSLATIONRETARGET_SKELETON == viaJson.GetTranslationRetargetMode( 1 ) && TRANSLATIONRETARGET_ORIENTANDSCALE == viaJson.GetTranslationRetargetMode( 2 ) );
            ASSERT_TRUE( GUCEF_NULL != viaJson.FindRetargetSource( "SKM_Other" ) && Near( 2.0f, viaJson.FindRetargetSource( "SKM_Other" )->GetTranslation( 1 ).y ) );
            ASSERT_TRUE( 2 == viaJson.GetLodCount() && viaJson.GetLodRemovedBones( 0 ).empty() && 2 == viaJson.GetLodRemovedBones( 1 ).size() );
            ASSERT_TRUE( 1 == viaJson.GetVirtualBones().size() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SkeletonDefinition: Version 2 data follows the bones by name, whatever their order, and invalid data is refused" )
    try
    {
        // the bones of the file are not parent first: the order of the builder differs, the data follows the names
        CORE::CDataNode tree( "doc", GUCEF_DATATYPE_OBJECT );
        tree.SetAttribute( "format", "gucskel" );
        tree.SetAttribute( "version", static_cast< UInt32 >( 2 ) );
        CORE::CDataNode* bones = tree.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        const CORE::CDataNodeSerializableSettings settings;
        MATH::TFloat32Transform3D transform;
        transform.position.y = 1.0f;
        CORE::CDataNode* tip = bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
        tip->SetAttribute( "name", "Tip" );
        tip->SetAttribute( "parent", static_cast< Int32 >( 1 ) );
        tip->SetAttribute( "translationRetarget", "animationRelative" );
        transform.Serialize( *tip, settings );
        CORE::CDataNode* root = bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
        root->SetAttribute( "name", "Root" );
        root->SetAttribute( "parent", static_cast< Int32 >( -1 ) );
        transform.Serialize( *root, settings );
        CSkeletonDefinition skeleton;
        ASSERT_TRUE( skeleton.Deserialize( tree, settings ) );
        const Int32 tipIndex = skeleton.FindBone( "Tip" );
        const Int32 rootIndex = skeleton.FindBone( "Root" );
        ASSERT_TRUE( tipIndex > rootIndex && rootIndex >= 0 );
        ASSERT_TRUE( TRANSLATIONRETARGET_ANIMATIONRELATIVE == skeleton.GetTranslationRetargetMode( static_cast< UInt32 >( tipIndex ) ) );
        ASSERT_TRUE( TRANSLATIONRETARGET_ANIMATION == skeleton.GetTranslationRetargetMode( static_cast< UInt32 >( rootIndex ) ) );

        // the sources are in the order of the bones of the file: Tip first
        CORE::CDataNode* sources = tree.AddChild( "retargetSources", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* pose = sources->AddChild( "Other", GUCEF_DATATYPE_ARRAY );
        MATH::TFloat32Transform3D tipTransform;
        tipTransform.position.x = 7.0f;
        MATH::TFloat32Transform3D rootTransform;
        rootTransform.position.x = 3.0f;
        CORE::CDataNode* node = pose->AddChild( "", GUCEF_DATATYPE_OBJECT );
        tipTransform.Serialize( *node, settings );
        node = pose->AddChild( "", GUCEF_DATATYPE_OBJECT );
        rootTransform.Serialize( *node, settings );
        CSkeletonDefinition withSource;
        ASSERT_TRUE( withSource.Deserialize( tree, settings ) );
        const CPose* read = withSource.FindRetargetSource( "Other" );
        ASSERT_TRUE( GUCEF_NULL != read );
        ASSERT_TRUE( Near( 7.0f, read->GetTranslation( static_cast< UInt32 >( withSource.FindBone( "Tip" ) ) ).x ) );
        ASSERT_TRUE( Near( 3.0f, read->GetTranslation( static_cast< UInt32 >( withSource.FindBone( "Root" ) ) ).x ) );

        // a source with the wrong number of transforms
        pose->AddChild( "", GUCEF_DATATYPE_OBJECT );
        CSkeletonDefinition refused;
        ASSERT_FALSE( refused.Deserialize( tree, settings ) );
        ASSERT_TRUE( 0 == refused.GetBoneCount() );

        // an unknown mode
        tip->SetAttribute( "translationRetarget", "sideways" );
        CORE::CDataNode noSources( "doc", GUCEF_DATATYPE_OBJECT );
        noSources.SetAttribute( "format", "gucskel" );
        noSources.SetAttribute( "version", static_cast< UInt32 >( 2 ) );
        CORE::CDataNode* oneBone = noSources.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* only = oneBone->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
        only->SetAttribute( "name", "Root" );
        only->SetAttribute( "parent", static_cast< Int32 >( -1 ) );
        only->SetAttribute( "translationRetarget", "sideways" );
        transform.Serialize( *only, settings );
        ASSERT_FALSE( refused.Deserialize( noSources, settings ) );

        // a level that removes a bone that does not exist
        only->SetAttribute( "translationRetarget", "skeleton" );
        CORE::CDataNode* lods = noSources.AddChild( "lodBoneRemoval", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* lod = lods->AddChild( "", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* name = lod->AddChild( "", GUCEF_DATATYPE_STRING );
        name->SetValue( CORE::CVariant( CORE::CString( "Nowhere" ) ) );
        ASSERT_FALSE( refused.Deserialize( noSources, settings ) );
        name->SetValue( CORE::CVariant( CORE::CString( "Root" ) ) );
        ASSERT_TRUE( refused.Deserialize( noSources, settings ) );
        ASSERT_TRUE( 1 == refused.GetLodCount() && 1 == refused.GetLodRemovedBones( 0 ).size() && TRANSLATIONRETARGET_SKELETON == refused.GetTranslationRetargetMode( 0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
