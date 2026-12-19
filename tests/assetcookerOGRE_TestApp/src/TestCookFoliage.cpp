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
#include "gucefSFX_CFoliageDefinition.h"
#include "gucefSFX_CInstanceBatchFile.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestCookerSupport.h"
#include "TestCookFoliage.h"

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

/** A level: a node "Foliage" with the child "Pine" that holds one batch of two instances, a material with a wind description */
void
BuildFoliageScene( CAssetScene& scene, bool withFoliage )
{
    const UInt32 root = scene.AddNode( "Foliage" );
    const UInt32 pine = scene.AddNode( "Pine", (Int32) root );
    scene.rootNodes.push_back( root );

    CAssetMaterial material;
    material.name = "M_Leaves";
    if ( withFoliage )
    {
        CORE::CDataNode wind( "GUCEF_foliage_wind", GUCEF_DATATYPE_OBJECT );
        wind.SetAttribute( "model", "simpleGrassWind" );
        wind.SetAttribute( "speed", 2.0f );
        material.extensions.AddChild( wind );
    }
    scene.materials.push_back( material );
    if ( !withFoliage )
        return;

    CAssetFoliageType pineType;
    pineType.name = "Pine";
    pineType.mesh = "Content/F/SM_T.uasset";
    pineType.density = 0.25f;
    pineType.radius = 2.0f;
    pineType.cullEnd = 120.0f;
    pineType.alignToNormal = true;
    scene.foliageTypes.push_back( pineType );

    CAssetGrassType grass;
    grass.name = "Meadow";
    CAssetFoliageType blade;
    blade.name = "Blade";
    blade.mesh = "Content/F/SM_Grass.uasset";
    blade.density = 40.0f;
    blade.useGrid = true;
    blade.placementJitter = 0.5f;
    grass.varieties.push_back( blade );
    scene.grassTypes.push_back( grass );

    CAssetInstanceBatch batch;
    batch.name = "PineBatch";
    batch.node = pine;
    batch.source = "Content/F/SM_T.uasset";
    batch.foliageType = 0;
    batch.cullEnd = 120.0f;
    batch.castShadows = false;
    const Float32 identity[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
    const Float32 first[ 3 ] = { 1.0f, 2.0f, 3.0f };
    const Float32 second[ 3 ] = { 4.0f, 5.0f, 6.0f };
    const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
    const Float32 two[ 3 ] = { 2.0f, 2.0f, 2.0f };
    batch.AddInstance( first, identity, one );
    batch.AddInstance( second, identity, two );
    scene.instanceBatches.push_back( batch );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookFoliageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Foliage" );

    GUCEF_TESTFW_TESTCASE( "Foliage: types, a grass type, wind and a batch of two instances are cooked into .gupfoliage and .gupinst, and the DotScene names the batch" )
    try
    {
        MakeWorkFolder( "foliage" );
        CAssetScene scene;
        BuildFoliageScene( scene, true );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "foliage", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "foliage", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        const CORE::CString definitionPath = GetProfileDir( "foliage" ) + "/" + LevelFolder + "Level.gupfoliage.json";
        const CORE::CString batchPath = GetProfileDir( "foliage" ) + "/" + LevelFolder + "Level.gupinst";
        ASSERT_TRUE( VfsFileExists( definitionPath ) && ReportHasFile( report, definitionPath ) );
        ASSERT_TRUE( VfsFileExists( batchPath ) && ReportHasFile( report, batchPath ) );

        SFX::CFoliageDefinition definition;
        CORE::CString problem;
        ASSERT_TRUE( SFX::CFoliageDefinition::Load( definitionPath, definition, problem ) );
        ASSERT_TRUE( 1 == definition.types.size() && "Pine" == definition.types[ 0 ].name );
        ASSERT_TRUE( Near( definition.types[ 0 ].densityPerSquareMetre, 0.25f, 1.0e-6f ) && Near( definition.types[ 0 ].visibleTo, 120.0f, 1.0e-6f ) );
        ASSERT_TRUE( definition.types[ 0 ].mesh == "pack/Content/F/SM_T/SM_T.scene" && definition.types[ 0 ].source == "Content/F/SM_T.uasset" );
        ASSERT_TRUE( 1 == definition.grassTypes.size() && 1 == definition.grassTypes[ 0 ].varieties.size() && definition.grassTypes[ 0 ].varieties[ 0 ].useGrid );
        ASSERT_TRUE( 1 == definition.wind.GetNrOfDirectChildNodes() );
        const CORE::CDataNode* wind = definition.wind.GetFirstChild();
        ASSERT_TRUE( GUCEF_NULL != wind && wind->GetName().HasSubstr( "m_leaves" ) >= 0 && "simpleGrassWind" == wind->GetAttributeValue( "model" ).AsString() );

        SFX::CInstanceBatchFile batchFile;
        ASSERT_TRUE( batchFile.LoadFile( batchPath, problem ) );
        ASSERT_TRUE( 1 == batchFile.batches.size() );
        const SFX::CInstanceBatchFile::SBatch& batch = batchFile.batches[ 0 ];
        ASSERT_TRUE( batch.mesh == "pack/Content/F/SM_T/SM_T.scene" && batch.source == "Content/F/SM_T.uasset" && "PineBatch" == batch.name );
        ASSERT_TRUE( 2 == batch.GetInstanceCount() && 0 == batch.foliageType && !batch.castShadows && Near( batch.visibleTo, 120.0f, 1.0e-6f ) );
        const Float32 expected[ 2 ][ 3 ] = { { 1.0f, 2.0f, 3.0f }, { 4.0f, 5.0f, 6.0f } };
        for ( UInt32 i=0; i<2; ++i )
        {
            const Float32* values = &batch.transforms[ i * SFX::CInstanceBatchFile::FloatsPerInstance ];
            for ( UInt32 a=0; a<3; ++a )
                ASSERT_TRUE( Near( (Float32) batch.origin[ a ] + values[ a ], expected[ i ][ a ], 1.0e-6f ) );
            ASSERT_TRUE( Near( values[ 6 ], 1.0f, 1.0e-6f ) && Near( values[ 7 ], (Float32) ( i + 1 ), 1.0e-6f ) );
        }

        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "foliage" ) + "/" + LevelFolder + "Level.scene" );
        ASSERT_TRUE( sceneText.HasSubstr( "name=\"instanceBatch\" data=\"0\"" ) >= 0 && sceneText.HasSubstr( "name=\"instanceCount\" data=\"2\"" ) >= 0 );
        ASSERT_TRUE( sceneText.HasSubstr( "name=\"instanceBatchFile\" data=\"pack/Fx/Level/Level.gupinst\"" ) >= 0 );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "1 instance batches, 2 instances, 1 foliage types" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: a data node codec that is not registered is refused by name and no .gupfoliage file is written without a codec extension" )
    try
    {
        MakeWorkFolder( "foliagecodec" );
        CAssetScene scene;
        BuildFoliageScene( scene, true );
        CCookSettings settings;
        settings.settings.SetAttribute( "dataCodec", "nosuchcodec" );
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "foliagecodec", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        CookIntermediate( "foliagecodec", settings, report );
        ASSERT_TRUE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_ERROR, "the data node codec \"nosuchcodec\" of the setting dataCodec is not registered: the foliage definition is not written" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "foliagecodec" ) + "/" + LevelFolder + "Level.gupfoliage" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "foliagecodec" ) + "/" + LevelFolder + "Level.gupfoliage.nosuchcodec" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: a batch whose mesh asset cannot be named is kept with an empty mesh and reported" )
    try
    {
        MakeWorkFolder( "foliagenomesh" );
        CAssetScene scene;
        BuildFoliageScene( scene, true );
        scene.instanceBatches[ 0 ].source.Clear();
        scene.instanceBatches[ 0 ].foliageType = -1;
        scene.foliageTypes.clear();
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "foliagenomesh", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "foliagenomesh", settings, report ) );
        SFX::CInstanceBatchFile batchFile;
        CORE::CString problem;
        ASSERT_TRUE( batchFile.LoadFile( GetProfileDir( "foliagenomesh" ) + "/" + LevelFolder + "Level.gupinst", problem ) );
        ASSERT_TRUE( 1 == batchFile.batches.size() && batchFile.batches[ 0 ].mesh.IsNULLOrEmpty() && 2 == batchFile.batches[ 0 ].GetInstanceCount() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "kept with an empty mesh" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: a batch that names an embedded mesh template points at the scene file of that prefab; the level prefab stays the whole asset next to the template roots" )
    try
    {
        MakeWorkFolder( "foliageprefab" );
        CAssetScene scene;
        BuildFoliageScene( scene, true );
        // the level prefab (the root of the level) and the embedded template: a templates root with the root of the prefab SM_T below it
        CAssetPrefab levelPrefab;
        levelPrefab.name = "Level";
        levelPrefab.rootNode = scene.rootNodes[ 0 ];
        scene.prefabs.push_back( levelPrefab );
        const UInt32 templates = scene.AddNode( "templates" );
        scene.nodes[ templates ].extras.SetAttribute( "gucefTemplates", true );
        scene.rootNodes.push_back( templates );
        const UInt32 templateRoot = scene.AddNode( "SM_T", (Int32) templates );
        CAssetPrefab templatePrefab;
        templatePrefab.name = "SM_T";
        templatePrefab.rootNode = templateRoot;
        scene.prefabs.push_back( templatePrefab );
        scene.instanceBatches[ 0 ].prefab = "SM_T";
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "foliageprefab", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "foliageprefab", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        SFX::CInstanceBatchFile batchFile;
        CORE::CString problem;
        ASSERT_TRUE( batchFile.LoadFile( GetProfileDir( "foliageprefab" ) + "/" + LevelFolder + "Level.gupinst", problem ) );
        ASSERT_TRUE( 1 == batchFile.batches.size() );
        // the scene file of the prefab, not the scene file of the mesh asset that the batch names as its source
        ASSERT_TRUE( batchFile.batches[ 0 ].mesh == "pack/Fx/Level/SM_T.scene" && batchFile.batches[ 0 ].source == "Content/F/SM_T.uasset" );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "foliageprefab" ) + "/" + LevelFolder + "SM_T.scene" ) );
        // the level prefab is the whole asset: its scene is written once, as the scene of the asset
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "foliageprefab" ) + "/" + LevelFolder + "Level.scene" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "foliageprefab" ) + "/" + LevelFolder + "Level_2.scene" ) );
        // a scene file without the batch of the level is not a prefab scene: the templates root is not part of the scene of the level
        const CORE::CString sceneText = ReadVfsText( GetProfileDir( "foliageprefab" ) + "/" + LevelFolder + "Level.scene" );
        ASSERT_TRUE( sceneText.HasSubstr( "name=\"templates\"" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: a batch that shows a mesh of its own scene names the mesh file, which is cooked although no node shows it" )
    try
    {
        MakeWorkFolder( "foliageownmesh" );
        CAssetScene scene;
        BuildFoliageScene( scene, true );
        const Float32 corners[ 9 ] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
        for ( UInt32 m=0; m<2; ++m )
        {
            CAssetMesh mesh;
            mesh.name = 0 == m ? "Shown" : "Needle";
            mesh.subMeshes.resize( 1 );
            mesh.subMeshes[ 0 ].materialIndex = 0;
            mesh.subMeshes[ 0 ].positions.assign( corners, corners + 9 );
            for ( UInt32 i=0; i<3; ++i )
                mesh.subMeshes[ 0 ].indices.push_back( i );
            scene.meshes.push_back( mesh );
        }
        scene.nodes[ scene.rootNodes[ 0 ] ].mesh = 0;
        scene.instanceBatches[ 0 ].source.Clear();
        scene.instanceBatches[ 0 ].foliageType = -1;
        scene.instanceBatches[ 0 ].mesh = 1;
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "foliageownmesh", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "foliageownmesh", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );

        SFX::CInstanceBatchFile batchFile;
        CORE::CString problem;
        ASSERT_TRUE( batchFile.LoadFile( GetProfileDir( "foliageownmesh" ) + "/" + LevelFolder + "Level.gupinst", problem ) );
        ASSERT_TRUE( 1 == batchFile.batches.size() );
        // the mesh of the batch and not the scene that holds the batch, which would instance itself
        const CORE::CString meshFile = batchFile.batches[ 0 ].mesh;
        ASSERT_TRUE( meshFile.HasSubstr( "needle" ) >= 0 || meshFile.HasSubstr( "Needle" ) >= 0 );
        ASSERT_TRUE( meshFile.HasSubstr( ".mesh" ) > 0 );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "foliageownmesh" ) + "/" + meshFile ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Foliage: a scene without foliage writes neither file" )
    try
    {
        MakeWorkFolder( "foliagenone" );
        CAssetScene scene;
        BuildFoliageScene( scene, false );
        CCookSettings settings;
        CCookSettings::SAsset asset;
        ASSERT_TRUE( MakeIntermediate( scene, "foliagenone", "Fx/Level.tscn", asset ) );
        settings.assets.push_back( asset );
        CConversionReport report;
        ASSERT_TRUE( CookIntermediate( "foliagenone", settings, report ) );
        ASSERT_FALSE( report.HasFailures() );
        ASSERT_TRUE( VfsFileExists( GetProfileDir( "foliagenone" ) + "/" + LevelFolder + "Level.scene" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "foliagenone" ) + "/" + LevelFolder + "Level.gupfoliage.json" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "foliagenone" ) + "/" + LevelFolder + "Level.gupinst" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Static instances: objects that stand still and repeat a mesh become a batch; what moves, is blended, mirrored or marked keeps its entity" )
    try
    {
        // 0: collected, 1: too few for the setting, 2: a scene for loaders that know no batches, 3: hardware of the basic tier
        for ( UInt32 run=0; run<4; ++run )
        {
            const CORE::CString folder = "staticinstances" + CORE::UInt32ToString( run );
            MakeWorkFolder( folder );
            CAssetScene scene;
            const UInt32 root = scene.AddNode( "Yard" );
            scene.rootNodes.push_back( root );
            CAssetMaterial solid, glass;
            solid.name = "Solid";
            glass.name = "Glass";
            glass.alphaMode = ALPHAMODE_BLEND;
            scene.materials.push_back( solid );
            scene.materials.push_back( glass );
            const Float32 corners[ 9 ] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
            CAssetMesh mesh;
            mesh.subMeshes.resize( 1 );
            mesh.subMeshes[ 0 ].positions.assign( corners, corners + 9 );
            for ( UInt32 v=0; v<3; ++v )
            {
                const Float32 normal[ 3 ] = { 0.0f, 0.0f, 1.0f };
                mesh.subMeshes[ 0 ].normals.insert( mesh.subMeshes[ 0 ].normals.end(), normal, normal + 3 );
                mesh.subMeshes[ 0 ].indices.push_back( v );
            }
            mesh.name = "Post";
            mesh.subMeshes[ 0 ].materialIndex = 0;
            scene.meshes.push_back( mesh );
            mesh.name = "Pane";
            mesh.subMeshes[ 0 ].materialIndex = 1;
            scene.meshes.push_back( mesh );
            for ( UInt32 i=0; i<14; ++i )
            {
                const UInt32 post = scene.AddNode( "Post" + CORE::UInt32ToString( i ), (Int32) root );
                scene.nodes[ post ].mesh = 0;
                scene.nodes[ post ].transform.position.x = 2.0f * i;
                const UInt32 pane = scene.AddNode( "Pane" + CORE::UInt32ToString( i ), (Int32) root );
                scene.nodes[ pane ].mesh = 1;
            }
            const UInt32 firstPost = root + 1;
            scene.nodes[ firstPost ].extras.SetAttribute( "mobility", "EComponentMobility::Movable" );
            scene.nodes[ firstPost + 2 ].extras.AddChild( "rigidbody", GUCEF_DATATYPE_OBJECT )->SetAttribute( "mass", 2.0f );
            scene.nodes[ firstPost + 4 ].transform.scale.x = -1.0f;
            scene.nodes[ firstPost + 6 ].extras.SetAttribute( "visible", false );
            CAssetAnimation clip;
            clip.name = "Sway";
            CAssetAnimationChannel channel;
            channel.targetNode = firstPost + 8;
            channel.path = ANIMATIONPATH_TRANSLATION;
            for ( UInt32 k=0; k<2; ++k )
            {
                const Float32 place[ 3 ] = { 8.0f, (Float32) k, 0.0f };
                channel.times.push_back( (Float32) k );
                channel.values.insert( channel.values.end(), place, place + 3 );
            }
            clip.channels.push_back( channel );
            scene.animations.push_back( clip );

            CCookSettings settings;
            if ( 1 == run )
                settings.settings.SetAttribute( "staticInstanceMinimum", 10 );
            if ( 2 == run )
                settings.settings.SetAttribute( "instanceBatchOutput", "expanded" );
            if ( 3 == run )
                settings.profile = CCookProfile( "mobile-es2" );
            CCookSettings::SAsset asset;
            ASSERT_TRUE( MakeIntermediate( scene, folder, "Fx/Yard.fbx", asset ) );
            settings.assets.push_back( asset );
            CConversionReport report;
            ASSERT_TRUE( CookIntermediate( folder, settings, report ) && !report.HasFailures() );

            const CORE::CString profileDir = GetProfileDir( folder, settings.profile.name );
            const CORE::CString batchPath = profileDir + "/pack/Fx/Yard/Yard.static.gupinst";
            const CORE::CString text = ReadVfsText( profileDir + "/pack/Fx/Yard/Yard.scene" );
            // every node is there, whatever draws it
            ASSERT_TRUE( text.HasSubstr( "<node name=\"Post13\"" ) >= 0 && text.HasSubstr( "<entity name=\"Pane13\"" ) >= 0 );
            ASSERT_TRUE( ( 0 == run ) == VfsFileExists( batchPath ) );
            ASSERT_TRUE( ( 0 == run ) == ( text.HasSubstr( "<entity name=\"Post13\"" ) < 0 ) );
            ASSERT_TRUE( ( 0 == run ) == ( text.HasSubstr( "instanceBatchStatic" ) >= 0 ) );
            if ( 0 != run )
                continue;
            ASSERT_TRUE( ReportHasFile( report, batchPath ) );
            const char* const kept[ 5 ] = { "Post0", "Post1", "Post2", "Post3", "Post4" };
            for ( UInt32 k=0; k<5; ++k )
                ASSERT_TRUE( text.HasSubstr( CORE::CString( "<entity name=\"" ) + kept[ k ] + "\"" ) >= 0 );
            SFX::CInstanceBatchFile batchFile;
            CORE::CString problem;
            ASSERT_TRUE( batchFile.LoadFile( batchPath, problem ) );
            ASSERT_TRUE( 1 == batchFile.batches.size() && "pack/Fx/Yard/Post.mesh" == batchFile.batches[ 0 ].mesh && 9 == batchFile.batches[ 0 ].GetInstanceCount() );
            for ( UInt32 i=0; i<9; ++i )
                ASSERT_TRUE( Near( (Float32) batchFile.batches[ 0 ].origin[ 0 ] + batchFile.batches[ 0 ].transforms[ i * SFX::CInstanceBatchFile::FloatsPerInstance ], 2.0f * ( i + 5 ), 1.0e-5f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
