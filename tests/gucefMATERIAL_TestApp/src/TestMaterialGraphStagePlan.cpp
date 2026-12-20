/*
 *  gucefMATERIAL_TestApp: Tests of the plan for a compiler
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

#ifndef GUCEF_MATERIAL_H
#include "gucefMATERIAL.h"
#define GUCEF_MATERIAL_H
#endif /* GUCEF_MATERIAL_H ? */

#include "TestMaterialSampler.h"
#include "TestMaterialSupport.h"
#include "TestMaterialGraphStagePlan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::MATERIAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Values that are in the domain of every op, different for each operand and component */
Int32
Operand( CMaterialGraph& graph, UInt32 index, UInt32 width )
{
    static const Float32 values[ 6 ][ 4 ] = { { 0.35f, 0.62f, 0.18f, 0.8f }, { 0.55f, 0.27f, 0.91f, 0.4f }, { 0.75f, 0.45f, 0.6f, 0.3f }, { 1.5f, 1.25f, 1.75f, 2.0f }, { 2.5f, 2.25f, 2.75f, 3.0f }, { 0.2f, 0.3f, 0.4f, 0.5f } };
    return graph.AddConstant( values[ index % 6 ], width );
}

/** Adds the op with constant operands, with the first set of operand widths that the op takes; -1 when it takes none */
Int32
AddWithConstants( CMaterialGraph& graph, Int32 op )
{
    CORE::CDataNode attributes;
    if ( CMaterialGraph::OP_SWIZZLE == op )
        attributes.SetAttribute( "mask", "yx1" );
    if ( CMaterialGraph::OP_TRANSFORM == op )
    {
        attributes.SetAttribute( "from", "tangent" );
        attributes.SetAttribute( "to", "world" );
    }
    if ( CMaterialGraph::OP_COLOURSPACE == op )
    {
        attributes.SetAttribute( "from", "rgb" );
        attributes.SetAttribute( "to", "hsv" );
    }
    const CORE::CString name = CMaterialGraph::GetOpName( op );
    for ( UInt32 count=1; count<=5; ++count )
    {
        UInt32 combinations = 1;
        for ( UInt32 i=0; i<count; ++i )
            combinations *= 4;
        for ( UInt32 c=0; c<combinations; ++c )
        {
            // the widest operands first
            GUCEF::vector< UInt32 > widths;
            UInt32 rest = combinations - 1 - c;
            for ( UInt32 i=0; i<count; ++i, rest /= 4 )
                widths.push_back( 1 + rest % 4 );
            const UInt32 width = CMaterialGraph::WidthOf( name, widths, attributes );
            if ( 0 == width )
                continue;
            GUCEF::vector< Int32 > in;
            for ( UInt32 i=0; i<count; ++i )
                in.push_back( Operand( graph, i, widths[ i ] ) );
            return graph.AddNode( name, in, width, &attributes );
        }
    }
    return -1;
}

const char*
OutputOfWidth( UInt32 width )
{
    return 1 == width ? "roughness" : "baseColor";
}

UInt32
NeedsOf( const char* op, const char* attribute = GUCEF_NULL, const char* value = GUCEF_NULL )
{
    CMaterialGraph::SNode node;
    node.op = op;
    if ( GUCEF_NULL != attribute )
        node.attributes.SetAttribute( attribute, value );
    return CMaterialGraphStagePlan::GetNeedsOfNode( node );
}

}

void
PerformMaterialGraphStagePlanTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "MaterialGraphStagePlan" );
    typedef CMaterialGraphStagePlan TPlan;

    GUCEF_TESTFW_TESTCASE( "MaterialGraphStagePlan: every op with constant operands is a constant with the value of the evaluator" )
    try
    {
        UInt32 folded = 0;
        for ( Int32 op=0; op<CMaterialGraph::OP_COUNT; ++op )
        {
            if ( !TPlan::IsFoldable( op ) )
                continue;
            CMaterialGraph g;
            const Int32 node = AddWithConstants( g, op );
            ASSERT_TRUE( node >= 0 );
            const UInt32 width = g.nodes[ node ].width;

            CTestSampler sampler;
            CMaterialGraph alone( g );
            alone.outputs[ "value" ] = node;
            CMaterialGraphEvaluator evaluator( alone, sampler );
            Float32 expected[ 4 ];
            UInt32 expectedWidth = 0;
            ASSERT_TRUE( evaluator.Evaluate( "value", CMaterialGraphEvaluator::SContext(), expected, expectedWidth ) && expectedWidth == width );

            // the first component, or three of them, are an output
            g.outputs[ OutputOfWidth( width ) ] = 1 == width || 3 == width ? node : Swz( g, node, 2 == width ? "xy0" : "xyz" );
            TPlan plan;
            CORE::CString problem;
            const bool isBuilt = plan.Build( g, problem );
            if ( !isBuilt )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphStagePlan tests: " << CMaterialGraph::GetOpName( op ) << ": " << problem );
            ASSERT_TRUE( isBuilt );
            Float32 value[ 4 ];
            ASSERT_TRUE( plan.GetConstant( node, value ) );
            for ( UInt32 c=0; c<width; ++c )
                ASSERT_TRUE( Near( expected[ c ], value[ c ], 1e-5f ) );

            TPlan::TNameVector outputs;
            TPlan::TNodeIdVector nodes;
            UInt32 needs = 1;
            plan.GetStageOutputs( CMaterialGraph::STAGE_PIXEL, outputs );
            plan.GetNodes( outputs, nodes, needs );
            ASSERT_TRUE( 1 == outputs.size() && 1 == nodes.size() && 0 == needs );
            ++folded;
        }
        ASSERT_TRUE( folded > 50 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphStagePlan: a value that is not finite stays a node" )
    try
    {
        CMaterialGraph g;
        const Int32 zero = K1( g, 0.0f );
        const Int32 divided = Op( g, "div", Ids( K1( g, 1.0f ), zero ) );
        g.outputs[ "roughness" ] = divided;
        TPlan plan;
        CORE::CString problem;
        Float32 value[ 4 ];
        ASSERT_TRUE( plan.Build( g, problem ) );
        ASSERT_FALSE( plan.GetConstant( divided, value ) );
        ASSERT_TRUE( "div" == plan.GetGraph().nodes[ divided ].op );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphStagePlan: every op folds, is a value or a scene input with needs, or has no CPU value" )
    try
    {
        for ( Int32 op=0; op<CMaterialGraph::OP_COUNT; ++op )
        {
            CMaterialGraph::SNode node;
            node.op = CMaterialGraph::GetOpName( op );
            const UInt32 needs = TPlan::GetNeedsOfNode( node );
            const bool isValue = CMaterialGraph::OP_CONST == op || CMaterialGraph::OP_BOOL == op || CMaterialGraph::OP_PARAM == op || CMaterialGraph::OP_COLLECTIONPARAM == op;
            const bool hasNoValue = CMaterialGraph::OP_CUSTOM == op || CMaterialGraph::OP_TRANSFORM == op;
            const bool isDerivative = CMaterialGraph::OP_DDX == op || CMaterialGraph::OP_DDY == op;
            if ( TPlan::IsFoldable( op ) )
                ASSERT_TRUE( isDerivative || CMaterialGraph::OP_TRANSFORM == op || 0 == needs );
            else
                ASSERT_TRUE( isValue || hasNoValue || 0 != needs );
        }
        ASSERT_TRUE( TPlan::NEED_UV0 == NeedsOf( "texCoord" ) );
        ASSERT_TRUE( ( TPlan::NEED_UV0 << 3 ) == NeedsOf( "texCoord", "set", "3" ) );
        ASSERT_TRUE( TPlan::NEED_WORLDPOSITION == NeedsOf( "worldPosition" ) );
        ASSERT_TRUE( TPlan::NEED_WORLDPOSITIONNOOFFSETS == NeedsOf( "worldPosition", "kind", "noOffsets" ) );
        ASSERT_TRUE( ( TPlan::NEED_WORLDPOSITION | TPlan::NEED_CAMERAPOSITION ) == NeedsOf( "worldPosition", "kind", "cameraRelative" ) );
        ASSERT_TRUE( TPlan::NEED_OBJECTMATRIX == NeedsOf( "objectPosition" ) );
        ASSERT_TRUE( 0 != ( TPlan::NEED_OBJECTBOUNDS & NeedsOf( "objectPosition", "kind", "boundsCenter" ) ) );
        ASSERT_TRUE( ( TPlan::NEED_NORMAL | TPlan::NEED_TANGENT ) == NeedsOf( "transform", "from", "tangent" ) );
        ASSERT_TRUE( TPlan::NEED_OBJECTMATRIX == NeedsOf( "transform", "to", "local" ) );
        ASSERT_TRUE( TPlan::NEED_VIEWMATRIX == NeedsOf( "transform", "to", "view" ) );
        ASSERT_TRUE( TPlan::NEED_TEXTURES == NeedsOf( "sample2d", "mip", "level" ) );
        ASSERT_TRUE( 0 != ( TPlan::NEED_LIGHTVECTOR & NeedsOf( "pom", "outputs", "shadow" ) ) );
        ASSERT_TRUE( TPlan::NEED_SCREENPOSITION == NeedsOf( "screenPosition", "kind", "pixel" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphStagePlan: an 'if' with constant a and b is the branch that they choose, and the nodes of the others are gone" )
    try
    {
        static const Float32 switches[ 3 ] = { 1.0f, 0.5f, 0.0f };
        for ( UInt32 k=0; k<3; ++k )
        {
            CMaterialGraph g;
            const Int32 a = K1( g, switches[ k ] );
            const Int32 b = K1( g, 0.5f );
            Int32 branches[ 3 ];
            branches[ 0 ] = Op( g, "cameraPosition", TIds() );
            branches[ 1 ] = Op( g, "time", TIds() );
            branches[ 2 ] = Op( g, "vertexNormalWS", TIds() );
            const Int32 chosen = Op( g, "if", Ids( a, b, branches[ 0 ], branches[ 1 ], branches[ 2 ] ) );
            ASSERT_TRUE( chosen >= 0 );
            g.outputs[ "baseColor" ] = chosen;
            TPlan plan;
            CORE::CString problem;
            ASSERT_TRUE( plan.Build( g, problem ) );
            TPlan::TNameVector outputs( 1, "baseColor" );
            TPlan::TNodeIdVector nodes;
            UInt32 needs = 0;
            plan.GetNodes( outputs, nodes, needs );
            ASSERT_TRUE( 2 == nodes.size() && branches[ k ] == nodes[ 0 ] && chosen == nodes[ 1 ] );
            static const UInt32 expected[ 3 ] = { TPlan::NEED_CAMERAPOSITION, TPlan::NEED_TIME, TPlan::NEED_NORMAL };
            ASSERT_TRUE( expected[ k ] == needs );
            ASSERT_TRUE( ( 1 == k ? "xxx" : "xyz" ) == plan.GetGraph().nodes[ chosen ].attributes.GetAttributeValueOrChildValueByName( "mask" ).AsString() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphStagePlan: the nodes of a pass are those of its outputs, operands first" )
    try
    {
        CMaterialGraph g;
        const Int32 uv = Op( g, "texCoord", TIds() );
        const Int32 time = Op( g, "time", TIds() );
        const Int32 scaled = Op( g, "mul", Ids( uv, time ) );
        const Int32 mask = Op( g, "frac", Ids( Swz( g, scaled, "x" ) ) );
        const Int32 colour = Swz( g, scaled, "xy0" );
        const Int32 offset = Op( g, "mul", Ids( Op( g, "vertexNormalWS", TIds() ), time ) );
        g.outputs[ "opacityMask" ] = mask;
        g.outputs[ "baseColor" ] = colour;
        g.outputs[ "worldPositionOffset" ] = offset;
        g.blend = "masked";
        TPlan plan;
        CORE::CString problem;
        ASSERT_TRUE( plan.Build( g, problem ) );

        TPlan::TNameVector outputs;
        plan.GetStageOutputs( CMaterialGraph::STAGE_VERTEX, outputs );
        ASSERT_TRUE( 1 == outputs.size() && "worldPositionOffset" == outputs[ 0 ] );
        plan.GetStageOutputs( CMaterialGraph::STAGE_PIXEL, outputs );
        ASSERT_TRUE( 2 == outputs.size() );

        TPlan::TNodeIdVector nodes;
        UInt32 needs = 0;
        plan.GetNodes( TPlan::TNameVector( 1, "opacityMask" ), nodes, needs );
        ASSERT_TRUE( 5 == nodes.size() && mask == nodes.back() );
        ASSERT_TRUE( ( TPlan::NEED_UV0 | TPlan::NEED_TIME ) == needs );
        for ( size_t n=0; n<nodes.size(); ++n )
        {
            const CMaterialGraph::SNode& node = plan.GetGraph().nodes[ nodes[ n ] ];
            for ( size_t i=0; i<node.in.size(); ++i )
            {
                bool isBefore = false;
                for ( size_t b=0; b<n; ++b )
                    isBefore = isBefore || nodes[ b ] == node.in[ i ];
                ASSERT_TRUE( isBefore );
            }
        }
        plan.GetNodes( TPlan::TNameVector( 1, "metallic" ), nodes, needs );
        ASSERT_TRUE( nodes.empty() && 0 == needs );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphStagePlan: the used parameters and collection entries have places in groups of four floats" )
    try
    {
        CMaterialGraph g;
        const Float32 defaults[ 4 ] = { 1.0f, 2.0f, 3.0f, 4.0f };
        ASSERT_TRUE( g.AddParameter( "A1", "float", defaults, 1 ) );
        ASSERT_TRUE( g.AddParameter( "B3", "float3", defaults, 3 ) );
        ASSERT_TRUE( g.AddParameter( "Unused", "float4", defaults, 4 ) );
        ASSERT_TRUE( g.AddParameter( "C2", "float2", defaults, 2 ) );
        ASSERT_TRUE( g.AddParameter( "D4", "float4", defaults, 4 ) );
        const UInt32 first = g.AddCollection( "world.gupmpc", "Wetness", "float" );
        const UInt32 second = g.AddCollection( "world.gupmpc", "Wind", "float4" );
        ASSERT_TRUE( 0 == first && 1 == second );
        const Int32 a = g.AddParameterNode( "A1" ), b = g.AddParameterNode( "B3" ), c = g.AddParameterNode( "C2" ), d = g.AddParameterNode( "D4" );
        const Int32 wetness = g.AddCollectionNode( first ), wind = g.AddCollectionNode( second );
        Int32 sum = Op( g, "mul", Ids( b, a ) );
        sum = Op( g, "add", Ids( sum, Swz( g, c, "xy0" ) ) );
        sum = Op( g, "add", Ids( sum, Swz( g, d, "xyz" ) ) );
        sum = Op( g, "mul", Ids( sum, wetness ) );
        sum = Op( g, "add", Ids( sum, Swz( g, wind, "xyz" ) ) );
        g.outputs[ "baseColor" ] = sum;
        TPlan plan;
        CORE::CString problem;
        ASSERT_TRUE( plan.Build( g, problem ) );
        ASSERT_TRUE( 6 == plan.GetValues().size() );
        // 4 | 3 + 1 | 2 and the collection: 4 | 1
        ASSERT_TRUE( 20 == plan.GetValueBlockSize() );
        ASSERT_TRUE( 0 == plan.FindValueOfNode( d )->offset );
        ASSERT_TRUE( 4 == plan.FindValueOfNode( b )->offset );
        ASSERT_TRUE( 7 == plan.FindValueOfNode( a )->offset );
        ASSERT_TRUE( 8 == plan.FindValueOfNode( c )->offset );
        ASSERT_TRUE( 12 == plan.FindValueOfNode( wind )->offset && "Wind" == plan.FindValueOfNode( wind )->name && 1 == plan.FindValueOfNode( wind )->collectionIndex );
        ASSERT_TRUE( 16 == plan.FindValueOfNode( wetness )->offset );
        ASSERT_TRUE( Near( 2.0f, plan.FindValueOfNode( c )->defaults[ 1 ] ) && -1 == plan.FindValueOfNode( c )->collectionIndex );
        ASSERT_TRUE( GUCEF_NULL == plan.FindValueOfNode( sum ) );
        for ( size_t v=0; v<plan.GetValues().size(); ++v )
            ASSERT_TRUE( plan.GetValues()[ v ].offset % 4 + plan.GetValues()[ v ].width <= 4 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphStagePlan: the textures of the opacity mask come first and have their UV sets" )
    try
    {
        CMaterialGraph g;
        ASSERT_TRUE( g.AddTexture( "Colour", "2d", true ) && g.AddTexture( "Unused", "2d", true ) && g.AddTexture( "Mask", "2d", false ) );
        CORE::CDataNode set;
        set.SetAttribute( "set", "2" );
        const Int32 colour = Op( g, "sample2d", Ids( g.AddTextureNode( "Colour" ), Op( g, "texCoord", TIds() ) ) );
        const Int32 maskObject = g.AddTextureNode( "Mask" );
        const Int32 mask = Op( g, "sample2d", Ids( maskObject, Op( g, "texCoord", TIds(), &set ) ) );
        CORE::CDataNode level;
        level.SetAttribute( "mip", "level" );
        ASSERT_TRUE( g.AddTexture( "Moves", "2d", false ) );
        g.outputs[ "worldPositionOffset" ] = Swz( g, Op( g, "sample2d", Ids( g.AddTextureNode( "Moves" ), Op( g, "texCoord", TIds() ), K1( g, 0.0f ) ), &level ), "xyz" );
        g.outputs[ "baseColor" ] = Swz( g, colour, "xyz" );
        g.outputs[ "opacityMask" ] = Swz( g, mask, "x" );
        g.blend = "masked";
        TPlan plan;
        CORE::CString problem;
        ASSERT_TRUE( plan.Build( g, problem ) );
        const TPlan::TTextureVector& textures = plan.GetTextures();
        ASSERT_TRUE( 3 == textures.size() );
        ASSERT_TRUE( "Moves" == textures[ 2 ].name && textures[ 2 ].inVertexOutputs && !textures[ 0 ].inVertexOutputs && !textures[ 1 ].inVertexOutputs );
        ASSERT_TRUE( "Mask" == textures[ 0 ].name && textures[ 0 ].inOpacityMask && 4 == textures[ 0 ].uvSets && !textures[ 0 ].srgb );
        ASSERT_TRUE( "Colour" == textures[ 1 ].name && !textures[ 1 ].inOpacityMask && 1 == textures[ 1 ].uvSets && textures[ 1 ].srgb );
        ASSERT_TRUE( 0 == plan.GetTextureOfNode( mask ) && 0 == plan.GetTextureOfNode( maskObject ) && 1 == plan.GetTextureOfNode( colour ) );
        ASSERT_TRUE( -1 == plan.GetTextureOfNode( g.outputs[ "baseColor" ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphStagePlan: a graph that is not valid gives the reason and an empty plan" )
    try
    {
        CMaterialGraph g;
        g.outputs[ "baseColor" ] = 7;
        TPlan plan;
        CORE::CString problem;
        ASSERT_FALSE( plan.Build( g, problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        ASSERT_TRUE( plan.GetGraph().nodes.empty() && plan.GetValues().empty() && 0 == plan.GetValueBlockSize() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
