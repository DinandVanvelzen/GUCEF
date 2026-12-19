/*
 *  assetpluginUNITY_TestApp: Tests of the RenderSettings, the DecalProjector components and the lights of a Unity scene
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
#include "assetpluginUNITY_CUnityPostProcessConverter.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnityRenderSettings.h"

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

const char* const GuidRs1 = "f4000000000000000000000000000001";
const char* const GuidRs2 = "f4000000000000000000000000000002";
const char* const GuidRs3 = "f4000000000000000000000000000003";
const char* const GuidHdrpScene = "f4000000000000000000000000000004";
const char* const GuidUrpScene = "f4000000000000000000000000000005";
const char* const GuidBuiltinScene = "f4000000000000000000000000000006";
const char* const GuidGlobalsScene = "f4000000000000000000000000000007";
const char* const GuidSettingsScene = "f4000000000000000000000000000008";
const char* const GuidSkyProc = "f4000000000000000000000000000011";
const char* const GuidSkyPano = "f4000000000000000000000000000012";
const char* const GuidSkyTexture = "f4000000000000000000000000000013";
const char* const GuidCubeTexture = "f4000000000000000000000000000014";
const char* const GuidDecalMaterial = "f4000000000000000000000000000021";
const char* const GuidGlowMaterial = "f4000000000000000000000000000022";
const char* const GuidPlainMaterial = "f4000000000000000000000000000023";
const char* const GuidProfileHalf = "f4000000000000000000000000000031";
const char* const GuidProfileTop = "f4000000000000000000000000000032";
const char* const GuidProfileDefault = "f4000000000000000000000000000033";
const char* const GuidGlobalSettings = "f4000000000000000000000000000034";
const char* const GuidBuiltinExtra = "0000000000000000f000000000000000";
const char* const PackagePath = "rendersettings/rendersettings.unitypackage";
const char* const SettingsPackagePath = "rendersettings/settings.unitypackage";
const char* const YamlHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";
const char* const HdrpPrefix = "Unity.RenderPipelines.HighDefinition.Runtime::UnityEngine.Rendering.HighDefinition.";
const char* const GuidHdrpLightData = "7a68c43fe1f2a47cfa234b5eeaa98012";
const char* const GuidUrpProjector = "0777d029ed3dffa4692f417d4aba19ca";
const char* const GuidHdrpProjector = "f19d9143a39eb3b46bc4563e9889cfbd";
const char* const GuidIesFile = "f4000000000000000000000000000077";
const char* const GuidVolumeScript = "172515602e62fb746b5d573b38a5fe58";
const char* const GuidHdrpDecalShader = "1d64af84bdc970c4fae0c1e06dd95b73";

bool
IsClose( Float32 a, Float32 b, Float32 tolerance = 1e-4f )
{
    return fabsf( a - b ) < tolerance;
}

/**
 *  A GameObject with its Transform and the component documents. The ids of the object: GameObject object0, Transform object1, the components object2 and up
 *  (the documents must use them). 'father' is the object id of the parent, 0 for a root; 'children' the object ids of the children.
 */
TText
Object( Int32 object, const char* name, const char* scale, Int32 father, const GUCEF::vector< Int32 >& children, UInt32 componentCount, const TText& components )
{
    const TText o = CORE::Int32ToString( object );
    TText text = TText( "--- !u!1 &" ) + o + "0\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: " + o + "1}\n";
    for ( UInt32 c=0; c<componentCount; ++c )
        text += TText( "  - component: {fileID: " ) + o + CORE::UInt32ToString( 2 + c ) + "}\n";
    text += TText( "  m_Layer: 0\n  m_Name: " ) + name + "\n  m_IsActive: 1\n";
    text += TText( "--- !u!4 &" ) + o + "1\nTransform:\n  m_GameObject: {fileID: " + o + "0}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
            "  m_LocalScale: " + scale + "\n";
    if ( children.empty() )
        text += "  m_Children: []\n";
    else
    {
        text += "  m_Children:\n";
        for ( size_t c=0; c<children.size(); ++c )
            text += TText( "  - {fileID: " ) + CORE::Int32ToString( children[ c ] ) + "1}\n";
    }
    text += TText( "  m_Father: {fileID: " ) + ( 0 == father ? TText( "0" ) : CORE::Int32ToString( father ) + "1" ) + "}\n";
    return text + components;
}

TText
Object( Int32 object, const char* name, UInt32 componentCount, const TText& components )
{
    return Object( object, name, "{x: 1, y: 1, z: 1}", 0, GUCEF::vector< Int32 >(), componentCount, components );
}

/** The Light component of an object: component number 2 */
TText
LightDocument( Int32 object, Int32 type, const char* intensity, const char* extra = "" )
{
    const TText o = CORE::Int32ToString( object );
    return TText( "--- !u!108 &" ) + o + "2\nLight:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: " + o + "0}\n  m_Enabled: 1\n  serializedVersion: 10\n  m_Type: " + CORE::Int32ToString( type ) +
           "\n  m_Color: {r: 1, g: 1, b: 1, a: 1}\n  m_Intensity: " + intensity + "\n  m_Range: 10\n  m_SpotAngle: 69.7\n  m_InnerSpotAngle: 21.8\n" + extra;
}

/** The HDAdditionalLightData of an object: component number 3 */
TText
HdrpLightData( Int32 object, const char* lightUnit, const char* intensity, const char* dimmer, const TText& extra = "" )
{
    const TText o = CORE::Int32ToString( object );
    return TText( "--- !u!114 &" ) + o + "3\nMonoBehaviour:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: " + o + "0}\n  m_Enabled: 1\n  m_Script: {fileID: 11500000, guid: " + GuidHdrpLightData +
           ", type: 3}\n  m_Name: \n  m_EditorClassIdentifier: \n  m_Intensity: " + intensity + "\n  m_LightUnit: " + lightUnit + "\n  m_LightDimmer: " + dimmer + "\n" + extra;
}

/** The DecalProjector of an object: component number 2 */
TText
Projector( Int32 object, const char* scriptGuid, const char* materialGuid, const char* scaleMode, const char* size, const char* offset, const TText& extra = "", const char* enabled = "1" )
{
    const TText o = CORE::Int32ToString( object );
    return TText( "--- !u!114 &" ) + o + "2\nMonoBehaviour:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: " + o + "0}\n  m_Enabled: " + enabled + "\n  m_Script: {fileID: 11500000, guid: " + scriptGuid +
           ", type: 3}\n  m_Name: \n  m_EditorClassIdentifier: \n  m_Material: {fileID: 2100000, guid: " + materialGuid + ", type: 2}\n  m_ScaleMode: " + scaleMode + "\n  m_Size: " + size + "\n  m_Offset: " + offset + "\n" + extra;
}

TText
RenderSettingsDocument( const TText& values )
{
    return TText( "--- !u!104 &2\nRenderSettings:\n  m_ObjectHideFlags: 0\n  serializedVersion: 9\n" ) + values;
}

/** A material of a package: the shader reference, the textures, floats and colours of its saved properties */
TText
MaterialText( const char* name, const TText& shader, const TText& texEnvs, const TText& floats, const TText& colours )
{
    return YamlHeader + TText( "--- !u!21 &2100000\nMaterial:\n  serializedVersion: 6\n  m_ObjectHideFlags: 0\n  m_PrefabParentObject: {fileID: 0}\n  m_PrefabInternal: {fileID: 0}\n  m_Name: " ) + name +
           "\n  m_Shader: " + shader + "\n  m_ShaderKeywords: \n  m_LightmapFlags: 4\n  m_EnableInstancingVariants: 0\n  m_DoubleSidedGI: 0\n  m_CustomRenderQueue: -1\n  stringTagMap: {}\n  disabledShaderPasses: []\n"
           "  m_SavedProperties:\n    serializedVersion: 3\n    m_TexEnvs:\n" + texEnvs + "    m_Floats:\n" + floats + "    m_Colors:\n" + colours;
}

TText
TextureEnv( const char* name, const char* guid )
{
    return TText( "    - " ) + name + ":\n        m_Texture: {fileID: 2800000, guid: " + guid + ", type: 3}\n        m_Scale: {x: 1, y: 1}\n        m_Offset: {x: 0, y: 0}\n";
}

TText
BuiltinShader( Int32 id )
{
    return TText( "{fileID: " ) + CORE::Int32ToString( id ) + ", guid: " + GuidBuiltinExtra + ", type: 0}";
}

TText
DecalFloats( const char* albedo, const char* normal, const char* occlusion, const char* metal, const char* smoothness, const char* emission, const char* drawOrder )
{
    return TText( "    - _AffectAlbedo: " ) + albedo + "\n    - _AffectNormal: " + normal + "\n    - _AffectAO: " + occlusion + "\n    - _AffectMetal: " + metal + "\n    - _AffectSmoothness: " + smoothness +
           "\n    - _AffectEmission: " + emission + "\n    - _DrawOrder: " + drawOrder + "\n    - _DecalMeshBiasType: 0\n";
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

TText
Component( Int32 id, const char* name, const TText& parameters )
{
    return TText( "--- !u!114 &" ) + CORE::Int32ToString( id ) + "\nMonoBehaviour:\n  m_ObjectHideFlags: 3\n  m_GameObject: {fileID: 0}\n  m_Enabled: 1\n"
           "  m_Script: {fileID: 11500000, guid: f4000000000000000000000000000099, type: 3}\n  m_Name: " + name + "\n  m_EditorClassIdentifier: " + HdrpPrefix + name + "\n  active: 1\n" + parameters;
}

TText
Param( const char* name, bool overridden, const TText& value )
{
    return TText( "  " ) + name + ":\n    m_OverrideState: " + ( overridden ? "1" : "0" ) + "\n    m_Value: " + value + "\n";
}

/** A global Volume component on an object: component number 2 */
TText
VolumeDocument( Int32 object, const char* priority, const char* weight, const char* profileGuid )
{
    const TText o = CORE::Int32ToString( object );
    return TText( "--- !u!114 &" ) + o + "2\nMonoBehaviour:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: " + o + "0}\n  m_Enabled: 1\n  m_Script: {fileID: 11500000, guid: " + GuidVolumeScript + ", type: 3}\n"
           "  m_Name: \n  m_EditorClassIdentifier: Unity.RenderPipelines.Core.Runtime::UnityEngine.Rendering.Volume\n  m_IsGlobal: 1\n  priority: " + priority +
           "\n  blendDistance: 0\n  weight: " + weight + "\n  sharedProfile: {fileID: 11400000, guid: " + profileGuid + ", type: 2}\n";
}

TText
Rs1SceneText( void )
{
    TText text = YamlHeader;
    text += RenderSettingsDocument( TText( "  m_Fog: 1\n  m_FogColor: {r: 0.5, g: 0.5, b: 0.5, a: 1}\n  m_FogMode: 3\n  m_FogDensity: 0.01\n  m_LinearFogStart: 0\n  m_LinearFogEnd: 300\n"
                                           "  m_AmbientSkyColor: {r: 0.5, g: 0.5, b: 0.5, a: 1}\n  m_AmbientEquatorColor: {r: 0.1, g: 0.1, b: 0.1, a: 1}\n  m_AmbientGroundColor: {r: 0.1, g: 0.1, b: 0.1, a: 1}\n"
                                           "  m_AmbientIntensity: 1\n  m_AmbientMode: 3\n  m_SkyboxMaterial: {fileID: 2100000, guid: " ) + GuidSkyProc + ", type: 2}\n  m_Sun: {fileID: 32}\n  m_ReflectionIntensity: 1\n  m_DefaultReflectionMode: 0\n" );
    text += Object( 3, "Sun", 1, LightDocument( 3, 1, "0.5" ) );
    text += Object( 4, "Bright", 1, LightDocument( 4, 1, "2" ) );
    return text;
}

TText
Rs2SceneText( void )
{
    TText text = YamlHeader;
    text += RenderSettingsDocument( TText( "  m_Fog: 0\n  m_AmbientIntensity: 0.5\n  m_AmbientMode: 0\n  m_SkyboxMaterial: {fileID: 2100000, guid: " ) + GuidSkyPano + ", type: 2}\n  m_Sun: {fileID: 0}\n"
                                           "  m_ReflectionIntensity: 1\n  m_DefaultReflectionMode: 1\n  m_CustomReflection: {fileID: 8900000, guid: " + GuidCubeTexture + ", type: 3}\n" );
    text += Object( 3, "Light", 1, LightDocument( 3, 1, "1" ) );
    return text;
}

TText
Rs3SceneText( void )
{
    TText text = YamlHeader;
    text += RenderSettingsDocument( "  m_Fog: 1\n  m_FogColor: {r: 0.5, g: 0.5, b: 0.5, a: 1}\n  m_FogMode: 1\n  m_FogDensity: 0.01\n  m_LinearFogStart: 10\n  m_LinearFogEnd: 200\n"
                                    "  m_AmbientSkyColor: {r: 1, g: 1, b: 1, a: 1}\n  m_AmbientEquatorColor: {r: 0.5, g: 0.5, b: 0.5, a: 1}\n  m_AmbientGroundColor: {r: 0, g: 0, b: 0, a: 1}\n"
                                    "  m_AmbientIntensity: 3\n  m_AmbientMode: 1\n  m_SkyboxMaterial: {fileID: 10304, guid: 0000000000000000f000000000000000, type: 0}\n  m_Sun: {fileID: 0}\n"
                                    "  m_ReflectionIntensity: 1\n  m_DefaultReflectionMode: 0\n" );
    text += Object( 3, "Dim", 1, LightDocument( 3, 1, "0.5" ) );
    text += Object( 4, "Brightest", 1, LightDocument( 4, 1, "2" ) );
    text += Object( 5, "Lamp", 1, LightDocument( 5, 2, "9" ) );
    return text;
}

/** HDRP: lights of every unit, a tube, the fog of the render settings that HDRP ignores, and a projector */
TText
HdrpSceneText( void )
{
    TText text = YamlHeader;
    text += RenderSettingsDocument( "  m_Fog: 1\n  m_FogColor: {r: 0.5, g: 0.5, b: 0.5, a: 1}\n  m_FogMode: 3\n  m_FogDensity: 0.02\n  m_AmbientMode: 0\n  m_AmbientIntensity: 1\n  m_ReflectionIntensity: 1\n  m_DefaultReflectionMode: 0\n" );
    text += Object( 3, "Sun", 2, LightDocument( 3, 1, "100000" ) + HdrpLightData( 3, "2", "100000", "1" ) );
    text += Object( 4, "Bulb", 2, LightDocument( 4, 2, "100" ) + HdrpLightData( 4, "0", "1256", "2", TText( "  m_ApplyRangeAttenuation: 0\n  m_ShapeRadius: 0.1\n  m_IESPoint: {fileID: 8900000, guid: " ) + GuidIesFile + ", type: 3}\n" ) );
    text += Object( 5, "Spot", 2, LightDocument( 5, 0, "443.70148" ) + HdrpLightData( 5, "0", "500", "1", "  m_SpotLightShape: 1\n" ) );
    text += Object( 6, "Panel", 2, LightDocument( 6, 2, "3.183" ) + HdrpLightData( 6, "3", "100", "1", "  m_PointlightHDType: 1\n  m_AreaLightShape: 0\n  m_ShapeWidth: 5\n  m_ShapeHeight: 2\n" ) );
    text += Object( 7, "Tube", 2, LightDocument( 7, 2, "1" ) + HdrpLightData( 7, "0", "1", "1", "  m_PointlightHDType: 1\n  m_AreaLightShape: 1\n  m_ShapeWidth: 2\n" ) );
    text += Object( 8, "Disc", 2, LightDocument( 8, 2, "1" ) + HdrpLightData( 8, "0", "1", "1", "  m_PointlightHDType: 1\n  m_AreaLightShape: 2\n  m_ShapeRadius: 0.5\n" ) );
    text += Object( 9, "Stamp", 1, Projector( 9, GuidHdrpProjector, GuidDecalMaterial, "1", "{x: 2, y: 2, z: 1}", "{x: 0, y: 0, z: 0.5}", "  m_FadeFactor: 1\n" ) );
    return text;
}

/** URP: projectors in every configuration, an area light of the built-in type */
TText
UrpSceneText( void )
{
    GUCEF::vector< Int32 > group;
    group.push_back( 12 );
    group.push_back( 13 );
    TText text = YamlHeader;
    text += Object( 10, "Stamp", 1, Projector( 10, GuidUrpProjector, GuidDecalMaterial, "1", "{x: 5.12, y: 5.12, z: 2.56}", "{x: 0, y: 0, z: 1.28}",
                                               "  m_DrawDistance: 1000\n  m_FadeScale: 0.9\n  m_StartAngleFade: 180\n  m_EndAngleFade: 180\n  m_UVScale: {x: 1, y: 1}\n  m_UVBias: {x: 0, y: 0}\n  m_DecalLayerMask: 1\n  m_FadeFactor: 0.8\n  m_AffectsTransparency: 1\n" ) );
    text += Object( 11, "Group", "{x: 2, y: 2, z: 2}", 0, group, 0, "" );
    text += Object( 12, "Inherit", "{x: 1, y: 1, z: 1}", 11, GUCEF::vector< Int32 >(), 1, Projector( 12, GuidUrpProjector, GuidDecalMaterial, "1", "{x: 1, y: 1, z: 1}", "{x: 0, y: 0, z: 0.5}" ) );
    text += Object( 13, "Fixed", "{x: 1, y: 1, z: 1}", 11, GUCEF::vector< Int32 >(), 1, Projector( 13, GuidUrpProjector, GuidDecalMaterial, "0", "{x: 1, y: 1, z: 1}", "{x: 0, y: 0, z: 0.5}" ) );
    text += Object( 14, "Biased", 1, Projector( 14, GuidUrpProjector, GuidDecalMaterial, "1", "{x: 1, y: 1, z: 1}", "{x: 0, y: 0, z: 0}", "  m_UVScale: {x: 2, y: 2}\n  m_UVBias: {x: 0, y: 0.5}\n" ) );
    text += Object( 15, "Plain", 1, Projector( 15, GuidUrpProjector, GuidPlainMaterial, "1", "{x: 1, y: 1, z: 1}", "{x: 0, y: 0, z: 0}" ) );
    text += Object( 16, "Glow", 1, Projector( 16, GuidUrpProjector, GuidGlowMaterial, "1", "{x: 1, y: 1, z: 1}", "{x: 0, y: 0, z: 0}" ) );
    text += Object( 17, "Disabled", 1, Projector( 17, GuidUrpProjector, GuidDecalMaterial, "1", "{x: 1, y: 1, z: 1}", "{x: 0, y: 0, z: 0}", "", "0" ) );
    text += Object( 18, "Panel", 1, LightDocument( 18, 3, "4", "  m_AreaSize: {x: 2, y: 3}\n" ) );
    return text;
}

TText
BuiltinSceneText( void )
{
    TText text = YamlHeader;
    text += Object( 3, "Lamp", 1, LightDocument( 3, 2, "1.5" ) );
    return text;
}

/** Two global volumes: a weight of one half, and a higher priority with a weight of 1 */
TText
GlobalsSceneText( void )
{
    TText text = YamlHeader;
    text += Object( 3, "Half", 1, VolumeDocument( 3, "0", "0.5", GuidProfileHalf ) );
    text += Object( 4, "Top", 1, VolumeDocument( 4, "5", "1", GuidProfileTop ) );
    return text;
}

/** HDRP evidence only: a light with its data */
TText
SettingsSceneText( void )
{
    TText text = YamlHeader;
    text += Object( 3, "Sun", 2, LightDocument( 3, 1, "100000" ) + HdrpLightData( 3, "2", "100000", "1" ) );
    return text;
}

bool
WritePackages( void )
{
    const TText assetMeta = "NativeFormatImporter:\n  mainObjectFileID: 11400000\n  userData: \n";
    const TText materialMeta = "NativeFormatImporter:\n  externalObjects: {}\n  mainObjectFileID: 2100000\n  userData: \n";
    const TText sceneMeta = "DefaultImporter:\n  userData: \n";

    CTestUnityProject project;
    project.AddFolder( "Assets", "f4000000000000000000000000000100" );
    project.AddText( "Assets/Scenes/Rs1.unity", GuidRs1, Rs1SceneText(), MakeMeta( GuidRs1, sceneMeta ) );
    project.AddText( "Assets/Scenes/Rs2.unity", GuidRs2, Rs2SceneText(), MakeMeta( GuidRs2, sceneMeta ) );
    project.AddText( "Assets/Scenes/Rs3.unity", GuidRs3, Rs3SceneText(), MakeMeta( GuidRs3, sceneMeta ) );
    project.AddText( "Assets/Lights/Bulb.ies", GuidIesFile, "IESNA:LM-63-2002\n[TEST] synthetic\nTILT=NONE\n1 1000 1 3 1 1 2 0 0 0\n1 1 10\n0 45 90\n0\n1000 500 0\n",
                     MakeMeta( GuidIesFile, "ScriptedImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Scenes/Hdrp.unity", GuidHdrpScene, HdrpSceneText(), MakeMeta( GuidHdrpScene, sceneMeta ) );
    project.AddText( "Assets/Scenes/Urp.unity", GuidUrpScene, UrpSceneText(), MakeMeta( GuidUrpScene, sceneMeta ) );
    project.AddText( "Assets/Scenes/Builtin.unity", GuidBuiltinScene, BuiltinSceneText(), MakeMeta( GuidBuiltinScene, sceneMeta ) );
    project.AddText( "Assets/Scenes/Globals.unity", GuidGlobalsScene, GlobalsSceneText(), MakeMeta( GuidGlobalsScene, sceneMeta ) );

    project.AddText( "Assets/Sky/SkyProc.mat", GuidSkyProc,
                     MaterialText( "SkyProc", BuiltinShader( 106 ), "", "    - _SunSize: 0.08\n    - _SunSizeConvergence: 3\n    - _AtmosphereThickness: 1.5\n    - _Exposure: 1.1\n    - _SunDisk: 1\n",
                                   "    - _SkyTint: {r: 0.4, g: 0.5, b: 0.6, a: 1}\n    - _GroundColor: {r: 0.3, g: 0.2, b: 0.1, a: 1}\n" ), MakeMeta( GuidSkyProc, materialMeta ) );
    project.AddText( "Assets/Sky/SkyPano.mat", GuidSkyPano,
                     MaterialText( "SkyPano", BuiltinShader( 108 ), TextureEnv( "_MainTex", GuidSkyTexture ), "    - _Rotation: 90\n    - _Exposure: 2\n    - _Mapping: 1\n    - _ImageType: 0\n",
                                   "    - _Tint: {r: 0.5, g: 0.5, b: 0.5, a: 0.5}\n" ), MakeMeta( GuidSkyPano, materialMeta ) );
    project.AddText( "Assets/Sky/Sky.hdr", GuidSkyTexture, "#?RADIANCE\n", MakeMeta( GuidSkyTexture, "TextureImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Sky/Cube.hdr", GuidCubeTexture, "#?RADIANCE\n", MakeMeta( GuidCubeTexture, "TextureImporter:\n  userData: \n" ) );

    const TText decalShader = TText( "{fileID: 4800000, guid: " ) + GuidHdrpDecalShader + ", type: 3}";
    project.AddText( "Assets/Decals/Decal.mat", GuidDecalMaterial, MaterialText( "Decal", decalShader, "", DecalFloats( "1", "1", "0", "1", "1", "0", "5" ), "" ), MakeMeta( GuidDecalMaterial, materialMeta ) );
    project.AddText( "Assets/Decals/Glow.mat", GuidGlowMaterial, MaterialText( "Glow", decalShader, "", DecalFloats( "0", "0", "0", "0", "0", "1", "0" ), "" ), MakeMeta( GuidGlowMaterial, materialMeta ) );
    project.AddText( "Assets/Decals/Plain.mat", GuidPlainMaterial, MaterialText( "Plain", BuiltinShader( 46 ), "", "    - _Glossiness: 0.5\n", "    - _Color: {r: 1, g: 1, b: 1, a: 1}\n" ), MakeMeta( GuidPlainMaterial, materialMeta ) );

    project.AddText( "Assets/Profiles/Half.asset", GuidProfileHalf,
                     Profile( "Half", 300, 2, Component( 300, "Exposure", Param( "mode", true, "0" ) + Param( "fixedExposure", true, "12" ) ) + Component( 301, "Tonemapping", Param( "mode", true, "2" ) ) ),
                     MakeMeta( GuidProfileHalf, assetMeta ) );
    project.AddText( "Assets/Profiles/Top.asset", GuidProfileTop,
                     Profile( "Top", 400, 1, Component( 400, "Bloom", Param( "intensity", true, "0.5" ) ) ), MakeMeta( GuidProfileTop, assetMeta ) );
    if ( !project.WritePackage( WorkDiskPath( PackagePath ) ) )
        return false;

    // a package with the Global Settings asset of HDRP
    CTestUnityProject settings;
    settings.AddFolder( "Assets", "f4000000000000000000000000000100" );
    settings.AddText( "Assets/Scenes/Settings.unity", GuidSettingsScene, SettingsSceneText(), MakeMeta( GuidSettingsScene, sceneMeta ) );
    settings.AddText( "Assets/Settings/DefaultVolumeProfile.asset", GuidProfileDefault,
                      Profile( "DefaultVolumeProfile", 500, 2, Component( 500, "Exposure", Param( "mode", true, "0" ) + Param( "fixedExposure", true, "9" ) ) + Component( 501, "Tonemapping", Param( "mode", true, "2" ) ) ),
                      MakeMeta( GuidProfileDefault, assetMeta ) );
    settings.AddText( "Assets/Settings/HDRenderPipelineGlobalSettings.asset", GuidGlobalSettings,
                      YamlHeader + TText( "--- !u!114 &11400000\nMonoBehaviour:\n  m_ObjectHideFlags: 0\n  m_GameObject: {fileID: 0}\n  m_Enabled: 1\n  m_Script: {fileID: 11500000, guid: f4000000000000000000000000000098, type: 3}\n"
                                          "  m_Name: HDRenderPipelineGlobalSettings\n  m_EditorClassIdentifier: \n  m_DefaultVolumeProfile: {fileID: 11400000, guid: " ) + GuidProfileDefault + ", type: 2}\n",
                      MakeMeta( GuidGlobalSettings, assetMeta ) );
    return settings.WritePackage( WorkDiskPath( SettingsPackagePath ) );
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

bool
OpenPack( CAssetPackContext& context, CUnityImporter& importer, const char* id, const char* packagePath )
{
    CAssetPackManifest manifest;
    manifest.id = id;
    manifest.source = CORE::CString( "/work/" ) + packagePath;
    manifest.importer = "unity";
    manifest.intermediate = CORE::CString( "/work/rendersettings/intermediate_" ) + id;
    return context.Open( manifest ) && importer.IndexPack( context );
}

/** The light of the node with the name, GUCEF_NULL when the node has none */
const CAssetLight*
LightOf( const CAssetScene& scene, const char* name )
{
    const Int32 node = FindNode( scene, name );
    return node < 0 || scene.nodes[ node ].light < 0 ? GUCEF_NULL : &scene.lights[ scene.nodes[ node ].light ];
}

/** The decal of the child node "<name>.decal" */
const CAssetDecal*
DecalOf( const CAssetScene& scene, const char* name )
{
    const Int32 node = FindNode( scene, TText( name ) + ".decal" );
    return node < 0 || scene.nodes[ node ].decal < 0 ? GUCEF_NULL : &scene.decals[ scene.nodes[ node ].decal ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityRenderSettingsTests( void )
{
    const bool written = WritePackages();

    GUCEF_TESTFW_TESTCASE( "RenderSettings: fog, a flat ambient colour, a procedural skybox material and the explicit sun source" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "rs", PackagePath ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Rs1.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );

        const CAssetEnvironment& environment = scene.environment;
        ASSERT_TRUE( CAssetEnvironment::FOGMODE_EXP2 == environment.fogMode && IsClose( 0.01f, environment.fogDensity ) );
        ASSERT_TRUE( environment.fogColour[ 0 ] > 0.2f && environment.fogColour[ 0 ] < 0.23f );
        ASSERT_TRUE( environment.hasAmbient && environment.ambientColour[ 0 ] > 0.2f && environment.ambientColour[ 0 ] < 0.23f );
        ASSERT_TRUE( "unityProcedural" == environment.skyKind );
        ASSERT_TRUE( IsClose( 0.08f, environment.sky.unityProcedural[ 0 ] ) && IsClose( 3.0f, environment.sky.unityProcedural[ 1 ] ) && IsClose( 1.5f, environment.sky.unityProcedural[ 2 ] ) );
        ASSERT_TRUE( IsClose( 1.1f, environment.sky.unityProcedural[ 3 ] ) && IsClose( 1.0f, environment.sky.unityProcedural[ 4 ] ) );
        ASSERT_TRUE( IsClose( 0.4f, environment.sky.unitySkyTint[ 0 ] ) && IsClose( 0.6f, environment.sky.unitySkyTint[ 2 ] ) && IsClose( 0.3f, environment.sky.unityGroundColour[ 0 ] ) );
        // the explicit source is the dimmer light, not the brightest one
        ASSERT_TRUE( environment.sunNode >= 0 && "Sun" == scene.nodes[ environment.sunNode ].name );
        ASSERT_TRUE( GUCEF_NULL != environment.source.FindChild( "renderSettings" ) );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_APPROXIMATION, "procedural skybox" ) );
        ASSERT_TRUE( environment.lightingUnits.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RenderSettings: a panoramic skybox becomes an equirectangular sky, the ambient intensity scales the sky light, a custom reflection is the cube of the sky light" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "rs", PackagePath ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Rs2.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );

        const CAssetEnvironment& environment = scene.environment;
        ASSERT_TRUE( "equirect" == environment.skyKind && environment.skyTexture >= 0 && (size_t) environment.skyTexture < scene.textures.size() );
        ASSERT_TRUE( TEXTUREUSAGE_HDR == scene.textures[ environment.skyTexture ].usage && 1 == scene.textures[ environment.skyTexture ].sources.size() );
        ASSERT_TRUE( IsClose( 1.5707964f, environment.sky.textureRotation ) );
        // exposure 2, a tint of the neutral grey 0.5 (linear 0.214) and the factor 2^2.2 of the tint
        ASSERT_TRUE( IsClose( 1.967f, environment.sky.textureIntensity, 0.01f ) );
        ASSERT_TRUE( environment.sky.ambientFromSky && IsClose( 0.5f, environment.sky.skyLightIntensity ) );
        ASSERT_TRUE( environment.sky.skyLightCubemap >= 0 && (size_t) environment.sky.skyLightCubemap < scene.textures.size() && environment.sky.skyLightCubemap != environment.skyTexture );
        // no sun source: the only directional light of the scene
        ASSERT_TRUE( environment.sunNode >= 0 && "Light" == scene.nodes[ environment.sunNode ].name );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_APPROXIMATION, "ambient intensity" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RenderSettings: linear fog, a gradient ambient light, the built-in skybox and the brightest directional light as the sun" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "rs", PackagePath ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Rs3.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );

        const CAssetEnvironment& environment = scene.environment;
        ASSERT_TRUE( CAssetEnvironment::FOGMODE_LINEAR == environment.fogMode && IsClose( 10.0f, environment.fogStart ) && IsClose( 200.0f, environment.fogEnd ) );
        // the mean of the three colours as the picker shows them: ( 1 + 0.214 + 0 ) / 3
        ASSERT_TRUE( environment.hasAmbient && IsClose( 0.405f, environment.ambientColour[ 0 ], 0.01f ) );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_APPROXIMATION, "gradient ambient" ) );
        ASSERT_TRUE( "unityProcedural" == environment.skyKind && IsClose( 0.04f, environment.sky.unityProcedural[ 0 ] ) );
        ASSERT_TRUE( environment.sunNode >= 0 && "Brightest" == scene.nodes[ environment.sunNode ].name );
        // the ambient intensity is for the sky mode only
        ASSERT_FALSE( environment.sky.ambientFromSky );
        ASSERT_TRUE( LIGHTTYPE_POINT == LightOf( scene, "Lamp" )->type );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Lights: the units of HDRP, area lights, a tube left out, the render settings kept but not applied in HDRP" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "rs", PackagePath ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Hdrp.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( "physical" == scene.environment.lightingUnits );

        const CAssetLight* sun = LightOf( scene, "Sun" );
        ASSERT_TRUE( GUCEF_NULL != sun && LIGHTTYPE_DIRECTIONAL == sun->type && IsClose( 100000.0f, sun->intensity, 0.5f ) );
        // lumen: the engine value times the dimmer; the range attenuation is off; the shape radius is the source radius
        const CAssetLight* bulb = LightOf( scene, "Bulb" );
        ASSERT_TRUE( GUCEF_NULL != bulb && LIGHTTYPE_POINT == bulb->type && IsClose( 200.0f, bulb->intensity ) && IsClose( 0.0f, bulb->range ) && IsClose( 0.1f, bulb->sourceRadius ) );
        const CAssetLight* spot = LightOf( scene, "Spot" );
        ASSERT_TRUE( GUCEF_NULL != spot && LIGHTTYPE_SPOT == spot->type && IsClose( 443.70148f, spot->intensity, 0.01f ) && IsClose( 0.608f, spot->outerConeAngle, 0.001f ) );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_APPROXIMATION, "pyramid spot light" ) );
        // an area light: the engine value in nits times the surface in m2 is the intensity of the rect light
        const CAssetLight* panel = LightOf( scene, "Panel" );
        ASSERT_TRUE( GUCEF_NULL != panel && LIGHTTYPE_RECT == panel->type && IsClose( 5.0f, panel->sourceWidth ) && IsClose( 2.0f, panel->sourceHeight ) && IsClose( 31.83f, panel->intensity, 0.01f ) );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_APPROXIMATION, "HDRP light unit nits" ) );
        // a tube has no counterpart; a disc is a rectangle of the same area
        ASSERT_TRUE( GUCEF_NULL == LightOf( scene, "Tube" ) && 1 <= CountItems( report, REPORTITEM_SKIPPED, "tube light" ) );
        const CAssetLight* disc = LightOf( scene, "Disc" );
        ASSERT_TRUE( GUCEF_NULL != disc && LIGHTTYPE_RECT == disc->type && IsClose( 0.8862f, disc->sourceWidth, 0.001f ) && IsClose( disc->sourceWidth, disc->sourceHeight ) );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_APPROXIMATION, "rectangle light of the same area" ) );

        // HDRP does not use the fog of the render settings: it stays in the record of the source
        ASSERT_TRUE( CAssetEnvironment::FOGMODE_NONE == scene.environment.fogMode );
        const CORE::CDataNode* record = scene.environment.source.FindChild( "renderSettings" );
        ASSERT_TRUE( GUCEF_NULL != record && record->GetAttributeValueOrChildValueByName( "fog" ).AsBool() );
        // and the default exposure of HDRP is the only look
        ASSERT_TRUE( CAssetLookSettings::OVERRIDE_EXPOSURE == scene.environment.look.overrides && CAssetLookSettings::EXPOSUREMODE_FIXED == scene.environment.look.exposureMode );
        ASSERT_TRUE( IsClose( 0.0f, scene.environment.look.exposureEv100 ) );

        // the IES profile of the point light: read from the .ies file the reference names; the other lights have none
        ASSERT_TRUE( GUCEF_NULL != bulb && 0 == bulb->lightProfile && 1 == scene.lightProfiles.size() && GUCEF_NULL != sun && -1 == sun->lightProfile );
        if ( 1 == scene.lightProfiles.size() )
        {
            const CAssetLightProfile& profile = scene.lightProfiles[ 0 ];
            ASSERT_TRUE( 3 == profile.verticalAngles.size() && IsClose( 1000.0f, profile.maxCandela, 0.5f ) && IsClose( 0.5f, profile.candela[ 1 ] ) && CORE::CString( "ies" ) == profile.source );
        }

        // the HDRP projector
        const CAssetDecal* stamp = DecalOf( scene, "Stamp" );
        ASSERT_TRUE( GUCEF_NULL != stamp && IsClose( 2.0f, stamp->size[ 0 ] ) && IsClose( 0.5f, stamp->offset[ 2 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Lights: a scene of URP has relative units, the area light of the built-in type uses its area size, a scene without a pipeline has no units" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "rs", PackagePath ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Urp.unity", scene, report ) );
        ASSERT_TRUE( "relative" == scene.environment.lightingUnits );
        const CAssetLight* panel = LightOf( scene, "Panel" );
        ASSERT_TRUE( GUCEF_NULL != panel && LIGHTTYPE_RECT == panel->type && IsClose( 2.0f, panel->sourceWidth ) && IsClose( 3.0f, panel->sourceHeight ) && IsClose( 4.0f, panel->intensity ) );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_APPROXIMATION, "no physical unit" ) );

        CAssetScene builtin;
        CConversionReport builtinReport;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Builtin.unity", builtin, builtinReport ) );
        ASSERT_TRUE( builtin.environment.lightingUnits.IsNULLOrEmpty() );
        const CAssetLight* lamp = LightOf( builtin, "Lamp" );
        ASSERT_TRUE( GUCEF_NULL != lamp && LIGHTTYPE_POINT == lamp->type && IsClose( 1.5f, lamp->intensity ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decals: a projector becomes a decal on a child node with its size, offset, fades and the properties of its material" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "rs", PackagePath ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Urp.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( 6 == scene.decals.size() );

        const CAssetDecal* stamp = DecalOf( scene, "Stamp" );
        ASSERT_TRUE( GUCEF_NULL != stamp );
        ASSERT_TRUE( IsClose( 5.12f, stamp->size[ 0 ] ) && IsClose( 5.12f, stamp->size[ 1 ] ) && IsClose( 2.56f, stamp->size[ 2 ] ) );
        ASSERT_TRUE( IsClose( 0.0f, stamp->offset[ 0 ] ) && IsClose( 1.28f, stamp->offset[ 2 ] ) );
        ASSERT_TRUE( IsClose( 1.0f, stamp->uvScale[ 0 ] ) && IsClose( 0.0f, stamp->uvOffset[ 0 ] ) && IsClose( 0.0f, stamp->uvOffset[ 1 ] ) );
        ASSERT_TRUE( IsClose( 0.8f, stamp->opacity ) && IsClose( 1000.0f, stamp->drawDistance ) && IsClose( 0.9f, stamp->fadeScale ) && stamp->affectsTransparency );
        ASSERT_TRUE( 15 == stamp->affects && 5 == stamp->sortOrder && 1 == stamp->layerMask );
        ASSERT_TRUE( stamp->material >= 0 && (size_t) stamp->material < scene.materials.size() );
        const CAssetMaterial& material = scene.materials[ stamp->material ];
        ASSERT_TRUE( CAssetMaterial::DOMAIN_DECAL == material.domain && ALPHAMODE_BLEND == material.alphaMode && CAssetMaterial::DECALBLEND_TRANSLUCENT == material.decalBlend );

        const Int32 child = FindNode( scene, "Stamp.decal" );
        ASSERT_TRUE( child >= 0 && scene.nodes[ child ].parent >= 0 && "Stamp" == scene.nodes[ scene.nodes[ child ].parent ].name );
        ASSERT_TRUE( GUCEF_NULL != scene.nodes[ child ].extras.GetAttribute( "decalPipeline" ) && "urp" == scene.nodes[ child ].extras.GetAttributeValueOrChildValueByName( "decalPipeline" ).AsString() );

        // the scale of the hierarchy is part of the size of a projector that inherits it only
        const CAssetDecal* inherit = DecalOf( scene, "Inherit" );
        const CAssetDecal* fixedScale = DecalOf( scene, "Fixed" );
        ASSERT_TRUE( GUCEF_NULL != inherit && GUCEF_NULL != fixedScale );
        ASSERT_TRUE( IsClose( 2.0f, inherit->size[ 0 ] ) && IsClose( 2.0f, inherit->size[ 2 ] ) && IsClose( 1.0f, inherit->offset[ 2 ] ) );
        ASSERT_TRUE( IsClose( 1.0f, fixedScale->size[ 0 ] ) && IsClose( 1.0f, fixedScale->size[ 2 ] ) && IsClose( 0.5f, fixedScale->offset[ 2 ] ) );

        // the bias is applied in the convention of glTF: v' = 1 - scale - bias
        const CAssetDecal* biased = DecalOf( scene, "Biased" );
        ASSERT_TRUE( GUCEF_NULL != biased && IsClose( 2.0f, biased->uvScale[ 1 ] ) && IsClose( 0.0f, biased->uvOffset[ 0 ] ) && IsClose( -1.5f, biased->uvOffset[ 1 ] ) );

        // a material that is no decal shader is taken as a decal material, the emissive decal adds light
        const CAssetDecal* plain = DecalOf( scene, "Plain" );
        ASSERT_TRUE( GUCEF_NULL != plain && CAssetMaterial::DOMAIN_DECAL == scene.materials[ plain->material ].domain );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_APPROXIMATION, "not a known decal shader" ) );
        const CAssetDecal* glow = DecalOf( scene, "Glow" );
        ASSERT_TRUE( GUCEF_NULL != glow && CAssetDecal::AFFECTS_EMISSIVE == glow->affects && CAssetMaterial::DECALBLEND_EMISSIVE == scene.materials[ glow->material ].decalBlend );

        // a disabled component is left out
        ASSERT_TRUE( GUCEF_NULL == DecalOf( scene, "Disabled" ) && 1 <= CountItems( report, REPORTITEM_INFO, "disabled in Unity" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Volume: a global volume with a weight below 1 becomes a look volume that holds the camera; a global volume above it keeps its order" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "rs", PackagePath ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Globals.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );

        // the weighted volume is no part of the base look: the base is the default of HDRP
        ASSERT_TRUE( 0 == ( scene.environment.look.overrides & CAssetLookSettings::OVERRIDE_TONEMAP ) );
        ASSERT_TRUE( CAssetLookSettings::EXPOSUREMODE_FIXED == scene.environment.look.exposureMode && IsClose( 0.0f, scene.environment.look.exposureEv100 ) );
        ASSERT_TRUE( 2 == scene.lookVolumes.size() );
        const CAssetLookVolume* half = GUCEF_NULL;
        const CAssetLookVolume* top = GUCEF_NULL;
        for ( size_t v=0; v<scene.lookVolumes.size(); ++v )
        {
            const CAssetNode& node = scene.nodes[ scene.lookVolumes[ v ].node ];
            if ( "Half" == node.name ) half = &scene.lookVolumes[ v ];
            else if ( "Top" == node.name ) top = &scene.lookVolumes[ v ];
        }
        ASSERT_TRUE( GUCEF_NULL != half && GUCEF_NULL != top );
        ASSERT_TRUE( IsClose( 0.5f, half->weight ) && IsClose( 1.0e7f, half->extents[ 0 ], 1.0f ) && CAssetLookVolume::SHAPE_BOX == half->shape );
        ASSERT_TRUE( CAssetLookSettings::EXPOSUREMODE_FIXED == half->settings.exposureMode && IsClose( 12.0f, half->settings.exposureEv100 ) && CAssetLookSettings::TONEMAPPER_ACES == half->settings.tonemapper );
        ASSERT_TRUE( IsClose( 1.0f, top->weight ) && IsClose( 5.0f, top->priority ) && IsClose( 1.0e7f, top->extents[ 1 ], 1.0f ) && IsClose( 0.5f, top->settings.bloomIntensity ) );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_APPROXIMATION, "weight 0.5" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Volume: the default volume profile of the HDRP Global Settings asset applies below the volumes of the scene" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        ASSERT_TRUE( OpenPack( context, importer, "settings", SettingsPackagePath ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Settings.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( CAssetLookSettings::EXPOSUREMODE_FIXED == scene.environment.look.exposureMode && IsClose( 9.0f, scene.environment.look.exposureEv100 ) );
        ASSERT_TRUE( CAssetLookSettings::TONEMAPPER_ACES == scene.environment.look.tonemapper );
        ASSERT_TRUE( 1 <= CountItems( report, REPORTITEM_INFO, "default volume profile" ) );
        ASSERT_TRUE( "physical" == scene.environment.lightingUnits );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
