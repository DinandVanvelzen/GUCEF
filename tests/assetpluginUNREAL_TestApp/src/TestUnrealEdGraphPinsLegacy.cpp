/*
 *  assetpluginUNREAL_TestApp: Tests of the reader of legacy editor graph pins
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealEdGraphPinsLegacy.h"

#include "TestUnrealWriter.h"

#include "TestUnrealEdGraphPinsLegacy.h"

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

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

/** A package with two nodes and the pin exports of the form before the engine kept pins in the node itself */
class CTestLegacyPins
{
    public:

    // the package indices of the exports: node A, node B, pin A.Speed (output), pin B.A (input), pin B.Other (input), pin A.Hidden
    enum { NODE_A = 1, NODE_B = 2, PIN_SPEED = 3, PIN_A = 4, PIN_OTHER = 5, PIN_HIDDEN = 6 };

    CTestPackageWriter writer;
    Int32 pinClass;
    Int32 nodeClass;
    bool withPins;

    CTestLegacyPins( bool pinsPresent )
        : writer( -8, 522, 1012 )
        , pinClass( 0 )
        , nodeClass( 0 )
        , withPins( pinsPresent )
    {
        writer.packageName = "/Game/A/ABP_Legacy";
        const Int32 script = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
        const Int32 graphScript = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/BlueprintGraph" );
        pinClass = writer.AddImport( "/Script/CoreUObject", "Class", script, "EdGraphPin" );
        nodeClass = writer.AddImport( "/Script/CoreUObject", "Class", graphScript, "K2Node_VariableGet" );
    }

    void AddNode( const char* name, const Int32* pins, UInt32 count )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( withPins )
        {
            CTestPropertyWriter::SOpen o = p.Begin( "Pins", T( "ArrayProperty", T( "ObjectProperty" ) ) );
            body.I32( (Int32) count );
            for ( UInt32 n=0; n<count; ++n )
                body.I32( pins[ n ] );
            p.End( o );
        }
        p.None();
        body.Bool32( false );
        writer.AddExport( nodeClass, 0, name, body );
    }

    void AddPin( Int32 outer, const char* name, bool output, const char* category, const char* defaultValue, Int32 link, bool hidden )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "PinName", T( "StrProperty" ) );
        body.Str( name );
        p.End( o );
        // the type of a pin is in its binary form: category, sub category, object, container, then the flags and the member reference
        o = p.Begin( "PinType", StructType( "EdGraphPinType" ), false, 0, p.IsNewLayout() );
        writer.names.WriteName( body, category );
        writer.names.WriteName( body, "None" );
        body.I32( 0 );
        body.U8( 0 );
        body.Bool32( false );
        body.Bool32( false );
        body.I32( 0 );
        writer.names.WriteName( body, "None" );
        body.Guid( CUnrealGuid() );
        body.Bool32( false );
        body.Bool32( false );
        body.Bool32( false );
        p.End( o );
        if ( output )
        {
            o = p.Begin( "Direction", T( "ByteProperty", T( "EEdGraphPinDirection" ) ) );
            writer.names.WriteName( body, "EGPD_Output" );
            p.End( o );
        }
        if ( 0 != defaultValue[ 0 ] )
        {
            o = p.Begin( "DefaultValue", T( "StrProperty" ) );
            body.Str( defaultValue );
            p.End( o );
        }
        if ( link > 0 )
        {
            o = p.Begin( "LinkedTo", T( "ArrayProperty", T( "ObjectProperty" ) ) );
            body.I32( 1 );
            body.I32( link );
            p.End( o );
        }
        if ( hidden )
        {
            o = p.Begin( "bHidden", T( "BoolProperty" ), true );
            p.End( o );
        }
        p.None();
        body.Bool32( false );
        writer.AddExport( pinClass, outer, "EdGraphPin", body );
    }

    bool Open( CUnrealPackage& package )
    {
        const Int32 nodeAPins[ 2 ] = { PIN_SPEED, PIN_HIDDEN };
        const Int32 nodeBPins[ 2 ] = { PIN_A, PIN_OTHER };
        AddNode( "K2Node_VariableGet", nodeAPins, 2 );
        AddNode( "K2Node_CallFunction", nodeBPins, 2 );
        AddPin( NODE_A, "Speed", true, "float", "", PIN_A, false );
        AddPin( NODE_B, "A", false, "float", "", PIN_SPEED, false );
        AddPin( NODE_B, "Other", false, "float", "2.5", 0, false );
        AddPin( NODE_A, "Hidden", false, "bool", "", 0, true );
        GUCEF::vector< UInt8 > bytes;
        writer.Build( bytes );
        return package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "legacy" );
    }
};

/*-------------------------------------------------------------------------*/

void
PerformUnrealEdGraphPinsLegacyTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.EdGraphPinsLegacy" );

    GUCEF_TESTFW_TESTCASE( "EdGraphPinsLegacy: the pin exports of a node are read with name, direction, category, default and flags" )
    try
    {
        CTestLegacyPins form( true );
        CUnrealPackage package;
        ASSERT_TRUE( form.Open( package ) );
        CUnrealEdGraphPinsLegacy reader;
        CUnrealEdGraphPins::TPinVector pins;
        ASSERT_TRUE( reader.Read( package, 0, pins ) );
        ASSERT_TRUE( 2 == pins.size() );
        ASSERT_TRUE( "Speed" == pins[ 0 ].name && CUnrealEdGraphPin::DIRECTION_OUTPUT == pins[ 0 ].direction && "float" == pins[ 0 ].category );
        ASSERT_TRUE( "Hidden" == pins[ 1 ].name && CUnrealEdGraphPin::DIRECTION_INPUT == pins[ 1 ].direction && 0 != ( pins[ 1 ].bitField & 1 ) && 0 == pins[ 0 ].bitField );
        CUnrealEdGraphPins::TPinVector second;
        ASSERT_TRUE( reader.Read( package, 1, second ) && 2 == second.size() );
        ASSERT_TRUE( "A" == second[ 0 ].name && CUnrealEdGraphPin::DIRECTION_INPUT == second[ 0 ].direction );
        ASSERT_TRUE( "Other" == second[ 1 ].name && "2.5" == second[ 1 ].defaultValue && second[ 1 ].linkedTo.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "EdGraphPinsLegacy: a link refers to the node that owns the other pin and to the id of that pin" )
    try
    {
        CTestLegacyPins form( true );
        CUnrealPackage package;
        ASSERT_TRUE( form.Open( package ) );
        CUnrealEdGraphPinsLegacy reader;
        CUnrealEdGraphPins::TPinVector speedNode, callNode;
        ASSERT_TRUE( reader.Read( package, 0, speedNode ) && reader.Read( package, 1, callNode ) );
        ASSERT_TRUE( speedNode[ 0 ].id == CUnrealEdGraphPinsLegacy::MakePinId( CTestLegacyPins::PIN_SPEED ) );
        ASSERT_TRUE( 1 == speedNode[ 0 ].linkedTo.size() );
        ASSERT_TRUE( CTestLegacyPins::NODE_B == speedNode[ 0 ].linkedTo[ 0 ].owningNode && callNode[ 0 ].id == speedNode[ 0 ].linkedTo[ 0 ].pinId );
        ASSERT_TRUE( 1 == callNode[ 0 ].linkedTo.size() );
        ASSERT_TRUE( CTestLegacyPins::NODE_A == callNode[ 0 ].linkedTo[ 0 ].owningNode && speedNode[ 0 ].id == callNode[ 0 ].linkedTo[ 0 ].pinId );
        ASSERT_TRUE( !( callNode[ 0 ].id == callNode[ 1 ].id ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "EdGraphPinsLegacy: HasLegacyPins decides by the Pins array, and a node without it gives no pins" )
    try
    {
        CTestLegacyPins with( true );
        CUnrealPackage packageWith;
        ASSERT_TRUE( with.Open( packageWith ) );
        CORE::CDataNode empty( "properties" );
        ASSERT_TRUE( !CUnrealEdGraphPinsLegacy::HasLegacyPins( empty ) );
        CORE::CDataNode withList( "properties" );
        withList.FindOrAddChild( "Pins" )->AddChild();
        ASSERT_TRUE( CUnrealEdGraphPinsLegacy::HasLegacyPins( withList ) );

        CTestLegacyPins without( false );
        CUnrealPackage packageWithout;
        ASSERT_TRUE( without.Open( packageWithout ) );
        CUnrealEdGraphPinsLegacy reader;
        CUnrealEdGraphPins::TPinVector pins;
        ASSERT_TRUE( reader.Read( packageWithout, 0, pins ) && pins.empty() );
        ASSERT_TRUE( !reader.Read( packageWithout, 99, pins ) && !reader.GetError().IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
