/*
 *  assetpluginUNREAL_TestApp: Tests of the wind description of materials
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

#include "AssetConverterLib.h"

#include "assetpluginUNREAL_CUnrealMaterialGraph.h"
#include "assetpluginUNREAL_CUnrealResolvedMaterial.h"
#include "assetpluginUNREAL_CUnrealWindDescriptor.h"

#include "TestUnrealWind.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static const char* const SimpleGrassWindPath = "/Engine/Functions/Engine_MaterialFunctions01/WorldPositionOffset/SimpleGrassWind.SimpleGrassWind";

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1e-5;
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

/*-------------------------------------------------------------------------*/

/** An expression of the graph: its class and the properties given as name/value pairs of text */
static CUnrealMaterialGraph::SNode&
AddExpression( CUnrealMaterialGraph& graph, Int32 index, const char* className )
{
    CUnrealMaterialGraph::SNode& node = graph.nodes[ index ];
    node.className = className;
    node.name = CORE::CString( className ) + "_" + CORE::Int32ToString( index );
    return node;
}

static void
SetProperty( CUnrealMaterialGraph::SNode& node, const char* name, const CORE::CVariant& value )
{
    node.properties.AddChild( name )->SetValue( value );
}

static void
SetObjectProperty( CUnrealMaterialGraph::SNode& node, const char* name, const char* path )
{
    node.properties.AddChild( name )->SetAttribute( "path", CORE::CString( path ) );
}

/** A link from an expression to an input of the node; 'inputName' is the name of the input of a function the link feeds */
static void
Connect( CUnrealMaterialGraph::SNode& node, const char* key, Int32 from, const char* inputName )
{
    CUnrealMaterialGraph::SLink link;
    link.node = from;
    link.inputName = inputName;
    node.inputs[ key ] = link;
}

static void
Mask( CUnrealMaterialGraph::SNode& node, const char* key, UInt32 channel )
{
    CUnrealMaterialGraph::SLink& link = node.inputs[ key ];
    link.masked = true;
    link.components[ channel ] = true;
}

static void
SetOffset( CUnrealMaterialGraph& graph, Int32 from )
{
    CUnrealMaterialGraph::SLink link;
    link.node = from;
    graph.outputs[ "WorldPositionOffset" ] = link;
}

/*-------------------------------------------------------------------------*/

/** The offset of a simple grass wind: the call (1) with the intensity (2), the weight (3) and the speed (4) inputs connected to expressions the caller adds */
static CUnrealMaterialGraph::SNode&
BuildSimpleGrassWind( CUnrealMaterialGraph& graph )
{
    CUnrealMaterialGraph::SNode& call = AddExpression( graph, 1, "MaterialFunctionCall" );
    SetObjectProperty( call, "MaterialFunction", SimpleGrassWindPath );
    Connect( call, "FunctionInputs[0].Input", 2, "WindIntensity" );
    Connect( call, "FunctionInputs[1].Input", 3, "WindWeight" );
    Connect( call, "FunctionInputs[2].Input", 4, "WindSpeed" );
    SetOffset( graph, 1 );
    return call;
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealWindTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Wind" );

    GUCEF_TESTFW_TESTCASE( "Wind: the simple grass wind takes its intensity from the parameter of the instance, the weight from a vertex colour channel and the speed from a constant" )
    try
    {
        CUnrealMaterialGraph graph;
        graph.path = "/Game/M/M_Foliage.M_Foliage";
        BuildSimpleGrassWind( graph );
        CUnrealMaterialGraph::SNode& intensity = AddExpression( graph, 2, "ScalarParameter" );
        SetProperty( intensity, "ParameterName", CORE::CVariant( CORE::CString( "Wind Intensity" ) ) );
        SetProperty( intensity, "DefaultValue", CORE::CVariant( 0.4f ) );
        CUnrealMaterialGraph::SNode& weight = AddExpression( graph, 3, "ComponentMask" );
        SetProperty( weight, "R", CORE::CVariant( true ) );
        Connect( weight, "Input", 5, "" );
        CUnrealMaterialGraph::SNode& speed = AddExpression( graph, 4, "Constant" );
        SetProperty( speed, "R", CORE::CVariant( 2.0f ) );
        AddExpression( graph, 5, "VertexColor" );

        CUnrealResolvedMaterial resolved;
        resolved.scalars[ "Wind Intensity" ] = 0.7;
        CORE::CDataNode wind( "wind", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CUnrealWindDescriptor::Describe( graph, resolved, wind ) );
        ASSERT_TRUE( "GUCEF_foliage_wind" == wind.GetName() && "simpleGrassWind" == wind.GetAttributeValue( "model" ).AsString() );
        ASSERT_TRUE( Near( wind.GetAttributeValue( "intensity" ).AsFloat64(), 0.7 ) && Near( wind.GetAttributeValue( "speed" ).AsFloat64(), 2.0 ) );
        ASSERT_TRUE( "vertexColor.r" == wind.GetAttributeValue( "weightSource" ).AsString() && !wind.GetAttributeValue( "additionalOffset" ).AsBool( true ) );
        const CORE::CDataNode* parameters = wind.FindChild( "parameters" );
        ASSERT_TRUE( GUCEF_NULL != parameters && Near( parameters->GetAttributeValue( "Wind Intensity" ).AsFloat64(), 0.7 ) );
        const CORE::CDataNode* functions = wind.FindChild( "functions" );
        ASSERT_TRUE( GUCEF_NULL != functions && 1 == functions->GetNrOfDirectChildNodes() && "SimpleGrassWind" == functions->GetFirstChild()->GetValue().AsString() );

        // without an override the default of the expression counts
        CUnrealResolvedMaterial plain;
        ASSERT_TRUE( CUnrealWindDescriptor::Describe( graph, plain, wind ) );
        ASSERT_TRUE( Near( wind.GetAttributeValue( "intensity" ).AsFloat64(), 0.4 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wind: a material without a connected world position offset gets no description and no extension" )
    try
    {
        CUnrealMaterialGraph graph;
        AddExpression( graph, 1, "Constant" );
        CUnrealResolvedMaterial resolved;
        CORE::CDataNode wind( "wind", GUCEF_DATATYPE_OBJECT );
        ASSERT_FALSE( CUnrealWindDescriptor::Describe( graph, resolved, wind ) );
        CUnrealMaterialGraph::SLink unconnected;
        graph.outputs[ "WorldPositionOffset" ] = unconnected;
        ASSERT_FALSE( CUnrealWindDescriptor::Describe( graph, resolved, wind ) );

        CAssetMaterial material;
        material.name = "M_Rock";
        CConversionReport report;
        ASSERT_FALSE( CUnrealWindDescriptor::Apply( graph, resolved, material, report ) );
        ASSERT_TRUE( 0 == material.extensions.GetNrOfDirectChildNodes() && 0 == report.GetItemCount( REPORTITEM_APPROXIMATION ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wind: an offset made of a function of the pack and a parameter collection is a custom model that names them" )
    try
    {
        CUnrealMaterialGraph graph;
        graph.path = "/Game/M/M_Tree.M_Tree";
        AddExpression( graph, 1, "Multiply" );
        CUnrealMaterialGraph::SNode& multiply = graph.nodes[ 1 ];
        Connect( multiply, "A", 2, "" );
        Connect( multiply, "B", 3, "" );
        CUnrealMaterialGraph::SNode& call = AddExpression( graph, 2, "MaterialFunctionCall" );
        SetObjectProperty( call, "MaterialFunction", "/Game/F/MF_Wind.MF_Wind" );
        CUnrealMaterialGraph::SNode& collection = AddExpression( graph, 3, "CollectionParameter" );
        SetObjectProperty( collection, "Collection", "/Game/F/MPC_Wind.MPC_Wind" );
        SetOffset( graph, 1 );

        // the function of the pack holds a scalar parameter
        CUnrealMaterialGraph function;
        function.path = "/Game/F/MF_Wind.MF_Wind";
        CUnrealMaterialGraph::SNode& gust = AddExpression( function, 1, "ScalarParameter" );
        SetProperty( gust, "ParameterName", CORE::CVariant( CORE::CString( "Gust" ) ) );
        SetProperty( gust, "DefaultValue", CORE::CVariant( 0.25f ) );
        graph.functions[ function.path ] = function;

        CUnrealResolvedMaterial resolved;
        resolved.scalars[ "Gust" ] = 0.3;
        CORE::CDataNode wind( "wind", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CUnrealWindDescriptor::Describe( graph, resolved, wind ) );
        ASSERT_TRUE( "custom" == wind.GetAttributeValue( "model" ).AsString() && !wind.GetAttributeValue( "additionalOffset" ).AsBool( true ) );
        ASSERT_TRUE( !wind.IsAttribute( "intensity" ) && !wind.IsAttribute( "weightSource" ) );
        const CORE::CDataNode* functions = wind.FindChild( "functions" );
        ASSERT_TRUE( GUCEF_NULL != functions && 1 == functions->GetNrOfDirectChildNodes() && "MF_Wind" == functions->GetFirstChild()->GetValue().AsString() );
        const CORE::CDataNode* collections = wind.FindChild( "parameterCollections" );
        ASSERT_TRUE( GUCEF_NULL != collections && 1 == collections->GetNrOfDirectChildNodes() && "/Game/F/MPC_Wind.MPC_Wind" == collections->GetFirstChild()->GetValue().AsString() );
        const CORE::CDataNode* parameters = wind.FindChild( "parameters" );
        ASSERT_TRUE( GUCEF_NULL != parameters && Near( parameters->GetAttributeValue( "Gust" ).AsFloat64(), 0.3 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wind: a weight from a texture coordinate set gives the source uv<N>.<axis>, by the mask of the link or of a mask expression" )
    try
    {
        CUnrealResolvedMaterial resolved;
        CORE::CDataNode wind( "wind", GUCEF_DATATYPE_OBJECT );

        CUnrealMaterialGraph linked;
        CUnrealMaterialGraph::SNode& call = BuildSimpleGrassWind( linked );
        AddExpression( linked, 2, "Constant" );
        AddExpression( linked, 4, "Constant" );
        CUnrealMaterialGraph::SNode& coordinate = AddExpression( linked, 3, "TextureCoordinate" );
        SetProperty( coordinate, "CoordinateIndex", CORE::CVariant( (Int32) 1 ) );
        Mask( call, "FunctionInputs[1].Input", 1 );
        ASSERT_TRUE( CUnrealWindDescriptor::Describe( linked, resolved, wind ) );
        ASSERT_TRUE( "uv1.y" == wind.GetAttributeValue( "weightSource" ).AsString() );

        CUnrealMaterialGraph masked;
        BuildSimpleGrassWind( masked );
        AddExpression( masked, 2, "Constant" );
        AddExpression( masked, 4, "Constant" );
        CUnrealMaterialGraph::SNode& mask = AddExpression( masked, 3, "ComponentMask" );
        SetProperty( mask, "G", CORE::CVariant( true ) );
        Connect( mask, "Input", 5, "" );
        CUnrealMaterialGraph::SNode& second = AddExpression( masked, 5, "TextureCoordinate" );
        SetProperty( second, "CoordinateIndex", CORE::CVariant( (Int32) 1 ) );
        ASSERT_TRUE( CUnrealWindDescriptor::Describe( masked, resolved, wind ) );
        ASSERT_TRUE( "uv1.y" == wind.GetAttributeValue( "weightSource" ).AsString() );

        // a weight from a scalar parameter, a weight from an expression of something else, and an additional offset
        CUnrealMaterialGraph parameter;
        CUnrealMaterialGraph::SNode& parameterCall = BuildSimpleGrassWind( parameter );
        AddExpression( parameter, 2, "Constant" );
        AddExpression( parameter, 4, "Constant" );
        CUnrealMaterialGraph::SNode& weight = AddExpression( parameter, 3, "ScalarParameter" );
        SetProperty( weight, "ParameterName", CORE::CVariant( CORE::CString( "Weight" ) ) );
        SetProperty( weight, "DefaultValue", CORE::CVariant( 0.5f ) );
        Connect( parameterCall, "FunctionInputs[3].Input", 6, "AdditionalWPO" );
        AddExpression( parameter, 6, "VertexNormalWS" );
        ASSERT_TRUE( CUnrealWindDescriptor::Describe( parameter, resolved, wind ) );
        ASSERT_TRUE( "parameter:Weight" == wind.GetAttributeValue( "weightSource" ).AsString() && Near( wind.GetAttributeValue( "weight" ).AsFloat64(), 0.5 ) );
        ASSERT_TRUE( wind.GetAttributeValue( "additionalOffset" ).AsBool( false ) );

        CUnrealMaterialGraph other;
        BuildSimpleGrassWind( other );
        AddExpression( other, 2, "Constant" );
        AddExpression( other, 4, "Constant" );
        AddExpression( other, 3, "Multiply" );
        ASSERT_TRUE( CUnrealWindDescriptor::Describe( other, resolved, wind ) );
        ASSERT_TRUE( "expression" == wind.GetAttributeValue( "weightSource" ).AsString() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wind: Pivot Painter 2 and SpeedTree offsets are recognised by their functions and expressions" )
    try
    {
        CUnrealResolvedMaterial resolved;
        CORE::CDataNode wind( "wind", GUCEF_DATATYPE_OBJECT );

        CUnrealMaterialGraph pivot;
        CUnrealMaterialGraph::SNode& call = AddExpression( pivot, 1, "MaterialFunctionCall" );
        SetObjectProperty( call, "MaterialFunction", "/Engine/Functions/PivotPainter2/PivotPainter2FoliageShader.PivotPainter2FoliageShader" );
        SetOffset( pivot, 1 );
        ASSERT_TRUE( CUnrealWindDescriptor::Describe( pivot, resolved, wind ) );
        ASSERT_TRUE( "pivotPainter2" == wind.GetAttributeValue( "model" ).AsString() );

        CUnrealMaterialGraph tree;
        AddExpression( tree, 1, "SpeedTree" );
        SetOffset( tree, 1 );
        ASSERT_TRUE( CUnrealWindDescriptor::Describe( tree, resolved, wind ) );
        ASSERT_TRUE( "speedTree" == wind.GetAttributeValue( "model" ).AsString() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wind: applying the description stores one extension on the material and reports one approximation" )
    try
    {
        CUnrealMaterialGraph graph;
        BuildSimpleGrassWind( graph );
        AddExpression( graph, 2, "Constant" );
        AddExpression( graph, 3, "Constant" );
        AddExpression( graph, 4, "Constant" );
        CUnrealResolvedMaterial resolved;

        CAssetMaterial material;
        material.name = "M_Grass";
        CConversionReport report;
        report.SelectAsset( "SM_Grass" );
        ASSERT_TRUE( CUnrealWindDescriptor::Apply( graph, resolved, material, report ) );
        ASSERT_TRUE( CUnrealWindDescriptor::Apply( graph, resolved, material, report ) );
        ASSERT_TRUE( 1 == material.extensions.GetNrOfDirectChildNodes() );
        const CORE::CDataNode* extension = material.extensions.FindChild( "GUCEF_foliage_wind" );
        ASSERT_TRUE( GUCEF_NULL != extension && "simpleGrassWind" == extension->GetAttributeValue( "model" ).AsString() );
        ASSERT_TRUE( 2 == CountReportItems( report, REPORTITEM_APPROXIMATION, "model simpleGrassWind" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
