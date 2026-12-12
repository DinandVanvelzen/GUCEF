/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_GUI_TESTSPHERESUPPORT_H
#define GUCEF_GUI_TESTSPHERESUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>
#include <string.h>
#include <algorithm>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERESHADER_H
#include "gucefVECTORGFX_CSphereShader.h"
#define GUCEF_VECTORGFX_CSPHERESHADER_H
#endif /* GUCEF_VECTORGFX_CSPHERESHADER_H ? */

#ifndef GUCEF_GUI_CSPHEREEFFECT_H
#include "gucefGUI_CSphereEffect.h"
#define GUCEF_GUI_CSPHEREEFFECT_H
#endif /* GUCEF_GUI_CSPHEREEFFECT_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  What the sphere effect tests of every GUI driver with GPU effects share: the recipes and the comparison of the
 *  picture of the GPU with the one of the CPU. Included by the test applications of the drivers; each includes it once.
 */

namespace {

using namespace GUCEF;

/** The lit globe and the glowing sphere of the tests of gucefVECTORGFX: every part of the shading */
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
/** A banded sphere coloured by a ramp over a channel, with relief from an overlay and light of its own by a ramp, day and night */
const char* const g_banded =
    "{ \"format\": \"gupvgfx\", \"version\": 1, \"width\": 100, \"height\": 100,\n"
    "  \"nodes\": [ { \"type\": \"sphere\", \"id\": \"bands\", \"banded\": true,\n"
    "    \"field\": {\n"
    "      \"nodes\": [\n"
    "        { \"id\": \"lat\", \"kind\": \"coord\", \"axis\": \"lat\" },\n"
    "        { \"id\": \"w\", \"kind\": \"warp\", \"strength\": 0.2, \"frequency\": 2.0, \"octaves\": 3, \"seed\": 41 },\n"
    "        { \"id\": \"b\", \"kind\": \"noise\", \"input\": \"w\", \"fractal\": \"fbm\", \"frequency\": 3.0, \"octaves\": 5, \"seed\": 42, \"stretch\": \"0.2 4 0.2\" },\n"
    "        { \"id\": \"shade\", \"kind\": \"add\", \"inputs\": [ \"lat\", \"b\" ], \"weights\": [ 0.5, 0.5 ] },\n"
    "        { \"id\": \"elevation\", \"kind\": \"noise\", \"fractal\": \"ridged\", \"frequency\": 4, \"octaves\": 4, \"seed\": 43 },\n"
    "        { \"id\": \"overlay\", \"kind\": \"craters\", \"seed\": 44, \"scales\": [ { \"frequency\": 4, \"density\": 0.5, \"radius\": \"0.1 0.3\", \"depth\": 0.1, \"rim\": 0.04, \"peak\": 0.02 } ] },\n"
    "        { \"id\": \"emissive\", \"kind\": \"smoothstep\", \"input\": \"elevation\", \"edge0\": 0.4, \"edge1\": 0.9 } ],\n"
    "      \"outputs\": { \"elevation\": \"elevation\", \"overlay\": \"overlay\", \"shade\": \"shade\", \"emissive\": \"emissive\" } },\n"
    "    \"variation\": { \"rampShift\": 0.1, \"rampScale\": 0.2 },\n"
    "    \"surface\": { \"bump\": 0.08, \"overlayElevation\": 0.5,\n"
    "      \"colour\": { \"mode\": \"ramp\", \"channel\": \"shade\", \"stops\": \"0 #6a0000 0.3 #c00000 0.5 #e8e800 0.7 #a00000 1 #500000\" } },\n"
    "    \"emissive\": { \"nightOnly\": false, \"dayLevel\": 0.3, \"strength\": 1.2, \"ramp\": \"0 #400000 0.5 #ff0000 1 #ffff00\" },\n"
    "    \"atmosphere\": { \"colour\": \"#ffff00\", \"strength\": 0.5, \"power\": 3.0 } } ] }\n";

bool
ReadRecipe( const char* text, VECTORGFX::CSphereRecipe& recipe )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        return false;
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( (UInt32) strlen( text ), text );
    CORE::CDynamicBufferAccess access( buffer );
    CORE::CDataNode tree;
    return codec->BuildDataTree( &tree, &access ) && recipe.Read( tree ) && recipe.IsValid();
}

/**
 *  Draws the sphere with the effect at the top left of the frame and compares it with CSphereShader::Render(): the pixels within
 *  the disc, less its outermost ring (the edge falls on other fine pixels), and for a lit globe the halo too. The aura of a glowing sphere is
 *  noise of the GPU's own and is left out. Gives how far apart the GPU and the CPU are, per colour channel of the premultiplied colours in
 *  1/255: the mean and the 99th percentile
 */
bool
CompareSphere( GUI::CGUIContext* context, GUI::CDrawSurface* surface, const VECTORGFX::CSphereShader& shader, UInt32 seed,
               Float64 radius, Float64 turn, const char* name, Float64& mean, Float64& p99 )
{
    const VECTORGFX::CFieldGraph& graph = shader.GetGraph();
    GUCEF::vector< CORE::CString > channels;
    shader.GetMapChannels( channels );
    VECTORGFX::CSphereMap map;
    if ( !map.Setup( VECTORGFX::CSphereShader::GetMapSizeFor( radius ), channels ) || !map.Bake( graph, 4 ) )
        return false;
    VECTORGFX::CSphereInstance instance;
    shader.MakeInstance( seed, instance );

    GUCEF::vector< UInt8 > cpu;
    UInt32 size = 0;
    if ( !shader.Render( &map, instance, radius, turn, true, 0, cpu, size ) || size != shader.GetPictureSize( radius ) )
        return false;

    VECTORGFX::CSphereGpuMaps maps;
    GUI::CEffectParameters parameters;
    if ( !shader.PackGpuMaps( map, maps ) || !GUI::CSphereEffect::RegisterMaps( *context, "test-sphere-maps", maps ) ||
         !GUI::CSphereEffect::MakeParameters( *context, "test-sphere", "test-sphere-maps", shader, maps, instance, radius, turn, true, 0, GUCEF_NULL, parameters ) )
        return false;
    surface->Clear();
    surface->DrawEffect( "test-sphere", GUI::CRect( 0, 0, (Int32) size, (Int32) size ), parameters );
    surface->Commit();
    context->RenderFrame( 16 );
    IMAGE::TPixelMapPtr frame;
    if ( !context->CaptureFrame( frame ) || frame.IsNULL() || frame->GetWidthInPixels() < size || frame->GetHeightInPixels() < size )
        return false;
    const UInt8* gpu = static_cast< const UInt8* >( frame->GetDataPtr() );
    const UInt32 frameWidth = frame->GetWidthInPixels();

    // GUCEF_TESTAPP_SPHERE_DUMP names a folder that gets both pictures side by side, as raw RGBA of 2 * size x size
    const CORE::CString dumpFolder = CORE::GetEnv( "GUCEF_TESTAPP_SPHERE_DUMP" );
    if ( !dumpFolder.IsNULLOrEmpty() )
    {
        const CORE::CString file = dumpFolder + '/' + name + '_' + CORE::UInt32ToString( seed ) + "_r" +
                                   CORE::UInt32ToString( (UInt32) radius ) + '_' + CORE::UInt32ToString( 2 * size ) + 'x' +
                                   CORE::UInt32ToString( size ) + ".rgba";
        CORE::CFileAccess out( file, "wb" );
        for ( UInt32 y=0; y<size && out.IsValid(); ++y )
        {
            for ( UInt32 x=0; x<size; ++x )
            {
                const UInt8* g = &gpu[ ( (size_t) y * frameWidth + x ) * 4 ];
                const UInt8 px[ 4 ] = { g[ 0 ], g[ 1 ], g[ 2 ], 255 };
                out.Write( px, 4, 1 );
            }
            for ( UInt32 x=0; x<size; ++x )
            {
                const UInt8* c = &cpu[ ( (size_t) y * size + x ) * 4 ];
                const UInt8 px[ 4 ] = { (UInt8) ( c[ 0 ] * c[ 3 ] / 255 ), (UInt8) ( c[ 1 ] * c[ 3 ] / 255 ), (UInt8) ( c[ 2 ] * c[ 3 ] / 255 ), 255 };
                out.Write( px, 4, 1 );
            }
        }
    }

    const Float64 centre = size / 2.0;
    const Float64 haloEnd = shader.IsLuminous() ? radius - 1.5 : radius * 1.2;
    GUCEF::vector< Float64 > errors;
    for ( UInt32 y=0; y<size; ++y )
    {
        for ( UInt32 x=0; x<size; ++x )
        {
            const Float64 d = sqrt( ( x + 0.5 - centre ) * ( x + 0.5 - centre ) + ( y + 0.5 - centre ) * ( y + 0.5 - centre ) );
            if ( fabs( d - radius ) < 1.5 || d > haloEnd )
                continue;
            const UInt8* c = &cpu[ ( (size_t) y * size + x ) * 4 ];
            const UInt8* g = &gpu[ ( (size_t) y * frameWidth + x ) * 4 ];
            for ( UInt32 k=0; k<3; ++k )
                errors.push_back( fabs( (Float64) g[ k ] - c[ k ] * c[ 3 ] / 255.0 ) );
        }
    }
    if ( errors.empty() )
        return false;
    Float64 sum = 0.0;
    for ( size_t i=0; i<errors.size(); ++i )
        sum += errors[ i ];
    std::sort( errors.begin(), errors.end() );
    mean = sum / errors.size();
    p99 = errors[ (size_t) ( errors.size() * 0.99 ) ];
    const UInt32 compared = (UInt32) errors.size() / 3;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestGuiSphereEffect: " << CORE::CString( name ) << " seed " << CORE::ToString( seed ) << " radius " <<
               CORE::ToString( radius ) << ": GPU against CPU mean " << CORE::ToString( mean ) << ", 99% " << CORE::ToString( p99 ) <<
               " over " << CORE::ToString( compared ) << " pixels" );
    return true;
}


}

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_TESTSPHERESUPPORT_H ? */
