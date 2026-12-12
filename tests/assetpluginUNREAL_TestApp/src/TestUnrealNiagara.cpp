/*
 *  assetpluginUNREAL_TestApp: the tests of the reading of Niagara effects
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

#include <cmath>
#include <cstring>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H
#include "assetpluginUNREAL_CUnrealNiagaraValue.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAVALUE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H
#include "assetpluginUNREAL_CUnrealNiagaraParameterStore.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAPARAMETERSTORE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#include "assetpluginUNREAL_CUnrealMaterialGraphEvaluator.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALGRAPHEVALUATOR_H ? */

#include "TestUnrealNiagara.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

typedef CUnrealMaterialGraph::SNode TGraphNode;

/** A node of a synthetic material graph */
static TGraphNode&
AddNode( CUnrealMaterialGraph& graph, Int32 index, const char* className )
{
    TGraphNode& node = graph.nodes[ index ];
    node.className = className;
    node.name = CORE::CString( className ) + "_" + CORE::Int32ToString( index );
    return node;
}

/** Connects an input of a node (or of the material when 'node' is NULL) to output 0 of the expression 'from' */
static void
Connect( CUnrealMaterialGraph& graph, TGraphNode* node, const char* input, Int32 from )
{
    CUnrealMaterialGraph::SLink link;
    link.node = from;
    link.outputIndex = 0;
    if ( GUCEF_NULL == node )
        graph.outputs[ input ] = link;
    else
        node->inputs[ input ] = link;
}

/** A property of a node with a value */
static void
SetProperty( TGraphNode& node, const char* name, const CORE::CString& value )
{
    CORE::CDataNode* child = node.properties.AddChild( name );
    child->SetValue( value );
}

/** A texture whose colour is its coordinate: red u, green v */
class CCoordinateTexture : public CUnrealMaterialGraphEvaluator::CITextureSampler
{
    public:
    virtual bool Sample( const CORE::CString&, Float32 u, Float32 v, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        rgba[ 0 ] = u;
        rgba[ 1 ] = v;
        rgba[ 2 ] = 0.0f;
        rgba[ 3 ] = 1.0f;
        return true;
    }
};

/** Samples no texture */
class CNoTextures : public CUnrealMaterialGraphEvaluator::CITextureSampler
{
    public:
    virtual bool Sample( const CORE::CString&, Float32, Float32, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        rgba[ 0 ] = rgba[ 1 ] = rgba[ 2 ] = rgba[ 3 ] = 0.0f;
        return false;
    }
};

namespace {

typedef CUnrealNiagaraValue V;

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1e-3f )
{
    return std::fabs( a - b ) <= tolerance;
}

/** A parameter of a store as the property reader gives it: an element of SortedParameterOffsets */
void
AddParameter( CORE::CDataNode& sorted, const char* name, const char* typeName, Int32 offset )
{
    CORE::CDataNode element( "element" );
    element.SetAttribute( "name", name );
    element.SetAttribute( "typeName", typeName );
    element.SetAttribute( "offset", CORE::Int32ToString( offset ) );
    sorted.AddChild( element );
}

/** Appends the little endian bytes of a value to ParameterData as elements of a byte array */
void
AddBytes( CORE::CDataNode& data, const void* value )
{
    UInt8 bytes[ 4 ];
    std::memcpy( bytes, value, 4 );
    for ( UInt32 b=0; b<4; ++b )
    {
        CORE::CDataNode element( "element" );
        element.SetValue( CORE::UInt32ToString( bytes[ b ] ) );
        data.AddChild( element );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealNiagaraTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Niagara" );

    GUCEF_TESTFW_TESTCASE( "Niagara value: a constant and a random range become a constant and a random-between curve" )
    try
    {
        const V constant = V::Scalar( 3.0f );
        ASSERT_TRUE( constant.known && constant.IsConstantOverTime() && !constant.IsRandom() );
        ASSERT_TRUE( Near( constant.ToCurve( 0 ).GetAverage(), 3.0f ) );

        const Float32 low[ 1 ] = { 1.0f };
        const Float32 high[ 1 ] = { 2.0f };
        const V range = V::Random( 1, low, high );
        ASSERT_TRUE( range.IsRandom() && range.IsConstantOverTime() );
        const ASSETCONVERTER::CAssetParticleCurve curve = range.ToCurve( 0 );
        ASSERT_TRUE( Near( curve.GetMaximum(), 2.0f ) && Near( curve.GetAverage(), 1.5f ) );

        // a range times a constant scales both ends; a sum of ranges adds the ends
        const V doubled = V::Combine( range, V::Scalar( 2.0f ), V::OPERATION_MULTIPLY );
        ASSERT_TRUE( Near( doubled.GetLow( 0, 0 ), 2.0f ) && Near( doubled.GetHigh( 0, 0 ), 4.0f ) );
        const V sum = V::Combine( range, range, V::OPERATION_ADD );
        ASSERT_TRUE( Near( sum.GetLow( 0, 0 ), 2.0f ) && Near( sum.GetHigh( 0, 0 ), 4.0f ) );

        // an unknown operand makes the result unknown
        ASSERT_FALSE( V::Combine( range, V::Unknown( "test" ), V::OPERATION_ADD ).known );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara value: the particle age ramp and a curve sampled by it become a curve over the lifetime" )
    try
    {
        const V age = V::Ramp( V::DOMAIN_PARTICLE_AGE );
        ASSERT_FALSE( age.IsConstantOverTime() );
        const V scaled = V::Combine( age, V::Scalar( 10.0f ), V::OPERATION_MULTIPLY );
        const ASSETCONVERTER::CAssetParticleCurve overLife = scaled.ToCurve( 0 );
        ASSERT_TRUE( Near( overLife.GetAverageAt( 0.0f ), 0.0f, 0.05f ) && Near( overLife.GetAverageAt( 0.5f ), 5.0f, 0.05f ) && Near( overLife.GetAverageAt( 1.0f ), 10.0f, 0.05f ) );

        // a falling table (a curve data interface) sampled at the age
        GUCEF::vector< Float32 > table;
        table.push_back( 4.0f );
        table.push_back( 2.0f );
        table.push_back( 0.0f );
        const V falling = V::Curve( 1, table, 0.0f, 1.0f );
        ASSERT_TRUE( falling.isCurve );
        const ASSETCONVERTER::CAssetParticleCurve sampled = falling.SampleCurve( age ).ToCurve( 0 );
        ASSERT_TRUE( Near( sampled.GetAverageAt( 0.0f ), 4.0f, 0.05f ) && Near( sampled.GetAverageAt( 0.25f ), 3.0f, 0.05f ) && Near( sampled.GetAverageAt( 1.0f ), 0.0f, 0.05f ) );

        // a linear curve needs no more than its two end keys
        ASSERT_TRUE( sampled.curveMax.size() <= 3 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara value: colours become a colour, random colours or a gradient" )
    try
    {
        const Float32 red[ 4 ] = { 1.0f, 0.0f, 0.0f, 0.5f };
        const Float32 blue[ 4 ] = { 0.0f, 0.0f, 1.0f, 1.0f };
        const V colour = V::Constant( 4, red );
        ASSETCONVERTER::CAssetParticleGradient gradient = colour.ToGradient();
        Float32 rgba[ 4 ] = { 0, 0, 0, 0 };
        gradient.GetAverageAt( 0.5f, rgba );
        ASSERT_TRUE( Near( rgba[ 0 ], 1.0f ) && Near( rgba[ 2 ], 0.0f ) && Near( rgba[ 3 ], 0.5f ) );

        // a colour over the age, from red to blue
        const V fade = V::Lerp( V::Constant( 4, red ), V::Constant( 4, blue ), V::Ramp( V::DOMAIN_PARTICLE_AGE ) );
        gradient = fade.ToGradient();
        gradient.GetAverageAt( 1.0f, rgba );
        ASSERT_TRUE( Near( rgba[ 0 ], 0.0f, 0.05f ) && Near( rgba[ 2 ], 1.0f, 0.05f ) && Near( rgba[ 3 ], 1.0f, 0.05f ) );
        gradient.GetAverageAt( 0.0f, rgba );
        ASSERT_TRUE( Near( rgba[ 0 ], 1.0f, 0.05f ) && Near( rgba[ 3 ], 0.5f, 0.05f ) );

        // three components: alpha is 1
        const V rgb = V::Constant( 3, blue );
        rgb.ToGradient().GetAverageAt( 0.0f, rgba );
        ASSERT_TRUE( Near( rgba[ 2 ], 1.0f ) && Near( rgba[ 3 ], 1.0f ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Niagara parameter store: floats, vectors, booleans and enumerations by name, without case" )
    try
    {
        CORE::CDataNode store( "InstanceParamStore" );
        CORE::CDataNode sorted( "SortedParameterOffsets" );
        AddParameter( sorted, "User.Size", "NiagaraFloat", 0 );
        AddParameter( sorted, "User.Tint", "LinearColor", 4 );
        AddParameter( sorted, "User.Enabled", "NiagaraBool", 20 );
        AddParameter( sorted, "User.Mode", "ENiagaraExecutionState", 24 );
        store.AddChild( sorted );
        CORE::CDataNode data( "ParameterData" );
        const Float32 size = 2.5f;
        const Float32 tint[ 4 ] = { 0.25f, 0.5f, 0.75f, 1.0f };
        const Int32 enabled = 1;
        const Int32 mode = 3;
        AddBytes( data, &size );
        for ( UInt32 c=0; c<4; ++c )
            AddBytes( data, &tint[ c ] );
        AddBytes( data, &enabled );
        AddBytes( data, &mode );
        store.AddChild( data );

        CUnrealNiagaraParameterStore parameters;
        ASSERT_TRUE( parameters.Read( store ) );
        ASSERT_TRUE( 4 == parameters.GetParameters().size() );
        Float32 values[ 4 ] = { 0, 0, 0, 0 };
        ASSERT_TRUE( parameters.GetFloats( "User.Size", 1, values ) && Near( values[ 0 ], 2.5f ) );
        ASSERT_TRUE( parameters.GetFloats( "user.tint", 4, values ) && Near( values[ 0 ], 0.25f ) && Near( values[ 3 ], 1.0f ) );
        ASSERT_TRUE( parameters.GetFloats( "User.Enabled", 1, values ) && Near( values[ 0 ], 1.0f ) );
        ASSERT_TRUE( parameters.GetFloats( "User.Mode", 1, values ) && Near( values[ 0 ], 3.0f ) );
        ASSERT_FALSE( parameters.GetFloats( "User.Missing", 1, values ) );

        // a store without parameters is not read
        CUnrealNiagaraParameterStore empty;
        ASSERT_FALSE( empty.Read( CORE::CDataNode( "InstanceParamStore" ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: the colour and the opacity of a particle material evaluate over the quad" )
        try
        {
            // emissive = Tint * particle colour; opacity = saturate( 1 - distance( uv, (0.5, 0.5) ) * 2 )
            CUnrealResolvedMaterial material;
            CUnrealMaterialGraph& graph = material.graph;
            TGraphNode& tint = AddNode( graph, 1, "VectorParameter" );
            SetProperty( tint, "ParameterName", "Tint" );
            AddNode( graph, 2, "ParticleColor" );
            TGraphNode& emissive = AddNode( graph, 3, "Multiply" );
            Connect( graph, &emissive, "A", 1 );
            Connect( graph, &emissive, "B", 2 );
            AddNode( graph, 4, "TextureCoordinate" );
            TGraphNode& centre = AddNode( graph, 5, "Constant2Vector" );
            SetProperty( centre, "R", "0.5" );
            SetProperty( centre, "G", "0.5" );
            TGraphNode& distance = AddNode( graph, 6, "Distance" );
            Connect( graph, &distance, "A", 4 );
            Connect( graph, &distance, "B", 5 );
            TGraphNode& doubled = AddNode( graph, 7, "Multiply" );
            Connect( graph, &doubled, "A", 6 );
            SetProperty( doubled, "ConstB", "2" );
            TGraphNode& inverted = AddNode( graph, 8, "OneMinus" );
            Connect( graph, &inverted, "Input", 7 );
            TGraphNode& opacity = AddNode( graph, 9, "Saturate" );
            Connect( graph, &opacity, "Input", 8 );
            Connect( graph, GUCEF_NULL, "EmissiveColor", 3 );
            Connect( graph, GUCEF_NULL, "Opacity", 9 );
            const CUnrealResolvedMaterial::SColour colour = { 2.0, 1.0, 0.5, 1.0 };
            material.colours[ "Tint" ] = colour;

            CNoTextures textures;
            CUnrealMaterialGraphEvaluator evaluator( material, textures );
            const Float32 particle[ 4 ] = { 0.5f, 1.0f, 1.0f, 1.0f };
            evaluator.SetParticleColour( particle );
            ASSERT_TRUE( evaluator.HasOutput( "EmissiveColor" ) && evaluator.HasOutput( "Opacity" ) && !evaluator.HasOutput( "BaseColor" ) );
            CUnrealMaterialGraphEvaluator::SValue value;
            ASSERT_TRUE( evaluator.Evaluate( "EmissiveColor", 0.5f, 0.5f, value ) );
            ASSERT_TRUE( Near( value.Get( 0 ), 1.0f ) && Near( value.Get( 1 ), 1.0f ) && Near( value.Get( 2 ), 0.5f ) );
            ASSERT_TRUE( evaluator.Evaluate( "Opacity", 0.5f, 0.5f, value ) && Near( value.Get( 0 ), 1.0f ) );
            ASSERT_TRUE( evaluator.Evaluate( "Opacity", 0.5f, 0.25f, value ) && Near( value.Get( 0 ), 0.5f ) );
            ASSERT_TRUE( evaluator.Evaluate( "Opacity", 0.0f, 0.0f, value ) && Near( value.Get( 0 ), 0.0f ) );
            ASSERT_TRUE( evaluator.GetUnsupported().empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: a colour default is read by member, and an unknown expression stops the evaluation" )
        try
        {
            // a vector parameter that the material does not set: its default, a FLinearColor as the property reader stores it
            CUnrealResolvedMaterial material;
            TGraphNode& tint = AddNode( material.graph, 1, "VectorParameter" );
            SetProperty( tint, "ParameterName", "Unset" );
            CORE::CDataNode* defaults = tint.properties.AddChild( "DefaultValue" );
            defaults->SetAttribute( "r", "0.25" );
            defaults->SetAttribute( "g", "0.5" );
            defaults->SetAttribute( "b", "0.75" );
            defaults->SetAttribute( "a", "1" );
            Connect( material.graph, GUCEF_NULL, "EmissiveColor", 1 );
            AddNode( material.graph, 2, "SceneTexture" );
            Connect( material.graph, GUCEF_NULL, "Opacity", 2 );

            CNoTextures textures;
            CUnrealMaterialGraphEvaluator evaluator( material, textures );
            CUnrealMaterialGraphEvaluator::SValue value;
            ASSERT_TRUE( evaluator.Evaluate( "EmissiveColor", 0.5f, 0.5f, value ) );
            ASSERT_TRUE( Near( value.Get( 0 ), 0.25f ) && Near( value.Get( 1 ), 0.5f ) && Near( value.Get( 2 ), 0.75f ) );
            ASSERT_FALSE( evaluator.Evaluate( "Opacity", 0.5f, 0.5f, value ) );
            ASSERT_FALSE( evaluator.GetUnsupported().empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: a flipbook sample reads the frame of the sheet being evaluated, the texture coordinate is within the frame" )
        try
        {
            CUnrealResolvedMaterial material;
            TGraphNode& flipbook = AddNode( material.graph, 1, "TextureSampleParameterSubUV" );
            CORE::CDataNode* texture = flipbook.properties.AddChild( "Texture" );
            texture->SetAttribute( "path", "/Game/Fx/T_Sheet.T_Sheet" );
            Connect( material.graph, GUCEF_NULL, "EmissiveColor", 1 );
            AddNode( material.graph, 2, "TextureCoordinate" );
            Connect( material.graph, GUCEF_NULL, "Opacity", 2 );

            CCoordinateTexture textures;
            CUnrealMaterialGraphEvaluator evaluator( material, textures );
            evaluator.SetSheet( 2, 2 );
            CUnrealMaterialGraphEvaluator::SValue value;
            // (0.75, 0.25) of the sheet: the centre of the frame in column 1, row 0
            ASSERT_TRUE( evaluator.Evaluate( "EmissiveColor", 0.75f, 0.25f, value ) );
            ASSERT_TRUE( Near( value.Get( 0 ), 0.75f ) && Near( value.Get( 1 ), 0.25f ) );
            ASSERT_TRUE( evaluator.Evaluate( "Opacity", 0.75f, 0.25f, value ) && Near( value.Get( 0 ), 0.5f ) && Near( value.Get( 1 ), 0.5f ) );
            ASSERT_TRUE( evaluator.UsesSheet() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: the engine flipbook function samples the frame of its phase" )
        try
        {
            CUnrealResolvedMaterial material;
            TGraphNode& call = AddNode( material.graph, 1, "MaterialFunctionCall" );
            call.properties.AddChild( "MaterialFunction" )->SetAttribute( "path", "/Engine/Functions/Engine_MaterialFunctions02/Texturing/FlipBook.FlipBook" );
            call.properties.AddChild( "FunctionOutputs" )->AddChild( "Item" )->AddChild( "Output" )->AddChild( "OutputName" )->SetValue( "RGB" );
            TGraphNode& texture = AddNode( material.graph, 2, "TextureObject" );
            texture.properties.AddChild( "Texture" )->SetAttribute( "path", "/Game/Fx/T_Sheet.T_Sheet" );
            TGraphNode& phase = AddNode( material.graph, 3, "Constant" );
            SetProperty( phase, "R", "0.6" );
            TGraphNode& rows = AddNode( material.graph, 4, "Constant" );
            SetProperty( rows, "R", "2" );
            TGraphNode& columns = AddNode( material.graph, 5, "Constant" );
            SetProperty( columns, "R", "2" );
            // the inputs of a call are named by inputName, as the graph reader fills it
            static const char* const inputs[] = { "Texture", "Animation Phase (0-1)", "Number of Rows", "Number of Columns" };
            for ( Int32 i=0; i<4; ++i )
            {
                Connect( material.graph, &call, inputs[ i ], i + 2 );
                call.inputs[ inputs[ i ] ].inputName = inputs[ i ];
            }
            Connect( material.graph, GUCEF_NULL, "EmissiveColor", 1 );

            CCoordinateTexture textures;
            CUnrealMaterialGraphEvaluator evaluator( material, textures );
            CUnrealMaterialGraphEvaluator::SValue value;
            // phase 0.6 of 4 frames: frame 2, column 0 and row 1; the centre of the quad is (0.25, 0.75) of the texture
            ASSERT_TRUE( evaluator.Evaluate( "EmissiveColor", 0.5f, 0.5f, value ) );
            ASSERT_TRUE( 3 == value.count && Near( value.Get( 0 ), 0.25f ) && Near( value.Get( 1 ), 0.75f ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
