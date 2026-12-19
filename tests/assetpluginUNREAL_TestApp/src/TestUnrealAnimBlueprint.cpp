/*
 *  assetpluginUNREAL_TestApp: Tests of the AnimBlueprint reader and converter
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "assetpluginUNREAL_UnrealVersions.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealCustomVersion.h"
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#include "assetpluginUNREAL_CUnrealAnimBlueprintReader.h"
#include "assetpluginUNREAL_CUnrealAnimBlueprintConverter.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "gucefANIMATION_CAnimationGraphDefinition.h"

#include "TestUnrealWriter.h"
#include "TestUnrealSupport.h"
#include "TestUnrealBlendSpace.h"

#include "TestUnrealAnimBlueprint.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

static CTestType T( const char* name ) { return CTestType( name ); }
static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

/*-------------------------------------------------------------------------*/

/** The pins of one node in the form the package stores them */
class CTestPinSet
{
    public:

    struct SLink
    {
        Int32 node;         /**< export index of the node of the other pin */
        Int32 pin;          /**< position of the other pin in its node */
    };

    struct SPin
    {
        CORE::CString name;
        UInt8 direction;    /**< 0 input, 1 output */
        CORE::CString category;
        CORE::CString defaultValue;
        GUCEF::vector< SLink > links;
    };

    GUCEF::vector< SPin > pins;

    Int32 Add( const char* name, UInt8 direction, const char* category = "struct", const char* defaultValue = "" )
    {
        SPin pin;
        pin.name = name;
        pin.direction = direction;
        pin.category = category;
        pin.defaultValue = defaultValue;
        pins.push_back( pin );
        return (Int32) pins.size() - 1;
    }
};

static CUnrealGuid
PinId( Int32 nodeExport, Int32 pin )
{
    return CUnrealGuid( (UInt32) nodeExport + 1, (UInt32) pin + 1, 0x50494E, 0 );
}

static void
WriteText( CTestByteWriter& out, const char* text )
{
    // a text without history: flags, history -1, a culture invariant string
    out.U32( 0 );
    out.U8( 0xFF );
    out.Bool32( text != GUCEF_NULL && 0 != text[ 0 ] );
    if ( text != GUCEF_NULL && 0 != text[ 0 ] )
        out.Str( text );
}

/** A text with the history of a named format: the format and one argument that is a text */
static void
WriteFormatText( CTestByteWriter& out )
{
    out.U32( 0 );
    out.U8( 1 );
    WriteText( out, "Blend {Axis}" );
    out.I32( 1 );
    out.Str( "Axis" );
    out.U8( 4 );
    WriteText( out, "Y" );
}

static void
WritePinRef( CTestByteWriter& out, Int32 nodeExport, Int32 pin )
{
    out.Bool32( false );
    out.I32( nodeExport + 1 );
    out.Guid( PinId( nodeExport, pin ) );
}

/** Writes the pin array of a node as the packages of BlueprintsObjectVersion 4 and later store it */
static void
WritePins( CTestByteWriter& out, CTestNames& names, bool sourceIndex, bool singleFlag, Int32 poseLinkObject, Int32 nodeExport, const CTestPinSet& set )
{
    out.I32( (Int32) set.pins.size() );
    for ( size_t p=0; p<set.pins.size(); ++p )
    {
        const CTestPinSet::SPin& pin = set.pins[ p ];
        WritePinRef( out, nodeExport, (Int32) p );
        out.I32( nodeExport + 1 );
        out.Guid( PinId( nodeExport, (Int32) p ) );
        names.WriteName( out, pin.name );
        if ( "Y" == pin.name )
            WriteFormatText( out );
        else
            WriteText( out, "" );
        if ( sourceIndex )
            out.I32( 0 );
        out.Str( "" );
        out.U8( pin.direction );
        names.WriteName( out, pin.category );
        names.WriteName( out, "None" );
        out.I32( "struct" == pin.category ? poseLinkObject : 0 );
        out.U8( 0 );
        out.Bool32( false );
        out.Bool32( false );
        out.I32( 0 );
        names.WriteName( out, "None" );
        out.Guid( CUnrealGuid() );
        out.Bool32( false );
        out.Bool32( false );
        if ( singleFlag )
            out.Bool32( false );
        out.Str( pin.defaultValue );
        out.Str( "" );
        out.I32( 0 );
        WriteText( out, "" );
        out.I32( (Int32) pin.links.size() );
        for ( size_t l=0; l<pin.links.size(); ++l )
            WritePinRef( out, pin.links[ l ].node, pin.links[ l ].pin );
        out.I32( 0 );
        out.Bool32( true );
        out.Bool32( true );
        out.Guid( CUnrealGuid() );
        out.U32( 0 );
    }
}

/*-------------------------------------------------------------------------*/

/** The export indices of the objects of the test AnimBlueprint; the package index of an export is its index plus one */
enum ETestExport
{
    E_ABP = 0, E_CDO, E_CLASS, E_ANIMGRAPH, E_ROOT, E_SM, E_SMGRAPH, E_ENTRY, E_IDLE, E_MOVE, E_T1, E_T2, E_T3,
    E_IDLEGRAPH, E_IDLERESULT, E_SEQ, E_MOVEGRAPH, E_MOVERESULT, E_BS, E_GETSPEED_MOVE,
    E_T1GRAPH, E_T1RESULT, E_GREATER, E_GETSPEED_T1, E_T2GRAPH, E_T2RESULT, E_LESSEQ, E_GETSPEED_T2, E_T3GRAPH, E_T3RESULT,
    E_EVENTGRAPH, E_SETSPEED, E_ALIAS, E_COUNT
};

/** The node that is passed through, in the form that has it (that form has no alias: the exports share the slot) */
static const Int32 E_RIG = E_ALIAS;

static Int32 Ref( Int32 exportIndex ) { return exportIndex + 1; }

struct SAbpForm
{
    bool alias;                 /**< a global alias state that aliases Idle */
    UInt32 bakedMachines;       /**< the number of machines the compiled class holds */
    bool pinsInPackage;         /**< BlueprintsObjectVersion 4: the pins follow the properties */
    bool castRule;              /**< the rule of the first transition is a cast node */
    bool controlRig;            /**< a Control Rig node between the root and the state machine (the form has no alias) */
};

class CTestAbpBuilder
{
    public:

    CTestPackageWriter writer;
    SAbpForm form;
    CTestPinSet pins[ E_COUNT ];
    Int32 classImports[ 24 ];
    CORE::CString classNames[ 24 ];
    UInt32 classCount;
    Int32 scriptPackage;
    Int32 skeletonObject;
    Int32 idleSequence;
    Int32 blendSpace;
    Int32 poseLink;

    CTestAbpBuilder( Int32 ue4, Int32 ue5, const SAbpForm& abpForm )
        : writer( -8, ue4, ue5 )
        , form( abpForm )
        , classCount( 0 )
    {
        writer.packageName = "/Game/A/ABP_Locomotion";
        if ( form.pinsInPackage )
        {
            writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::BlueprintsObjectVersion(), 4 ) );
            writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::Ue5MainStreamObjectVersion(), 50 ) );
            writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::Ue5ReleaseStreamObjectVersion(), 36 ) );
        }
        scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/AnimGraph" );
        const Int32 enginePackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
        poseLink = writer.AddImport( "/Script/CoreUObject", "ScriptStruct", enginePackage, "PoseLink" );
        const Int32 skeletonPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/A/SK_Test" );
        skeletonObject = writer.AddImport( "/Script/Engine", "Skeleton", skeletonPackage, "SK_Test" );
        const Int32 idlePackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/A/Idle" );
        idleSequence = writer.AddImport( "/Script/Engine", "AnimSequence", idlePackage, "Idle" );
        const Int32 blendPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/A/BS_Move" );
        blendSpace = writer.AddImport( "/Script/Engine", "BlendSpace1D", blendPackage, "BS_Move" );
    }

    Int32 Class( const char* name )
    {
        for ( UInt32 c=0; c<classCount; ++c )
            if ( classNames[ c ] == name )
                return classImports[ c ];
        classNames[ classCount ] = name;
        classImports[ classCount ] = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, name );
        return classImports[ classCount++ ];
    }

    void Link( Int32 nodeA, Int32 pinA, Int32 nodeB, Int32 pinB )
    {
        CTestPinSet::SLink toB = { nodeB, pinB };
        CTestPinSet::SLink toA = { nodeA, pinA };
        pins[ nodeA ].pins[ pinA ].links.push_back( toB );
        pins[ nodeB ].pins[ pinB ].links.push_back( toA );
    }

    /** Ends the properties of a node, then writes the object guid flag and the pins */
    void FinishNode( CTestPropertyWriter& p, CTestByteWriter& body, Int32 nodeExport )
    {
        p.None();
        body.Bool32( false );
        if ( form.pinsInPackage )
            WritePins( body, writer.names, true, true, poseLink, nodeExport, pins[ nodeExport ] );
    }

    void NodeList( CTestPropertyWriter& p, CTestByteWriter& body, const char* name, const Int32* exports, UInt32 count )
    {
        CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( (Int32) count );
        for ( UInt32 e=0; e<count; ++e )
            body.I32( Ref( exports[ e ] ) );
        p.End( o );
    }

    void ObjectRef( CTestPropertyWriter& p, CTestByteWriter& body, const char* name, Int32 packageIndex )
    {
        CTestPropertyWriter::SOpen o = p.Begin( name, T( "ObjectProperty" ) );
        body.I32( packageIndex );
        p.End( o );
    }

    /** A node export with the properties 'extra' wrote */
    void AddGraph( const char* className, const char* name, const Int32* nodes, UInt32 count, Int32 resultNode )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        NodeList( p, body, "Nodes", nodes, count );
        if ( resultNode >= 0 )
            ObjectRef( p, body, "MyResultNode", Ref( resultNode ) );
        p.None();
        body.Bool32( false );
        writer.AddExport( Class( className ), 0, name, body );
    }

    void AddSimpleNode( Int32 exportIndex, const char* className, const char* name )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        FinishNode( p, body, exportIndex );
        writer.AddExport( Class( className ), 0, name, body );
    }

    void AddVariableGet( Int32 exportIndex, const char* variable )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "VariableReference", StructType( "MemberReference" ) );
        CTestPropertyWriter::SOpen m = p.Begin( "MemberName", T( "NameProperty" ) );
        writer.names.WriteName( body, variable );
        p.End( m );
        p.None();
        p.End( o );
        FinishNode( p, body, exportIndex );
        writer.AddExport( Class( "K2Node_VariableGet" ), 0, "K2Node_VariableGet", body );
    }

    void AddCallFunction( Int32 exportIndex, const char* className, const char* function, const char* name )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( GUCEF_NULL != function )
        {
            CTestPropertyWriter::SOpen o = p.Begin( "FunctionReference", StructType( "MemberReference" ) );
            CTestPropertyWriter::SOpen m = p.Begin( "MemberName", T( "NameProperty" ) );
            writer.names.WriteName( body, function );
            p.End( m );
            p.None();
            p.End( o );
        }
        FinishNode( p, body, exportIndex );
        writer.AddExport( Class( className ), 0, name, body );
    }

    void AddTransition( Int32 exportIndex, const char* name, Int32 boundGraph, double crossfade, bool automatic )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        ObjectRef( p, body, "BoundGraph", Ref( boundGraph ) );
        CTestPropertyWriter::SOpen o = p.Begin( "CrossfadeDuration", T( "FloatProperty" ) );
        body.F32( (Float32) crossfade );
        p.End( o );
        if ( automatic )
        {
            o = p.Begin( "bAutomaticRuleBasedOnSequencePlayerInState", T( "BoolProperty" ), true );
            p.End( o );
        }
        FinishNode( p, body, exportIndex );
        writer.AddExport( Class( "AnimStateTransitionNode" ), 0, name, body );
    }

    void AddState( Int32 exportIndex, const char* name, Int32 boundGraph )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        ObjectRef( p, body, "BoundGraph", Ref( boundGraph ) );
        FinishNode( p, body, exportIndex );
        writer.AddExport( Class( "AnimStateNode" ), 0, name, body );
    }

    void Build( GUCEF::vector< UInt8 >& bytes )
    {
        for ( UInt32 e=0; e<E_COUNT; ++e )
            pins[ e ] = CTestPinSet();

        // the pins and their wires
        pins[ E_ROOT ].Add( "Result", 0 );
        pins[ E_SM ].Add( "Pose", 1 );
        if ( form.controlRig )
        {
            pins[ E_RIG ].Add( "Source", 0 );
            pins[ E_RIG ].Add( "Pose", 1 );
            Link( E_ROOT, 0, E_RIG, 1 );
            Link( E_RIG, 0, E_SM, 0 );
        }
        else
            Link( E_ROOT, 0, E_SM, 0 );
        pins[ E_ENTRY ].Add( "Entry", 1 );
        pins[ E_IDLE ].Add( "In", 0, "exec" );
        pins[ E_IDLE ].Add( "Out", 1, "exec" );
        pins[ E_MOVE ].Add( "In", 0, "exec" );
        pins[ E_MOVE ].Add( "Out", 1, "exec" );
        Link( E_ENTRY, 0, E_IDLE, 0 );
        const Int32 transitions[ 3 ] = { E_T1, E_T2, E_T3 };
        const Int32 fromStates[ 3 ] = { E_IDLE, E_MOVE, E_IDLE };
        const Int32 toStates[ 3 ] = { E_MOVE, E_IDLE, E_MOVE };
        for ( UInt32 t=0; t<3; ++t )
        {
            pins[ transitions[ t ] ].Add( "In", 0, "exec" );
            pins[ transitions[ t ] ].Add( "Out", 1, "exec" );
            Link( transitions[ t ], 0, fromStates[ t ], 1 );
            Link( transitions[ t ], 1, toStates[ t ], 0 );
        }
        pins[ E_IDLERESULT ].Add( "Result", 0 );
        pins[ E_SEQ ].Add( "Pose", 1 );
        Link( E_IDLERESULT, 0, E_SEQ, 0 );
        pins[ E_MOVERESULT ].Add( "Result", 0 );
        pins[ E_BS ].Add( "X", 0, "real" );
        pins[ E_BS ].Add( "Y", 0, "real" );
        pins[ E_BS ].Add( "Pose", 1 );
        pins[ E_GETSPEED_MOVE ].Add( "Speed", 1, "real" );
        Link( E_MOVERESULT, 0, E_BS, 2 );
        Link( E_BS, 0, E_GETSPEED_MOVE, 0 );
        pins[ E_T1RESULT ].Add( "bCanEnterTransition", 0, "bool" );
        pins[ E_GREATER ].Add( "A", 0, "real" );
        pins[ E_GREATER ].Add( "B", 0, "real", "10.0" );
        pins[ E_GREATER ].Add( "ReturnValue", 1, "bool" );
        pins[ E_GETSPEED_T1 ].Add( "Speed", 1, "real" );
        Link( E_T1RESULT, 0, E_GREATER, 2 );
        Link( E_GREATER, 0, E_GETSPEED_T1, 0 );
        pins[ E_T2RESULT ].Add( "bCanEnterTransition", 0, "bool" );
        pins[ E_LESSEQ ].Add( "A", 0, "real" );
        pins[ E_LESSEQ ].Add( "B", 0, "real", "10.0" );
        pins[ E_LESSEQ ].Add( "ReturnValue", 1, "bool" );
        pins[ E_GETSPEED_T2 ].Add( "Speed", 1, "real" );
        Link( E_T2RESULT, 0, E_LESSEQ, 2 );
        Link( E_LESSEQ, 0, E_GETSPEED_T2, 0 );
        pins[ E_T3RESULT ].Add( "bCanEnterTransition", 0, "bool" );
        pins[ E_SETSPEED ].Add( "Speed", 0, "real" );
        if ( form.alias )
        {
            pins[ E_ALIAS ].Add( "In", 0, "exec" );
            pins[ E_ALIAS ].Add( "Out", 1, "exec" );
        }

        // 0: the AnimBlueprint
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            ObjectRef( p, body, "TargetSkeleton", skeletonObject );
            CTestPropertyWriter::SOpen o = p.Begin( "NewVariables", T( "ArrayProperty", StructType( "BPVariableDescription" ) ) );
            body.I32( 2 );
            CTestPropertyWriter::SOpen inner;
            if ( !p.IsNewLayout() )
                inner = p.BeginInnerStructTag( "NewVariables", "BPVariableDescription" );
            static const char* const variableNames[ 2 ] = { "Speed", "bIsFalling" };
            static const char* const variableTypes[ 2 ] = { "real", "bool" };
            for ( UInt32 v=0; v<2; ++v )
            {
                CTestPropertyWriter::SOpen n = p.Begin( "VarName", T( "NameProperty" ) );
                writer.names.WriteName( body, variableNames[ v ] );
                p.End( n );
                // the type of a variable is in its binary form: category, sub category, object, container, then the flags and the member reference
                n = p.Begin( "VarType", StructType( "EdGraphPinType" ), false, 0, p.IsNewLayout() );
                writer.names.WriteName( body, variableTypes[ v ] );
                writer.names.WriteName( body, 0 == v ? "double" : "None" );
                body.I32( 0 == v ? skeletonObject : 0 );
                body.U8( 0 );
                body.Bool32( false );
                body.Bool32( false );
                body.I32( 0 );
                writer.names.WriteName( body, "None" );
                body.Guid( CUnrealGuid() );
                body.Bool32( false );
                body.Bool32( false );
                body.Bool32( false );
                p.End( n );
                if ( 1 == v )
                {
                    n = p.Begin( "DefaultValue", T( "StrProperty" ) );
                    body.Str( "true" );
                    p.End( n );
                }
                p.None();
            }
            if ( !p.IsNewLayout() )
                p.End( inner );
            p.End( o );
            const Int32 functionGraphs[ 1 ] = { E_ANIMGRAPH };
            NodeList( p, body, "FunctionGraphs", functionGraphs, 1 );
            const Int32 eventGraphs[ 1 ] = { E_EVENTGRAPH };
            NodeList( p, body, "UbergraphPages", eventGraphs, 1 );
            p.None();
            body.Bool32( false );
            writer.AddExport( Class( "AnimBlueprint" ), 0, "ABP_Locomotion", body );
        }
        // 1: the class default object: the variable that differs from the default of its type
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen o = p.Begin( "bIsFalling", T( "BoolProperty" ), true );
            p.End( o );
            p.None();
            body.Bool32( false );
            writer.AddExport( Class( "AnimBlueprintGeneratedClass" ), 0, "Default__ABP_Locomotion_C", body );
        }
        // 2: the generated class with its compiled state machines
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen o = p.Begin( "BakedStateMachines", T( "ArrayProperty", StructType( "BakedAnimationStateMachine" ) ) );
            body.I32( (Int32) form.bakedMachines );
            CTestPropertyWriter::SOpen inner;
            if ( !p.IsNewLayout() )
                inner = p.BeginInnerStructTag( "BakedStateMachines", "BakedAnimationStateMachine" );
            for ( UInt32 m=0; m<form.bakedMachines; ++m )
            {
                CTestPropertyWriter::SOpen s = p.Begin( "States", T( "ArrayProperty", StructType( "BakedAnimationState" ) ) );
                body.I32( 2 );
                CTestPropertyWriter::SOpen innerStates;
                if ( !p.IsNewLayout() )
                    innerStates = p.BeginInnerStructTag( "States", "BakedAnimationState" );
                for ( UInt32 st=0; st<2; ++st )
                {
                    CTestPropertyWriter::SOpen n = p.Begin( "StateName", T( "NameProperty" ) );
                    writer.names.WriteName( body, 0 == st ? "Idle" : "Move" );
                    p.End( n );
                    p.None();
                }
                if ( !p.IsNewLayout() )
                    p.End( innerStates );
                p.End( s );
                p.None();
            }
            if ( !p.IsNewLayout() )
                p.End( inner );
            p.End( o );
            p.None();
            body.Bool32( false );
            writer.AddExport( Class( "AnimBlueprintGeneratedClass" ), 0, "ABP_Locomotion_C", body );
        }
        // 3: the AnimGraph, 4: its root, 5: the state machine node
        {
            const Int32 nodes[ 3 ] = { E_ROOT, E_SM, E_RIG };
            AddGraph( "AnimationGraph", "AnimGraph", nodes, form.controlRig ? 3 : 2, -1 );
        }
        AddSimpleNode( E_ROOT, "AnimGraphNode_Root", "AnimGraphNode_Root" );
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            ObjectRef( p, body, "EditorStateMachineGraph", Ref( E_SMGRAPH ) );
            FinishNode( p, body, E_SM );
            writer.AddExport( Class( "AnimGraphNode_StateMachine" ), 0, "AnimGraphNode_StateMachine", body );
        }
        // 6: the state machine graph
        {
            GUCEF::vector< Int32 > nodes;
            nodes.push_back( E_ENTRY ); nodes.push_back( E_IDLE ); nodes.push_back( E_MOVE );
            nodes.push_back( E_T1 ); nodes.push_back( E_T2 ); nodes.push_back( E_T3 );
            if ( form.alias )
                nodes.push_back( E_ALIAS );
            AddGraph( "AnimationStateMachineGraph", "Locomotion", &nodes[ 0 ], (UInt32) nodes.size(), -1 );
        }
        AddSimpleNode( E_ENTRY, "AnimStateEntryNode", "AnimStateEntryNode" );
        AddState( E_IDLE, "AnimStateNode_Idle", E_IDLEGRAPH );
        AddState( E_MOVE, "AnimStateNode_Move", E_MOVEGRAPH );
        AddTransition( E_T1, "AnimStateTransitionNode_1", E_T1GRAPH, 0.25, false );
        AddTransition( E_T2, "AnimStateTransitionNode_2", E_T2GRAPH, 0.2, false );
        AddTransition( E_T3, "AnimStateTransitionNode_3", E_T3GRAPH, 0.2, true );
        // 13..15: the Idle state graph
        {
            const Int32 nodes[ 2 ] = { E_IDLERESULT, E_SEQ };
            AddGraph( "AnimationStateGraph", "Idle", nodes, 2, E_IDLERESULT );
        }
        AddSimpleNode( E_IDLERESULT, "AnimGraphNode_StateResult", "AnimGraphNode_StateResult" );
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen o = p.Begin( "Node", StructType( "AnimNode_SequencePlayer" ) );
            ObjectRef( p, body, "Sequence", idleSequence );
            p.None();
            p.End( o );
            FinishNode( p, body, E_SEQ );
            writer.AddExport( Class( "AnimGraphNode_SequencePlayer" ), 0, "AnimGraphNode_SequencePlayer", body );
        }
        // 16..19: the Move state graph
        {
            const Int32 nodes[ 3 ] = { E_MOVERESULT, E_BS, E_GETSPEED_MOVE };
            AddGraph( "AnimationStateGraph", "Move", nodes, 3, E_MOVERESULT );
        }
        AddSimpleNode( E_MOVERESULT, "AnimGraphNode_StateResult", "AnimGraphNode_StateResult" );
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen o = p.Begin( "Node", StructType( "AnimNode_BlendSpacePlayer" ) );
            ObjectRef( p, body, "BlendSpace", blendSpace );
            p.None();
            p.End( o );
            FinishNode( p, body, E_BS );
            writer.AddExport( Class( "AnimGraphNode_BlendSpacePlayer" ), 0, "AnimGraphNode_BlendSpacePlayer", body );
        }
        AddVariableGet( E_GETSPEED_MOVE, "Speed" );
        // 20..23: the rule of the first transition
        {
            const Int32 nodes[ 3 ] = { E_T1RESULT, E_GREATER, E_GETSPEED_T1 };
            AddGraph( "AnimationTransitionGraph", "Rule1", nodes, 3, E_T1RESULT );
        }
        AddSimpleNode( E_T1RESULT, "AnimGraphNode_TransitionResult", "AnimGraphNode_TransitionResult" );
        AddCallFunction( E_GREATER, form.castRule ? "K2Node_DynamicCast" : "K2Node_CallFunction", form.castRule ? GUCEF_NULL : "Greater_DoubleDouble", "K2Node_CallFunction_Greater" );
        AddVariableGet( E_GETSPEED_T1, "Speed" );
        // 24..27: the rule of the second transition
        {
            const Int32 nodes[ 3 ] = { E_T2RESULT, E_LESSEQ, E_GETSPEED_T2 };
            AddGraph( "AnimationTransitionGraph", "Rule2", nodes, 3, E_T2RESULT );
        }
        AddSimpleNode( E_T2RESULT, "AnimGraphNode_TransitionResult", "AnimGraphNode_TransitionResult" );
        AddCallFunction( E_LESSEQ, "K2Node_CallFunction", "LessEqual_DoubleDouble", "K2Node_CallFunction_LessEqual" );
        AddVariableGet( E_GETSPEED_T2, "Speed" );
        // 28, 29: the automatic rule of the third transition
        {
            const Int32 nodes[ 1 ] = { E_T3RESULT };
            AddGraph( "AnimationTransitionGraph", "Rule3", nodes, 1, E_T3RESULT );
        }
        AddSimpleNode( E_T3RESULT, "AnimGraphNode_TransitionResult", "AnimGraphNode_TransitionResult" );
        // 30, 31: the event graph that writes Speed
        {
            const Int32 nodes[ 1 ] = { E_SETSPEED };
            AddGraph( "EdGraph", "EventGraph", nodes, 1, -1 );
        }
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen o = p.Begin( "VariableReference", StructType( "MemberReference" ) );
            CTestPropertyWriter::SOpen m = p.Begin( "MemberName", T( "NameProperty" ) );
            writer.names.WriteName( body, "Speed" );
            p.End( m );
            p.None();
            p.End( o );
            FinishNode( p, body, E_SETSPEED );
            writer.AddExport( Class( "K2Node_VariableSet" ), 0, "K2Node_VariableSet", body );
        }
        if ( form.controlRig )
            AddSimpleNode( E_RIG, "AnimGraphNode_ControlRig", "AnimGraphNode_ControlRig" );
        // 32: a global alias of Idle, when asked for; it is an export of the package only in that form
        if ( form.alias )
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen o = p.Begin( "StateAliasName", T( "NameProperty" ) );
            writer.names.WriteName( body, "AnyToIdle" );
            p.End( o );
            o = p.Begin( "bGlobalAlias", T( "BoolProperty" ), true );
            p.End( o );
            o = p.Begin( "AliasedStateNodes", T( "SetProperty", T( "ObjectProperty" ) ) );
            body.I32( 0 );
            body.I32( 1 );
            body.I32( Ref( E_IDLE ) );
            p.End( o );
            FinishNode( p, body, E_ALIAS );
            writer.AddExport( Class( "AnimStateAliasNode" ), 0, "AnimStateAliasNode", body );
        }
        writer.Build( bytes );
    }
};

/*-------------------------------------------------------------------------*/

static const CUnrealAnimBlueprint::SStateMachine*
OnlyMachine( const CUnrealAnimBlueprint& blueprint )
{
    return 1 == blueprint.machines.size() ? &blueprint.machines[ 0 ] : GUCEF_NULL;
}

static bool
HasNote( const CORE::CString::StringVector& notes, const char* part )
{
    for ( size_t n=0; n<notes.size(); ++n )
        if ( notes[ n ].HasSubstr( part ) >= 0 )
            return true;
    return false;
}

/** Reads the form with the reader; false when the package or the read fails */
static bool
ReadForm( Int32 ue5, const SAbpForm& form, CUnrealAnimBlueprint& blueprint, CORE::CString::StringVector& notes )
{
    CTestAbpBuilder builder( 522, ue5, form );
    GUCEF::vector< UInt8 > bytes;
    builder.Build( bytes );
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "abp" ) )
        return false;
    CUnrealAnimBlueprintReader reader;
    const bool ok = reader.Read( package, 0, blueprint );
    notes = reader.GetNotes();
    return ok;
}

/*-------------------------------------------------------------------------*/

static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/** The document of the graph with the clip tokens replaced by their asset paths, validated by the runtime reader */
static bool
ValidateGraph( const CAssetAnimationGraph& graph, CORE::CString& problem )
{
    CORE::CString::StringVector clipPaths;
    for ( size_t c=0; c<graph.clips.size(); ++c )
        clipPaths.push_back( graph.clips[ c ].assetPath + "/" + graph.clips[ c ].animationName + ".gucanim" );
    CORE::CDataNode document;
    if ( !graph.BuildDocument( clipPaths, document, problem ) )
        return false;
    ANIMATION::CAnimationGraphDefinition definition;
    if ( definition.Read( document, problem ) )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The graph " << graph.name << " is not valid: " << problem );
    return false;
}

/** Reads the form and converts it; the blend space and the animations are packages the resolver knows */
static bool
ConvertForm( const SAbpForm& form, UInt32 export0, CAssetScene& scene, CConversionReport& report )
{
    if ( !WriteTestBlendSpaceWorkFile( "BS_Move", "abp/BS_Move.uasset" ) )
        return false;
    CUnrealObjectPathResolver resolver;
    resolver.AddPackage( "/Game/A/BS_Move", WorkVfsPath( "abp/BS_Move.uasset" ) );
    resolver.AddPackage( "/Game/A/Idle", WorkVfsPath( "abp/Idle.uasset" ) );
    resolver.AddPackage( "/Game/A/Walk", WorkVfsPath( "abp/Walk.uasset" ) );
    resolver.AddPackage( "/Game/A/Run", WorkVfsPath( "abp/Run.uasset" ) );
    CTestAbpBuilder builder( 522, 1012, form );
    GUCEF::vector< UInt8 > bytes;
    builder.Build( bytes );
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "abp" ) )
        return false;
    CUnrealAnimBlueprintReader reader;
    CUnrealAnimBlueprint blueprint;
    if ( !reader.Read( package, export0, blueprint ) )
        return false;
    return CUnrealAnimBlueprintConverter::AddToScene( blueprint, package, resolver, scene, report );
}

static const CORE::CDataNode*
FindItem( const CAssetAnimationGraph& graph, const char* id, const char* list, UInt32 index )
{
    const CORE::CDataNode* node = graph.FindNode( id );
    const CORE::CDataNode* items = GUCEF_NULL == node ? GUCEF_NULL : node->FindChild( list );
    if ( GUCEF_NULL == items )
        return GUCEF_NULL;
    const CORE::CDataNode* item = items->GetFirstChild();
    for ( UInt32 i=0; i<index && GUCEF_NULL != item; ++i )
        item = item->GetNext();
    return item;
}

static CORE::CString
Attr( const CORE::CDataNode* node, const char* name )
{
    return GUCEF_NULL == node ? CORE::CString::Empty : node->GetAttributeValue( name ).AsString();
}

static Float32
FloatAttr( const CORE::CDataNode* node, const char* name, Float32 defaultValue )
{
    return GUCEF_NULL == node ? defaultValue : node->GetAttributeValue( name ).AsFloat32( defaultValue );
}

/** A hand built AnimGraph of pose nodes for the converter: the nodes are named by their class */
class CPoseFixture
{
    public:

    CUnrealAnimBlueprint blueprint;

    CPoseFixture( void )
        : blueprint()
    {
        blueprint.name = "ABP_Poses";
        blueprint.rootNode = AddNode( "AnimGraphNode_Root" );
        AddPin( blueprint.rootNode, "Result", false, "struct", "" );
    }

    Int32 AddNode( const char* className )
    {
        const Int32 index = (Int32) blueprint.nodes.size();
        CUnrealAnimBlueprint::SPoseNode node;
        node.className = className;
        node.exportIndex = 1000 + index;
        blueprint.nodes[ index ] = node;
        return index;
    }

    void AddPin( Int32 node, const char* name, bool output, const char* category, const char* defaultValue )
    {
        CUnrealEdGraphPin pin;
        pin.name = name;
        pin.direction = output ? CUnrealEdGraphPin::DIRECTION_OUTPUT : CUnrealEdGraphPin::DIRECTION_INPUT;
        pin.category = category;
        if ( CORE::CString( "struct" ) == category )
            pin.subCategoryObject = "/Script/Engine.PoseLink";
        pin.defaultValue = defaultValue;
        blueprint.nodes[ node ].pins.push_back( pin );
    }

    /** Wires the first output pin of 'from' to the input pin 'inName' of 'to' */
    void Link( Int32 from, Int32 to, const char* inName )
    {
        CUnrealAnimBlueprint::SPoseNode& source = blueprint.nodes[ from ];
        CUnrealAnimBlueprint::SPoseNode& target = blueprint.nodes[ to ];
        for ( size_t o=0; o<source.pins.size(); ++o )
        {
            if ( CUnrealEdGraphPin::DIRECTION_OUTPUT != source.pins[ o ].direction )
                continue;
            for ( size_t i=0; i<target.pins.size(); ++i )
            {
                if ( CUnrealEdGraphPin::DIRECTION_INPUT != target.pins[ i ].direction || target.pins[ i ].name != inName )
                    continue;
                CUnrealEdGraphPinRef toTarget;
                toTarget.owningNode = to + 1;
                source.pins[ o ].linkedTo.push_back( toTarget );
                CUnrealEdGraphPinRef toSource;
                toSource.owningNode = from + 1;
                target.pins[ i ].linkedTo.push_back( toSource );
                return;
            }
        }
    }

    Int32 Sequence( const char* path )
    {
        const Int32 node = AddNode( "AnimGraphNode_SequencePlayer" );
        blueprint.nodes[ node ].node.AddChild( "Node" )->AddChild( "Sequence" )->SetValue( path );
        AddPin( node, "Pose", true, "struct", "" );
        return node;
    }

    /** A node with the pose inputs 'inputs' (a null-terminated list of pin names) and one pose output */
    Int32 PoseNode( const char* className, const char* const* inputs )
    {
        const Int32 node = AddNode( className );
        for ( ; GUCEF_NULL != *inputs; ++inputs )
            AddPin( node, *inputs, false, "struct", "" );
        AddPin( node, "Pose", true, "struct", "" );
        return node;
    }

    Int32 Variable( const char* name, const char* category )
    {
        CUnrealAnimBlueprint::SVariable variable;
        variable.name = name;
        variable.category = category;
        blueprint.variables.push_back( variable );
        const Int32 node = AddNode( "K2Node_VariableGet" );
        blueprint.nodes[ node ].node.AddChild( "VariableReference" )->AddChild( "MemberName" )->SetValue( name );
        AddPin( node, name, true, category, "" );
        return node;
    }

    bool Convert( CAssetScene& scene, CConversionReport& report )
    {
        CUnrealObjectPathResolver resolver;
        CUnrealPackage package;
        return CUnrealAnimBlueprintConverter::AddToScene( blueprint, package, resolver, scene, report );
    }
};

/*-------------------------------------------------------------------------*/

void
PerformUnrealAnimBlueprintTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.AnimBlueprint" );

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint: the reader takes the state machine, its states and transitions with their properties" )
    try
    {
        const SAbpForm form = { false, 1, true, false, false };
        CUnrealAnimBlueprint blueprint;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadForm( 1012, form, blueprint, notes ) );
        ASSERT_TRUE( "ABP_Locomotion" == blueprint.name && "/Game/A/SK_Test.SK_Test" == blueprint.skeletonPath );
        const CUnrealAnimBlueprint::SStateMachine* machine = OnlyMachine( blueprint );
        ASSERT_TRUE( GUCEF_NULL != machine && "Locomotion" == machine->name && E_SMGRAPH == machine->exportIndex );
        ASSERT_TRUE( 2 == machine->states.size() && "Idle" == machine->states[ 0 ].name && "Move" == machine->states[ 1 ].name );
        ASSERT_TRUE( 0 == machine->entryState && E_IDLERESULT == machine->states[ 0 ].resultNode && E_MOVERESULT == machine->states[ 1 ].resultNode );
        ASSERT_TRUE( !machine->states[ 0 ].conduit && !machine->states[ 0 ].alias );
        ASSERT_TRUE( 3 == machine->transitions.size() );
        const CUnrealAnimBlueprint::STransition& t1 = machine->transitions[ 0 ];
        const CUnrealAnimBlueprint::STransition& t2 = machine->transitions[ 1 ];
        const CUnrealAnimBlueprint::STransition& t3 = machine->transitions[ 2 ];
        ASSERT_TRUE( 0 == t1.fromState && 1 == t1.toState && fabs( t1.crossfade - 0.25 ) < 1e-6 && !t1.automaticRule && E_T1RESULT == t1.ruleResultNode );
        ASSERT_TRUE( 1 == t2.fromState && 0 == t2.toState && fabs( t2.crossfade - 0.2 ) < 1e-6 && E_T2RESULT == t2.ruleResultNode );
        ASSERT_TRUE( 0 == t3.fromState && 1 == t3.toState && t3.automaticRule && 1 == t3.priority );
        ASSERT_TRUE( "TLT_StandardBlend" == t3.logicType && "HermiteCubic" == t3.blendMode && fabs( t3.automaticRuleTime + 1.0 ) < 1e-6 );
        ASSERT_TRUE( !HasNote( notes, "cannot be read" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint: the node map holds the pose nodes and the nodes of the rule graphs with their wired pins" )
    try
    {
        const SAbpForm form = { false, 1, true, false, false };
        CUnrealAnimBlueprint blueprint;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadForm( 1012, form, blueprint, notes ) );
        ASSERT_TRUE( E_ROOT == blueprint.rootNode );
        CUnrealAnimBlueprint::TNodeMap::const_iterator seq = blueprint.nodes.find( E_SEQ );
        ASSERT_TRUE( seq != blueprint.nodes.end() && "AnimGraphNode_SequencePlayer" == seq->second.className );
        ASSERT_TRUE( "/Game/A/Idle.Idle" == CUnrealObjectProperties( seq->second.node ).GetString( "Node/Sequence" ) );
        CUnrealAnimBlueprint::TNodeMap::const_iterator bs = blueprint.nodes.find( E_BS );
        ASSERT_TRUE( bs != blueprint.nodes.end() && 3 == bs->second.pins.size() && "X" == bs->second.pins[ 0 ].name && 1 == bs->second.pins[ 0 ].linkedTo.size() );
        ASSERT_TRUE( E_GETSPEED_MOVE + 1 == bs->second.pins[ 0 ].linkedTo[ 0 ].owningNode );
        // the pin with a text of the format history is read to its end
        ASSERT_TRUE( "Y" == bs->second.pins[ 1 ].name && "Blend {Axis}" == bs->second.pins[ 1 ].friendlyName && "Pose" == bs->second.pins[ 2 ].name );
        CUnrealAnimBlueprint::TNodeMap::const_iterator get = blueprint.nodes.find( E_GETSPEED_T1 );
        CUnrealAnimBlueprint::TNodeMap::const_iterator greater = blueprint.nodes.find( E_GREATER );
        ASSERT_TRUE( get != blueprint.nodes.end() && greater != blueprint.nodes.end() && "K2Node_VariableGet" == get->second.className );
        ASSERT_TRUE( 1 == get->second.pins.size() && "Speed" == get->second.pins[ 0 ].name && 1 == get->second.pins[ 0 ].linkedTo.size() );
        ASSERT_TRUE( E_GREATER + 1 == get->second.pins[ 0 ].linkedTo[ 0 ].owningNode && greater->second.pins[ 0 ].id == get->second.pins[ 0 ].linkedTo[ 0 ].pinId );
        ASSERT_TRUE( 3 == greater->second.pins.size() && "10.0" == greater->second.pins[ 1 ].defaultValue && "real" == greater->second.pins[ 0 ].category );
        ASSERT_TRUE( "Speed" == CUnrealObjectProperties( get->second.node ).GetString( "VariableReference/MemberName" ) );
        ASSERT_TRUE( blueprint.nodes.find( E_T3RESULT ) != blueprint.nodes.end() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint: variables with the values of the class default object, and the variables the event graph writes" )
    try
    {
        const SAbpForm form = { false, 1, true, false, false };
        CUnrealAnimBlueprint blueprint;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadForm( 1012, form, blueprint, notes ) );
        ASSERT_TRUE( 2 == blueprint.variables.size() );
        ASSERT_TRUE( "Speed" == blueprint.variables[ 0 ].name && "real" == blueprint.variables[ 0 ].category && "double" == blueprint.variables[ 0 ].subCategory && !blueprint.variables[ 0 ].hasCdoValue );
        ASSERT_TRUE( "/Game/A/SK_Test.SK_Test" == blueprint.variables[ 0 ].subCategoryObject && blueprint.variables[ 1 ].subCategoryObject.IsNULLOrEmpty() );
        ASSERT_TRUE( "bIsFalling" == blueprint.variables[ 1 ].name && "bool" == blueprint.variables[ 1 ].category && "true" == blueprint.variables[ 1 ].defaultText );
        ASSERT_TRUE( blueprint.variables[ 1 ].hasCdoValue && blueprint.variables[ 1 ].cdoValue.GetValue().AsBool( false ) );
        ASSERT_TRUE( 1 == blueprint.variablesWrittenByLogic.size() && "Speed" == blueprint.variablesWrittenByLogic[ 0 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint: the compiled state machines agree with the editor graph, and a difference is reported" )
    try
    {
        const SAbpForm same = { false, 1, true, false, false };
        CUnrealAnimBlueprint blueprint;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadForm( 1012, same, blueprint, notes ) );
        ASSERT_TRUE( 1 == blueprint.baked.GetNrOfDirectChildNodes() && notes.empty() );
        const SAbpForm other = { false, 2, true, false, false };
        ASSERT_TRUE( ReadForm( 1012, other, blueprint, notes ) );
        ASSERT_TRUE( 1 == blueprint.machines.size() && HasNote( notes, "1 state machines, the compiled class 2" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint: an alias state lists the states it aliases and is not counted against the compiled states" )
    try
    {
        const SAbpForm form = { true, 1, true, false, false };
        CUnrealAnimBlueprint blueprint;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadForm( 1012, form, blueprint, notes ) );
        const CUnrealAnimBlueprint::SStateMachine* machine = OnlyMachine( blueprint );
        ASSERT_TRUE( GUCEF_NULL != machine && 3 == machine->states.size() );
        ASSERT_TRUE( machine->states[ 2 ].alias && machine->states[ 2 ].globalAlias && "AnyToIdle" == machine->states[ 2 ].name );
        ASSERT_TRUE( 1 == machine->states[ 2 ].aliasedStates.size() && 0 == machine->states[ 2 ].aliasedStates[ 0 ] );
        ASSERT_TRUE( 3 == machine->transitions.size() && notes.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint: a package without the pins of its nodes (before BlueprintsObjectVersion 4) still gives the machine" )
    try
    {
        const SAbpForm form = { false, 1, false, false, false };
        CUnrealAnimBlueprint blueprint;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadForm( 1012, form, blueprint, notes ) );
        const CUnrealAnimBlueprint::SStateMachine* machine = OnlyMachine( blueprint );
        // the wires are in the pins: without them no state is entered and no transition is connected
        ASSERT_TRUE( GUCEF_NULL != machine && 2 == machine->states.size() && -1 == machine->entryState && machine->transitions.empty() );
        ASSERT_TRUE( HasNote( notes, "has no entry state" ) && HasNote( notes, "not connected" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint: the UE 5.0 form (version 1008) and a package without editor graph" )
    try
    {
        const SAbpForm form = { false, 1, true, false, false };
        CUnrealAnimBlueprint blueprint;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ReadForm( 1008, form, blueprint, notes ) );
        const CUnrealAnimBlueprint::SStateMachine* machine = OnlyMachine( blueprint );
        ASSERT_TRUE( GUCEF_NULL != machine && 2 == machine->states.size() && 3 == machine->transitions.size() );
        // the export of the class default object has no editor graph
        CTestAbpBuilder builder( 522, 1012, form );
        GUCEF::vector< UInt8 > bytes;
        builder.Build( bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "abp" ) );
        CUnrealAnimBlueprintReader reader;
        ASSERT_TRUE( reader.Read( package, E_CDO, blueprint ) && blueprint.machines.empty() && blueprint.nodes.empty() && -1 == blueprint.rootNode );
        ASSERT_TRUE( HasNote( reader.GetNotes(), "holds no AnimGraph" ) );
        ASSERT_TRUE( !reader.Read( package, 9999, blueprint ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint converter: the machine becomes a stateMachine node with rules as conditions, exit rules and the engine easing" )
    try
    {
        const SAbpForm form = { false, 1, true, false, false };
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertForm( form, E_ABP, scene, report ) );
        ASSERT_TRUE( 1 == scene.animationGraphs.size() );
        const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
        ASSERT_TRUE( "ABP_Locomotion" == graph.name && "source:unreal" == graph.units && "Locomotion" == graph.root && graph.profile.IsNULLOrEmpty() );
        ASSERT_TRUE( 2 == graph.parameters.size() && "Speed" == graph.parameters[ 0 ].name && "float" == graph.parameters[ 0 ].type );
        ASSERT_TRUE( "bIsFalling" == graph.parameters[ 1 ].name && "bool" == graph.parameters[ 1 ].type && graph.parameters[ 1 ].defaultValue[ 0 ] > 0.5f );
        ASSERT_TRUE( 3 == graph.nodes.size() );
        const CORE::CDataNode* idle = graph.FindNode( "AnimGraphNode_SequencePlayer" );
        ASSERT_TRUE( GUCEF_NULL != idle && "clip" == Attr( idle, "kind" ) && "loop" == Attr( idle, "loop" ) );
        const CORE::CDataNode* move = graph.FindNode( "AnimGraphNode_BlendSpacePlayer" );
        ASSERT_TRUE( GUCEF_NULL != move && "blendSpace1D" == Attr( move, "kind" ) && "Speed" == Attr( move, "parameter" ) );
        const CORE::CDataNode* machine = graph.FindNode( "Locomotion" );
        ASSERT_TRUE( GUCEF_NULL != machine && "stateMachine" == Attr( machine, "kind" ) && "Idle" == Attr( machine, "entry" ) );
        ASSERT_TRUE( "Idle" == Attr( FindItem( graph, "Locomotion", "states", 0 ), "id" ) && "AnimGraphNode_SequencePlayer" == Attr( FindItem( graph, "Locomotion", "states", 0 ), "node" ) );
        ASSERT_TRUE( "Move" == Attr( FindItem( graph, "Locomotion", "states", 1 ), "id" ) && "AnimGraphNode_BlendSpacePlayer" == Attr( FindItem( graph, "Locomotion", "states", 1 ), "node" ) );
        const CORE::CDataNode* t1 = FindItem( graph, "Locomotion", "transitions", 0 );
        const CORE::CDataNode* t2 = FindItem( graph, "Locomotion", "transitions", 1 );
        const CORE::CDataNode* t3 = FindItem( graph, "Locomotion", "transitions", 2 );
        ASSERT_TRUE( GUCEF_NULL != t1 && GUCEF_NULL != t2 && GUCEF_NULL != t3 && GUCEF_NULL == FindItem( graph, "Locomotion", "transitions", 3 ) );
        ASSERT_TRUE( "Idle" == Attr( t1, "from" ) && "Move" == Attr( t1, "to" ) && fabs( FloatAttr( t1, "duration", 0 ) - 0.25 ) < 1e-5 && "SmoothStep" == Attr( t1, "curve" ) );
        const CORE::CDataNode* when1 = t1->FindChild( "when" );
        ASSERT_TRUE( GUCEF_NULL != when1 && 1 == when1->GetNrOfDirectChildNodes() && 1 == when1->GetFirstChild()->GetNrOfDirectChildNodes() );
        const CORE::CDataNode* atom1 = when1->GetFirstChild()->GetFirstChild();
        ASSERT_TRUE( "Speed" == Attr( atom1, "param" ) && ">" == Attr( atom1, "op" ) && fabs( FloatAttr( atom1, "value", 0 ) - 10.0 ) < 1e-5 );
        const CORE::CDataNode* atom2 = t2->FindChild( "when" )->GetFirstChild()->GetFirstChild();
        ASSERT_TRUE( "Move" == Attr( t2, "from" ) && "Idle" == Attr( t2, "to" ) && "Speed" == Attr( atom2, "param" ) && "<=" == Attr( atom2, "op" ) );
        // the automatic rule is an exit rule: the crossfade time before the end of the animation
        ASSERT_TRUE( "Idle" == Attr( t3, "from" ) && "Move" == Attr( t3, "to" ) && GUCEF_NULL == t3->FindChild( "when" ) && fabs( FloatAttr( t3, "exitRemaining", -1 ) - 0.2 ) < 1e-5 );
        ASSERT_TRUE( 1 == graph.drivenByGameLogic.size() && "Speed" == graph.drivenByGameLogic[ 0 ] );
        ASSERT_TRUE( 3 == graph.clips.size() );
        CORE::CString problem;
        ASSERT_TRUE( ValidateGraph( graph, problem ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "anim graph ABP_Locomotion: 1 machines, 2 states, 3 transitions (2 with conditions, 1 exit rules, 0 fallback parameters), 0 pose nodes not converted" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "driven by game logic: Speed" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint converter: a rule that is logic becomes a bool parameter of the machine and the report names the reason" )
    try
    {
        const SAbpForm form = { false, 1, true, true, false };
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertForm( form, E_ABP, scene, report ) );
        const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
        const Int32 fallback = graph.FindParameter( "Locomotion/Idle->Move" );
        ASSERT_TRUE( fallback >= 0 && "bool" == graph.parameters[ fallback ].type && graph.parameters[ fallback ].defaultValue[ 0 ] < 0.5f );
        const CORE::CDataNode* t1 = FindItem( graph, "Locomotion", "transitions", 0 );
        const CORE::CDataNode* atom = GUCEF_NULL == t1 ? GUCEF_NULL : t1->FindChild( "when" )->GetFirstChild()->GetFirstChild();
        ASSERT_TRUE( "Locomotion/Idle->Move" == Attr( atom, "param" ) && GUCEF_NULL == atom->GetAttribute( CORE::CString( "op" ) ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "K2Node_DynamicCast" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "1 fallback parameters" ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateGraph( graph, problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint converter: a Control Rig node without a rig class passes its pose input through and is reported once" )
    try
    {
        const SAbpForm form = { false, 1, true, false, true };
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertForm( form, E_ABP, scene, report ) );
        const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
        ASSERT_TRUE( "Locomotion" == graph.root && 3 == graph.nodes.size() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "AnimGraphNode_ControlRig names no Control Rig class: the pose input passes through" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "0 pose nodes not converted" ) );
        CORE::CString problem;
        ASSERT_TRUE( ValidateGraph( graph, problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint converter: a package without editor graph is skipped with the reason" )
    try
    {
        const SAbpForm form = { false, 1, true, false, false };
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( !ConvertForm( form, E_CDO, scene, report ) );
        ASSERT_TRUE( scene.animationGraphs.empty() && 1 == report.GetItemCount( REPORTITEM_SKIPPED ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint converter: a blend list by bool is a select with the false pose first, a two way blend and an additive keep their alpha" )
    try
    {
        CPoseFixture f;
        const char* const listPins[] = { "BlendPose_0", "BlendPose_1", "bActiveValue", GUCEF_NULL };
        const Int32 list = f.PoseNode( "AnimGraphNode_BlendListByBool", listPins );
        f.blueprint.nodes[ list ].pins[ 2 ].category = "bool";
        f.blueprint.nodes[ list ].pins[ 2 ].subCategoryObject = "";
        f.blueprint.nodes[ list ].node.AddChild( "Node" )->AddChild( "BlendTime" )->AddChild();
        f.Link( f.Sequence( "/Game/A/True.True" ), list, "BlendPose_0" );
        f.Link( f.Sequence( "/Game/A/False.False" ), list, "BlendPose_1" );
        f.Link( f.Variable( "bFlag", "bool" ), list, "bActiveValue" );
        f.Link( list, f.blueprint.rootNode, "Result" );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( f.Convert( scene, report ) && 1 == scene.animationGraphs.size() );
        const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
        const CORE::CDataNode* select = graph.FindNode( "AnimGraphNode_BlendListByBool" );
        ASSERT_TRUE( GUCEF_NULL != select && "select" == Attr( select, "kind" ) && "bFlag" == Attr( select, "parameter" ) && graph.root == "AnimGraphNode_BlendListByBool" );
        const CORE::CDataNode* inputs = select->FindChild( "inputs" );
        ASSERT_TRUE( GUCEF_NULL != inputs && 2 == inputs->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( "AnimGraphNode_SequencePlayer#2" == inputs->GetFirstChild()->GetValue().AsString() && "AnimGraphNode_SequencePlayer" == inputs->GetFirstChild()->GetNext()->GetValue().AsString() );
        CORE::CString problem;
        ASSERT_TRUE( ValidateGraph( graph, problem ) );

        CPoseFixture g;
        const char* const blendPins[] = { "A", "B", GUCEF_NULL };
        const Int32 blend = g.PoseNode( "AnimGraphNode_TwoWayBlend", blendPins );
        g.blueprint.nodes[ blend ].node.AddChild( "Node" )->AddChild( "Alpha" )->SetValue( 0.25f );
        g.Link( g.Sequence( "/Game/A/One.One" ), blend, "A" );
        g.Link( g.Sequence( "/Game/A/Two.Two" ), blend, "B" );
        const char* const additivePins[] = { "Base", "Additive", "Alpha", GUCEF_NULL };
        const Int32 additive = g.PoseNode( "AnimGraphNode_ApplyAdditive", additivePins );
        g.blueprint.nodes[ additive ].pins[ 2 ].category = "float";
        g.blueprint.nodes[ additive ].pins[ 2 ].subCategoryObject = "";
        g.Link( blend, additive, "Base" );
        g.Link( g.Sequence( "/Game/A/Add.Add" ), additive, "Additive" );
        g.Link( g.Variable( "Weight", "float" ), additive, "Alpha" );
        g.Link( additive, g.blueprint.rootNode, "Result" );
        CAssetScene sceneB;
        CConversionReport reportB;
        ASSERT_TRUE( g.Convert( sceneB, reportB ) && 1 == sceneB.animationGraphs.size() );
        const CAssetAnimationGraph& graphB = sceneB.animationGraphs[ 0 ];
        const CORE::CDataNode* blendNode = graphB.FindNode( "AnimGraphNode_TwoWayBlend" );
        ASSERT_TRUE( GUCEF_NULL != blendNode && "blend" == Attr( blendNode, "kind" ) && fabs( FloatAttr( blendNode, "alpha", -1 ) - 0.25 ) < 1e-5 );
        const CORE::CDataNode* additiveNode = graphB.FindNode( "AnimGraphNode_ApplyAdditive" );
        ASSERT_TRUE( GUCEF_NULL != additiveNode && "additive" == Attr( additiveNode, "kind" ) && "Weight" == Attr( additiveNode, "weightParam" ) && "AnimGraphNode_TwoWayBlend" == Attr( additiveNode, "base" ) );
        ASSERT_TRUE( ValidateGraph( graphB, problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimBlueprint converter: a layered bone blend carries the branch filter as a mask, and a cached pose that is used twice is duplicated and reported" )
    try
    {
        CPoseFixture f;
        const char* const layerPins[] = { "BasePose", "BlendPose_0", "BlendWeight_0", GUCEF_NULL };
        const Int32 layered = f.PoseNode( "AnimGraphNode_LayeredBoneBlend", layerPins );
        f.blueprint.nodes[ layered ].pins[ 2 ].category = "float";
        f.blueprint.nodes[ layered ].pins[ 2 ].subCategoryObject = "";
        f.blueprint.nodes[ layered ].pins[ 2 ].defaultValue = "0.5";
        f.blueprint.nodes[ layered ].node.AddChild( "Node" )->AddChild( "LayerSetup" )->AddChild( "0" )->AddChild( "BranchFilters" )->AddChild( "0" )->AddChild( "BoneName" )->SetValue( "spine_01" );
        const char* const savePins[] = { "Pose", GUCEF_NULL };
        const Int32 save = f.PoseNode( "AnimGraphNode_SaveCachedPose", savePins );
        f.blueprint.nodes[ save ].node.AddChild( "CacheName" )->SetValue( "Base" );
        f.Link( f.Sequence( "/Game/A/Idle.Idle" ), save, "Pose" );
        const char* const usePins[] = { GUCEF_NULL };
        const Int32 useA = f.PoseNode( "AnimGraphNode_UseCachedPose", usePins );
        const Int32 useB = f.PoseNode( "AnimGraphNode_UseCachedPose", usePins );
        f.blueprint.nodes[ useA ].node.AddChild( "NameOfCache" )->SetValue( "Base" );
        f.blueprint.nodes[ useB ].node.AddChild( "NameOfCache" )->SetValue( "Base" );
        f.Link( useA, layered, "BasePose" );
        f.Link( useB, layered, "BlendPose_0" );
        f.Link( layered, f.blueprint.rootNode, "Result" );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( f.Convert( scene, report ) && 1 == scene.animationGraphs.size() );
        const CAssetAnimationGraph& graph = scene.animationGraphs[ 0 ];
        const CORE::CDataNode* layer = graph.FindNode( "AnimGraphNode_LayeredBoneBlend" );
        ASSERT_TRUE( GUCEF_NULL != layer && "layer" == Attr( layer, "kind" ) && "AnimGraphNode_SequencePlayer" == Attr( layer, "base" ) );
        const CORE::CDataNode* item = FindItem( graph, "AnimGraphNode_LayeredBoneBlend", "layers", 0 );
        ASSERT_TRUE( GUCEF_NULL != item && "AnimGraphNode_SequencePlayer#2" == Attr( item, "input" ) && "override" == Attr( item, "mode" ) && fabs( FloatAttr( item, "weight", -1 ) - 0.5 ) < 1e-5 );
        const CORE::CDataNode* mask = item->FindChild( "mask" );
        const CORE::CDataNode* include = GUCEF_NULL == mask ? GUCEF_NULL : mask->FindChild( "include" );
        ASSERT_TRUE( GUCEF_NULL != include && 1 == include->GetNrOfDirectChildNodes() && "spine_01" == Attr( include->GetFirstChild(), "bone" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "the cached pose Base is used more than once" ) );
        ASSERT_TRUE( 1 == graph.clips.size() );
        CORE::CString problem;
        ASSERT_TRUE( ValidateGraph( graph, problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}



/*-------------------------------------------------------------------------*/
