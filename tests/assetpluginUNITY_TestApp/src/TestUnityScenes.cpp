/*
 *  assetpluginUNITY_TestApp: Test application for the Unity importer plugin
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

#include <math.h>

#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetAnimationGraphExporter.h"
#include "assetpluginUNITY_CUnityImporter.h"
#include "assetpluginUNITY_CUnityProject.h"
#include "assetpluginUNITY_CUnityMaterialReader.h"
#include "assetpluginUNITY_CUnityPrefabReader.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnityScenes.h"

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

const UInt32 InstanceCount = 3000;
const UInt32 UnresolvedCount = 2;
const char* const GuidCrate = "c0000000000000000000000000000001";
const char* const GuidScript = "c0000000000000000000000000000002";
const char* const GuidScene = "c0000000000000000000000000000003";
const char* const GuidMissing = "c0000000000000000000000000009999";
const char* const GuidHero = "c0000000000000000000000000000021";
const char* const GuidController = "c0000000000000000000000000000022";
const char* const GuidAvatar = "c0000000000000000000000000000023";
const char* const AnimatorPackagePath = "scenes/animator.unitypackage";
const char* const PackagePath = "scenes/many.unitypackage";
const char* const YamlHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";

/** The prefab: a cube with a box collider and a convex mesh collider of the cube */
TText
MakeCratePrefab( void )
{
    TText text = YamlHeader;
    text += "--- !u!1 &100\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 400}\n  - component: {fileID: 3300}\n"
            "  - component: {fileID: 2300}\n  - component: {fileID: 6500}\n  - component: {fileID: 6400}\n  m_Layer: 0\n  m_Name: Crate\n  m_IsActive: 1\n";
    text += "--- !u!4 &400\nTransform:\n  m_GameObject: {fileID: 100}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
            "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    text += "--- !u!33 &3300\nMeshFilter:\n  m_GameObject: {fileID: 100}\n  m_Mesh: {fileID: 10202, guid: 0000000000000000e000000000000000, type: 0}\n";
    text += "--- !u!23 &2300\nMeshRenderer:\n  m_GameObject: {fileID: 100}\n  m_Enabled: 1\n  m_Materials:\n  - {fileID: 10303, guid: 0000000000000000f000000000000000, type: 0}\n";
    text += "--- !u!65 &6500\nBoxCollider:\n  m_GameObject: {fileID: 100}\n  m_IsTrigger: 0\n  m_Enabled: 1\n  m_Size: {x: 1, y: 1, z: 1}\n  m_Center: {x: 0, y: 0, z: 0}\n";
    text += "--- !u!64 &6400\nMeshCollider:\n  m_GameObject: {fileID: 100}\n  m_IsTrigger: 0\n  m_Enabled: 1\n  m_Convex: 1\n"
            "  m_Mesh: {fileID: 10202, guid: 0000000000000000e000000000000000, type: 0}\n";
    return text;
}

/** An instance of the prefab with a name and a position, as the editor writes it */
TText
MakeInstance( UInt32 id, const char* prefabGuid, UInt32 number )
{
    const TText target = ", guid: " + TText( prefabGuid ) + ", type: 3}";
    return "--- !u!1001 &" + CORE::UInt32ToString( id ) + "\nPrefabInstance:\n  m_ObjectHideFlags: 0\n  serializedVersion: 2\n  m_Modification:\n"
           "    m_TransformParent: {fileID: 0}\n    m_Modifications:\n"
           "    - target: {fileID: 400" + target + "\n      propertyPath: m_LocalPosition.x\n      value: " + CORE::UInt32ToString( number % 60 ) + "\n      objectReference: {fileID: 0}\n"
           "    - target: {fileID: 400" + target + "\n      propertyPath: m_LocalPosition.z\n      value: " + CORE::UInt32ToString( number / 60 ) + "\n      objectReference: {fileID: 0}\n"
           "    - target: {fileID: 100" + target + "\n      propertyPath: m_Name\n      value: Crate (" + CORE::UInt32ToString( number ) + ")\n      objectReference: {fileID: 0}\n"
           "    m_RemovedComponents: []\n  m_SourcePrefab: {fileID: 100100000" + target + "\n";
}

/** The scene: the instances, instances of a prefab that is not in the package, a camera with an audio listener and a script, and the scene settings */
TText
MakeScene( void )
{
    TText text = YamlHeader;
    text += "--- !u!104 &2\nRenderSettings:\n  m_ObjectHideFlags: 0\n  serializedVersion: 9\n  m_Fog: 1\n  m_FogDensity: 0.02\n"
            "  m_SkyboxMaterial: {fileID: 11500000, guid: " + TText( GuidScript ) + ", type: 3}\n";
    text += "--- !u!1 &500\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 501}\n  - component: {fileID: 502}\n"
            "  - component: {fileID: 503}\n  - component: {fileID: 504}\n  m_Layer: 0\n  m_Name: Main View\n  m_IsActive: 1\n";
    text += "--- !u!4 &501\nTransform:\n  m_GameObject: {fileID: 500}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 5, z: -10}\n"
            "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    text += "--- !u!20 &502\nCamera:\n  m_GameObject: {fileID: 500}\n  m_Enabled: 1\n  m_ClearFlags: 1\n  orthographic: 0\n  orthographic size: 5\n"
            "  field of view: 42\n  near clip plane: 0.5\n  far clip plane: 250\n  m_Depth: -1\n";
    text += "--- !u!81 &503\nAudioListener:\n  m_GameObject: {fileID: 500}\n  m_Enabled: 1\n";
    text += "--- !u!114 &504\nMonoBehaviour:\n  m_GameObject: {fileID: 500}\n  m_Enabled: 1\n  m_Script: {fileID: 11500000, guid: " + TText( GuidScript ) + ", type: 3}\n"
            "  m_Name: \n  speed: 3.5\n  title: hello\n";
    for ( UInt32 i=0; i<InstanceCount; ++i )
        text += MakeInstance( 1000 + i, GuidCrate, i );
    for ( UInt32 i=0; i<UnresolvedCount; ++i )
        text += MakeInstance( 900000 + i, GuidMissing, i );
    return text;
}

bool
WriteScenePackage( void )
{
    CTestUnityProject project;
    project.AddFolder( "Assets", "c0000000000000000000000000000010" );
    project.AddFolder( "Assets/Scenes", "c0000000000000000000000000000011" );
    project.AddText( "Assets/Prefabs/Crate.prefab", GuidCrate, MakeCratePrefab(), MakeMeta( GuidCrate, "PrefabImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Scripts/Mover.cs", GuidScript, "public class Mover {}\n", MakeMeta( GuidScript, "MonoImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Scenes/Many.unity", GuidScene, MakeScene(), MakeMeta( GuidScene, "DefaultImporter:\n  userData: \n" ) );
    return project.WritePackage( WorkDiskPath( PackagePath ) );
}

/** A prefab with an Animator: the controller is in the package, the avatar is not */
bool
WriteAnimatorPackage( void )
{
    TText hero = YamlHeader;
    hero += "--- !u!1 &100\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 400}\n  - component: {fileID: 9500}\n"
            "  m_Layer: 0\n  m_Name: Hero\n  m_IsActive: 1\n";
    hero += "--- !u!4 &400\nTransform:\n  m_GameObject: {fileID: 100}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
            "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    hero += "--- !u!95 &9500\nAnimator:\n  m_GameObject: {fileID: 100}\n  m_Enabled: 1\n  m_Avatar: {fileID: 9000000, guid: " + TText( GuidAvatar ) + ", type: 3}\n"
            "  m_Controller: {fileID: 9100000, guid: " + TText( GuidController ) + ", type: 2}\n  m_CullingMode: 1\n  m_ApplyRootMotion: 1\n";
    TText controller = YamlHeader;
    controller += "--- !u!91 &9100000\nAnimatorController:\n  m_ObjectHideFlags: 0\n  m_Name: Locomotion\n  serializedVersion: 5\n  m_AnimatorParameters: []\n  m_AnimatorLayers: []\n";
    CTestUnityProject project;
    project.AddFolder( "Assets", "c0000000000000000000000000000010" );
    project.AddText( "Assets/Hero.prefab", GuidHero, hero, MakeMeta( GuidHero, "PrefabImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Controllers/Hero Controller.controller", GuidController, controller, MakeMeta( GuidController, "NativeFormatImporter:\n  userData: \n" ) );
    return project.WritePackage( WorkDiskPath( AnimatorPackagePath ) );
}

const char* const GuidGale = "c0000000000000000000000000000031";
const char* const GuidBreeze = "c0000000000000000000000000000032";
const char* const GuidTinted = "c0000000000000000000000000000041";
const char* const GuidTintGraph = "c0000000000000000000000000000042";
const char* const GuidTintedMaterial = "c0000000000000000000000000000043";
const char* const GuidTintedProp = "c0000000000000000000000000000044";
const char* const WindPackagePath = "scenes/wind.unitypackage";
const char* const GraphPackagePath = "scenes/tinted.unitypackage";

/** A prefab with one GameObject, its Transform and one more component */
TText
MakeOneComponentPrefab( const char* name, const char* componentText )
{
    TText text = YamlHeader;
    text += "--- !u!1 &100\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 400}\n  - component: {fileID: 500}\n"
            "  m_Layer: 0\n  m_Name: " + TText( name ) + "\n  m_IsActive: 1\n";
    text += "--- !u!4 &400\nTransform:\n  m_GameObject: {fileID: 100}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
            "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    return text + componentText;
}

bool
WriteWindPackage( void )
{
    CTestUnityProject project;
    project.AddFolder( "Assets", "c0000000000000000000000000000010" );
    project.AddText( "Assets/Gale.prefab", GuidGale,
                     MakeOneComponentPrefab( "Gale", "--- !u!182 &500\nWindZone:\n  m_GameObject: {fileID: 100}\n  m_Enabled: 1\n  m_Mode: 1\n  m_Radius: 30\n  m_WindMain: 2\n"
                                                     "  m_WindTurbulence: 0.5\n  m_WindPulseMagnitude: 0.25\n  m_WindPulseFrequency: 0.2\n" ),
                     MakeMeta( GuidGale, "PrefabImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Breeze.prefab", GuidBreeze,
                     MakeOneComponentPrefab( "Breeze", "--- !u!182 &500\nWindZone:\n  m_GameObject: {fileID: 100}\n  m_Enabled: 1\n  m_Mode: 0\n  m_Radius: 20\n  m_WindMain: 1\n"
                                                       "  m_WindTurbulence: 0\n  m_WindPulseMagnitude: 2\n  m_WindPulseFrequency: 0.01\n" ),
                     MakeMeta( GuidBreeze, "PrefabImporter:\n  userData: \n" ) );
    return project.WritePackage( WorkDiskPath( WindPackagePath ) );
}

/**
 *  A prefab with a MeshRenderer whose material uses a shader graph: the graph is a colour property "_Tint" as the base colour, with the properties of the
 *  structure of the files of Unity (property object, property node, block nodes, slots, edge, URP target); the material gives the colour of the property
 */
bool
WriteGraphPackage( const char* packagePath = GraphPackagePath, UInt32 variant = 0 )
{
    TText graph =
        "{\n \"m_SGVersion\": 3,\n \"m_Type\": \"UnityEditor.ShaderGraph.GraphData\",\n \"m_ObjectId\": \"root\",\n \"m_Properties\": [ { \"m_Id\": \"pc\" } ],\n"
        " \"m_Edges\": [ { \"m_OutputSlot\": { \"m_Node\": { \"m_Id\": \"npc\" }, \"m_SlotId\": 0 }, \"m_InputSlot\": { \"m_Node\": { \"m_Id\": \"bbc\" }, \"m_SlotId\": 0 } } ],\n"
        " \"m_VertexContext\": { \"m_Blocks\": [] },\n \"m_FragmentContext\": { \"m_Blocks\": [ { \"m_Id\": \"bbc\" }, { \"m_Id\": \"bsm\" } ] },\n \"m_ActiveTargets\": [ { \"m_Id\": \"target\" } ]\n}\n\n"
        "{ \"m_SGVersion\": 3, \"m_Type\": \"UnityEditor.ShaderGraph.Internal.ColorShaderProperty\", \"m_ObjectId\": \"pc\", \"m_Guid\": { \"m_GuidSerialized\": \"g1\" }, \"m_Name\": \"Tint\","
        " \"m_DefaultReferenceName\": \"_Tint\", \"m_OverrideReferenceName\": \"\", \"m_GeneratePropertyBlock\": true, \"m_Value\": { \"r\": 1.0, \"g\": 1.0, \"b\": 1.0, \"a\": 1.0 } }\n\n"
        "{ \"m_SGVersion\": 0, \"m_Type\": \"UnityEditor.ShaderGraph.PropertyNode\", \"m_ObjectId\": \"npc\", \"m_Name\": \"Property\", \"m_Slots\": [ { \"m_Id\": \"npcO\" } ], \"m_Property\": { \"m_Id\": \"pc\" } }\n\n"
        "{ \"m_SGVersion\": 0, \"m_Type\": \"UnityEditor.ShaderGraph.Vector4MaterialSlot\", \"m_ObjectId\": \"npcO\", \"m_Id\": 0, \"m_DisplayName\": \"Tint\", \"m_SlotType\": 1, \"m_ShaderOutputName\": \"Out\","
        " \"m_Value\": { \"x\": 0.0, \"y\": 0.0, \"z\": 0.0, \"w\": 0.0 } }\n\n"
        "{ \"m_SGVersion\": 0, \"m_Type\": \"UnityEditor.ShaderGraph.BlockNode\", \"m_ObjectId\": \"bbc\", \"m_Name\": \"SurfaceDescription.BaseColor\", \"m_Slots\": [ { \"m_Id\": \"sbc\" } ],"
        " \"m_SerializedDescriptor\": \"SurfaceDescription.BaseColor\" }\n\n"
        "{ \"m_SGVersion\": 0, \"m_Type\": \"UnityEditor.ShaderGraph.ColorRGBMaterialSlot\", \"m_ObjectId\": \"sbc\", \"m_Id\": 0, \"m_DisplayName\": \"Base Color\", \"m_SlotType\": 0, \"m_ShaderOutputName\": \"BaseColor\","
        " \"m_Value\": { \"x\": 0.5, \"y\": 0.5, \"z\": 0.5 } }\n\n"
        "{ \"m_SGVersion\": 0, \"m_Type\": \"UnityEditor.ShaderGraph.BlockNode\", \"m_ObjectId\": \"bsm\", \"m_Name\": \"SurfaceDescription.Smoothness\", \"m_Slots\": [ { \"m_Id\": \"ssm\" } ],"
        " \"m_SerializedDescriptor\": \"SurfaceDescription.Smoothness\" }\n\n"
        "{ \"m_SGVersion\": 0, \"m_Type\": \"UnityEditor.ShaderGraph.Vector1MaterialSlot\", \"m_ObjectId\": \"ssm\", \"m_Id\": 0, \"m_DisplayName\": \"Smoothness\", \"m_SlotType\": 0, \"m_ShaderOutputName\": \"Smoothness\", \"m_Value\": 0.25 }\n\n"
        "{ \"m_SGVersion\": 1, \"m_Type\": \"UnityEditor.Rendering.Universal.ShaderGraph.UniversalTarget\", \"m_ObjectId\": \"target\", \"m_Datas\": [], \"m_ActiveSubTarget\": { \"m_Id\": \"sub\" },"
        " \"m_SurfaceType\": 0, \"m_AlphaMode\": 0, \"m_RenderFace\": 2, \"m_AlphaClip\": false }\n\n"
        "{ \"m_SGVersion\": 2, \"m_Type\": \"UnityEditor.Rendering.Universal.ShaderGraph.UniversalLitSubTarget\", \"m_ObjectId\": \"sub\", \"m_WorkflowMode\": 1, \"m_NormalDropOffSpace\": 0 }\n";
    if ( variant > 0 )
    {
        // a second target, the Built-in one, that renders both faces: the graph has the targets of two pipelines that differ
        graph = graph.ReplaceSubstr( "\"m_ActiveTargets\": [ { \"m_Id\": \"target\" } ]", "\"m_ActiveTargets\": [ { \"m_Id\": \"target\" }, { \"m_Id\": \"target2\" } ]" );
        graph += "\n{ \"m_SGVersion\": 1, \"m_Type\": \"UnityEditor.Rendering.BuiltIn.ShaderGraph.BuiltInTarget\", \"m_ObjectId\": \"target2\", \"m_ActiveSubTarget\": { \"m_Id\": \"sub2\" },"
                 " \"m_SurfaceType\": 0, \"m_AlphaMode\": 0, \"m_RenderFace\": 0, \"m_AlphaClip\": false }\n\n"
                 "{ \"m_SGVersion\": 2, \"m_Type\": \"UnityEditor.Rendering.BuiltIn.ShaderGraph.BuiltInLitSubTarget\", \"m_ObjectId\": \"sub2\", \"m_WorkflowMode\": 1, \"m_NormalDropOffSpace\": 0 }\n";
    }
    const TText material = YamlHeader + TText( "--- !u!21 &2100000\nMaterial:\n  serializedVersion: 6\n  m_ObjectHideFlags: 0\n  m_Name: Tinted\n  m_Shader: {fileID: -6465566751694194690, guid: " ) + GuidTintGraph +
                           ", type: 3}\n  m_ShaderKeywords: \n  m_LightmapFlags: 4\n  m_CustomRenderQueue: -1\n  m_SavedProperties:\n    serializedVersion: 3\n    m_TexEnvs: []\n    m_Floats: []\n"
                           "    m_Colors:\n    - _Tint: {r: 0.2, g: 0.4, b: 0.6, a: 1}\n";
    TText prop = YamlHeader;
    prop += "--- !u!1 &100\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 400}\n  - component: {fileID: 3300}\n  - component: {fileID: 2300}\n"
            "  m_Layer: 0\n  m_Name: Prop\n  m_IsActive: 1\n";
    prop += "--- !u!4 &400\nTransform:\n  m_GameObject: {fileID: 100}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
            "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    prop += "--- !u!33 &3300\nMeshFilter:\n  m_GameObject: {fileID: 100}\n  m_Mesh: {fileID: 10202, guid: 0000000000000000e000000000000000, type: 0}\n";
    prop += "--- !u!23 &2300\nMeshRenderer:\n  m_GameObject: {fileID: 100}\n  m_Enabled: 1\n  m_Materials:\n  - {fileID: 2100000, guid: " + TText( GuidTintedMaterial ) + ", type: 2}\n";
    CTestUnityProject project;
    project.AddFolder( "Assets", "c0000000000000000000000000000010" );
    project.AddText( "Assets/Shaders/Tint.shadergraph", GuidTintGraph, graph,
                     MakeMeta( GuidTintGraph, "ScriptedImporter:\n  internalIDToNameTable: []\n  externalObjects: {}\n  serializedVersion: 2\n  userData: \n"
                                              "  script: {fileID: 11500000, guid: 625f186215c104763be7675aa2d941aa, type: 3}\n" ) );
    project.AddText( "Assets/Materials/Tinted.mat", GuidTintedMaterial, material, MakeMeta( GuidTintedMaterial, "NativeFormatImporter:\n  externalObjects: {}\n  mainObjectFileID: 2100000\n  userData: \n" ) );
    project.AddText( "Assets/Prop.prefab", GuidTintedProp, prop, MakeMeta( GuidTintedProp, "PrefabImporter:\n  userData: \n" ) );
    const char* const guidUrpAsset = "c0000000000000000000000000000021";
    if ( 1 == variant )
    {
        project.AddText( "Assets/Pipeline/Urp.asset", guidUrpAsset,
                         YamlHeader + TText( "--- !u!114 &11400000\nMonoBehaviour:\n  m_ObjectHideFlags: 0\n  m_Name: Urp\n  m_EditorClassIdentifier: Unity.RenderPipelines.Universal.Runtime::UnityEngine.Rendering.Universal.UniversalRenderPipelineAsset\n  m_RendererDataList:\n  - {fileID: 0}\n" ),
                         MakeMeta( guidUrpAsset, "NativeFormatImporter:\n  mainObjectFileID: 11400000\n  userData: \n" ) );
        project.AddText( "ProjectSettings/GraphicsSettings.asset", "c0000000000000000000000000000022",
                         YamlHeader + TText( "--- !u!30 &1\nGraphicsSettings:\n  m_ObjectHideFlags: 0\n  m_CustomRenderPipeline: {fileID: 11400000, guid: " ) + guidUrpAsset + ", type: 2}\n",
                         MakeMeta( "c0000000000000000000000000000022", "NativeFormatImporter:\n  userData: \n" ) );
    }
    else
    if ( 2 == variant )
        project.AddText( "ProjectSettings/GraphicsSettings.asset", "c0000000000000000000000000000022",
                         YamlHeader + TText( "--- !u!30 &1\nGraphicsSettings:\n  m_ObjectHideFlags: 0\n  m_CustomRenderPipeline: {fileID: 0}\n" ),
                         MakeMeta( "c0000000000000000000000000000022", "NativeFormatImporter:\n  userData: \n" ) );
    else
    if ( 3 == variant )
        project.AddText( "Packages/manifest.json", "c0000000000000000000000000000023",
                         "{\n  \"dependencies\": {\n    \"com.unity.render-pipelines.high-definition\": \"14.0.8\",\n    \"com.unity.textmeshpro\": \"3.0.6\"\n  }\n}\n",
                         MakeMeta( "c0000000000000000000000000000023", "TextScriptImporter:\n  userData: \n" ) );
    return project.WritePackage( WorkDiskPath( packagePath ) );
}

bool
OpenPack( CAssetPackContext& context, const CORE::CString& source, const CORE::CString& id )
{
    CAssetPackManifest manifest;
    manifest.id = id;
    manifest.source = source;
    manifest.importer = "unity";
    manifest.intermediate = "/work/scenes/intermediate";
    return context.Open( manifest );
}

/** The whole import of an asset as the pipeline does it */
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

/** The message of the first report item of the kind with the text in the message, empty when there is none */
CORE::CString
FirstMessage( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                return entries[ e ].items[ i ].message;
    return CORE::CString::Empty;
}

UInt32
CountNodesWithExtra( const CAssetScene& scene, const char* name )
{
    UInt32 count = 0;
    for ( size_t n=0; n<scene.nodes.size(); ++n )
        if ( GUCEF_NULL != scene.nodes[ n ].extras.FindChild( name ) )
            ++count;
    return count;
}

/** The counts of a scene as one line each */
CORE::CString
Describe( const CAssetScene& scene )
{
    UInt32 colliders = 0;
    UInt32 instances = 0;
    for ( size_t n=0; n<scene.nodes.size(); ++n )
        colliders += (UInt32) scene.nodes[ n ].colliders.size();
    for ( size_t p=0; p<scene.prefabs.size(); ++p )
        instances += (UInt32) scene.prefabs[ p ].instances.size();
    return "nodes=" + CORE::UInt32ToString( (UInt32) scene.nodes.size() ) + "\nmeshes=" + CORE::UInt32ToString( (UInt32) scene.meshes.size() ) +
           "\nmaterials=" + CORE::UInt32ToString( (UInt32) scene.materials.size() ) + "\ntextures=" + CORE::UInt32ToString( (UInt32) scene.textures.size() ) +
           "\nlights=" + CORE::UInt32ToString( (UInt32) scene.lights.size() ) + "\nparticleSystems=" + CORE::UInt32ToString( (UInt32) scene.particleSystems.size() ) +
           "\ncolliders=" + CORE::UInt32ToString( colliders ) + "\ninstances=" + CORE::UInt32ToString( instances ) + "\n";
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** A cancellation check for the tests: says stop from its 'trigger'th poll on, or 'afterMs' milliseconds after its first poll */
struct SCancelAfter
{
    SCancelAfter( void ) : polls( 0 ), trigger( 0xFFFFFFFF ), afterMs( 0 ), firstPollTick( 0 ), firstStopTick( 0 ) {}
    UInt32 polls;
    UInt32 trigger;
    UInt32 afterMs;
    UInt64 firstPollTick;
    UInt64 firstStopTick;
};

static bool
CancelAfterPolls( void* context )
{
    SCancelAfter* state = static_cast< SCancelAfter* >( context );
    ++state->polls;
    if ( 0 == state->firstPollTick )
        state->firstPollTick = MT::PrecisionTickCount();
    bool stop = state->polls >= state->trigger;
    if ( !stop && state->afterMs > 0 )
        stop = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - state->firstPollTick ) >= (Float64) state->afterMs;
    if ( stop && 0 == state->firstStopTick )
        state->firstStopTick = MT::PrecisionTickCount();
    return stop;
}

void
PerformUnitySceneTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.Scenes" );

    bool written = false;
    GUCEF_TESTFW_TESTCASE( "Scenes: a package with a scene of thousands of prefab instances is written and indexed" )
    try
    {
        written = WriteScenePackage();
        ASSERT_TRUE( written );
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "/work/scenes/many.unitypackage", "scenespackage" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );
        ASSERT_TRUE( context.GetIndexSize( CUnityProject::GuidIndexName ) >= 5 );
        CORE::CString path;
        ASSERT_TRUE( context.TryResolve( CUnityProject::GuidIndexName, GuidCrate, path ) && path.EndsWith( "Assets/Prefabs/Crate.prefab" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Pack context: the files of a pack are found by name, case ignored, in the order of the pack, and the map is made once" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "/work/scenes/many.unitypackage", "scenesnames" ) );
        CORE::CString::StringVector found;
        ASSERT_TRUE( context.FindFilesByName( "CRATE.PREFAB", found ) && 1 == found.size() && found[ 0 ].EndsWith( "Assets/Prefabs/Crate.prefab" ) );
        ASSERT_TRUE( context.FindFilesByName( "crate.prefab", found ) && 1 == found.size() );
        ASSERT_TRUE( context.FindFilesByName( "Crate.prefab.meta", found ) && 1 == found.size() );
        ASSERT_FALSE( context.FindFilesByName( "nothing.fbx", found ) );
        ASSERT_TRUE( found.size() == 1 );     // a miss leaves the result as it was
        // a closed context has no files to find
        context.Close();
        ASSERT_FALSE( context.FindFilesByName( "crate.prefab", found ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene of 3000 prefab instances: every file is read once, the cube is made once, the counts are exact" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "/work/scenes/many.unitypackage", "scenescounts" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );

        // the reader straight, to count the files it reads and the source meshes it fetches
        CAssetScene scene;
        CConversionReport report;
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        importer.GetDefaultSettings( settings );
        scene.settings = settings;
        report.SelectAsset( "Assets/Scenes/Many.unity" );
        const CORE::CString vfsPath = context.ToVfsPath( "Assets/Scenes/Many.unity" );
        CUnityProject project( context, scene, report, vfsPath );
        CUnityMaterialReader materials( project );
        CUnityPrefabReader prefabs( project, materials );
        const UInt64 started = MT::PrecisionTickCount();
        ASSERT_TRUE( prefabs.ReadAsset( vfsPath ) );
        const Float64 elapsed = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - started );

        // the work does not grow with the instances: the scene and the prefab are read once, the cube is fetched once for
        // the renderers and once for the mesh colliders
        ASSERT_TRUE( 2 == project.GetYamlLoadCount() );
        ASSERT_TRUE( 0 == project.GetModelLoadCount() );
        ASSERT_TRUE( 2 == prefabs.GetSourceMeshCount() );
        // a generous bound as a guard against the work growing with the square of the instances; the counts above are the test
        ASSERT_TRUE( elapsed < 120000 );

        // the counts: a root with the camera object, the 3000 crates and the stand-ins of the instances of the missing prefab;
        // the mesh colliders of all crates share one collision mesh
        ASSERT_TRUE( 2 == scene.meshes.size() );
        ASSERT_TRUE( InstanceCount == scene.prefabs[ 0 ].instances.size() + 0 || InstanceCount + UnresolvedCount == scene.prefabs[ 0 ].instances.size() );
        UInt32 colliders = 0;
        UInt32 withMesh = 0;
        GUCEF::set< Int32 > collisionMeshes;
        for ( size_t n=0; n<scene.nodes.size(); ++n )
        {
            colliders += (UInt32) scene.nodes[ n ].colliders.size();
            withMesh += scene.nodes[ n ].mesh >= 0 ? 1 : 0;
            for ( size_t c=0; c<scene.nodes[ n ].colliders.size(); ++c )
                if ( scene.nodes[ n ].colliders[ c ].IsMeshShape() )
                    collisionMeshes.insert( scene.nodes[ n ].colliders[ c ].meshIndex );
        }
        ASSERT_TRUE( 2 * InstanceCount == colliders );
        ASSERT_TRUE( 1 == collisionMeshes.size() );
        const Int32 crate = scene.FindNode( "Crate (0)" );
        ASSERT_TRUE( crate >= 0 && 1 == collisionMeshes.size() && *collisionMeshes.begin() != scene.nodes[ crate ].mesh );
        ASSERT_TRUE( InstanceCount == withMesh );
        const Int32 first = scene.FindNode( "Crate (0)" );
        const Int32 last = scene.FindNode( "Crate (2999)" );
        ASSERT_TRUE( first >= 0 && last >= 0 );
        ASSERT_TRUE( last >= 0 && Near( scene.nodes[ last ].transform.position.x, 59.0f ) && Near( scene.nodes[ last ].transform.position.z, 49.0f ) );

        // the instances are counted in the report, those that could not be expanded are named
        const CORE::CString counted = FirstMessage( report, REPORTITEM_INFO, "prefab instance(s) met" );
        ASSERT_TRUE( counted.HasSubstr( "3002 prefab instance(s) met, 3000 expanded, 2 unresolved" ) >= 0 );
        ASSERT_TRUE( CountItems( report, REPORTITEM_WARNING, "which is not in the package: an empty node stands in for it" ) >= 1 );
        // the stand-in takes the name its modifications give it, made unique like the others
        const Int32 standIn = scene.FindNode( "Crate (0) 1" );
        ASSERT_TRUE( standIn >= 0 && scene.nodes[ standIn ].mesh < 0 && scene.nodes[ standIn ].colliders.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene components: the camera, the audio listener and the script are kept with their properties, the scene settings with the scene" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "/work/scenes/many.unitypackage", "scenescomponents" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Many.unity", scene, report ) );

        const Int32 view = scene.FindNode( "Main View" );
        ASSERT_TRUE( view >= 0 );
        if ( view >= 0 )
        {
            const CORE::CDataNode& extras = scene.nodes[ view ].extras;
            const CORE::CDataNode* camera = extras.FindChild( "camera" );
            ASSERT_TRUE( GUCEF_NULL != camera );
            if ( GUCEF_NULL != camera )
            {
                ASSERT_TRUE( Near( camera->GetAttributeValueOrChildValueByName( "fieldOfView" ).AsFloat32( 0.0f, true ), 42.0f ) );
                ASSERT_TRUE( Near( camera->GetAttributeValueOrChildValueByName( "nearClip" ).AsFloat32( 0.0f, true ), 0.5f ) );
                ASSERT_TRUE( Near( camera->GetAttributeValueOrChildValueByName( "farClip" ).AsFloat32( 0.0f, true ), 250.0f ) );
                ASSERT_FALSE( camera->GetAttributeValueOrChildValueByName( "orthographic" ).AsBool( true, true ) );
            }
            const CORE::CDataNode* components = extras.FindChild( "components" );
            ASSERT_TRUE( GUCEF_NULL != components && 3 == components->GetNrOfDirectChildNodes() );
            bool foundScript = false;
            if ( GUCEF_NULL != components )
            {
                CORE::CDataNode::const_iterator i = components->ConstBegin();
                while ( i != components->ConstEnd() )
                {
                    if ( "MonoBehaviour" == (*i)->GetAttributeValueOrChildValueByName( "type" ).AsString() )
                    {
                        foundScript = true;
                        ASSERT_TRUE( (*i)->GetAttributeValueOrChildValueByName( "script" ).AsString().EndsWith( "Assets/Scripts/Mover.cs" ) );
                        const CORE::CDataNode* properties = (*i)->FindChild( "properties" );
                        ASSERT_TRUE( GUCEF_NULL != properties && "hello" == properties->GetAttributeValueOrChildValueByName( "title" ).AsString() );
                    }
                    ++i;
                }
            }
            ASSERT_TRUE( foundScript );
        }
        ASSERT_TRUE( 1 == CountNodesWithExtra( scene, "camera" ) );

        // nothing of the components is left out without a word in the report
        ASSERT_TRUE( FirstMessage( report, REPORTITEM_APPROXIMATION, "MonoBehaviour components have no element in the intermediate" ).Length() > 0 );
        ASSERT_TRUE( FirstMessage( report, REPORTITEM_APPROXIMATION, "AudioListener components have no element in the intermediate" ).Length() > 0 );

        // the scene settings are with the scene, the references in them given as paths of the package
        const CORE::CDataNode* facts = scene.extras.FindChild( CUnityProject::SettingsName );
        const CORE::CDataNode* sceneSettings = GUCEF_NULL != facts ? facts->FindChild( "sceneSettings" ) : GUCEF_NULL;
        const CORE::CDataNode* render = GUCEF_NULL != sceneSettings ? sceneSettings->FindChild( "RenderSettings" ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != render );
        if ( GUCEF_NULL != render )
        {
            ASSERT_TRUE( 1 == render->GetAttributeValueOrChildValueByName( "m_Fog" ).AsInt32( 0, true ) );
            const CORE::CDataNode* skybox = render->FindChild( "m_SkyboxMaterial" );
            ASSERT_TRUE( GUCEF_NULL != skybox && skybox->GetAttributeValueOrChildValueByName( "path" ).AsString().EndsWith( "Assets/Scripts/Mover.cs" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Prefab Animator: the node carries the path of the graph of its controller, the root motion, the culling mode and the avatar" )
    try
    {
        ASSERT_TRUE( WriteAnimatorPackage() );
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "/work/scenes/animator.unitypackage", "prefabanimator" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Hero.prefab", scene, report ) );
        const Int32 hero = scene.FindNode( "Hero" );
        ASSERT_TRUE( hero >= 0 );
        if ( hero >= 0 )
        {
            const CORE::CDataNode* animator = scene.nodes[ hero ].extras.FindChild( "animator" );
            ASSERT_TRUE( GUCEF_NULL != animator );
            if ( GUCEF_NULL != animator )
            {
                // the controller is named by its m_Name, in the folder of its file
                ASSERT_TRUE( CAssetAnimationGraphExporter::PredictGraphPath( CORE::CString::Empty, "Assets/Controllers/Hero Controller.controller", "Locomotion" ) ==
                             animator->GetAttributeValueOrChildValueByName( "animationGraph" ).AsString() );
                ASSERT_TRUE( animator->GetAttributeValueOrChildValueByName( "animationGraph" ).AsString().EndsWith( ".animgraphs/Locomotion.animgraph.json" ) );
                ASSERT_TRUE( animator->GetAttributeValueOrChildValueByName( "applyRootMotion" ).AsBool( false, true ) );
                ASSERT_TRUE( 1 == animator->GetAttributeValueOrChildValueByName( "cullingMode" ).AsInt32( 0, true ) );
            }
        }
        bool dependsOnController = false;
        for ( size_t r=0; r<scene.references.size(); ++r )
            if ( scene.references[ r ].target.EndsWith( "Hero Controller.controller" ) )
                dependsOnController = true;
        ASSERT_TRUE( dependsOnController );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Prefab WindZone: the zone is a wind source of the scene with the strength of the main wind, the gusts of the pulse, the radius of a spherical zone; the turbulence is named as skipped" )
    try
    {
        ASSERT_TRUE( WriteWindPackage() );
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "/work/scenes/wind.unitypackage", "prefabwind" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );
        CAssetScene gale;
        CConversionReport galeReport;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Gale.prefab", gale, galeReport ) );
        const CORE::CDataNode* sources = gale.extras.FindChild( "wind" );
        ASSERT_TRUE( GUCEF_NULL != sources && 1 == sources->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != sources && 1 == sources->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode* source = sources->GetFirstChild();
            ASSERT_TRUE( gale.FindNode( "Gale" ) == source->GetAttributeValueOrChildValueByName( "node" ).AsInt32( -1 ) );
            ASSERT_TRUE( 2.0f == source->GetAttributeValueOrChildValueByName( "strength" ).AsFloat32( 0.0f ) );
            ASSERT_TRUE( 0.2f == source->GetAttributeValueOrChildValueByName( "speed" ).AsFloat32( 0.0f ) );
            ASSERT_TRUE( 0.75f == source->GetAttributeValueOrChildValueByName( "minGust" ).AsFloat32( 0.0f ) && 1.25f == source->GetAttributeValueOrChildValueByName( "maxGust" ).AsFloat32( 0.0f ) );
            ASSERT_TRUE( 30.0f == source->GetAttributeValueOrChildValueByName( "radius" ).AsFloat32( 0.0f ) && source->GetAttributeValueOrChildValueByName( "pointWind" ).AsBool( false, true ) );
            ASSERT_TRUE( 0.5f == source->GetAttributeValueOrChildValueByName( "turbulence" ).AsFloat32( 0.0f ) );
        }
        ASSERT_TRUE( FirstMessage( galeReport, REPORTITEM_SKIPPED, "turbulence" ).IsNULLOrEmpty() == false );
        // a directional zone without turbulence: radius 0, no point wind, a pulse magnitude above 1 gives no negative gust
        CAssetScene breeze;
        CConversionReport breezeReport;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Breeze.prefab", breeze, breezeReport ) );
        const CORE::CDataNode* breezeSources = breeze.extras.FindChild( "wind" );
        ASSERT_TRUE( GUCEF_NULL != breezeSources && 1 == breezeSources->GetNrOfDirectChildNodes() );
        if ( GUCEF_NULL != breezeSources && 1 == breezeSources->GetNrOfDirectChildNodes() )
        {
            const CORE::CDataNode* source = breezeSources->GetFirstChild();
            ASSERT_TRUE( 0.0f == source->GetAttributeValueOrChildValueByName( "radius" ).AsFloat32( 1.0f ) && !source->GetAttributeValueOrChildValueByName( "pointWind" ).AsBool( true, true ) );
            ASSERT_TRUE( 0.0f == source->GetAttributeValueOrChildValueByName( "minGust" ).AsFloat32( 1.0f ) && 3.0f == source->GetAttributeValueOrChildValueByName( "maxGust" ).AsFloat32( 0.0f ) );
        }
        ASSERT_TRUE( FirstMessage( breezeReport, REPORTITEM_SKIPPED, "turbulence" ).IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Shader Graph material: a .mat that uses a .shadergraph of the project is lowered through the importer to a material graph of the scene with the colour of the material as its parameter" )
    try
    {
        ASSERT_TRUE( WriteGraphPackage() );
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "/work/scenes/tinted.unitypackage", "shadergraphmaterial" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Prop.prefab", scene, report ) );
        ASSERT_TRUE( 1 == scene.materialGraphs.size() );
        ASSERT_TRUE( FirstMessage( report, REPORTITEM_INFO, "is lowered to the material graph" ).IsNULLOrEmpty() == false );
        ASSERT_TRUE( FirstMessage( report, REPORTITEM_WARNING, "is not lowered" ).IsNULLOrEmpty() );
        const CORE::CDataNode* extension = GUCEF_NULL;
        for ( size_t m=0; m<scene.materials.size() && GUCEF_NULL == extension; ++m )
            extension = scene.materials[ m ].extensions.FindChild( "GUCEF_material_graph" );
        ASSERT_TRUE( GUCEF_NULL != extension );
        if ( GUCEF_NULL != extension && 1 == scene.materialGraphs.size() )
        {
            ASSERT_TRUE( scene.materialGraphs[ 0 ].outputs.end() != scene.materialGraphs[ 0 ].outputs.find( "baseColor" ) && scene.materialGraphs[ 0 ].outputs.end() != scene.materialGraphs[ 0 ].outputs.find( "roughness" ) );
            ASSERT_TRUE( CORE::CString( "unity" ) == scene.materialGraphs[ 0 ].source );
            const CORE::CDataNode* parameters = extension->FindChild( "parameters" );
            ASSERT_TRUE( GUCEF_NULL != parameters );
            CORE::CDataNode::TVariantVector values;
            ASSERT_TRUE( GUCEF_NULL != parameters && parameters->GetValuesOfChildByName( "_Tint", values ) && 4 == values.size() );
            if ( 4 == values.size() )
            {
                // the colour of the material is sRGB, the parameter is linear
                ASSERT_TRUE( fabsf( CUnityMaterialReader::SrgbToLinear( 0.2f ) - values[ 0 ].AsFloat32() ) < 1.0e-5f && fabsf( CUnityMaterialReader::SrgbToLinear( 0.6f ) - values[ 2 ].AsFloat32() ) < 1.0e-5f );
                ASSERT_TRUE( fabsf( 1.0f - values[ 3 ].AsFloat32() ) < 1.0e-5f );
            }
            ASSERT_TRUE( GUCEF_NULL != extension->FindChild( "textureBindings" ) );
            CORE::CString problem;
            ASSERT_TRUE( scene.materialGraphs[ 0 ].Validate( problem ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render pipeline: the pipeline asset of the project settings, none in the settings, the packages of the manifest and nothing at all decide which target of a graph with the targets of two pipelines runs" )
    try
    {
        // variant: the pack content, then whether the graph is lowered, whether the surface is double sided and the part of the refusal
        const struct { UInt32 variant; bool lowered; bool twoSided; const char* refusal; const char* pipeline; } cases[] =
        {
            { 1, true, false, "", "urp" },          // GraphicsSettings.asset names a URP asset: the Universal target (front faces) runs
            { 2, true, true, "", "builtin" },       // GraphicsSettings.asset without a pipeline: the Built-in target (both faces) runs
            { 3, false, false, "has no target in the graph", "hdrp" },     // the manifest has HDRP: the graph has no HD target
            { 4, false, false, "differ in", "" }    // nothing tells: the targets differ and are refused
        };
        for ( UInt32 c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            const CORE::CString packagePath = CORE::CString( "scenes/pipeline" ) + CORE::UInt32ToString( cases[ c ].variant ) + ".unitypackage";
            ASSERT_TRUE( WriteGraphPackage( packagePath.C_String(), cases[ c ].variant ) );
            CAssetPackContext context;
            ASSERT_TRUE( OpenPack( context, "/work/" + packagePath, CORE::CString( "pipeline" ) + CORE::UInt32ToString( cases[ c ].variant ) ) );
            CUnityImporter importer;
            ASSERT_TRUE( importer.IndexPack( context ) );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportScene( context, importer, "Assets/Prop.prefab", scene, report ) );
            if ( cases[ c ].lowered )
            {
                ASSERT_TRUE( 1 == scene.materialGraphs.size() );
                if ( 1 == scene.materialGraphs.size() )
                    ASSERT_TRUE( cases[ c ].twoSided == scene.materialGraphs[ 0 ].twoSided );
            }
            else
            {
                ASSERT_TRUE( scene.materialGraphs.empty() );
                ASSERT_TRUE( FirstMessage( report, REPORTITEM_WARNING, cases[ c ].refusal ).IsNULLOrEmpty() == false );
            }
            if ( 0 != cases[ c ].pipeline[ 0 ] )
                ASSERT_TRUE( FirstMessage( report, REPORTITEM_INFO, CORE::CString( "the render pipeline of the project is " ) + cases[ c ].pipeline ).IsNULLOrEmpty() == false );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Scene conversion is repeatable: the same package gives the same counts twice, with the instances of one prefab sharing its mesh" )
    try
    {
        ASSERT_TRUE( written );
        CORE::CString first;
        CORE::CString second;
        for ( UInt32 run=0; run<2; ++run )
        {
            CAssetPackContext context;
            ASSERT_TRUE( OpenPack( context, "/work/scenes/many.unitypackage", "scenesrepeat" ) );
            CUnityImporter importer;
            ASSERT_TRUE( importer.IndexPack( context ) );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Many.unity", scene, report ) );
            ( 0 == run ? first : second ) = Describe( scene );
        }
        ASSERT_TRUE( first == second );
        ASSERT_TRUE( first.HasSubstr( "meshes=2\n" ) >= 0 );
        ASSERT_TRUE( first.HasSubstr( "colliders=6000\n" ) >= 0 );
        ASSERT_TRUE( first.HasSubstr( "instances=3002\n" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cancellation: a scene of 3000 instances stops within a second of the cancel, nothing of it is stored, and an uncancelled run still converts" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        ASSERT_TRUE( OpenPack( context, "/work/scenes/many.unitypackage", "scenescancel" ) );
        CUnityImporter importer;
        ASSERT_TRUE( importer.IndexPack( context ) );

        // the reader straight: the check says stop from its 40th poll on; the reader ends at its next poll with nothing read
        {
            SCancelAfter cancel;
            cancel.trigger = 40;
            CAssetScene scene;
            CConversionReport report;
            CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
            importer.GetDefaultSettings( settings );
            scene.settings = settings;
            report.SelectAsset( "Assets/Scenes/Many.unity" );
            report.SetCancellationCheck( &CancelAfterPolls, &cancel );
            const CORE::CString vfsPath = context.ToVfsPath( "Assets/Scenes/Many.unity" );
            CUnityProject project( context, scene, report, vfsPath );
            CUnityMaterialReader materials( project );
            CUnityPrefabReader prefabs( project, materials );
            ASSERT_FALSE( prefabs.ReadAsset( vfsPath ) );
            ASSERT_TRUE( cancel.polls >= cancel.trigger && cancel.polls <= cancel.trigger + 8 );
            ASSERT_TRUE( scene.prefabs.empty() );
        }

        // the pipeline: the check says stop 100 ms after its first poll; the conversion ends within a second of that, is reported as cancelled
        // and skipped, and writes no glTF file and no cache entry
        {
            TAssetExporterPtr exporter;
            ASSERT_TRUE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetExporter( "gltf", exporter ) );
            TAssetImporterPtr importerPtr;
            ASSERT_TRUE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unity", importerPtr ) );
            CAssetPackManifest manifest;
            manifest.id = "scenescancel";
            manifest.title = manifest.id;
            manifest.importer = "unity";
            manifest.exporter = "gltf";
            manifest.source = "/work/scenes/many.unitypackage";
            manifest.intermediate = "/work/scenes/cancel-intermediate";
            manifest.output = "/work/scenes/cancel-out";
            CAssetPackContext packContext;
            ASSERT_TRUE( packContext.Open( manifest ) && importerPtr->IndexPack( packContext ) );
            CTextureBaker baker( CVfsPaths::Join( manifest.GetIntermediatePath(), "textures" ) );
            CAssetConversionJob job;
            job.manifest = &manifest;
            job.context = &packContext;
            job.baker = &baker;
            job.importer = importerPtr;
            job.exporter = exporter;
            job.assetPath = "Assets/Scenes/Many.unity";
            SCancelAfter cancel;
            cancel.trigger = 0xFFFFFFFF;
            cancel.afterMs = 100;
            job.report.SetCancellationCheck( &CancelAfterPolls, &cancel );
            const UInt64 started = MT::PrecisionTickCount();
            const bool converted = CAssetPipeline::ConvertAsset( job );
            const UInt64 ended = MT::PrecisionTickCount();
            if ( 0 != cancel.firstStopTick )
            {
                // the scene took longer than the delay: the cancel was seen, and it was seen quickly
                ASSERT_FALSE( converted );
                ASSERT_TRUE( job.report.IsCancelled() && !job.converted && !job.cached );
                ASSERT_TRUE( MT::PrecisionTimerTicksToMs( ended - cancel.firstStopTick ) < 1000.0 );
                const CConversionReportEntry* entry = job.report.FindEntry( job.assetPath );
                ASSERT_TRUE( GUCEF_NULL != entry && entry->skipped && !entry->HasErrors() );
                ASSERT_TRUE( ACTIVITYACTION_SKIPPED == job.activity.action && ACTIVITYREASON_CANCELLED == job.activity.reason );
                VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
                ASSERT_FALSE( vfs.FileExists( CAssetCacheEntry::GetEntryPath( manifest.GetIntermediatePath(), job.assetPath ) ) );
                ASSERT_FALSE( vfs.FileExists( CVfsPaths::Join( manifest.GetIntermediatePath(), "Assets/Scenes/Many.gltf" ) ) );
            }
            else
            {
                // the whole scene was faster than the delay: the cancel never came, the conversion is complete
                ASSERT_TRUE( converted && job.converted );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cancellation test: the scene converted in " << MT::PrecisionTimerTicksToMs( ended - started ) << " ms, before the cancel was due" );
            }
        }

        // a conversion that is never cancelled is not touched by the check
        {
            CAssetScene scene;
            CConversionReport report;
            SCancelAfter never;
            never.trigger = 0xFFFFFFFF;
            report.SetCancellationCheck( &CancelAfterPolls, &never );
            CUnityImporter again;
            ASSERT_TRUE( again.IndexPack( context ) );
            scene.name = "Many";
            CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
            again.GetDefaultSettings( settings );
            scene.settings = settings;
            report.SelectAsset( "Assets/Scenes/Many.unity" );
            ASSERT_TRUE( again.Import( context.ToVfsPath( "Assets/Scenes/Many.unity" ), context, scene, report ) );
            ASSERT_TRUE( never.polls > 0 && 0 == never.firstStopTick && 2 == scene.meshes.size() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cache: an asset that converted and was stored is a cache hit the next time, and one that was changed is converted again" )
    try
    {
        ASSERT_TRUE( written );
        TAssetExporterPtr exporter;
        TAssetImporterPtr importerPtr;
        ASSERT_TRUE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetExporter( "gltf", exporter ) );
        ASSERT_TRUE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unity", importerPtr ) );
        CAssetPackManifest manifest;
        manifest.id = "scenescache";
        manifest.title = manifest.id;
        manifest.importer = "unity";
        manifest.exporter = "gltf";
        manifest.source = "/work/scenes/many.unitypackage";
        manifest.intermediate = "/work/scenes/cache-intermediate";
        manifest.output = "/work/scenes/cache-out";
        CAssetPackContext packContext;
        ASSERT_TRUE( packContext.Open( manifest ) && importerPtr->IndexPack( packContext ) );
        CTextureBaker baker( CVfsPaths::Join( manifest.GetIntermediatePath(), "textures" ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString entryPath = CAssetCacheEntry::GetEntryPath( manifest.GetIntermediatePath(), "Assets/Prefabs/Crate.prefab" );

        CAssetConversionJob first;
        first.manifest = &manifest;
        first.context = &packContext;
        first.baker = &baker;
        first.importer = importerPtr;
        first.exporter = exporter;
        first.assetPath = "Assets/Prefabs/Crate.prefab";
        ASSERT_TRUE( CAssetPipeline::ConvertAsset( first ) && first.converted && !first.cached );
        ASSERT_FALSE( vfs.FileExists( entryPath ) );
        ASSERT_TRUE( CAssetPipeline::StoreCacheEntry( first ) && vfs.FileExists( entryPath ) );

        CAssetConversionJob second = first;
        second.report = CConversionReport();
        ASSERT_TRUE( CAssetPipeline::ConvertAsset( second ) && second.cached && !second.converted );

        // a job that is cancelled stores nothing
        CAssetConversionJob cancelled = first;
        cancelled.report = CConversionReport();
        cancelled.converted = true;
        cancelled.report.SelectAsset( cancelled.assetPath );
        cancelled.report.SetCancelled();
        ASSERT_FALSE( CAssetPipeline::StoreCacheEntry( cancelled ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

}

/*-------------------------------------------------------------------------*/
