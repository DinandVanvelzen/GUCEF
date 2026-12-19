/*
 *  gucefMATERIAL_TestApp: Tests of the ops of the graph on the CPU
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
#include "TestMaterialGraphOps.h"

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
PerformMaterialGraphOpsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "MaterialGraphOps" );

    GUCEF_TESTFW_TESTCASE( "MaterialGraphOps: arithmetic ops give the values of their definitions, with the documented clamps" )
    try
    {
        CMaterialGraph g;
        const Int32 two = K1( g, 2.0f ), three = K1( g, 3.0f ), negative = K1( g, -4.0f ), zero = K1( g, 0.0f ), half = K1( g, 0.5f );
        ASSERT_TRUE( Near( 5.0f, Scalar( g, Op( g, "add", Ids( two, three ) ) ) ) );
        ASSERT_TRUE( Near( -1.0f, Scalar( g, Op( g, "sub", Ids( two, three ) ) ) ) );
        ASSERT_TRUE( Near( 6.0f, Scalar( g, Op( g, "mul", Ids( two, three ) ) ) ) );
        ASSERT_TRUE( Near( 1.5f, Scalar( g, Op( g, "div", Ids( three, two ) ) ) ) );
        ASSERT_TRUE( Near( 8.0f, Scalar( g, Op( g, "pow", Ids( two, three ) ) ) ) );
        ASSERT_TRUE( Near( 0.0f, Scalar( g, Op( g, "pow", Ids( negative, two ) ) ) ) );           // pow takes max( x, 0 )
        ASSERT_TRUE( Near( 0.0f, Scalar( g, Op( g, "sqrt", Ids( negative ) ) ) ) );
        ASSERT_TRUE( Near( 2.0f, Scalar( g, Op( g, "sqrt", Ids( Op( g, "abs", Ids( negative ) ) ) ) ) ) );
        const Float32 logZero = Scalar( g, Op( g, "log", Ids( zero ) ) );
        ASSERT_TRUE( logZero < -80.0f && logZero > -999.0f );                                     // finite: log( FLT_MIN )
        ASSERT_TRUE( Near( 3.0f, Scalar( g, Op( g, "round", Ids( K1( g, 2.5f ) ) ) ) ) );        // floor( x + 0.5 )
        ASSERT_TRUE( Near( 0.0f, Scalar( g, Op( g, "round", Ids( K1( g, -0.5f ) ) ) ) ) );
        ASSERT_TRUE( Near( 1.5f, Scalar( g, Op( g, "fmod", Ids( K1( g, 5.5f ), K1( g, 2.0f ) ) ) ) ) );
        ASSERT_TRUE( Near( -1.5f, Scalar( g, Op( g, "fmod", Ids( K1( g, -5.5f ), K1( g, 2.0f ) ) ) ) ) );   // the C fmod keeps the sign of x
        ASSERT_TRUE( Near( 0.75f, Scalar( g, Op( g, "frac", Ids( K1( g, 2.75f ) ) ) ) ) );
        ASSERT_TRUE( Near( 0.25f, Scalar( g, Op( g, "frac", Ids( K1( g, -0.75f ) ) ) ) ) );
        ASSERT_TRUE( Near( 1.0f, Scalar( g, Op( g, "saturate", Ids( three ) ) ) ) );
        ASSERT_TRUE( Near( 0.5f, Scalar( g, Op( g, "oneMinus", Ids( half ) ) ) ) );
        ASSERT_TRUE( Near( 1.0f, Scalar( g, Op( g, "step", Ids( half, K1( g, 0.5f ) ) ) ) ) );
        ASSERT_TRUE( Near( 0.0f, Scalar( g, Op( g, "step", Ids( half, K1( g, 0.25f ) ) ) ) ) );
        ASSERT_TRUE( Near( 2.5f, Scalar( g, Op( g, "lerp", Ids( two, three, half ) ) ) ) );
        ASSERT_TRUE( Near( 0.5f, Scalar( g, Op( g, "smoothstep", Ids( zero, K1( g, 1.0f ), half ) ) ) ) );
        ASSERT_TRUE( Near( 150.0f, Scalar( g, Op( g, "remap", Ids( half, zero, K1( g, 1.0f ), K1( g, 100.0f ), K1( g, 200.0f ) ) ) ) ) );
        ASSERT_TRUE( Near( 1.0f, Scalar( g, Op( g, "clamp", Ids( three, zero, K1( g, 1.0f ) ) ) ) ) );
        ASSERT_TRUE( Near( 0.0f, Scalar( g, Op( g, "sin", Ids( zero ) ) ) ) && Near( 1.0f, Scalar( g, Op( g, "cos", Ids( zero ) ) ) ) );
        ASSERT_TRUE( Near( 3.14159265f, Scalar( g, Op( g, "acos", Ids( K1( g, -2.0f ) ) ) ) ) );   // the argument is clamped to -1 .. 1
        // the branch of 'if': a > b, a == b ( within the threshold ), a < b
        ASSERT_TRUE( Near( 10.0f, Scalar( g, Op( g, "if", Ids( three, two, K1( g, 10.0f ), K1( g, 20.0f ), K1( g, 30.0f ) ) ) ) ) );
        ASSERT_TRUE( Near( 20.0f, Scalar( g, Op( g, "if", Ids( two, two, K1( g, 10.0f ), K1( g, 20.0f ), K1( g, 30.0f ) ) ) ) ) );
        ASSERT_TRUE( Near( 30.0f, Scalar( g, Op( g, "if", Ids( two, three, K1( g, 10.0f ), K1( g, 20.0f ), K1( g, 30.0f ) ) ) ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphOps: vector ops, scalar broadcast, swizzle and append" )
    try
    {
        CMaterialGraph g;
        const Int32 a = K3( g, 1.0f, 2.0f, 3.0f ), b = K3( g, 4.0f, 5.0f, 6.0f ), x = K3( g, 1.0f, 0.0f, 0.0f ), y = K3( g, 0.0f, 1.0f, 0.0f );
        Float32 out[ 4 ];
        UInt32 width = 0;

        ASSERT_TRUE( Near( 32.0f, Scalar( g, Op( g, "dot", Ids( a, b ) ) ) ) );
        ASSERT_TRUE( Near( 5.0f, Scalar( g, Op( g, "length", Ids( K2( g, 3.0f, 4.0f ) ) ) ) ) );
        ASSERT_TRUE( Near( 5.0f, Scalar( g, Op( g, "distance", Ids( K2( g, 0.0f, 0.0f ), K2( g, 3.0f, 4.0f ) ) ) ) ) );

        const Int32 cross = Op( g, "cross", Ids( x, y ) );
        ASSERT_TRUE( cross >= 0 && EvaluateNode( g, cross, out, width ) && 3 == width );
        ASSERT_TRUE( Near( 0.0f, out[ 0 ] ) && Near( 0.0f, out[ 1 ] ) && Near( 1.0f, out[ 2 ] ) );

        const Int32 scaled = Op( g, "mul", Ids( a, K1( g, 2.0f ) ) );              // a scalar broadcasts
        ASSERT_TRUE( scaled >= 0 && EvaluateNode( g, scaled, out, width ) && 3 == width );
        ASSERT_TRUE( Near( 2.0f, out[ 0 ] ) && Near( 4.0f, out[ 1 ] ) && Near( 6.0f, out[ 2 ] ) );
        ASSERT_TRUE( -1 == Op( g, "add", Ids( a, K2( g, 1.0f, 2.0f ) ) ) );          // widths 3 and 2 do not fit

        CORE::CDataNode mask( "attributes", GUCEF_DATATYPE_OBJECT );
        mask.SetAttribute( "mask", "zy" );
        const Int32 swizzled = Op( g, "swizzle", Ids( a ), &mask );
        ASSERT_TRUE( swizzled >= 0 && 2 == g.nodes[ swizzled ].width );
        const Int32 padded = Swz( g, swizzled, "xy0" );                              // 0 and 1 in a mask are constants
        ASSERT_TRUE( padded >= 0 && EvaluateNode( g, padded, out, width ) && 3 == width );
        ASSERT_TRUE( Near( 3.0f, out[ 0 ] ) && Near( 2.0f, out[ 1 ] ) && Near( 0.0f, out[ 2 ] ) );
        ASSERT_TRUE( EvaluateNode( g, Swz( g, swizzled, "y1x" ), out, width ) && Near( 2.0f, out[ 0 ] ) && Near( 1.0f, out[ 1 ] ) && Near( 3.0f, out[ 2 ] ) );

        const Int32 appended = Op( g, "append", Ids( K2( g, 1.0f, 2.0f ), K1( g, 3.0f ), K1( g, 4.0f ) ) );
        ASSERT_TRUE( appended >= 0 && 4 == g.nodes[ appended ].width );
        ASSERT_TRUE( EvaluateNode( g, Swz( g, appended, "xzw" ), out, width ) && 3 == width );
        ASSERT_TRUE( Near( 1.0f, out[ 0 ] ) && Near( 3.0f, out[ 1 ] ) && Near( 4.0f, out[ 2 ] ) );

        const Int32 normalised = Op( g, "normalize", Ids( K3( g, 0.0f, 3.0f, 4.0f ) ) );
        ASSERT_TRUE( normalised >= 0 && EvaluateNode( g, normalised, out, width ) && 3 == width );
        ASSERT_TRUE( Near( 0.6f, out[ 1 ] ) && Near( 0.8f, out[ 2 ] ) );
        const Int32 normalisedZero = Op( g, "normalize", Ids( K3( g, 0.0f, 0.0f, 0.0f ) ) );
        ASSERT_TRUE( EvaluateNode( g, normalisedZero, out, width ) && Near( 0.0f, out[ 0 ] ) && Near( 0.0f, out[ 2 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphOps: parameters, texture sampling, units and the problems of ops the CPU cannot do" )
    try
    {
        CMaterialGraph graph = MakeSmallGraph();
        CTestSampler sampler;
        CMaterialGraphEvaluator evaluator( graph, sampler );
        CMaterialGraphEvaluator::SContext context;
        context.uv[ 0 ][ 0 ] = 0.5f; context.uv[ 0 ][ 1 ] = 0.25f;
        Float32 out[ 4 ];
        UInt32 width = 0;

        // the default of the parameter times the texture ( u, v, 0.5 )
        ASSERT_TRUE( evaluator.Evaluate( "baseColor", context, out, width ) && 3 == width );
        ASSERT_TRUE( Near( 0.05f, out[ 0 ] ) && Near( 0.05f, out[ 1 ] ) && Near( 0.15f, out[ 2 ] ) );
        const Float32 tint[ 3 ] = { 1.0f, 1.0f, 1.0f };
        evaluator.SetParameter( "Tint", tint, 3 );
        ASSERT_TRUE( evaluator.Evaluate( "baseColor", context, out, width ) );
        ASSERT_TRUE( Near( 0.5f, out[ 0 ] ) && Near( 0.25f, out[ 1 ] ) && Near( 0.5f, out[ 2 ] ) );
        ASSERT_FALSE( evaluator.Evaluate( "metallic", context, out, width ) );    // the graph has no such output
        ASSERT_TRUE( evaluator.GetProblems().empty() );

        // a graph in centimetres: the world position is given in metres, so it is multiplied; the offset output is divided
        CMaterialGraph units;
        units.unitsPerMetre = 100.0f;
        const Int32 position = Op( units, "worldPosition", TIds() );
        ASSERT_TRUE( position >= 0 );
        units.outputs[ "emissive" ] = position;
        units.outputs[ "worldPositionOffset" ] = position;
        CORE::CString problem;
        ASSERT_TRUE( units.Validate( problem ) );
        CMaterialGraphEvaluator unitsEvaluator( units, sampler );
        CMaterialGraphEvaluator::SContext place;
        place.worldPosition[ 0 ] = 1.0f; place.worldPosition[ 1 ] = 2.0f; place.worldPosition[ 2 ] = 3.0f;
        ASSERT_TRUE( unitsEvaluator.Evaluate( "emissive", place, out, width ) && 3 == width );
        ASSERT_TRUE( Near( 100.0f, out[ 0 ] ) && Near( 200.0f, out[ 1 ] ) && Near( 300.0f, out[ 2 ] ) );
        ASSERT_TRUE( unitsEvaluator.Evaluate( "worldPositionOffset", place, out, width ) );
        ASSERT_TRUE( Near( 1.0f, out[ 0 ] ) && Near( 2.0f, out[ 1 ] ) && Near( 3.0f, out[ 2 ] ) );

        // a texture the sampler does not know, and ddx: zeros with a problem each
        CMaterialGraph problems;
        problems.AddTexture( "Unknown", "2d", false );
        const Int32 uv = Op( problems, "texCoord", TIds() );
        const Int32 sample = Op( problems, "sample2d", Ids( problems.AddTextureNode( "Unknown" ), uv ) );
        const Int32 red = Op( problems, "ddx", Ids( Swz( problems, sample, "x" ) ) );
        problems.outputs[ "roughness" ] = red;
        CORE::CString::StringSet found;
        Float32 value[ 4 ] = { 5, 5, 5, 5 };
        UInt32 valueWidth = 0;
        CMaterialGraphEvaluator problemEvaluator( problems, sampler );
        const bool valid = problems.Validate( problem );
        ASSERT_TRUE( valid || !problem.IsNULLOrEmpty() );
        if ( valid )
        {
            ASSERT_TRUE( problemEvaluator.Evaluate( "roughness", CMaterialGraphEvaluator::SContext(), value, valueWidth ) );
            ASSERT_TRUE( Near( 0.0f, value[ 0 ] ) && problemEvaluator.GetProblems().size() >= 2 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphOps: the time kinds, the screen position, the view size and the dither op take their values from the context" )
    try
    {
        CTestSampler sampler;
        CMaterialGraphEvaluator::SContext context;
        context.time = 12.5f; context.gameTime = 7.25f; context.gameDelta = 0.03125f;
        context.viewSize[ 0 ] = 640.0f; context.viewSize[ 1 ] = 480.0f;
        context.pixelPosition[ 0 ] = 101.5f; context.pixelPosition[ 1 ] = 6.5f;
        context.screenPosition[ 0 ] = 101.5f / 640.0f; context.screenPosition[ 1 ] = 6.5f / 480.0f;
        Float32 out[ 4 ] = { 0, 0, 0, 0 };
        UInt32 width = 0;
        CORE::CString problem;

        // the kinds of the time op: world time, game time, the frame delta and the period
        const char* kinds[] = { "", "game", "delta", "period" };
        const Float32 expectedTime[] = { 12.5f, 7.25f, 0.03125f, 2.5f };
        for ( int k=0; k<4; ++k )
        {
            CMaterialGraph graph;
            CORE::CDataNode attributes;
            if ( k > 0 ) attributes.SetAttribute( "kind", kinds[ k ] );
            if ( 3 == k ) attributes.SetAttribute( "period", "5" );
            graph.outputs[ "roughness" ] = Op( graph, "time", TIds(), &attributes );
            ASSERT_TRUE( graph.Validate( problem ) );
            CMaterialGraphEvaluator evaluator( graph, sampler );
            ASSERT_TRUE( evaluator.Evaluate( "roughness", context, out, width ) && 1 == width );
            // 12.5 mod 5 = 2.5
            ASSERT_TRUE( Near( expectedTime[ k ], out[ 0 ], 1e-6f ) );
        }

        // the screen position is the viewport fraction, the kind pixel is the pixel position, the view size is the size of the viewport
        CMaterialGraph screen;
        CORE::CDataNode pixel;
        pixel.SetAttribute( "kind", "pixel" );
        screen.outputs[ "emissive" ] = Swz( screen, Op( screen, "screenPosition", TIds() ), "xy0" );
        ASSERT_TRUE( screen.Validate( problem ) );
        CMaterialGraphEvaluator screenEvaluator( screen, sampler );
        ASSERT_TRUE( screenEvaluator.Evaluate( "emissive", context, out, width ) && 3 == width );
        ASSERT_TRUE( Near( 0.1586f, out[ 0 ], 1e-4f ) && Near( 0.01354f, out[ 1 ], 1e-4f ) );     // 101.5 / 640, 6.5 / 480
        CMaterialGraph pixels;
        pixels.outputs[ "emissive" ] = Swz( pixels, Op( pixels, "screenPosition", TIds(), &pixel ), "xy0" );
        ASSERT_TRUE( pixels.Validate( problem ) );
        CMaterialGraphEvaluator pixelEvaluator( pixels, sampler );
        ASSERT_TRUE( pixelEvaluator.Evaluate( "emissive", context, out, width ) && Near( 101.5f, out[ 0 ] ) && Near( 6.5f, out[ 1 ] ) );
        CMaterialGraph size;
        size.outputs[ "emissive" ] = Swz( size, Op( size, "viewSize", TIds() ), "xy0" );
        ASSERT_TRUE( size.Validate( problem ) );
        CMaterialGraphEvaluator sizeEvaluator( size, sampler );
        ASSERT_TRUE( sizeEvaluator.Evaluate( "emissive", context, out, width ) && Near( 640.0f, out[ 0 ] ) && Near( 480.0f, out[ 1 ] ) );

        // dither: the value minus the threshold of the 4 x 4 table at ( x mod 4, y mod 4 ), thresholds n / 17 with n of the
        // table 1 9 3 11 / 13 5 15 7 / 4 12 2 10 / 16 8 14 6 indexed ( x mod 4 ) * 4 + ( y mod 4 ): pixel ( 101, 6 ) is ( 1, 2 ): 15
        CMaterialGraph dither;
        dither.outputs[ "roughness" ] = Op( dither, "dither", Ids( K1( dither, 0.75f ), Op( dither, "screenPosition", TIds(), &pixel ) ) );
        ASSERT_TRUE( dither.Validate( problem ) );
        CMaterialGraphEvaluator ditherEvaluator( dither, sampler );
        ASSERT_TRUE( ditherEvaluator.Evaluate( "roughness", context, out, width ) && Near( 0.75f - 15.0f / 17.0f, out[ 0 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
