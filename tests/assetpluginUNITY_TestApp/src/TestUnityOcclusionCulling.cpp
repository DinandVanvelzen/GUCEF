/*
 *  assetpluginUNITY_TestApp: Tests of the precomputed occlusion culling data of a Unity scene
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

#include "AssetConverterLib_CAssetPackContext.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CVfsPaths.h"
#include "assetpluginUNITY_CUnityImporter.h"
#include "assetpluginUNITY_CUnityYamlReader.h"
#include "assetpluginUNITY_CUnitySerializedFileReader.h"
#include "assetpluginUNITY_CUnityOcclusionCullingReader.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnitySerializedFile.h"
#include "TestUnityOcclusionCulling.h"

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

const char* const GuidOcclusionData = "f1000000000000000000000000000001";
const char* const GuidOcclusionScene = "f1000000000000000000000000000002";
const char* const GuidPlainScene = "f1000000000000000000000000000003";
const char* const GuidMissingData = "f1000000000000000000000000009999";
const char* const PackagePath = "occlusion/occlusion.unitypackage";
const char* const YamlHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";

/** An OcclusionCullingData with a 6 byte PVS, 2 scenes, 3 static renderers and one portal */
TText
MakeOcclusionText( void )
{
    TText text = YamlHeader;
    text += "--- !u!363 &36300000\nOcclusionCullingData:\n  m_ObjectHideFlags: 0\n  m_Name: OcclusionCullingData\n  m_PVSData: 0102030405ff\n"
            "  m_Scenes:\n  - indexRenderers: 0\n    sizeRenderers: 2\n    indexPortals: 0\n    sizePortals: 1\n    scene: 11111111111111111111111111111111\n"
            "  - indexRenderers: 2\n    sizeRenderers: 1\n    indexPortals: 1\n    sizePortals: 0\n    scene: 22222222222222222222222222222222\n"
            "  m_StaticRenderers:\n  - targetObject: 101\n    targetPrefab: 0\n  - targetObject: 102\n    targetPrefab: 0\n  - targetObject: 103\n    targetPrefab: 7\n"
            "  m_Portals:\n  - {fileID: 5000}\n";
    return text;
}

/** A scene with one node and the OcclusionCullingSettings that name the data (a GUID, or nothing) */
TText
MakeSceneText( const char* dataGuid )
{
    TText text = YamlHeader;
    text += "--- !u!1 &500\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 501}\n  m_Layer: 0\n  m_Name: Room\n  m_IsActive: 1\n";
    text += "--- !u!4 &501\nTransform:\n  m_GameObject: {fileID: 500}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
            "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    text += "--- !u!29 &1\nOcclusionCullingSettings:\n  m_ObjectHideFlags: 0\n  serializedVersion: 2\n  m_OcclusionBakeSettings:\n    smallestOccluder: 5\n    smallestHole: 0.25\n    backfaceThreshold: 100\n"
            "  m_SceneGUID: 11111111111111111111111111111111\n";
    if ( GUCEF_NULL != dataGuid )
        text += TText( "  m_OcclusionCullingData: {fileID: 36300000, guid: " ) + dataGuid + ", type: 2}\n";
    else
        text += "  m_OcclusionCullingData: {fileID: 0}\n";
    return text;
}

bool
WriteOcclusionPackage( void )
{
    CTestUnityProject project;
    project.AddFolder( "Assets", "f1000000000000000000000000000100" );
    project.AddText( "Assets/Scenes/Occlusion.asset", GuidOcclusionData, MakeOcclusionText(),
                     MakeMeta( GuidOcclusionData, "NativeFormatImporter:\n  externalObjects: {}\n  mainObjectFileID: 36300000\n  userData: \n" ) );
    project.AddText( "Assets/Scenes/WithOcclusion.unity", GuidOcclusionScene, MakeSceneText( GuidOcclusionData ), MakeMeta( GuidOcclusionScene, "DefaultImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Scenes/Plain.unity", GuidPlainScene, MakeSceneText( GUCEF_NULL ), MakeMeta( GuidPlainScene, "DefaultImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Scenes/Lost.unity", "f1000000000000000000000000000004", MakeSceneText( GuidMissingData ), MakeMeta( "f1000000000000000000000000000004", "DefaultImporter:\n  userData: \n" ) );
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

UInt32
CountOf( const CORE::CDataNode& counts, const char* name )
{
    return counts.GetAttributeValueOrChildValueByName( name ).AsUInt32( 0xFFFFFFFF );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityOcclusionCullingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.OcclusionCulling" );

    GUCEF_TESTFW_TESTCASE( "OcclusionCulling: the reader counts the PVS bytes, the scenes, the static renderers and the portals" )
    try
    {
        CUnityYamlFile file;
        CORE::CString problem;
        ASSERT_TRUE( CUnityYamlReader::Parse( MakeOcclusionText(), file, problem ) );
        CORE::CDataNode counts( "counts", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CUnityOcclusionCullingReader::Read( file, counts, problem ) );
        ASSERT_TRUE( 6 == CountOf( counts, "occlusionCullingPvsBytes" ) && 2 == CountOf( counts, "occlusionCullingScenes" ) );
        ASSERT_TRUE( 3 == CountOf( counts, "occlusionCullingStaticRenderers" ) && 1 == CountOf( counts, "occlusionCullingPortals" ) );

        // a bake without renderers and portals: the members are empty
        CUnityYamlFile empty;
        ASSERT_TRUE( CUnityYamlReader::Parse( TText( YamlHeader ) + "--- !u!363 &36300000\nOcclusionCullingData:\n  m_Name: \n  m_PVSData: \n  m_Scenes: []\n  m_StaticRenderers: []\n  m_Portals: []\n", empty, problem ) );
        CORE::CDataNode none( "counts", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CUnityOcclusionCullingReader::Read( empty, none, problem ) );
        ASSERT_TRUE( 0 == CountOf( none, "occlusionCullingPvsBytes" ) && 0 == CountOf( none, "occlusionCullingScenes" ) && 0 == CountOf( none, "occlusionCullingPortals" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "OcclusionCulling: the reader refuses a file without the data and a PVS whose hexadecimal text has an odd length" )
    try
    {
        CUnityYamlFile other;
        CORE::CString problem;
        ASSERT_TRUE( CUnityYamlReader::Parse( TText( YamlHeader ) + "--- !u!157 &1\nLightmapSettings:\n  m_Name: \n", other, problem ) );
        CORE::CDataNode counts( "counts", GUCEF_DATATYPE_OBJECT );
        ASSERT_FALSE( CUnityOcclusionCullingReader::Read( other, counts, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() && 0 == counts.GetAttCount() );

        CUnityYamlFile odd;
        ASSERT_TRUE( CUnityYamlReader::Parse( TText( YamlHeader ) + "--- !u!363 &36300000\nOcclusionCullingData:\n  m_PVSData: 010\n", odd, problem ) );
        CORE::CString oddProblem;
        ASSERT_FALSE( CUnityOcclusionCullingReader::Read( odd, counts, oddProblem ) );
        ASSERT_TRUE( !oddProblem.IsNULLOrEmpty() && 0 == counts.GetAttCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "OcclusionCulling: a binary file gives the PVS size of the TypelessData and the counts of the arrays" )
    try
    {
        GUCEF::vector< STestNode > tree;
        const STestNode root = { 0, 0, "OcclusionCullingData", "Base", -1, 0 };
        const STestNode pvs = { 1, 0, "TypelessData", "m_PVSData", -1, 0 };
        const STestNode pvsSize = { 2, 0, "int", "size", 4, 0 };
        const STestNode pvsData = { 2, 1, "UInt8", "data", 1, 0 };
        tree.push_back( root );
        tree.push_back( pvs );
        tree.push_back( pvsSize );
        tree.push_back( pvsData );
        CTestSerializedFileBuilder builder;
        const UInt32 type = builder.AddType( 363, false, &tree[ 0 ], (UInt32) tree.size() );
        CTestBytes data;
        data.Unsigned( 5, 4 );
        for ( UInt32 i=0; i<5; ++i )
            data.Unsigned( 0x10 + i, 1 );
        data.Align();
        builder.AddObject( 7, type, data );
        const GUCEF::vector< UInt8 > bytes = builder.Build();

        CUnityYamlFile file;
        CORE::CString problem;
        ASSERT_TRUE( CUnitySerializedFileReader::Parse( reinterpret_cast< const char* >( &bytes[ 0 ] ), (UInt32) bytes.size(), file, problem ) );
        CORE::CDataNode counts( "counts", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CUnityOcclusionCullingReader::Read( file, counts, problem ) );
        ASSERT_TRUE( 5 == CountOf( counts, "occlusionCullingPvsBytes" ) && 0 == CountOf( counts, "occlusionCullingScenes" ) && 0 == CountOf( counts, "occlusionCullingStaticRenderers" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    const bool written = WriteOcclusionPackage();

    GUCEF_TESTFW_TESTCASE( "OcclusionCulling: a scene that names the data counts it in the notConverted node of the baked lighting and reports it as not converted" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        CAssetPackManifest manifest;
        manifest.id = "occlusionscene";
        manifest.source = CORE::CString( "/work/" ) + PackagePath;
        manifest.importer = "unity";
        manifest.intermediate = "/work/occlusion/intermediate";
        ASSERT_TRUE( context.Open( manifest ) && importer.IndexPack( context ) );

        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/WithOcclusion.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) && 0 == CountItems( report, REPORTITEM_WARNING, "occlusion" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_SKIPPED, "precomputed occlusion culling data" ) );
        const CORE::CDataNode& converted = scene.bakedLighting.notConverted;
        ASSERT_TRUE( 6 == CountOf( converted, "occlusionCullingPvsBytes" ) && 2 == CountOf( converted, "occlusionCullingScenes" ) );
        ASSERT_TRUE( 3 == CountOf( converted, "occlusionCullingStaticRenderers" ) && 1 == CountOf( converted, "occlusionCullingPortals" ) );
        ASSERT_TRUE( CORE::CString( "unity" ) == scene.bakedLighting.source && !scene.bakedLighting.IsEmpty() );
        CORE::CString validity;
        ASSERT_TRUE( scene.bakedLighting.IsValid( validity, (UInt32) scene.nodes.size() ) );

        // a scene with settings that name no data, and one whose data is not in the package
        CAssetScene plain;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Plain.unity", plain, report ) );
        ASSERT_TRUE( plain.bakedLighting.IsEmpty() && 0 == CountItems( report, REPORTITEM_SKIPPED, "occlusion" ) );
        CAssetScene lost;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Lost.unity", lost, report ) );
        ASSERT_TRUE( lost.bakedLighting.IsEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
