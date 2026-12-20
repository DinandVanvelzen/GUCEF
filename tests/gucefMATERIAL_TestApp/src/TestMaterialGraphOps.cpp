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

namespace {

/** Gives the coordinates and the slice as the colour */
class CSliceSampler : public CMaterialGraphEvaluator::CITextureSampler
{
    public:

    virtual bool Sample( const CORE::CString&, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        rgba[ 0 ] = uvw[ 0 ]; rgba[ 1 ] = uvw[ 1 ]; rgba[ 2 ] = 3 == dims ? uvw[ 2 ] : -1.0f; rgba[ 3 ] = 1.0f;
        return true;
    }
};

/** Adds a 'custom' node whose inputs have the names v and s */
Int32
AddCode( CMaterialGraph& graph, const char* code, const TIds& in, UInt32 width )
{GUCEF_TRACE;

    static const char* const names[] = { "v", "s" };
    CORE::CDataNode attributes;
    attributes.SetAttribute( "code", code );
    attributes.SetAttribute( "outputWidth", width );
    CORE::CDataNode::TVariantVector inputNames;
    for ( size_t i=0; i<in.size() && i<2; ++i )
        inputNames.push_back( CORE::CVariant( CORE::CString( names[ i ] ) ) );
    attributes.SetValuesOfChildByName( "inputNames", inputNames );
    return graph.AddNode( "custom", in, width, &attributes );
}

}; /* namespace {anonymous} */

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

    GUCEF_TESTFW_TESTCASE( "MaterialGraphOps: the code of a custom node has the values of the language" )
    try
    {
        // code, the number of components, the result for v = ( 1, 2, 3 ) and s = 0.5: a table set up with aggregate initialisation
        static const struct { const char* code; UInt32 width; Float32 expected[ 4 ]; } codes[] =
        {
            { "v * s", 3, { 0.5f, 1.0f, 1.5f } },
            { "s", 3, { 0.5f, 0.5f, 0.5f } },
            { "return 1 + 2 * 3 - 4.0f / 2;", 1, { 5.0f } },
            { "return 8 - 4 - 2;", 1, { 2.0f } },
            { "return 8.0 / 4 / 2;", 1, { 1.0f } },
            { "return -v.x + - -s;", 1, { -0.5f } },
            { "return (1.5e1 + .5) * 1e-1f;", 1, { 1.55f } },
            { "float3 a = v; a.xz = v.zx; a.y *= 2; return a;", 3, { 3.0f, 4.0f, 1.0f } },
            { "float a = 1, b; b = a + 1; a += b; a -= 0.5; a /= 5; return a;", 1, { 0.5f } },
            { "// a comment\nhalf2 a = half2( s, 2 ); /* another\n one */ const float b = a.y;\n return float4( a, b, s ).wzyx;", 4, { 0.5f, 2.0f, 2.0f, 0.5f } },
            { "return s < 1 ? v : 0;", 3, { 1.0f, 2.0f, 3.0f } },
            { "return ( s > 0.5 ) ? 1 : s >= 0.5 ? 2 : 3;", 1, { 2.0f } },
            { "return float3( s <= 0.5 ? 1 : 0, s == 0.5 ? 1 : 0, s != 0.5 ? 1 : 0 );", 3, { 1.0f, 1.0f, 0.0f } },
            { "float a = s; s = 4; return float2( a, s );", 2, { 0.5f, 4.0f } },
            { "return lerp( v.x, v.z, s ) + clamp( 7, 0, 1 ) + dot( v, v ) + max( v.y, 9 );", 1, { 26.0f } },
            { "return mad( v, 2, 1 ) + rcp( 0.5 );", 3, { 5.0f, 7.0f, 9.0f } },
            { "return reflect( float3( 1, -1, 0 ), float3( 0, 1, 0 ) );", 3, { 1.0f, 1.0f, 0.0f } },
            { "return length( cross( float3( 1, 0, 0 ), float3( 0, 1, 0 ) ) ) + frac( 1.25 );", 1, { 1.25f } }
        };
        CTestSampler sampler;
        const CMaterialGraphEvaluator::SContext context;
        CORE::CString problem;
        for ( size_t i=0; i<sizeof( codes ) / sizeof( codes[ 0 ] ); ++i )
        {
            CMaterialGraph g;
            const TIds in = Ids( K3( g, 1.0f, 2.0f, 3.0f ), K1( g, 0.5f ) );
            const Int32 node = AddCode( g, codes[ i ].code, in, codes[ i ].width );
            g.outputs[ "emissive" ] = Swz( g, node, 1 == codes[ i ].width ? "xxx" : ( 2 == codes[ i ].width ? "xyy" : "xyz" ) );
            g.outputs[ "roughness" ] = Swz( g, node, 1 == codes[ i ].width ? "x" : ( 4 == codes[ i ].width ? "w" : "y" ) );
            ASSERT_TRUE( g.Validate( problem ) );
            CMaterialGraphEvaluator evaluator( g, sampler );
            Float32 out[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f }, last[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            UInt32 width = 0;
            ASSERT_TRUE( evaluator.Evaluate( "emissive", context, out, width ) && evaluator.Evaluate( "roughness", context, last, width ) );
            out[ 3 ] = last[ 0 ];
            bool isRight = evaluator.GetProblems().empty();
            for ( UInt32 c=0; c<codes[ i ].width; ++c )
                isRight = isRight && Near( codes[ i ].expected[ c ], out[ c ] );
            if ( !isRight )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphOps tests: the code gives " << out[ 0 ] << " " << out[ 1 ] << " " << out[ 2 ] << " " << out[ 3 ] << ": " << codes[ i ].code );
            ASSERT_TRUE( isRight );

            // the plan has the ops of the code in place of the node
            CMaterialGraphStagePlan plan;
            ASSERT_TRUE( plan.Build( g, problem ) && plan.GetCustomCodeProblem().IsNULLOrEmpty() );
            for ( size_t n=0; n<plan.GetGraph().nodes.size(); ++n )
                ASSERT_FALSE( "custom" == plan.GetGraph().nodes[ n ].op );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphOps: a custom node with code that cannot be read stays and gives the reason" )
    try
    {
        // code, a part of the reason
        static const char* const codes[][ 2 ] =
        {
            { "for ( int i=0; i<4; ++i ) s += i; return s;", "'for' is not known" }, { "if ( s > 0 ) return 1; return 0;", "'if' is not known" },
            { "int a = 1; return a;", "'int' is not known" }, { "return 1 / 2;", "integers" }, { "float a = 1;", "'float'" }, { "float returned = 1;", "end with a return" }, { "return s", "';'" },
            { "return v + float2( 1, 2 );", "components" }, { "return v;", "3 components" }, { "return unknown;", "'unknown'" }, { "return Texture2DSample( v, s );", "Texture2DSample" },
            { "float a; return a;", "no value" }, { "float3 a; a.x = 1; return a.x;", "no value" }, { "return s.y;", "swizzle" }, { "v.xx = 1; return s;", "assigned" },
            { "return s ? 1 : 0;", "comparison" }, { "return s > 0;", "comparison" }, { "return ( s > 0 ) + 1;", "comparison" }, { "return sin( s, s );", "operands" },
            { "return float3( v, s ).x;", "4 components" }, { "return s; return s;", "behind" }, { "#define A 1\nreturn A;", "statement" }, { "return s; /* a", "comment" },
            { "return 0x10;", "not a float" }, { "return 010;", "decimal" }, { "@insertpiece( A ) return s;", "'@'" }, { "return ( s;", "')'" }, { "", "code" }
        };
        CORE::CString problem;
        for ( size_t i=0; i<sizeof( codes ) / sizeof( codes[ 0 ] ); ++i )
        {
            CMaterialGraph g;
            const TIds in = Ids( K3( g, 1.0f, 2.0f, 3.0f ), K1( g, 0.5f ) );
            const Int32 node = AddCode( g, codes[ i ][ 0 ], in, 1 );
            const size_t count = g.nodes.size();
            problem.Clear();
            const bool isRead = CMaterialGraphCustomCode::Lower( g, problem );
            if ( isRead || problem.HasSubstr( codes[ i ][ 1 ] ) < 0 )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "MaterialGraphOps tests: the reason is '" << problem << "' for " << codes[ i ][ 0 ] );
            ASSERT_TRUE( !isRead && problem.HasSubstr( codes[ i ][ 1 ] ) >= 0 );
            ASSERT_TRUE( count == g.nodes.size() && "custom" == g.nodes[ node ].op );
        }

        // expressions that are too deep end with a reason too
        CORE::CString deep;
        for ( UInt32 i=0; i<10000; ++i )
            deep += "(";
        CMaterialGraph g;
        AddCode( g, deep.C_String(), TIds(), 1 );
        ASSERT_FALSE( CMaterialGraphCustomCode::Lower( g, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "deep" ) >= 0 );

        // the evaluator gives zeros and the reason
        CMaterialGraph loop;
        loop.outputs[ "roughness" ] = AddCode( loop, "while ( true ) {}", TIds(), 1 );
        CTestSampler sampler;
        CMaterialGraphEvaluator evaluator( loop, sampler );
        Float32 out[ 4 ];
        UInt32 width = 0;
        ASSERT_TRUE( evaluator.Evaluate( "roughness", CMaterialGraphEvaluator::SContext(), out, width ) && Near( 0.0f, out[ 0 ] ) && 1 == evaluator.GetProblems().size() );

        // ddx in the code of a vertex output is refused as the op is
        CMaterialGraph derivative;
        derivative.outputs[ "worldPositionOffset" ] = AddCode( derivative, "ddx( v )", Ids( K3( derivative, 1.0f, 2.0f, 3.0f ) ), 3 );
        CMaterialGraphStagePlan plan;
        ASSERT_TRUE( derivative.Validate( problem ) );
        ASSERT_FALSE( plan.Build( derivative, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "ddx" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "MaterialGraphOps: the third coordinate of an array texture is the slice, and only an array has it" )
    try
    {
        for ( UInt32 i=0; i<2; ++i )
        {
            CMaterialGraph g;
            ASSERT_TRUE( g.AddTexture( "Known", 0 == i ? "2dArray" : "2d", false ) );
            ASSERT_TRUE( g.GetTextureKind( "Known" ) == ( 0 == i ? "2dArray" : "2d" ) && g.GetTextureKind( "None" ).IsNULLOrEmpty() );
            g.outputs[ "emissive" ] = Swz( g, Op( g, "sample2d", Ids( g.AddTextureNode( "Known" ), K3( g, 0.25f, 0.5f, 2.6f ) ) ), "xyz" );
            CORE::CString problem;
            ASSERT_TRUE( ( 0 == i ) == g.Validate( problem ) );
            if ( 1 == i )
            {
                ASSERT_TRUE( problem.HasSubstr( "slice" ) >= 0 );
                continue;
            }
            CSliceSampler sampler;
            CMaterialGraphEvaluator evaluator( g, sampler );
            Float32 out[ 4 ];
            UInt32 width = 0;
            ASSERT_TRUE( evaluator.Evaluate( "emissive", CMaterialGraphEvaluator::SContext(), out, width ) );
            ASSERT_TRUE( Near( 0.25f, out[ 0 ] ) && Near( 0.5f, out[ 1 ] ) && Near( 3.0f, out[ 2 ] ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
