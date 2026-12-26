/*
 *  the converter of the fog, sky and cloud components of a Unity volume profile into the environment of the intermediate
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

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTEXTURE_H
#include "AssetConverterLib_CAssetTexture.h"
#define ASSETCONVERTERLIB_CASSETTEXTURE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTURE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERSETTINGSREADER_H
#include "assetpluginUNITY_CUnityRenderSettingsReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERSETTINGSREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYRENDERSETTINGSREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H
#include "assetpluginUNITY_CUnityVolumeParameters.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEPARAMETERS_H ? */

#include "assetpluginUNITY_CUnityVolumeEnvironmentConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CUnityVolumeParameters P;

const char* const EnvironmentComponents[] =
{
    "Fog", "VisualEnvironment", "HDRISky", "GradientSky", "PhysicallyBasedSky", "VolumetricClouds", "CloudLayer", "ProceduralSky", "StaticLightingSky", GUCEF_NULL
};

/** HDRP cloud presets of the simple mode: sparse 0, cloudy 1, overcast 2, stormy 3, custom 4 */
Float32
PresetCoverage( Int32 preset )
{
    switch ( preset )
    {
        case 0: return 0.3f;
        case 2: return 0.75f;
        case 3: return 0.9f;
        default: return 0.5f;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityVolumeEnvironmentConverter::CUnityVolumeEnvironmentConverter( CUnityProject& project )
    : m_project( project )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeEnvironmentConverter::IsEnvironmentComponent( const CORE::CString& name )
{GUCEF_TRACE;

    for ( const char* const* i = EnvironmentComponents; GUCEF_NULL != *i; ++i )
        if ( name == *i )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

Float32
CUnityVolumeEnvironmentConverter::GetSkyIntensity( const CORE::CDataNode& sky )
{GUCEF_TRACE;

    // the intensity modes of the sky settings: 0 exposure, 1 multiplier, 2 lux; the components without a mode use the exposure
    switch ( P::GetInt( sky, "skyIntensityMode", 0 ) )
    {
        case 1:
            return P::GetFloat( sky, "multiplier", 1.0f );
        case 2:
        {
            const Float32 upper = P::GetFloat( sky, "upperHemisphereLuxValue", 1.0f );
            return upper > 0.0f ? P::GetFloat( sky, "desiredLuxValue", upper ) / upper : 1.0f;
        }
        default:
            return powf( 2.0f, P::GetFloat( sky, "exposure", 0.0f ) ) * P::GetFloat( sky, "multiplier", 1.0f );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityVolumeEnvironmentConverter::ConvertFog( const CORE::CDataNode& fog, const CORE::CString& subject, CAssetEnvironment& environment )
{GUCEF_TRACE;

    if ( !P::IsOverridden( fog, "enabled" ) || !P::GetBool( fog, "enabled", false ) )
        return;
    environment.fogMode = CAssetEnvironment::FOGMODE_EXP;
    const Float32 meanFreePath = P::GetFloat( fog, "meanFreePath", 400.0f );
    environment.fogDensity = meanFreePath > 0.0f ? 1.0f / meanFreePath : 0.0f;
    const Float32 baseHeight = P::GetFloat( fog, "baseHeight", 0.0f );
    const Float32 maximumHeight = P::GetFloat( fog, "maximumHeight", 50.0f );
    environment.fogHeight = baseHeight;
    environment.fogHeightFalloff = maximumHeight > baseHeight ? 3.0f * MATH::CTMathConstants< Float32 >::Ln10() / ( maximumHeight - baseHeight ) : 0.0f;
    environment.fogMaxOpacity = 1.0f;

    // the constant colour; with the colour mode 'sky colour' the fog takes the colour of the sky and the tint scales it
    const bool followsSky = 1 == P::GetInt( fog, "colorMode", 0 );
    environment.fogColour[ 0 ] = environment.fogColour[ 1 ] = environment.fogColour[ 2 ] = followsSky ? 1.0f : 0.5f;
    if ( followsSky )
    {
        P::GetLinearColour( fog, "tint", environment.fogColour );
        m_project.Approximate( subject, "the fog takes the colour of the sky: the tint of the fog stands in for the colour" );
    }
    else
    {
        P::GetLinearColour( fog, "color", environment.fogColour );
    }

    CORE::CDataNode* record = environment.source.FindOrAddChild( "unityFog", GUCEF_DATATYPE_OBJECT );
    record->SetAttribute( "colorMode", followsSky ? "skyColor" : "constantColor" );
    record->SetAttribute( "maxFogDistance", P::GetFloat( fog, "maxFogDistance", 5000.0f ) );
    record->SetAttribute( "maximumHeight", maximumHeight );
    record->SetAttribute( "enableVolumetricFog", P::GetBool( fog, "enableVolumetricFog", false ) );
    if ( P::GetBool( fog, "enableVolumetricFog", false ) )
        m_project.Approximate( subject, "the volumetric fog is drawn as the exponential height fog" );
    m_project.Info( subject, "the fog has the density " + CORE::FloatToString( environment.fogDensity ) + " per metre from the height " + CORE::FloatToString( baseHeight ) + " (mean free path " + CORE::FloatToString( meanFreePath ) + ")" );
}

/*-------------------------------------------------------------------------*/

void
CUnityVolumeEnvironmentConverter::ConvertHdriSky( const CORE::CDataNode& sky, const CORE::CString& subject, CAssetEnvironment& environment )
{GUCEF_TRACE;

    const CUnityReference cubemap = P::GetReference( sky, "hdriSky" );
    CORE::CString path;
    if ( cubemap.IsNull() || cubemap.guid.IsNULLOrEmpty() || !m_project.ResolveGuid( cubemap.guid, path ) )
    {
        m_project.Warn( subject, "the cubemap of the HDRI sky is not in the package: the sky has no texture" );
        return;
    }
    m_project.AddReference( CAssetReference::KindDependsOn, path, cubemap.guid );
    const Int32 index = CUnityRenderSettingsReader::FindOrAddSkyTexture( m_project, path, TEXTUREUSAGE_HDR, "sky" );
    environment.skyKind = "equirect";
    environment.skyTexture = index;
    environment.sky.m_textureRotation = MATH::CTAngleUnitConversion< Float32 >::DegreesToRadians( P::GetFloat( sky, "rotation", 0.0f ) );
    environment.sky.m_textureIntensity = GetSkyIntensity( sky );
    m_project.Approximate( subject, "the HDRI sky cubemap is read as the latitude-longitude picture it was made from; the intensity is the exposure, multiplier or lux factor of the sky settings and the rotation direction is not measured" );
    if ( P::GetBool( sky, "enableBackplate", false ) )
        m_project.Approximate( subject, "the backplate of the HDRI sky is not converted" );
}

/*-------------------------------------------------------------------------*/

void
CUnityVolumeEnvironmentConverter::ConvertGradientSky( const CORE::CDataNode& sky, const CORE::CString& subject, CAssetEnvironment& environment )
{GUCEF_TRACE;

    environment.skyKind = "gradient";
    environment.sky.m_zenithColour[ 0 ] = environment.sky.m_zenithColour[ 1 ] = environment.sky.m_zenithColour[ 2 ] = 0.0f;
    environment.sky.m_horizonColour[ 0 ] = environment.sky.m_horizonColour[ 1 ] = environment.sky.m_horizonColour[ 2 ] = 0.0f;
    environment.sky.m_groundColour[ 0 ] = environment.sky.m_groundColour[ 1 ] = environment.sky.m_groundColour[ 2 ] = 0.0f;
    P::GetLinearColour( sky, "top", environment.sky.m_zenithColour );
    P::GetLinearColour( sky, "middle", environment.sky.m_horizonColour );
    P::GetLinearColour( sky, "bottom", environment.sky.m_groundColour );
    environment.sky.m_textureIntensity = GetSkyIntensity( sky );
    m_project.Approximate( subject, "the gradient sky keeps its three colours and its intensity; the gradient diffusion " + CORE::FloatToString( P::GetFloat( sky, "gradientDiffusion", 1.0f ) ) +
                                    " is not converted: the falloff of the runtime stands in" );
}

/*-------------------------------------------------------------------------*/

void
CUnityVolumeEnvironmentConverter::ConvertPhysicallyBasedSky( const CORE::CDataNode& sky, const CORE::CString& subject, CAssetEnvironment& environment )
{GUCEF_TRACE;

    environment.skyKind = "atmosphere";
    const Float32 radius = P::GetFloat( sky, "planetaryRadius", 0.0f );
    if ( radius > 0.0f )
        environment.sky.m_groundSphereRadius = radius;
    const Float32 airHeight = P::GetFloat( sky, "airMaximumAltitude", 0.0f );
    if ( airHeight > 0.0f )
        environment.sky.m_rayleighScaleHeight = airHeight;
    const Float32 aerosolHeight = P::GetFloat( sky, "aerosolMaximumAltitude", 0.0f );
    if ( aerosolHeight > 0.0f )
        environment.sky.m_mieScaleHeight = aerosolHeight;
    environment.sky.m_mieAnisotropy = P::GetFloat( sky, "aerosolAnisotropy", environment.sky.m_mieAnisotropy );
    P::GetLinearColour( sky, "groundTint", environment.sky.m_groundAlbedo );
    // the ozone layer from ozoneMinimumAltitude over ozoneLayerWidth is a tent profile around its middle
    const Float32 ozoneWidth = P::GetFloat( sky, "ozoneLayerWidth", 0.0f );
    if ( ozoneWidth > 0.0f )
    {
        environment.sky.m_ozoneTipAltitude = P::GetFloat( sky, "ozoneMinimumAltitude", 20000.0f ) + 0.5f * ozoneWidth;
        environment.sky.m_ozoneWidth = 0.5f * ozoneWidth;
    }
    const Float32 ozoneDimmer = P::GetFloat( sky, "ozoneDensityDimmer", 1.0f );
    for ( UInt32 c=0; c<3; ++c )
        environment.sky.m_ozoneAbsorption[ c ] *= ozoneDimmer;
    environment.sky.m_textureIntensity = GetSkyIntensity( sky );

    CORE::CDataNode* record = environment.source.FindOrAddChild( "unityPhysicallyBasedSky", GUCEF_DATATYPE_OBJECT );
    record->SetAttribute( "airDensityR", P::GetFloat( sky, "airDensityR", 0.04534f ) );
    record->SetAttribute( "airDensityG", P::GetFloat( sky, "airDensityG", 0.06758f ) );
    record->SetAttribute( "airDensityB", P::GetFloat( sky, "airDensityB", 0.1f ) );
    record->SetAttribute( "aerosolDensity", P::GetFloat( sky, "aerosolDensity", 0.01192826f ) );
    record->SetAttribute( "numberOfBounces", P::GetInt( sky, "numberOfBounces", 8 ) );
    m_project.Approximate( subject, "the physically based sky keeps the scattering coefficients of the Earth: the air density, aerosol density and tint parameters of HDRP are not converted (kept in the source record of the environment)" );
    if ( P::IsOverridden( sky, "spaceEmissionTexture" ) || P::IsOverridden( sky, "groundColorTexture" ) )
        m_project.Approximate( subject, "the ground and space textures of the physically based sky are not converted" );
}

/*-------------------------------------------------------------------------*/

void
CUnityVolumeEnvironmentConverter::ConvertClouds( const CORE::CDataNode& clouds, const CORE::CString& subject, CAssetEnvironment& environment )
{GUCEF_TRACE;

    if ( !P::GetBool( clouds, "enable", true ) )
        return;
    CAssetCloudLayer& layer = environment.sky.m_clouds;
    layer.m_kind = CAssetCloudLayer::CLOUDS_VOLUMETRIC;
    layer.m_bottomAltitude = P::GetFloat( clouds, "bottomAltitude", 1200.0f );
    layer.m_thickness = P::GetFloat( clouds, "altitudeRange", 2000.0f );
    layer.m_density = P::GetFloat( clouds, "densityMultiplier", 0.4f );
    layer.m_shapeScale = P::GetFloat( clouds, "shapeScale", 3.0f );
    layer.m_erosion = MATH::Clamp01( P::GetFloat( clouds, "erosionFactor", 0.8f ) );
    layer.m_castsShadows = P::GetBool( clouds, "shadows", true );
    // the simple cloud control (0) takes its coverage from the preset; the other controls use maps that are not converted
    const Int32 control = P::GetInt( clouds, "cloudControl", 0 );
    const Int32 preset = P::GetInt( clouds, "cloudPreset", 1 );
    layer.m_coverage = PresetCoverage( preset );
    if ( 0 == control && 4 != preset )
        m_project.Approximate( subject, "the volumetric clouds take the coverage of their preset from a table that is not measured (sparse 0.3, cloudy 0.5, overcast 0.75, stormy 0.9)" );
    else
        m_project.Approximate( subject, "the volumetric clouds use a cloud map or a custom preset: the coverage 0.5 stands in" );
}

/*-------------------------------------------------------------------------*/

bool
CUnityVolumeEnvironmentConverter::Convert( const TComponentVector& components, const CORE::CString& subject, CAssetEnvironment& environment )
{GUCEF_TRACE;

    bool any = false;
    const CORE::CDataNode* visual = GUCEF_NULL;
    for ( size_t i=0; i<components.size(); ++i )
    {
        if ( !P::IsActive( *components[ i ].second ) )
            continue;
        if ( "Fog" == components[ i ].first )
        {
            const CAssetEnvironment::EFogMode before = environment.fogMode;
            ConvertFog( *components[ i ].second, subject, environment );
            any = any || before != environment.fogMode;
        }
        else
        if ( "VisualEnvironment" == components[ i ].first )
            visual = components[ i ].second;
    }

    // the visual environment says which sky and which clouds are drawn; the sky components are only settings
    if ( GUCEF_NULL == visual )
        return any;
    const CORE::CDataNode& v = *visual;
    if ( P::IsOverridden( v, "skyType" ) )
    {
        const Int32 skyType = P::GetInt( v, "skyType", 0 );
        const char* wanted = 1 == skyType ? "HDRISky" : ( 3 == skyType ? "GradientSky" : ( 4 == skyType ? "PhysicallyBasedSky" : GUCEF_NULL ) );
        if ( GUCEF_NULL == wanted && 0 != skyType )
            m_project.Skip( subject, "the sky type " + CORE::Int32ToString( skyType ) + " (the procedural sky of old versions or a sky of a script) is not converted" );
        bool skyFound = false;
        for ( size_t i=0; GUCEF_NULL != wanted && i<components.size(); ++i )
        {
            if ( components[ i ].first != wanted || !P::IsActive( *components[ i ].second ) )
                continue;
            if ( 1 == skyType )
                ConvertHdriSky( *components[ i ].second, subject, environment );
            else
            if ( 3 == skyType )
                ConvertGradientSky( *components[ i ].second, subject, environment );
            else
                ConvertPhysicallyBasedSky( *components[ i ].second, subject, environment );
            any = skyFound = true;
            break;
        }
        if ( GUCEF_NULL != wanted && !skyFound )
            m_project.Warn( subject, CORE::CString( "the visual environment selects the sky " ) + wanted + " but the profile has no such component" );
    }
    if ( P::IsOverridden( v, "cloudType" ) )
    {
        const Int32 cloudType = P::GetInt( v, "cloudType", 0 );
        if ( 1 == cloudType )
            m_project.Skip( subject, "the cloud layer (the 2D cloud texture) is not converted" );
        for ( size_t i=0; 2 == cloudType && i<components.size(); ++i )
        {
            if ( "VolumetricClouds" != components[ i ].first || !P::IsActive( *components[ i ].second ) )
                continue;
            ConvertClouds( *components[ i ].second, subject, environment );
            any = true;
            break;
        }
    }
    if ( P::IsOverridden( v, "skyAmbientMode" ) && 1 == P::GetInt( v, "skyAmbientMode", 0 ) )
        environment.sky.m_ambientFromSky = true;
    return any;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
