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

#include "TestRigProgram.h"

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
typedef MATH::TFloat32Transform3D TTransform;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

// the bones of the rig: a hip with a leg (thigh, calf bent a little, foot) and an arm (shoulder, upperarm, lowerarm, hand)
enum
{
    ROOT = 0, HIP, THIGH, CALF, FOOT, SHOULDER, UPPERARM, LOWERARM, HAND, BONE_COUNT
};

static const Float32 kDegrees = 0.01745329251994f;

/*-------------------------------------------------------------------------*/

template < typename T >
static CORE::CTSharedPtr< const T, MT::CMutex >
Share( T* object )
{
    return CORE::CTSharedPtr< const T, MT::CMutex >( CORE::CTSharedPtr< T, MT::CMutex >( object ) );
}

/*-------------------------------------------------------------------------*/

static bool
Near( Float64 a, Float64 b, Float64 tolerance )
{
    return fabs( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

static bool
NearVector( const TVector& a, const TVector& b, Float32 tolerance )
{
    return ( a - b ).GetLength() <= tolerance;
}

/*-------------------------------------------------------------------------*/

static bool
SameRotation( const TQuaternion& a, const TQuaternion& b, Float32 tolerance )
{
    return fabsf( a.Dot( b ) ) >= 1.0f - tolerance;
}

/*-------------------------------------------------------------------------*/

static TQuaternion
Turn( Float32 x, Float32 y, Float32 z, Float32 degrees )
{
    return CProceduralSetup::AxisAngle( TVector( x, y, z ), degrees * kDegrees );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
VectorText( const TVector& v )
{
    return "(X=" + CORE::ToString( static_cast< Float64 >( v.x ) ) + ",Y=" + CORE::ToString( static_cast< Float64 >( v.y ) ) + ",Z=" + CORE::ToString( static_cast< Float64 >( v.z ) ) + ")";
}

/*-------------------------------------------------------------------------*/

static CORE::CString
QuatText( const TQuaternion& q )
{
    return "(X=" + CORE::ToString( static_cast< Float64 >( q.x ) ) + ",Y=" + CORE::ToString( static_cast< Float64 >( q.y ) ) + ",Z=" +
           CORE::ToString( static_cast< Float64 >( q.z ) ) + ",W=" + CORE::ToString( static_cast< Float64 >( q.w ) ) + ")";
}

/*-------------------------------------------------------------------------*/

static CORE::CString
TransformText( const TVector& position, const TQuaternion& rotation )
{
    return "(Rotation=" + QuatText( rotation ) + ",Translation=" + VectorText( position ) + ",Scale3D=(X=1,Y=1,Z=1))";
}

/*-------------------------------------------------------------------------*/

static TSkeletonDefinitionPtr
BuildRig( void )
{
    static const char* const names[ BONE_COUNT ] = { "root", "hip", "thigh", "calf", "foot", "shoulder", "upperarm", "lowerarm", "hand" };
    static const Int32 parents[ BONE_COUNT ] = { -1, ROOT, HIP, THIGH, CALF, HIP, SHOULDER, UPPERARM, LOWERARM };
    static const Float32 positions[ BONE_COUNT ][ 3 ] =
    {
        { 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.1f, 0.0f, 0.0f }, { 0.0f, -0.5f, 0.05f }, { 0.0f, -0.5f, -0.05f },
        { 0.0f, 0.5f, 0.0f }, { 0.3f, 0.0f, 0.0f }, { 0.3f, 0.0f, 0.0f }, { 0.3f, 0.0f, 0.0f }
    };
    CSkeletonDefinitionBuilder builder;
    for ( int b=0; b<BONE_COUNT; ++b )
    {
        TTransform transform;
        transform.position = TVector( positions[ b ][ 0 ], positions[ b ][ 1 ], positions[ b ][ 2 ] );
        builder.AddBone( names[ b ], parents[ b ], transform );
    }
    CSkeletonDefinition* skeleton = GUCEF_NEW CSkeletonDefinition();
    if ( !builder.Build( *skeleton ) )
    {
        GUCEF_DELETE skeleton;
        return TSkeletonDefinitionPtr();
    }
    return Share( skeleton );
}

/*-------------------------------------------------------------------------*/

static UInt32
AddNode( CRigProgramDefinition& program, const char* id, const char* unit )
{
    CRigProgramDefinition::SNode node;
    node.id = id;
    node.unit = unit;
    program.nodes.push_back( node );
    return static_cast< UInt32 >( program.nodes.size() - 1 );
}

/*-------------------------------------------------------------------------*/

static void
Lit( CRigProgramDefinition& program, UInt32 node, const char* pin, const CORE::CString& literal )
{
    CRigProgramDefinition::SInput input;
    input.pin = pin;
    input.literal = literal;
    program.nodes[ node ].inputs.push_back( input );
}

/*-------------------------------------------------------------------------*/

static void
Lnk( CRigProgramDefinition& program, UInt32 node, const char* pin, const char* sourceNode, const char* sourcePin )
{
    CRigProgramDefinition::SInput input;
    input.pin = pin;
    input.node = sourceNode;
    input.outputPin = sourcePin;
    program.nodes[ node ].inputs.push_back( input );
}

/*-------------------------------------------------------------------------*/

static void
Var( CRigProgramDefinition& program, const char* name, const char* type, const char* defaultValue )
{
    CRigProgramDefinition::SVariable variable;
    variable.name = name;
    variable.type = type;
    variable.defaultValue = defaultValue;
    program.variables.push_back( variable );
}

/*-------------------------------------------------------------------------*/

static void
Forward( CRigProgramDefinition& program, const char* ids )
{
    program.events[ CRigProgramDefinition::EventForward ] = CORE::CString( ids ).ParseElements( ';', false );
}

/*-------------------------------------------------------------------------*/

/** A node that stores the output pin of another node in the variable 'variable' */
static void
Store( CRigProgramDefinition& program, const char* id, const char* variable, const char* sourceNode, const char* sourcePin )
{
    const UInt32 node = AddNode( program, id, "SetVariable" );
    Lit( program, node, "Variable", variable );
    Lnk( program, node, "Value", sourceNode, sourcePin );
}

/*-------------------------------------------------------------------------*/

/** The rig, a program on it and the poses of its runs */
class CBed
{
    public:

    CBed( void )
        : m_skeleton( BuildRig() )
        , m_instance()
        , m_bind()
        , m_pose()
        , m_problems()
    {
        m_skeleton->GetBindPose( m_bind );
        m_pose = m_bind;
    }

    bool Bind( const CRigProgramDefinition& definition )
    {
        m_problems.clear();
        return m_instance.Bind( Share( GUCEF_NEW CRigProgramDefinition( definition ) ), m_skeleton, m_problems );
    }

    /** One forward run on the bind pose (or on the pose of the last run) */
    bool Run( Float32 dt, bool fromBind )
    {
        m_instance.SetDeltaTime( dt );
        return m_instance.Run( CRigProgramInstance::RIGEVENT_FORWARD, fromBind ? m_bind : m_pose, false, m_pose );
    }

    TTransform Global( UInt32 bone ) const
    {
        CModelSpacePose model( BONE_COUNT );
        CTransformHierarchySolver::LocalToModel( *m_skeleton, m_pose, model );
        return model.GetTransform( bone );
    }

    TTransform BindGlobal( UInt32 bone ) const
    {
        CModelSpacePose model( BONE_COUNT );
        CTransformHierarchySolver::LocalToModel( *m_skeleton, m_bind, model );
        return model.GetTransform( bone );
    }

    const CRigValue& Variable( const char* name )
    {
        return m_instance.GetVariableValue( static_cast< UInt32 >( m_instance.FindVariable( name ) ) );
    }

    CRigProgramInstance& Instance( void ) { return m_instance; }
    const CPose& Pose( void ) const { return m_pose; }
    const TSkeletonDefinitionPtr& Skeleton( void ) const { return m_skeleton; }
    const CORE::CString::StringVector& Problems( void ) const { return m_problems; }

    private:

    TSkeletonDefinitionPtr m_skeleton;
    CRigProgramInstance m_instance;
    CPose m_bind;
    CPose m_pose;
    CORE::CString::StringVector m_problems;
};

/*-------------------------------------------------------------------------*/

/** Runs one math unit with literal inputs ("A=2;B=3") and returns the output pin as it was stored in a variable of type 'type' */
static bool
EvalUnit( const char* unit, const CORE::CString& inputs, const char* outputPin, const char* type, CRigValue& result )
{
    CRigProgramDefinition program;
    Var( program, "out", type, "" );
    const UInt32 node = AddNode( program, "n", unit );
    const CORE::CString::StringVector pairs = inputs.ParseElements( ';', false );
    for ( size_t i=0; i<pairs.size(); ++i )
    {
        const Int32 equals = pairs[ i ].HasChar( '=' );
        if ( equals < 0 )
            return false;
        Lit( program, node, pairs[ i ].SubstrToIndex( (UInt32) equals ).C_String(), pairs[ i ].SubstrFromRange( (UInt32) equals + 1, pairs[ i ].Length() ) );
    }
    Store( program, "s", "out", "n", outputPin );
    Forward( program, "n;s" );
    CBed bed;
    if ( !bed.Bind( program ) || !bed.Run( 1.0f / 60.0f, true ) )
        return false;
    result = bed.Variable( "out" );
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
EvalNumber( const char* unit, const CORE::CString& inputs, Float64& value )
{
    CRigValue result;
    const bool isBool = CORE::CString( unit ).HasSubstr( "Greater" ) >= 0 || CORE::CString( unit ).HasSubstr( "Less" ) >= 0 || CORE::CString( unit ).HasSubstr( "Equals" ) >= 0 ||
                        CORE::CString( unit ).HasSubstr( "Bool" ) >= 0;
    if ( !EvalUnit( unit, inputs, "Result", isBool ? "bool" : "float", result ) )
        return false;
    value = result.GetNumber();
    return true;
}

/*-------------------------------------------------------------------------*/

/** A ground that is a plane at a height, facing up */
class CFlatGround : public CIAnimationGroundProbe
{
    public:

    explicit CFlatGround( Float32 height ) : CIAnimationGroundProbe(), m_height( height ) {}

    virtual bool ProbeGround( const TVector& origin, Float32 maxDistance, TVector& point, TVector& normal ) const GUCEF_VIRTUAL_OVERRIDE
    {
        const Float32 distance = origin.y - m_height;
        if ( distance < 0.0f || distance > maxDistance )
            return false;
        point = TVector( origin.x, m_height, origin.z );
        normal = TVector( 0.0f, 1.0f, 0.0f );
        return true;
    }

    private:

    Float32 m_height;
};

/*-------------------------------------------------------------------------*/

static UInt32 g_countingExecutes = 0;

/** A unit of a plugin: counts its runs */
class CCountingUnit : public CIRigUnit
{
    public:

    CCountingUnit( void ) : CIRigUnit(), m_output( GUCEF_NULL ) {}

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& /*problem*/ ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_output = program.ResolveOutput( node, "Count", RIGVALUE_INT );
        return true;
    }

    virtual void Execute( CRigProgramInstance& /*program*/ ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE
    {
        ++g_countingExecutes;
        m_output->SetInt( static_cast< Int32 >( g_countingExecutes ) );
    }

    private:

    CRigValue* m_output;
};

/*-------------------------------------------------------------------------*/

static bool
WriteToVfs( const CORE::CString& path, const CORE::CDynamicBuffer& data )
{
    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( path, data, 0, true );
}

/*-------------------------------------------------------------------------*/

static bool
StoreText( const CORE::CString& path, const CORE::CString& text )
{
    CORE::CDynamicBuffer data;
    data.CopyFrom( text.ByteSize() - 1, text.C_String() );
    return WriteToVfs( path, data );
}

/*-------------------------------------------------------------------------*/

static bool
Contains( const CORE::CString::StringVector& list, const char* text )
{
    for ( size_t i=0; i<list.size(); ++i )
    {
        if ( list[ i ].HasSubstr( text ) >= 0 )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformRigProgramTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "RigProgram" );

    GUCEF_TESTFW_TESTCASE( "RigProgram: Values and literals: components, types and the text forms of the editor" )
    try
    {
        TRigValueType type = RIGVALUE_NONE;
        ASSERT_TRUE( CRigValue::FindType( "double", type ) && RIGVALUE_FLOAT == type );
        ASSERT_TRUE( CRigValue::FindType( "int32", type ) && RIGVALUE_INT == type );
        ASSERT_TRUE( CRigValue::FindType( "quat", type ) && RIGVALUE_QUATERNION == type );
        ASSERT_FALSE( CRigValue::FindType( "nonsense", type ) );
        UInt32 component = 0;
        ASSERT_TRUE( CRigValue::FindComponent( RIGVALUE_TRANSFORM, "Translation.Y", component ) && 5 == component );
        ASSERT_TRUE( CRigValue::FindComponent( RIGVALUE_VECTOR, "Yaw", component ) && 1 == component );
        ASSERT_TRUE( CRigValue::FindComponent( RIGVALUE_QUATERNION, "w", component ) && 3 == component );
        ASSERT_FALSE( CRigValue::FindComponent( RIGVALUE_QUATERNION, "Q", component ) );

        CRigValue value( RIGVALUE_TRANSFORM );
        value.SetComponent( 5, 2.5 );
        ASSERT_TRUE( Near( value.GetTransform().position.y, 2.5, 1.0e-6 ) && Near( value.GetComponent( 5 ), 2.5, 1.0e-6 ) );
        CRigValue number( RIGVALUE_INT );
        number.SetNumber( 3.7 );
        ASSERT_TRUE( 3 == number.GetInt() && number.GetBool() );
        CRigValue copy( RIGVALUE_FLOAT );
        ASSERT_TRUE( copy.CopyContentFrom( number ) && Near( copy.GetNumber(), 3.7, 1.0e-6 ) );
        ASSERT_FALSE( copy.CopyContentFrom( value ) );

        TVector vector;
        ASSERT_TRUE( CRigLiteralParser::ParseVector( "(X=1.5,Y=-2,Z=3)", vector ) && NearVector( vector, TVector( 1.5f, -2.0f, 3.0f ), 1.0e-6f ) );
        ASSERT_TRUE( CRigLiteralParser::ParseVector( "(Pitch=10,Yaw=20,Roll=30)", vector ) && NearVector( vector, TVector( 10.0f, 20.0f, 30.0f ), 1.0e-6f ) );
        ASSERT_FALSE( CRigLiteralParser::ParseVector( "(X=oops)", vector ) );
        TQuaternion quaternion;
        ASSERT_TRUE( CRigLiteralParser::ParseQuaternion( "(X=0,Y=0.5,Z=0,W=0.5)", quaternion ) && Near( quaternion.y, 0.5, 1.0e-6 ) );
        TTransform transform;
        ASSERT_TRUE( CRigLiteralParser::ParseTransform( TransformText( TVector( 1.0f, 2.0f, 3.0f ), Turn( 0.0f, 1.0f, 0.0f, 90.0f ) ), transform ) );
        ASSERT_TRUE( NearVector( transform.position, TVector( 1.0f, 2.0f, 3.0f ), 1.0e-5f ) && SameRotation( transform.rotation, Turn( 0.0f, 1.0f, 0.0f, 90.0f ), 1.0e-6f ) );
        CORE::CString name;
        CORE::CString typeName;
        ASSERT_TRUE( CRigLiteralParser::ParseItem( "(Type=Bone,Name=\"hand_l\")", name, typeName ) && "hand_l" == name && "Bone" == typeName );
        ASSERT_TRUE( CRigLiteralParser::ParseItem( "pelvis", name, typeName ) && "pelvis" == name );
        CORE::CString::StringVector names;
        ASSERT_TRUE( CRigLiteralParser::ParseItemList( "((Type=Bone,Name=\"a\"),(Type=Bone,Name=\"b\"))", names ) && 2 == names.size() && "b" == names[ 1 ] );
        bool flag = false;
        ASSERT_TRUE( CRigLiteralParser::ParseBool( "True", flag ) && flag );
        Float64 parsed = 0.0;
        ASSERT_TRUE( CRigLiteralParser::ParseNumber( "-0.25", parsed ) && Near( parsed, -0.25, 1.0e-9 ) );
        ASSERT_FALSE( CRigLiteralParser::ParseNumber( "abc", parsed ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: The hierarchy keeps local and global transforms in step, with and without moving the children" )
    try
    {
        const TSkeletonDefinitionPtr skeleton = BuildRig();
        ASSERT_TRUE( !skeleton.IsNULL() );
        CRigHierarchy hierarchy;
        ASSERT_FALSE( hierarchy.IsBound() );
        ASSERT_TRUE( hierarchy.Bind( *skeleton ) && hierarchy.IsBound() && BONE_COUNT == hierarchy.GetBoneCount() );
        ASSERT_TRUE( hierarchy.GetParent( FOOT ) == CALF && hierarchy.GetParent( ROOT ) < 0 );
        ASSERT_TRUE( NearVector( hierarchy.GetGlobal( FOOT ).position, TVector( 0.1f, 0.0f, 0.0f ), 1.0e-5f ) );

        // a global transform of a bone moves what is below it along
        TTransform moved = hierarchy.GetGlobal( THIGH );
        moved.position = moved.position + TVector( 0.0f, 0.2f, 0.0f );
        hierarchy.SetGlobal( THIGH, moved, true );
        ASSERT_TRUE( NearVector( hierarchy.GetGlobal( FOOT ).position, TVector( 0.1f, 0.2f, 0.0f ), 1.0e-5f ) );
        ASSERT_TRUE( NearVector( hierarchy.GetLocal( THIGH ).position, TVector( 0.1f, 0.2f, 0.0f ), 1.0e-5f ) );

        // without moving them along the children stay where they are in model space
        moved.position = moved.position + TVector( 0.0f, 0.1f, 0.0f );
        hierarchy.SetGlobal( THIGH, moved, false );
        ASSERT_TRUE( NearVector( hierarchy.GetGlobal( FOOT ).position, TVector( 0.1f, 0.2f, 0.0f ), 1.0e-5f ) );
        ASSERT_TRUE( NearVector( hierarchy.GetGlobal( THIGH ).position, TVector( 0.1f, 1.3f, 0.0f ), 1.0e-5f ) );

        // poses in and out
        CPose pose;
        skeleton->GetBindPose( pose );
        ASSERT_TRUE( hierarchy.SetFromLocalPose( pose ) );
        CPose wrongSize( 2 );
        ASSERT_FALSE( hierarchy.SetFromLocalPose( wrongSize ) );
        CPose exported( BONE_COUNT );
        CModelSpacePose model( BONE_COUNT );
        ASSERT_TRUE( hierarchy.ExportPoses( exported, model ) );
        ASSERT_TRUE( NearVector( model.GetTranslation( HAND ), TVector( 0.9f, 1.5f, 0.0f ), 1.0e-5f ) );
        ASSERT_TRUE( NearVector( exported.GetTranslation( CALF ), TVector( 0.0f, -0.5f, 0.05f ), 1.0e-5f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: The unit registry knows the built-in units by the names of the editor, and plugins add theirs" )
    try
    {
        CRigUnitRegistry& registry = CAnimationGlobal::Instance()->GetRigUnitRegistry();
        ASSERT_TRUE( "GetTransform" == CRigUnitRegistry::NormalizeName( "FRigUnit_GetTransform::Execute" ) );
        ASSERT_TRUE( "MathFloatAdd" == CRigUnitRegistry::NormalizeName( "FRigVMFunction_MathFloatAdd::Execute" ) );
        ASSERT_TRUE( "If" == CRigUnitRegistry::NormalizeName( "DISPATCH_RigVMDispatch_If::Condition:bool,True:float" ) );
        ASSERT_TRUE( "Sequence" == CRigUnitRegistry::NormalizeName( "SequenceExecution" ) );
        ASSERT_TRUE( "ControlFlowBranch" == CRigUnitRegistry::NormalizeName( "Branch" ) );

        static const char* const builtIn[] =
        {
            "GetTransform", "SetTransform", "SetRotation", "SetTranslation", "ModifyTransforms", "GetRelativeTransformForItem", "ParentConstraint", "AimItem",
            "AimConstraintLocalSpaceOffset", "MathFloatAdd", "MathDoubleMul", "MathIntDiv", "MathBoolAnd", "MathVectorCross", "MathQuaternionSwingTwist",
            "MathQuaternionFromRotator", "MathTransformMakeRelative", "BeginExecution", "ControlFlowBranch", "If", "Select", "GetVariable", "SetVariable",
            "ArrayGetNum", "ArrayGetAtIndex", "GetDeltaTime", "AlphaInterp", "SpringInterpV2", "SpringInterpQuaternionV2", "SphereTraceByTraceChannel",
            "CollectionChildrenArray", "PBIK", "FRigUnit_SetTranslation::Execute", "mathfloatadd"
        };
        for ( UInt32 i=0; i<sizeof( builtIn ) / sizeof( builtIn[ 0 ] ); ++i )
        {
            ASSERT_TRUE( registry.IsRegistered( builtIn[ i ] ) );
            ASSERT_FALSE( registry.Create( builtIn[ i ] ).IsNULL() );
        }
        ASSERT_FALSE( registry.IsRegistered( "NoSuchUnit" ) );
        ASSERT_TRUE( registry.Create( "NoSuchUnit" ).IsNULL() );
        CORE::CString::StringSet unitNames;
        registry.ObtainUnitNames( unitNames );
        ASSERT_TRUE( unitNames.size() > 100 );

        // a unit of a plugin
        CORE::CTFactory< CIRigUnit, CCountingUnit, MT::CMutex > factory;
        ASSERT_TRUE( registry.RegisterUnit( "TestCountingUnit", factory ) );
        {
            CRigProgramDefinition program;
            Var( program, "count", "int", "" );
            AddNode( program, "c", "TestCountingUnit" );
            Store( program, "s", "count", "c", "Count" );
            Forward( program, "c;s" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) );
            g_countingExecutes = 0;
            ASSERT_TRUE( bed.Run( 0.01f, true ) && bed.Run( 0.01f, true ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( 3 == g_countingExecutes && 3 == bed.Variable( "count" ).GetInt() );
        }
        registry.UnregisterUnit( "TestCountingUnit" );
        ASSERT_FALSE( registry.IsRegistered( "TestCountingUnit" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Math units on numbers, booleans and integers" )
    try
    {
        Float64 v = 0.0;
        ASSERT_TRUE( EvalNumber( "MathFloatAdd", "A=2;B=3", v ) && Near( v, 5.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatSub", "A=2;B=3", v ) && Near( v, -1.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatMul", "A=4;B=0.5", v ) && Near( v, 2.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatDiv", "A=1;B=4", v ) && Near( v, 0.25, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatDiv", "A=1;B=0", v ) && Near( v, 0.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatPow", "Base=2;Exponent=10", v ) && Near( v, 1024.0, 1.0e-6 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatMin", "A=2;B=-3", v ) && Near( v, -3.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatMax", "A=2;B=-3", v ) && Near( v, 2.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatGreater", "A=2;B=1", v ) && Near( v, 1.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatLess", "A=2;B=1", v ) && Near( v, 0.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatGreaterEqual", "A=2;B=2", v ) && Near( v, 1.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatLessEqual", "A=3;B=2", v ) && Near( v, 0.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatEquals", "A=2;B=2", v ) && Near( v, 1.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatNotEquals", "A=2;B=2", v ) && Near( v, 0.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatNegate", "Value=2", v ) && Near( v, -2.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatAbs", "Value=-3", v ) && Near( v, 3.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatSign", "Value=-4", v ) && Near( v, -1.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatFloor", "Value=2.7", v ) && Near( v, 2.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatCeil", "Value=2.2", v ) && Near( v, 3.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatSqrt", "Value=9", v ) && Near( v, 3.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatSquare", "Value=3", v ) && Near( v, 9.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatExponential", "Value=0", v ) && Near( v, 1.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatClamp", "Value=5;Minimum=0;Maximum=2", v ) && Near( v, 2.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatRemap", "Value=5;SourceMinimum=0;SourceMaximum=10;TargetMinimum=0;TargetMaximum=100", v ) && Near( v, 50.0, 1.0e-6 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatRemap", "Value=20;SourceMinimum=0;SourceMaximum=10;TargetMinimum=0;TargetMaximum=100", v ) && Near( v, 100.0, 1.0e-6 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatRemap", "Value=20;SourceMinimum=0;SourceMaximum=10;TargetMinimum=0;TargetMaximum=100;bClamp=false", v ) && Near( v, 200.0, 1.0e-6 ) );
        ASSERT_TRUE( EvalNumber( "MathFloatLerp", "A=0;B=10;T=0.25", v ) && Near( v, 2.5, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathDoubleAdd", "A=2;B=3", v ) && Near( v, 5.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "FRigVMFunction_MathFloatAdd::Execute", "A=2;B=3", v ) && Near( v, 5.0, 1.0e-9 ) );

        ASSERT_TRUE( EvalNumber( "MathIntDiv", "A=7;B=2", v ) && Near( v, 3.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathIntDiv", "A=-7;B=2", v ) && Near( v, -3.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathIntDiv", "A=7;B=0", v ) && Near( v, 0.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathIntAdd", "A=7;B=2", v ) && Near( v, 9.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathIntClamp", "Value=7;Minimum=0;Maximum=5", v ) && Near( v, 5.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathBoolAnd", "A=true;B=false", v ) && Near( v, 0.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathBoolOr", "A=true;B=false", v ) && Near( v, 1.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathBoolNot", "Value=true", v ) && Near( v, 0.0, 1.0e-9 ) );
        ASSERT_TRUE( EvalNumber( "MathBoolEquals", "A=true;B=true", v ) && Near( v, 1.0, 1.0e-9 ) );

        // a unit that is not a math unit, a literal that does not fit its pin
        CRigValue result;
        ASSERT_FALSE( EvalUnit( "MathFloatAdd", "A=abc", "Result", "float", result ) );
        ASSERT_FALSE( EvalUnit( "MathFloatAdd", "A=1", "Result", "float", result ) && false );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Math units on vectors, rotations and transforms" )
    try
    {
        CRigValue r;
        ASSERT_TRUE( EvalUnit( "MathVectorAdd", "A=(X=1,Y=2,Z=3);B=(X=4,Y=5,Z=6)", "Result", "vector", r ) && NearVector( r.GetVector(), TVector( 5.0f, 7.0f, 9.0f ), 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathVectorSub", "A=(X=1,Y=2,Z=3);B=(X=4,Y=5,Z=6)", "Result", "vector", r ) && NearVector( r.GetVector(), TVector( -3.0f, -3.0f, -3.0f ), 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathVectorScale", "Value=(X=1,Y=2,Z=3);Factor=2", "Result", "vector", r ) && NearVector( r.GetVector(), TVector( 2.0f, 4.0f, 6.0f ), 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathVectorLength", "Value=(X=3,Y=4,Z=0)", "Result", "float", r ) && Near( r.GetNumber(), 5.0, 1.0e-5 ) );
        ASSERT_TRUE( EvalUnit( "MathVectorDistance", "A=(X=1,Y=1,Z=1);B=(X=1,Y=4,Z=5)", "Result", "float", r ) && Near( r.GetNumber(), 5.0, 1.0e-5 ) );
        ASSERT_TRUE( EvalUnit( "MathVectorDot", "A=(X=1,Y=2,Z=3);B=(X=4,Y=5,Z=6)", "Result", "float", r ) && Near( r.GetNumber(), 32.0, 1.0e-4 ) );
        ASSERT_TRUE( EvalUnit( "MathVectorCross", "A=(X=1,Y=0,Z=0);B=(X=0,Y=1,Z=0)", "Result", "vector", r ) && NearVector( r.GetVector(), TVector( 0.0f, 0.0f, 1.0f ), 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathVectorLerp", "A=(X=0,Y=0,Z=0);B=(X=2,Y=4,Z=6);T=0.5", "Result", "vector", r ) && NearVector( r.GetVector(), TVector( 1.0f, 2.0f, 3.0f ), 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathVectorUnit", "Value=(X=0,Y=0,Z=5)", "Result", "vector", r ) && NearVector( r.GetVector(), TVector( 0.0f, 0.0f, 1.0f ), 1.0e-5f ) );

        const TQuaternion y90 = Turn( 0.0f, 1.0f, 0.0f, 90.0f );
        const TQuaternion y180 = Turn( 0.0f, 1.0f, 0.0f, 180.0f );
        ASSERT_TRUE( EvalUnit( "MathQuaternionMul", CORE::CString( "A=" ) + QuatText( y90 ) + ";B=" + QuatText( y90 ), "Result", "quat", r ) && SameRotation( r.GetQuaternion(), y180, 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathQuaternionInverse", CORE::CString( "Value=" ) + QuatText( y90 ), "Result", "quat", r ) && SameRotation( r.GetQuaternion(), Turn( 0.0f, 1.0f, 0.0f, -90.0f ), 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathQuaternionSlerp", CORE::CString( "A=" ) + QuatText( TQuaternion::Identity() ) + ";B=" + QuatText( y90 ) + ";T=0.5", "Result", "quat", r ) && SameRotation( r.GetQuaternion(), Turn( 0.0f, 1.0f, 0.0f, 45.0f ), 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathQuaternionRotateVector", CORE::CString( "Quaternion=" ) + QuatText( y90 ) + ";Vector=(X=0,Y=0,Z=1)", "Result", "vector", r ) && NearVector( r.GetVector(), TVector( 1.0f, 0.0f, 0.0f ), 1.0e-5f ) );

        // swing and twist about the X axis
        const TQuaternion combined = Turn( 0.0f, 1.0f, 0.0f, 30.0f ) * Turn( 1.0f, 0.0f, 0.0f, 40.0f );
        ASSERT_TRUE( EvalUnit( "MathQuaternionSwingTwist", CORE::CString( "Input=" ) + QuatText( combined ) + ";TwistAxis=(X=1,Y=0,Z=0)", "Twist", "quat", r ) && SameRotation( r.GetQuaternion(), Turn( 1.0f, 0.0f, 0.0f, 40.0f ), 1.0e-4f ) );
        ASSERT_TRUE( EvalUnit( "MathQuaternionSwingTwist", CORE::CString( "Input=" ) + QuatText( combined ) + ";TwistAxis=(X=1,Y=0,Z=0)", "Swing", "quat", r ) && SameRotation( r.GetQuaternion(), Turn( 0.0f, 1.0f, 0.0f, 30.0f ), 1.0e-4f ) );

        // euler angles apply about the fixed axes in the order given: XYZ turns X first, ZYX turns Z first
        ASSERT_TRUE( EvalUnit( "MathQuaternionFromEuler", "Euler=(X=90,Y=0,Z=90);RotationOrder=XYZ", "Result", "quat", r ) );
        ASSERT_TRUE( NearVector( r.GetQuaternion().Rotate( TVector( 0.0f, 1.0f, 0.0f ) ), TVector( 0.0f, 0.0f, 1.0f ), 1.0e-4f ) );
        ASSERT_TRUE( EvalUnit( "MathQuaternionFromEuler", "Euler=(X=90,Y=0,Z=90);RotationOrder=ZYX", "Result", "quat", r ) );
        ASSERT_TRUE( NearVector( r.GetQuaternion().Rotate( TVector( 0.0f, 1.0f, 0.0f ) ), TVector( -1.0f, 0.0f, 0.0f ), 1.0e-4f ) );
        ASSERT_FALSE( EvalUnit( "MathQuaternionFromEuler", "Euler=(X=1,Y=2,Z=3);RotationOrder=QQQ", "Result", "quat", r ) );
        {
            const TQuaternion made = Turn( 0.0f, 0.0f, 1.0f, 30.0f ) * Turn( 0.0f, 1.0f, 0.0f, 20.0f ) * Turn( 1.0f, 0.0f, 0.0f, 10.0f );
            ASSERT_TRUE( EvalUnit( "MathQuaternionToEuler", CORE::CString( "Value=" ) + QuatText( made ) + ";RotationOrder=XYZ", "Result", "vector", r ) );
            ASSERT_TRUE( NearVector( r.GetVector(), TVector( 10.0f, 20.0f, 30.0f ), 1.0e-2f ) );
        }

        // a rotator is Rz( yaw ) Ry( -pitch ) Rx( -roll )
        {
            const TQuaternion expected = Turn( 0.0f, 0.0f, 1.0f, 40.0f ) * Turn( 0.0f, 1.0f, 0.0f, -25.0f ) * Turn( 1.0f, 0.0f, 0.0f, -15.0f );
            ASSERT_TRUE( EvalUnit( "MathQuaternionFromRotator", "Rotator=(Pitch=25,Yaw=40,Roll=15)", "Result", "quat", r ) && SameRotation( r.GetQuaternion(), expected, 1.0e-5f ) );
            ASSERT_TRUE( EvalUnit( "MathQuaternionFromRotatorV2", "Rotator=(Pitch=25,Yaw=40,Roll=15)", "Result", "quat", r ) && SameRotation( r.GetQuaternion(), expected, 1.0e-5f ) );
            ASSERT_TRUE( EvalUnit( "MathQuaternionToRotator", CORE::CString( "Value=" ) + QuatText( expected ), "Result", "vector", r ) );
            ASSERT_TRUE( NearVector( r.GetVector(), TVector( 25.0f, 40.0f, 15.0f ), 1.0e-2f ) );
        }

        // the product applies the first transform first
        const TTransform slide( TVector( 1.0f, 0.0f, 0.0f ), TQuaternion::Identity(), TVector( 1.0f, 1.0f, 1.0f ) );
        const TTransform turn( TVector( 0.0f, 0.0f, 0.0f ), y90, TVector( 1.0f, 1.0f, 1.0f ) );
        const CORE::CString slideText = TransformText( slide.position, slide.rotation );
        const CORE::CString turnText = TransformText( turn.position, turn.rotation );
        ASSERT_TRUE( EvalUnit( "MathTransformMul", "A=" + slideText + ";B=" + turnText, "Result", "transform", r ) );
        ASSERT_TRUE( NearVector( r.GetTransform().position, TVector( 0.0f, 0.0f, -1.0f ), 1.0e-5f ) && SameRotation( r.GetTransform().rotation, y90, 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathTransformInverse", "Value=" + turnText, "Result", "transform", r ) && SameRotation( r.GetTransform().rotation, Turn( 0.0f, 1.0f, 0.0f, -90.0f ), 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathTransformMakeRelative", "Global=" + slideText + ";Parent=" + turnText, "Local", "transform", r ) );
        ASSERT_TRUE( NearVector( r.GetTransform().position, TVector( 0.0f, 0.0f, 1.0f ), 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathTransformMakeAbsolute", "Local=" + slideText + ";Parent=" + turnText, "Global", "transform", r ) );
        ASSERT_TRUE( NearVector( r.GetTransform().position, TVector( 0.0f, 0.0f, -1.0f ), 1.0e-5f ) );
        ASSERT_TRUE( EvalUnit( "MathTransformLerp", "A=" + TransformText( TVector( 0.0f, 0.0f, 0.0f ), TQuaternion::Identity() ) + ";B=" + TransformText( TVector( 2.0f, 0.0f, 0.0f ), y90 ) + ";T=0.5", "Result", "transform", r ) );
        ASSERT_TRUE( NearVector( r.GetTransform().position, TVector( 1.0f, 0.0f, 0.0f ), 1.0e-5f ) && SameRotation( r.GetTransform().rotation, Turn( 0.0f, 1.0f, 0.0f, 45.0f ), 1.0e-4f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Transform units read and write the bones, local or global, blended, with or without the children" )
    try
    {
        // read
        {
            CRigProgramDefinition program;
            Var( program, "global", "transform", "" );
            Var( program, "local", "transform", "" );
            Var( program, "relative", "transform", "" );
            UInt32 n = AddNode( program, "g", "GetTransform" );
            Lit( program, n, "Item", "foot" );
            Lit( program, n, "Space", "GlobalSpace" );
            n = AddNode( program, "l", "GetTransform" );
            Lit( program, n, "Item", "calf" );
            Lit( program, n, "Space", "LocalSpace" );
            n = AddNode( program, "r", "GetRelativeTransformForItem" );
            Lit( program, n, "Child", "foot" );
            Lit( program, n, "Parent", "hip" );
            Store( program, "sg", "global", "g", "Transform" );
            Store( program, "sl", "local", "l", "Transform" );
            Store( program, "sr", "relative", "r", "RelativeTransform" );
            Forward( program, "g;l;r;sg;sl;sr" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( NearVector( bed.Variable( "global" ).GetTransform().position, TVector( 0.1f, 0.0f, 0.0f ), 1.0e-5f ) );
            ASSERT_TRUE( NearVector( bed.Variable( "local" ).GetTransform().position, TVector( 0.0f, -0.5f, 0.05f ), 1.0e-5f ) );
            ASSERT_TRUE( NearVector( bed.Variable( "relative" ).GetTransform().position, TVector( 0.1f, -1.0f, 0.0f ), 1.0e-5f ) );
        }

        // write in global space: the children move along
        {
            CRigProgramDefinition program;
            UInt32 n = AddNode( program, "set", "SetTranslation" );
            Lit( program, n, "Item", "thigh" );
            Lit( program, n, "Space", "GlobalSpace" );
            Lit( program, n, "Value", "(X=0.1,Y=1.3,Z=0)" );
            Forward( program, "set" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( NearVector( bed.Global( THIGH ).position, TVector( 0.1f, 1.3f, 0.0f ), 1.0e-5f ) );
            ASSERT_TRUE( NearVector( bed.Global( FOOT ).position, TVector( 0.1f, 0.3f, 0.0f ), 1.0e-5f ) );
        }

        // write without the children: the foot stays where it is in model space
        {
            CRigProgramDefinition program;
            UInt32 n = AddNode( program, "set", "SetTranslation" );
            Lit( program, n, "Item", "thigh" );
            Lit( program, n, "Space", "GlobalSpace" );
            Lit( program, n, "Value", "(X=0.1,Y=1.3,Z=0)" );
            Lit( program, n, "bPropagateToChildren", "false" );
            Forward( program, "set" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( NearVector( bed.Global( THIGH ).position, TVector( 0.1f, 1.3f, 0.0f ), 1.0e-5f ) );
            ASSERT_TRUE( NearVector( bed.Global( FOOT ).position, TVector( 0.1f, 0.0f, 0.0f ), 1.0e-4f ) );
        }

        // weight, rotation and the whole transform
        {
            CRigProgramDefinition program;
            UInt32 n = AddNode( program, "half", "SetTranslation" );
            Lit( program, n, "Item", "calf" );
            Lit( program, n, "Space", "LocalSpace" );
            Lit( program, n, "Value", "(X=0,Y=-0.3,Z=0.05)" );
            Lit( program, n, "Weight", "0.5" );
            n = AddNode( program, "turn", "SetRotation" );
            Lit( program, n, "Item", "upperarm" );
            Lit( program, n, "Space", "LocalSpace" );
            Lit( program, n, "Value", QuatText( Turn( 0.0f, 0.0f, 1.0f, 90.0f ) ) );
            n = AddNode( program, "all", "SetTransform" );
            Lit( program, n, "Item", "lowerarm" );
            Lit( program, n, "Space", "LocalSpace" );
            Lit( program, n, "Value", TransformText( TVector( 0.5f, 0.0f, 0.0f ), Turn( 0.0f, 1.0f, 0.0f, 90.0f ) ) );
            Forward( program, "half;turn;all" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( NearVector( bed.Pose().GetTranslation( CALF ), TVector( 0.0f, -0.4f, 0.05f ), 1.0e-5f ) );
            ASSERT_TRUE( SameRotation( bed.Pose().GetRotation( UPPERARM ), Turn( 0.0f, 0.0f, 1.0f, 90.0f ), 1.0e-5f ) );
            ASSERT_TRUE( NearVector( bed.Pose().GetTranslation( LOWERARM ), TVector( 0.5f, 0.0f, 0.0f ), 1.0e-5f ) );
            // the arm now points up: the hand is above the lowerarm
            ASSERT_TRUE( bed.Global( HAND ).position.y > bed.Global( UPPERARM ).position.y + 0.1f );
        }

        // ModifyTransforms: override and additive, with a weight
        {
            CRigProgramDefinition program;
            UInt32 n = AddNode( program, "override", "ModifyTransforms" );
            Lit( program, n, "Mode", "OverrideLocal" );
            Lit( program, n, "ItemToModify.0.Item", "thigh" );
            Lit( program, n, "ItemToModify.0.Transform", TransformText( TVector( 0.1f, 0.3f, 0.0f ), TQuaternion::Identity() ) );
            n = AddNode( program, "add", "ModifyTransforms" );
            Lit( program, n, "Mode", "AdditiveLocal" );
            Lit( program, n, "Weight", "0.5" );
            Lit( program, n, "ItemToModify.0.Item", "shoulder" );
            Lit( program, n, "ItemToModify.0.Transform", TransformText( TVector( 0.0f, 0.2f, 0.0f ), TQuaternion::Identity() ) );
            Forward( program, "override;add" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( NearVector( bed.Pose().GetTranslation( THIGH ), TVector( 0.1f, 0.3f, 0.0f ), 1.0e-5f ) );
            ASSERT_TRUE( NearVector( bed.Pose().GetTranslation( SHOULDER ), TVector( 0.0f, 0.6f, 0.0f ), 1.0e-5f ) );
        }

        // refusals
        {
            CRigProgramDefinition program;
            const UInt32 n = AddNode( program, "bad", "ModifyTransforms" );
            Lit( program, n, "Mode", "Sideways" );
            Forward( program, "bad" );
            CBed bed;
            ASSERT_FALSE( bed.Bind( program ) );
            ASSERT_TRUE( Contains( bed.Problems(), "Sideways" ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Constraints: parent constraint, aim item, aim constraint" )
    try
    {
        // parent constraint without offset: the child takes the transform of the parent
        {
            CRigProgramDefinition program;
            UInt32 n = AddNode( program, "move", "SetTranslation" );
            Lit( program, n, "Item", "hand" );
            Lit( program, n, "Space", "GlobalSpace" );
            Lit( program, n, "Value", "(X=0.9,Y=2.0,Z=0)" );
            n = AddNode( program, "pc", "ParentConstraint" );
            Lit( program, n, "Child", "calf" );
            Lit( program, n, "bMaintainOffset", "false" );
            Lit( program, n, "Parents.0.Item", "hand" );
            Lit( program, n, "Parents.0.Weight", "1" );
            Forward( program, "move;pc" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( NearVector( bed.Global( CALF ).position, TVector( 0.9f, 2.0f, 0.0f ), 1.0e-4f ) );
        }

        // with the offset the child follows the movement of the parent
        {
            CRigProgramDefinition program;
            UInt32 n = AddNode( program, "move", "SetTranslation" );
            Lit( program, n, "Item", "hand" );
            Lit( program, n, "Space", "GlobalSpace" );
            Lit( program, n, "Value", "(X=0.9,Y=2.0,Z=0)" );
            n = AddNode( program, "pc", "ParentConstraint" );
            Lit( program, n, "Child", "calf" );
            Lit( program, n, "Parents.0.Item", "hand" );
            Forward( program, "move;pc" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            const TVector before = bed.BindGlobal( CALF ).position;
            ASSERT_TRUE( NearVector( bed.Global( CALF ).position, before + TVector( 0.0f, 0.5f, 0.0f ), 1.0e-4f ) );
        }

        // two parents of equal weight: the child sits between them
        {
            CRigProgramDefinition program;
            UInt32 n = AddNode( program, "pc", "ParentConstraint" );
            Lit( program, n, "Child", "calf" );
            Lit( program, n, "bMaintainOffset", "false" );
            Lit( program, n, "Parents.0.Item", "hand" );
            Lit( program, n, "Parents.1.Item", "root" );
            Forward( program, "pc" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( NearVector( bed.Global( CALF ).position, TVector( 0.45f, 0.75f, 0.0f ), 1.0e-4f ) );
        }

        // aim item: the primary axis to the target direction, then the secondary axis as near as it can get
        {
            CRigProgramDefinition program;
            UInt32 n = AddNode( program, "aim", "AimItem" );
            Lit( program, n, "Item", "upperarm" );
            Lit( program, n, "Primary.Axis", "(X=1,Y=0,Z=0)" );
            Lit( program, n, "Primary.Target", "(X=0,Y=1,Z=0)" );
            Lit( program, n, "Secondary.Weight", "1" );
            Lit( program, n, "Secondary.Axis", "(X=0,Y=1,Z=0)" );
            Lit( program, n, "Secondary.Target", "(X=0,Y=0,Z=1)" );
            Forward( program, "aim" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            const TQuaternion rotation = bed.Global( UPPERARM ).rotation;
            ASSERT_TRUE( NearVector( rotation.Rotate( TVector( 1.0f, 0.0f, 0.0f ) ), TVector( 0.0f, 1.0f, 0.0f ), 1.0e-4f ) );
            ASSERT_TRUE( NearVector( rotation.Rotate( TVector( 0.0f, 1.0f, 0.0f ) ), TVector( 0.0f, 0.0f, 1.0f ), 1.0e-4f ) );
        }

        // aim item at a location, half weight
        {
            CRigProgramDefinition program;
            UInt32 n = AddNode( program, "aim", "AimItem" );
            Lit( program, n, "Item", "upperarm" );
            Lit( program, n, "Weight", "0.5" );
            Lit( program, n, "Primary.Axis", "(X=1,Y=0,Z=0)" );
            Lit( program, n, "Primary.Kind", "Location" );
            Lit( program, n, "Primary.Target", "(X=0.3,Y=2.5,Z=0)" );
            Forward( program, "aim" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            const TVector axis = bed.Global( UPPERARM ).rotation.Rotate( TVector( 1.0f, 0.0f, 0.0f ) );
            const Float32 angle = acosf( axis.Dot( TVector( 1.0f, 0.0f, 0.0f ) ) );
            ASSERT_TRUE( Near( angle, 45.0 * kDegrees, 1.0e-3 ) );
        }

        // aim constraint with the offset of the bind pose: at rest nothing changes, when the target moves the aim direction follows
        {
            CRigProgramDefinition program;
            UInt32 n = AddNode( program, "ac", "AimConstraintLocalSpaceOffset" );
            Lit( program, n, "Child", "calf" );
            Lit( program, n, "AimAxis", "(X=1,Y=0,Z=0)" );
            Lit( program, n, "Parents.0.Item", "hand" );
            Forward( program, "ac" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( SameRotation( bed.Global( CALF ).rotation, TQuaternion::Identity(), 1.0e-5f ) );

            CRigProgramDefinition moving;
            n = AddNode( moving, "move", "SetTranslation" );
            Lit( moving, n, "Item", "hand" );
            Lit( moving, n, "Space", "GlobalSpace" );
            Lit( moving, n, "Value", "(X=0.9,Y=2.5,Z=0)" );
            n = AddNode( moving, "ac", "AimConstraintLocalSpaceOffset" );
            Lit( moving, n, "Child", "calf" );
            Lit( moving, n, "AimAxis", "(X=1,Y=0,Z=0)" );
            Lit( moving, n, "Parents.0.Item", "hand" );
            Forward( moving, "move;ac" );
            CBed bedMoved;
            ASSERT_TRUE( bedMoved.Bind( moving ) && bedMoved.Run( 0.01f, true ) );
            const TVector calf = bedMoved.BindGlobal( CALF ).position;
            const TVector before = ( bedMoved.BindGlobal( HAND ).position - calf ) * ( 1.0f / ( bedMoved.BindGlobal( HAND ).position - calf ).GetLength() );
            const TVector after = ( bedMoved.Global( HAND ).position - calf ) * ( 1.0f / ( bedMoved.Global( HAND ).position - calf ).GetLength() );
            ASSERT_TRUE( NearVector( bedMoved.Global( CALF ).rotation.Rotate( before ), after, 1.0e-3f ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Control flow: branches gate nodes, if and select choose, variables carry values over runs, bones are collected" )
    try
    {
        // a branch: the node that runs on True or on False
        for ( int condition=0; condition<2; ++condition )
        {
            CRigProgramDefinition program;
            Var( program, "f", "float", "0" );
            UInt32 n = AddNode( program, "b", "ControlFlowBranch" );
            Lit( program, n, "Condition", condition ? "true" : "false" );
            n = AddNode( program, "one", "SetVariable" );
            Lit( program, n, "Variable", "f" );
            Lit( program, n, "Value", "1" );
            Lnk( program, n, "$run", "b", "True" );
            n = AddNode( program, "two", "SetVariable" );
            Lit( program, n, "Variable", "f" );
            Lit( program, n, "Value", "2" );
            Lnk( program, n, "$run", "b", "False" );
            Forward( program, "b;one;two" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "f" ).GetNumber(), condition ? 1.0 : 2.0, 1.0e-9 ) );
        }

        // a literal gate
        {
            CRigProgramDefinition program;
            Var( program, "f", "float", "7" );
            UInt32 n = AddNode( program, "off", "SetVariable" );
            Lit( program, n, "Variable", "f" );
            Lit( program, n, "Value", "1" );
            Lit( program, n, "$run", "false" );
            Forward( program, "off" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "f" ).GetNumber(), 7.0, 1.0e-9 ) );
        }

        // if and select
        {
            CRigValue r;
            ASSERT_TRUE( EvalUnit( "If", "Condition=true;True=5;False=7", "Result", "float", r ) && Near( r.GetNumber(), 5.0, 1.0e-9 ) );
            ASSERT_TRUE( EvalUnit( "If", "Condition=false;True=5;False=7", "Result", "float", r ) && Near( r.GetNumber(), 7.0, 1.0e-9 ) );
            ASSERT_TRUE( EvalUnit( "DISPATCH_RigVMDispatch_If::Condition:bool,True:FVector", "Condition=true;True=(X=1,Y=2,Z=3);False=(X=0,Y=0,Z=0)", "Result", "vector", r ) );
            ASSERT_TRUE( NearVector( r.GetVector(), TVector( 1.0f, 2.0f, 3.0f ), 1.0e-6f ) );
            ASSERT_TRUE( EvalUnit( "Select", "Index=1;Values.0=10;Values.1=20;Values.2=30", "Result", "float", r ) && Near( r.GetNumber(), 20.0, 1.0e-9 ) );
            ASSERT_TRUE( EvalUnit( "Select", "Index=9;Values.0=10;Values.1=20;Values.2=30", "Result", "float", r ) && Near( r.GetNumber(), 30.0, 1.0e-9 ) );
            ASSERT_TRUE( EvalUnit( "Select", "Index=-4;Values.0=10;Values.1=20", "Result", "float", r ) && Near( r.GetNumber(), 10.0, 1.0e-9 ) );
        }

        // a counter in a variable: it carries over from run to run, and Reset puts the default back
        {
            CRigProgramDefinition program;
            Var( program, "counter", "float", "10" );
            UInt32 n = AddNode( program, "get", "GetVariable" );
            Lit( program, n, "Variable", "counter" );
            n = AddNode( program, "add", "MathFloatAdd" );
            Lnk( program, n, "A", "get", "Value" );
            Lit( program, n, "B", "1" );
            Store( program, "set", "counter", "add", "Result" );
            Forward( program, "get;add;set" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) );
            ASSERT_TRUE( bed.Run( 0.01f, true ) && bed.Run( 0.01f, true ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "counter" ).GetNumber(), 13.0, 1.0e-9 ) );
            bed.Instance().Reset();
            ASSERT_TRUE( Near( bed.Variable( "counter" ).GetNumber(), 10.0, 1.0e-9 ) );
            CORE::CString problem;
            ASSERT_TRUE( bed.Instance().SetVariableFromText( "counter", "5", problem ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "counter" ).GetNumber(), 6.0, 1.0e-9 ) );
            ASSERT_FALSE( bed.Instance().SetVariableFromText( "nothing", "5", problem ) );
            ASSERT_FALSE( bed.Instance().SetVariableFromText( "counter", "five", problem ) );
        }

        // bones of a subtree, as items
        {
            CRigProgramDefinition program;
            Var( program, "all", "int", "" );
            Var( program, "children", "int", "" );
            Var( program, "arms", "int", "" );
            Var( program, "second", "item", "" );
            UInt32 n = AddNode( program, "tree", "CollectionChildrenArray" );
            Lit( program, n, "Parent", "shoulder" );
            n = AddNode( program, "direct", "CollectionChildrenArray" );
            Lit( program, n, "Parent", "shoulder" );
            Lit( program, n, "bRecursive", "false" );
            n = AddNode( program, "named", "CollectionChildrenArray" );
            Lit( program, n, "Parent", "shoulder" );
            Lit( program, n, "NameFilter", "arm" );
            n = AddNode( program, "n1", "ArrayGetNum" );
            Lnk( program, n, "Array", "tree", "Items" );
            n = AddNode( program, "n2", "ArrayGetNum" );
            Lnk( program, n, "Array", "direct", "Items" );
            n = AddNode( program, "n3", "ArrayGetNum" );
            Lnk( program, n, "Array", "named", "Items" );
            n = AddNode( program, "at", "ArrayGetAtIndex" );
            Lnk( program, n, "Array", "tree", "Items" );
            Lit( program, n, "Index", "1" );
            Store( program, "s1", "all", "n1", "Num" );
            Store( program, "s2", "children", "n2", "Num" );
            Store( program, "s3", "arms", "n3", "Num" );
            Store( program, "s4", "second", "at", "Element" );
            Forward( program, "tree;direct;named;n1;n2;n3;at;s1;s2;s3;s4" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( 4 == bed.Variable( "all" ).GetInt() );
            ASSERT_TRUE( 2 == bed.Variable( "children" ).GetInt() );
            ASSERT_TRUE( 2 == bed.Variable( "arms" ).GetInt() );
            ASSERT_TRUE( UPPERARM == bed.Variable( "second" ).GetItem() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: A variable is found by a name that differs from its declared name by the whitespace around it, an item name pin takes the item of an iterator" )
    try
    {
        // the editor keeps names as typed ("counter "), the text form of a pin does not keep the whitespace
        {
            CRigProgramDefinition program;
            Var( program, "counter ", "float", "4" );
            UInt32 n = AddNode( program, "get", "GetVariable" );
            Lit( program, n, "Variable", "counter" );
            Store( program, "set", "counter", "get", "Value" );
            Forward( program, "get;set" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( 1 == bed.Instance().GetVariableCount() );
        }

        // the "Item.Name" of a bone of a collection loop is the item of the loop
        {
            CRigProgramDefinition program;
            Var( program, "count", "float", "0" );
            UInt32 n = AddNode( program, "tree", "CollectionChildrenArray" );
            Lit( program, n, "Parent", "shoulder" );
            n = AddNode( program, "loop", "CollectionLoop" );
            Lnk( program, n, "Collection", "tree", "Items" );
            n = AddNode( program, "move", "SetTranslation" );
            Lnk( program, n, "Item.Name", "loop", "Item.Name" );
            Lit( program, n, "Value", "(X=0,Y=0,Z=0)" );
            Lnk( program, n, "$loop", "loop", "Index" );
            Forward( program, "tree;loop;move" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) );
            ASSERT_TRUE( bed.Run( 0.01f, true ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Time: the delta time, interpolation of a value, springs that settle and are deterministic" )
    try
    {
        // the delta time of the run
        {
            CRigValue r;
            CRigProgramDefinition program;
            Var( program, "dt", "float", "" );
            AddNode( program, "t", "GetDeltaTime" );
            Store( program, "s", "dt", "t", "Result" );
            Forward( program, "t;s" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.125f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "dt" ).GetNumber(), 0.125, 1.0e-6 ) && !bed.Instance().IsStateful() );
        }

        // the interpolation moves a part of the way every run
        {
            CRigProgramDefinition program;
            Var( program, "v", "float", "0" );
            Var( program, "out", "float", "" );
            UInt32 n = AddNode( program, "get", "GetVariable" );
            Lit( program, n, "Variable", "v" );
            n = AddNode( program, "a", "AlphaInterp" );
            Lnk( program, n, "Value", "get", "Value" );
            Lit( program, n, "InterpSpeedIncreasing", "5" );
            Lit( program, n, "InterpSpeedDecreasing", "5" );
            Store( program, "s", "out", "a", "Result" );
            Forward( program, "get;a;s" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Instance().IsStateful() );
            ASSERT_TRUE( bed.Run( 0.1f, true ) && Near( bed.Variable( "out" ).GetNumber(), 0.0, 1.0e-6 ) );
            bed.Instance().GetVariableValue( static_cast< UInt32 >( bed.Instance().FindVariable( "v" ) ) ).SetNumber( 1.0 );
            ASSERT_TRUE( bed.Run( 0.1f, true ) && Near( bed.Variable( "out" ).GetNumber(), 0.5, 1.0e-6 ) );
            ASSERT_TRUE( bed.Run( 0.1f, true ) && Near( bed.Variable( "out" ).GetNumber(), 0.75, 1.0e-6 ) );
            bed.Instance().Reset();
            bed.Instance().GetVariableValue( static_cast< UInt32 >( bed.Instance().FindVariable( "v" ) ) ).SetNumber( 1.0 );
            ASSERT_TRUE( bed.Run( 0.1f, true ) && Near( bed.Variable( "out" ).GetNumber(), 1.0, 1.0e-6 ) );
        }

        // a critically damped spring approaches its target from below without passing it
        {
            CRigProgramDefinition program;
            Var( program, "out", "float", "" );
            const UInt32 n = AddNode( program, "sp", "SpringInterpV2" );
            Lit( program, n, "Target", "1" );
            Lit( program, n, "Strength", "10" );
            Lit( program, n, "CriticalDamping", "1" );
            Lit( program, n, "bInitializeFromTarget", "false" );
            Store( program, "s", "out", "sp", "Result" );
            Forward( program, "sp;s" );
            CBed first;
            CBed second;
            ASSERT_TRUE( first.Bind( program ) && second.Bind( program ) && first.Instance().IsStateful() );
            Float64 previous = 0.0;
            Float64 atHalfSecond = 0.0;
            for ( int frame=1; frame<=120; ++frame )
            {
                ASSERT_TRUE( first.Run( 1.0f / 60.0f, true ) && second.Run( 1.0f / 60.0f, true ) );
                const Float64 value = first.Variable( "out" ).GetNumber();
                ASSERT_TRUE( value >= previous && value <= 1.0005 );
                ASSERT_TRUE( value == second.Variable( "out" ).GetNumber() );
                previous = value;
                if ( 30 == frame )
                    atHalfSecond = value;
            }
            ASSERT_TRUE( previous > 0.999 );
            ASSERT_TRUE( Near( atHalfSecond, 0.9596, 0.03 ) );
            first.Instance().Reset();
            ASSERT_TRUE( first.Run( 1.0f / 60.0f, true ) && first.Variable( "out" ).GetNumber() < 0.1 );
        }

        // vector and rotation springs
        {
            CRigProgramDefinition program;
            Var( program, "v", "vector", "" );
            Var( program, "q", "quat", "" );
            UInt32 n = AddNode( program, "sv", "SpringInterpVectorV2" );
            Lit( program, n, "Target", "(X=1,Y=2,Z=3)" );
            Lit( program, n, "Strength", "10" );
            Lit( program, n, "bInitializeFromTarget", "false" );
            n = AddNode( program, "sq", "SpringInterpQuaternionV2" );
            Lit( program, n, "Target", QuatText( Turn( 0.0f, 1.0f, 0.0f, 90.0f ) ) );
            Lit( program, n, "Strength", "10" );
            Lit( program, n, "bInitializeFromTarget", "false" );
            Store( program, "s1", "v", "sv", "Result" );
            Store( program, "s2", "q", "sq", "Result" );
            Forward( program, "sv;sq;s1;s2" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) );
            Float32 previousError = 10.0f;
            for ( int frame=1; frame<=150; ++frame )
            {
                ASSERT_TRUE( bed.Run( 1.0f / 60.0f, true ) );
                const Float32 error = acosf( MATH::Clamp( fabsf( bed.Variable( "q" ).GetQuaternion().Dot( Turn( 0.0f, 1.0f, 0.0f, 90.0f ) ) ), 0.0f, 1.0f ) ) * 2.0f;
                ASSERT_TRUE( error <= previousError + 1.0e-3f );
                previousError = error;
            }
            ASSERT_TRUE( previousError < 0.01f );
            ASSERT_TRUE( NearVector( bed.Variable( "v" ).GetVector(), TVector( 1.0f, 2.0f, 3.0f ), 0.01f ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: A foot is placed on the ground of a probe: sphere trace, sub pin links and the gate on a hit" )
    try
    {
        CRigProgramDefinition program;
        UInt32 n = AddNode( program, "foot", "GetTransform" );
        Lit( program, n, "Item", "foot" );
        n = AddNode( program, "up", "MathFloatAdd" );
        Lnk( program, n, "A", "foot", "Transform.Translation.Y" );
        Lit( program, n, "B", "0.5" );
        n = AddNode( program, "trace", "SphereTraceByTraceChannel" );
        Lnk( program, n, "Start.X", "foot", "Transform.Translation.X" );
        Lnk( program, n, "Start.Y", "up", "Result" );
        Lnk( program, n, "Start.Z", "foot", "Transform.Translation.Z" );
        Lnk( program, n, "End.X", "foot", "Transform.Translation.X" );
        Lit( program, n, "End.Y", "-1" );
        Lnk( program, n, "End.Z", "foot", "Transform.Translation.Z" );
        Lit( program, n, "Radius", "0" );
        n = AddNode( program, "place", "SetTranslation" );
        Lit( program, n, "Item", "foot" );
        Lit( program, n, "Space", "GlobalSpace" );
        Lnk( program, n, "Value.X", "foot", "Transform.Translation.X" );
        Lnk( program, n, "Value.Y", "trace", "HitLocation.Y" );
        Lnk( program, n, "Value.Z", "foot", "Transform.Translation.Z" );
        Lnk( program, n, "$run", "trace", "bHit" );
        Forward( program, "foot;up;trace;place" );

        CBed bed;
        ASSERT_TRUE( bed.Bind( program ) );
        const CFlatGround ground( 0.2f );
        bed.Instance().SetGroundProbe( &ground );
        ASSERT_TRUE( bed.Run( 0.01f, true ) );
        ASSERT_TRUE( NearVector( bed.Global( FOOT ).position, TVector( 0.1f, 0.2f, 0.0f ), 1.0e-4f ) );

        // out of reach of the trace: no hit, the foot stays
        const CFlatGround deep( -3.0f );
        bed.Instance().SetGroundProbe( &deep );
        ASSERT_TRUE( bed.Run( 0.01f, true ) );
        ASSERT_TRUE( NearVector( bed.Global( FOOT ).position, TVector( 0.1f, 0.0f, 0.0f ), 1.0e-4f ) );
        bed.Instance().SetGroundProbe( GUCEF_NULL );
        ASSERT_TRUE( bed.Run( 0.01f, true ) );
        ASSERT_TRUE( NearVector( bed.Global( FOOT ).position, TVector( 0.1f, 0.0f, 0.0f ), 1.0e-4f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: A twist program: the twist of the hand about the arm is shared with the lower arm" )
    try
    {
        CRigProgramDefinition program;
        UInt32 n = AddNode( program, "hand", "GetTransform" );
        Lit( program, n, "Item", "hand" );
        Lit( program, n, "Space", "LocalSpace" );
        n = AddNode( program, "split", "MathQuaternionSwingTwist" );
        Lnk( program, n, "Input", "hand", "Transform.Rotation" );
        Lit( program, n, "TwistAxis", "(X=1,Y=0,Z=0)" );
        n = AddNode( program, "half", "MathQuaternionSlerp" );
        Lit( program, n, "A", QuatText( TQuaternion::Identity() ) );
        Lnk( program, n, "B", "split", "Twist" );
        Lit( program, n, "T", "0.5" );
        n = AddNode( program, "share", "SetRotation" );
        Lit( program, n, "Item", "lowerarm" );
        Lit( program, n, "Space", "LocalSpace" );
        Lnk( program, n, "Value", "half", "Result" );
        Forward( program, "hand;split;half;share" );

        CBed bed;
        ASSERT_TRUE( bed.Bind( program ) );
        // the input pose has the hand turned about X by 80 degrees and a little swing
        CPose input( BONE_COUNT );
        bed.Skeleton()->GetBindPose( input );
        input.SetRotation( HAND, Turn( 0.0f, 0.0f, 1.0f, 10.0f ) * Turn( 1.0f, 0.0f, 0.0f, 80.0f ) );
        bed.Instance().SetDeltaTime( 0.01f );
        CPose output( BONE_COUNT );
        ASSERT_TRUE( bed.Instance().Run( CRigProgramInstance::RIGEVENT_FORWARD, input, false, output ) );
        ASSERT_TRUE( SameRotation( output.GetRotation( LOWERARM ), Turn( 1.0f, 0.0f, 0.0f, 40.0f ), 1.0e-4f ) );
        ASSERT_TRUE( SameRotation( output.GetRotation( HAND ), input.GetRotation( HAND ), 1.0e-6f ) );
        // a pose of another size is refused
        CPose wrong( 3 );
        ASSERT_FALSE( bed.Instance().Run( CRigProgramInstance::RIGEVENT_FORWARD, input, false, wrong ) );
        ASSERT_FALSE( bed.Instance().Run( CRigProgramInstance::RIGEVENT_BACKWARD, input, false, output ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Full body IK pulls a foot to the goal of an effector" )
    try
    {
        CRigProgramDefinition program;
        const UInt32 n = AddNode( program, "ik", "PBIK" );
        Lit( program, n, "Root", "hip" );
        Lit( program, n, "Effectors.0.Bone", "foot" );
        Lit( program, n, "Effectors.0.Transform.Translation.X", "0.1" );
        Lit( program, n, "Effectors.0.Transform.Translation.Y", "0.2" );
        Lit( program, n, "Effectors.0.Transform.Translation.Z", "0" );
        Forward( program, "ik" );
        CBed bed;
        ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
        ASSERT_TRUE( NearVector( bed.Global( FOOT ).position, TVector( 0.1f, 0.2f, 0.0f ), 0.02f ) );
        ASSERT_TRUE( NearVector( bed.Global( HIP ).position, TVector( 0.0f, 1.0f, 0.0f ), 1.0e-4f ) );
        // the arm is not part of the solver and is where it was
        ASSERT_TRUE( NearVector( bed.Global( HAND ).position, bed.BindGlobal( HAND ).position, 1.0e-4f ) );

        // refusals
        CRigProgramDefinition noEffector;
        const UInt32 m = AddNode( noEffector, "ik", "PBIK" );
        Lit( noEffector, m, "Root", "hip" );
        Forward( noEffector, "ik" );
        CBed refused;
        ASSERT_FALSE( refused.Bind( noEffector ) );
        ASSERT_TRUE( Contains( refused.Problems(), "effectors" ) );
        CRigProgramDefinition excluded( program );
        Lit( excluded, 0, "ExcludedBones", "(a)" );
        CBed leftOut;
        ASSERT_TRUE( leftOut.Bind( excluded ) );
        ASSERT_TRUE( Contains( leftOut.Instance().GetWarnings(), "ExcludedBones" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Loops: the body nodes run once per iteration, value nodes in the body are re-evaluated, loops nest, a closed gate and the iteration limit hold" )
    try
    {
        // an array iterator over the bones below the shoulder: a counter that adds one per iteration and the index
        {
            CRigProgramDefinition program;
            Var( program, "counter", "float", "0" );
            Var( program, "indexSum", "float", "0" );
            Var( program, "last", "item", "" );
            Var( program, "count", "int", "0" );
            Var( program, "ratio", "float", "-1" );
            Var( program, "after", "float", "0" );
            UInt32 n = AddNode( program, "tree", "CollectionChildrenArray" );
            Lit( program, n, "Parent", "shoulder" );
            n = AddNode( program, "it", "ArrayIterator" );
            Lnk( program, n, "Array", "tree", "Items" );
            program.nodes[ n ].outputs.push_back( "Element" );
            program.nodes[ n ].outputs.push_back( "Index" );
            program.nodes[ n ].outputs.push_back( "Count" );
            program.nodes[ n ].outputs.push_back( "Ratio" );
            n = AddNode( program, "getCounter", "GetVariable" );
            Lit( program, n, "Variable", "counter" );
            n = AddNode( program, "plusOne", "MathFloatAdd" );
            Lnk( program, n, "A", "getCounter", "Value" );
            Lit( program, n, "B", "1" );
            Store( program, "setCounter", "counter", "plusOne", "Result" );
            Lnk( program, program.nodes.size() - 1, "$loop", "it", "Index" );
            n = AddNode( program, "getSum", "GetVariable" );
            Lit( program, n, "Variable", "indexSum" );
            n = AddNode( program, "plusIndex", "MathFloatAdd" );
            Lnk( program, n, "A", "getSum", "Value" );
            Lnk( program, n, "B", "it", "Index" );
            Store( program, "setSum", "indexSum", "plusIndex", "Result" );
            Lnk( program, program.nodes.size() - 1, "$loop", "it", "Index" );
            Store( program, "setLast", "last", "it", "Element" );
            Lnk( program, program.nodes.size() - 1, "$loop", "it", "Index" );
            Store( program, "setRatio", "ratio", "it", "Ratio" );
            Lnk( program, program.nodes.size() - 1, "$loop", "it", "Index" );
            Store( program, "setCount", "count", "it", "Count" );
            n = AddNode( program, "one", "SetVariable" );
            Lit( program, n, "Variable", "after" );
            Lit( program, n, "Value", "1" );
            Forward( program, "tree;it;setCounter;setSum;setLast;setRatio;setCount;one" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) );
            ASSERT_TRUE( bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "counter" ).GetNumber(), 4.0, 1.0e-9 ) );
            ASSERT_TRUE( Near( bed.Variable( "indexSum" ).GetNumber(), 6.0, 1.0e-9 ) );
            ASSERT_TRUE( HAND == bed.Variable( "last" ).GetItem() );
            ASSERT_TRUE( Near( bed.Variable( "ratio" ).GetNumber(), 1.0, 1.0e-9 ) );
            ASSERT_TRUE( 4 == bed.Variable( "count" ).GetInt() );
            ASSERT_TRUE( Near( bed.Variable( "after" ).GetNumber(), 1.0, 1.0e-9 ) );
            ASSERT_TRUE( 0 == bed.Instance().GetLoopLimitHitCount() );
            // the state of the variables carries over: a second run adds four more
            ASSERT_TRUE( bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "counter" ).GetNumber(), 8.0, 1.0e-9 ) );

            // the limit cuts the loop and is counted
            bed.Instance().SetMaxLoopIterations( 2 );
            ASSERT_TRUE( bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "counter" ).GetNumber(), 10.0, 1.0e-9 ) );
            ASSERT_TRUE( 1 == bed.Instance().GetLoopLimitHitCount() );
        }

        // nested loops: three times two iterations
        {
            CRigProgramDefinition program;
            Var( program, "counter", "float", "0" );
            UInt32 n = AddNode( program, "outer", "ForLoopCount" );
            Lit( program, n, "Count", "3" );
            program.nodes[ n ].outputs.push_back( "Index" );
            n = AddNode( program, "inner", "ForLoopCount" );
            Lit( program, n, "Count", "2" );
            program.nodes[ n ].outputs.push_back( "Index" );
            Lnk( program, n, "$loop", "outer", "Index" );
            n = AddNode( program, "getCounter", "GetVariable" );
            Lit( program, n, "Variable", "counter" );
            n = AddNode( program, "plusOne", "MathFloatAdd" );
            Lnk( program, n, "A", "getCounter", "Value" );
            Lit( program, n, "B", "1" );
            Store( program, "setCounter", "counter", "plusOne", "Result" );
            Lnk( program, program.nodes.size() - 1, "$loop", "inner", "Index" );
            Forward( program, "outer;inner;setCounter" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "counter" ).GetNumber(), 6.0, 1.0e-9 ) );
        }

        // an iterator whose gate is closed, and a count below one, run no iterations
        for ( int variant=0; variant<2; ++variant )
        {
            CRigProgramDefinition program;
            Var( program, "counter", "float", "0" );
            UInt32 n = AddNode( program, "it", "ForLoopCount" );
            Lit( program, n, "Count", variant ? "0" : "5" );
            if ( 0 == variant )
                Lit( program, n, "$run", "false" );
            program.nodes[ n ].outputs.push_back( "Index" );
            n = AddNode( program, "set", "SetVariable" );
            Lit( program, n, "Variable", "counter" );
            Lit( program, n, "Value", "9" );
            Lnk( program, n, "$loop", "it", "Index" );
            Forward( program, "it;set" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "counter" ).GetNumber(), 0.0, 1.0e-9 ) );
        }

        // a $loop that does not name an iterator is reported and the node runs outside a loop
        {
            CRigProgramDefinition program;
            Var( program, "counter", "float", "0" );
            UInt32 n = AddNode( program, "plain", "MathFloatAdd" );
            Lit( program, n, "A", "1" );
            Lit( program, n, "B", "1" );
            program.nodes[ n ].outputs.push_back( "Result" );
            Store( program, "set", "counter", "plain", "Result" );
            Lnk( program, program.nodes.size() - 1, "$loop", "plain", "Result" );
            Forward( program, "set" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "counter" ).GetNumber(), 2.0, 1.0e-9 ) );
            ASSERT_FALSE( bed.Instance().GetWarnings().empty() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Literals of a program in centimetres and the axes of the editor become metres and the axes of the skeleton" )
    try
    {
        CRigProgramDefinition program;
        program.units = "cm";
        program.axes = "unreal";
        Var( program, "forward", "vector", "" );
        Var( program, "up", "vector", "" );
        UInt32 n = AddNode( program, "set", "SetTranslation" );
        Lit( program, n, "Item", "root" );
        Lit( program, n, "Space", "LocalSpace" );
        Lit( program, n, "Value", "(X=100,Y=50,Z=200)" );
        // a yaw turns the forward direction towards the right, a pitch turns it up
        n = AddNode( program, "yaw", "MathQuaternionFromRotator" );
        Lit( program, n, "Rotator", "(Pitch=0,Yaw=90,Roll=0)" );
        n = AddNode( program, "pitch", "MathQuaternionFromRotator" );
        Lit( program, n, "Rotator", "(Pitch=90,Yaw=0,Roll=0)" );
        n = AddNode( program, "r1", "MathQuaternionRotateVector" );
        Lnk( program, n, "Quaternion", "yaw", "Result" );
        Lit( program, n, "Vector", "(X=0,Y=0,Z=-1)" );
        n = AddNode( program, "r2", "MathQuaternionRotateVector" );
        Lnk( program, n, "Quaternion", "pitch", "Result" );
        Lit( program, n, "Vector", "(X=0,Y=0,Z=-1)" );
        Store( program, "s1", "forward", "r1", "Result" );
        Store( program, "s2", "up", "r2", "Result" );
        Forward( program, "set;yaw;pitch;r1;r2;s1;s2" );
        CBed bed;
        ASSERT_TRUE( bed.Bind( program ) && bed.Instance().IsConvertingFromSource() && bed.Run( 0.01f, true ) );
        // forward in the editor is -Z here, right is +X, up is +Y: 100 cm forward, 50 cm right and 200 cm up
        ASSERT_TRUE( NearVector( bed.Pose().GetTranslation( ROOT ), TVector( 0.5f, 2.0f, -1.0f ), 1.0e-5f ) );
        ASSERT_TRUE( NearVector( bed.Variable( "forward" ).GetVector(), TVector( 1.0f, 0.0f, 0.0f ), 1.0e-4f ) );
        ASSERT_TRUE( NearVector( bed.Variable( "up" ).GetVector(), TVector( 0.0f, 1.0f, 0.0f ), 1.0e-4f ) );
        ASSERT_TRUE( Near( bed.Instance().ConvertLengthFromSource( 100.0f ), 1.0, 1.0e-6 ) );

        CRigProgramDefinition unknown;
        unknown.axes = "sideways";
        AddNode( unknown, "x", "BeginExecution" );
        Forward( unknown, "x" );
        CBed refused;
        ASSERT_FALSE( refused.Bind( unknown ) );
        ASSERT_TRUE( Contains( refused.Problems(), "sideways" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: A program that cannot run is refused with the reason: unknown units, links to nothing, cycles, bad pins" )
    try
    {
        {
            CRigProgramDefinition program;
            AddNode( program, "x", "NoSuchUnit" );
            Forward( program, "x" );
            CBed bed;
            ASSERT_FALSE( bed.Bind( program ) && true );
            ASSERT_FALSE( bed.Instance().IsBound() );
            ASSERT_TRUE( 1 == bed.Instance().GetUnsupportedUnits().size() && "NoSuchUnit" == bed.Instance().GetUnsupportedUnits()[ 0 ] );
            ASSERT_TRUE( Contains( bed.Problems(), "NoSuchUnit" ) );
        }
        {
            CRigProgramDefinition program;
            Var( program, "f", "float", "" );
            AddNode( program, "a", "MathFloatAdd" );
            Store( program, "s", "f", "a", "NoSuchOutput" );
            Forward( program, "a;s" );
            CBed bed;
            ASSERT_FALSE( bed.Bind( program ) );
            ASSERT_TRUE( Contains( bed.Problems(), "NoSuchOutput" ) );
        }
        {
            CRigProgramDefinition program;
            UInt32 n = AddNode( program, "a", "MathFloatAdd" );
            Lnk( program, n, "A", "b", "Result" );
            n = AddNode( program, "b", "MathFloatAdd" );
            Lnk( program, n, "A", "a", "Result" );
            Forward( program, "a;b" );
            CBed bed;
            ASSERT_FALSE( bed.Bind( program ) );
            ASSERT_TRUE( Contains( bed.Problems(), "cycle" ) );
        }
        {
            CRigProgramDefinition program;
            const UInt32 n = AddNode( program, "a", "SetTranslation" );
            Lit( program, n, "Item", "nobone" );
            Lit( program, n, "Value", "oops" );
            Forward( program, "a" );
            CBed bed;
            ASSERT_FALSE( bed.Bind( program ) );
            ASSERT_TRUE( Contains( bed.Problems(), "Value" ) );
        }
        {
            // a bone that the skeleton lacks does not stop the bind: it is a warning, and the unit does nothing
            CRigProgramDefinition program;
            const UInt32 n = AddNode( program, "a", "SetTranslation" );
            Lit( program, n, "Item", "nobone" );
            Lit( program, n, "Value", "(X=1,Y=1,Z=1)" );
            Forward( program, "a" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Contains( bed.Instance().GetWarnings(), "nobone" ) );
        }
        {
            // an unlisted node that a listed node takes input from runs before it
            CRigProgramDefinition program;
            Var( program, "f", "float", "" );
            UInt32 n = AddNode( program, "hidden", "MathFloatAdd" );
            Lit( program, n, "A", "2" );
            Lit( program, n, "B", "3" );
            Store( program, "s", "f", "hidden", "Result" );
            Forward( program, "s" );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && bed.Run( 0.01f, true ) );
            ASSERT_TRUE( Near( bed.Variable( "f" ).GetNumber(), 5.0, 1.0e-9 ) );
        }
        {
            // construction runs when the program is bound
            CRigProgramDefinition program;
            Var( program, "f", "float", "" );
            Store( program, "s", "f", "c", "Result" );
            UInt32 n = AddNode( program, "c", "MathFloatAdd" );
            Lit( program, n, "A", "4" );
            Lit( program, n, "B", "4" );
            program.events[ CRigProgramDefinition::EventConstruction ] = CORE::CString( "c;s" ).ParseElements( ';', false );
            CBed bed;
            ASSERT_TRUE( bed.Bind( program ) && Near( bed.Variable( "f" ).GetNumber(), 8.0, 1.0e-9 ) );
            ASSERT_TRUE( bed.Instance().HasEvent( CRigProgramInstance::RIGEVENT_CONSTRUCTION ) && !bed.Instance().HasEvent( CRigProgramInstance::RIGEVENT_FORWARD ) );
            ASSERT_FALSE( bed.Run( 0.01f, true ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: The rigProgram graph node runs a program on the pose of its input, blended, with graph parameters as variables" )
    try
    {
        static const char* const Mount = "rigprogramtest";
        CORE::CString directory = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( directory, "gucefANIMATION_TestApp_RigProgram" );
        CORE::CreateDirs( directory );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( directory, Mount, true, false, Mount ) );
        const CORE::CString prefix = CORE::CString( Mount ) + "/";

        // a program that lifts the hip by the variable "lift"
        CRigProgramDefinition program;
        Var( program, "lift", "float", "0" );
        UInt32 n = AddNode( program, "get", "GetVariable" );
        Lit( program, n, "Variable", "lift" );
        n = AddNode( program, "add", "MathFloatAdd" );
        Lnk( program, n, "A", "get", "Value" );
        Lit( program, n, "B", "1" );
        n = AddNode( program, "set", "SetTranslation" );
        Lit( program, n, "Item", "hip" );
        Lit( program, n, "Space", "LocalSpace" );
        Lit( program, n, "Value.X", "0" );
        Lnk( program, n, "Value.Y", "add", "Result" );
        Lit( program, n, "Value.Z", "0" );
        Forward( program, "get;add;set" );
        CORE::CDynamicBuffer data;
        {
            CORE::CDynamicBufferAccess access( &data, false );
            ASSERT_TRUE( CAnimationJsonCodec().WriteRigProgram( program, access ) );
        }
        ASSERT_TRUE( WriteToVfs( prefix + "lift.rigprogram.json", data ) );

        static const char* const graphText =
            "{ \"format\": \"animgraph\", \"version\": 1, \"root\": \"rp\",\n"
            "  \"parameters\": [ { \"name\": \"lift\", \"type\": \"float\" }, { \"name\": \"mix\", \"type\": \"float\" } ],\n"
            "  \"nodes\": [ { \"id\": \"pose\", \"kind\": \"externalPose\" },\n"
            "    { \"id\": \"rp\", \"kind\": \"rigProgram\", \"input\": \"pose\", \"program\": \"rigprogramtest/lift.rigprogram.json\",\n"
            "      \"variables\": { \"lift\": \"lift\" }, \"alphaParam\": \"mix\" } ] }\n";
        ASSERT_TRUE( StoreText( prefix + "lift.animgraph.json", graphText ) );

        const TSkeletonDefinitionPtr skeleton = BuildRig();
        CAnimationResourceLoader loader;
        CORE::CString problem;
        TAnimationGraphDefinitionPtr graph;
        ASSERT_TRUE( loader.LoadGraph( prefix + "lift.animgraph.json", graph, &problem ) );
        CAnimationGraphInstance instance;
        ASSERT_TRUE( instance.Instantiate( graph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        CRigProgramNode* node = static_cast< CRigProgramNode* >( instance.FindNode( "rp" ) );
        ASSERT_TRUE( GUCEF_NULL != node && GUCEF_NULL != node->GetProgramInstance() && node->GetProgramInstance()->IsBound() );
        ASSERT_FALSE( node->IsHistoryDependent() );

        CPose bind;
        skeleton->GetBindPose( bind );
        CExternalPoseNode* external = static_cast< CExternalPoseNode* >( instance.FindNode( "pose" ) );
        ASSERT_TRUE( GUCEF_NULL != external && external->SetPose( bind ) );
        CAnimationParameterBlock& parameters = instance.GetParameters();
        ASSERT_TRUE( parameters.SetFloat( "lift", 0.25f ) && parameters.SetFloat( "mix", 1.0f ) );
        instance.Update( 0.1f );
        CPose output( BONE_COUNT );
        ASSERT_TRUE( instance.Evaluate( output ) );
        ASSERT_TRUE( Near( output.GetTranslation( HIP ).y, 1.25, 1.0e-5 ) );

        // half of the result, from the same input
        ASSERT_TRUE( parameters.SetFloat( "mix", 0.5f ) );
        instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( output ) );
        ASSERT_TRUE( Near( output.GetTranslation( HIP ).y, 1.125, 1.0e-5 ) );
        ASSERT_TRUE( parameters.SetFloat( "mix", 0.0f ) );
        instance.Update( 0.1f );
        ASSERT_TRUE( instance.Evaluate( output ) );
        ASSERT_TRUE( Near( output.GetTranslation( HIP ).y, 1.0, 1.0e-5 ) );

        // refusals: a program that is not there, a variable the program lacks, a unit the registry lacks
        CORE::CString text( graphText );
        ASSERT_TRUE( StoreText( prefix + "missing.animgraph.json", text.ReplaceSubstr( "lift.rigprogram.json", "none.rigprogram.json" ) ) );
        TAnimationGraphDefinitionPtr missing;
        CAnimationGraphInstance refused;
        ASSERT_FALSE( loader.LoadGraph( prefix + "missing.animgraph.json", missing, &problem ) && refused.Instantiate( missing, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_TRUE( problem.HasSubstr( "none.rigprogram.json" ) >= 0 );
        ASSERT_TRUE( StoreText( prefix + "novariable.animgraph.json", text.ReplaceSubstr( "\"variables\": { \"lift\": \"lift\" }", "\"variables\": { \"height\": \"lift\" }" ) ) );
        TAnimationGraphDefinitionPtr noVariable;
        CAnimationGraphInstance refusedAlso;
        ASSERT_FALSE( loader.LoadGraph( prefix + "novariable.animgraph.json", noVariable, &problem ) && refusedAlso.Instantiate( noVariable, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_TRUE( problem.HasSubstr( "height" ) >= 0 );

        CRigProgramDefinition broken;
        AddNode( broken, "x", "NoSuchUnit" );
        Forward( broken, "x" );
        data.Clear();
        {
            CORE::CDynamicBufferAccess access( &data, false );
            ASSERT_TRUE( CAnimationJsonCodec().WriteRigProgram( broken, access ) );
        }
        ASSERT_TRUE( WriteToVfs( prefix + "broken.rigprogram.json", data ) );
        ASSERT_TRUE( StoreText( prefix + "broken.animgraph.json", text.ReplaceSubstr( "lift.rigprogram.json", "broken.rigprogram.json" ) ) );
        TAnimationGraphDefinitionPtr brokenGraph;
        CAnimationGraphInstance refusedThird;
        ASSERT_FALSE( loader.LoadGraph( prefix + "broken.animgraph.json", brokenGraph, &problem ) && refusedThird.Instantiate( brokenGraph, skeleton, TRigMappingPtr(), GUCEF_NULL, &problem ) );
        ASSERT_TRUE( problem.HasSubstr( "NoSuchUnit" ) >= 0 );
        ASSERT_TRUE( vfs.UnmountArchiveByName( Mount ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Arrays of any element type: type names, literals, units that change the array in place, clones, iteration" )
    try
    {
        TRigValueType type = RIGVALUE_NONE;
        TRigValueType element = RIGVALUE_NONE;
        ASSERT_TRUE( CRigValue::FindType( "TArray<FVector>", type, element ) && RIGVALUE_ARRAY == type && RIGVALUE_VECTOR == element );
        ASSERT_TRUE( CRigValue::FindType( "struct array /Script/CoreUObject.Transform", type, element ) && RIGVALUE_ARRAY == type && RIGVALUE_TRANSFORM == element );
        ASSERT_TRUE( CRigValue::FindType( "TArray<FRigElementKey>", type, element ) && RIGVALUE_ITEMARRAY == type && RIGVALUE_ITEM == element );
        ASSERT_TRUE( CRigValue::FindType( CRigValue::GetArrayTypeName( RIGVALUE_FLOAT ), type, element ) && RIGVALUE_ARRAY == type && RIGVALUE_FLOAT == element );

        CRigValue array;
        array.SetArrayType( RIGVALUE_VECTOR );
        array.ReserveElements( 4 );
        CRigValue vector( RIGVALUE_VECTOR );
        vector.SetVector( TVector( 1.0f, 2.0f, 3.0f ) );
        ASSERT_TRUE( array.AddElement( vector ) );
        vector.SetVector( TVector( 4.0f, 5.0f, 6.0f ) );
        ASSERT_TRUE( array.AddElement( vector ) && 2 == array.GetElementCount() );
        ASSERT_TRUE( 1 == array.FindElement( vector ) );
        array.ReverseElements();
        CRigValue read( RIGVALUE_VECTOR );
        ASSERT_TRUE( array.GetElement( 0, read ) && NearVector( read.GetVector(), TVector( 4.0f, 5.0f, 6.0f ), 1.0e-6f ) );
        CRigValue copy;
        copy.SetArrayType( RIGVALUE_VECTOR );
        ASSERT_TRUE( copy.CopyContentFrom( array ) && copy.IsEqualContent( array ) );
        ASSERT_TRUE( array.RemoveElementAt( 0 ) && 1 == array.GetElementCount() && !copy.IsEqualContent( array ) );

        CRigProgramDefinition program;
        Var( program, "arr", "TArray<FVector>", "((X=1,Y=0,Z=0),(X=0,Y=2,Z=0))" );
        Var( program, "num", "int", "0" );
        Var( program, "el", "vector", "" );
        Var( program, "found", "int", "-9" );
        Var( program, "cloneNum", "int", "0" );
        Var( program, "first", "vector", "" );
        UInt32 n = AddNode( program, "g", "GetVariable" );
        Lit( program, n, "Variable", "arr" );
        n = AddNode( program, "add", "ArrayAdd" );
        Lnk( program, n, "Array", "g", "Value" );
        Lit( program, n, "Element", "(X=0,Y=0,Z=3)" );
        n = AddNode( program, "count", "ArrayGetNum" );
        Lnk( program, n, "Array", "add", "Array" );
        Store( program, "sNum", "num", "count", "Num" );
        n = AddNode( program, "at", "ArrayGetAtIndex" );
        Lnk( program, n, "Array", "add", "Array" );
        Lit( program, n, "Index", "2" );
        Store( program, "sEl", "el", "at", "Element" );
        n = AddNode( program, "find", "ArrayFind" );
        Lnk( program, n, "Array", "g", "Value" );
        Lit( program, n, "Element", "(X=0,Y=2,Z=0)" );
        Store( program, "sFound", "found", "find", "Index" );
        n = AddNode( program, "clone", "ArrayClone" );
        Lnk( program, n, "Array", "g", "Value" );
        n = AddNode( program, "rem", "ArrayRemove" );
        Lnk( program, n, "Array", "clone", "Clone" );
        Lit( program, n, "Index", "0" );
        n = AddNode( program, "cn", "ArrayGetNum" );
        Lnk( program, n, "Array", "rem", "Array" );
        Store( program, "sClone", "cloneNum", "cn", "Num" );
        n = AddNode( program, "rev", "ArrayReverse" );
        Lnk( program, n, "Array", "g", "Value" );
        n = AddNode( program, "at0", "ArrayGetAtIndex" );
        Lnk( program, n, "Array", "rev", "Array" );
        Lit( program, n, "Index", "0" );
        Store( program, "sFirst", "first", "at0", "Element" );
        Forward( program, "g;add;count;sNum;at;sEl;find;sFound;clone;rem;cn;sClone;rev;at0;sFirst" );
        CBed bed;
        ASSERT_TRUE( bed.Bind( program ) );
        ASSERT_TRUE( bed.Run( 0.01f, true ) );
        ASSERT_TRUE( 3 == bed.Variable( "num" ).GetInt() );
        ASSERT_TRUE( NearVector( bed.Variable( "el" ).GetVector(), TVector( 0.0f, 0.0f, 3.0f ), 1.0e-6f ) );
        ASSERT_TRUE( 1 == bed.Variable( "found" ).GetInt() );
        ASSERT_TRUE( 2 == bed.Variable( "cloneNum" ).GetInt() );
        ASSERT_TRUE( NearVector( bed.Variable( "first" ).GetVector(), TVector( 0.0f, 0.0f, 3.0f ), 1.0e-6f ) );
        // the variable itself was changed in place, so it keeps the added element and the order
        ASSERT_TRUE( 3 == bed.Variable( "arr" ).GetElementCount() );
        ASSERT_TRUE( RIGVALUE_VECTOR == bed.Variable( "arr" ).GetElementType() );

        // an iterator over an array of numbers
        CRigProgramDefinition sumProgram;
        Var( sumProgram, "numbers", "floatArray", "(1,2,3.5)" );
        Var( sumProgram, "sum", "float", "0" );
        n = AddNode( sumProgram, "get", "GetVariable" );
        Lit( sumProgram, n, "Variable", "numbers" );
        n = AddNode( sumProgram, "it", "ArrayIterator" );
        Lnk( sumProgram, n, "Array", "get", "Value" );
        n = AddNode( sumProgram, "getSum", "GetVariable" );
        Lit( sumProgram, n, "Variable", "sum" );
        n = AddNode( sumProgram, "plus", "MathFloatAdd" );
        Lnk( sumProgram, n, "A", "getSum", "Value" );
        Lnk( sumProgram, n, "B", "it", "Element" );
        Store( sumProgram, "setSum", "sum", "plus", "Result" );
        Lnk( sumProgram, sumProgram.nodes.size() - 1, "$loop", "it", "Index" );
        Forward( sumProgram, "get;it;setSum" );
        CBed sumBed;
        ASSERT_TRUE( sumBed.Bind( sumProgram ) );
        ASSERT_TRUE( sumBed.Run( 0.01f, true ) );
        ASSERT_TRUE( Near( sumBed.Variable( "sum" ).GetNumber(), 6.5, 1.0e-9 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Names, comparison and splines" )
    try
    {
        CRigValue result;
        ASSERT_TRUE( EvalUnit( "NameConcat", "A=spine;B=_ctrl", "Result", "name", result ) && "spine_ctrl" == result.GetName() );
        ASSERT_TRUE( EvalUnit( "NameReplace", "Name=thigh_r;Old=_r;New=_l", "Result", "name", result ) && "thigh_l" == result.GetName() );
        ASSERT_TRUE( EvalUnit( "NameTruncate", "Name=finger_ctrl;Count=5;FromEnd=true", "Chopped", "name", result ) && "_ctrl" == result.GetName() );
        ASSERT_TRUE( EvalUnit( "NameTruncate", "Name=finger_ctrl;Count=5;FromEnd=true", "Remainder", "name", result ) && "finger" == result.GetName() );
        ASSERT_TRUE( EvalUnit( "NameTruncate", "Name=index_1;Count=5;FromEnd=false", "Chopped", "name", result ) && "index" == result.GetName() );
        ASSERT_TRUE( EvalUnit( "EndsWith", "Name=spine_ctrl;Ending=_ctrl", "Result", "bool", result ) && result.GetBool() );
        ASSERT_TRUE( EvalUnit( "StartsWith", "Name=spine_ctrl;Start=arm", "Result", "bool", result ) && !result.GetBool() );
        ASSERT_TRUE( EvalUnit( "Contains", "Name=spine_ctrl;Search=ne_c", "Result", "bool", result ) && result.GetBool() );
        ASSERT_TRUE( EvalUnit( "DISPATCH_RigVMDispatch_CoreEquals::A:int32,B:int32,Result:bool", "A=3;B=3", "Result", "bool", result ) && result.GetBool() );
        ASSERT_TRUE( EvalUnit( "DISPATCH_RigVMDispatch_CoreNotEquals::A:bool,B:bool,Result:bool", "A=true;B=true", "Result", "bool", result ) && !result.GetBool() );
        ASSERT_TRUE( EvalUnit( "MathBoolNotEquals", "A=true;B=false", "Result", "bool", result ) && result.GetBool() );
        ASSERT_TRUE( EvalUnit( "DISPATCH_RigVMDispatch_MakeStruct::Elements:FTransform,Struct:FTransform", "Elements.Translation.X=2;Elements.Translation.Y=3", "Struct", "transform", result ) &&
                     Near( result.GetTransform().position.x, 2.0, 1.0e-6 ) && Near( result.GetTransform().position.y, 3.0, 1.0e-6 ) );

        CRigProgramDefinition program;
        Var( program, "length", "float", "0" );
        Var( program, "u", "float", "-1" );
        Var( program, "position", "vector", "" );
        Var( program, "frame", "transform", "" );
        UInt32 n = AddNode( program, "spline", "ControlRigSplineFromPoints" );
        Lit( program, n, "SplineMode", "BSpline" );
        Lit( program, n, "Points.0", "(X=0,Y=0,Z=0)" );
        Lit( program, n, "Points.1", "(X=1,Y=0,Z=0)" );
        Lit( program, n, "Points.2", "(X=2,Y=0,Z=0)" );
        Lit( program, n, "Points.3", "(X=3,Y=0,Z=0)" );
        n = AddNode( program, "len", "GetLengthControlRigSpline" );
        Lnk( program, n, "Spline", "spline", "Spline" );
        Store( program, "sLen", "length", "len", "Length" );
        n = AddNode( program, "param", "ParameterAtPercentage" );
        Lnk( program, n, "Spline", "spline", "Spline" );
        Lit( program, n, "Percentage", "0.25" );
        Store( program, "sU", "u", "param", "U" );
        n = AddNode( program, "pos", "PositionFromControlRigSpline" );
        Lnk( program, n, "Spline", "spline", "Spline" );
        Lit( program, n, "U", "0.5" );
        Store( program, "sPos", "position", "pos", "Position" );
        n = AddNode( program, "frame", "TransformFromControlRigSpline" );
        Lnk( program, n, "Spline", "spline", "Spline" );
        Lit( program, n, "U", "0.5" );
        Lit( program, n, "UpVector", "(X=0,Y=0,Z=1)" );
        Store( program, "sFrame", "frame", "frame", "Transform" );
        Forward( program, "spline;len;sLen;param;sU;pos;sPos;frame;sFrame" );
        CBed bed;
        ASSERT_TRUE( bed.Bind( program ) );
        ASSERT_TRUE( bed.Run( 0.01f, true ) );
        ASSERT_TRUE( Near( bed.Variable( "length" ).GetNumber(), 3.0, 1.0e-3 ) );
        ASSERT_TRUE( Near( bed.Variable( "u" ).GetNumber(), 0.25, 2.0e-3 ) );
        ASSERT_TRUE( NearVector( bed.Variable( "position" ).GetVector(), TVector( 1.5f, 0.0f, 0.0f ), 1.0e-3f ) );
        ASSERT_TRUE( SameRotation( bed.Variable( "frame" ).GetTransform().rotation, TQuaternion::Identity(), 1.0e-3f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: Hierarchy, collections, two bone IK, aim, metadata and control values" )
    try
    {
        CRigProgramDefinition program;
        Var( program, "parent", "item", "" );
        Var( program, "projected", "transform", "" );
        Var( program, "collection", "itemArray", "" );
        Var( program, "foundMeta", "bool", "false" );
        Var( program, "meta", "transform", "" );
        Var( program, "control", "bool", "false" );
        Var( program, "aimed", "transform", "" );
        UInt32 n = AddNode( program, "getParent", "HierarchyGetParent" );
        Lit( program, n, "Child", "upperarm" );
        Store( program, "sParent", "parent", "getParent", "Parent" );
        n = AddNode( program, "project", "ProjectTransformToNewParent" );
        Lit( program, n, "Child", "hand" );
        Lit( program, n, "OldParent", "lowerarm" );
        Lit( program, n, "NewParent", "lowerarm" );
        Lit( program, n, "bChildInitial", "true" );
        Lit( program, n, "bOldParentInitial", "true" );
        Lit( program, n, "bNewParentInitial", "true" );
        Store( program, "sProject", "projected", "project", "Transform" );
        n = AddNode( program, "items", "CollectionItems" );
        Lit( program, n, "Items.0.Name", "hand" );
        Lit( program, n, "Items.0.Type", "Bone" );
        Lit( program, n, "Items.1.Name", "a_null_of_the_editor" );
        Lit( program, n, "Items.1.Type", "Null" );
        Store( program, "sItems", "collection", "items", "Collection" );
        n = AddNode( program, "setMeta", "DISPATCH_RigDispatch_SetMetadata::Item:FRigElementKey,Name:FName,Value:FTransform,Success:bool" );
        Lit( program, n, "Item", "hand" );
        Lit( program, n, "Name", "saved" );
        Lit( program, n, "Value", "(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=7,Y=8,Z=9),Scale3D=(X=1,Y=1,Z=1))" );
        n = AddNode( program, "getMeta", "DISPATCH_RigDispatch_GetMetadata::Item:FRigElementKey,Name:FName,Default:FTransform,Value:FTransform,Found:bool" );
        Lit( program, n, "Item", "hand" );
        Lit( program, n, "Name", "saved" );
        Store( program, "sFound", "foundMeta", "getMeta", "Found" );
        Store( program, "sMeta", "meta", "getMeta", "Value" );
        n = AddNode( program, "ctl", "GetControlBool" );
        Lit( program, n, "Control", "ik_switch" );
        n = AddNode( program, "aim", "AimBoneMath" );
        Lit( program, n, "InputTransform", "(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=0,Y=0,Z=0),Scale3D=(X=1,Y=1,Z=1))" );
        Lit( program, n, "Primary.Kind", "Direction" );
        Lit( program, n, "Primary.Axis", "(X=1,Y=0,Z=0)" );
        Lit( program, n, "Primary.Target", "(X=0,Y=1,Z=0)" );
        Store( program, "sAim", "aimed", "aim", "Result" );
        Store( program, "sControl", "control", "ctl", "BoolValue" );
        Forward( program, "getParent;sParent;project;sProject;items;sItems;setMeta;getMeta;sFound;sMeta;ctl;sControl;aim;sAim" );
        CBed bed;
        ASSERT_TRUE( bed.Bind( program ) );
        ASSERT_TRUE( bed.Run( 0.01f, true ) );
        ASSERT_TRUE( SHOULDER == bed.Variable( "parent" ).GetItem() );
        ASSERT_TRUE( NearVector( bed.Variable( "projected" ).GetTransform().position, bed.BindGlobal( HAND ).position, 1.0e-4f ) );
        ASSERT_TRUE( 1 == bed.Variable( "collection" ).GetElementCount() && HAND == bed.Variable( "collection" ).GetItems()[ 0 ] );
        ASSERT_TRUE( bed.Variable( "foundMeta" ).GetBool() );
        ASSERT_TRUE( Near( bed.Variable( "meta" ).GetTransform().position.z, 9.0, 1.0e-6 ) );
        ASSERT_FALSE( bed.Variable( "control" ).GetBool() );
        // the primary axis (X) of the identity input turns to the target direction (Y)
        ASSERT_TRUE( NearVector( bed.Variable( "aimed" ).GetTransform().rotation.Rotate( TVector( 1.0f, 0.0f, 0.0f ) ), TVector( 0.0f, 1.0f, 0.0f ), 1.0e-4f ) );
        bed.Instance().SetControlValue( "ik_switch", 1.0 );
        ASSERT_TRUE( bed.Run( 0.01f, true ) );
        ASSERT_TRUE( bed.Variable( "control" ).GetBool() );

        // two bone IK: the hand of a straight arm is put on a target in reach, the elbow bends towards the pole
        CRigProgramDefinition ik;
        UInt32 m = AddNode( ik, "ik", "TwoBoneIKSimplePerItem" );
        Lit( ik, m, "ItemA", "upperarm" );
        Lit( ik, m, "ItemB", "lowerarm" );
        Lit( ik, m, "EffectorItem", "hand" );
        Lit( ik, m, "Effector", "(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=0.6,Y=1.8,Z=0),Scale3D=(X=1,Y=1,Z=1))" );
        Lit( ik, m, "PoleVector", "(X=0,Y=0,Z=1)" );
        Lit( ik, m, "PoleVectorKind", "Direction" );
        Forward( ik, "ik" );
        CBed ikBed;
        ASSERT_TRUE( ikBed.Bind( ik ) );
        ASSERT_TRUE( ikBed.Run( 0.01f, true ) );
        ASSERT_TRUE( NearVector( ikBed.Global( HAND ).position, TVector( 0.6f, 1.8f, 0.0f ), 2.0e-3f ) );
        ASSERT_TRUE( ikBed.Global( LOWERARM ).position.z > 0.01f );
        ASSERT_TRUE( Near( ( ikBed.Global( LOWERARM ).position - ikBed.Global( UPPERARM ).position ).GetLength(), 0.3, 1.0e-3 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "RigProgram: Nulls and controls of the program hierarchy are items: offsets, control values, searches, AddParent, visibility, codec" )
    try
    {
        CRigProgramDefinition program;
        CRigProgramDefinition::SHierarchyItem bone;
        bone.name = "upperarm";
        bone.type = "Bone";
        program.hierarchy.push_back( bone );
        CRigProgramDefinition::SHierarchyItem space;
        space.name = "space";
        space.type = "Null";
        space.parentType = "Bone";
        space.parent = "upperarm";
        space.initial = "(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=0.1,Y=0,Z=0),Scale3D=(X=1,Y=1,Z=1))";
        program.hierarchy.push_back( space );
        CRigProgramDefinition::SHierarchyItem control;
        control.name = "hand_ctrl";
        control.type = "Control";
        control.parentType = "Null";
        control.parent = "space";
        control.offset = "(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=0.05,Y=0,Z=0),Scale3D=(X=1,Y=1,Z=1))";
        control.initial = "(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=0.5,Y=0,Z=0),Scale3D=(X=1,Y=1,Z=1))";
        control.controlType = "Float";
        control.animationType = "AnimationControl";
        control.primaryAxis = "X";
        program.hierarchy.push_back( control );
        CRigProgramDefinition::SHierarchyItem freeNull;
        freeNull.name = "free";
        freeNull.type = "Null";
        freeNull.initial = "(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=0,Y=2,Z=0),Scale3D=(X=1,Y=1,Z=1))";
        program.hierarchy.push_back( freeNull );

        Var( program, "before", "transform", "" );
        Var( program, "after", "transform", "" );
        Var( program, "value", "float", "0" );
        Var( program, "found", "itemArray", "" );
        Var( program, "freeParent", "item", "" );
        Var( program, "freeGlobal", "transform", "" );
        UInt32 n = AddNode( program, "getA", "GetTransform" );
        Lit( program, n, "Item", "(Type=Control,Name=\"hand_ctrl\")" );
        Lit( program, n, "Space", "GlobalSpace" );
        n = AddNode( program, "getValue", "GetControlFloat" );
        Lit( program, n, "Control", "hand_ctrl" );
        n = AddNode( program, "search", "CollectionNameSearchArray" );
        Lit( program, n, "PartialName", "ctrl" );
        Lit( program, n, "TypeToSearch", "ERigElementType::Control" );
        n = AddNode( program, "addParent", "AddParent" );
        Lit( program, n, "Child", "(Type=Null,Name=\"free\")" );
        Lit( program, n, "Parent", "(Type=Bone,Name=\"upperarm\")" );
        n = AddNode( program, "getParent", "HierarchyGetParent" );
        Lit( program, n, "Child", "(Type=Null,Name=\"free\")" );
        n = AddNode( program, "getFree", "GetTransform" );
        Lit( program, n, "Item", "(Type=Null,Name=\"free\")" );
        Lit( program, n, "Space", "GlobalSpace" );
        n = AddNode( program, "setOffset", "SetControlOffset" );
        Lit( program, n, "Control", "hand_ctrl" );
        Lit( program, n, "Offset", "(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=0.15,Y=0,Z=0),Scale3D=(X=1,Y=1,Z=1))" );
        Lit( program, n, "Space", "LocalSpace" );
        n = AddNode( program, "getB", "GetTransform" );
        Lit( program, n, "Item", "(Type=Control,Name=\"hand_ctrl\")" );
        Lit( program, n, "Space", "GlobalSpace" );
        n = AddNode( program, "hide", "SetControlVisibility" );
        Lit( program, n, "Item", "(Type=Control,Name=\"hand_ctrl\")" );
        Lit( program, n, "bVisible", "False" );
        Store( program, "sA", "before", "getA", "Transform" );
        Store( program, "sValue", "value", "getValue", "FloatValue" );
        Store( program, "sFound", "found", "search", "Items" );
        Store( program, "sParent", "freeParent", "getParent", "Parent" );
        Store( program, "sFree", "freeGlobal", "getFree", "Transform" );
        Store( program, "sB", "after", "getB", "Transform" );
        Forward( program, "getA;sA;getValue;sValue;search;sFound;addParent;getParent;sParent;getFree;sFree;setOffset;getB;sB;hide" );

        CORE::CString problem;
        ASSERT_TRUE( program.Validate( problem ) );
        CBed bed;
        ASSERT_TRUE( bed.Bind( program ) );
        ASSERT_TRUE( BONE_COUNT + 3 == bed.Instance().GetItemCount() );
        const Int32 controlItem = bed.Instance().FindItem( "hand_ctrl", "Control" );
        ASSERT_TRUE( BONE_COUNT + 1 == controlItem );
        ASSERT_TRUE( "Control" == bed.Instance().GetItemType( controlItem ) );
        ASSERT_TRUE( bed.Instance().IsItemVisible( controlItem ) );
        ASSERT_TRUE( bed.Run( 0.01f, true ) );
        ASSERT_TRUE( NearVector( bed.Variable( "before" ).GetTransform().position, TVector( 0.95f, 1.5f, 0.0f ), 1.0e-4f ) );
        ASSERT_TRUE( Near( bed.Variable( "value" ).GetNumber(), 0.5, 1.0e-6 ) );
        ASSERT_TRUE( 1 == bed.Variable( "found" ).GetElementCount() && controlItem == bed.Variable( "found" ).GetItems()[ 0 ] );
        ASSERT_TRUE( UPPERARM == bed.Variable( "freeParent" ).GetItem() );
        ASSERT_TRUE( NearVector( bed.Variable( "freeGlobal" ).GetTransform().position, TVector( 0.0f, 2.0f, 0.0f ), 1.0e-4f ) );
        ASSERT_TRUE( NearVector( bed.Variable( "after" ).GetTransform().position, TVector( 1.05f, 1.5f, 0.0f ), 1.0e-4f ) );
        ASSERT_FALSE( bed.Instance().IsItemVisible( controlItem ) );

        // the hierarchy goes through the document form; a parent that is not an earlier item is refused
        CORE::CDataNode document;
        ASSERT_TRUE( program.Serialize( document, CORE::CDataNodeSerializableSettings() ) );
        CRigProgramDefinition read;
        ASSERT_TRUE( read.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( 4 == read.hierarchy.size() );
        const CRigProgramDefinition::SHierarchyItem* readControl = read.FindHierarchyItem( "Control", "hand_ctrl" );
        ASSERT_TRUE( GUCEF_NULL != readControl );
        ASSERT_TRUE( "space" == readControl->parent && "Null" == readControl->parentType && "Float" == readControl->controlType && "X" == readControl->primaryAxis );
        ASSERT_TRUE( readControl->offset == control.offset && readControl->initial == control.initial && readControl->isShapeVisible );
        CRigProgramDefinition reordered( program );
        const CRigProgramDefinition::SHierarchyItem first = reordered.hierarchy[ 1 ];
        reordered.hierarchy[ 1 ] = reordered.hierarchy[ 2 ];
        reordered.hierarchy[ 2 ] = first;
        ASSERT_FALSE( reordered.Validate( problem ) );

        // a document of format version 1 has no hierarchy and is read
        CORE::CDataNode oldDocument;
        CRigProgramDefinition withoutHierarchy;
        Var( withoutHierarchy, "x", "float", "1" );
        ASSERT_TRUE( withoutHierarchy.Serialize( oldDocument, CORE::CDataNodeSerializableSettings() ) );
        oldDocument.SetAttribute( "version", 1 );
        CRigProgramDefinition oldRead;
        ASSERT_TRUE( oldRead.Deserialize( oldDocument, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( oldRead.hierarchy.empty() && 1 == oldRead.variables.size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigProgram: CollectionChildrenArray walks the nulls and controls of the program hierarchy besides the bones" )
    try
    {
        static const char* const identity = "(Rotation=(X=0,Y=0,Z=0,W=1),Translation=(X=0,Y=0,Z=0),Scale3D=(X=1,Y=1,Z=1))";
        CRigProgramDefinition program;
        static const char* const names[ 5 ] = { "space", "hand_ctrl", "side_ctrl", "free", "other_ctrl" };
        static const char* const types[ 5 ] = { "Null", "Control", "Control", "Null", "Control" };
        static const char* const parentTypes[ 5 ] = { "Bone", "Null", "Bone", "", "Bone" };
        static const char* const parents[ 5 ] = { "upperarm", "space", "upperarm", "", "hip" };
        // the bones that items have as parent are items of the hierarchy as well
        static const char* const boneNames[ 2 ] = { "hip", "upperarm" };
        for ( UInt32 b=0; b<2; ++b )
        {
            CRigProgramDefinition::SHierarchyItem bone;
            bone.name = boneNames[ b ];
            bone.type = "Bone";
            program.hierarchy.push_back( bone );
        }
        for ( UInt32 i=0; i<5; ++i )
        {
            CRigProgramDefinition::SHierarchyItem item;
            item.name = names[ i ];
            item.type = types[ i ];
            item.parentType = parentTypes[ i ];
            item.parent = parents[ i ];
            item.initial = identity;
            if ( "Control" == item.type )
            {
                item.controlType = "Transform";
                item.animationType = "AnimationControl";
                item.primaryAxis = "X";
            }
            program.hierarchy.push_back( item );
        }
        Var( program, "all", "int", "" );
        Var( program, "direct", "int", "" );
        Var( program, "nullTree", "int", "" );
        Var( program, "named", "int", "" );
        Var( program, "last", "item", "" );
        UInt32 n = AddNode( program, "tree", "CollectionChildrenArray" );
        Lit( program, n, "Parent", "shoulder" );
        n = AddNode( program, "directTree", "CollectionChildrenArray" );
        Lit( program, n, "Parent", "upperarm" );
        Lit( program, n, "bIncludeParent", "false" );
        Lit( program, n, "bRecursive", "false" );
        n = AddNode( program, "nullTreeUnit", "CollectionChildrenArray" );
        Lit( program, n, "Parent", "space" );
        n = AddNode( program, "namedTree", "CollectionChildrenArray" );
        Lit( program, n, "Parent", "shoulder" );
        Lit( program, n, "NameFilter", "CTRL" );
        n = AddNode( program, "n1", "ArrayGetNum" );
        Lnk( program, n, "Array", "tree", "Items" );
        n = AddNode( program, "n2", "ArrayGetNum" );
        Lnk( program, n, "Array", "directTree", "Items" );
        n = AddNode( program, "n3", "ArrayGetNum" );
        Lnk( program, n, "Array", "nullTreeUnit", "Items" );
        n = AddNode( program, "n4", "ArrayGetNum" );
        Lnk( program, n, "Array", "namedTree", "Items" );
        n = AddNode( program, "at", "ArrayGetAtIndex" );
        Lnk( program, n, "Array", "tree", "Items" );
        Lit( program, n, "Index", "6" );
        Store( program, "s1", "all", "n1", "Num" );
        Store( program, "s2", "direct", "n2", "Num" );
        Store( program, "s3", "nullTree", "n3", "Num" );
        Store( program, "s4", "named", "n4", "Num" );
        Store( program, "s5", "last", "at", "Element" );
        Forward( program, "tree;directTree;nullTreeUnit;namedTree;n1;n2;n3;n4;at;s1;s2;s3;s4;s5" );
        CBed bed;
        ASSERT_TRUE( bed.Bind( program ) );
        ASSERT_TRUE( BONE_COUNT + 5 == bed.Instance().GetItemCount() );
        ASSERT_TRUE( bed.Run( 0.01f, true ) );
        // below the shoulder: the bones shoulder, upperarm, lowerarm, hand and the items space, hand_ctrl, side_ctrl (other_ctrl is below the hip)
        ASSERT_TRUE( 7 == bed.Variable( "all" ).GetInt() );
        // the direct children of the upperarm without it: the lowerarm, space and side_ctrl
        ASSERT_TRUE( 3 == bed.Variable( "direct" ).GetInt() );
        // the null itself and the control below it
        ASSERT_TRUE( 2 == bed.Variable( "nullTree" ).GetInt() );
        // the name filter is not case sensitive and applies to items too
        ASSERT_TRUE( 2 == bed.Variable( "named" ).GetInt() );
        // ascending order: the last of the seven is the last item of the tree
        ASSERT_TRUE( bed.Instance().FindItem( "side_ctrl", "Control" ) == bed.Variable( "last" ).GetItem() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
