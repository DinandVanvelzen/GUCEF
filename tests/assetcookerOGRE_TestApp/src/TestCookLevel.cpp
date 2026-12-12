/*
 *  assetcookerOGRE_TestApp: Test application for the Ogre 1.x cooker plugin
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

#include "AssetConverterLib_CCanonicalJson.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCookerSupport.h"
#include "TestCookLevel.h"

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

const CORE::CString LevelFolder = "pack/Fx/Level/";

/**
 *  A level: the root "Level" with a crate that instances a mesh asset (with material overrides on both slots), a sun, a
 *  rect light, and, when 'withTemplates', a second root "Templates" with a child.
 */
void
BuildLevelScene( CAssetScene& scene, bool withEnvironment, bool withTemplates )
{
    const UInt32 root = scene.AddNode( "Level" );
    scene.rootNodes.push_back( root );

    CAssetMaterial wood;
    wood.name = "Wood";
    scene.materials.push_back( wood );
    CAssetMaterial metal;
    metal.name = "Metal";
    scene.materials.push_back( metal );

    const UInt32 crate = scene.AddNode( "Crate", (Int32) root );
    scene.nodes[ crate ].prefabInstance = "Content/Props/SM_Crate.uasset";
    scene.nodes[ crate ].extras.SetAttribute( "castShadows", false );
    scene.nodes[ crate ].extras.SetAttribute( "visible", false );

    const UInt32 sun = scene.AddNode( "Sun", (Int32) root );
    CAssetLight sunLight;
    sunLight.name = "SunLight";
    sunLight.type = LIGHTTYPE_DIRECTIONAL;
    sunLight.intensity = 3.0f;
    scene.lights.push_back( sunLight );
    scene.nodes[ sun ].light = 0;

    const UInt32 panel = scene.AddNode( "Panel", (Int32) root );
    CAssetLight rect;
    rect.name = "PanelLight";
    rect.type = LIGHTTYPE_RECT;
    rect.intensity = 2.0f;
    rect.range = 8.0f;
    rect.sourceWidth = 0.64f;
    rect.sourceHeight = 0.64f;
    scene.lights.push_back( rect );
    scene.nodes[ panel ].light = 1;

    if ( withEnvironment )
    {
        CAssetEnvironment& env = scene.environment;
        env.fogMode = CAssetEnvironment::FOGMODE_EXP;
        env.fogDensity = 0.0013863f;
        env.fogColour[ 0 ] = 0.447f; env.fogColour[ 1 ] = 0.638f; env.fogColour[ 2 ] = 1.0f;
        env.fogHeight = 12.0f;
        env.fogHeightFalloff = 0.2f;
        env.fogMaxOpacity = 0.75f;
        env.hasAmbient = true;
        env.ambientColour[ 0 ] = 2.0f; env.ambientColour[ 1 ] = 1.5f; env.ambientColour[ 2 ] = 0.5f;
        env.sunNode = (Int32) sun;
        env.skyKind = "atmosphere";
    }

    CAssetPrefab whole;
    whole.name = "Level";
    whole.rootNode = root;
    CAssetPrefabInstance instance;
    instance.node = crate;
    instance.sourcePrefab = "Content/Props/SM_Crate.uasset";
    instance.overrides = CORE::CDataNode( "overrides", GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringVector materials;
    materials.push_back( "Wood" );
    materials.push_back( "Metal" );
    instance.overrides.SetValuesOfChildByName( "materials", materials );
    whole.instances.push_back( instance );
    scene.prefabs.push_back( whole );

    if ( withTemplates )
    {
        const UInt32 templates = scene.AddNode( "Templates" );
        scene.rootNodes.push_back( templates );
        scene.nodes[ templates ].extras.SetAttribute( "gucefTemplates", true );
        scene.AddNode( "TemplateChild", (Int32) templates );
        CAssetPrefab prefab;
        prefab.name = "TemplatesPrefab";
        prefab.rootNode = templates;
        scene.prefabs.push_back( prefab );
    }
}

bool
CookLevel( const CORE::CString& folder, bool withEnvironment, bool withTemplates, CConversionReport& report, CORE::CString& sceneText )
{
    MakeWorkFolder( folder );
    CAssetScene scene;
    BuildLevelScene( scene, withEnvironment, withTemplates );
    CCookSettings settings;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, folder, "Fx/Level.tscn", asset ) )
        return false;
    settings.assets.push_back( asset );
    if ( !CookIntermediate( folder, settings, report ) )
        return false;
    sceneText = ReadVfsText( GetProfileDir( folder ) + "/" + LevelFolder + "Level.scene" );
    return !sceneText.IsNULLOrEmpty();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookLevelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Level" );

    GUCEF_TESTFW_TESTCASE( "Level: the environment becomes fog, ambient colour clamped to 0..1 and scene user data" )
    try
    {
        CConversionReport report;
        CORE::CString text;
        ASSERT_TRUE( CookLevel( "levelenv", true, false, report, text ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( text.HasSubstr( "<environment>" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "<fog mode=\"exp\" density=\"0.0013863\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "<colour r=\"0.447\" g=\"0.638\" b=\"1\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "<colourAmbient r=\"1\" g=\"1\" b=\"0.5\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"fogHeight\" data=\"12\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"fogHeightFalloff\" data=\"0.2\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"fogMaxOpacity\" data=\"0.75\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"skyKind\" data=\"atmosphere\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"sunNode\" data=\"Sun\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "</nodes>" ) < text.HasSubstr( "<environment>" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Level: a rect light is written as type rect with its source size, the directional light as before" )
    try
    {
        CConversionReport report;
        CORE::CString text;
        ASSERT_TRUE( CookLevel( "levelrect", false, false, report, text ) );
        ASSERT_TRUE( text.HasSubstr( "type=\"rect\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "<lightSourceSize width=\"0.64\" height=\"0.64\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "type=\"directional\"" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Level: a node that instances a mesh asset gets the entity of its cooked mesh, the scene of the asset and its overrides" )
    try
    {
        CConversionReport report;
        CORE::CString text;
        ASSERT_TRUE( CookLevel( "levelmesh", false, false, report, text ) );
        ASSERT_TRUE( text.HasSubstr( "meshFile=\"pack/Content/Props/SM_Crate/SM_Crate.mesh\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "<entity name=\"Crate\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( " castShadows=\"false\"" ) >= 0 && text.HasSubstr( " visible=\"false\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"prefabScene\" data=\"pack/Content/Props/SM_Crate/SM_Crate.scene\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"prefabInstance\" data=\"Content/Props/SM_Crate.uasset\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"materials\" data=\"" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Level: the templates root is left out of the level scene, its prefab is cooked as usual" )
    try
    {
        CConversionReport report;
        CORE::CString text;
        ASSERT_TRUE( CookLevel( "leveltemplates", false, true, report, text ) );
        ASSERT_TRUE( text.HasSubstr( "\"Templates\"" ) < 0 && text.HasSubstr( "TemplateChild" ) < 0 );
        ASSERT_TRUE( text.HasSubstr( "<node name=\"Level\">" ) >= 0 );
        const CORE::CString prefabText = ReadVfsText( GetProfileDir( "leveltemplates" ) + "/" + LevelFolder + "TemplatesPrefab.scene" );
        ASSERT_TRUE( prefabText.HasSubstr( "<node name=\"Templates\">" ) >= 0 && prefabText.HasSubstr( "TemplateChild" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Level: a scene without an environment writes no environment element" )
    try
    {
        CConversionReport report;
        CORE::CString text;
        ASSERT_TRUE( CookLevel( "levelnoenv", false, false, report, text ) );
        ASSERT_TRUE( text.HasSubstr( "<environment" ) < 0 );
        ASSERT_TRUE( text.HasSubstr( "skyKind" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
