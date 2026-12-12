/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDREADCONTEXT_H
#include "gucefVECTORGFX_CFieldReadContext.h"
#define GUCEF_VECTORGFX_CFIELDREADCONTEXT_H
#endif /* GUCEF_VECTORGFX_CFIELDREADCONTEXT_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERESETTINGSREADER_H
#include "gucefVECTORGFX_CSphereSettingsReader.h"
#define GUCEF_VECTORGFX_CSPHERESETTINGSREADER_H
#endif /* GUCEF_VECTORGFX_CSPHERESETTINGSREADER_H ? */

#include "gucefVECTORGFX_CSphereShadingSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSphereShadingSettings::CSphereShadingSettings( void )
    : m_luminous( false )
    , m_banded( false )
    , m_light()
    , m_wrap( 0.0 )
    , m_ambient( 0.0 )
    , m_terminatorStrength( 0.0 )
    , m_detail( 0.0 )
    , m_temperature( 0.0 )
    , m_lightColour()
    , m_terminator()
    , m_varLiquid( 0.0 )
    , m_varPolarCap( 0.0 )
    , m_varHue( 0.0 )
    , m_varSaturation( 0.0 )
    , m_varRampShift( 0.0 )
    , m_varRampScale( 0.0 )
    , m_hasLiquidLevel( false )
    , m_liquidLevel( 0.0 )
    , m_bump( 0.0 )
    , m_liquidBump( 0.0 )
    , m_overlayElevation( 0.0 )
    , m_albedoScale( 0.0 )
    , m_rampMode( false )
    , m_rampChannel()
    , m_rampChannelIndex( 0 )
    , m_rampStops()
    , m_solidRange( 0.0 )
    , m_latitudeCooling( 0.0 )
    , m_hasWater( false )
    , m_liquidDepthRange( 0.0 )
    , m_liquidStops()
    , m_sliceTemperatures()
    , m_sliceDry()
    , m_sliceWet()
    , m_sliceMin( 0.0 )
    , m_sliceMax( 0.0 )
    , m_hasTint( false )
    , m_tintColour()
    , m_hasRock( false )
    , m_rockFrom( 0.0 )
    , m_rockTo( 0.0 )
    , m_rockColour()
    , m_hasPolarCap( false )
    , m_polarCapLatitude( 0.0 )
    , m_polarCapHeight( 0.0 )
    , m_polarCapThreshold( 0.0 )
    , m_polarCapEdgeNoise( 0.0 )
    , m_polarCapColour()
    , m_hasSpecular( false )
    , m_specPower( 0.0 )
    , m_specStrength( 0.0 )
    , m_specColour()
    , m_hasClouds( false )
    , m_cloudCoverage( 0.0 )
    , m_cloudSoftness( 0.0 )
    , m_cloudOpacity( 0.0 )
    , m_cloudShadow( 0.0 )
    , m_cloudShadowOffset( 0.0 )
    , m_cloudDrift( 0.0 )
    , m_cloudColour()
    , m_hasEmissive( false )
    , m_needsLightsOn( false )
    , m_solidOnly( false )
    , m_nightOnly( false )
    , m_dayLevel( 0.0 )
    , m_emissiveStrength( 0.0 )
    , m_hasEmissiveRamp( false )
    , m_emissiveRamp()
    , m_emissiveLut()
    , m_emissiveColour()
    , m_hasAtmosphere( false )
    , m_atmosphereColour()
    , m_atmosphereStrength( 0.0 )
    , m_atmospherePower( 0.0 )
    , m_halo( 0.0 )
    , m_haloStrength( 0.0 )
    , m_luminousColour()
    , m_luminousCore()
    , m_luminousHot()
    , m_auraColour()
    , m_grain( 0.0 )
    , m_spotAmount( 0.0 )
    , m_limb( 0.0 )
    , m_exposure( 0.0 )
    , m_exposureScale( 0.0 )
    , m_auraSize( 0.0 )
    , m_auraFlare( 0.0 )
    , m_auraBloom( 0.0 )
    , m_auraNoise1()
    , m_auraNoise2()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<CH_COUNT; ++i )
        m_hasChannel[ i ] = false;
}

/*-------------------------------------------------------------------------*/

bool
CSphereShadingSettings::Read( const CORE::CDataNode& sphereNode, const CDrawingParameters& parameters, const CFieldGraph& graph )
{GUCEF_TRACE;

    const CORE::CDataNode& sp = sphereNode;
    CFieldReadContext context( parameters );
    CSphereSettingsReader r( context );
    for ( UInt32 c=0; c<CH_COUNT; ++c )
        m_hasChannel[ c ] = graph.HasChannel( GetSphereChannelName( c ) );

    m_luminous = context.Text( sp, "mode", "sphere" ) == "luminous";
    m_banded = r.Flag( &sp, "banded", false ) || m_luminous;
    Float64 light[ 3 ];
    if ( !context.Vector( sp, "light", "-0.55 0.45 0.70", 3, light ) )
        return false;
    m_light = LoadPoint( light ).Normalized();
    m_wrap = r.Number( &sp, "wrap", 0.12 );
    m_ambient = r.Number( &sp, "ambient", 0.025 );
    m_lightColour = r.Colour( &sp, "lightColour", "#fff8ee" );
    m_terminator = r.Colour( &sp, "terminator", "#ff9a5a" );
    m_terminatorStrength = r.Number( &sp, "terminatorStrength", 0.25 );
    m_detail = r.Number( &sp, "detail", 1.0 );
    Float64 temperature = 0.0;
    CORE::CString temperatureText;
    if ( parameters.Get( "temperature", temperatureText ) )
        context.NumberFromText( temperatureText, temperature );
    m_temperature = temperature / 100.0;

    const CORE::CDataNode* v = sp.FindChild( "variation" );
    m_varLiquid = r.Number( v, "liquid", 0.05 );
    m_varPolarCap = r.Number( v, "polarCap", 0.08 );
    m_varHue = r.Number( v, "hue", 8.0 );
    m_varSaturation = r.Number( v, "saturation", 0.1 );
    m_varRampShift = r.Number( v, "rampShift", 0.0 );
    m_varRampScale = r.Number( v, "rampScale", 0.0 );

    const CORE::CDataNode* surf = sp.FindChild( "surface" );
    m_hasLiquidLevel = GUCEF_NULL != surf && surf->IsAttribute( "liquidLevel" );
    m_liquidLevel = r.Number( surf, "liquidLevel", -9.0 );
    m_bump = r.Number( surf, "bump", 0.05 );
    m_liquidBump = r.Number( surf, "liquidBump", 0.0 );
    m_overlayElevation = r.Number( surf, "overlayElevation", 0.0 );
    m_albedoScale = r.Number( surf, "albedoScale", 1.0 );
    const CORE::CDataNode* colourNode = GUCEF_NULL != surf ? surf->FindChild( "colour" ) : GUCEF_NULL;
    m_rampMode = GUCEF_NULL != colourNode && context.Text( *colourNode, "mode", "lut" ) == "ramp";
    if ( m_rampMode )
    {
        m_rampChannel = context.Text( *colourNode, "channel", "elevation" );
        m_rampChannelIndex = -1;
        for ( UInt32 c=1; c<CH_COUNT; ++c )
            if ( m_rampChannel == GetSphereChannelName( c ) )
                m_rampChannelIndex = (Int32) c;
        r.Stops( *colourNode, "stops", m_rampStops );
    }
    else
    {
        const CORE::CDataNode* lut = GUCEF_NULL != surf ? surf->FindChild( "lut" ) : GUCEF_NULL;
        if ( GUCEF_NULL == lut )
        {
            // a glowing sphere has its own colours
            if ( !m_luminous )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SphereShader: a lit sphere needs a colour ramp or a lookup table" );
                return false;
            }
        }
        else
        {
            m_solidRange = r.Number( lut, "solidRange", 1.0 );
            m_latitudeCooling = r.Number( lut, "latitudeCooling", 0.0 );
            const CORE::CDataNode* liquid = lut->FindChild( "liquid" );
            m_hasWater = GUCEF_NULL != liquid;
            if ( m_hasWater )
            {
                m_liquidDepthRange = r.Number( liquid, "depthRange", 0.5 );
                r.Stops( *liquid, "stops", m_liquidStops );
            }
            const CORE::CDataNode* slices = lut->FindChild( "slices" );
            for ( const CORE::CDataNode* sl = GUCEF_NULL != slices ? slices->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != sl; sl = sl->GetNext() )
            {
                const Float64 sliceTemperature = r.Number( sl, "temperature", 0.0 );
                CSphereColourRamp dry, wet;
                const CORE::CDataNode* rows = sl->FindChild( "rows" );
                for ( const CORE::CDataNode* row = GUCEF_NULL != rows ? rows->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != row; row = row->GetNext() )
                {
                    const Float64 elevation = r.Number( row, "elevation", 0.0 );
                    dry.AddStop( elevation, r.Colour( row, "dry", "#808080" ) );
                    wet.AddStop( elevation, r.Colour( row, "wet", "#808080" ) );
                }
                if ( dry.IsEmpty() )
                    continue;
                m_sliceMin = m_sliceTemperatures.empty() || sliceTemperature < m_sliceMin ? sliceTemperature : m_sliceMin;
                m_sliceMax = m_sliceTemperatures.empty() || sliceTemperature > m_sliceMax ? sliceTemperature : m_sliceMax;
                m_sliceTemperatures.push_back( sliceTemperature );
                m_sliceDry.push_back( dry );
                m_sliceWet.push_back( wet );
            }
            if ( m_sliceTemperatures.empty() && !m_luminous )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SphereShader: the lookup table has no slices" );
                return false;
            }
        }
    }
    m_hasTint = GUCEF_NULL != surf && surf->IsAttribute( "tintColour" );
    if ( m_hasTint )
        m_tintColour = r.Colour( surf, "tintColour", "#000000" );
    const CORE::CDataNode* rock = GUCEF_NULL != surf ? surf->FindChild( "rock" ) : GUCEF_NULL;
    m_hasRock = GUCEF_NULL != rock;
    m_rockFrom = r.Number( rock, "from", 0.6 );
    m_rockTo = r.Number( rock, "to", 1.0 );
    m_rockColour = r.Colour( rock, "colour", "#000000" );
    const CORE::CDataNode* polarCap = GUCEF_NULL != surf ? surf->FindChild( "polarCap" ) : GUCEF_NULL;
    m_hasPolarCap = GUCEF_NULL != polarCap && r.Number( polarCap, "enabled", 1.0 ) > 0.5;
    m_polarCapLatitude = r.Number( polarCap, "latitude", 0.6 );
    m_polarCapHeight = r.Number( polarCap, "height", 0.3 );
    m_polarCapThreshold = r.Number( polarCap, "threshold", -0.3 );
    m_polarCapEdgeNoise = r.Number( polarCap, "edgeNoise", 0.15 );
    m_polarCapColour = r.Colour( polarCap, "colour", "#eef4ff" );
    const CORE::CDataNode* spec = GUCEF_NULL != surf ? surf->FindChild( "specular" ) : GUCEF_NULL;
    m_hasSpecular = GUCEF_NULL != spec;
    m_specPower = r.Number( spec, "power", 40.0 );
    m_specStrength = r.Number( spec, "strength", 0.5 );
    m_specColour = r.Colour( spec, "colour", "#fff4e0" );

    const CORE::CDataNode* cl = sp.FindChild( "clouds" );
    m_hasClouds = GUCEF_NULL != cl && m_hasChannel[ CH_CLOUD ];
    m_cloudCoverage = r.Number( cl, "coverage", 0.5 );
    m_cloudSoftness = r.Number( cl, "softness", 0.25 );
    m_cloudOpacity = r.Number( cl, "opacity", 0.9 );
    m_cloudShadow = r.Number( cl, "shadow", 0.45 );
    m_cloudShadowOffset = r.Number( cl, "shadowOffset", 0.02 );
    m_cloudDrift = r.Number( cl, "drift", 1.0 );
    m_cloudColour = r.Colour( cl, "colour", "#ffffff" );

    const CORE::CDataNode* em = sp.FindChild( "emissive" );
    m_hasEmissive = GUCEF_NULL != em && m_hasChannel[ CH_EMISSIVE ];
    m_needsLightsOn = r.Flag( em, "needsLightsOn", false );
    m_solidOnly = r.Flag( em, "solidOnly", false );
    m_nightOnly = r.Flag( em, "nightOnly", true );
    m_dayLevel = r.Number( em, "dayLevel", 0.35 );
    m_emissiveStrength = r.Number( em, "strength", 1.0 );
    m_hasEmissiveRamp = GUCEF_NULL != em && ( em->IsAttribute( "ramp" ) || GUCEF_NULL != em->FindChild( "ramp" ) );
    if ( m_hasEmissiveRamp )
        r.Stops( *em, "ramp", m_emissiveRamp );
    m_emissiveLut.clear();
    if ( m_hasEmissiveRamp )
        for ( UInt32 k=0; k<256; ++k )
            m_emissiveLut.push_back( m_emissiveRamp.Sample( k / 255.0 ) );
    m_emissiveColour = r.Colour( em, "colour", "#ffc070" );

    const CORE::CDataNode* at = sp.FindChild( "atmosphere" );
    m_hasAtmosphere = GUCEF_NULL != at;
    m_atmosphereColour = r.Colour( at, "colour", "#7fb4ff" );
    m_atmosphereStrength = r.Number( at, "strength", 0.8 );
    m_atmospherePower = r.Number( at, "power", 2.2 );
    m_halo = r.Number( at, "halo", 0.0 );
    m_haloStrength = r.Number( at, "haloStrength", 0.7 );

    const CORE::CDataNode* st = sp.FindChild( "luminous" );
    m_luminousColour = r.Colour( st, "colour", "#ffe8a0" );
    m_luminousCore = r.Colour( st, "core", "#fff6d8" );
    m_luminousHot = r.Colour( st, "hot", "#ffd070" );
    m_grain = r.Number( st, "grain", 0.55 );
    m_spotAmount = r.Number( st, "spotAmount", 0.35 );
    m_limb = r.Number( st, "limb", 0.55 );
    m_exposure = r.Number( st, "exposure", 2.2 );
    m_exposureScale = m_exposure > 0.0 ? 1.0 / ( 1.0 - exp( -m_exposure ) ) : 1.0;
    const CORE::CDataNode* co = sp.FindChild( "aura" );
    m_auraSize = r.Number( co, "size", 0.3 );
    m_auraFlare = r.Number( co, "flare", 1.6 );
    m_auraBloom = r.Number( co, "bloom", 0.9 );
    m_auraColour = r.Colour( co, "colour", "#ffcc66" );
    CFieldFractal flare;
    flare.SetOctaves( 4 );
    flare.SetSeed( 77 );
    m_auraNoise1.Setup( flare );
    flare.SetSeed( 78 );
    m_auraNoise2.Setup( flare );

    if ( !r.IsOk() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SphereShader: the settings of the sphere are not valid" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
