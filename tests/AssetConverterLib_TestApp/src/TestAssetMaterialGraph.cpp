/*
 *  AssetConverterLib_TestApp: Tests of the material graph: the ops on the CPU, the checks, the file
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

#ifndef ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#include "AssetConverterLib_CAssetMaterialGraph.h"
#define ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETMATERIALGRAPH_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHEVALUATOR_H
#include "AssetConverterLib_CMaterialGraphEvaluator.h"
#define ASSETCONVERTERLIB_CMATERIALGRAPHEVALUATOR_H
#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHEVALUATOR_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHINTRINSICS_H
#include "AssetConverterLib_CMaterialGraphIntrinsics.h"
#define ASSETCONVERTERLIB_CMATERIALGRAPHINTRINSICS_H
#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHINTRINSICS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetMaterialGraph.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/** Gives a colour that depends on the uv, so the tests can see which uv a graph used */
class CTestSampler : public CMaterialGraphEvaluator::CITextureSampler
{
    public:

    virtual bool Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] ) GUCEF_VIRTUAL_OVERRIDE
    {
        (void) dims;
        if ( "Known" != texture )
            return false;
        rgba[ 0 ] = uvw[ 0 ]; rgba[ 1 ] = uvw[ 1 ]; rgba[ 2 ] = 0.5f; rgba[ 3 ] = 1.0f;
        return true;
    }
};

typedef GUCEF::vector< Int32 > TIds;

TIds Ids( Int32 a, Int32 b = -1, Int32 c = -1, Int32 d = -1, Int32 e = -1 )
{
    TIds ids;
    const Int32 all[ 5 ] = { a, b, c, d, e };
    for ( UInt32 i=0; i<5; ++i )
        if ( all[ i ] >= 0 )
            ids.push_back( all[ i ] );
    return ids;
}

/** Adds the node of an op with the width that follows from its operands; -1 when the operands do not fit */
Int32 Op( CAssetMaterialGraph& graph, const char* op, const TIds& in, const CORE::CDataNode* attributes = GUCEF_NULL )
{
    GUCEF::vector< UInt32 > widths;
    for ( size_t i=0; i<in.size(); ++i )
        widths.push_back( graph.nodes[ in[ i ] ].width );
    CORE::CDataNode none;
    const UInt32 width = CAssetMaterialGraph::WidthOf( op, widths, GUCEF_NULL != attributes ? *attributes : none );
    return 0 == width ? -1 : graph.AddNode( op, in, width, attributes );
}

Int32 Swz( CAssetMaterialGraph& graph, Int32 a, const char* mask )
{
    CORE::CDataNode attributes( "attributes", GUCEF_DATATYPE_OBJECT );
    attributes.SetAttribute( "mask", mask );
    return Op( graph, "swizzle", Ids( a ), &attributes );
}

Int32 K1( CAssetMaterialGraph& graph, Float32 a ) { return graph.AddConstant( &a, 1 ); }
Int32 K2( CAssetMaterialGraph& graph, Float32 a, Float32 b ) { const Float32 v[ 2 ] = { a, b }; return graph.AddConstant( v, 2 ); }
Int32 K3( CAssetMaterialGraph& graph, Float32 a, Float32 b, Float32 c ) { const Float32 v[ 3 ] = { a, b, c }; return graph.AddConstant( v, 3 ); }

/** A graph with one output: roughness for a scalar node, baseColor for a three wide node */
bool
EvaluateNode( CAssetMaterialGraph& graph, Int32 node, Float32 out[ 4 ], UInt32& width, CORE::CString::StringSet* problems = GUCEF_NULL )
{
    const char* output = 1 == graph.nodes[ node ].width ? "roughness" : ( 3 == graph.nodes[ node ].width ? "baseColor" : "emissive" );
    graph.outputs.clear();
    graph.outputs[ output ] = node;
    CORE::CString problem;
    if ( !graph.Validate( problem ) )
        return false;
    CTestSampler sampler;
    CMaterialGraphEvaluator evaluator( graph, sampler );
    CMaterialGraphEvaluator::SContext context;
    if ( !evaluator.Evaluate( output, context, out, width ) )
        return false;
    if ( GUCEF_NULL != problems )
        *problems = evaluator.GetProblems();
    return true;
}

/** The first component of a scalar result */
Float32
Scalar( CAssetMaterialGraph& graph, Int32 node )
{
    Float32 out[ 4 ] = { -999.0f, 0, 0, 0 };
    UInt32 width = 0;
    return EvaluateNode( graph, node, out, width ) && 1 == width ? out[ 0 ] : -999.0f;
}

CAssetMaterialGraph
MakeSmallGraph( void )
{
    CAssetMaterialGraph graph;
    graph.name = "Small";
    graph.domain = "surface";
    const Float32 defaults[ 3 ] = { 0.1f, 0.2f, 0.3f };
    graph.AddParameter( "Tint", "float3", defaults, 3 );
    graph.AddTexture( "Known", "2d", true );
    const Int32 tint = graph.AddParameterNode( "Tint" );
    const Int32 uv = Op( graph, "texCoord", TIds() );
    const Int32 sample = Op( graph, "sample2d", Ids( graph.AddTextureNode( "Known" ), uv ) );
    const Int32 mixed = Op( graph, "mul", Ids( tint, Swz( graph, sample, "rgb" ) ) );
    graph.outputs[ "baseColor" ] = mixed;
    graph.outputs[ "roughness" ] = K1( graph, 0.25f );
    return graph;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetMaterialGraphTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Material graph: arithmetic ops give the values of their definitions, with the documented clamps" )
    try
    {
        CAssetMaterialGraph g;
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

    GUCEF_TESTFW_TESTCASE( "Material graph: vector ops, scalar broadcast, swizzle and append" )
    try
    {
        CAssetMaterialGraph g;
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

    GUCEF_TESTFW_TESTCASE( "Material graph: parameters, texture sampling, units and the problems of ops the CPU cannot do" )
    try
    {
        CAssetMaterialGraph graph = MakeSmallGraph();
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
        CAssetMaterialGraph units;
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
        CAssetMaterialGraph problems;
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

    GUCEF_TESTFW_TESTCASE( "Material graph: the intrinsics (dither, colour spaces, black body, hue shift, noise) have the documented values" )
    try
    {
        typedef CMaterialGraphIntrinsics TI;
        // the 4x4 Bayer thresholds are k / 17: every value once in a 4x4 block
        Float32 sum = 0.0f;
        bool inRange = true;
        for ( UInt32 y=0; y<4; ++y )
            for ( UInt32 x=0; x<4; ++x )
            {
                const Float32 t = TI::DitherThreshold( (Float32) x, (Float32) y );
                sum += t;
                inRange = inRange && t > 0.0f && t < 1.0f;
            }
        ASSERT_TRUE( inRange && Near( 8.0f, sum, 1e-3f ) );     // 1 + 2 + ... + 16 = 136; 136 / 17 = 8
        ASSERT_TRUE( Near( TI::DitherThreshold( 1.0f, 2.0f ), TI::DitherThreshold( 5.0f, 6.0f ) ) );

        // colour spaces: sRGB 0.5 is linear 0.2140; the round trip returns the colour; HSV of pure red
        const Float32 rgb[ 3 ] = { 0.5f, 0.25f, 0.75f };
        Float32 linear[ 3 ], back[ 3 ], hsv[ 3 ];
        TI::ConvertColourSpace( rgb, TI::SPACE_RGB, TI::SPACE_LINEAR, linear );
        ASSERT_TRUE( Near( 0.2140f, linear[ 0 ], 1e-3f ) );
        TI::ConvertColourSpace( linear, TI::SPACE_LINEAR, TI::SPACE_RGB, back );
        ASSERT_TRUE( Near( 0.5f, back[ 0 ], 1e-3f ) && Near( 0.25f, back[ 1 ], 1e-3f ) && Near( 0.75f, back[ 2 ], 1e-3f ) );
        const Float32 red[ 3 ] = { 1.0f, 0.0f, 0.0f };
        TI::ConvertColourSpace( red, TI::SPACE_RGB, TI::SPACE_HSV, hsv );
        ASSERT_TRUE( Near( 0.0f, hsv[ 0 ], 1e-3f ) && Near( 1.0f, hsv[ 1 ], 1e-3f ) && Near( 1.0f, hsv[ 2 ], 1e-3f ) );
        const Float32 green[ 3 ] = { 0.0f, 1.0f, 0.0f };
        TI::ConvertColourSpace( green, TI::SPACE_RGB, TI::SPACE_HSV, hsv );
        ASSERT_TRUE( Near( 1.0f / 3.0f, hsv[ 0 ], 1e-3f ) );
        TI::ConvertColourSpace( hsv, TI::SPACE_HSV, TI::SPACE_RGB, back );
        ASSERT_TRUE( Near( 0.0f, back[ 0 ], 1e-3f ) && Near( 1.0f, back[ 1 ], 1e-3f ) && Near( 0.0f, back[ 2 ], 1e-3f ) );

        // the hue shift: a full turn is the identity, a third of a turn takes red to green, the grey axis stays
        Float32 shifted[ 3 ];
        TI::HueShift( red, 1.0f, shifted );
        ASSERT_TRUE( Near( 1.0f, shifted[ 0 ], 1e-3f ) && Near( 0.0f, shifted[ 1 ], 1e-3f ) );
        TI::HueShift( red, 1.0f / 3.0f, shifted );
        ASSERT_TRUE( Near( 0.0f, shifted[ 0 ], 1e-3f ) && Near( 1.0f, shifted[ 1 ], 1e-3f ) && Near( 0.0f, shifted[ 2 ], 1e-3f ) );
        const Float32 grey[ 3 ] = { 0.4f, 0.4f, 0.4f };
        TI::HueShift( grey, 0.3f, shifted );
        ASSERT_TRUE( Near( 0.4f, shifted[ 0 ], 1e-3f ) && Near( 0.4f, shifted[ 2 ], 1e-3f ) );

        // black body: warm below the white point, cold above it
        Float32 warm[ 3 ], cold[ 3 ];
        TI::BlackBody( 2000.0f, warm );
        TI::BlackBody( 12000.0f, cold );
        ASSERT_TRUE( warm[ 0 ] > warm[ 2 ] && cold[ 2 ] > cold[ 0 ] );

        // noise: deterministic, within the output range, and different for different positions
        TI::SNoiseParameters parameters;
        parameters.outputMin = 0.0f; parameters.outputMax = 1.0f;
        for ( UInt32 f=0; f<=(UInt32) TI::NOISE_VORONOI; ++f )
        {
            parameters.function = (TI::ENoiseFunction) f;
            parameters.levels = 3;
            bool inside = true, varies = false, repeats = true;
            Float32 first = 0.0f;
            for ( UInt32 i=0; i<40; ++i )
            {
                const Float32 position[ 3 ] = { 0.37f * i, 1.13f * i + 0.2f, 0.71f * i };
                const Float32 value = TI::Noise( position, parameters );
                inside = inside && value >= -1e-4f && value <= 1.0001f;
                repeats = repeats && Near( value, TI::Noise( position, parameters ), 1e-6f );
                if ( 0 == i ) first = value; else varies = varies || !Near( first, value, 1e-3f );
            }
            ASSERT_TRUE( inside && repeats && varies );
        }

        // the Unity nodes stay in their range
        bool unityInside = true;
        for ( UInt32 i=0; i<30; ++i )
        {
            const Float32 gradient = TI::UnityGradientNoise( 0.13f * i, 0.29f * i, 7.0f );
            const Float32 simple = TI::UnitySimpleNoise( 0.13f * i, 0.29f * i, 7.0f );
            Float32 distance = 0.0f, cell = 0.0f;
            TI::UnityVoronoi( 0.13f * i, 0.29f * i, 2.0f, 5.0f, distance, cell );
            unityInside = unityInside && gradient >= 0.0f && gradient <= 1.0f && simple >= 0.0f && simple <= 1.0f && distance >= 0.0f && cell >= 0.0f && cell <= 1.0f;
        }
        ASSERT_TRUE( unityInside );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: Validate names a cycle, a width mismatch, an unknown op, output, parameter and texture" )
    try
    {
        CORE::CString problem;
        CAssetMaterialGraph good = MakeSmallGraph();
        ASSERT_TRUE( good.Validate( problem ) );

        // a cycle: a node that reads itself
        CAssetMaterialGraph cycle;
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
        CAssetMaterialGraph chain;
        const Int32 c0 = K1( chain, 1.0f );
        const Int32 c1 = Op( chain, "negate", Ids( c0 ) );
        const Int32 c2 = Op( chain, "abs", Ids( c1 ) );
        roots.clear();
        roots.push_back( c2 );
        ASSERT_TRUE( chain.GetEvaluationOrder( roots, order ) && 3 == order.size() && c0 == order[ 0 ] && c2 == order[ 2 ] );

        // a wrong node width
        CAssetMaterialGraph wide = MakeSmallGraph();
        wide.nodes[ wide.outputs[ "baseColor" ] ].width = 2;
        ASSERT_FALSE( wide.Validate( problem ) );

        // an unknown op, an unknown output, an output of the wrong width, a parameter and a texture that are not defined
        CAssetMaterialGraph unknownOp = MakeSmallGraph();
        unknownOp.nodes[ unknownOp.outputs[ "roughness" ] ].op = "frobnicate";
        ASSERT_FALSE( unknownOp.Validate( problem ) );
        CAssetMaterialGraph unknownOutput = MakeSmallGraph();
        unknownOutput.outputs[ "shininess" ] = unknownOutput.outputs[ "roughness" ];
        ASSERT_FALSE( unknownOutput.Validate( problem ) );
        CAssetMaterialGraph wrongOutput = MakeSmallGraph();
        wrongOutput.outputs[ "baseColor" ] = K2( wrongOutput, 1.0f, 2.0f );         // baseColor takes three floats or a scalar
        ASSERT_FALSE( wrongOutput.Validate( problem ) );
        CAssetMaterialGraph scalarOutput = MakeSmallGraph();
        scalarOutput.outputs[ "baseColor" ] = scalarOutput.outputs[ "roughness" ];  // a scalar broadcasts
        ASSERT_TRUE( scalarOutput.Validate( problem ) );
        CAssetMaterialGraph noParameter = MakeSmallGraph();
        noParameter.parameters = CORE::CDataNode( "parameters", GUCEF_DATATYPE_ARRAY );
        ASSERT_FALSE( noParameter.Validate( problem ) );
        CAssetMaterialGraph noTexture = MakeSmallGraph();
        noTexture.textures = CORE::CDataNode( "textures", GUCEF_DATATYPE_ARRAY );
        ASSERT_FALSE( noTexture.Validate( problem ) );
        CAssetMaterialGraph badDomain = MakeSmallGraph();
        badDomain.domain = "nonsense";
        ASSERT_FALSE( badDomain.Validate( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material graph: Serialize and Deserialize round trip, also through the JSON text, and the hash ignores the name" )
    try
    {
        const CAssetMaterialGraph graph = MakeSmallGraph();
        CORE::CDataNode node( "graph", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( graph.Serialize( node ) );
        ASSERT_TRUE( "gupmatgraph" == node.GetAttributeValueOrChildValueByName( "format" ).AsString() );

        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed ) );
        CAssetMaterialGraph back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        CORE::CString problem;
        ASSERT_TRUE( back.Validate( problem ) );
        ASSERT_TRUE( graph.nodes.size() == back.nodes.size() && graph.outputs == back.outputs && "Small" == back.name );
        ASSERT_TRUE( graph.GetHash() == back.GetHash() );

        // the same values after the round trip
        CTestSampler sampler;
        CMaterialGraphEvaluator before( graph, sampler ), after( back, sampler );
        CMaterialGraphEvaluator::SContext context;
        context.uv[ 0 ][ 0 ] = 0.3f; context.uv[ 0 ][ 1 ] = 0.9f;
        Float32 a[ 4 ], b[ 4 ];
        UInt32 widthA = 0, widthB = 0;
        ASSERT_TRUE( before.Evaluate( "baseColor", context, a, widthA ) && after.Evaluate( "baseColor", context, b, widthB ) );
        ASSERT_TRUE( widthA == widthB && Near( a[ 0 ], b[ 0 ] ) && Near( a[ 1 ], b[ 1 ] ) && Near( a[ 2 ], b[ 2 ] ) );

        // the hash: SHA-256 as 64 hex characters, equal for graphs that differ only in the name, different for another value
        ASSERT_TRUE( 64 == graph.GetHash().Length() );
        CAssetMaterialGraph renamed = graph;
        renamed.name = "Other";
        ASSERT_TRUE( graph.GetHash() == renamed.GetHash() );
        CAssetMaterialGraph changed = graph;
        const Float32 other = 0.26f;
        changed.nodes[ changed.outputs[ "roughness" ] ].attributes.DelChild( "value" );
        changed.nodes[ changed.outputs[ "roughness" ] ].attributes.SetValuesOfChildByName( "value", CORE::CDataNode::TVariantVector( 1, CORE::CVariant( other ) ) );
        ASSERT_TRUE( graph.GetHash() != changed.GetHash() );

        // a document that is not a gupmatgraph is refused
        CORE::CDataNode foreign( "graph", GUCEF_DATATYPE_OBJECT );
        foreign.SetAttribute( "format", "other" );
        CAssetMaterialGraph refused;
        ASSERT_FALSE( refused.Deserialize( foreign ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
