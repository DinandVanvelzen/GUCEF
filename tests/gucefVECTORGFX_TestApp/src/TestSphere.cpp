/*
 *  gucefVECTORGFX_TestApp: GUCEF test application for the VectorGfx module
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
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERESHADER_H
#include "gucefVECTORGFX_CSphereShader.h"
#define GUCEF_VECTORGFX_CSPHERESHADER_H
#endif /* GUCEF_VECTORGFX_CSPHERESHADER_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERERENDERQUEUE_H
#include "gucefVECTORGFX_CSphereRenderQueue.h"
#define GUCEF_VECTORGFX_CSPHERERENDERQUEUE_H
#endif /* GUCEF_VECTORGFX_CSPHERERENDERQUEUE_H ? */

#include "TestSphere.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/**
 *  A lit globe that uses every kind of node and every part of the shading, and a glowing sphere. The expected values below come from the
 *  reference implementation the format was designed with (numpy), so they pin the noise, the hashes, the order of the random draws
 *  and the shading formulas: renders of a recipe look the same everywhere.
 */
const char* const g_globe =
    "{ \"format\": \"gupvgfx\", \"version\": 1, \"width\": 100, \"height\": 100,\n"
    "  \"params\": { \"temperature\": \"10\", \"liquid\": \"-0.05\", \"wet\": \"0.1\", \"kind\": \"plain\" },\n"
    "  \"rules\": [ { \"when\": { \"kind\": \"wet\" }, \"set\": { \"wet\": \"0.4\" } } ],\n"
    "  \"nodes\": [ { \"type\": \"sphere\", \"id\": \"globe\", \"light\": \"-0.6 0.4 0.7\",\n"
    "    \"variation\": { \"liquid\": 0.05, \"polarCap\": 0.08, \"hue\": 6, \"saturation\": 0.1 },\n"
    "    \"field\": {\n"
    "      \"nodes\": [\n"
    "        { \"id\": \"w\", \"kind\": \"warp\", \"strength\": 0.3, \"frequency\": 1.1, \"octaves\": 4, \"seed\": 11 },\n"
    "        { \"id\": \"cont\", \"kind\": \"noise\", \"input\": \"w\", \"fractal\": \"hybrid\", \"frequency\": 1.2, \"octaves\": 8, \"H\": 0.3, \"offset\": 0.75, \"seed\": 1 },\n"
    "        { \"id\": \"mnt\", \"kind\": \"noise\", \"input\": \"w\", \"fractal\": \"ridged\", \"frequency\": 2.8, \"octaves\": 6, \"seed\": 2 },\n"
    "        { \"id\": \"mnt01\", \"kind\": \"remap\", \"input\": \"mnt\", \"from\": \"-1 1\", \"to\": \"0 1\" },\n"
    "        { \"id\": \"mmask\", \"kind\": \"smoothstep\", \"input\": \"cont\", \"edge0\": 0.05, \"edge1\": 0.6 },\n"
    "        { \"id\": \"mntm\", \"kind\": \"mul\", \"inputs\": [ \"mnt01\", \"mmask\" ] },\n"
    "        { \"id\": \"det\", \"kind\": \"noise\", \"fractal\": \"billow\", \"frequency\": 9, \"octaves\": 5, \"seed\": 3, \"stretch\": \"1 1.5 1\" },\n"
    "        { \"id\": \"cr\", \"kind\": \"craters\", \"seed\": 4, \"turbulence\": 0.15, \"scales\": [ { \"frequency\": 3, \"density\": 0.4, \"radius\": \"0.2 0.4\", \"depth\": 0.12, \"rim\": 0.05, \"peak\": 0.04 } ] },\n"
    "        { \"id\": \"elevation\", \"kind\": \"add\", \"inputs\": [ \"cont\", \"mntm\", \"det\", \"cr\" ], \"weights\": [ 1.0, 0.5, 0.04, 0.6 ] },\n"
    "        { \"id\": \"h0\", \"kind\": \"noise\", \"input\": \"w\", \"fractal\": \"fbm\", \"frequency\": 1.7, \"octaves\": 6, \"seed\": 5 },\n"
    "        { \"id\": \"humidity\", \"kind\": \"remap\", \"input\": \"h0\", \"from\": \"=-0.8-$wet =0.8-$wet\", \"to\": \"0 1\" },\n"
    "        { \"id\": \"sw\", \"kind\": \"swirl\", \"count\": 3, \"radius\": 0.5, \"angle\": 2.0, \"latitude\": 0.7, \"seed\": 21 },\n"
    "        { \"id\": \"c0\", \"kind\": \"noise\", \"input\": \"sw\", \"fractal\": \"fbm\", \"frequency\": 2.0, \"octaves\": 6, \"seed\": 7, \"stretch\": \"1 1.6 1\" },\n"
    "        { \"id\": \"cl\", \"kind\": \"noise\", \"basis\": \"cells\", \"fractal\": \"fbm\", \"frequency\": 3.0, \"octaves\": 3, \"seed\": 8 },\n"
    "        { \"id\": \"cloud\", \"kind\": \"mix\", \"a\": \"c0\", \"b\": \"cl\", \"t\": \"k\" },\n"
    "        { \"id\": \"k\", \"kind\": \"constant\", \"value\": 0.2 },\n"
    "        { \"id\": \"cells\", \"kind\": \"cells\", \"frequency\": 6, \"output\": \"f2-f1\", \"seed\": 9 },\n"
    "        { \"id\": \"crack\", \"kind\": \"smoothstep\", \"input\": \"cells\", \"edge0\": 0.12, \"edge1\": 0.0 },\n"
    "        { \"id\": \"lat\", \"kind\": \"coord\", \"axis\": \"lat\" },\n"
    "        { \"id\": \"alat\", \"kind\": \"abs\", \"input\": \"lat\" },\n"
    "        { \"id\": \"lon\", \"kind\": \"coord\", \"axis\": \"lon\" },\n"
    "        { \"id\": \"sp\", \"kind\": \"spot\", \"centre\": \"0.3 0.2 1\", \"radius\": 0.4, \"scale\": \"1 0.6 1\" },\n"
    "        { \"id\": \"cv\", \"kind\": \"curve\", \"input\": \"alat\", \"stops\": [ { \"at\": 0, \"value\": 0 }, { \"at\": 0.5, \"value\": 0.8 }, { \"at\": 1, \"value\": 1 } ] },\n"
    "        { \"id\": \"tr\", \"kind\": \"terrace\", \"input\": \"cv\", \"steps\": 4, \"sharpness\": 0.5 },\n"
    "        { \"id\": \"pw\", \"kind\": \"pow\", \"input\": \"lon\", \"exponent\": 1.5 },\n"
    "        { \"id\": \"mx\", \"kind\": \"max\", \"inputs\": [ \"sp\", \"tr\" ] },\n"
    "        { \"id\": \"mn\", \"kind\": \"min\", \"inputs\": [ \"mx\", \"pw\" ], \"weights\": [ 1, 0.5 ] },\n"
    "        { \"id\": \"emissive\", \"kind\": \"mul\", \"inputs\": [ \"crack\", \"h0\" ] },\n"
    "        { \"id\": \"tint\", \"kind\": \"clamp\", \"input\": \"mn\", \"min\": 0, \"max\": 0.6 }\n"
    "      ],\n"
    "      \"outputs\": { \"elevation\": \"elevation\", \"humidity\": \"humidity\", \"cloud\": \"cloud\", \"emissive\": \"emissive\", \"tint\": \"tint\" } },\n"
    "    \"surface\": { \"liquidLevel\": \"$liquid\", \"bump\": 0.05, \"liquidBump\": 0.1, \"tintColour\": \"#800000\",\n"
    "      \"lut\": { \"solidRange\": 1.0, \"latitudeCooling\": 0.4,\n"
    "        \"liquid\": { \"depthRange\": 0.6, \"stops\": \"0 #008a8a 0.4 #006a6a 1 #000038\" },\n"
    "        \"slices\": [\n"
    "          { \"temperature\": -0.5, \"rows\": [ { \"elevation\": 0, \"dry\": \"#8a8a8a\", \"wet\": \"#6a6a6a\" }, { \"elevation\": 1, \"dry\": \"#d0d0d0\", \"wet\": \"#e8e8e8\" } ] },\n"
    "          { \"temperature\": 0.3, \"rows\": [ { \"elevation\": 0, \"dry\": \"#b8b800\", \"wet\": \"#006a00\" }, { \"elevation\": 0.5, \"dry\": \"#8a8a00\", \"wet\": \"#5a5a00\" }, { \"elevation\": 1, \"dry\": \"#a00000\", \"wet\": \"#808080\" } ] } ] },\n"
    "      \"rock\": { \"from\": 0.5, \"to\": 0.9, \"colour\": \"#606000\" },\n"
    "      \"polarCap\": { \"latitude\": 0.7, \"height\": 0.4, \"threshold\": -0.2, \"edgeNoise\": 0.2 },\n"
    "      \"specular\": { \"power\": 30, \"strength\": 0.4 } },\n"
    "    \"clouds\": { \"coverage\": 0.1, \"softness\": 0.3, \"opacity\": 0.85, \"shadow\": 0.4, \"shadowOffset\": 0.03 },\n"
    "    \"emissive\": { \"needsLightsOn\": 1, \"solidOnly\": true, \"nightOnly\": 1, \"strength\": 1.5, \"colour\": \"#ffff00\" },\n"
    "    \"atmosphere\": { \"colour\": \"#0000ff\", \"strength\": 0.7, \"power\": 2.0, \"halo\": 0.08, \"haloStrength\": 0.6 } } ] }\n";

const char* const g_glow =
    "{ \"format\": \"gupvgfx\", \"version\": 1, \"width\": 100, \"height\": 100,\n"
    "  \"params\": { \"colour\": \"#ffff00\" },\n"
    "  \"nodes\": [ { \"type\": \"sphere\", \"mode\": \"luminous\",\n"
    "    \"field\": {\n"
    "      \"nodes\": [\n"
    "        { \"id\": \"g1\", \"kind\": \"noise\", \"fractal\": \"fbm\", \"frequency\": 6, \"octaves\": 5, \"lacunarity\": 2.02, \"seed\": 31 },\n"
    "        { \"id\": \"g2\", \"kind\": \"noise\", \"fractal\": \"billow\", \"frequency\": 16, \"octaves\": 3, \"seed\": 32 },\n"
    "        { \"id\": \"gm\", \"kind\": \"add\", \"inputs\": [ \"g1\", \"g2\" ], \"weights\": [ 0.6, 0.4 ] },\n"
    "        { \"id\": \"grain\", \"kind\": \"remap\", \"input\": \"gm\", \"from\": \"-1 1\", \"to\": \"0 1\" },\n"
    "        { \"id\": \"s0\", \"kind\": \"noise\", \"fractal\": \"fbm\", \"frequency\": 1.2, \"octaves\": 4, \"seed\": 33 },\n"
    "        { \"id\": \"spots\", \"kind\": \"smoothstep\", \"input\": \"s0\", \"edge0\": 0.3, \"edge1\": 0.7 } ],\n"
    "      \"outputs\": { \"grain\": \"grain\", \"spots\": \"spots\" } },\n"
    "    \"luminous\": { \"colour\": \"$colour\", \"core\": \"#ffffff\", \"hot\": \"#ffff00\", \"grain\": 0.6, \"spotAmount\": 0.5 },\n"
    "    \"aura\": { \"size\": 0.25, \"flare\": 1.5, \"bloom\": 0.8, \"colour\": \"#ffff00\" } } ] }\n";

/** Six directions (normalised before use) */
const Float64 g_points[ 6 ][ 3 ] = { { 0.3, 0.5, 0.81 }, { -0.7, 0.1, 0.7 }, { 0.0, -0.95, 0.31 }, { 0.6, -0.3, -0.74 }, { -0.2, 0.98, -0.05 }, { 1.0, 0.0, 0.0 } };

const Float64 g_elevation[ 6 ] = { -0.33204661972261251, -0.76494383190826087, -0.19392268898082748, -0.050161913292025878, -0.59728172731250406, -0.52111182549205148 };
const Float64 g_elevationLod12[ 6 ] = { -0.30911326705172804, -0.76284056393344513, -0.24129784487649517, -0.15006624589451437, -0.57597421484636446, -0.53622992123480129 };
const Float64 g_humidity[ 6 ] = { 0.70406720879508622, 0.83996702912250143, 0.80949807328543466, 0.59002147959606166, 0.3768952867723131, 0.82776435829896466 };
const Float64 g_humidityWet[ 6 ] = { 0.89156720879508633, 1.0274670291225014, 0.99699807328543466, 0.77752147959606177, 0.56439528677231321, 1.0152643582989647 };
const Float64 g_cloud[ 6 ] = { 0.06739911763955124, -0.6069917266669016, 0.50949052419575946, 0.20250343459607864, -0.087617171111641662, 0.053415363573434738 };
const Float64 g_emissive[ 6 ] = { 0, 0, 0, 0.043695272460864555, -0.2261798107072836, 0 };
const Float64 g_tint[ 6 ] = { 0.018969127620910072, 0, 0, 0.25, 0, 0 };
const Float64 g_instanceBase[ 9 ] = { -0.059149564695355261, -0.027722121555004142, 0.99786412550649362, 0.98064546690154897, 0.18528509276413896, 0.063276398797871114, -0.18664350307951449, 0.98229370270600525, 0.016226040254271323 };
const Float64 g_instanceTilt[ 9 ] = { 0.98737269404724348, -0.14807361124600801, 0.05629714648589719, 0.15841452916285323, 0.92291938893417247, -0.35089120604467311, 0, 0.35537868138359091, 0.9347224148473493 };
const Float64 g_instanceNumbers[ 8 ] = { 0.047048632836494159, -0.017340492240358038, 3.4119158189753036, 1.0018320245930914, 0, 1, 0.71507783301151617, 0.29360713732718324 };

/** The lit globe of seed 12345 at a radius of 24, turned 0.1, lights on: mean of the premultiplied pixels, and some pixels ( y, x, rgba ) */
const Float64 g_globeMean[ 4 ] = { 0.16591089341588525, 0.19100177530576992, 0.24456768785626531, 0.6054648147306736 };
const Float64 g_globePixels[ 5 ][ 6 ] = { { 27, 27, 0.033885818506168022, 0.39159950181744463, 0.34317126770146161, 1 },
    { 20, 18, 0.91288224799997686, 0.91412592948485893, 0.92730046206450245, 1 },
    { 35, 10, 3.2573056940128659e-05, 0.38661382381672105, 0.43722784441541468, 1 },
    { 10, 30, 0.70864452114111298, 0.70927438950730526, 0.77508892301168819, 1 },
    { 27, 2, 0, 0, 0.027590537237936894, 0.027590537237936894 } };

/** The glowing sphere of seed 777 at a radius of 20, turned 0.3, supersampled 2 x 2 */
const Float64 g_glowMean[ 4 ] = { 0.44189859644281282, 0.44189859644281282, 0.12929412590188433, 0.50630127641847722 };
const Float64 g_glowPixels[ 3 ][ 6 ] = { { 25, 25, 0.94344254545277628, 0.94344254545277628, 0.060527033627829699, 1 },
    { 12, 20, 0.90283872628868733, 0.90283872628868733, 0.2345366444588875, 1 },
    { 25, 1, 0.010975835143435799, 0.010975835143435799, 0, 0.010975835143435799 } };

bool
LoadJson( const char* text, CORE::CDataNode& tree )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        return false;
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( (UInt32) strlen( text ), text );
    CORE::CDynamicBufferAccess access( buffer );
    return codec->BuildDataTree( &tree, &access );
}

void
Points( Float64* points )
{
    for ( UInt32 i=0; i<6; ++i )
    {
        const Float64 l = sqrt( g_points[ i ][ 0 ] * g_points[ i ][ 0 ] + g_points[ i ][ 1 ] * g_points[ i ][ 1 ] + g_points[ i ][ 2 ] * g_points[ i ][ 2 ] );
        for ( UInt32 k=0; k<3; ++k )
            points[ 3 * i + k ] = g_points[ i ][ k ] / l;
    }
}

bool
Near( const Float64* a, const Float64* b, UInt32 count, Float64 tolerance )
{
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( fabs( a[ i ] - b[ i ] ) > tolerance )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestSphere: value " << CORE::ToString( i ) << " is " << CORE::ToString( a[ i ] ) << " and not " << CORE::ToString( b[ i ] ) );
            return false;
        }
    }
    return true;
}

bool
Channel( const CFieldGraph& graph, const char* channel, Float64 maxFrequency, const Float64* expected )
{
    Float64 points[ 18 ];
    Points( points );
    Float64 values[ 6 ];
    const CFieldBatch batch( points, 6, maxFrequency );
    GUCEF::vector< CORE::CString > channels;
    channels.push_back( channel );
    Float64* outputs[ 1 ] = { values };
    CFieldGraph::CScratch scratch;
    if ( !graph.Evaluate( batch, channels, outputs, scratch ) )
        return false;
    return Near( values, expected, 6, 1e-9 );
}

/** The mean of the premultiplied pixels */
void
Mean( const GUCEF::vector< Float32 >& pixels, Float64* mean )
{
    for ( UInt32 k=0; k<4; ++k )
        mean[ k ] = 0.0;
    const size_t count = pixels.size() / 4;
    for ( size_t i=0; i<count; ++i )
        for ( UInt32 k=0; k<4; ++k )
            mean[ k ] += pixels[ 4 * i + k ];
    for ( UInt32 k=0; k<4; ++k )
        mean[ k ] /= (Float64) count;
}

bool
Pixel( const GUCEF::vector< Float32 >& pixels, UInt32 size, const Float64* expected, Float64 tolerance )
{
    const UInt32 y = (UInt32) expected[ 0 ], x = (UInt32) expected[ 1 ];
    Float64 actual[ 4 ];
    for ( UInt32 k=0; k<4; ++k )
        actual[ k ] = pixels[ 4 * ( (size_t) y * size + x ) + k ];
    return Near( actual, expected + 2, 4, tolerance );
}

/** The brightness of a pixel of an RGBA8 picture */
UInt32
Brightness( const GUCEF::vector< UInt8 >& rgba, UInt32 size, UInt32 x, UInt32 y )
{
    const UInt8* p = &rgba[ 4 * ( (size_t) y * size + x ) ];
    return (UInt32) p[ 0 ] + p[ 1 ] + p[ 2 ];
}

/**
 *  How far the fast picture (from a baked surface) is from the one the shader gives, in the 0 .. 255 of the pixels over the disc: the mean
 *  and the largest mean over a block of 4 x 4; 'brightness' is the mean of the pixels of the fast picture over that of the other
 */
void
CompareFast( const GUCEF::vector< Float32 >& exact, const GUCEF::vector< Float32 >& fast, UInt32 size, Float64& mean, Float64& block, Float64& brightness )
{
    mean = 0.0;
    block = 0.0;
    brightness = 0.0;
    Float64 sum = 0.0, sumExact = 0.0, sumFast = 0.0, count = 0.0;
    for ( size_t i=0; i<exact.size() / 4; ++i )
    {
        Float64 e = 0.0;
        for ( UInt32 k=0; k<4; ++k )
        {
            const Float64 diff = fabs( (Float64) exact[ 4 * i + k ] - fast[ 4 * i + k ] ) * 255.0;
            e += diff;
            sumExact += exact[ 4 * i + k ];
            sumFast += fast[ 4 * i + k ];
        }
        sum += e / 4.0;
        count += 1.0;
    }
    mean = count > 0.0 ? sum / count : 0.0;
    brightness = sumExact > 0.0 ? sumFast / sumExact : 0.0;
    for ( UInt32 by=0; by+4<=size; by+=4 )
        for ( UInt32 bx=0; bx+4<=size; bx+=4 )
        {
            Float64 diff = 0.0;
            for ( UInt32 y=by; y<by+4; ++y )
                for ( UInt32 x=bx; x<bx+4; ++x )
                    for ( UInt32 k=0; k<4; ++k )
                    {
                        const size_t at = 4 * ( (size_t) y * size + x ) + k;
                        diff += ( exact[ at ] - fast[ at ] ) * 255.0;
                    }
            diff = fabs( diff ) / 64.0;
            if ( diff > block )
                block = diff;
        }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSphereTests( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true ) )
            pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true );
    }

    GUCEF_TESTFW_TESTCASE( "Sphere: a field graph read through a codec gives the values of the reference" )
    // before the try: a skip is thrown
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
    try
    {
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( g_globe, tree ) );
        CSphereRecipe recipe;
        ASSERT_TRUE( recipe.Read( tree ) && recipe.IsValid() );
        CDrawingParameters parameters;
        recipe.ResolveParameters( CDrawingParameters(), parameters );
        const CORE::CDataNode* field = recipe.GetSphereNode().FindChild( "field" );
        ASSERT_TRUE( GUCEF_NULL != field );
        CFieldGraph graph;
        ASSERT_TRUE( graph.Read( *field, parameters ) );
        ASSERT_TRUE( graph.HasChannel( "elevation" ) && graph.HasChannel( "cloud" ) && !graph.HasChannel( "overlay" ) );
        ASSERT_TRUE( Channel( graph, "elevation", 0.0, g_elevation ) );
        ASSERT_TRUE( Channel( graph, "humidity", 0.0, g_humidity ) );
        ASSERT_TRUE( Channel( graph, "cloud", 0.0, g_cloud ) );
        ASSERT_TRUE( Channel( graph, "emissive", 0.0, g_emissive ) );
        ASSERT_TRUE( Channel( graph, "tint", 0.0, g_tint ) );
        // the detail limit fades the fine octaves
        ASSERT_TRUE( Channel( graph, "elevation", 12.0, g_elevationLod12 ) );

        // a rule of the recipe changes a parameter that an expression uses
        CDrawingParameters wet;
        wet.Set( "kind", "wet" );
        recipe.ResolveParameters( wet, parameters );
        CFieldGraph wetGraph;
        ASSERT_TRUE( wetGraph.Read( *field, parameters ) );
        ASSERT_TRUE( Channel( wetGraph, "humidity", 0.0, g_humidityWet ) );
        ASSERT_TRUE( Channel( wetGraph, "elevation", 0.0, g_elevation ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sphere: graphs that are not valid are refused" )
    try
    {
        CORE::CDataNode field( "field" );
        CORE::CDataNode* nodes = field.AddChild( "nodes" );
        CORE::CDataNode* a = nodes->AddChild( "a" );
        a->SetAttribute( "id", "a" );
        a->SetAttribute( "kind", "abs" );
        a->SetAttribute( "input", "b" );
        CORE::CDataNode* b = nodes->AddChild( "b" );
        b->SetAttribute( "id", "b" );
        b->SetAttribute( "kind", "abs" );
        b->SetAttribute( "input", "a" );
        field.AddChild( "outputs" )->SetAttribute( "elevation", "a" );
        CFieldGraph graph;
        // a cycle
        ASSERT_FALSE( graph.Read( field, CDrawingParameters() ) );
        // an input that does not exist
        b->SetAttribute( "input", "missing" );
        ASSERT_FALSE( graph.Read( field, CDrawingParameters() ) );
        // a kind nobody registered
        b->SetAttribute( "kind", "teleport" );
        ASSERT_FALSE( graph.Read( field, CDrawingParameters() ) );
        // a parameter that is not given
        b->SetAttribute( "kind", "constant" );
        b->SetAttribute( "value", "$nothing" );
        ASSERT_FALSE( graph.Read( field, CDrawingParameters() ) );
        b->SetAttribute( "value", "-0.5" );
        ASSERT_TRUE( graph.Read( field, CDrawingParameters() ) );
        Float64 point[ 3 ] = { 0.0, 0.0, 1.0 }, value = 0.0;
        const CFieldBatch batch( point, 1, 0.0 );
        GUCEF::vector< CORE::CString > channels;
        channels.push_back( "elevation" );
        Float64* outputs[ 1 ] = { &value };
        CFieldGraph::CScratch scratch;
        ASSERT_TRUE( graph.Evaluate( batch, channels, outputs, scratch ) && 0.5 == value );
        // a channel the graph does not have gives zeros
        channels[ 0 ] = "humidity";
        ASSERT_TRUE( graph.Evaluate( batch, channels, outputs, scratch ) && 0.0 == value );

        // a drawing without a sphere node is no recipe
        CORE::CDataNode document( "drawing" );
        document.SetAttribute( "format", "gupvgfx" );
        document.AddChild( "nodes" );
        CSphereRecipe recipe;
        ASSERT_FALSE( recipe.Read( document ) || recipe.IsValid() );
        CSphereShader shader;
        ASSERT_FALSE( shader.Setup( recipe, CDrawingParameters() ) || shader.IsSetup() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sphere: an instance of a seed is the same everywhere" )
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
    try
    {
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( g_globe, tree ) );
        CSphereRecipe recipe;
        ASSERT_TRUE( recipe.Read( tree ) );
        CSphereShader shader;
        ASSERT_TRUE( shader.Setup( recipe, CDrawingParameters() ) && !shader.IsLuminous() );
        CSphereInstance instance;
        shader.MakeInstance( 12345, instance );
        Float64 base[ 9 ], tilt[ 9 ];
        instance.GetBaseRotation().ToRowMajor( base );
        instance.GetAxisTilt().ToRowMajor( tilt );
        ASSERT_TRUE( Near( base, g_instanceBase, 9, 1e-12 ) );
        ASSERT_TRUE( Near( tilt, g_instanceTilt, 9, 1e-12 ) );
        const Float64 numbers[ 8 ] = { instance.GetLiquidShift(), instance.GetPolarCapShift(), instance.GetHueShift(), instance.GetSaturationScale(), instance.GetRampShift(), instance.GetRampScale(), instance.GetCloudSpeed(), instance.GetPhase() };
        ASSERT_TRUE( Near( numbers, g_instanceNumbers, 8, 1e-12 ) );
        CSphereInstance other;
        shader.MakeInstance( 12346, other );
        ASSERT_TRUE( other.GetPhase() != instance.GetPhase() && other.GetBaseRotation()( 0, 0 ) != instance.GetBaseRotation()( 0, 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sphere: a lit globe and a glowing sphere render as the reference" )
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
    try
    {
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( g_globe, tree ) );
        CSphereRecipe recipe;
        ASSERT_TRUE( recipe.Read( tree ) );
        CSphereShader shader;
        ASSERT_TRUE( shader.Setup( recipe, CDrawingParameters() ) );
        CSphereInstance instance;
        shader.MakeInstance( 12345, instance );
        GUCEF::vector< Float32 > pixels;
        UInt32 size = 0;
        ASSERT_TRUE( shader.RenderFloat( GUCEF_NULL, instance, 24.0, 0.1, true, 1, pixels, size ) );
        ASSERT_TRUE( 55 == size && shader.GetPictureSize( 24.0, 1 ) == size );
        Float64 mean[ 4 ];
        Mean( pixels, mean );
        ASSERT_TRUE( Near( mean, g_globeMean, 4, 1e-5 ) );
        for ( UInt32 i=0; i<5; ++i )
            ASSERT_TRUE( Pixel( pixels, size, g_globePixels[ i ], 1e-4 ) );

        CORE::CDataNode glowTree;
        ASSERT_TRUE( LoadJson( g_glow, glowTree ) );
        CSphereRecipe glowRecipe;
        ASSERT_TRUE( glowRecipe.Read( glowTree ) );
        CSphereShader glow;
        ASSERT_TRUE( glow.Setup( glowRecipe, CDrawingParameters() ) && glow.IsLuminous() );
        glow.MakeInstance( 777, instance );
        ASSERT_TRUE( glow.RenderFloat( GUCEF_NULL, instance, 20.0, 0.3, false, 2, pixels, size ) );
        ASSERT_TRUE( 51 == size );
        Mean( pixels, mean );
        ASSERT_TRUE( Near( mean, g_glowMean, 4, 1e-5 ) );
        for ( UInt32 i=0; i<3; ++i )
            ASSERT_TRUE( Pixel( pixels, size, g_glowPixels[ i ], 1e-4 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sphere: a baked map has no seams, is the same from any number of threads and renders as the field" )
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
    try
    {
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( g_globe, tree ) );
        CSphereRecipe recipe;
        ASSERT_TRUE( recipe.Read( tree ) );
        CSphereShader shader;
        ASSERT_TRUE( shader.Setup( recipe, CDrawingParameters() ) );
        GUCEF::vector< CORE::CString > channels;
        shader.GetMapChannels( channels );
        ASSERT_TRUE( 5 == channels.size() );

        const UInt32 faceSize = CSphereShader::GetMapSizeFor( 24.0 );
        ASSERT_TRUE( 128 == faceSize && 32 == CSphereShader::GetMapSizeFor( 4.0 ) && 512 == CSphereShader::GetMapSizeFor( 200.0 ) );
        CSphereMap one, four;
        ASSERT_TRUE( one.Setup( faceSize, channels ) && four.Setup( faceSize, channels ) );
        ASSERT_TRUE( one.GetByteSize() == (UInt64) 5 * 6 * 130 * 130 * 4 );
        ASSERT_TRUE( one.Bake( shader.GetGraph(), 1 ) && four.Bake( shader.GetGraph(), 4 ) );

        // the same from any number of threads; continuous across the edges and corners of the faces; close to the field
        const Int32 elevation = one.FindChannel( "elevation" );
        ASSERT_TRUE( elevation >= 0 && -1 == one.FindChannel( "nothing" ) );
        bool same = true;
        Float64 worstJump = 0.0, worstError = 0.0;
        CFieldGraph::CScratch scratch;
        GUCEF::vector< CORE::CString > only( 1, "elevation" );
        for ( UInt32 i=0; i<400; ++i )
        {
            // directions on the edges between faces ( one coordinate equal to another ) and anywhere
            const Float64 a = 0.37 * i, b = 0.61 * i + 0.2;
            Float64 d[ 3 ] = { cos( a ) * cos( b ), sin( b ), sin( a ) * cos( b ) };
            if ( i % 2 == 0 )
                d[ ( i / 2 ) % 3 ] = ( i % 4 == 0 ? 1.0 : -1.0 ) * fabs( d[ ( i / 2 + 1 ) % 3 ] );
            const Float64 v = one.Sample( (UInt32) elevation, d[ 0 ], d[ 1 ], d[ 2 ] );
            same = same && v == four.Sample( (UInt32) elevation, d[ 0 ], d[ 1 ], d[ 2 ] );
            const Float64 e = 1e-7;
            const Float64 nudged = one.Sample( (UInt32) elevation, d[ 0 ] + e, d[ 1 ] - e, d[ 2 ] + e );
            worstJump = fabs( nudged - v ) > worstJump ? fabs( nudged - v ) : worstJump;

            const Float64 l = sqrt( d[ 0 ] * d[ 0 ] + d[ 1 ] * d[ 1 ] + d[ 2 ] * d[ 2 ] );
            Float64 p[ 3 ] = { d[ 0 ] / l, d[ 1 ] / l, d[ 2 ] / l }, exact = 0.0;
            const CFieldBatch batch( p, 1, one.GetMaxFrequency() );
            Float64* outputs[ 1 ] = { &exact };
            ASSERT_TRUE( shader.GetGraph().Evaluate( batch, only, outputs, scratch ) );
            worstError = fabs( exact - v ) > worstError ? fabs( exact - v ) : worstError;
        }
        ASSERT_TRUE( same );
        ASSERT_TRUE( worstJump < 1e-4 );
        ASSERT_TRUE( worstError < 0.05 );

        // the map renders about as the field itself
        CSphereInstance instance;
        shader.MakeInstance( 12345, instance );
        GUCEF::vector< Float32 > direct, mapped;
        UInt32 size = 0, mappedSize = 0;
        ASSERT_TRUE( shader.RenderFloat( GUCEF_NULL, instance, 24.0, 0.1, true, 1, direct, size ) );
        ASSERT_TRUE( shader.RenderFloat( &one, instance, 24.0, 0.1, true, 1, mapped, mappedSize ) && mappedSize == size );
        Float64 difference = 0.0;
        for ( size_t i=0; i<direct.size(); ++i )
            difference += fabs( direct[ i ] - mapped[ i ] );
        difference /= (Float64) direct.size();
        ASSERT_TRUE( difference < 0.01 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sphere: lit, anti-aliased, different per seed, lights only when switched on" )
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
    try
    {
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( g_globe, tree ) );
        CSphereRecipe recipe;
        ASSERT_TRUE( recipe.Read( tree ) );
        CSphereShader shader;
        ASSERT_TRUE( shader.Setup( recipe, CDrawingParameters() ) );
        CSphereInstance instance;
        shader.MakeInstance( 12345, instance );
        GUCEF::vector< UInt8 > rgba, again, other, dark;
        UInt32 size = 0;
        ASSERT_TRUE( shader.Render( GUCEF_NULL, instance, 30.0, 0.0, true, 0, rgba, size ) );
        ASSERT_TRUE( rgba.size() == (size_t) size * size * 4 && shader.GetPictureSize( 30.0 ) == size );
        const UInt32 c = size / 2;
        // the light comes from the upper left: that side is brighter than the lower right
        UInt32 lit = 0, unlit = 0;
        for ( UInt32 k=8; k<14; ++k )
        {
            lit += Brightness( rgba, size, c - k, c - k );
            unlit += Brightness( rgba, size, c + k, c + k );
        }
        ASSERT_TRUE( lit > 3 * unlit );
        // the rim: covered inside, partly covered on the edge, empty outside the halo
        ASSERT_TRUE( 255 == rgba[ 4 * ( (size_t) c * size + c ) + 3 ] );
        bool partial = false;
        for ( UInt32 x=c; x<size; ++x )
        {
            const UInt8 a = rgba[ 4 * ( (size_t) c * size + x ) + 3 ];
            partial = partial || ( a > 10 && a < 245 );
        }
        ASSERT_TRUE( partial && 0 == rgba[ 3 ] );
        // the same seed renders the same, another seed differently
        ASSERT_TRUE( shader.Render( GUCEF_NULL, instance, 30.0, 0.0, true, 0, again, size ) && again == rgba );
        CSphereInstance second;
        shader.MakeInstance( 99, second );
        ASSERT_TRUE( shader.Render( GUCEF_NULL, second, 30.0, 0.0, true, 0, other, size ) && other != rgba );
        // the lights need switching on: without that the night side is darker, the day side the same
        ASSERT_TRUE( shader.Render( GUCEF_NULL, instance, 30.0, 0.0, false, 0, dark, size ) );
        UInt32 lightsOnNight = 0, emptyNight = 0;
        for ( UInt32 y=c; y<size; ++y )
            for ( UInt32 x=c; x<size; ++x )
            {
                lightsOnNight += Brightness( rgba, size, x, y );
                emptyNight += Brightness( dark, size, x, y );
            }
        ASSERT_TRUE( lightsOnNight > emptyNight && Brightness( rgba, size, c - 10, c - 10 ) == Brightness( dark, size, c - 10, c - 10 ) );

        // a frame kept from one radius to another renders as a new one, also in parts of rows (as threads render it)
        CSphereFrame frame;
        ASSERT_TRUE( shader.Prepare( second, 12.0, 0.4, true, 0, frame ) );
        ASSERT_TRUE( shader.Prepare( instance, 30.0, 0.0, true, 0, frame ) && size == frame.GetSize() );
        GUCEF::vector< UInt8 > parts( (size_t) size * size * 4 );
        const UInt32 split = size / 3;
        ASSERT_TRUE( shader.RenderRows( GUCEF_NULL, frame, split, size - split, &parts[ (size_t) split * size * 4 ] ) );
        ASSERT_TRUE( shader.RenderRows( GUCEF_NULL, frame, 0, split, &parts[ 0 ] ) );
        ASSERT_TRUE( parts == rgba );
        ASSERT_FALSE( shader.RenderRows( GUCEF_NULL, frame, size - 1, 2, &parts[ 0 ] ) );

        // as many finely rendered pixels per radius at another supersampling make another picture
        ASSERT_TRUE( shader.Prepare( instance, 30.0, 0.0, true, 2, frame ) );
        ASSERT_TRUE( shader.Prepare( instance, 60.0, 0.0, true, 1, frame ) );
        GUCEF::vector< UInt8 > kept( (size_t) frame.GetSize() * frame.GetSize() * 4 ), fresh;
        UInt32 freshSize = 0;
        ASSERT_TRUE( shader.RenderRows( GUCEF_NULL, frame, 0, frame.GetSize(), &kept[ 0 ] ) );
        ASSERT_TRUE( shader.Render( GUCEF_NULL, instance, 60.0, 0.0, true, 1, fresh, freshSize ) );
        ASSERT_TRUE( freshSize == frame.GetSize() && fresh == kept );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sphere: the render queue makes the pictures in the background, from a map that it bakes, as the shader does" )
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
    try
    {
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( g_globe, tree ) );
        CSphereRecipe recipe;
        ASSERT_TRUE( recipe.Read( tree ) );
        CSphereShader shader;
        ASSERT_TRUE( shader.Setup( recipe, CDrawingParameters() ) );

        CSphereRenderQueue queue( 3 );
        ASSERT_TRUE( 3 == queue.GetThreadCount() );
        const Int32 kind = queue.AddKind( recipe, CDrawingParameters() );
        ASSERT_TRUE( 0 == kind && 1 == queue.GetKindCount() && GUCEF_NULL != queue.GetShader( 0 ) && GUCEF_NULL == queue.GetShader( 1 ) );
        ASSERT_TRUE( -1 == queue.AddKind( CSphereRecipe(), CDrawingParameters() ) );

        // nothing at first: the maps are baked (a small one first), then the picture is made
        CSphereRenderQueue::CPicture picture;
        ASSERT_FALSE( queue.Request( 7, 0, 12345, 24.0, 0.25, true, picture ) );
        ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) );
        ASSERT_TRUE( queue.GetMapBytes() > 0 );
        UInt32 rounds = 0;
        while ( !queue.Request( 7, 0, 12345, 24.0, 0.25, true, picture ) || 128 != picture.GetMapSize() )
        {
            ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) && ++rounds < 4 );
        }
        ASSERT_TRUE( 128 == picture.GetMapSize() && 0 != picture.GetSerial() && 12345 == picture.GetSeed() && 24.0 == picture.GetRadius() && picture.AreLightsOn() );

        // the same pixels as the shader gives from a map baked on one thread
        CSphereMap map;
        GUCEF::vector< CORE::CString > channels;
        shader.GetMapChannels( channels );
        ASSERT_TRUE( map.Setup( 128, channels ) && map.Bake( shader.GetGraph(), 1 ) );
        CSphereInstance instance;
        shader.MakeInstance( 12345, instance );
        GUCEF::vector< UInt8 > direct;
        UInt32 size = 0;
        ASSERT_TRUE( shader.Render( &map, instance, 24.0, 0.25, true, 0, direct, size ) );
        ASSERT_TRUE( size == picture.GetSize() && direct == picture.GetPixels() );
        CSphereFrame frame;
        ASSERT_TRUE( shader.Prepare( instance, 24.0, 0.25, true, 0, frame ) && frame.GetCentre() == picture.GetCentre() );

        // not drawn again for a turn too small to see, drawn again for one that is seen
        const UInt32 serial = picture.GetSerial();
        ASSERT_TRUE( queue.Request( 7, 0, 12345, 24.0, 0.2501, true, picture ) && queue.IsIdle() && serial == picture.GetSerial() );
        ASSERT_TRUE( queue.Request( 7, 0, 12345, 24.0, 0.26, true, picture ) );
        ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) );
        ASSERT_TRUE( queue.Request( 7, 0, 12345, 24.0, 0.26, true, picture ) && serial != picture.GetSerial() && 0.26 == picture.GetTurn() );

        // another seed under the same key: no picture until its own is made
        ASSERT_FALSE( queue.Request( 7, 0, 99, 24.0, 0.26, true, picture ) );
        ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) );
        rounds = 0;
        while ( !queue.Request( 7, 0, 99, 24.0, 0.26, true, picture ) )
        {
            ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) && ++rounds < 4 );
        }
        ASSERT_TRUE( 99 == picture.GetSeed() && picture.GetPixels() != direct );

        // maps that are not used are dropped when over the budget
        queue.SetMapBudget( 0 );
        for ( UInt32 f=0; f<3; ++f )
            queue.EndFrame( 1 );
        ASSERT_TRUE( 0 == queue.GetMapBytes() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sphere: the render queue packs the maps for a GPU in the background, a small one first, as the shader does" )
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
    try
    {
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( g_globe, tree ) );
        CSphereRecipe recipe;
        ASSERT_TRUE( recipe.Read( tree ) );
        CSphereShader shader;
        ASSERT_TRUE( shader.Setup( recipe, CDrawingParameters() ) );
        CSphereRenderQueue queue( 3 );
        ASSERT_TRUE( 0 == queue.AddKind( recipe, CDrawingParameters() ) );

        // a radius that wants maps of 256: those of 64 come first
        const Float64 radius = 60.0;
        ASSERT_TRUE( 256 == CSphereShader::GetMapSizeFor( radius ) );
        CSphereGpuMaps maps;
        ASSERT_FALSE( queue.RequestGpuMaps( 0, radius, 0, maps ) );
        ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) );
        UInt32 have = 0;
        UInt32 rounds = 0;
        while ( 256 != have )
        {
            if ( queue.RequestGpuMaps( 0, radius, have, maps ) )
            {
                ASSERT_TRUE( maps.GetFaceSize() > have && ( 64 == maps.GetFaceSize() || 256 == maps.GetFaceSize() ) );
                have = maps.GetFaceSize();
            }
            else
            {
                ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) && ++rounds < 4 );
            }
        }

        // nothing new once the caller has what it needs, also not for a smaller sphere
        CSphereGpuMaps none;
        ASSERT_FALSE( queue.RequestGpuMaps( 0, radius, 256, none ) || queue.RequestGpuMaps( 0, 10.0, 256, none ) );
        ASSERT_TRUE( queue.IsIdle() );

        // the same as the shader packs from a map baked on one thread
        CSphereMap map;
        GUCEF::vector< CORE::CString > channels;
        shader.GetMapChannels( channels );
        ASSERT_TRUE( map.Setup( 256, channels ) && map.Bake( shader.GetGraph(), 1 ) );
        CSphereGpuMaps direct;
        ASSERT_TRUE( shader.PackGpuMaps( map, direct ) );
        ASSERT_TRUE( direct.GetFaceSize() == maps.GetFaceSize() && direct.GetLevelCount() == maps.GetLevelCount() && direct.GetRanges() == maps.GetRanges() );
        ASSERT_TRUE( direct.GetTextures().size() == maps.GetTextures().size() && !maps.GetTextures().empty() );
        for ( size_t t=0; t<maps.GetTextures().size(); ++t )
        {
            ASSERT_TRUE( direct.GetTextures()[ t ].size() == maps.GetTextures()[ t ].size() );
            for ( size_t f=0; f<maps.GetTextures()[ t ].size(); ++f )
            {
                const IMAGE::CPixelMap& a = *direct.GetTextures()[ t ][ f ];
                const IMAGE::CPixelMap& b = *maps.GetTextures()[ t ][ f ];
                ASSERT_TRUE( a.GetWidthInPixels() == b.GetWidthInPixels() && a.GetTotalSizeInBytes() == b.GetTotalSizeInBytes() );
                ASSERT_TRUE( 0 == memcmp( a.GetDataPtr(), b.GetDataPtr(), a.GetTotalSizeInBytes() ) );
            }
        }

        // a tier made for the GPU alone keeps only its packed maps; the CPU path bakes its map again when it wants it
        const UInt64 packedOnly = queue.GetMapBytes();
        ASSERT_TRUE( packedOnly > 0 && packedOnly < map.GetByteSize() );
        CSphereRenderQueue::CPicture picture;
        rounds = 0;
        while ( !queue.Request( 7, 0, 12345, radius, 0.25, false, picture ) || 256 != picture.GetMapSize() )
        {
            ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) && ++rounds < 4 );
        }
        ASSERT_TRUE( queue.GetMapBytes() > packedOnly );

        // and all of it goes when it is not used and over the budget
        queue.SetMapBudget( 0 );
        for ( UInt32 f=0; f<3; ++f )
            queue.EndFrame( 1 );
        ASSERT_TRUE( 0 == queue.GetMapBytes() );

        // a queue with a limit on the detail of its maps never bakes a larger one, and one with a limit on the smoothing renders with fewer samples
        CSphereRenderQueue limited( 2 );
        ASSERT_TRUE( 0 == limited.AddKind( recipe, CDrawingParameters() ) );
        limited.SetMaxMapSize( 100 );
        ASSERT_TRUE( 64 == limited.GetMaxMapSize() || 100 == limited.GetMaxMapSize() );
        limited.SetMaxMapSize( 128 );
        ASSERT_TRUE( 128 == limited.GetMaxMapSize() );
        limited.SetMaxSupersampling( 1 );
        CSphereRenderQueue::CPicture small;
        rounds = 0;
        while ( !limited.Request( 9, 0, 777, 5.0, 0.1, false, small ) || 0 == small.GetSerial() )
        {
            ASSERT_TRUE( limited.WaitUntilIdle( 60000 ) && ++rounds < 6 );
        }
        // 3 samples per side by default below 12 pixels: 1 makes a picture of the size of the sphere
        ASSERT_TRUE( small.GetSize() == shader.GetPictureSize( 5.0, 1 ) && small.GetSize() != shader.GetPictureSize( 5.0, 3 ) );
        CSphereGpuMaps cappedMaps;
        rounds = 0;
        UInt32 haveCapped = 0;
        while ( haveCapped < 128 )
        {
            if ( limited.RequestGpuMaps( 0, radius, haveCapped, cappedMaps ) )
                haveCapped = cappedMaps.GetFaceSize();
            else
                ASSERT_TRUE( limited.WaitUntilIdle( 60000 ) && ++rounds < 6 );
        }
        ASSERT_TRUE( 128 == haveCapped );
        ASSERT_TRUE( limited.WaitUntilIdle( 60000 ) );
        ASSERT_FALSE( limited.RequestGpuMaps( 0, radius, 128, cappedMaps ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sphere: the fast way draws a baked surface that turns by a shift, near the exact picture, for a lit globe and a glowing sphere" )
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
    try
    {
        const char* const recipes[ 2 ] = { g_globe, g_glow };
        const UInt32 seeds[ 2 ] = { 12345, 777 };
        const Float64 radii[ 2 ] = { 48.0, 40.0 };
        for ( UInt32 r=0; r<2; ++r )
        {
            CORE::CDataNode tree;
            ASSERT_TRUE( LoadJson( recipes[ r ], tree ) );
            CSphereRecipe recipe;
            ASSERT_TRUE( recipe.Read( tree ) );
            CSphereShader shader;
            ASSERT_TRUE( shader.Setup( recipe, CDrawingParameters() ) );
            CSphereMap map;
            GUCEF::vector< CORE::CString > channels;
            shader.GetMapChannels( channels );
            ASSERT_TRUE( map.Setup( 128, channels ) && map.Bake( shader.GetGraph(), 2 ) );
            CSphereInstance instance;
            shader.MakeInstance( seeds[ r ], instance );
            const Float64 radius = radii[ r ];

            // the surface, baked in two parts as two threads would
            CSphereSurface surface;
            ASSERT_TRUE( shader.SetupSurface( radius, 512, surface ) );
            const UInt32 height = surface.GetHeight();
            ASSERT_TRUE( height >= CSphereSurface::MinHeight && height == CSphereShader::GetSurfaceHeightFor( radius, 512 ) && surface.GetWidth() == 2 * height );
            ASSERT_TRUE( surface.HasClouds() == ( 0 == r ) && surface.GetByteSize() > 0 );
            ASSERT_FALSE( shader.BakeSurfaceRows( &map, instance, radius, surface, height - 1, 2 ) );
            ASSERT_TRUE( shader.BakeSurfaceRows( &map, instance, radius, surface, 0, height / 2 ) );
            ASSERT_TRUE( shader.BakeSurfaceRows( &map, instance, radius, surface, height / 2, height - height / 2 ) );

            // near the picture of the exact way at several turns
            CSphereFrame frame;
            GUCEF::vector< Float32 > exact, fast, again;
            UInt32 size = 0;
            const Float64 turns[ 3 ] = { 0.0, 0.31, 0.77 };
            for ( UInt32 k=0; k<3; ++k )
            {
                ASSERT_TRUE( shader.RenderFloat( &map, instance, radius, turns[ k ], true, 1, exact, size ) );
                ASSERT_TRUE( shader.PrepareFast( instance, radius, turns[ k ], true, 1, surface, frame ) && size == frame.GetSize() );
                fast.resize( exact.size() );
                ASSERT_TRUE( shader.RenderRowsFloatFast( surface, frame, 0, size, &fast[ 0 ] ) );
                Float64 mean = 0.0, block = 0.0, brightness = 0.0;
                CompareFast( exact, fast, size, mean, block, brightness );
                ASSERT_TRUE( mean < 3.0 );
                ASSERT_TRUE( block < 8.0 );
                ASSERT_TRUE( brightness > 0.97 && brightness < 1.03 );
            }

            // a whole turn on is the same picture where there are no clouds, that drift on from the turn: the surface is only shifted in longitude
            ASSERT_TRUE( shader.PrepareFast( instance, radius, 0.31, true, 1, surface, frame ) );
            fast.resize( (size_t) size * size * 4 );
            ASSERT_TRUE( shader.RenderRowsFloatFast( surface, frame, 0, size, &fast[ 0 ] ) );
            ASSERT_TRUE( shader.PrepareFast( instance, radius, 1.31, true, 1, surface, frame ) );
            again.resize( fast.size() );
            ASSERT_TRUE( shader.RenderRowsFloatFast( surface, frame, 0, size, &again[ 0 ] ) );
            Float64 worst = 0.0;
            for ( size_t i=0; i<fast.size() / 4 && !surface.HasClouds(); ++i )
            {
                // the disc: the glow of a glowing sphere flares on with the turn
                if ( fast[ 4 * i + 3 ] < 0.999f )
                    continue;
                for ( UInt32 k=0; k<4; ++k )
                {
                    const Float64 d = fabs( (Float64) fast[ 4 * i + k ] - again[ 4 * i + k ] );
                    if ( d > worst )
                        worst = d;
                }
            }
            ASSERT_TRUE( worst < 0.01 );

            // rows in bands are the picture in one go, and the bytes are the premultiplied floats unpremultiplied
            GUCEF::vector< UInt8 > bytes( (size_t) size * size * 4 ), band( (size_t) size * size * 4 );
            ASSERT_TRUE( shader.RenderRowsFast( surface, frame, 0, size, &bytes[ 0 ] ) );
            ASSERT_TRUE( shader.RenderRowsFast( surface, frame, 0, 10, &band[ 0 ] ) );
            ASSERT_TRUE( shader.RenderRowsFast( surface, frame, 10, size - 10, &band[ (size_t) 10 * size * 4 ] ) );
            ASSERT_TRUE( bytes == band );
            ASSERT_FALSE( shader.RenderRowsFast( surface, frame, size, 1, &band[ 0 ] ) );

            // a surface of another height than the frame was made for is refused until the frame is made again
            CSphereSurface other;
            ASSERT_TRUE( shader.SetupSurface( radius * 2.0, 512, other ) );
            ASSERT_TRUE( other.GetHeight() != surface.GetHeight() );
            ASSERT_FALSE( shader.RenderRowsFloatFast( other, frame, 0, size, &fast[ 0 ] ) );
            ASSERT_FALSE( shader.PrepareFast( instance, radius, 0.0, true, 1, CSphereSurface(), frame ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sphere: the render queue in fast mode bakes the surface in the background and draws from it, and switches back and forth" )
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
    try
    {
        CORE::CDataNode tree;
        ASSERT_TRUE( LoadJson( g_globe, tree ) );
        CSphereRecipe recipe;
        ASSERT_TRUE( recipe.Read( tree ) );
        CSphereShader shader;
        ASSERT_TRUE( shader.Setup( recipe, CDrawingParameters() ) );

        CSphereRenderQueue queue( 3 );
        ASSERT_FALSE( queue.IsFastMode() );
        queue.SetFastMode( true );
        ASSERT_TRUE( queue.IsFastMode() );
        ASSERT_TRUE( 0 == queue.AddKind( recipe, CDrawingParameters() ) );
        const Float64 radius = 30.0;
        CSphereRenderQueue::CPicture picture;
        UInt32 rounds = 0;
        while ( !queue.Request( 3, 0, 4242, radius, 0.4, false, picture ) || 128 != picture.GetMapSize() )
        {
            ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) && ++rounds < 8 );
        }
        ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) );

        // the same pixels as the shader gives from a surface baked on one thread from the map of the same size
        CSphereMap map;
        GUCEF::vector< CORE::CString > channels;
        shader.GetMapChannels( channels );
        ASSERT_TRUE( map.Setup( 128, channels ) && map.Bake( shader.GetGraph(), 1 ) );
        CSphereInstance instance;
        shader.MakeInstance( 4242, instance );
        CSphereSurface surface;
        ASSERT_TRUE( shader.SetupSurface( radius, 2 * 512, surface ) );
        ASSERT_TRUE( shader.BakeSurfaceRows( &map, instance, radius, surface, 0, surface.GetHeight() ) );
        CSphereFrame frame;
        ASSERT_TRUE( shader.PrepareFast( instance, radius, 0.4, false, 0, surface, frame ) );
        GUCEF::vector< UInt8 > direct( (size_t) frame.GetSize() * frame.GetSize() * 4 );
        ASSERT_TRUE( shader.RenderRowsFast( surface, frame, 0, frame.GetSize(), &direct[ 0 ] ) );
        ASSERT_TRUE( picture.GetSize() == frame.GetSize() && picture.GetPixels() == direct );

        // a turn that is seen gives a new picture, and it is the exact picture again after the switch
        const UInt32 serial = picture.GetSerial();
        ASSERT_TRUE( queue.Request( 3, 0, 4242, radius, 0.5, false, picture ) );
        ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) );
        ASSERT_TRUE( queue.Request( 3, 0, 4242, radius, 0.5, false, picture ) && serial != picture.GetSerial() && 0.5 == picture.GetTurn() );
        queue.SetFastMode( false );
        const UInt32 fastSerial = picture.GetSerial();
        ASSERT_TRUE( queue.Request( 3, 0, 4242, radius, 0.5, false, picture ) );
        ASSERT_TRUE( queue.WaitUntilIdle( 60000 ) );
        ASSERT_TRUE( queue.Request( 3, 0, 4242, radius, 0.5, false, picture ) && fastSerial != picture.GetSerial() );
        GUCEF::vector< UInt8 > exact;
        UInt32 size = 0;
        ASSERT_TRUE( shader.Render( &map, instance, radius, 0.5, false, 0, exact, size ) );
        ASSERT_TRUE( size == picture.GetSize() && exact == picture.GetPixels() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
