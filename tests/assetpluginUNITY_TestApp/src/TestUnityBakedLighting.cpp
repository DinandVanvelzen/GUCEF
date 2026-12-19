/*
 *  assetpluginUNITY_TestApp: Tests of the baked lighting of a Unity scene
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

#include "AssetConverterLib_CAssetScene.h"
#include "assetpluginUNITY_CUnityYamlReader.h"
#include "assetpluginUNITY_CUnitySerializedFileReader.h"
#include "assetpluginUNITY_CUnityLightingDataReader.h"
#include "assetpluginUNITY_CUnityBakedLightingConverter.h"

#include "TestUnitySupport.h"
#include "TestUnitySerializedFile.h"
#include "TestUnityBakedLighting.h"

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

const char* const GuidColour0 = "aa000000000000000000000000000001";
const char* const GuidDir0 = "aa000000000000000000000000000002";
const char* const GuidColour1 = "aa000000000000000000000000000003";
const char* const GuidMask1 = "aa000000000000000000000000000004";

/** The ambient probe in the text form of the editor: "sh[ 0]" with a padded single digit, "sh[10]" */
CORE::CString
AmbientText( void )
{
    CORE::CString text = "  m_BakedAmbientProbeInLinear:\n";
    for ( UInt32 i=0; i<27; ++i )
        text += CORE::CString( "    sh[" ) + ( i < 10 ? " " : "" ) + CORE::UInt32ToString( i ) + "]: " + CORE::UInt32ToString( i ) + ".5\n";
    return text;
}

/** The text of a LightingDataAsset with 2 lightmaps (the first directional, the second with a shadow mask), 4 renderers, 2 lights, one baked probe and the probes of 2 cells */
CORE::CString
LightingText( void )
{
    CORE::CString text = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n--- !u!1120 &112000000\nLightingDataAsset:\n  m_Name: \n  m_Scene: {fileID: 0}\n  m_Lightmaps:\n";
    text += CORE::CString( "  - m_Lightmap: {fileID: 2800000, guid: " ) + GuidColour0 + ", type: 3}\n";
    text += CORE::CString( "    m_DirLightmap: {fileID: 2800000, guid: " ) + GuidDir0 + ", type: 3}\n";
    text += "    m_ShadowMask: {fileID: 0}\n";
    text += CORE::CString( "  - m_Lightmap: {fileID: 2800000, guid: " ) + GuidColour1 + ", type: 3}\n";
    text += "    m_DirLightmap: {fileID: 0}\n";
    text += CORE::CString( "    m_ShadowMask: {fileID: 2800000, guid: " ) + GuidMask1 + ", type: 3}\n";
    text += "  m_LightProbes: {fileID: 25800000}\n  m_LightmapsMode: 1\n";
    text += AmbientText();
    text += "  m_LightmappedRendererData:\n";
    text += "  - uvMesh: {fileID: 0}\n    lightmapIndex: 0\n    lightmapIndexDynamic: 65535\n    lightmapST: {x: 0.5, y: 0.25, z: 0.125, w: 0.5}\n    lightmapSTDynamic: {x: 1, y: 1, z: 0, w: 0}\n";
    text += "  - uvMesh: {fileID: 0}\n    lightmapIndex: 1\n    lightmapIndexDynamic: 65535\n    lightmapST: {x: 1, y: 1, z: 0, w: 0}\n    lightmapSTDynamic: {x: 1, y: 1, z: 0, w: 0}\n";
    text += "  - uvMesh: {fileID: 0}\n    lightmapIndex: 65535\n    lightmapIndexDynamic: 65535\n    lightmapST: {x: 1, y: 1, z: 0, w: 0}\n    lightmapSTDynamic: {x: 1, y: 1, z: 0, w: 0}\n";
    text += "  - uvMesh: {fileID: 0}\n    lightmapIndex: 0\n    lightmapIndexDynamic: 65535\n    lightmapST: {x: 0.25, y: 0.25, z: 0.5, w: 0.5}\n    lightmapSTDynamic: {x: 1, y: 1, z: 0, w: 0}\n";
    text += "  m_LightmappedRendererDataIDs:\n";
    text += "  - targetObject: 1001\n    targetPrefab: 0\n  - targetObject: 1002\n    targetPrefab: 0\n  - targetObject: 1003\n    targetPrefab: 0\n  - targetObject: 1004\n    targetPrefab: 77\n";
    text += "  m_Lights:\n  - targetObject: 2001\n    targetPrefab: 0\n  - targetObject: 2002\n    targetPrefab: 0\n";
    text += "  m_LightBakingOutputs:\n";
    text += "  - probeOcclusionLightIndex: 0\n    occlusionMaskChannel: 2\n    lightmapBakeMode:\n      lightmapBakeType: 1\n      mixedLightingMode: 2\n    isBaked: 1\n";
    text += "  - probeOcclusionLightIndex: -1\n    occlusionMaskChannel: -1\n    lightmapBakeMode:\n      lightmapBakeType: 2\n      mixedLightingMode: 0\n    isBaked: 1\n";
    text += "  m_BakedReflectionProbeCubemaps:\n  - {fileID: 8900000, guid: aa000000000000000000000000000009, type: 3}\n";
    text += "  m_BakedReflectionProbes:\n  - targetObject: 3001\n    targetPrefab: 0\n";
    text += "  m_EnlightenSceneMapping:\n    m_Renderers:\n    - renderer: {fileID: 1001}\n";
    text += "--- !u!258 &25800000\nLightProbes:\n  m_Name: \n  m_Data:\n    m_Tetrahedralization:\n      m_Tetrahedra:\n";
    text += "      - indices[0]: 0\n        indices[1]: 1\n        indices[2]: 2\n        indices[3]: 3\n        neighbors[0]: -1\n        neighbors[1]: 1\n        neighbors[2]: -1\n        neighbors[3]: -1\n";
    text += "        matrix:\n          e00: 0.01\n          e01: 0\n          e02: 0\n          e03: 0\n          e10: 0\n          e11: 0.005\n          e12: 0\n          e13: 0\n          e20: 0\n          e21: 0\n          e22: 0.25\n          e23: 0.5\n";
    text += "      - indices[0]: 1\n        indices[1]: 2\n        indices[2]: 3\n        indices[3]: 4\n        neighbors[0]: 0\n        neighbors[1]: -1\n        neighbors[2]: -1\n        neighbors[3]: -1\n";
    text += "        matrix:\n          e00: 1\n          e01: 2\n          e02: 3\n          e03: 4\n          e10: 5\n          e11: 6\n          e12: 7\n          e13: 8\n          e20: 9\n          e21: 10\n          e22: 11\n          e23: 12\n";
    text += "      m_HullRays:\n      - {x: 0, y: 1, z: 0}\n    m_Positions:\n";
    for ( UInt32 p=0; p<5; ++p )
        text += CORE::CString( "    - {x: " ) + CORE::UInt32ToString( p ) + ", y: " + CORE::UInt32ToString( p * 2 ) + ", z: -" + CORE::UInt32ToString( p ) + "}\n";
    text += "  m_BakedCoefficients:\n";
    for ( UInt32 p=0; p<5; ++p )
    {
        text += "  -\n";
        for ( UInt32 i=0; i<27; ++i )
            text += CORE::CString( "    sh[" ) + ( i < 10 ? " " : "" ) + CORE::UInt32ToString( i ) + "]: " + CORE::UInt32ToString( p * 27 + i ) + "\n";
    }
    return text;
}

bool
ParseText( const CORE::CString& text, CUnityYamlFile& file )
{
    CORE::CString problem;
    return CUnityYamlReader::Parse( text, file, problem );
}

/** A scene of 6 nodes: the renderers 1001..1004 are nodes 1..4 (node 4 has a mesh), the lights 2001 and 2002 sit on nodes 5 and 0 */
void
BuildScene( CAssetScene& scene )
{
    scene.AddNode( "Root" );
    for ( UInt32 n=1; n<=4; ++n )
        scene.AddNode( CORE::CString( "Renderer" ) + CORE::UInt32ToString( n ), 0 );
    scene.AddNode( "SunNode", 0 );
    scene.meshes.push_back( CAssetMesh() );
    scene.nodes[ 4 ].mesh = 0;
    CAssetLight sun;
    sun.type = LIGHTTYPE_DIRECTIONAL;
    scene.lights.push_back( sun );
    CAssetLight lamp;
    scene.lights.push_back( lamp );
    scene.nodes[ 5 ].light = 0;
    scene.nodes[ 0 ].light = 1;
}

CUnityBakedLightingConverter::TObjectNodeMap
MakeObjectNodes( void )
{
    CUnityBakedLightingConverter::TObjectNodeMap nodes;
    nodes[ 1001 ] = 1; nodes[ 1002 ] = 2; nodes[ 1003 ] = 3; nodes[ 1004 ] = 4;
    nodes[ 2001 ] = 5; nodes[ 2002 ] = 0;
    return nodes;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityBakedLightingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "BakedLighting: the reader gives the lightmaps, the renderers with their identifiers, the lights, the ambient probe, the probes and what is not converted" )
    try
    {
        CUnityYamlFile file;
        ASSERT_TRUE( ParseText( LightingText(), file ) );
        CUnityLightingData lighting;
        CUnityLightProbes probes;
        CORE::CString problem;
        ASSERT_TRUE( CUnityLightingDataReader::Read( file, lighting, probes, problem ) );

        ASSERT_TRUE( 2 == lighting.lightmaps.size() && 1 == lighting.lightmapsMode );
        ASSERT_TRUE( CORE::CString( GuidColour0 ) == lighting.lightmaps[ 0 ].lightmap.guid && CORE::CString( GuidDir0 ) == lighting.lightmaps[ 0 ].dirLightmap.guid && lighting.lightmaps[ 0 ].shadowMask.IsNull() );
        ASSERT_TRUE( lighting.lightmaps[ 1 ].dirLightmap.IsNull() && CORE::CString( GuidMask1 ) == lighting.lightmaps[ 1 ].shadowMask.guid );
        ASSERT_TRUE( lighting.hasAmbientProbe && Near( 0.5f, lighting.bakedAmbientProbe[ 0 ] ) && Near( 12.5f, lighting.bakedAmbientProbe[ 12 ] ) && Near( 26.5f, lighting.bakedAmbientProbe[ 26 ] ) );

        ASSERT_TRUE( 4 == lighting.renderers.size() && 3 == lighting.GetLightmappedRendererCount() );
        ASSERT_TRUE( 1001 == lighting.renderers[ 0 ].targetObject && 0 == lighting.renderers[ 0 ].lightmapIndex && Near( 0.25f, lighting.renderers[ 0 ].lightmapST[ 1 ] ) && Near( 0.125f, lighting.renderers[ 0 ].lightmapST[ 2 ] ) );
        ASSERT_TRUE( 65535 == lighting.renderers[ 2 ].lightmapIndex && 77 == lighting.renderers[ 3 ].targetPrefab );

        ASSERT_TRUE( 2 == lighting.lights.size() && 2001 == lighting.lights[ 0 ].targetObject && 2 == lighting.lights[ 0 ].occlusionMaskChannel );
        ASSERT_TRUE( 1 == lighting.lights[ 0 ].lightmapBakeType && 2 == lighting.lights[ 0 ].mixedLightingMode && lighting.lights[ 0 ].isBaked && 2 == lighting.lights[ 1 ].lightmapBakeType );
        ASSERT_TRUE( 1 == lighting.bakedReflectionProbeCubemaps.size() && 3001 == lighting.bakedReflectionProbeObjects[ 0 ] );
        ASSERT_TRUE( lighting.notes.GetAttributeValueOrChildValueByName( "m_EnlightenSceneMapping" ).AsBool( false ) );

        ASSERT_TRUE( 5 == probes.GetProbeCount() && 2 == probes.GetCellCount() && 135 == probes.coefficients.size() && 24 == probes.tetraMatrices.size() && 3 == probes.hullRays.size() );
        ASSERT_TRUE( 4 == probes.positions[ 12 ] && 8 == probes.positions[ 13 ] && -4 == probes.positions[ 14 ] && 27 == probes.coefficients[ 27 ] );
        ASSERT_TRUE( 1 == probes.tetrahedra[ 1 ] && -1 == probes.tetrahedra[ 4 ] && 1 == probes.tetrahedra[ 5 ] && 4 == probes.tetrahedra[ 11 ] && 0 == probes.tetrahedra[ 12 ] );
        ASSERT_TRUE( Near( 0.5f, probes.tetraMatrices[ 11 ] ) && Near( 0.25f, probes.tetraMatrices[ 10 ] ) && Near( 12.0f, probes.tetraMatrices[ 23 ] ) && Near( 4.0f, probes.tetraMatrices[ 15 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: the reader refuses a file without lighting data, data and identifiers that differ in number and probes that do not add up" )
    try
    {
        CUnityLightingData lighting;
        CUnityLightProbes probes;
        CORE::CString problem;

        CUnityYamlFile none;
        ASSERT_TRUE( ParseText( "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n--- !u!1 &1\nGameObject:\n  m_Name: A\n", none ) );
        ASSERT_FALSE( CUnityLightingDataReader::Read( none, lighting, probes, problem ) );
        ASSERT_TRUE( problem.Length() > 0 );

        const CORE::CString full = LightingText();
                CUnityYamlFile mismatch;
        ASSERT_TRUE( ParseText( full.ReplaceSubstr( "  m_LightmappedRendererDataIDs:\n  - targetObject: 1001\n    targetPrefab: 0\n", "  m_LightmappedRendererDataIDs:\n" ), mismatch ) );
        ASSERT_FALSE( CUnityLightingDataReader::Read( mismatch, lighting, probes, problem ) );

        // a position too many for the coefficients
        CUnityYamlFile extra;
        ASSERT_TRUE( ParseText( full.ReplaceSubstr( "    m_Positions:\n", "    m_Positions:\n    - {x: 9, y: 9, z: 9}\n" ), extra ) );
        ASSERT_FALSE( CUnityLightingDataReader::Read( extra, lighting, probes, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: a binary file gives the same ambient probe, the fixed array as the members sh[0] to sh[26]" )
    try
    {
        GUCEF::vector< CORE::CString > names;
        for ( UInt32 i=0; i<27; ++i )
            names.push_back( CORE::CString( "sh[" ) + CORE::UInt32ToString( i ) + "]" );
        GUCEF::vector< STestNode > tree;
        STestNode root = { 0, 0, "LightingDataAsset", "Base", -1, 0 };
        STestNode ambient = { 1, 0, "SphericalHarmonicsL2", "m_BakedAmbientProbeInLinear", 108, 0 };
        STestNode mode = { 1, 0, "int", "m_LightmapsMode", 4, 0 };
        tree.push_back( root );
        tree.push_back( ambient );
        for ( UInt32 i=0; i<27; ++i )
        {
            STestNode value = { 2, 0, "float", names[ i ].C_String(), 4, 0 };
            tree.push_back( value );
        }
        tree.push_back( mode );
        CTestSerializedFileBuilder builder;
        const UInt32 type = builder.AddType( 1120, false, &tree[ 0 ], (UInt32) tree.size() );
        CTestBytes data;
        for ( UInt32 i=0; i<27; ++i )
            data.Float( (Float32) i + 0.5f );
        data.Unsigned( 1, 4 );
        builder.AddObject( 5, type, data );
        const GUCEF::vector< UInt8 > bytes = builder.Build();

        CUnityYamlFile file;
        CORE::CString problem;
        ASSERT_TRUE( CUnitySerializedFileReader::Parse( reinterpret_cast< const char* >( &bytes[ 0 ] ), (UInt32) bytes.size(), file, problem ) );
        CUnityLightingData lighting;
        CUnityLightProbes probes;
        ASSERT_TRUE( CUnityLightingDataReader::Read( file, lighting, probes, problem ) );
        ASSERT_TRUE( lighting.hasAmbientProbe && Near( 0.5f, lighting.bakedAmbientProbe[ 0 ] ) && Near( 26.5f, lighting.bakedAmbientProbe[ 26 ] ) && 1 == lighting.lightmapsMode );
        ASSERT_TRUE( 0 == probes.GetProbeCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: the converter makes pages, bindings with the flipped scale and offset, shadow channels, light modes, probes and the ambient probe" )
    try
    {
        CUnityYamlFile file;
        ASSERT_TRUE( ParseText( LightingText(), file ) );
        CUnityLightingData lighting;
        CUnityLightProbes probes;
        CORE::CString problem;
        ASSERT_TRUE( CUnityLightingDataReader::Read( file, lighting, probes, problem ) );

        CAssetScene scene;
        BuildScene( scene );
        CORE::CString::StringVector lightmapFiles, directionFiles, maskFiles, notes;
        lightmapFiles.push_back( "Assets/Scene/Lightmap-0_comp_light.exr" ); lightmapFiles.push_back( "Assets/Scene/Lightmap-1_comp_light.exr" );
        directionFiles.push_back( "Assets/Scene/Lightmap-0_comp_dir.png" ); directionFiles.push_back( "" );
        maskFiles.push_back( "" ); maskFiles.push_back( "Assets/Scene/Lightmap-1_comp_shadowmask.png" );
        CORE::CString::StringVector cubemapFiles;
        cubemapFiles.push_back( "Assets/Scene/ReflectionProbe-0.exr" );
        ASSERT_TRUE( CUnityBakedLightingConverter::AddScene( lighting, probes, MakeObjectNodes(), lightmapFiles, directionFiles, maskFiles, cubemapFiles, scene, notes ) );
        ASSERT_TRUE( notes.empty() );

        const CAssetBakedLighting& baked = scene.bakedLighting;
        ASSERT_TRUE( CORE::CString( "unity" ) == baked.source );
        ASSERT_TRUE( 3 == baked.pages.size() );
        ASSERT_TRUE( CAssetLightmapPage::ENCODING_LINEAR_DIRECTIONAL == baked.pages[ 0 ].encoding && baked.pages[ 0 ].directionFile == directionFiles[ 0 ] && baked.pages[ 0 ].file == lightmapFiles[ 0 ] );
        ASSERT_TRUE( CAssetLightmapPage::ENCODING_LINEAR == baked.pages[ 1 ].encoding && CAssetLightmapPage::ENCODING_SHADOWMASK == baked.pages[ 2 ].encoding && baked.pages[ 2 ].file == maskFiles[ 1 ] );

        // three renderers have a lightmap: 1001, 1002 and 1004 (1003 has none)
        ASSERT_TRUE( 3 == baked.bindings.size() );
        ASSERT_TRUE( 1 == baked.bindings[ 0 ].node && 0 == baked.bindings[ 0 ].page && 1 == baked.bindings[ 0 ].uvSet && -1 == baked.bindings[ 0 ].shadowPage );
        ASSERT_TRUE( Near( 0.5f, baked.bindings[ 0 ].scaleBias[ 0 ] ) && Near( 0.25f, baked.bindings[ 0 ].scaleBias[ 1 ] ) && Near( 0.125f, baked.bindings[ 0 ].scaleBias[ 2 ] ) );
        ASSERT_TRUE( Near( 1.0f - 0.25f - 0.5f, baked.bindings[ 0 ].scaleBias[ 3 ] ) );
        ASSERT_TRUE( 2 == baked.bindings[ 1 ].node && 1 == baked.bindings[ 1 ].page && 2 == baked.bindings[ 1 ].shadowPage && Near( 0.0f, baked.bindings[ 1 ].scaleBias[ 3 ] ) );
        ASSERT_TRUE( 4 == baked.bindings[ 2 ].node && Near( 1.0f - 0.25f - 0.5f, baked.bindings[ 2 ].scaleBias[ 3 ] ) && Near( 0.5f, baked.bindings[ 2 ].scaleBias[ 2 ] ) );
        ASSERT_TRUE( 1 == scene.meshes[ 0 ].lightmapUvSet );

        // the lights: the sun is mixed on channel 2 of the shadow mask, the lamp is baked; the binding with a shadow mask names the light of the channel
        ASSERT_TRUE( CAssetLight::BAKEMODE_MIXED == scene.lights[ 0 ].bakeMode && 2 == scene.lights[ 0 ].shadowChannel );
        ASSERT_TRUE( CAssetLight::BAKEMODE_BAKED == scene.lights[ 1 ].bakeMode && -1 == scene.lights[ 1 ].shadowChannel );
        ASSERT_TRUE( 0 == baked.bindings[ 1 ].shadowChannelLight[ 2 ] && -1 == baked.bindings[ 1 ].shadowChannelLight[ 0 ] );

        // the probes keep the axes of Unity
        ASSERT_TRUE( 1 == baked.probeFields.size() && CAssetLightProbeField::KIND_TETRAHEDRA == baked.probeFields[ 0 ].kind && CORE::CString( "unity" ) == baked.probeFields[ 0 ].sourceAxes );
        CORE::CString validity;
        ASSERT_TRUE( baked.IsValid( validity, (UInt32) scene.nodes.size() ) );
        ASSERT_TRUE( scene.environment.hasAmbientSH && Near( 12.5f, scene.environment.ambientSH[ 12 ] ) );
        ASSERT_TRUE( 1 == baked.notConverted.GetAttributeValueOrChildValueByName( "bakedReflectionProbeCubemaps" ).AsUInt32( 0 ) && baked.notConverted.GetAttributeValueOrChildValueByName( "m_EnlightenSceneMapping" ).AsBool( false ) );

        // the flip is its own inverse
        Float32 once[ 4 ], twice[ 4 ];
        const Float32 st[ 4 ] = { 0.5f, 0.25f, 0.125f, 0.5f };
        CUnityBakedLightingConverter::FlipScaleOffset( st, once );
        CUnityBakedLightingConverter::FlipScaleOffset( once, twice );
        ASSERT_TRUE( Near( st[ 0 ], twice[ 0 ] ) && Near( st[ 1 ], twice[ 1 ] ) && Near( st[ 2 ], twice[ 2 ] ) && Near( st[ 3 ], twice[ 3 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "BakedLighting: renderers that are not in the scene and lightmaps without a file are reported, a scene without lightmaps stays empty" )
    try
    {
        CUnityYamlFile file;
        ASSERT_TRUE( ParseText( LightingText(), file ) );
        CUnityLightingData lighting;
        CUnityLightProbes probes;
        CORE::CString problem;
        ASSERT_TRUE( CUnityLightingDataReader::Read( file, lighting, probes, problem ) );

        CAssetScene scene;
        BuildScene( scene );
        CUnityBakedLightingConverter::TObjectNodeMap nodes = MakeObjectNodes();
        nodes.erase( 1002 );
        CORE::CString::StringVector lightmapFiles, directionFiles, maskFiles, notes;
        lightmapFiles.push_back( "a.exr" ); lightmapFiles.push_back( "b.exr" );
        ASSERT_TRUE( CUnityBakedLightingConverter::AddScene( lighting, probes, nodes, lightmapFiles, directionFiles, maskFiles, CORE::CString::StringVector(), scene, notes ) );
        ASSERT_TRUE( 2 == scene.bakedLighting.bindings.size() && 1 == notes.size() );
        ASSERT_TRUE( CAssetLightmapPage::ENCODING_LINEAR == scene.bakedLighting.pages[ 0 ].encoding && 2 == scene.bakedLighting.pages.size() );

        // fewer files than lightmaps: nothing is converted
        CAssetScene other;
        BuildScene( other );
        CORE::CString::StringVector oneFile, otherNotes;
        oneFile.push_back( "a.exr" );
        ASSERT_FALSE( CUnityBakedLightingConverter::AddScene( lighting, probes, MakeObjectNodes(), oneFile, directionFiles, maskFiles, CORE::CString::StringVector(), other, otherNotes ) );
        ASSERT_TRUE( other.bakedLighting.IsEmpty() && !otherNotes.empty() );

        // no lightmaps, no probes, no ambient: the scene has no baked lighting
        CAssetScene empty;
        BuildScene( empty );
        CUnityLightingData nothing;
        CUnityLightProbes noProbes;
        CORE::CString::StringVector emptyNotes;
        ASSERT_TRUE( CUnityBakedLightingConverter::AddScene( nothing, noProbes, nodes, CORE::CString::StringVector(), directionFiles, maskFiles, CORE::CString::StringVector(), empty, emptyNotes ) );
        ASSERT_TRUE( empty.bakedLighting.IsEmpty() && !empty.environment.hasAmbientSH );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
