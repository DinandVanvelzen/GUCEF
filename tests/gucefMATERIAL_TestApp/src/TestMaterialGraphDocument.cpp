/*
 *  gucefMATERIAL_TestApp: Tests of the validation and the document of the graph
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
#include "TestMaterialGraphDocument.h"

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

void
PerformMaterialGraphDocumentTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "MaterialGraphDocument" );

    GUCEF_TESTFW_TESTCASE( "MaterialGraphDocument: Validate names a cycle, a width mismatch, an unknown op, output, parameter and texture" )
    try
    {
        CORE::CString problem;
        CMaterialGraph good = MakeSmallGraph();
        ASSERT_TRUE( good.Validate( problem ) );

        // a cycle: a node that reads itself
        CMaterialGraph cycle;
        const Int32 one = K1( cycle, 1.0f );
        const Int32 add = Op( cycle, "add", Ids( one, one ) );
        cycle.nodes[ add ].in[ 1 ] = add;
        cycle.outputs[ "roughness" ] = add;
        ASSERT_FALSE( cycle.Validate( problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        GUCEF::vector< Int32 > order;
        GUCEF::vector< Int32 > roots;
        roots.push_back( add );
        ASSERT_FALSE( cycle.GetEvaluationOrder( roots, order ) );

        // the order of a good graph has the operands first
        CMaterialGraph chain;
        const Int32 c0 = K1( chain, 1.0f );
        const Int32 c1 = Op( chain, "negate", Ids( c0 ) );
        const Int32 c2 = Op( chain, "abs", Ids( c1 ) );
        roots.clear();
        roots.push_back( c2 );
        ASSERT_TRUE( chain.GetEvaluationOrder( roots, order ) && 3 == order.size() && c0 == order[ 0 ] && c2 == order[ 2 ] );

        // a wrong node width
        CMaterialGraph wide = MakeSmallGraph();
        wide.nodes[ wide.outputs[ "baseColor" ] ].width = 2;
        ASSERT_FALSE( wide.Validate( problem ) );

        // an unknown op, an unknown output, an output of the wrong width, a parameter and a texture that are not defined
        CMaterialGraph unknownOp = MakeSmallGraph();
        unknownOp.nodes[ unknownOp.outputs[ "roughness" ] ].op = "frobnicate";
        ASSERT_FALSE( unknownOp.Validate( problem ) );
        CMaterialGraph unknownOutput = MakeSmallGraph();
        unknownOutput.outputs[ "shininess" ] = unknownOutput.outputs[ "roughness" ];
        ASSERT_FALSE( unknownOutput.Validate( problem ) );
        CMaterialGraph wrongOutput = MakeSmallGraph();
        wrongOutput.outputs[ "baseColor" ] = K2( wrongOutput, 1.0f, 2.0f );         // baseColor takes three floats or a scalar
        ASSERT_FALSE( wrongOutput.Validate( problem ) );
        CMaterialGraph scalarOutput = MakeSmallGraph();
        scalarOutput.outputs[ "baseColor" ] = scalarOutput.outputs[ "roughness" ];  // a scalar broadcasts
        ASSERT_TRUE( scalarOutput.Validate( problem ) );
        CMaterialGraph noParameter = MakeSmallGraph();
        noParameter.parameters = CORE::CDataNode( "parameters", GUCEF_DATATYPE_ARRAY );
        ASSERT_FALSE( noParameter.Validate( problem ) );
        CMaterialGraph noTexture = MakeSmallGraph();
        noTexture.textures = CORE::CDataNode( "textures", GUCEF_DATATYPE_ARRAY );
        ASSERT_FALSE( noTexture.Validate( problem ) );
        CMaterialGraph badDomain = MakeSmallGraph();
        badDomain.domain = "nonsense";
        ASSERT_FALSE( badDomain.Validate( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphDocument: Serialize and Deserialize round trip, the source axes are written only when they are not the identity" )
    try
    {
        const CMaterialGraph graph = MakeSmallGraph();
        CORE::CDataNode node( "graph", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( graph.Serialize( node ) );
        ASSERT_TRUE( "gupmatgraph" == node.GetAttributeValueOrChildValueByName( "format" ).AsString() );
        ASSERT_TRUE( GUCEF_NULL == node.FindChild( "sourceAxes" ) );            // the identity is not written: a file without axes is the identity

        CMaterialGraph back;
        ASSERT_TRUE( back.Deserialize( node ) );
        CORE::CString problem;
        ASSERT_TRUE( back.Validate( problem ) );
        ASSERT_TRUE( graph.nodes.size() == back.nodes.size() && graph.outputs == back.outputs && "Small" == back.name && back.HasIdentityAxes() );

        // the same values after the round trip
        CTestSampler sampler;
        CMaterialGraphEvaluator before( graph, sampler ), after( back, sampler );
        CMaterialGraphEvaluator::SContext context;
        context.uv[ 0 ][ 0 ] = 0.3f; context.uv[ 0 ][ 1 ] = 0.9f;
        Float32 a[ 4 ], b[ 4 ];
        UInt32 widthA = 0, widthB = 0;
        ASSERT_TRUE( before.Evaluate( "baseColor", context, a, widthA ) && after.Evaluate( "baseColor", context, b, widthB ) );
        ASSERT_TRUE( widthA == widthB && Near( a[ 0 ], b[ 0 ] ) && Near( a[ 1 ], b[ 1 ] ) && Near( a[ 2 ], b[ 2 ] ) );

        // the Unreal axes are written as nine floats and read back
        CMaterialGraph unreal = MakeSmallGraph();
        unreal.SetSourceAxes( UnrealAxes() );
        unreal.unitsPerMetre = 100.0f;
        ASSERT_FALSE( unreal.HasIdentityAxes() );
        CORE::CDataNode unrealNode( "graph", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( unreal.Serialize( unrealNode ) );
        CORE::CDataNode::TVariantVector axes;
        ASSERT_TRUE( unrealNode.GetValuesOfChildByName( "sourceAxes", axes ) && 9 == axes.size() );
        ASSERT_TRUE( Near( -1.0f, axes[ 2 ].AsFloat32( 0.0f ) ) && Near( 1.0f, axes[ 3 ].AsFloat32( 0.0f ) ) && Near( 1.0f, axes[ 7 ].AsFloat32( 0.0f ) ) );
        CMaterialGraph unrealBack;
        ASSERT_TRUE( unrealBack.Deserialize( unrealNode ) );
        ASSERT_FALSE( unrealBack.HasIdentityAxes() );
        for ( UInt32 i=0; i<9; ++i )
            ASSERT_TRUE( Near( UnrealAxes()[ i ], unrealBack.sourceAxes[ i ] ) );
        ASSERT_TRUE( Near( 100.0f, unrealBack.unitsPerMetre ) && unrealBack.Validate( problem ) );

        // a document that is not a gupmatgraph, or with axes that are not nine floats, is refused
        CORE::CDataNode foreign( "graph", GUCEF_DATATYPE_OBJECT );
        foreign.SetAttribute( "format", "other" );
        CMaterialGraph refused;
        ASSERT_FALSE( refused.Deserialize( foreign ) );
        CORE::CDataNode shortAxes( unrealNode );
        shortAxes.DelChild( "sourceAxes" );
        CORE::CDataNode::TVariantVector eight( 8, CORE::CVariant( 1.0f ) );
        shortAxes.SetValuesOfChildByName( "sourceAxes", eight );
        CMaterialGraph refusedAxes;
        ASSERT_FALSE( refusedAxes.Deserialize( shortAxes ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphDocument: source axes that are not orthonormal are refused, the kind of objectPosition is checked, sampleCube takes a level" )
    try
    {
        CORE::CString problem;
        CMaterialGraph skewed = MakeSmallGraph();
        const Float32 twice[ 9 ] = { 2.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f };
        skewed.SetSourceAxes( twice );
        ASSERT_FALSE( skewed.Validate( problem ) );
        const Float32 sheared[ 9 ] = { 1.0f, 0.0f, 0.0f, 0.70710678f, 0.70710678f, 0.0f, 0.0f, 0.0f, 1.0f };
        skewed.SetSourceAxes( sheared );
        ASSERT_FALSE( skewed.Validate( problem ) );
        CMaterialGraph good = MakeSmallGraph();
        good.SetSourceAxes( UnrealAxes() );
        ASSERT_TRUE( good.Validate( problem ) );

        CMaterialGraph position;
        CORE::CDataNode pivot( "attributes", GUCEF_DATATYPE_OBJECT );
        pivot.SetAttribute( "kind", "boundsCenter" );
        const Int32 center = Op( position, "objectPosition", TIds(), &pivot );
        ASSERT_TRUE( center >= 0 );
        position.outputs[ "emissive" ] = center;
        ASSERT_TRUE( position.Validate( problem ) );
        position.nodes[ center ].attributes.SetAttribute( "kind", "nonsense" );
        ASSERT_FALSE( position.Validate( problem ) );

        // a cube sample with a mip level takes the level as a third operand, one without takes two operands
        CMaterialGraph cube;
        cube.AddTexture( "Sky", "cube", true );
        const Int32 texture = cube.AddTextureNode( "Sky" );
        const Int32 direction = K3( cube, 0.0f, 1.0f, 0.0f );
        ASSERT_TRUE( Op( cube, "sampleCube", Ids( texture, direction ) ) >= 0 );
        ASSERT_TRUE( -1 == Op( cube, "sampleCube", Ids( texture, direction, K1( cube, 2.0f ) ) ) );
        CORE::CDataNode level( "attributes", GUCEF_DATATYPE_OBJECT );
        level.SetAttribute( "mip", "level" );
        ASSERT_TRUE( Op( cube, "sampleCube", Ids( texture, direction, K1( cube, 2.0f ) ), &level ) >= 0 );
        ASSERT_TRUE( -1 == Op( cube, "sampleCube", Ids( texture, direction ), &level ) );

        // speedTreeWind: position, normal, wind (direction and strength), time and one to eight blocks of four give a position offset
        CMaterialGraph wind;
        const Int32 p = K3( wind, 0.0f, 0.0f, 0.0f ), nrm = K3( wind, 0.0f, 1.0f, 0.0f );
        const Float32 windValue[ 4 ] = { 1.0f, 0.0f, 0.0f, 0.5f };
        const Int32 w4 = wind.AddConstant( windValue, 4 );
        const Int32 time = K1( wind, 0.0f );
        ASSERT_TRUE( -1 == Op( wind, "speedTreeWind", Ids( p, nrm, w4, time ) ) );                  // at least one block
        const Int32 block = wind.AddConstant( windValue, 4 );
        const Int32 offset = Op( wind, "speedTreeWind", Ids( p, nrm, w4, time, block ) );
        ASSERT_TRUE( offset >= 0 && 3 == wind.nodes[ offset ].width );
        ASSERT_TRUE( -1 == Op( wind, "speedTreeWind", Ids( p, nrm, p, time, block ) ) );            // the wind is four floats
        wind.outputs[ "worldPositionOffset" ] = offset;
        ASSERT_TRUE( wind.Validate( problem ) );
        CTestSampler sampler;
        CMaterialGraphEvaluator evaluator( wind, sampler );
        Float32 out[ 4 ];
        UInt32 width = 0;
        ASSERT_TRUE( evaluator.Evaluate( "worldPositionOffset", CMaterialGraphEvaluator::SContext(), out, width ) && 3 == width );
        ASSERT_TRUE( Near( 0.0f, out[ 0 ] ) && evaluator.GetProblems().empty() );                   // the root stays where it is

        // a vertex at the top of a trunk of one metre along x bends about the axis across the wind, which goes along z
        const Float32 along[ 4 ] = { 0.0f, 0.0f, 1.0f, 0.5f };
        CMaterialGraph bend;
        const Int32 bent = Op( bend, "speedTreeWind", Ids( K3( bend, 1.0f, 0.0f, 0.0f ), K3( bend, 0.0f, 1.0f, 0.0f ), bend.AddConstant( along, 4 ), K1( bend, 0.0f ), bend.AddConstant( windValue, 4 ) ) );
        bend.outputs[ "worldPositionOffset" ] = bent;
        CMaterialGraphEvaluator bendEvaluator( bend, sampler );
        ASSERT_TRUE( bendEvaluator.Evaluate( "worldPositionOffset", CMaterialGraphEvaluator::SContext(), out, width ) && 3 == width );
        ASSERT_TRUE( Near( cosf( 0.25f ) - 1.0f, out[ 0 ] ) && Near( 0.0f, out[ 1 ] ) && Near( sinf( 0.25f ), out[ 2 ] ) && bendEvaluator.GetProblems().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphDocument: the affected surface properties of a decal graph default to all, are written and read back" )
    try
    {
        CMaterialGraph graph = MakeSmallGraph();
        ASSERT_TRUE( CMaterialGraph::DECAL_AFFECTS_ALL == graph.GetDecalAffects() );              // no "affects": every property
        ASSERT_TRUE( 63 == CMaterialGraph::DECAL_AFFECTS_ALL );

        const UInt32 affects = CMaterialGraph::DECAL_AFFECTS_NORMAL | CMaterialGraph::DECAL_AFFECTS_EMISSIVE;
        graph.SetDecalAffects( affects );
        ASSERT_TRUE( affects == graph.GetDecalAffects() );

        CORE::CDataNode node( "graph", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( graph.Serialize( node ) );
        ASSERT_TRUE( GUCEF_NULL != node.FindChild( "decal" ) );
        CMaterialGraph back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( affects == back.GetDecalAffects() );

        // a graph without decal data does not write a decal object
        CORE::CDataNode plainNode( "graph", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( MakeSmallGraph().Serialize( plainNode ) );
        ASSERT_TRUE( GUCEF_NULL == plainNode.FindChild( "decal" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

}

/*-------------------------------------------------------------------------*/
