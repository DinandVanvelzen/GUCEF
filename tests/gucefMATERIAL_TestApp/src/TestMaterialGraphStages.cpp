/*
 *  gucefMATERIAL_TestApp: Tests of the stages of a graph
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
#include "TestMaterialGraphStages.h"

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

bool
Has( const GUCEF::vector< Int32 >& order, Int32 node )
{
    for ( size_t i=0; i<order.size(); ++i )
        if ( order[ i ] == node )
            return true;
    return false;
}

/** Whether 'first' is in the order before 'second' */
bool
Before( const GUCEF::vector< Int32 >& order, Int32 first, Int32 second )
{
    Int32 at1 = -1, at2 = -1;
    for ( size_t i=0; i<order.size(); ++i )
    {
        if ( order[ i ] == first ) at1 = (Int32) i;
        if ( order[ i ] == second ) at2 = (Int32) i;
    }
    return at1 >= 0 && at2 >= 0 && at1 < at2;
}

}

void
PerformMaterialGraphStagesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "MaterialGraphStages" );


    GUCEF_TESTFW_TESTCASE( "MaterialGraphStages: GetStageNodes splits a graph with a pixel and a vertex output into cones, shared nodes are in both" )
    try
    {
        // vertex: wpo = ( time + 1 ) * 2 ; pixel: baseColor = ( time + 1 ) * 3, so time and ( time + 1 ) are shared
        CMaterialGraph g;
        const Int32 one = K1( g, 1.0f );
        const Int32 time = Op( g, "time", TIds() );
        const Int32 shared = Op( g, "add", Ids( time, one ) );
        const Int32 two = K1( g, 2.0f );
        const Int32 three = K1( g, 3.0f );
        const Int32 vertexOnly = Op( g, "mul", Ids( shared, two ) );
        const Int32 pixelOnly = Op( g, "mul", Ids( shared, three ) );
        g.outputs[ "worldPositionOffset" ] = vertexOnly;
        g.outputs[ "baseColor" ] = pixelOnly;
        CORE::CString problem;
        ASSERT_TRUE( g.Validate( problem ) );

        GUCEF::vector< Int32 > vertex, pixel;
        ASSERT_TRUE( g.GetStageNodes( CMaterialGraph::STAGE_VERTEX, vertex ) );
        ASSERT_TRUE( g.GetStageNodes( CMaterialGraph::STAGE_PIXEL, pixel ) );
        ASSERT_TRUE( 5 == vertex.size() && 5 == pixel.size() );
        // the cones: the shared chain is in both, the constants and the products only in their own
        ASSERT_TRUE( Has( vertex, one ) && Has( vertex, time ) && Has( vertex, shared ) && Has( vertex, two ) && Has( vertex, vertexOnly ) );
        ASSERT_FALSE( Has( vertex, three ) || Has( vertex, pixelOnly ) );
        ASSERT_TRUE( Has( pixel, one ) && Has( pixel, time ) && Has( pixel, shared ) && Has( pixel, three ) && Has( pixel, pixelOnly ) );
        ASSERT_FALSE( Has( pixel, two ) || Has( pixel, vertexOnly ) );
        // operands come before the nodes that use them
        ASSERT_TRUE( Before( vertex, shared, vertexOnly ) && Before( pixel, shared, pixelOnly ) && Before( pixel, time, shared ) );

        ASSERT_TRUE( CMaterialGraph::IsVertexOutput( "worldPositionOffset" ) && CMaterialGraph::IsVertexOutput( "positionOS" ) );
        ASSERT_TRUE( CMaterialGraph::IsVertexOutput( "customizedUV3" ) );
        ASSERT_FALSE( CMaterialGraph::IsVertexOutput( "baseColor" ) || CMaterialGraph::IsVertexOutput( "emissive" ) );

        // a graph without vertex outputs has an empty vertex stage
        CMaterialGraph pixelGraph = MakeSmallGraph();
        GUCEF::vector< Int32 > none;
        ASSERT_TRUE( pixelGraph.GetStageNodes( CMaterialGraph::STAGE_VERTEX, none ) && none.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphStages: Validate refuses pixel only ops in the cone of a vertex output and a sample without a mip level" )
    try
    {
        CORE::CString problem;

        // ddx in the vertex cone is refused, the same node in the pixel cone is fine
        CMaterialGraph derivative;
        const Int32 time = Op( derivative, "time", TIds() );
        const Int32 slope = Op( derivative, "ddx", Ids( time ) );
        derivative.outputs[ "roughness" ] = slope;
        ASSERT_TRUE( derivative.Validate( problem ) );
        derivative.outputs.clear();
        derivative.outputs[ "worldPositionOffset" ] = slope;
        ASSERT_FALSE( derivative.Validate( problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );

        // sample2d without a mip level in the vertex cone is refused, with level 0 it is accepted
        CMaterialGraph sampled;
        sampled.AddTexture( "Known", "2d", false );
        const Int32 uv = Op( sampled, "texCoord", TIds() );
        const Int32 texture = sampled.AddTextureNode( "Known" );
        const Int32 plain = Op( sampled, "sample2d", Ids( texture, uv ) );
        sampled.outputs[ "worldPositionOffset" ] = Swz( sampled, plain, "x" );
        ASSERT_FALSE( sampled.Validate( problem ) );
        CORE::CDataNode level( "attributes", GUCEF_DATATYPE_OBJECT );
        level.SetAttribute( "mip", "level" );
        const Int32 leveled = Op( sampled, "sample2d", Ids( texture, uv, K1( sampled, 0.0f ) ), &level );
        ASSERT_TRUE( leveled >= 0 );
        sampled.outputs[ "worldPositionOffset" ] = Swz( sampled, leveled, "x" );
        ASSERT_TRUE( sampled.Validate( problem ) );
        sampled.outputs[ "roughness" ] = Swz( sampled, plain, "x" );          // the pixel cone may sample with default mips
        ASSERT_TRUE( sampled.Validate( problem ) );

        // every pixel only op of the list, through a vertex output
        const char* pixelOps[] = { "pixelNormalWS", "pixelDepth", "sceneDepth", "sceneColor", "sceneTexture", "screenPosition", "twoSidedSign" };
        for ( UInt32 i=0; i<sizeof( pixelOps ) / sizeof( pixelOps[ 0 ] ); ++i )
        {
            CMaterialGraph g;
            const Int32 node = Op( g, pixelOps[ i ], TIds() );
            ASSERT_TRUE( node >= 0 );
            const Int32 scalar = Swz( g, node, "x" );
            g.outputs[ "customizedUV0" ] = Swz( g, scalar, "xx" );
            ASSERT_FALSE( g.Validate( problem ) );
            g.outputs.clear();
            g.outputs[ "roughness" ] = scalar;
            ASSERT_TRUE( g.Validate( problem ) );
        }

        // fresnel reads the pixel normal unless it gets a normal operand
        CMaterialGraph fresnel;
        const Int32 exponent = K1( fresnel, 5.0f ), base = K1( fresnel, 0.04f ), normal = K3( fresnel, 0.0f, 1.0f, 0.0f );
        const Int32 pixelFresnel = Op( fresnel, "fresnel", Ids( exponent, base ) );
        fresnel.outputs[ "worldPositionOffset" ] = pixelFresnel;
        ASSERT_FALSE( fresnel.Validate( problem ) );
        fresnel.outputs[ "worldPositionOffset" ] = Op( fresnel, "fresnel", Ids( exponent, base, normal ) );
        ASSERT_TRUE( fresnel.Validate( problem ) );

        // dither, pom, depthFade: pixel only
        CMaterialGraph dither;
        const Int32 value = K1( dither, 0.5f );
        const Int32 pixel = K2( dither, 1.0f, 2.0f );
        dither.outputs[ "positionOS" ] = Op( dither, "dither", Ids( value, pixel ) );
        ASSERT_FALSE( dither.Validate( problem ) );
        CMaterialGraph fade;
        fade.outputs[ "positionOS" ] = Op( fade, "depthFade", Ids( K1( fade, 1.0f ), K1( fade, 100.0f ) ) );
        ASSERT_FALSE( fade.Validate( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

}

/*-------------------------------------------------------------------------*/
