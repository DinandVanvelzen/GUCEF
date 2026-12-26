/*
 *  AssetConverterLib_TestApp: Tests of the look settings, look volumes, sky and cloud layer of the intermediate model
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETENVIRONMENT_H
#include "AssetConverterLib_CAssetEnvironment.h"
#define ASSETCONVERTERLIB_CASSETENVIRONMENT_H
#endif /* ASSETCONVERTERLIB_CASSETENVIRONMENT_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetLook.h"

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

/** The system of the static meshes of Unreal packs: +X right, +Z up, -Y forward, centimetres */
MATH::CCoordinateSystem
MakeStaticMeshSystem( void )
{
    return MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_NEGATIVE_Y, 100.0 );
}

/** The text of the node as canonical JSON, read back as a node: what the sidecar file does */
bool
ThroughJson( const CORE::CDataNode& node, CORE::CDataNode& parsed )
{
    return CCanonicalJson::Parse( CCanonicalJson::ToJson( node ), parsed );
}

/** Look settings with a value in every group */
CAssetLookSettings
MakeLook( void )
{
    CAssetLookSettings look;
    look.overrides = CAssetLookSettings::OVERRIDE_EXPOSURE | CAssetLookSettings::OVERRIDE_GRADING | CAssetLookSettings::OVERRIDE_TONEMAP |
                     CAssetLookSettings::OVERRIDE_BLOOM | CAssetLookSettings::OVERRIDE_VIGNETTE | CAssetLookSettings::OVERRIDE_INDIRECT;
    look.exposureMode = CAssetLookSettings::EXPOSUREMODE_FIXED;
    look.exposureEv100 = 9.907f;
    look.exposureCompensation = 1.0f;
    look.tonemapper = CAssetLookSettings::TONEMAPPER_UNREAL_FILMIC;
    look.filmSlope = 0.88f; look.filmToe = 0.55f; look.filmShoulder = 0.26f; look.filmBlackClip = 0.0f; look.filmWhiteClip = 0.04f;
    look.whiteTemperature = 5600.0f;
    look.whiteTint = -0.25f;
    look.saturation[ 0 ] = 1.1f; look.saturation[ 2 ] = 0.9f;
    look.contrast[ 3 ] = 1.2f;
    look.gamma[ 1 ] = 0.95f;
    look.gain[ 0 ] = 1.05f;
    look.offset[ 2 ] = 0.01f;
    look.shadows[ CAssetLookSettings::RANGEVALUE_GAIN ][ 1 ] = 1.3f;
    look.midtones[ CAssetLookSettings::RANGEVALUE_CONTRAST ][ 3 ] = 0.8f;
    look.highlights[ CAssetLookSettings::RANGEVALUE_OFFSET ][ 0 ] = -0.02f;
    look.shadowsMax = 0.1f;
    look.highlightsMin = 0.6f;
    look.colourFilter[ 1 ] = 0.9f;
    look.hueShift = 12.0f;
    look.gradingLut = 2;
    look.gradingLutIntensity = 0.75f;
    look.bloomIntensity = 0.675f; look.bloomThreshold = 1.5f; look.bloomScatter = 0.6f; look.bloomTint[ 2 ] = 0.8f; look.bloomKernel = 1;
    look.vignetteIntensity = 0.4f; look.vignetteSmoothness = 0.5f; look.vignetteColour[ 0 ] = 0.1f;
    look.indirectDiffuseColour[ 1 ] = 0.8f; look.indirectDiffuseIntensity = 1.5f; look.reflectionIntensity = 0.25f;
    CORE::CDataNode* ao = look.notConverted.AddChild( "AmbientOcclusion", GUCEF_DATATYPE_OBJECT );
    ao->SetAttribute( "intensity", 0.5f );
    return look;
}

/** Checks the values that MakeLook() sets */
bool
HasLookValues( const CAssetLookSettings& look )
{
    return ( CAssetLookSettings::OVERRIDE_EXPOSURE | CAssetLookSettings::OVERRIDE_GRADING | CAssetLookSettings::OVERRIDE_TONEMAP |
             CAssetLookSettings::OVERRIDE_BLOOM | CAssetLookSettings::OVERRIDE_VIGNETTE | CAssetLookSettings::OVERRIDE_INDIRECT ) == look.overrides &&
           CAssetLookSettings::EXPOSUREMODE_FIXED == look.exposureMode && Near( 9.907f, look.exposureEv100 ) && Near( 1.0f, look.exposureCompensation ) &&
           Near( -10.0f, look.exposureMinEv100 ) && Near( 20.0f, look.exposureMaxEv100 ) &&
           CAssetLookSettings::TONEMAPPER_UNREAL_FILMIC == look.tonemapper &&
           Near( 0.88f, look.filmSlope ) && Near( 0.55f, look.filmToe ) && Near( 0.26f, look.filmShoulder ) && Near( 0.0f, look.filmBlackClip ) && Near( 0.04f, look.filmWhiteClip ) &&
           Near( 5600.0f, look.whiteTemperature ) && Near( -0.25f, look.whiteTint ) &&
           Near( 1.1f, look.saturation[ 0 ] ) && Near( 1.0f, look.saturation[ 1 ] ) && Near( 0.9f, look.saturation[ 2 ] ) && Near( 1.2f, look.contrast[ 3 ] ) &&
           Near( 0.95f, look.gamma[ 1 ] ) && Near( 1.05f, look.gain[ 0 ] ) && Near( 0.01f, look.offset[ 2 ] ) && Near( 0.0f, look.offset[ 0 ] ) &&
           Near( 1.3f, look.shadows[ CAssetLookSettings::RANGEVALUE_GAIN ][ 1 ] ) && Near( 1.0f, look.shadows[ CAssetLookSettings::RANGEVALUE_GAIN ][ 0 ] ) &&
           Near( 0.8f, look.midtones[ CAssetLookSettings::RANGEVALUE_CONTRAST ][ 3 ] ) && Near( 0.0f, look.highlights[ CAssetLookSettings::RANGEVALUE_OFFSET ][ 2 ] ) &&
           Near( -0.02f, look.highlights[ CAssetLookSettings::RANGEVALUE_OFFSET ][ 0 ] ) &&
           Near( 0.1f, look.shadowsMax ) && Near( 0.6f, look.highlightsMin ) && Near( 0.9f, look.colourFilter[ 1 ] ) && Near( 12.0f, look.hueShift ) &&
           2 == look.gradingLut && Near( 0.75f, look.gradingLutIntensity ) &&
           Near( 0.675f, look.bloomIntensity ) && Near( 1.5f, look.bloomThreshold ) && Near( 0.6f, look.bloomScatter ) && Near( 0.8f, look.bloomTint[ 2 ] ) && 1 == look.bloomKernel &&
           Near( 0.4f, look.vignetteIntensity ) && Near( 0.5f, look.vignetteSmoothness ) && Near( 0.1f, look.vignetteColour[ 0 ] ) &&
           Near( 1.0f, look.indirectDiffuseColour[ 0 ] ) && Near( 0.8f, look.indirectDiffuseColour[ 1 ] ) && Near( 1.0f, look.indirectDiffuseColour[ 2 ] ) &&
           Near( 1.5f, look.indirectDiffuseIntensity ) && Near( 0.25f, look.reflectionIntensity ) &&
           GUCEF_NULL != look.notConverted.FindChild( "AmbientOcclusion" ) &&
           Near( 0.5f, look.notConverted.FindChild( "AmbientOcclusion" )->GetAttributeValueOrChildValueByName( "intensity" ).AsFloat32() );
}

CAssetSky
MakeSky( void )
{
    CAssetSky sky;
    sky.m_groundSphereRadius = 6000000.0f;
    sky.m_rayleighScattering[ 1 ] = 2.0e-5f;
    sky.m_mieAnisotropy = 0.7f;
    sky.m_groundAlbedo[ 0 ] = 0.25f;
    sky.m_groundSphereTopAtOrigin = false;
    sky.m_sunDiscAngle = 0.01f;
    sky.m_zenithColour[ 2 ] = 1.0f;
    sky.m_coloursFromSun = true;
    sky.m_starsBrightness = 0.5f;
    sky.m_textureRotation = 1.5f;
    sky.m_textureIntensity = 5000.0f;
    sky.m_unityProcedural[ 3 ] = 1.8f;
    sky.m_unitySkyTint[ 1 ] = 0.4f;
    sky.m_sunElevation = 0.3f;
    sky.m_sunAzimuth = 2.0f;
    sky.m_clouds.m_kind = CAssetCloudLayer::CLOUDS_VOLUMETRIC;
    sky.m_clouds.m_bottomAltitude = 1500.0f;
    sky.m_clouds.m_thickness = 3000.0f;
    sky.m_clouds.m_coverage = 0.65f;
    sky.m_clouds.m_windDirection[ 1 ] = 1.0f;
    sky.m_clouds.m_windSpeed = 12.0f;
    sky.m_clouds.m_castsShadows = false;
    sky.m_clouds.m_sourceMaterial = "/Game/Sky/M_Clouds";
    sky.m_ambientFromSky = true;
    sky.m_lowerHemisphereColour[ 2 ] = 0.1f;
    sky.m_lowerHemisphereBlack = true;
    return sky;
}

bool
HasSkyValues( const CAssetSky& sky )
{
    return Near( 6000000.0f, sky.m_groundSphereRadius, 1.0f ) && Near( 60000.0f, sky.m_atmosphereHeight, 1.0f ) && Near( 2.0e-5f, sky.m_rayleighScattering[ 1 ], 1e-9f ) &&
           Near( 5.8055e-6f, sky.m_rayleighScattering[ 0 ], 1e-10f ) && Near( 0.7f, sky.m_mieAnisotropy ) && Near( 0.25f, sky.m_groundAlbedo[ 0 ] ) &&
           !sky.m_groundSphereTopAtOrigin && Near( 0.01f, sky.m_sunDiscAngle ) && Near( 1.0f, sky.m_zenithColour[ 2 ] ) && sky.m_coloursFromSun &&
           Near( 0.5f, sky.m_starsBrightness ) && Near( 1.5f, sky.m_textureRotation ) && Near( 5000.0f, sky.m_textureIntensity, 1e-2f ) &&
           Near( 1.8f, sky.m_unityProcedural[ 3 ] ) && Near( 0.4f, sky.m_unitySkyTint[ 1 ] ) && Near( 0.3f, sky.m_sunElevation ) && Near( 2.0f, sky.m_sunAzimuth ) &&
           CAssetCloudLayer::CLOUDS_VOLUMETRIC == sky.m_clouds.m_kind && Near( 1500.0f, sky.m_clouds.m_bottomAltitude ) && Near( 3000.0f, sky.m_clouds.m_thickness ) &&
           Near( 0.65f, sky.m_clouds.m_coverage ) && Near( 1.0f, sky.m_clouds.m_windDirection[ 1 ] ) && Near( 12.0f, sky.m_clouds.m_windSpeed ) &&
           !sky.m_clouds.m_castsShadows && "/Game/Sky/M_Clouds" == sky.m_clouds.m_sourceMaterial &&
           sky.m_ambientFromSky && Near( 0.1f, sky.m_lowerHemisphereColour[ 2 ] ) && sky.m_lowerHemisphereBlack;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetLookTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Look: every group survives Serialize and Deserialize, also through the JSON text" )
    try
    {
        const CAssetLookSettings look = MakeLook();
        ASSERT_FALSE( look.IsEmpty() );
        CORE::CDataNode node( "look", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( look.Serialize( node ) );
        CAssetLookSettings back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( HasLookValues( back ) );

        CORE::CDataNode parsed;
        ASSERT_TRUE( ThroughJson( node, parsed ) );
        CAssetLookSettings fromText;
        ASSERT_TRUE( fromText.Deserialize( parsed ) );
        ASSERT_TRUE( HasLookValues( fromText ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the defaults write nothing, the Unreal filmic defaults and the exposure modes are kept" )
    try
    {
        CAssetLookSettings fresh;
        ASSERT_TRUE( fresh.IsEmpty() );
        CORE::CDataNode node( "look", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( fresh.Serialize( node ) );
        ASSERT_TRUE( 0 == node.GetAttCount() && !node.HasChildren() );
        ASSERT_TRUE( Near( 0.88f, fresh.filmSlope ) && Near( 0.55f, fresh.filmToe ) && Near( 0.26f, fresh.filmShoulder ) && Near( 0.04f, fresh.filmWhiteClip ) );
        ASSERT_TRUE( Near( 6500.0f, fresh.whiteTemperature ) && Near( 3.0f, fresh.adaptationSpeedUp ) && Near( 1.0f, fresh.adaptationSpeedDown ) );
        ASSERT_TRUE( Near( 1.0f, fresh.indirectDiffuseColour[ 0 ] ) && Near( 1.0f, fresh.indirectDiffuseColour[ 1 ] ) && Near( 1.0f, fresh.indirectDiffuseColour[ 2 ] ) &&
                     Near( 1.0f, fresh.indirectDiffuseIntensity ) && Near( 1.0f, fresh.reflectionIntensity ) );

        CAssetLookSettings indirect;
        indirect.overrides = CAssetLookSettings::OVERRIDE_INDIRECT;
        indirect.reflectionIntensity = 0.5f;
        ASSERT_FALSE( indirect.IsEmpty() );
        CORE::CDataNode indirectNode( "look", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( indirect.Serialize( indirectNode ) );
        ASSERT_TRUE( indirectNode.IsAttribute( "reflectionIntensity" ) && !indirectNode.IsAttribute( "indirectDiffuseIntensity" ) && !indirectNode.IsAttribute( "indirectDiffuseColour" ) );
        CAssetLookSettings indirectBack;
        ASSERT_TRUE( indirectBack.Deserialize( indirectNode ) );
        ASSERT_TRUE( CAssetLookSettings::OVERRIDE_INDIRECT == indirectBack.overrides && Near( 0.5f, indirectBack.reflectionIntensity ) && Near( 1.0f, indirectBack.indirectDiffuseIntensity ) );

        CAssetLookSettings histogram;
        histogram.overrides = CAssetLookSettings::OVERRIDE_EXPOSURE;
        histogram.exposureMode = CAssetLookSettings::EXPOSUREMODE_AUTO_HISTOGRAM;
        histogram.exposureMinEv100 = -1.0f;
        histogram.exposureMaxEv100 = 14.0f;
        histogram.histogramLowPercent = 50.0f;
        histogram.histogramHighPercent = 98.0f;
        histogram.centreWeighted = true;
        histogram.tonemapper = CAssetLookSettings::TONEMAPPER_ACES;
        ASSERT_FALSE( histogram.IsEmpty() );
        CORE::CDataNode histogramNode( "look", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( histogram.Serialize( histogramNode ) );
        CAssetLookSettings back;
        ASSERT_TRUE( back.Deserialize( histogramNode ) );
        ASSERT_TRUE( CAssetLookSettings::EXPOSUREMODE_AUTO_HISTOGRAM == back.exposureMode && Near( -1.0f, back.exposureMinEv100 ) && Near( 14.0f, back.exposureMaxEv100 ) );
        ASSERT_TRUE( Near( 50.0f, back.histogramLowPercent ) && Near( 98.0f, back.histogramHighPercent ) && back.centreWeighted );
        ASSERT_TRUE( CAssetLookSettings::TONEMAPPER_ACES == back.tonemapper && Near( 0.88f, back.filmSlope ) );

        // deserialising into a used object starts from the defaults
        ASSERT_TRUE( back.Deserialize( node ) && back.IsEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the sky with its clouds survives Serialize and Deserialize, the Earth defaults write nothing" )
    try
    {
        CAssetSky fresh;
        ASSERT_TRUE( fresh.IsDefault() && fresh.m_clouds.IsDefault() );
        CORE::CDataNode freshNode( "sky", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( fresh.Serialize( freshNode ) && 0 == freshNode.GetAttCount() && !freshNode.HasChildren() );

        const CAssetSky sky = MakeSky();
        ASSERT_FALSE( sky.IsDefault() );
        CORE::CDataNode node( "sky", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( sky.Serialize( node ) );
        CAssetSky back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( HasSkyValues( back ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( ThroughJson( node, parsed ) );
        CAssetSky fromText;
        ASSERT_TRUE( fromText.Deserialize( parsed ) );
        ASSERT_TRUE( HasSkyValues( fromText ) );

        CAssetCloudLayer layer;
        layer.m_kind = CAssetCloudLayer::CLOUDS_LAYER2D;
        layer.m_opacity = 0.4f;
        CORE::CDataNode layerNode( "clouds", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( layer.Serialize( layerNode ) );
        CAssetCloudLayer layerBack;
        ASSERT_TRUE( layerBack.Deserialize( layerNode ) );
        ASSERT_TRUE( CAssetCloudLayer::CLOUDS_LAYER2D == layerBack.m_kind && Near( 0.4f, layerBack.m_opacity ) && Near( 5000.0f, layerBack.m_bottomAltitude ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: a look volume survives Serialize and Deserialize and the normaliser scales its distances" )
    try
    {
        CAssetLookVolume volume;
        volume.node = 4;
        volume.shape = CAssetLookVolume::SHAPE_SPHERE;
        volume.extents[ 0 ] = 800.0f; volume.extents[ 1 ] = 600.0f; volume.extents[ 2 ] = 400.0f;
        volume.blendDistance = 100.0f;
        volume.priority = 2.0f;
        volume.weight = 0.5f;
        volume.settings = MakeLook();
        CORE::CDataNode node( "volume", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( volume.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( ThroughJson( node, parsed ) );
        CAssetLookVolume back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( 4 == back.node && CAssetLookVolume::SHAPE_SPHERE == back.shape && Near( 800.0f, back.extents[ 0 ] ) && Near( 400.0f, back.extents[ 2 ] ) );
        ASSERT_TRUE( Near( 100.0f, back.blendDistance ) && Near( 2.0f, back.priority ) && Near( 0.5f, back.weight ) && HasLookValues( back.settings ) );

        // a volume without settings writes none
        CAssetLookVolume plain;
        CORE::CDataNode plainNode( "volume", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plain.Serialize( plainNode ) && GUCEF_NULL == plainNode.FindChild( "settings" ) );
        CAssetLookVolume plainBack;
        ASSERT_TRUE( plainBack.Deserialize( plainNode ) && plainBack.settings.IsEmpty() && CAssetLookVolume::SHAPE_BOX == plainBack.shape && Near( 1.0f, plainBack.weight ) );

        // centimetres to metres
        CAssetScene scene;
        scene.m_coordinateSystem = MakeStaticMeshSystem();
        scene.AddNode( "Root" );
        CAssetLookVolume box;
        box.node = 0;
        box.extents[ 0 ] = 1000.0f; box.extents[ 1 ] = 500.0f; box.extents[ 2 ] = 200.0f;
        box.blendDistance = 100.0f;
        scene.m_lookVolumes.push_back( box );
        CConversionReport report;
        report.SelectAsset( "look.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( Near( 10.0f, scene.m_lookVolumes[ 0 ].extents[ 0 ] ) && Near( 5.0f, scene.m_lookVolumes[ 0 ].extents[ 1 ] ) && Near( 2.0f, scene.m_lookVolumes[ 0 ].extents[ 2 ] ) );
        ASSERT_TRUE( Near( 1.0f, scene.m_lookVolumes[ 0 ].blendDistance ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the environment holds lighting units, look, sky and the added fog values, and is still empty without them" )
    try
    {
        CAssetEnvironment fresh;
        ASSERT_TRUE( fresh.IsEmpty() );
        ASSERT_TRUE( fresh.lightingUnits.IsNULLOrEmpty() && fresh.look.IsEmpty() && fresh.sky.IsDefault() );
        ASSERT_TRUE( Near( 4.0f, fresh.fogDirectionalExponent ) && Near( 100.0f, fresh.fogDirectionalStart ) && Near( 0.0f, fresh.fogSecondDensity ) );

        CAssetEnvironment each;
        each.lightingUnits = "physical";
        ASSERT_FALSE( each.IsEmpty() );
        CAssetEnvironment lookOnly;
        lookOnly.look.exposureEv100 = 3.0f;
        ASSERT_FALSE( lookOnly.IsEmpty() );
        CAssetEnvironment skyOnly;
        skyOnly.sky.m_sunAzimuth = 1.0f;
        ASSERT_FALSE( skyOnly.IsEmpty() );
        CAssetEnvironment fogOnly;
        fogOnly.fogSecondDensity = 0.001f;
        ASSERT_FALSE( fogOnly.IsEmpty() );

        CAssetEnvironment environment;
        environment.fogMode = CAssetEnvironment::FOGMODE_EXP;
        environment.fogDensity = 0.001f;
        environment.lightingUnits = "physical";
        environment.look = MakeLook();
        environment.sky = MakeSky();
        environment.skyKind = "atmosphere";
        environment.fogDirectionalInscattering[ 0 ] = 2.0f; environment.fogDirectionalInscattering[ 1 ] = 1.5f; environment.fogDirectionalInscattering[ 2 ] = 1.0f;
        environment.fogDirectionalExponent = 6.0f;
        environment.fogDirectionalStart = 50.0f;
        environment.fogSecondDensity = 0.002f;
        environment.fogSecondHeightFalloff = 0.01f;
        environment.fogSecondHeightOffset = 120.0f;
        CORE::CDataNode node( "environment", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( environment.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( ThroughJson( node, parsed ) );
        CAssetEnvironment back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( "physical" == back.lightingUnits && HasLookValues( back.look ) && HasSkyValues( back.sky ) && "atmosphere" == back.skyKind );
        ASSERT_TRUE( Near( 2.0f, back.fogDirectionalInscattering[ 0 ] ) && Near( 1.0f, back.fogDirectionalInscattering[ 2 ] ) && Near( 6.0f, back.fogDirectionalExponent ) );
        ASSERT_TRUE( Near( 50.0f, back.fogDirectionalStart ) && Near( 0.002f, back.fogSecondDensity, 1e-7f ) && Near( 0.01f, back.fogSecondHeightFalloff ) && Near( 120.0f, back.fogSecondHeightOffset ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the sidecar of a scene with the first fields of the environment holds none of the added entries" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        scene.AddNode( "Sun", 0 );
        scene.m_environment.hasAmbient = true;
        scene.m_environment.ambientColour[ 0 ] = 0.2f;
        scene.m_environment.fogMode = CAssetEnvironment::FOGMODE_EXP2;
        scene.m_environment.fogDensity = 0.01f;
        scene.m_environment.sunNode = 1;
        scene.m_environment.skyKind = "cubemap";
        scene.m_environment.skyIntensity = 2.0f;
        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        const CORE::CDataNode* environment = sidecar.FindChild( "environment" );
        ASSERT_TRUE( GUCEF_NULL != environment );
        const char* const added[] = { "lightingUnits", "fogDirectionalInscattering", "fogDirectionalExponent", "fogDirectionalStart", "fogSecondDensity", "fogSecondHeightFalloff", "fogSecondHeightOffset" };
        for ( UInt32 i=0; i<sizeof( added ) / sizeof( added[ 0 ] ); ++i )
            ASSERT_FALSE( environment->IsAttribute( added[ i ] ) || GUCEF_NULL != environment->FindChild( added[ i ] ) );
        ASSERT_TRUE( GUCEF_NULL == environment->FindChild( "look" ) && GUCEF_NULL == environment->FindChild( "sky" ) );
        ASSERT_TRUE( GUCEF_NULL == sidecar.FindChild( "decals" ) && GUCEF_NULL == sidecar.FindChild( "lookVolumes" ) );
        const CORE::CDataNode* summary = sidecar.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != summary && !summary->IsAttribute( "decals" ) && !summary->IsAttribute( "lookVolumes" ) );

        // the same scene read back gives the same text
        CAssetEnvironment back;
        CORE::CDataNode parsed;
        ASSERT_TRUE( ThroughJson( sidecar, parsed ) && CConversionSidecar::ReadEnvironment( parsed, back ) );
        CORE::CDataNode again( "environment", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode first( "environment", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( back.Serialize( again ) && scene.m_environment.Serialize( first ) );
        ASSERT_TRUE( CCanonicalJson::ToJson( first ) == CCanonicalJson::ToJson( again ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the sidecar lists the look volumes with their node names and removing nodes follows them" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        const UInt32 first = scene.AddNode( "VolumeA", 0 );
        scene.AddNode( "Other", 0 );
        const UInt32 third = scene.AddNode( "VolumeB", 0 );
        CAssetLookVolume a;
        a.node = (Int32) first;
        a.settings.exposureEv100 = 12.0f;
        a.settings.overrides = CAssetLookSettings::OVERRIDE_EXPOSURE;
        CAssetLookVolume b;
        b.node = (Int32) third;
        b.priority = 1.0f;
        b.settings.tonemapper = CAssetLookSettings::TONEMAPPER_NEUTRAL;
        b.settings.overrides = CAssetLookSettings::OVERRIDE_TONEMAP;
        scene.m_lookVolumes.push_back( a );
        scene.m_lookVolumes.push_back( b );

        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( ThroughJson( sidecar, parsed ) );
        const CORE::CDataNode* list = parsed.FindChild( "lookVolumes" );
        ASSERT_TRUE( GUCEF_NULL != list && "VolumeB" == list->GetFirstChild()->GetNext()->GetAttributeValueOrChildValueByName( "nodeName" ).AsString() );
        CAssetLookVolume::TLookVolumeVector volumes;
        ASSERT_TRUE( CConversionSidecar::ReadLookVolumes( parsed, volumes ) && 2 == volumes.size() );
        ASSERT_TRUE( (Int32) first == volumes[ 0 ].node && Near( 12.0f, volumes[ 0 ].settings.exposureEv100 ) );
        ASSERT_TRUE( (Int32) third == volumes[ 1 ].node && CAssetLookSettings::TONEMAPPER_NEUTRAL == volumes[ 1 ].settings.tonemapper && Near( 1.0f, volumes[ 1 ].priority ) );
        const CORE::CDataNode* summary = parsed.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != summary && 2 == summary->GetAttributeValueOrChildValueByName( "lookVolumes" ).AsUInt32( 0 ) );

        // the volume of a removed node goes, the other follows the node indices
        CAssetScene::TUInt32Set remove;
        remove.insert( first );
        ASSERT_TRUE( 1 == scene.RemoveNodes( remove ) );
        ASSERT_TRUE( 1 == scene.m_lookVolumes.size() && "VolumeB" == scene.m_nodes[ scene.m_lookVolumes[ 0 ].node ].name );
        CAssetScene::TUInt32Set removeEarlier;
        removeEarlier.insert( 1 );     // "Other"
        ASSERT_TRUE( 1 == scene.RemoveNodes( removeEarlier ) );
        ASSERT_TRUE( 1 == scene.m_lookVolumes.size() && "VolumeB" == scene.m_nodes[ scene.m_lookVolumes[ 0 ].node ].name && 1 == scene.m_lookVolumes[ 0 ].node );
        CAssetScene::TUInt32Set removeLast;
        removeLast.insert( 1 );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removeLast ) && scene.m_lookVolumes.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the textures of the grading tables and of the sky stay and follow the indices when unused textures go" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        for ( UInt32 i=0; i<4; ++i )
            scene.m_textures.push_back( CAssetTexture() );
        scene.m_environment.look.gradingLut = 1;
        scene.m_environment.skyTexture = 3;
        CAssetLookVolume volume;
        volume.node = 0;
        volume.settings.gradingLut = 2;
        scene.m_lookVolumes.push_back( volume );
        ASSERT_TRUE( 1 == scene.RemoveUnusedTextures() );    // texture 0 is used by nothing
        ASSERT_TRUE( 3 == scene.m_textures.size() && 0 == scene.m_environment.look.gradingLut && 2 == scene.m_environment.skyTexture && 1 == scene.m_lookVolumes[ 0 ].settings.gradingLut );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Look: the white balance model, the custom curve values, the volume falloff and the sky light cubemap survive Serialize and Deserialize and the defaults write nothing" )
    try
    {
        const CAssetLookSettings defaults;
        ASSERT_TRUE( CAssetLookSettings::WHITEBALANCE_UNREAL == defaults.whiteBalanceModel && 1.0f == defaults.customCurveGamma && 0.6f == defaults.blueCorrection && 1.0f == defaults.expandGamut && 1.0f == defaults.highlightsMax );
        ASSERT_TRUE( defaults.IsEmpty() );
        CAssetLookSettings look;
        look.whiteBalanceModel = CAssetLookSettings::WHITEBALANCE_UNITY;
        look.whiteTemperature = 20.0f;
        look.whiteTint = -10.0f;
        look.customCurveGamma = 1.4f;
        look.blueCorrection = 0.2f;
        look.expandGamut = 0.5f;
        look.highlightsMax = 0.9f;
        CORE::CDataNode node( "look", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( look.Serialize( node ) );
        CORE::CDataNode parsed;
        ASSERT_TRUE( ThroughJson( node, parsed ) );
        CAssetLookSettings back;
        ASSERT_TRUE( back.Deserialize( parsed ) );
        ASSERT_TRUE( CAssetLookSettings::WHITEBALANCE_UNITY == back.whiteBalanceModel && 20.0f == back.whiteTemperature && -10.0f == back.whiteTint );
        ASSERT_TRUE( 1.4f == back.customCurveGamma && 0.2f == back.blueCorrection && 0.5f == back.expandGamut && 0.9f == back.highlightsMax );

        CAssetLookVolume volume;
        ASSERT_TRUE( CAssetLookVolume::FALLOFF_LINEAR == volume.falloff );
        CORE::CDataNode volumeNode( "volume", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( volume.Serialize( volumeNode ) );
        ASSERT_TRUE( GUCEF_NULL == volumeNode.GetAttribute( "falloff" ) );
        volume.falloff = CAssetLookVolume::FALLOFF_QUADRATIC;
        CAssetLookVolume volumeBack;
        CORE::CDataNode quadraticNode( "volume", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( volume.Serialize( quadraticNode ) );
        ASSERT_TRUE( volumeBack.Deserialize( quadraticNode ) && CAssetLookVolume::FALLOFF_QUADRATIC == volumeBack.falloff );
        volume.falloff = CAssetLookVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE;
        CORE::CDataNode halvedNode( "volume", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( volume.Serialize( halvedNode ) );
        ASSERT_TRUE( volumeBack.Deserialize( halvedNode ) && CAssetLookVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE == volumeBack.falloff );

        CAssetSky sky;
        ASSERT_TRUE( sky.IsDefault() && -1 == sky.m_skyLightCubemap && 1.0f == sky.m_skyLightIntensity );
        sky.m_skyLightCubemap = 2;
        sky.m_skyLightCubemapAngle = 0.5f;
        sky.m_skyLightIntensity = 0.75f;
        sky.m_skyLightRecaptureAngle = 0.1f;
        sky.m_skyLightRecaptureInterval = 30.0f;
        CORE::CDataNode skyNode( "sky", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( sky.Serialize( skyNode ) );
        CAssetSky skyBack;
        ASSERT_TRUE( skyBack.Deserialize( skyNode ) );
        ASSERT_TRUE( 2 == skyBack.m_skyLightCubemap && 0.5f == skyBack.m_skyLightCubemapAngle && 0.75f == skyBack.m_skyLightIntensity && 0.1f == skyBack.m_skyLightRecaptureAngle && 30.0f == skyBack.m_skyLightRecaptureInterval );

        CAssetScene scene;
        scene.AddNode( "Root" );
        for ( UInt32 i=0; i<3; ++i )
            scene.m_textures.push_back( CAssetTexture() );
        scene.m_environment.sky.m_skyLightCubemap = 2;
        ASSERT_TRUE( 2 == scene.RemoveUnusedTextures() );
        ASSERT_TRUE( 1 == scene.m_textures.size() && 0 == scene.m_environment.sky.m_skyLightCubemap );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
