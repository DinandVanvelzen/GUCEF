/*
 *  AssetConverterLib_TestApp: Tests of the environment and the rect lights of the intermediate model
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
#include "TestAssetEnvironment.h"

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

CAssetEnvironment
MakeEnvironment( void )
{
    CAssetEnvironment environment;
    environment.hasAmbient = true;
    environment.ambientColour[ 0 ] = 0.2f; environment.ambientColour[ 1 ] = 0.3f; environment.ambientColour[ 2 ] = 0.4f;
    environment.hasBackground = true;
    environment.backgroundColour[ 0 ] = 0.1f; environment.backgroundColour[ 1 ] = 0.1f; environment.backgroundColour[ 2 ] = 0.2f;
    environment.fogMode = CAssetEnvironment::FOGMODE_EXP;
    environment.fogColour[ 0 ] = 0.447f; environment.fogColour[ 1 ] = 0.638f; environment.fogColour[ 2 ] = 1.0f;
    environment.fogDensity = 0.0013863f;
    environment.fogStart = 5.0f;
    environment.fogEnd = 900.0f;
    environment.fogHeight = 2.5f;
    environment.fogHeightFalloff = 0.02f;
    environment.fogMaxOpacity = 0.9f;
    environment.sunNode = 3;
    environment.skyKind = "atmosphere";
    environment.skyTexture = 1;
    environment.skyIntensity = 2.0f;
    environment.source.SetAttribute( "bottomRadius", 6360.0f );
    CORE::CDataNode* child = environment.source.AddChild( "fog", GUCEF_DATATYPE_OBJECT );
    child->SetAttribute( "FogDensity", 0.02f );
    return environment;
}

/** The system of the static meshes of Unreal packs: +X right, +Z up, -Y forward, centimetres */
MATH::CCoordinateSystem
MakeStaticMeshSystem( void )
{
    return MATH::CCoordinateSystem( MATH::SIGNEDAXIS_POSITIVE_X, MATH::SIGNEDAXIS_POSITIVE_Z, MATH::SIGNEDAXIS_NEGATIVE_Y, 100.0 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetEnvironmentTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Environment: every field survives Serialize and Deserialize, a new environment is empty" )
    try
    {
        CAssetEnvironment fresh;
        ASSERT_TRUE( fresh.IsEmpty() );
        const CAssetEnvironment environment = MakeEnvironment();
        ASSERT_FALSE( environment.IsEmpty() );
        CORE::CDataNode node( "environment", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( environment.Serialize( node ) );
        CAssetEnvironment back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( back.hasAmbient && Near( 0.2f, back.ambientColour[ 0 ] ) && Near( 0.3f, back.ambientColour[ 1 ] ) && Near( 0.4f, back.ambientColour[ 2 ] ) );
        ASSERT_TRUE( back.hasBackground && Near( 0.2f, back.backgroundColour[ 2 ] ) );
        ASSERT_TRUE( CAssetEnvironment::FOGMODE_EXP == back.fogMode && Near( 0.0013863f, back.fogDensity, 1e-7f ) );
        ASSERT_TRUE( Near( 0.447f, back.fogColour[ 0 ] ) && Near( 0.638f, back.fogColour[ 1 ] ) && Near( 1.0f, back.fogColour[ 2 ] ) );
        ASSERT_TRUE( Near( 5.0f, back.fogStart ) && Near( 900.0f, back.fogEnd ) && Near( 2.5f, back.fogHeight ) );
        ASSERT_TRUE( Near( 0.02f, back.fogHeightFalloff ) && Near( 0.9f, back.fogMaxOpacity ) );
        ASSERT_TRUE( 3 == back.sunNode && "atmosphere" == back.skyKind && 1 == back.skyTexture && Near( 2.0f, back.skyIntensity ) );
        const CORE::CDataNode* fog = back.source.FindChild( "fog" );
        ASSERT_TRUE( GUCEF_NULL != fog && Near( 0.02f, fog->GetAttributeValueOrChildValueByName( "FogDensity" ).AsFloat32() ) );
        ASSERT_TRUE( Near( 6360.0f, back.source.GetAttributeValueOrChildValueByName( "bottomRadius" ).AsFloat32() ) );
        ASSERT_FALSE( back.IsEmpty() );

        // an environment that only has a source or only a sun is not empty
        CAssetEnvironment sunOnly;
        sunOnly.sunNode = 0;
        ASSERT_FALSE( sunOnly.IsEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Environment: the sidecar writes it only when it is not empty and the reader restores it" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        scene.AddNode( "Sky", 0 );
        scene.AddNode( "Other", 0 );
        scene.AddNode( "Sun", 0 );
        scene.m_environment = MakeEnvironment();
        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        const CORE::CDataNode* written = parsed.FindChild( "environment" );
        ASSERT_TRUE( GUCEF_NULL != written && "Sun" == written->GetAttributeValueOrChildValueByName( "sunNodeName" ).AsString() );
        CAssetEnvironment back;
        ASSERT_TRUE( CConversionSidecar::ReadEnvironment( parsed, back ) );
        ASSERT_TRUE( back.hasAmbient && Near( 0.4f, back.ambientColour[ 2 ] ) && CAssetEnvironment::FOGMODE_EXP == back.fogMode );
        ASSERT_TRUE( Near( 2.5f, back.fogHeight ) && 3 == back.sunNode && "atmosphere" == back.skyKind );
        ASSERT_TRUE( GUCEF_NULL != back.source.FindChild( "fog" ) );

        // a scene without an environment writes no entry and reads back an empty one
        CAssetScene plain;
        plain.AddNode( "Root" );
        CORE::CDataNode plainSidecar;
        CConversionSidecar::Build( plain, entry, CORE::CString::StringVector(), "licence", context, "intermediate", plainSidecar );
        ASSERT_TRUE( GUCEF_NULL == plainSidecar.FindChild( "environment" ) );
        ASSERT_TRUE( CConversionSidecar::ReadEnvironment( plainSidecar, back ) && back.IsEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Environment: removing nodes keeps the sun node pointing at the same node" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        const UInt32 first = scene.AddNode( "A", 0 );
        scene.AddNode( "B", 0 );
        const UInt32 sun = scene.AddNode( "Sun", 0 );
        scene.m_environment.sunNode = (Int32) sun;
        CAssetScene::TUInt32Set remove;
        remove.insert( first );
        ASSERT_TRUE( 1 == scene.RemoveNodes( remove ) );
        ASSERT_TRUE( (Int32) sun - 1 == scene.m_environment.sunNode && "Sun" == scene.m_nodes[ scene.m_environment.sunNode ].name );
        CAssetScene::TUInt32Set removeSun;
        removeSun.insert( (UInt32) scene.m_environment.sunNode );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removeSun ) );
        ASSERT_TRUE( -1 == scene.m_environment.sunNode );

        // no sun: stays none
        CAssetScene plain;
        plain.AddNode( "Root" );
        plain.AddNode( "A", 0 );
        CAssetScene::TUInt32Set removeA;
        removeA.insert( 1 );
        plain.RemoveNodes( removeA );
        ASSERT_TRUE( -1 == plain.m_environment.sunNode );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light: a rect light with its size survives Serialize and Deserialize, other types write no size" )
    try
    {
        CAssetLight light;
        light.name = "Panel";
        light.type = LIGHTTYPE_RECT;
        light.colour[ 0 ] = 1.0f; light.colour[ 1 ] = 0.5f; light.colour[ 2 ] = 0.25f;
        light.intensity = 318.31f;
        light.range = 1000.0f;
        light.sourceWidth = 64.0f;
        light.sourceHeight = 32.0f;
        CORE::CDataNode node( "light", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( light.Serialize( node ) );
        ASSERT_TRUE( "rect" == node.GetAttributeValueOrChildValueByName( "type" ).AsString() );
        CAssetLight back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( LIGHTTYPE_RECT == back.type && "Panel" == back.name );
        ASSERT_TRUE( Near( 64.0f, back.sourceWidth ) && Near( 32.0f, back.sourceHeight ) && Near( 0.0f, back.sourceRadius ) );
        ASSERT_TRUE( Near( 0.5f, back.colour[ 1 ] ) && Near( 318.31f, back.intensity ) && Near( 1000.0f, back.range ) );

        CAssetLight point;
        CORE::CDataNode pointNode( "light", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( point.Serialize( pointNode ) );
        ASSERT_TRUE( GUCEF_NULL == pointNode.GetAttribute( "sourceWidth" ) && GUCEF_NULL == pointNode.GetAttribute( "sourceHeight" ) && GUCEF_NULL == pointNode.GetAttribute( "sourceRadius" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light: the sidecar keeps the type and the sizes of a rect light" )
    try
    {
        CAssetScene scene;
        scene.AddNode( "Root" );
        CAssetLight light;
        light.name = "Panel";
        light.type = LIGHTTYPE_RECT;
        light.sourceWidth = 64.0f;
        light.sourceHeight = 32.0f;
        scene.m_lights.push_back( light );
        CAssetLight point;
        point.name = "Bulb";
        scene.m_lights.push_back( point );
        CConversionReportEntry entry;
        CAssetPackContext context;
        CORE::CDataNode sidecar;
        CConversionSidecar::Build( scene, entry, CORE::CString::StringVector(), "licence", context, "intermediate", sidecar );
        CORE::CDataNode parsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( sidecar ), parsed ) );
        GUCEF::vector< CAssetLight > lights;
        ASSERT_TRUE( CConversionSidecar::ReadLights( parsed, lights ) && 2 == lights.size() );
        ASSERT_TRUE( LIGHTTYPE_RECT == lights[ 0 ].type && Near( 64.0f, lights[ 0 ].sourceWidth ) && Near( 32.0f, lights[ 0 ].sourceHeight ) );
        ASSERT_TRUE( LIGHTTYPE_POINT == lights[ 1 ].type && "Bulb" == lights[ 1 ].name );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light: the normaliser scales the range and the source sizes of a light" )
    try
    {
        CAssetScene scene;
        scene.m_coordinateSystem = MakeStaticMeshSystem();
        CAssetLight light;
        light.type = LIGHTTYPE_RECT;
        light.range = 1000.0f;
        light.sourceWidth = 64.0f;
        light.sourceHeight = 32.0f;
        light.sourceRadius = 8.0f;
        scene.m_lights.push_back( light );
        scene.AddNode( "Root" );
        CConversionReport report;
        report.SelectAsset( "light.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( Near( 10.0f, scene.m_lights[ 0 ].range ) && Near( 0.64f, scene.m_lights[ 0 ].sourceWidth ) );
        ASSERT_TRUE( Near( 0.32f, scene.m_lights[ 0 ].sourceHeight ) && Near( 0.08f, scene.m_lights[ 0 ].sourceRadius ) );
        ASSERT_TRUE( LIGHTTYPE_RECT == scene.m_lights[ 0 ].type );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
