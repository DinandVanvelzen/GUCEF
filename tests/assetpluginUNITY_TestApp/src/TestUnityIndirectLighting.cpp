/*
 *  assetpluginUNITY_TestApp: Tests of the indirect lighting scale of a Unity scene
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
#include "assetpluginUNITY_CUnitySerializedFileReader.h"
#include "assetpluginUNITY_CUnityIndirectLightingConverter.h"

#include "TestUnitySupport.h"
#include "TestUnityContent.h"
#include "TestUnitySerializedFile.h"
#include "TestUnityIndirectLighting.h"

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

const char* const GuidReflectionScene = "f2000000000000000000000000000001";
const char* const GuidDefaultScene = "f2000000000000000000000000000002";
const char* const PackagePath = "indirect/indirect.unitypackage";
const char* const YamlHeader = "%YAML 1.1\n%TAG !u! tag:unity3d.com,2011:\n";

/** A scene with one node and a RenderSettings with the reflection intensity */
TText
MakeSceneText( const char* reflectionIntensity )
{
    TText text = YamlHeader;
    text += "--- !u!1 &500\nGameObject:\n  m_ObjectHideFlags: 0\n  serializedVersion: 6\n  m_Component:\n  - component: {fileID: 501}\n  m_Layer: 0\n  m_Name: Room\n  m_IsActive: 1\n";
    text += "--- !u!4 &501\nTransform:\n  m_GameObject: {fileID: 500}\n  m_LocalRotation: {x: 0, y: 0, z: 0, w: 1}\n  m_LocalPosition: {x: 0, y: 0, z: 0}\n"
            "  m_LocalScale: {x: 1, y: 1, z: 1}\n  m_Children: []\n  m_Father: {fileID: 0}\n";
    text += TText( "--- !u!104 &2\nRenderSettings:\n  m_ObjectHideFlags: 0\n  serializedVersion: 9\n  m_Fog: 0\n  m_AmbientIntensity: 1\n  m_ReflectionIntensity: " ) + reflectionIntensity + "\n";
    return text;
}

bool
WriteIndirectPackage( void )
{
    CTestUnityProject project;
    project.AddFolder( "Assets", "f2000000000000000000000000000100" );
    project.AddText( "Assets/Scenes/Reflective.unity", GuidReflectionScene, MakeSceneText( "0.4" ), MakeMeta( GuidReflectionScene, "DefaultImporter:\n  userData: \n" ) );
    project.AddText( "Assets/Scenes/Default.unity", GuidDefaultScene, MakeSceneText( "1" ), MakeMeta( GuidDefaultScene, "DefaultImporter:\n  userData: \n" ) );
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

/** The body of the first document of the class in the text */
bool
ParseBody( const TText& documents, Int32 classId, CUnityYamlFile& file, const CORE::CDataNode*& body )
{
    CORE::CString problem;
    if ( !CUnityYamlReader::Parse( TText( YamlHeader ) + documents, file, problem ) )
        return false;
    const CUnityYamlDocument* document = file.FindFirstOfClass( classId );
    if ( GUCEF_NULL == document )
        return false;
    body = &document->body;
    return true;
}

bool
IsClose( Float32 a, Float32 b )
{
    return fabsf( a - b ) < 1e-5f;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnityIndirectLightingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNITY.IndirectLighting" );

    GUCEF_TESTFW_TESTCASE( "IndirectLighting: the reflection intensity of the RenderSettings is the reflection scale, a value of 1 sets nothing" )
    try
    {
        CUnityYamlFile file;
        const CORE::CDataNode* body = GUCEF_NULL;
        ASSERT_TRUE( ParseBody( "--- !u!104 &2\nRenderSettings:\n  m_ReflectionIntensity: 0.4\n", 104, file, body ) );
        CAssetLookSettings look;
        ASSERT_TRUE( CUnityIndirectLightingConverter::ConvertRenderSettings( *body, look ) );
        ASSERT_TRUE( CAssetLookSettings::OVERRIDE_INDIRECT == look.overrides && IsClose( 0.4f, look.reflectionIntensity ) );
        ASSERT_TRUE( IsClose( 1.0f, look.indirectDiffuseIntensity ) && IsClose( 1.0f, look.indirectDiffuseColour[ 0 ] ) );

        CUnityYamlFile defaultFile;
        ASSERT_TRUE( ParseBody( "--- !u!104 &2\nRenderSettings:\n  m_ReflectionIntensity: 1\n", 104, defaultFile, body ) );
        CAssetLookSettings untouched;
        ASSERT_FALSE( CUnityIndirectLightingConverter::ConvertRenderSettings( *body, untouched ) );
        ASSERT_TRUE( untouched.IsEmpty() );

        CUnityYamlFile missingFile;
        ASSERT_TRUE( ParseBody( "--- !u!104 &2\nRenderSettings:\n  m_Fog: 0\n", 104, missingFile, body ) );
        ASSERT_FALSE( CUnityIndirectLightingConverter::ConvertRenderSettings( *body, untouched ) );
        ASSERT_TRUE( untouched.IsEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "IndirectLighting: the HDRP controller scales the diffuse and the reflections, only overridden parameters count" )
    try
    {
        CUnityYamlFile file;
        const CORE::CDataNode* body = GUCEF_NULL;
        ASSERT_TRUE( ParseBody( "--- !u!114 &1\nMonoBehaviour:\n  m_Name: IndirectLightingController\n  active: 1\n"
                                "  indirectDiffuseLightingMultiplier:\n    m_OverrideState: 1\n    m_Value: 0.5\n"
                                "  reflectionLightingMultiplier:\n    m_OverrideState: 0\n    m_Value: 3\n", 114, file, body ) );
        CAssetLookSettings look;
        ASSERT_TRUE( CUnityIndirectLightingConverter::ConvertVolumeComponent( *body, look ) );
        ASSERT_TRUE( CAssetLookSettings::OVERRIDE_INDIRECT == look.overrides );
        ASSERT_TRUE( IsClose( 0.5f, look.indirectDiffuseIntensity ) && IsClose( 1.0f, look.reflectionIntensity ) );

        // the older names, and the reflection probe scale and the layer masks that have no counterpart
        CUnityYamlFile older;
        ASSERT_TRUE( ParseBody( "--- !u!114 &1\nMonoBehaviour:\n  m_Name: IndirectLightingController\n"
                                "  indirectDiffuseIntensity:\n    m_OverrideState: 1\n    m_Value: 2\n"
                                "  indirectSpecularIntensity:\n    m_OverrideState: 1\n    m_Value: 0.25\n"
                                "  reflectionProbeIntensityMultiplier:\n    m_OverrideState: 1\n    m_Value: 1.5\n"
                                "  reflectionLightingLayers:\n    m_OverrideState: 1\n    m_Value: 3\n", 114, older, body ) );
        CAssetLookSettings legacy;
        ASSERT_TRUE( CUnityIndirectLightingConverter::ConvertVolumeComponent( *body, legacy ) );
        ASSERT_TRUE( IsClose( 2.0f, legacy.indirectDiffuseIntensity ) && IsClose( 0.25f, legacy.reflectionIntensity ) );
        ASSERT_TRUE( IsClose( 1.5f, legacy.notConverted.GetAttributeValue( "reflectionProbeIntensityMultiplier" ).AsFloat32() ) );
        ASSERT_TRUE( 3 == legacy.notConverted.GetAttributeValue( "reflectionLightingLayers" ).AsUInt32() );

        // nothing overridden: nothing set
        CUnityYamlFile none;
        ASSERT_TRUE( ParseBody( "--- !u!114 &1\nMonoBehaviour:\n  m_Name: IndirectLightingController\n"
                                "  indirectDiffuseLightingMultiplier:\n    m_OverrideState: 0\n    m_Value: 0.1\n", 114, none, body ) );
        CAssetLookSettings unset;
        ASSERT_FALSE( CUnityIndirectLightingConverter::ConvertVolumeComponent( *body, unset ) );
        ASSERT_TRUE( unset.IsEmpty() );

        // only a layer mask or a probe scale: no scale to apply, so the group stays unset
        CUnityYamlFile layersOnly;
        ASSERT_TRUE( ParseBody( "--- !u!114 &1\nMonoBehaviour:\n  m_Name: IndirectLightingController\n"
                                "  indirectDiffuseLightingLayers:\n    m_OverrideState: 1\n    m_Value: 5\n", 114, layersOnly, body ) );
        CAssetLookSettings layers;
        ASSERT_TRUE( CUnityIndirectLightingConverter::ConvertVolumeComponent( *body, layers ) );
        ASSERT_TRUE( 0 == ( layers.overrides & CAssetLookSettings::OVERRIDE_INDIRECT ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    const bool written = WriteIndirectPackage();

    GUCEF_TESTFW_TESTCASE( "IndirectLighting: a scene with a reflection intensity gets the reflection scale in the look of its environment" )
    try
    {
        ASSERT_TRUE( written );
        CAssetPackContext context;
        CUnityImporter importer;
        CAssetPackManifest manifest;
        manifest.id = "indirectscene";
        manifest.source = CORE::CString( "/work/" ) + PackagePath;
        manifest.importer = "unity";
        manifest.intermediate = "/work/indirect/intermediate";
        ASSERT_TRUE( context.Open( manifest ) && importer.IndexPack( context ) );

        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Reflective.unity", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( 0 != ( scene.environment.look.overrides & CAssetLookSettings::OVERRIDE_INDIRECT ) && IsClose( 0.4f, scene.environment.look.reflectionIntensity ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "reflection intensity" ) );

        CAssetScene plain;
        ASSERT_TRUE( ImportScene( context, importer, "Assets/Scenes/Default.unity", plain, report ) );
        ASSERT_TRUE( plain.environment.look.IsEmpty() && 0 == CountItems( report, REPORTITEM_INFO, "reflection intensity" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
