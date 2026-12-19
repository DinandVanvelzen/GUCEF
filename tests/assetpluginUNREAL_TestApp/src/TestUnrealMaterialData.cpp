/*
 *  assetpluginUNREAL_TestApp: Tests of the material data features of the material graph evaluator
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#include "assetpluginUNREAL_CUnrealMaterialGraphEvaluator.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H
#include "assetpluginUNREAL_CUnrealMaterialAttributes.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALATTRIBUTES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTMATERIALDATA_H
#include "TestUnrealMaterialData.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTMATERIALDATA_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTMATERIALDATA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static const char* const FunctionPath = "/Game/Functions/MF_Amount.MF_Amount";
static const char* const InnerFunctionPath = "/Game/Functions/MF_Inner.MF_Inner";
static const char* const AtlasPath = "/Game/Curves/CA_Atlas.CA_Atlas";

static bool
Near( Float32 a, Float32 b )
{
    return fabs( a - b ) <= 1e-4 * ( 1.0 + fabs( b ) );
}

/*-------------------------------------------------------------------------*/

/** A 4 x 2 RGBA atlas read nearest: texel (x, y) is (x / 4, y, 0.5, 1); other textures cannot be read */
class CAtlasSampler : public CUnrealMaterialGraphEvaluator::CITextureSampler
{
    public:
    virtual bool Sample( const CORE::CString& objectPath, Float32 u, Float32 v, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( objectPath != AtlasPath )
            return false;
        const Int32 x = (Int32) floor( u * 4.0f );
        const Int32 y = (Int32) floor( v * 2.0f );
        rgba[ 0 ] = (Float32) ( x < 0 ? 0 : ( x > 3 ? 3 : x ) ) / 4.0f;
        rgba[ 1 ] = (Float32) ( y < 0 ? 0 : ( y > 1 ? 1 : y ) );
        rgba[ 2 ] = 0.5f;
        rgba[ 3 ] = 1.0f;
        return true;
    }
};

/*-------------------------------------------------------------------------*/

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
SetColour( CUnrealMaterialGraph::SNode& node, const char* name, Float32 r, Float32 g, Float32 b, Float32 a )
{
    CORE::CDataNode* colour = node.properties.AddChild( name );
    colour->SetAttribute( "r", r );
    colour->SetAttribute( "g", g );
    colour->SetAttribute( "b", b );
    colour->SetAttribute( "a", a );
}

/** An array property of GUID texts, as the property reader writes AttributeSetTypes / AttributeGetTypes */
static void
SetGuids( CUnrealMaterialGraph::SNode& node, const char* name, const char* attribute )
{
    node.properties.AddChild( name )->AddChild( "0" )->SetValue( CUnrealMaterialAttributes::GuidOf( attribute ) );
}

static void
Connect( CUnrealMaterialGraph::SNode& node, const char* key, Int32 from, Int32 outputIndex = 0, const char* inputName = "" )
{
    CUnrealMaterialGraph::SLink link;
    link.node = from;
    link.outputIndex = outputIndex;
    link.inputName = inputName;
    node.inputs[ key ] = link;
}

static void
SetOutput( CUnrealMaterialGraph& graph, const char* output, Int32 from, Int32 outputIndex = 0 )
{
    CUnrealMaterialGraph::SLink link;
    link.node = from;
    link.outputIndex = outputIndex;
    graph.outputs[ output ] = link;
}

static void
AddConstant3( CUnrealMaterialGraph& graph, Int32 index, Float32 x, Float32 y, Float32 z )
{
    SetColour( AddExpression( graph, index, "Constant3Vector" ), "Constant", x, y, z, 0.0f );
}

static void
AddScalar( CUnrealMaterialGraph& graph, Int32 index, Float32 value )
{
    SetProperty( AddExpression( graph, index, "Constant" ), "R", value );
}

/** Make( BaseColor (0.2, 0.4, 0.6), Roughness 0.7, Specular 0.9 ) at 3, from constants at 1, 2 and 4 */
static void
AddMake( CUnrealMaterialGraph& graph )
{
    AddConstant3( graph, 1, 0.2f, 0.4f, 0.6f );
    AddScalar( graph, 2, 0.7f );
    AddScalar( graph, 4, 0.9f );
    CUnrealMaterialGraph::SNode& make = AddExpression( graph, 3, "MakeMaterialAttributes" );
    Connect( make, "BaseColor", 1 );
    Connect( make, "Roughness", 2 );
    Connect( make, "Specular", 4 );
}

static bool
EvaluateOutput( const CUnrealResolvedMaterial& material, const char* output, CUnrealMaterialGraphEvaluator::SValue& value )
{
    CAtlasSampler sampler;
    CUnrealMaterialGraphEvaluator evaluator( material, sampler );
    return evaluator.Evaluate( output, 0.5f, 0.5f, value );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealMaterialDataTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.MaterialData" );

    GUCEF_TESTFW_TESTCASE( "MaterialData: the attribute table names the GUIDs of the packages and the outputs of BreakMaterialAttributes" )
        try
        {
            ASSERT_TRUE( "BaseColor" == CUnrealMaterialAttributes::NameOfGuid( "69B8D336-16ED-4D49-9AA4-97292F050F7A" ) );
            ASSERT_TRUE( "Roughness" == CUnrealMaterialAttributes::NameOfGuid( "d1dd967c-4cad-47d3-9e63-46fb08ecf210" ) );
            ASSERT_TRUE( CUnrealMaterialAttributes::NameOfGuid( "00000000-0000-0000-0000-000000000000" ).IsNULLOrEmpty() );
            ASSERT_TRUE( "Roughness" == CUnrealMaterialAttributes::BreakOutput( 3 ) );
            ASSERT_TRUE( "ShadingModel" == CUnrealMaterialAttributes::BreakOutput( 25 ) );
            ASSERT_TRUE( CUnrealMaterialAttributes::BreakOutput( 26 ).IsNULLOrEmpty() );
            Float32 values[ 4 ];
            ASSERT_TRUE( 3 == CUnrealMaterialAttributes::DefaultOf( "Normal", values ) && 1.0f == values[ 2 ] );
            ASSERT_TRUE( 1 == CUnrealMaterialAttributes::DefaultOf( "Specular", values ) && 0.5f == values[ 0 ] );
            ASSERT_TRUE( CUnrealMaterialAttributes::IsVertexAttribute( "CustomizedUVs3" ) && !CUnrealMaterialAttributes::IsVertexAttribute( "Normal" ) );
            ASSERT_TRUE( "Tint@L1" == CUnrealResolvedMaterial::ParameterKey( "Tint", "EMaterialParameterAssociation::LayerParameter", 1 ) );
            ASSERT_TRUE( "Tint@B2" == CUnrealResolvedMaterial::ParameterKey( "Tint", "BlendParameter", 2 ) );
            ASSERT_TRUE( "Tint" == CUnrealResolvedMaterial::ParameterKey( "Tint", "EMaterialParameterAssociation::GlobalParameter", 0 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialData: SetMaterialAttributes sets Roughness by its GUID and BreakMaterialAttributes reads it back" )
        try
        {
            CUnrealResolvedMaterial material;
            CUnrealMaterialGraph& graph = material.graph;
            AddMake( graph );
            AddScalar( graph, 5, 0.25f );
            CUnrealMaterialGraph::SNode& set = AddExpression( graph, 6, "SetMaterialAttributes" );
            SetGuids( set, "AttributeSetTypes", "Roughness" );
            Connect( set, "Inputs[0]", 3 );
            Connect( set, "Inputs[1]", 5 );
            SetOutput( graph, "MaterialAttributes", 6 );
            CUnrealMaterialGraphEvaluator::SValue value;
            ASSERT_TRUE( EvaluateOutput( material, "Roughness", value ) && 1 == value.count && Near( value.v[ 0 ], 0.25f ) );
            ASSERT_TRUE( EvaluateOutput( material, "BaseColor", value ) && 3 == value.count && Near( value.v[ 1 ], 0.4f ) );
            ASSERT_TRUE( EvaluateOutput( material, "Metallic", value ) && Near( value.v[ 0 ], 0.0f ) );
            ASSERT_TRUE( EvaluateOutput( material, "AmbientOcclusion", value ) && Near( value.v[ 0 ], 1.0f ) );

            // a second material: its emissive is output 3 (Roughness) of a BreakMaterialAttributes of that bundle
            CUnrealResolvedMaterial broken;
            broken.graph = graph;
            broken.graph.outputs.clear();
            CUnrealMaterialGraph::SNode& breaker = AddExpression( broken.graph, 7, "BreakMaterialAttributes" );
            Connect( breaker, "MaterialAttributes", 6 );
            SetOutput( broken.graph, "EmissiveColor", 7, 3 );
            ASSERT_TRUE( EvaluateOutput( broken, "EmissiveColor", value ) && Near( value.v[ 0 ], 0.25f ) );
            SetOutput( broken.graph, "EmissiveColor", 7, 0 );
            ASSERT_TRUE( EvaluateOutput( broken, "EmissiveColor", value ) && 3 == value.count && Near( value.v[ 2 ], 0.6f ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialData: BlendMaterialAttributes at alpha 0.25 lerps the pixel attributes and takes B for the vertex ones" )
        try
        {
            CUnrealResolvedMaterial material;
            CUnrealMaterialGraph& graph = material.graph;
            AddConstant3( graph, 1, 1.0f, 0.0f, 0.0f );
            AddConstant3( graph, 2, 0.0f, 0.0f, 1.0f );
            AddConstant3( graph, 3, 0.0f, 0.0f, 10.0f );
            CUnrealMaterialGraph::SNode& makeA = AddExpression( graph, 4, "MakeMaterialAttributes" );
            Connect( makeA, "BaseColor", 1 );
            CUnrealMaterialGraph::SNode& makeB = AddExpression( graph, 5, "MakeMaterialAttributes" );
            Connect( makeB, "BaseColor", 2 );
            Connect( makeB, "WorldPositionOffset", 3 );
            AddScalar( graph, 6, 0.25f );
            CUnrealMaterialGraph::SNode& blend = AddExpression( graph, 7, "BlendMaterialAttributes" );
            Connect( blend, "A", 4 );
            Connect( blend, "B", 5 );
            Connect( blend, "Alpha", 6 );
            SetProperty( blend, "VertexAttributeBlendType", CORE::CString( "EMaterialAttributeBlend::UseB" ) );
            SetOutput( graph, "MaterialAttributes", 7 );
            CUnrealMaterialGraphEvaluator::SValue value;
            ASSERT_TRUE( EvaluateOutput( material, "BaseColor", value ) && 3 == value.count );
            ASSERT_TRUE( Near( value.v[ 0 ], 0.75f ) && Near( value.v[ 1 ], 0.0f ) && Near( value.v[ 2 ], 0.25f ) );
            ASSERT_TRUE( EvaluateOutput( material, "WorldPositionOffset", value ) && Near( value.v[ 2 ], 10.0f ) );
            ASSERT_TRUE( EvaluateOutput( material, "Roughness", value ) && Near( value.v[ 0 ], 0.5f ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialData: GetMaterialAttributes gives the attribute of its GUID as output 1" )
        try
        {
            CUnrealResolvedMaterial material;
            CUnrealMaterialGraph& graph = material.graph;
            AddMake( graph );
            CUnrealMaterialGraph::SNode& get = AddExpression( graph, 5, "GetMaterialAttributes" );
            SetGuids( get, "AttributeGetTypes", "Specular" );
            Connect( get, "MaterialAttributes", 3 );
            SetOutput( graph, "Metallic", 5, 1 );
            CUnrealMaterialGraphEvaluator::SValue value;
            ASSERT_TRUE( EvaluateOutput( material, "Metallic", value ) && Near( value.v[ 0 ], 0.9f ) );
            SetOutput( graph, "Metallic", 5, 0 );
            ASSERT_FALSE( EvaluateOutput( material, "Metallic", value ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialData: a function instance overrides a scalar of its base function, also in the functions it calls" )
        try
        {
            CUnrealResolvedMaterial material;
            CUnrealMaterialGraph& graph = material.graph;
            // the inner function: Amount * 2
            CUnrealMaterialGraph& inner = graph.functions[ InnerFunctionPath ];
            inner.path = InnerFunctionPath;
            CUnrealMaterialGraph::SNode& innerAmount = AddExpression( inner, 1, "ScalarParameter" );
            SetProperty( innerAmount, "ParameterName", CORE::CString( "Amount" ) );
            SetProperty( innerAmount, "DefaultValue", 1.0f );
            CUnrealMaterialGraph::SNode& twice = AddExpression( inner, 2, "Multiply" );
            Connect( twice, "A", 1 );
            SetProperty( twice, "ConstB", 2.0f );
            CUnrealMaterialGraph::SNode& innerOutput = AddExpression( inner, 3, "FunctionOutput" );
            Connect( innerOutput, "A", 2 );
            // the instance: Amount + the inner function, with Amount 3
            CUnrealMaterialGraph& function = graph.functions[ FunctionPath ];
            function.path = FunctionPath;
            function.basePath = "/Game/Functions/MF_Base.MF_Base";
            function.overrides[ "Amount" ].push_back( 3.0f );
            CUnrealMaterialGraph::SNode& amount = AddExpression( function, 1, "ScalarParameter" );
            SetProperty( amount, "ParameterName", CORE::CString( "Amount" ) );
            SetProperty( amount, "DefaultValue", 1.0f );
            CUnrealMaterialGraph::SNode& call = AddExpression( function, 2, "MaterialFunctionCall" );
            call.properties.AddChild( "MaterialFunction" )->SetAttribute( "path", CORE::CString( InnerFunctionPath ) );
            CUnrealMaterialGraph::SNode& sum = AddExpression( function, 3, "Add" );
            Connect( sum, "A", 1 );
            Connect( sum, "B", 2 );
            CUnrealMaterialGraph::SNode& output = AddExpression( function, 4, "FunctionOutput" );
            Connect( output, "A", 3 );
            // the material calls the instance and, directly, the inner function
            CUnrealMaterialGraph::SNode& materialCall = AddExpression( graph, 1, "MaterialFunctionCall" );
            materialCall.properties.AddChild( "MaterialFunction" )->SetAttribute( "path", CORE::CString( FunctionPath ) );
            CUnrealMaterialGraph::SNode& innerCall = AddExpression( graph, 2, "MaterialFunctionCall" );
            innerCall.properties.AddChild( "MaterialFunction" )->SetAttribute( "path", CORE::CString( InnerFunctionPath ) );
            SetOutput( graph, "EmissiveColor", 1 );
            SetOutput( graph, "Roughness", 2 );
            CUnrealMaterialGraphEvaluator::SValue value;
            ASSERT_TRUE( EvaluateOutput( material, "EmissiveColor", value ) && Near( value.v[ 0 ], 9.0f ) );    // 3 + 3 * 2
            ASSERT_TRUE( EvaluateOutput( material, "Roughness", value ) && Near( value.v[ 0 ], 2.0f ) );        // 1 * 2: no instance
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialData: a curve atlas row parameter is the colour of its row of a 4 x 2 atlas at the input time" )
        try
        {
            CUnrealResolvedMaterial material;
            CUnrealMaterialGraph& graph = material.graph;
            AddScalar( graph, 1, 0.6f );
            CUnrealMaterialGraph::SNode& row = AddExpression( graph, 2, "CurveAtlasRowParameter" );
            SetProperty( row, "ParameterName", CORE::CString( "Row" ) );
            Connect( row, "InputTime", 1 );
            SetOutput( graph, "BaseColor", 2 );
            CUnrealMaterialGraphEvaluator::SValue value;
            ASSERT_FALSE( EvaluateOutput( material, "BaseColor", value ) );     // no row of the instance
            material.atlasPaths[ "Row" ] = AtlasPath;
            material.atlasRows[ "Row" ] = 0.75;                                 // row 1 of 2
            ASSERT_TRUE( EvaluateOutput( material, "BaseColor", value ) && 4 == value.count );
            ASSERT_TRUE( Near( value.v[ 0 ], 0.5f ) && Near( value.v[ 1 ], 1.0f ) && Near( value.v[ 2 ], 0.5f ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
