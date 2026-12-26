/*
 *  assetpluginUNREAL: Converts the sky atmosphere, clouds, sky sphere and sky light components of a level to the sky of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKYCONVERTER_H
#include "assetpluginUNREAL_CUnrealSkyConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKYCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKYCONVERTER_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCLOUDLAYER_H
#include "AssetConverterLib_CAssetCloudLayer.h"
#define ASSETCONVERTERLIB_CASSETCLOUDLAYER_H
#endif /* ASSETCONVERTERLIB_CASSETCLOUDLAYER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float64
SrgbToLinear( Float64 c )
{GUCEF_TRACE;

    return c <= 0.04045 ? c / 12.92 : pow( ( c + 0.055 ) / 1.055, 2.4 );
}

/*-------------------------------------------------------------------------*/

/** A colour struct property (linear floats r, g, b), 'defaults' when it is not stored */
static void
ReadLinearColour( const CUnrealObjectProperties& props, const char* path, const Float64 defaults[ 3 ], Float64 out[ 3 ] )
{GUCEF_TRACE;

    out[ 0 ] = props.GetComponent( path, "r", defaults[ 0 ] );
    out[ 1 ] = props.GetComponent( path, "g", defaults[ 1 ] );
    out[ 2 ] = props.GetComponent( path, "b", defaults[ 2 ] );
}

/*-------------------------------------------------------------------------*/

/** colour x scale per kilometre to per metre */
static void
ReadScattering( const CUnrealObjectProperties& props, const char* colourPath, const char* scalePath, const Float64 defaultColour[ 3 ], Float64 defaultScale, Float32 out[ 3 ] )
{GUCEF_TRACE;

    Float64 colour[ 3 ];
    ReadLinearColour( props, colourPath, defaultColour, colour );
    const Float64 scale = props.GetDouble( scalePath, defaultScale );
    for ( UInt32 c=0; c<3; ++c )
        out[ c ] = (Float32) ( colour[ c ] * scale / 1000.0 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CUnrealSkyConverter::ConvertAtmosphere( const CUnrealObjectProperties& component, bool legacy, ASSETCONVERTER::CAssetSky& sky, CORE::CString& note )
{GUCEF_TRACE;

    // the Earth: the values of the SkyAtmosphere component without properties
    const Float64 rayleighColour[ 3 ] = { 0.175287, 0.409607, 1.0 };
    const Float64 white[ 3 ] = { 1.0, 1.0, 1.0 };
    const Float64 ozoneColour[ 3 ] = { 0.345561, 1.0, 0.045189 };
    ReadScattering( component, "RayleighScattering", "RayleighScatteringScale", rayleighColour, 0.0331, sky.m_rayleighScattering );
    ReadScattering( component, "MieScattering", "MieScatteringScale", white, 0.003996, sky.m_mieScattering );
    ReadScattering( component, "MieAbsorption", "MieAbsorptionScale", white, 0.000444, sky.m_mieAbsorption );
    ReadScattering( component, "OtherAbsorption", "OtherAbsorptionScale", ozoneColour, 0.001881, sky.m_ozoneAbsorption );
    const Float64 tip = component.GetDouble( "OtherTentDistribution/TipValue", 1.0 );
    for ( UInt32 c=0; c<3; ++c )
        sky.m_ozoneAbsorption[ c ] = (Float32) ( sky.m_ozoneAbsorption[ c ] * tip );
    sky.m_ozoneTipAltitude = (Float32) ( component.GetDouble( "OtherTentDistribution/TipAltitude", 25.0 ) * 1000.0 );
    sky.m_ozoneWidth = (Float32) ( component.GetDouble( "OtherTentDistribution/Width", 15.0 ) * 1000.0 );
    sky.m_rayleighScaleHeight = (Float32) ( component.GetDouble( "RayleighExponentialDistribution", 8.0 ) * 1000.0 );
    sky.m_mieScaleHeight = (Float32) ( component.GetDouble( "MieExponentialDistribution", 1.2 ) * 1000.0 );
    sky.m_mieAnisotropy = (Float32) component.GetDouble( "MieAnisotropy", 0.8 );
    sky.m_groundSphereRadius = (Float32) ( component.GetDouble( "BottomRadius", 6360.0 ) * 1000.0 );
    sky.m_atmosphereHeight = (Float32) ( component.GetDouble( "AtmosphereHeight", 60.0 ) * 1000.0 );
    sky.m_multiScattering = (Float32) component.GetDouble( "MultiScatteringFactor", 1.0 );
    if ( component.Has( "GroundAlbedo" ) )
        for ( UInt32 c=0; c<3; ++c )
        {
            static const char* const channels[ 3 ] = { "r", "g", "b" };
            sky.m_groundAlbedo[ c ] = (Float32) SrgbToLinear( component.GetComponent( "GroundAlbedo", channels[ c ], 170.0 ) / 255.0 );
        }
    else
        sky.m_groundAlbedo[ 0 ] = sky.m_groundAlbedo[ 1 ] = sky.m_groundAlbedo[ 2 ] = (Float32) SrgbToLinear( 170.0 / 255.0 );
    Float64 luminance[ 3 ];
    ReadLinearColour( component, "SkyLuminanceFactor", white, luminance );
    for ( UInt32 c=0; c<3; ++c )
        sky.m_skyLuminanceFactor[ c ] = (Float32) luminance[ c ];
    sky.m_aerialPerspectiveScale = (Float32) component.GetDouble( "AerialPespectiveViewDistanceScale", component.GetDouble( "AerialPerspectiveViewDistanceScale", 1.0 ) );
    sky.m_aerialPerspectiveStart = (Float32) ( component.GetDouble( "AerialPerspectiveStartDepth", 0.1 ) * 1000.0 );
    sky.m_heightFogContribution = (Float32) component.GetDouble( "HeightFogContribution", 1.0 );
    sky.m_groundSphereTopAtOrigin = component.GetString( "TransformMode", "PlanetTopAtAbsoluteWorldOrigin" ).HasSubstr( "AbsoluteWorldOrigin" ) >= 0;

    if ( legacy )
    {
        // the atmospheric fog of UE4 is a different model: the Earth atmosphere stands in for it, its multipliers scale it
        const Float32 density = (Float32) component.GetDouble( "DensityMultiplier", 1.0 );
        for ( UInt32 c=0; c<3; ++c )
        {
            sky.m_rayleighScattering[ c ] *= density;
            sky.m_mieScattering[ c ] *= density;
        }
        sky.m_sunDiscLuminanceScale = component.GetBool( "bDisableSunDisk", false ) ? 0.0f : (Float32) component.GetDouble( "SunMultiplier", 1.0 );
        note = "the atmospheric fog of UE4 is approximated by the atmosphere model of the Earth with the density and sun multipliers";
    }
}

/*-------------------------------------------------------------------------*/

void
CUnrealSkyConverter::ConvertClouds( const CUnrealObjectProperties& component, ASSETCONVERTER::CAssetSky& sky, CORE::CString& note )
{GUCEF_TRACE;

    sky.m_clouds.m_kind = CAssetCloudLayer::CLOUDS_VOLUMETRIC;
    sky.m_clouds.m_bottomAltitude = (Float32) ( component.GetDouble( "LayerBottomAltitude", 5.0 ) * 1000.0 );
    sky.m_clouds.m_thickness = (Float32) ( component.GetDouble( "LayerHeight", 10.0 ) * 1000.0 );
    const CORE::CString material = component.GetString( "Material" );
    if ( !material.IsNULLOrEmpty() && "None" != material && material.HasSubstr( "m_SimpleVolumetricCloud" ) < 0 )
    {
        sky.m_clouds.m_sourceMaterial = material;
        note = "the volumetric cloud material " + material + " is not evaluated: the cloud model of the runtime with its default coverage and density stands in";
    }
}

/*-------------------------------------------------------------------------*/

void
CUnrealSkyConverter::ConvertSkySphere( const CUnrealObjectProperties& actor, ASSETCONVERTER::CAssetSky& sky, CORE::CString& sunReference, CORE::CString& note )
{GUCEF_TRACE;

    sunReference = actor.GetString( "Directional light actor" );
    if ( "None" == sunReference )
        sunReference.Clear();
    if ( actor.Has( "Sun height" ) )
    {
        Float64 height = actor.GetDouble( "Sun height", 0.0 );
        height = height > 1.0 ? 1.0 : ( height < -1.0 ? -1.0 : height );
        sky.m_sunElevation = (Float32) asin( height );
    }
    sky.m_coloursFromSun = actor.GetBool( "Colors determined by sun position", true );
    // a colour that the actor does not store keeps the value that the sky has
    const Float64 zenith[ 3 ] = { sky.m_zenithColour[ 0 ], sky.m_zenithColour[ 1 ], sky.m_zenithColour[ 2 ] };
    const Float64 horizon[ 3 ] = { sky.m_horizonColour[ 0 ], sky.m_horizonColour[ 1 ], sky.m_horizonColour[ 2 ] };
    const Float64 cloud[ 3 ] = { sky.m_clouds.m_albedo[ 0 ], sky.m_clouds.m_albedo[ 1 ], sky.m_clouds.m_albedo[ 2 ] };
    if ( !sky.m_coloursFromSun )
    {
        Float64 colour[ 3 ];
        ReadLinearColour( actor, "Zenith Color", zenith, colour );
        for ( UInt32 c=0; c<3; ++c ) sky.m_zenithColour[ c ] = (Float32) colour[ c ];
        ReadLinearColour( actor, "Horizon color", horizon, colour );
        for ( UInt32 c=0; c<3; ++c ) sky.m_horizonColour[ c ] = (Float32) colour[ c ];
        sky.m_horizonFalloff = (Float32) actor.GetDouble( "Horizon Falloff", sky.m_horizonFalloff );
    }
    else
        note = "the colours of the sky sphere that follow the sun are the atmosphere model of the runtime at the height of the sun, not the curves of the engine content";
    sky.m_starsBrightness = (Float32) actor.GetDouble( "Stars brightness", sky.m_starsBrightness );
    if ( actor.Has( "Cloud opacity" ) || actor.Has( "Cloud color" ) || actor.Has( "Cloud speed" ) )
    {
        sky.m_clouds.m_kind = CAssetCloudLayer::CLOUDS_LAYER2D;
        sky.m_clouds.m_opacity = (Float32) actor.GetDouble( "Cloud opacity", 1.0 );
        Float64 colour[ 3 ];
        ReadLinearColour( actor, "Cloud color", cloud, colour );
        for ( UInt32 c=0; c<3; ++c ) sky.m_clouds.m_albedo[ c ] = (Float32) colour[ c ];
    }
}

/*-------------------------------------------------------------------------*/

void
CUnrealSkyConverter::ConvertSkyLight( const CUnrealObjectProperties& component, ASSETCONVERTER::CAssetSky& sky )
{GUCEF_TRACE;

    sky.m_ambientFromSky = component.GetString( "SourceType", "SLS_CapturedScene" ).HasSubstr( "CapturedScene" ) >= 0;
    sky.m_lowerHemisphereBlack = component.GetBool( "bLowerHemisphereIsBlack", true );
    if ( !sky.m_lowerHemisphereBlack )
    {
        const Float64 black[ 3 ] = { 0.0, 0.0, 0.0 };
        Float64 colour[ 3 ];
        ReadLinearColour( component, "LowerHemisphereColor", black, colour );
        for ( UInt32 c=0; c<3; ++c )
            sky.m_lowerHemisphereColour[ c ] = (Float32) colour[ c ];
    }
}

/*-------------------------------------------------------------------------*/

const Float64 CUnrealSkyConverter::SkyMeshMinRadius = 100000.0;

/*-------------------------------------------------------------------------*/

bool
CUnrealSkyConverter::IsSkyMesh( const Float64 boundsExtent[ 3 ], Float64 worldScale, bool allMaterialsUnlit )
{GUCEF_TRACE;

    if ( !allMaterialsUnlit )
        return false;
    const Float64 radius = sqrt( boundsExtent[ 0 ] * boundsExtent[ 0 ] + boundsExtent[ 1 ] * boundsExtent[ 1 ] + boundsExtent[ 2 ] * boundsExtent[ 2 ] ) * ( worldScale < 0.0 ? -worldScale : worldScale );
    return radius > SkyMeshMinRadius;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkyConverter::IsSkySphereClassPath( const CORE::CString& classPath )
{GUCEF_TRACE;

    return classPath.HasSubstr( "/Engine/EngineSky/BP_Sky_Sphere" ) >= 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
