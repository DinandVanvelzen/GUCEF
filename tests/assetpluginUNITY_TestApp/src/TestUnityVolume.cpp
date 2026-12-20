/*
 *  assetpluginUNITY_TestApp: Tests of the Volume components of a Unity scene and the volume profiles they use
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

#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "assetpluginUNITY_CUnityImporter.h"
#include "assetpluginUNITY_CUnityYamlReader.h"
#include "assetpluginUNITY_CUnityPostProcessConverter.h"
#include "assetpluginUNITY_CUnityVolumeEnvironmentConverter.h"
#include "assetpluginUNITY_CUnityVolumeReader.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnityVolume.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNITY;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef CORE::CString TText;

const char* const GuidVolumesScene = "f3000000000000000000000000000001";
const char* const GuidHdriScene = "f3000000000000000000000000000002";
const char* const GuidPrefabScene = "f3000000000000000000000000000003";
const char* const GuidZonePrefab = "f3000000000000000000000000000004";
const char* const GuidGlobalProfile = "f3000000000000000000000000000011";
const char* const GuidLocalProfile = "f3000000000000000000000000000012";
const char* const GuidHdriProfile = "f3000000000000000000000000000013";
const char* const GuidSkyTexture = "f3000000000000000000000000000021";
const char* const PackagePath = "volumes/volumes.unitypackage";
const char* const YamlHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";
const char* const HdrpPrefix = "Unity.RenderPipelines.HighDefinition.Runtime::UnityEngine.Rendering.HighDefinition.";

/** A component of a volume profile: a MonoBehaviour document with the class in its editor class identifier and the parameter lines */
TText
Component( Int32 id, const char* name, const TText& parameters )
{
    return TText( "--- !u!114 &" ) + CORE::Int32ToString( id ) + "\nMonoBehaviour:\n  m_ObjectHideFlags: 3\n  m_GameObject: {fileID: 0}\n  m_Enabled: 1\n"
           "  m_Script: {fileID: 11500000, guid: f3000000000000000000000000000099, type: 3}\n  m_Name: " + name + "\n  m_EditorClassIdentifier: " + HdrpPrefix + name + "\n  active: 1\n" + parameters;
}

/** A parameter of a component: the override state and the value text, which is a scalar or an indented mapping */
TText
Param( const char* name, bool overridden, const TText& value )
{
    return TText( "  " ) + name + ":\n    m_OverrideState: " + ( overridden ? "1" : "0" ) + "\n    m_Value: " + value + "\n";
}

/** The profile asset: a VolumeProfile document whose components list refers to the documents that follow */
TText
Profile( const char* name, Int32 firstId, UInt32 count, const TText& componentDocuments )
{
    TText text = YamlHeader;
    text += TText( "--- !u!114 &11400000\nMonoBehaviour:\n  m_ObjectHideFlags: 0\n  m_Enabled: 1\n  m_Script: {fileID: 11500000, guid: d7fd9488000d3734a9e00ee676215985, type: 3}\n  m_Name: " ) + name + "\n  components:\n";
    for ( UInt32 i=0; i<count; ++i )
        text += TText( "  - {fileID: " ) + CORE::Int32ToString( firstId + (Int32) i ) + "}\n";
    return text + componentDocuments;
}

/** A GameObject with its Transform, a Volume component and a collider */
TText
VolumeObject( Int32 id, const char* name, const char* scale, bool isGlobal, const char* priority, const char* blend, const char* weight, const char* profileGuid, const TText& collider, const char* volumeGuid )
{
    const TText o = CORE::Int32ToString( id );
    TText text = TText( "--- !u!1 &" ) + o + "0\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: " + o + "1}\n  - component: {fileID: " + o + "2}\n";
    if ( !collider.IsNULLOrEmpty() )
        text += TText( "  - component: {fileID: " ) + o + "3}\n";
    text += TText( "  m_Layer: 0\n  m_Name: " ) + name + "\n  m_IsActive: 1\n";
    text += TText( "--- !u!4 &" ) + o + "1\nTransform:\n  m_GameObject: {fileID: " + o + "0}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
            "  m_LocalScale: " + scale + "\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    text += TText( "--- !u!114 &" ) + o + "2\nMonoBehaviour:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: " + o + "0}\n  m_Enabled: 1\n  m_Script: {fileID: 11500000, guid: " + volumeGuid + ", type: 3}\n"
            "  m_Name: \n  m_EditorClassIdentifier: Unity.RenderPipelines.Core.Runtime::UnityEngine.Rendering.Volume\n  m_IsGlobal: " + ( isGlobal ? "1" : "0" ) + "\n  priority: " + priority +
            "\n  blendDistance: " + blend + "\n  weight: " + weight + "\n  sharedProfile: {fileID: 11400000, guid: " + profileGuid + ", type: 2}\n";
    if ( !collider.IsNULLOrEmpty() )
        text += collider;
    return text;
}

TText
BoxCollider( Int32 id, const char* size, const char* centre )
{
    const TText o = CORE::Int32ToString( id );
    return TText( "--- !u!65 &" ) + o + "3\nBoxCollider:\n  m_GameObject: {fileID: " + o + "0}\n  m_Enabled: 1\n  m_IsTrigger: 1\n  m_Size: " + size + "\n  m_Center: " + centre + "\n";
}

TText
SphereCollider( Int32 id, const char* radius, const char* centre )
{
    const TText o = CORE::Int32ToString( id );
    return TText( "--- !u!135 &" ) + o + "3\nSphereCollider:\n  m_GameObject: {fileID: " + o + "0}\n  m_Enabled: 1\n  m_IsTrigger: 1\n  m_Radius: " + radius + "\n  m_Center: " + centre + "\n";
}

TText
CapsuleCollider( Int32 id, const char* radius, const char* height )
{
    const TText o = CORE::Int32ToString( id );
    return TText( "--- !u!136 &" ) + o + "3\nCapsuleCollider:\n  m_GameObject: {fileID: " + o + "0}\n  m_Enabled: 1\n  m_IsTrigger: 1\n  m_Radius: " + radius + "\n  m_Height: " + height + "\n  m_Direction: 1\n  m_Center: {x: 0, y: 0, z: 0}\n";
}

/** The profile of the global volume: the settings of the brief, plus the grading, bloom, vignette and the indirect lighting controller */
TText
GlobalProfile( void )
{
    TText c;
    c += Component( 100, "Exposure", Param( "mode", true, "0" ) + Param( "fixedExposure", true, "12" ) );
    c += Component( 101, "Tonemapping", Param( "mode", true, "2" ) );
    c += Component( 102, "ColorAdjustments", Param( "postExposure", true, "1" ) + Param( "contrast", true, "40" ) + Param( "saturation", true, "-20" ) +
                                           Param( "hueShift", false, "0" ) + Param( "colorFilter", true, "{r: 1, g: 1, b: 1, a: 1}" ) );
    c += Component( 103, "Fog", Param( "enabled", true, "1" ) + Param( "meanFreePath", true, "200" ) + Param( "baseHeight", true, "0" ) + Param( "maximumHeight", true, "100" ) +
                               Param( "color", true, "{r: 0.5, g: 0.5, b: 0.5, a: 1}" ) + Param( "maxFogDistance", true, "5000" ) );
    c += Component( 104, "VisualEnvironment", Param( "skyType", true, "3" ) + Param( "skyAmbientMode", true, "1" ) + Param( "cloudType", true, "2" ) );
    c += Component( 105, "GradientSky", Param( "top", true, "{r: 1, g: 1, b: 1, a: 1}" ) + Param( "middle", true, "{r: 0.5, g: 0.5, b: 0.5, a: 1}" ) + Param( "bottom", true, "{r: 0, g: 0, b: 0, a: 1}" ) +
                                        Param( "exposure", true, "1" ) );
    c += Component( 106, "VolumetricClouds", Param( "enable", true, "1" ) + Param( "cloudPreset", true, "2" ) + Param( "bottomAltitude", true, "2000" ) + Param( "altitudeRange", true, "3000" ) +
                                             Param( "densityMultiplier", true, "0.6" ) );
    c += Component( 107, "Bloom", Param( "intensity", true, "0.5" ) + Param( "threshold", true, "0.5" ) + Param( "scatter", true, "0.6" ) );
    c += Component( 108, "Vignette", Param( "intensity", true, "0.4" ) + Param( "smoothness", true, "0.3" ) );
    c += Component( 109, "WhiteBalance", Param( "temperature", true, "20" ) + Param( "tint", true, "-10" ) );
    c += Component( 110, "ShadowsMidtonesHighlights", Param( "shadows", true, "{x: 1, y: 1, z: 1, w: 0.5}" ) + Param( "midtones", true, "{x: 1, y: 1, z: 1, w: -0.5}" ) +
                                                       Param( "shadowsEnd", true, "0.25" ) + Param( "highlightsStart", true, "0.6" ) + Param( "highlightsEnd", true, "0.9" ) );
    c += Component( 111, "IndirectLightingController", Param( "indirectDiffuseLightingMultiplier", true, "0.5" ) );
    c += Component( 112, "FilmGrain", Param( "intensity", true, "0.3" ) );
    c += Component( 113, "SomeCustomEffect", Param( "strength", true, "1" ) );
    return Profile( "GlobalProfile", 100, 14, c );
}

/** The profile of the local volumes: a tonemapper and an exposure only */
TText
LocalProfile( void )
{
    TText c;
    c += Component( 200, "Tonemapping", Param( "mode", true, "1" ) );
    c += Component( 201, "Exposure", Param( "mode", true, "1" ) + Param( "limitMin", true, "2" ) + Param( "limitMax", true, "9" ) + Param( "compensation", true, "0.5" ) );
    c += Component( 202, "Fog", Param( "enabled", true, "1" ) + Param( "meanFreePath", true, "50" ) );
    return Profile( "LocalProfile", 200, 3, c );
}

/** The profile of the HDRI sky scene */
TText
HdriProfile( void )
{
    TText c;
    c += Component( 300, "VisualEnvironment", Param( "skyType", true, "1" ) );
    c += Component( 301, "HDRISky", TText( "  hdriSky:\n    m_OverrideState: 1\n    m_Value: {fileID: 8900000, guid: " ) + GuidSkyTexture + ", type: 3}\n" + Param( "exposure", true, "1" ) + Param( "rotation", true, "90" ) );
    return Profile( "HdriProfile", 300, 2, c );
}

TText
VolumesSceneText( void )
{
    TText text = YamlHeader;
    text += VolumeObject( 5, "Global", "{x: 1, y: 1, z: 1}", true, "0", "0", "1", GuidGlobalProfile, "", "172515602e62fb746b5d573b38a5fe58" );
    text += VolumeObject( 6, "Room", "{x: 1, y: 1, z: 1}", false, "1", "2", "0.8", GuidLocalProfile, BoxCollider( 6, "{x: 10, y: 4, z: 10}", "{x: 0, y: 0, z: 0}" ), "172515602e62fb746b5d573b38a5fe58" );
    text += VolumeObject( 7, "Dome", "{x: 2, y: 2, z: 2}", false, "3", "1.5", "1", GuidLocalProfile, SphereCollider( 7, "3", "{x: 0, y: 1, z: 0}" ), "172515602e62fb746b5d573b38a5fe58" );
    text += VolumeObject( 8, "NoShape", "{x: 1, y: 1, z: 1}", false, "0", "1", "1", GuidLocalProfile, "", "172515602e62fb746b5d573b38a5fe58" );
    text += VolumeObject( 10, "Pill", "{x: 1, y: 1, z: 1}", false, "0", "1", "1", GuidLocalProfile, CapsuleCollider( 10, "1", "4" ), "172515602e62fb746b5d573b38a5fe58" );
    text += VolumeObject( 9, "Legacy", "{x: 1, y: 1, z: 1}", false, "2", "4", "1", GuidLocalProfile, BoxCollider( 9, "{x: 2, y: 2, z: 2}", "{x: 0, y: 0, z: 0}" ), "8b9a305e18de0c04dbd257a21cd47087" );
    return text;
}

TText
HdriSceneText( void )
{
    TText text = YamlHeader;
    text += VolumeObject( 5, "Global", "{x: 1, y: 1, z: 1}", true, "0", "0", "1", GuidHdriProfile, "", "172515602e62fb746b5d573b38a5fe58" );
    return text;
}

/** A prefab with a local volume (a box of 6 x 3 x 6, weight 1, no blend distance) on its root */
TText
ZonePrefabText( void )
{
    TText text = YamlHeader;
    text += VolumeObject( 6, "Zone", "{x: 1, y: 1, z: 1}", false, "0", "0", "1", GuidLocalProfile, BoxCollider( 6, "{x: 6, y: 3, z: 6}", "{x: 0, y: 0, z: 0}" ), "172515602e62fb746b5d573b38a5fe58" );
    return text;
}

/** An instance of the zone prefab: the name and position of its root and the properties of its Volume component, as the editor writes the overrides */
TText
ZoneInstance( UInt32 id, const char* name, const char* positionX, const TText& volumeOverrides )
{
    const TText target = TText( ", guid: " ) + GuidZonePrefab + ", type: 3}";
    TText text = TText( "--- !u!1001 &" ) + CORE::UInt32ToString( id ) + "\nPrefabInstance:\n  m_ObjectHideFlags: 0\n  serializedVersion: 2\n  m_Modification:\n"
                 "    m_TransformParent: {fileID: 0}\n    m_Modifications:\n"
                 "    - target: {fileID: 60" + target + "\n      propertyPath: m_Name\n      value: " + name + "\n      objectReference: {fileID: 0}\n"
                 "    - target: {fileID: 61" + target + "\n      propertyPath: m_LocalPosition.x\n      value: " + positionX + "\n      objectReference: {fileID: 0}\n";
    text += volumeOverrides;
    return text + "    m_RemovedComponents: []\n  m_SourcePrefab: {fileID: 100100000" + target + "\n";
}

/** The override of a property of the Volume component of the zone prefab */
TText
VolumeOverride( const char* propertyPath, const char* value )
{
    return TText( "    - target: {fileID: 62, guid: " ) + GuidZonePrefab + ", type: 3}\n      propertyPath: " + propertyPath + "\n      value: " + value + "\n      objectReference: {fileID: 0}\n";
}

TText
PrefabSceneText( void )
{
    TText text = YamlHeader;
    text += ZoneInstance( 9000, "ZoneA", "100", VolumeOverride( "weight", "0.5" ) + VolumeOverride( "priority", "4" ) + VolumeOverride( "blendDistance", "2" ) );
    text += ZoneInstance( 9001, "ZoneB", "-100", "" );
    return text;
}

bool
WriteVolumePackage( void )
{
    CTestUnityProject project;
    const TText assetMeta = "NativeFormatImporter:\n  mainObjectFileID: 11400000\n  userData: \n";
    project.AddFolder( "Assets", "f3000000000000000000000000000100" );
    project.AddText( "Assets/Scenes/Volumes.unity", GuidVolumesScene, VolumesSceneText(), MakeMeta( GuidVolumesScene, "DefaultImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Scenes/Hdri.unity", GuidHdriScene, HdriSceneText(), MakeMeta( GuidHdriScene, "DefaultImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Scenes/Prefabs.unity", GuidPrefabScene, PrefabSceneText(), MakeMeta( GuidPrefabScene, "DefaultImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Prefabs/Zone.prefab", GuidZonePrefab, ZonePrefabText(), MakeMeta( GuidZonePrefab, "PrefabImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Profiles/GlobalProfile.asset", GuidGlobalProfile, GlobalProfile(), MakeMeta( GuidGlobalProfile, assetMeta ) );
    project.AddText( "Assets/Profiles/LocalProfile.asset", GuidLocalProfile, LocalProfile(), MakeMeta( GuidLocalProfile, assetMeta ) );
    project.AddText( "Assets/Profiles/HdriProfile.asset", GuidHdriProfile, HdriProfile(), MakeMeta( GuidHdriProfile, assetMeta ) );
    project.AddText( "Assets/Sky/Sky.hdr", GuidSkyTexture, "#?RADIANCE\n", MakeMeta( GuidSkyTexture, "TextureImporter:\n  userData: \n" ) );
    return project.WritePackage( WorkDiskPath( PackagePath ) );
}

bool
ImportScene( CAssetPackContext& context, CUnityImporter& importer, const CORE::CString& assetPath, CAssetScene& scene, CConversionReport& report )
{
    scene = CAssetScene();
    scene.name = CVfsPaths::StemOf( assetPath );
    CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
    importer.GetDefaultSettings( settings );
    scene.settings = settings;
    report.Clear();
    report.SelectAsset( assetPath );
    return importer.Import( context.ToVfsPath( assetPath ), context, scene, report );
}

/** The body of the first document of the text */
bool
ParseBody( const TText& documents, CUnityYamlFile& file, const CORE::CDataNode*& body )
{
    CORE::CString problem;
    if ( !CUnityYamlReader::Parse( TText( YamlHeader ) + documents, file, problem ) )
        return false;
    const CUnityYamlDocument* document = file.FindFirstOfClass( 114 );
    if ( GUCEF_NULL == document )
        return false;
    body = &document->body;
    return true;
}

bool
IsClose( Float32 a, Float32 b )
{
    return fabsf( a - b ) < 1e-4f;
}

/** Converts the component text into a fresh look */
bool
ConvertText( const char* name, const TText& parameters, CAssetLookSettings& look, CORE::CString::StringVector& notes )
{
    CUnityYamlFile file;
    const CORE::CDataNode* body = GUCEF_NULL;
    if ( !ParseBody( Component( 1, name, parameters ), file, body ) )
        return false;
    return CUnityPostProcessConverter::Convert( CUnityPostProcessConverter::GetComponentName( *body ), *body, look, notes );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityVolumeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.Volume" );

    GUCEF_TESTFW_TESTCASE( "Volume: the exposure modes, the limits, the compensation, the metering and the adaptation of the HDRP exposure" )
    try
    {
        CAssetLookSettings look;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( ConvertText( "Exposure", Param( "mode", true, "0" ) + Param( "fixedExposure", true, "12" ) + Param( "compensation", true, "-1" ), look, notes ) );
        ASSERT_TRUE( 0 != ( look.overrides & CAssetLookSettings::OVERRIDE_EXPOSURE ) && CAssetLookSettings::EXPOSUREMODE_FIXED == look.exposureMode );
        ASSERT_TRUE( IsClose( 12.0f, look.exposureEv100 ) && IsClose( -1.0f, look.exposureCompensation ) );

        CAssetLookSettings automatic;
        ASSERT_TRUE( ConvertText( "Exposure", Param( "mode", true, "4" ) + Param( "limitMin", true, "-2" ) + Param( "limitMax", true, "10" ) + Param( "meteringMode", true, "0" ) +
                                              Param( "adaptationMode", true, "0" ) + Param( "histogramPercentages", true, "{x: 20, y: 80}" ), automatic, notes ) );
        ASSERT_TRUE( CAssetLookSettings::EXPOSUREMODE_AUTO_HISTOGRAM == automatic.exposureMode && IsClose( -2.0f, automatic.exposureMinEv100 ) && IsClose( 10.0f, automatic.exposureMaxEv100 ) );
        ASSERT_FALSE( automatic.centreWeighted );
        ASSERT_TRUE( IsClose( 0.0f, automatic.adaptationSpeedUp ) && IsClose( 0.0f, automatic.adaptationSpeedDown ) );
        ASSERT_TRUE( IsClose( 20.0f, automatic.histogramLowPercent ) && IsClose( 80.0f, automatic.histogramHighPercent ) );

        CAssetLookSettings progressive;
        ASSERT_TRUE( ConvertText( "Exposure", Param( "mode", true, "1" ) + Param( "adaptationMode", true, "1" ) + Param( "adaptationSpeedDarkToLight", true, "5" ) +
                                              Param( "adaptationSpeedLightToDark", true, "2" ) + Param( "meteringMode", true, "2" ), progressive, notes ) );
        ASSERT_TRUE( CAssetLookSettings::EXPOSUREMODE_AUTO_AVERAGE == progressive.exposureMode && progressive.centreWeighted );
        ASSERT_TRUE( IsClose( 5.0f, progressive.adaptationSpeedUp ) && IsClose( 2.0f, progressive.adaptationSpeedDown ) );

        // the physical camera mode needs data of a camera: reported, with the automatic mode in its place; nothing overridden: nothing set
        notes.clear();
        CAssetLookSettings camera;
        ASSERT_TRUE( ConvertText( "Exposure", Param( "mode", true, "2" ), camera, notes ) );
        ASSERT_TRUE( CAssetLookSettings::EXPOSUREMODE_AUTO_AVERAGE == camera.exposureMode && !notes.empty() );
        CAssetLookSettings none;
        ASSERT_TRUE( ConvertText( "Exposure", Param( "mode", false, "0" ), none, notes ) );
        ASSERT_TRUE( none.IsEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Volume: the tonemapping modes, the custom curve slots and the grading components with the Unity white balance model" )
    try
    {
        CORE::CString::StringVector notes;
        CAssetLookSettings aces;
        ASSERT_TRUE( ConvertText( "Tonemapping", Param( "mode", true, "2" ), aces, notes ) );
        ASSERT_TRUE( 0 != ( aces.overrides & CAssetLookSettings::OVERRIDE_TONEMAP ) && CAssetLookSettings::TONEMAPPER_ACES == aces.tonemapper );
        CAssetLookSettings neutral;
        ASSERT_TRUE( ConvertText( "Tonemapping", Param( "mode", true, "1" ), neutral, notes ) );
        ASSERT_TRUE( CAssetLookSettings::TONEMAPPER_NEUTRAL == neutral.tonemapper );

        CAssetLookSettings custom;
        ASSERT_TRUE( ConvertText( "Tonemapping", Param( "mode", true, "3" ) + Param( "toeStrength", true, "0.3" ) + Param( "toeLength", true, "0.4" ) + Param( "shoulderStrength", true, "0.7" ) +
                                                 Param( "shoulderLength", true, "2.5" ) + Param( "shoulderAngle", true, "0.2" ) + Param( "gamma", true, "1.4" ), custom, notes ) );
        ASSERT_TRUE( CAssetLookSettings::TONEMAPPER_CUSTOM == custom.tonemapper );
        ASSERT_TRUE( IsClose( 0.3f, custom.filmToe ) && IsClose( 0.4f, custom.filmSlope ) && IsClose( 0.7f, custom.filmShoulder ) );
        ASSERT_TRUE( IsClose( 2.5f, custom.filmBlackClip ) && IsClose( 0.2f, custom.filmWhiteClip ) && IsClose( 1.4f, custom.customCurveGamma ) );

        CAssetLookSettings external;
        ASSERT_TRUE( ConvertText( "Tonemapping", Param( "mode", true, "4" ), external, notes ) );
        ASSERT_TRUE( CAssetLookSettings::TONEMAPPER_NONE == external.tonemapper && 1 == external.notConverted.GetAttributeValue( "TonemappingExternal" ).AsInt32() );

        CAssetLookSettings adjust;
        ASSERT_TRUE( ConvertText( "ColorAdjustments", Param( "postExposure", true, "1.5" ) + Param( "contrast", true, "40" ) + Param( "saturation", true, "-50" ) + Param( "hueShift", true, "30" ) +
                                                      Param( "colorFilter", true, "{r: 1, g: 0.5, b: 0.25, a: 1}" ), adjust, notes ) );
        ASSERT_TRUE( CAssetLookSettings::WHITEBALANCE_UNITY == adjust.whiteBalanceModel && IsClose( 0.0f, adjust.whiteTemperature ) && 0 != ( adjust.overrides & CAssetLookSettings::OVERRIDE_GRADING ) );
        ASSERT_TRUE( IsClose( 1.4f, adjust.contrast[ 3 ] ) && IsClose( 0.5f, adjust.saturation[ 3 ] ) && IsClose( 1.0f, adjust.contrast[ 0 ] ) && IsClose( 30.0f, adjust.hueShift ) );
        ASSERT_TRUE( IsClose( 1.5f, adjust.exposureCompensation ) && 0 != ( adjust.overrides & CAssetLookSettings::OVERRIDE_EXPOSURE ) );
        ASSERT_TRUE( IsClose( 1.0f, adjust.colourFilter[ 0 ] ) && adjust.colourFilter[ 1 ] > 0.2f && adjust.colourFilter[ 1 ] < 0.25f && adjust.colourFilter[ 2 ] < adjust.colourFilter[ 1 ] );

        CAssetLookSettings balance;
        ASSERT_TRUE( ConvertText( "WhiteBalance", Param( "temperature", true, "20" ) + Param( "tint", true, "-10" ), balance, notes ) );
        ASSERT_TRUE( CAssetLookSettings::WHITEBALANCE_UNITY == balance.whiteBalanceModel && IsClose( 20.0f, balance.whiteTemperature ) && IsClose( -10.0f, balance.whiteTint ) );

        // the vectors of shadows, midtones and highlights: the colour plus the weight (four times a positive one) in every channel, never below 0
        CAssetLookSettings ranges;
        ASSERT_TRUE( ConvertText( "ShadowsMidtonesHighlights", Param( "shadows", true, "{x: 1, y: 1, z: 1, w: 0.5}" ) + Param( "midtones", true, "{x: 0.2, y: 1, z: 1, w: -0.5}" ) +
                                                              Param( "shadowsEnd", true, "0.25" ) + Param( "highlightsStart", true, "0.6" ) + Param( "highlightsEnd", true, "0.9" ) +
                                                              Param( "shadowsStart", true, "0.1" ), ranges, notes ) );
        const UInt32 gain = CAssetLookSettings::RANGEVALUE_GAIN;
        ASSERT_TRUE( IsClose( 3.0f, ranges.shadows[ gain ][ 0 ] ) && IsClose( 1.0f, ranges.shadows[ gain ][ 3 ] ) );
        ASSERT_TRUE( IsClose( 0.0f, ranges.midtones[ gain ][ 0 ] ) && IsClose( 0.5f, ranges.midtones[ gain ][ 1 ] ) );
        ASSERT_TRUE( IsClose( 0.25f, ranges.shadowsMax ) && IsClose( 0.6f, ranges.highlightsMin ) && IsClose( 0.9f, ranges.highlightsMax ) );
        ASSERT_TRUE( 0 != ranges.notConverted.GetAttribute( "shadowsStart" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Volume: bloom, vignette, the indirect lighting controller, Post Processing v2 parameters and the components nothing applies" )
    try
    {
        CORE::CString::StringVector notes;
        CAssetLookSettings bloom;
        ASSERT_TRUE( ConvertText( "Bloom", Param( "intensity", true, "0.5" ) + Param( "threshold", true, "0.5" ) + Param( "scatter", true, "0.6" ) + Param( "tint", true, "{r: 1, g: 1, b: 1, a: 1}" ), bloom, notes ) );
        ASSERT_TRUE( 0 != ( bloom.overrides & CAssetLookSettings::OVERRIDE_BLOOM ) && IsClose( 0.5f, bloom.bloomIntensity ) && IsClose( 0.6f, bloom.bloomScatter ) );
        ASSERT_TRUE( bloom.bloomThreshold > 0.2f && bloom.bloomThreshold < 0.25f );    // 0.5 in gamma space is 0.214 in linear space

        CAssetLookSettings vignette;
        ASSERT_TRUE( ConvertText( "Vignette", Param( "intensity", true, "0.4" ) + Param( "smoothness", true, "0.3" ) + Param( "color", true, "{r: 0, g: 0, b: 0, a: 1}" ) + Param( "roundness", true, "0.5" ), vignette, notes ) );
        ASSERT_TRUE( 0 != ( vignette.overrides & CAssetLookSettings::OVERRIDE_VIGNETTE ) && IsClose( 0.4f, vignette.vignetteIntensity ) && IsClose( 0.3f, vignette.vignetteSmoothness ) );
        ASSERT_TRUE( !notes.empty() );

        CAssetLookSettings indirect;
        ASSERT_TRUE( ConvertText( "IndirectLightingController", Param( "indirectDiffuseLightingMultiplier", true, "0.5" ), indirect, notes ) );
        ASSERT_TRUE( 0 != ( indirect.overrides & CAssetLookSettings::OVERRIDE_INDIRECT ) && IsClose( 0.5f, indirect.indirectDiffuseIntensity ) );

        // a component that is switched off or overrides nothing sets nothing; a component nothing applies is listed by name
        CAssetLookSettings off;
        CUnityYamlFile file;
        const CORE::CDataNode* body = GUCEF_NULL;
        ASSERT_TRUE( ParseBody( TText( Component( 1, "Bloom", Param( "intensity", true, "1" ) ) ).ReplaceSubstr( "active: 1", "active: 0" ), file, body ) );
        ASSERT_FALSE( CUnityPostProcessConverter::Convert( "Bloom", *body, off, notes ) );
        ASSERT_TRUE( off.IsEmpty() );
        CAssetLookSettings grain;
        ASSERT_TRUE( ConvertText( "FilmGrain", Param( "intensity", true, "0.3" ), grain, notes ) );
        ASSERT_TRUE( grain.overrides == 0 && 0 != grain.notConverted.GetAttribute( "FilmGrain" ) );
        CAssetLookSettings untouched;
        ASSERT_TRUE( ConvertText( "FilmGrain", Param( "intensity", false, "0.3" ), untouched, notes ) );
        ASSERT_TRUE( untouched.IsEmpty() );

        // Post Processing v2 names its parameters overrideState and value, and puts the grading in ColorGrading
        CUnityYamlFile v2File;
        ASSERT_TRUE( ParseBody( "--- !u!114 &1\nMonoBehaviour:\n  m_Name: ColorGrading\n  m_EditorClassIdentifier: Unity.Postprocessing.Runtime::UnityEngine.Rendering.PostProcessing.ColorGrading\n  enabled:\n    overrideState: 1\n    value: 1\n"
                                "  tonemapper:\n    overrideState: 1\n    value: 2\n  temperature:\n    overrideState: 1\n    value: 15\n  contrast:\n    overrideState: 1\n    value: -30\n", v2File, body ) );
        ASSERT_TRUE( CUnityPostProcessConverter::PIPELINE_POSTPROCESSING_V2 == CUnityPostProcessConverter::GetPipeline( *body ) );
        CAssetLookSettings v2;
        ASSERT_TRUE( CUnityPostProcessConverter::Convert( CUnityPostProcessConverter::GetComponentName( *body ), *body, v2, notes ) );
        ASSERT_TRUE( CAssetLookSettings::TONEMAPPER_ACES == v2.tonemapper && IsClose( 15.0f, v2.whiteTemperature ) && IsClose( 0.7f, v2.contrast[ 3 ] ) );

        // the group of a higher volume replaces the group below it, the other groups stay
        CAssetLookSettings lower;
        CAssetLookSettings higher;
        lower.overrides = CAssetLookSettings::OVERRIDE_TONEMAP | CAssetLookSettings::OVERRIDE_BLOOM;
        lower.tonemapper = CAssetLookSettings::TONEMAPPER_NEUTRAL;
        lower.bloomIntensity = 0.2f;
        higher.overrides = CAssetLookSettings::OVERRIDE_TONEMAP;
        higher.tonemapper = CAssetLookSettings::TONEMAPPER_ACES;
        higher.bloomIntensity = 0.9f;
        CUnityPostProcessConverter::MergeGroups( higher, lower );
        ASSERT_TRUE( CAssetLookSettings::TONEMAPPER_ACES == lower.tonemapper && IsClose( 0.2f, lower.bloomIntensity ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Volume: the fog, the gradient, HDRI and physically based skies and the volumetric clouds of the environment components" )
    try
    {
        CAssetPackContext context;
        CAssetScene scene;
        CConversionReport report;
        report.Clear();
        CUnityProject project( context, scene, report, "Assets/Scenes/Env.unity" );
        CUnityVolumeEnvironmentConverter converter( project );

        CUnityYamlFile fogFile;
        CUnityYamlFile skyFile;
        CUnityYamlFile cloudFile;
        CUnityYamlFile visualFile;
        const CORE::CDataNode* fog = GUCEF_NULL;
        const CORE::CDataNode* sky = GUCEF_NULL;
        const CORE::CDataNode* clouds = GUCEF_NULL;
        const CORE::CDataNode* visual = GUCEF_NULL;
        ASSERT_TRUE( ParseBody( Component( 1, "Fog", Param( "enabled", true, "1" ) + Param( "meanFreePath", true, "200" ) + Param( "baseHeight", true, "10" ) + Param( "maximumHeight", true, "110" ) +
                                                     Param( "color", true, "{r: 0.5, g: 0.5, b: 0.5, a: 1}" ) ), fogFile, fog ) );
        ASSERT_TRUE( ParseBody( Component( 2, "PhysicallyBasedSky", Param( "planetaryRadius", true, "6000000" ) + Param( "airMaximumAltitude", true, "9000" ) + Param( "aerosolMaximumAltitude", true, "1500" ) +
                                                                      Param( "aerosolAnisotropy", true, "0.7" ) + Param( "ozoneMinimumAltitude", true, "20000" ) + Param( "ozoneLayerWidth", true, "20000" ) ), skyFile, sky ) );
        ASSERT_TRUE( ParseBody( Component( 3, "VolumetricClouds", Param( "enable", true, "1" ) + Param( "cloudPreset", true, "3" ) + Param( "bottomAltitude", true, "2000" ) + Param( "altitudeRange", true, "3000" ) +
                                                                  Param( "densityMultiplier", true, "0.6" ) + Param( "shadows", true, "0" ) ), cloudFile, clouds ) );
        ASSERT_TRUE( ParseBody( Component( 4, "VisualEnvironment", Param( "skyType", true, "4" ) + Param( "cloudType", true, "2" ) ), visualFile, visual ) );

        CUnityVolumeEnvironmentConverter::TComponentVector components;
        components.push_back( CUnityVolumeEnvironmentConverter::TComponent( "Fog", fog ) );
        components.push_back( CUnityVolumeEnvironmentConverter::TComponent( "PhysicallyBasedSky", sky ) );
        components.push_back( CUnityVolumeEnvironmentConverter::TComponent( "VolumetricClouds", clouds ) );
        components.push_back( CUnityVolumeEnvironmentConverter::TComponent( "VisualEnvironment", visual ) );
        CAssetEnvironment environment;
        ASSERT_TRUE( converter.Convert( components, "profile", environment ) );
        ASSERT_TRUE( CAssetEnvironment::FOGMODE_EXP == environment.fogMode && IsClose( 0.005f, environment.fogDensity ) && IsClose( 10.0f, environment.fogHeight ) );
        ASSERT_TRUE( IsClose( 6.907755f / 100.0f, environment.fogHeightFalloff ) );
        ASSERT_TRUE( environment.fogColour[ 0 ] > 0.2f && environment.fogColour[ 0 ] < 0.23f );    // 0.5 as the colour picker shows it
        ASSERT_TRUE( "atmosphere" == environment.skyKind && IsClose( 6000000.0f, environment.sky.groundSphereRadius ) && IsClose( 9000.0f, environment.sky.rayleighScaleHeight ) );
        ASSERT_TRUE( IsClose( 1500.0f, environment.sky.mieScaleHeight ) && IsClose( 0.7f, environment.sky.mieAnisotropy ) );
        ASSERT_TRUE( IsClose( 30000.0f, environment.sky.ozoneTipAltitude ) && IsClose( 10000.0f, environment.sky.ozoneWidth ) );
        ASSERT_TRUE( CAssetCloudLayer::CLOUDS_VOLUMETRIC == environment.sky.clouds.kind && IsClose( 2000.0f, environment.sky.clouds.bottomAltitude ) && IsClose( 3000.0f, environment.sky.clouds.thickness ) );
        ASSERT_TRUE( IsClose( 0.9f, environment.sky.clouds.coverage ) && IsClose( 0.6f, environment.sky.clouds.density ) && !environment.sky.clouds.castsShadows );

        // a sky component that the visual environment does not select is not applied; a fog that is not enabled sets nothing
        CAssetEnvironment unselected;
        CUnityVolumeEnvironmentConverter::TComponentVector onlySky;
        onlySky.push_back( CUnityVolumeEnvironmentConverter::TComponent( "PhysicallyBasedSky", sky ) );
        ASSERT_FALSE( converter.Convert( onlySky, "profile", unselected ) );
        ASSERT_TRUE( unselected.skyKind.IsNULLOrEmpty() );
        CUnityYamlFile offFile;
        const CORE::CDataNode* off = GUCEF_NULL;
        ASSERT_TRUE( ParseBody( Component( 5, "Fog", Param( "enabled", false, "1" ) + Param( "meanFreePath", true, "10" ) ), offFile, off ) );
        CUnityVolumeEnvironmentConverter::TComponentVector offComponents;
        offComponents.push_back( CUnityVolumeEnvironmentConverter::TComponent( "Fog", off ) );
        CAssetEnvironment foggy;
        ASSERT_FALSE( converter.Convert( offComponents, "profile", foggy ) );
        ASSERT_TRUE( CAssetEnvironment::FOGMODE_NONE == foggy.fogMode );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    const bool written = WriteVolumePackage();

    GUCEF_TESTFW_TESTCASE( "Volume: a scene with a global volume sets the look, the fog and the gradient sky; local volumes become look volumes with the falloff of their package" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        CAssetPackManifest manifest;
        manifest.id = "volumescene";
        manifest.source = CORE::CString( "/work/" ) + PackagePath;
        manifest.importer = "unity";
        manifest.intermediate = "/work/volumes/intermediate";
        ASSERT_TRUE( context.Open( manifest ) && importer.IndexPack( context ) );

        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Volumes.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );

        // the global volume: fixed exposure 12, ACES, post exposure 1 as compensation, contrast 40, the fog, the gradient sky
        const CAssetLookSettings& look = scene.environment.look;
        ASSERT_TRUE( CAssetLookSettings::EXPOSUREMODE_FIXED == look.exposureMode && IsClose( 12.0f, look.exposureEv100 ) && IsClose( 1.0f, look.exposureCompensation ) );
        ASSERT_TRUE( CAssetLookSettings::TONEMAPPER_ACES == look.tonemapper && IsClose( 1.4f, look.contrast[ 3 ] ) && IsClose( 0.8f, look.saturation[ 3 ] ) );
        ASSERT_TRUE( CAssetLookSettings::WHITEBALANCE_UNITY == look.whiteBalanceModel && IsClose( 20.0f, look.whiteTemperature ) );
        ASSERT_TRUE( IsClose( 0.5f, look.bloomIntensity ) && IsClose( 0.4f, look.vignetteIntensity ) && IsClose( 0.5f, look.indirectDiffuseIntensity ) );
        const UInt32 groups = CAssetLookSettings::OVERRIDE_EXPOSURE | CAssetLookSettings::OVERRIDE_GRADING | CAssetLookSettings::OVERRIDE_TONEMAP | CAssetLookSettings::OVERRIDE_BLOOM |
                              CAssetLookSettings::OVERRIDE_VIGNETTE | CAssetLookSettings::OVERRIDE_INDIRECT;
        ASSERT_TRUE( groups == look.overrides );
        ASSERT_TRUE( 0 != look.notConverted.GetAttribute( "FilmGrain" ) );
        ASSERT_TRUE( CAssetEnvironment::FOGMODE_EXP == scene.environment.fogMode && IsClose( 0.005f, scene.environment.fogDensity ) && IsClose( 0.0f, scene.environment.fogHeight ) );
        ASSERT_TRUE( "gradient" == scene.environment.skyKind && IsClose( 1.0f, scene.environment.sky.zenithColour[ 0 ] ) && IsClose( 0.0f, scene.environment.sky.groundColour[ 0 ] ) );
        ASSERT_TRUE( scene.environment.sky.horizonColour[ 0 ] > 0.2f && scene.environment.sky.horizonColour[ 0 ] < 0.23f && scene.environment.sky.ambientFromSky );
        ASSERT_TRUE( IsClose( 2.0f, scene.environment.sky.textureIntensity ) && CAssetCloudLayer::CLOUDS_VOLUMETRIC == scene.environment.sky.clouds.kind );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_APPROXIMATION, "SomeCustomEffect" ) );

        // the local volumes: Room (box 10 x 4 x 10, blend 2, weight 0.8), Dome (sphere of radius 3 on a node of scale 2 with a centre: a child node), Legacy (Post Processing v2)
        ASSERT_TRUE( 3 == scene.lookVolumes.size() );
        const CAssetLookVolume* room = GUCEF_NULL;
        const CAssetLookVolume* dome = GUCEF_NULL;
        const CAssetLookVolume* legacy = GUCEF_NULL;
        for ( size_t v=0; v<scene.lookVolumes.size(); ++v )
        {
            const CAssetNode& node = scene.nodes[ scene.lookVolumes[ v ].node ];
            if ( "Room" == node.name ) room = &scene.lookVolumes[ v ];
            else if ( "Dome.volume" == node.name ) dome = &scene.lookVolumes[ v ];
            else if ( "Legacy" == node.name ) legacy = &scene.lookVolumes[ v ];
        }
        ASSERT_TRUE( GUCEF_NULL != room && GUCEF_NULL != dome && GUCEF_NULL != legacy );
        ASSERT_TRUE( CAssetLookVolume::SHAPE_BOX == room->shape && IsClose( 10.0f, room->extents[ 0 ] ) && IsClose( 4.0f, room->extents[ 1 ] ) && IsClose( 10.0f, room->extents[ 2 ] ) );
        ASSERT_TRUE( IsClose( 2.0f, room->blendDistance ) && IsClose( 1.0f, room->priority ) && IsClose( 0.8f, room->weight ) && CAssetLookVolume::FALLOFF_QUADRATIC == room->falloff );
        ASSERT_TRUE( CAssetLookSettings::TONEMAPPER_NEUTRAL == room->settings.tonemapper && IsClose( 0.5f, room->settings.exposureCompensation ) && CAssetLookSettings::EXPOSUREMODE_AUTO_AVERAGE == room->settings.exposureMode );
        ASSERT_TRUE( IsClose( 2.0f, room->settings.exposureMinEv100 ) && IsClose( 9.0f, room->settings.exposureMaxEv100 ) );
        ASSERT_TRUE( CAssetLookVolume::SHAPE_SPHERE == dome->shape && IsClose( 12.0f, dome->extents[ 0 ] ) && IsClose( 3.0f, dome->priority ) && CAssetLookVolume::FALLOFF_QUADRATIC == dome->falloff );
        const CAssetNode& domeNode = scene.nodes[ dome->node ];
        ASSERT_TRUE( domeNode.parent >= 0 && "Dome" == scene.nodes[ domeNode.parent ].name && IsClose( 1.0f, domeNode.transform.position.y ) );
        ASSERT_TRUE( CAssetLookVolume::FALLOFF_QUADRATIC_HALVED_DISTANCE == legacy->falloff && IsClose( 2.0f, legacy->extents[ 0 ] ) );
        // the fog of the local profile has no place in a look volume; the volume without a collider is left out
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_APPROXIMATION, "cannot override the fog" ) );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_WARNING, "has no collider" ) );
        // a capsule collider gives a volume its extent in Unity; the look volume has the shapes box and sphere only: left out by name
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_SKIPPED, "capsule collider as its extent" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Volume: a global volume with an HDRI sky adds the cubemap as the sky texture with its rotation and intensity" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        CAssetPackManifest manifest;
        manifest.id = "volumehdri";
        manifest.source = CORE::CString( "/work/" ) + PackagePath;
        manifest.importer = "unity";
        manifest.intermediate = "/work/volumes/intermediate";
        ASSERT_TRUE( context.Open( manifest ) && importer.IndexPack( context ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Hdri.unity", scene, report ) );
        ASSERT_TRUE( "equirect" == scene.environment.skyKind && scene.environment.skyTexture >= 0 && (size_t) scene.environment.skyTexture < scene.textures.size() );
        ASSERT_TRUE( TEXTUREUSAGE_HDR == scene.textures[ scene.environment.skyTexture ].usage && 1 == scene.textures[ scene.environment.skyTexture ].sources.size() );
        ASSERT_TRUE( IsClose( 1.5707964f, scene.environment.sky.textureRotation ) && IsClose( 2.0f, scene.environment.sky.textureIntensity ) );
        // the profile sets no look: the scene is HDRP, so the default exposure of HDRP (fixed, EV100 0) is the only look, in physical units
        ASSERT_TRUE( scene.lookVolumes.empty() && CAssetLookSettings::OVERRIDE_EXPOSURE == scene.environment.look.overrides );
        ASSERT_TRUE( CAssetLookSettings::EXPOSUREMODE_FIXED == scene.environment.look.exposureMode && IsClose( 0.0f, scene.environment.look.exposureEv100 ) );
        ASSERT_TRUE( "physical" == scene.environment.lightingUnits );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Volume: volumes inside prefab instances are read, with the overrides of the instance applied to the Volume component" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        CAssetPackManifest manifest;
        manifest.id = "volumeprefab";
        manifest.source = CORE::CString( "/work/" ) + PackagePath;
        manifest.importer = "unity";
        manifest.intermediate = "/work/volumes/intermediate";
        ASSERT_TRUE( context.Open( manifest ) && importer.IndexPack( context ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Prefabs.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( 2 == scene.lookVolumes.size() );
        const CAssetLookVolume* zoneA = GUCEF_NULL;
        const CAssetLookVolume* zoneB = GUCEF_NULL;
        for ( size_t v=0; v<scene.lookVolumes.size(); ++v )
        {
            const CAssetNode& node = scene.nodes[ scene.lookVolumes[ v ].node ];
            if ( "ZoneA" == node.name ) zoneA = &scene.lookVolumes[ v ];
            else if ( "ZoneB" == node.name ) zoneB = &scene.lookVolumes[ v ];
        }
        ASSERT_TRUE( GUCEF_NULL != zoneA && GUCEF_NULL != zoneB );
        // the volume of the first instance has its overrides, the volume of the second the values of the prefab
        ASSERT_TRUE( CAssetLookVolume::SHAPE_BOX == zoneA->shape && IsClose( 6.0f, zoneA->extents[ 0 ] ) && IsClose( 3.0f, zoneA->extents[ 1 ] ) );
        ASSERT_TRUE( IsClose( 0.5f, zoneA->weight ) && IsClose( 4.0f, zoneA->priority ) && IsClose( 2.0f, zoneA->blendDistance ) );
        ASSERT_TRUE( CAssetLookVolume::SHAPE_BOX == zoneB->shape && IsClose( 1.0f, zoneB->weight ) && IsClose( 0.0f, zoneB->priority ) && IsClose( 0.0f, zoneB->blendDistance ) );
        ASSERT_TRUE( CAssetLookSettings::TONEMAPPER_NEUTRAL == zoneA->settings.tonemapper && CAssetLookSettings::TONEMAPPER_NEUTRAL == zoneB->settings.tonemapper );
        // the position of each instance is the position of its volume node
        const CAssetNode& nodeA = scene.nodes[ zoneA->node ];
        const CAssetNode& nodeB = scene.nodes[ zoneB->node ];
        ASSERT_TRUE( IsClose( 100.0f, nodeA.transform.position.x ) && IsClose( -100.0f, nodeB.transform.position.x ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
