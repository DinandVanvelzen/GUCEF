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

#ifndef GUCEF_VECTORGFX_CSPHERESHADINGSETTINGS_H
#define GUCEF_VECTORGFX_CSPHERESHADINGSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDGRAPH_H
#include "gucefVECTORGFX_CFieldGraph.h"
#define GUCEF_VECTORGFX_CFIELDGRAPH_H
#endif /* GUCEF_VECTORGFX_CFIELDGRAPH_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDNOISE_H
#include "gucefVECTORGFX_CFieldNoise.h"
#define GUCEF_VECTORGFX_CFIELDNOISE_H
#endif /* GUCEF_VECTORGFX_CFIELDNOISE_H ? */

#ifndef GUCEF_VECTORGFX_SPHEREFUNCTIONS_H
#include "gucefVECTORGFX_SphereFunctions.h"
#define GUCEF_VECTORGFX_SPHEREFUNCTIONS_H
#endif /* GUCEF_VECTORGFX_SPHEREFUNCTIONS_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERECOLOURRAMP_H
#include "gucefVECTORGFX_CSphereColourRamp.h"
#define GUCEF_VECTORGFX_CSPHERECOLOURRAMP_H
#endif /* GUCEF_VECTORGFX_CSPHERECOLOURRAMP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The settings of the shading of a sphere recipe (CSphereShader): lighting, the colours of the surface, relief, polar caps, open liquid,
 *  clouds, light of its own, the atmosphere and for a glowing sphere its surface and aura. Read once by CSphereShader::Setup() and read per
 *  pixel by the shading: the getters are inline.
 */
class CSphereShadingSettings
{
    public:

    typedef GUCEF::vector< TSphereColour > TSphereColourVector;

    CSphereShadingSettings( void );

    /** Reads the settings of the sphere node with the parameters; the graph tells which channels there are. False (and logged) when not valid */
    bool Read( const CORE::CDataNode& sphereNode, const CDrawingParameters& parameters, const CFieldGraph& graph );

    bool IsLuminous( void ) const { return m_luminous; }
    bool IsBanded( void ) const { return m_banded; }
    /** The direction towards the light, a unit vector */
    const CVector3D& GetLight( void ) const { return m_light; }
    Float64 GetWrap( void ) const { return m_wrap; }
    Float64 GetAmbient( void ) const { return m_ambient; }
    Float64 GetTerminatorStrength( void ) const { return m_terminatorStrength; }
    Float64 GetDetail( void ) const { return m_detail; }
    Float64 GetTemperature( void ) const { return m_temperature; }
    const TSphereColour& GetLightColour( void ) const { return m_lightColour; }
    const TSphereColour& GetTerminator( void ) const { return m_terminator; }
    Float64 GetVarLiquid( void ) const { return m_varLiquid; }
    Float64 GetVarPolarCap( void ) const { return m_varPolarCap; }
    Float64 GetVarHue( void ) const { return m_varHue; }
    Float64 GetVarSaturation( void ) const { return m_varSaturation; }
    Float64 GetVarRampShift( void ) const { return m_varRampShift; }
    Float64 GetVarRampScale( void ) const { return m_varRampScale; }
    bool HasLiquidLevel( void ) const { return m_hasLiquidLevel; }
    Float64 GetLiquidLevel( void ) const { return m_liquidLevel; }
    Float64 GetBump( void ) const { return m_bump; }
    Float64 GetLiquidBump( void ) const { return m_liquidBump; }
    Float64 GetOverlayElevation( void ) const { return m_overlayElevation; }
    Float64 GetAlbedoScale( void ) const { return m_albedoScale; }
    bool IsRampMode( void ) const { return m_rampMode; }
    const CORE::CString& GetRampChannel( void ) const { return m_rampChannel; }
    Int32 GetRampChannelIndex( void ) const { return m_rampChannelIndex; }
    const CSphereColourRamp& GetRampStops( void ) const { return m_rampStops; }
    Float64 GetSolidRange( void ) const { return m_solidRange; }
    Float64 GetLatitudeCooling( void ) const { return m_latitudeCooling; }
    bool HasWater( void ) const { return m_hasWater; }
    Float64 GetLiquidDepthRange( void ) const { return m_liquidDepthRange; }
    const CSphereColourRamp& GetLiquidStops( void ) const { return m_liquidStops; }
    UInt32 GetSliceCount( void ) const { return (UInt32) m_sliceTemperatures.size(); }
    Float64 GetSliceTemperature( UInt32 slice ) const { return m_sliceTemperatures[ slice ]; }
    const CSphereColourRamp& GetSliceDry( UInt32 slice ) const { return m_sliceDry[ slice ]; }
    const CSphereColourRamp& GetSliceWet( UInt32 slice ) const { return m_sliceWet[ slice ]; }
    Float64 GetSliceMin( void ) const { return m_sliceMin; }
    Float64 GetSliceMax( void ) const { return m_sliceMax; }
    bool HasTint( void ) const { return m_hasTint; }
    const TSphereColour& GetTintColour( void ) const { return m_tintColour; }
    bool HasRock( void ) const { return m_hasRock; }
    Float64 GetRockFrom( void ) const { return m_rockFrom; }
    Float64 GetRockTo( void ) const { return m_rockTo; }
    const TSphereColour& GetRockColour( void ) const { return m_rockColour; }
    bool HasPolarCap( void ) const { return m_hasPolarCap; }
    Float64 GetPolarCapLatitude( void ) const { return m_polarCapLatitude; }
    Float64 GetPolarCapHeight( void ) const { return m_polarCapHeight; }
    Float64 GetPolarCapThreshold( void ) const { return m_polarCapThreshold; }
    Float64 GetPolarCapEdgeNoise( void ) const { return m_polarCapEdgeNoise; }
    const TSphereColour& GetPolarCapColour( void ) const { return m_polarCapColour; }
    bool HasSpecular( void ) const { return m_hasSpecular; }
    Float64 GetSpecPower( void ) const { return m_specPower; }
    Float64 GetSpecStrength( void ) const { return m_specStrength; }
    const TSphereColour& GetSpecColour( void ) const { return m_specColour; }
    bool HasClouds( void ) const { return m_hasClouds; }
    Float64 GetCloudCoverage( void ) const { return m_cloudCoverage; }
    Float64 GetCloudSoftness( void ) const { return m_cloudSoftness; }
    Float64 GetCloudOpacity( void ) const { return m_cloudOpacity; }
    Float64 GetCloudShadow( void ) const { return m_cloudShadow; }
    Float64 GetCloudShadowOffset( void ) const { return m_cloudShadowOffset; }
    Float64 GetCloudDrift( void ) const { return m_cloudDrift; }
    const TSphereColour& GetCloudColour( void ) const { return m_cloudColour; }
    bool HasEmissive( void ) const { return m_hasEmissive; }
    bool NeedsLightsOn( void ) const { return m_needsLightsOn; }
    bool IsSolidOnly( void ) const { return m_solidOnly; }
    bool IsNightOnly( void ) const { return m_nightOnly; }
    Float64 GetDayLevel( void ) const { return m_dayLevel; }
    Float64 GetEmissiveStrength( void ) const { return m_emissiveStrength; }
    bool HasEmissiveRamp( void ) const { return m_hasEmissiveRamp; }
    const CSphereColourRamp& GetEmissiveRamp( void ) const { return m_emissiveRamp; }
    const TSphereColourVector& GetEmissiveLut( void ) const { return m_emissiveLut; }
    const TSphereColour& GetEmissiveColour( void ) const { return m_emissiveColour; }
    bool HasAtmosphere( void ) const { return m_hasAtmosphere; }
    const TSphereColour& GetAtmosphereColour( void ) const { return m_atmosphereColour; }
    Float64 GetAtmosphereStrength( void ) const { return m_atmosphereStrength; }
    Float64 GetAtmospherePower( void ) const { return m_atmospherePower; }
    Float64 GetHalo( void ) const { return m_halo; }
    Float64 GetHaloStrength( void ) const { return m_haloStrength; }
    const TSphereColour& GetLuminousColour( void ) const { return m_luminousColour; }
    const TSphereColour& GetLuminousCore( void ) const { return m_luminousCore; }
    const TSphereColour& GetLuminousHot( void ) const { return m_luminousHot; }
    const TSphereColour& GetAuraColour( void ) const { return m_auraColour; }
    Float64 GetGrain( void ) const { return m_grain; }
    Float64 GetSpotAmount( void ) const { return m_spotAmount; }
    Float64 GetLimb( void ) const { return m_limb; }
    Float64 GetExposure( void ) const { return m_exposure; }
    Float64 GetExposureScale( void ) const { return m_exposureScale; }
    Float64 GetAuraSize( void ) const { return m_auraSize; }
    Float64 GetAuraFlare( void ) const { return m_auraFlare; }
    Float64 GetAuraBloom( void ) const { return m_auraBloom; }
    const CFieldNoise& GetAuraNoise1( void ) const { return m_auraNoise1; }
    const CFieldNoise& GetAuraNoise2( void ) const { return m_auraNoise2; }
    bool HasChannel( UInt32 channel ) const { return m_hasChannel[ channel ]; }
    /** Per channel (ESphereChannel) whether the field has it, CH_COUNT entries */
    const bool* GetChannelPresence( void ) const { return m_hasChannel; }

    private:

    bool m_luminous;
    bool m_banded;
    CVector3D m_light;
    Float64 m_wrap;
    Float64 m_ambient;
    Float64 m_terminatorStrength;
    Float64 m_detail;
    Float64 m_temperature;
    TSphereColour m_lightColour;
    TSphereColour m_terminator;
    Float64 m_varLiquid;
    Float64 m_varPolarCap;
    Float64 m_varHue;
    Float64 m_varSaturation;
    Float64 m_varRampShift;
    Float64 m_varRampScale;
    bool m_hasLiquidLevel;
    Float64 m_liquidLevel;
    Float64 m_bump;
    Float64 m_liquidBump;
    Float64 m_overlayElevation;
    Float64 m_albedoScale;
    bool m_rampMode;
    CORE::CString m_rampChannel;
    Int32 m_rampChannelIndex;
    CSphereColourRamp m_rampStops;
    Float64 m_solidRange;
    Float64 m_latitudeCooling;
    bool m_hasWater;
    Float64 m_liquidDepthRange;
    CSphereColourRamp m_liquidStops;
    GUCEF::vector< Float64 > m_sliceTemperatures;      /**< per slice of the lookup table */
    GUCEF::vector< CSphereColourRamp > m_sliceDry;
    GUCEF::vector< CSphereColourRamp > m_sliceWet;
    Float64 m_sliceMin;
    Float64 m_sliceMax;
    bool m_hasTint;
    TSphereColour m_tintColour;
    bool m_hasRock;
    Float64 m_rockFrom;
    Float64 m_rockTo;
    TSphereColour m_rockColour;
    bool m_hasPolarCap;
    Float64 m_polarCapLatitude;
    Float64 m_polarCapHeight;
    Float64 m_polarCapThreshold;
    Float64 m_polarCapEdgeNoise;
    TSphereColour m_polarCapColour;
    bool m_hasSpecular;
    Float64 m_specPower;
    Float64 m_specStrength;
    TSphereColour m_specColour;
    bool m_hasClouds;
    Float64 m_cloudCoverage;
    Float64 m_cloudSoftness;
    Float64 m_cloudOpacity;
    Float64 m_cloudShadow;
    Float64 m_cloudShadowOffset;
    Float64 m_cloudDrift;
    TSphereColour m_cloudColour;
    bool m_hasEmissive;
    bool m_needsLightsOn;
    bool m_solidOnly;
    bool m_nightOnly;
    Float64 m_dayLevel;
    Float64 m_emissiveStrength;
    bool m_hasEmissiveRamp;
    CSphereColourRamp m_emissiveRamp;
    TSphereColourVector m_emissiveLut;
    TSphereColour m_emissiveColour;
    bool m_hasAtmosphere;
    TSphereColour m_atmosphereColour;
    Float64 m_atmosphereStrength;
    Float64 m_atmospherePower;
    Float64 m_halo;
    Float64 m_haloStrength;
    TSphereColour m_luminousColour;
    TSphereColour m_luminousCore;
    TSphereColour m_luminousHot;
    TSphereColour m_auraColour;
    Float64 m_grain;
    Float64 m_spotAmount;
    Float64 m_limb;
    Float64 m_exposure;
    Float64 m_exposureScale;
    Float64 m_auraSize;
    Float64 m_auraFlare;
    Float64 m_auraBloom;
    CFieldNoise m_auraNoise1;
    CFieldNoise m_auraNoise2;
    bool m_hasChannel[ CH_COUNT ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHERESHADINGSETTINGS_H ? */
