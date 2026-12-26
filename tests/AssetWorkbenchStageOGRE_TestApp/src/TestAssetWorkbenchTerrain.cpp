/*
 *  AssetWorkbenchStageOGRE_TestApp: The terrain of a scene in the scene view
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include <Ogre.h>
#include <OgreTerrain.h>
#include <OgreTerrainGroup.h>
#include <OgreTerrainLayerBlendMap.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "AssetWorkbenchLib.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H
#include "AssetWorkbenchStageOGRE_COgreStageScene.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchTerrain.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 TileSize = 128;

bool
HaveWindow( void )
{
    return !GetMainTestWindow().IsNULL();
}

bool
Near( Float32 a, Float32 b, Float32 tolerance )
{
    return a - b <= tolerance && b - a <= tolerance;
}

/** The heights of the test terrain: 9 x 9 samples, 500 * column + 100 * row, row 0 first, little endian */
bool
WriteTestHeights( const CORE::CString& path )
{
    CORE::CreatePathDirectories( path.SubstrToChar( '/', false ) );
    UInt8 bytes[ 9 * 9 * 2 ];
    for ( UInt32 r=0; r<9; ++r )
        for ( UInt32 c=0; c<9; ++c )
        {
            const UInt16 value = (UInt16) ( 500 * c + 100 * r );
            bytes[ ( r * 9 + c ) * 2 ] = (UInt8) ( value & 0xFF );
            bytes[ ( r * 9 + c ) * 2 + 1 ] = (UInt8) ( value >> 8 );
        }
    CORE::CFileAccess file( path, "wb" );
    return file.IsValid() && 1 == file.Write( bytes, sizeof( bytes ), 1 );
}

/** One page of 8 quads of 2 metres, two layers, the second one blended in by a 9 x 9 image; heights scale 0.01 */
CORE::CString
BuildTestTerrainDefinition( void )
{
    return "{ \"format\": \"gupterrain\", \"version\": 1, \"name\": \"TestHill\", \"spacing\": 2.0, \"pageQuads\": 8, \"pagesX\": 1, \"pagesZ\": 1,\n"
           "  \"heights\": { \"file\": \"level/hill.r16\", \"columns\": 9, \"rows\": 9, \"scale\": 0.01, \"bias\": 0.0 },\n"
           "  \"layers\": [ { \"name\": \"Grass\", \"albedoSpecular\": \"level/grass_as.png\", \"normalHeight\": \"level/grass_nh.png\", \"repeat\": 8.0 },\n"
           "                { \"name\": \"Rock\", \"albedoSpecular\": \"level/rock_as.png\", \"normalHeight\": \"level/rock_nh.png\", \"repeat\": 4.0 } ],\n"
           "  \"pages\": [ { \"x\": 0, \"z\": 0, \"layers\": [ 0, 1 ], \"blend\": [ \"level/blend.png\" ] } ] }\n";
}

CORE::CString
BuildTerrainScene( const CORE::CString& terrainResource, const CORE::CString& moreUserData = CORE::CString::Empty )
{
    return "<scene formatVersion=\"1.1\">\n"
           "    <nodes>\n"
           "        <node name=\"Ground\">\n"
           "            <position x=\"10\" y=\"5\" z=\"20\" />\n"
           "            <userData>\n"
           "                <property type=\"str\" name=\"terrain\" data=\"" + terrainResource + "\" />\n" + moreUserData +
           "            </userData>\n"
           "        </node>\n"
           "    </nodes>\n"
           "</scene>\n";
}

bool
WriteTerrainFolder( const CORE::CString& dir )
{
    return WriteTestHeights( dir + "/level/hill.r16" )                                              &&
           WriteTestFile( dir + "/level/hill.gupterrain", BuildTestTerrainDefinition() )            &&
           WriteTestPng( dir + "/level/grass_as.png", 8, 8 )                                       &&
           WriteTestPng( dir + "/level/grass_nh.png", 8, 8 )                                       &&
           WriteTestPng( dir + "/level/rock_as.png", 8, 8 )                                        &&
           WriteTestPng( dir + "/level/rock_nh.png", 8, 8 )                                        &&
           WriteTestPng( dir + "/level/blend.png", 9, 9 )                                          &&
           WriteTestFile( dir + "/level/hill.scene", BuildTerrainScene( "level/hill.gupterrain" ) ) &&
           WriteTestFile( dir + "/level/moved.scene", BuildTerrainScene( "level/hill.gupterrain", "<property type=\"float\" name=\"terrainOffsetX\" data=\"-16\" /><property type=\"float\" name=\"terrainOffsetZ\" data=\"4\" />\n" ) ) &&
           WriteTestFile( dir + "/level/broken.scene", BuildTerrainScene( "level/missing.gupterrain" ) )   &&
           WriteTestFile( dir + "/level/noheights.gupterrain", BuildTestTerrainDefinition().ReplaceSubstr( "level/hill.r16", "level/none.r16" ) ) &&
           WriteTestFile( dir + "/level/noheights.scene", BuildTerrainScene( "level/noheights.gupterrain" ) );
}

/** A cooked prefab scene of two nodes, one with a property, as the cooker writes the scene of a referenced asset */
CORE::CString
BuildPrefabScene( void )
{
    return "<scene formatVersion=\"1.1\">\n"
           "    <nodes>\n"
           "        <node name=\"Body\">\n"
           "            <position x=\"0\" y=\"1\" z=\"0\" />\n"
           "            <node name=\"Roof\">\n"
           "                <position x=\"0\" y=\"2\" z=\"0\" />\n"
           "            </node>\n"
           "        </node>\n"
           "    </nodes>\n"
           "</scene>\n";
}

CORE::CString
BuildReferencingScene( const CORE::CString& first, const CORE::CString& second )
{
    return "<scene formatVersion=\"1.1\">\n"
           "    <nodes>\n"
           "        <node name=\"HouseA\">\n"
           "            <position x=\"10\" y=\"0\" z=\"0\" />\n"
           "            <userData><property type=\"str\" name=\"prefabScene\" data=\"" + first + "\" /></userData>\n"
           "        </node>\n"
           "        <node name=\"HouseB\">\n"
           "            <position x=\"20\" y=\"0\" z=\"0\" />\n"
           "            <userData><property type=\"str\" name=\"prefabScene\" data=\"" + second + "\" /></userData>\n"
           "        </node>\n"
           "    </nodes>\n"
           "</scene>\n";
}

bool
WriteReferenceFolder( const CORE::CString& dir )
{
    return WriteTestFile( dir + "/level/level.scene", BuildReferencingScene( "assets/House/House.scene", "assets/House/House.scene" ) )         &&
           WriteTestFile( dir + "/level/missing.scene", BuildReferencingScene( "assets/House/House.scene", "assets/Gone/Gone.scene" ) )          &&
           WriteTestFile( dir + "/assets/House/House.scene", BuildPrefabScene() );
}

}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchTerrainTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Terrain" );

    GUCEF_TESTFW_TESTCASE( "Terrain: a node places a terrain only without rotation and scale" )
    try
    {
        ASSERT_TRUE( COgreStageScene::IsPlacementOfTerrain( Ogre::Quaternion::IDENTITY, Ogre::Vector3( 1.0f, 1.0f, 1.0f ) ) );
        // the same rotation with the other sign
        ASSERT_TRUE( COgreStageScene::IsPlacementOfTerrain( Ogre::Quaternion( -1.0f, 0.0f, 0.0f, 0.0f ), Ogre::Vector3( 1.0f, 1.0f, 1.0f ) ) );
        ASSERT_FALSE( COgreStageScene::IsPlacementOfTerrain( Ogre::Quaternion( Ogre::Degree( 90.0f ), Ogre::Vector3::UNIT_Y ), Ogre::Vector3( 1.0f, 1.0f, 1.0f ) ) );
        ASSERT_FALSE( COgreStageScene::IsPlacementOfTerrain( Ogre::Quaternion::IDENTITY, Ogre::Vector3( 1.0f, 2.0f, 1.0f ) ) );
        ASSERT_TRUE( COgreStageScene::IsPlacementOfTerrain( Ogre::Quaternion( Ogre::Degree( 0.001f ), Ogre::Vector3::UNIT_Y ), Ogre::Vector3( 1.0f, 1.0f, 1.0f ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: a scene with a terrain node builds the terrain with its heights, layers and blend map, and takes it out again" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "terrain" );
        ASSERT_TRUE( WriteTerrainFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avterrain", dir ) );

        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView scene( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avterrain/level/hill.scene", relative );
        ASSERT_TRUE( scene.Load( group, relative ) && scene.IsLoaded() );
        ASSERT_TRUE( 1 == scene.GetTerrainCount() && scene.GetTerrainProblems().empty() );
        Ogre::TerrainGroup* terrains = OgreSceneOf( scene ).GetTerrainGroup( 0 );
        ASSERT_TRUE( GUCEF_NULL != terrains && GUCEF_NULL == OgreSceneOf( scene ).GetTerrainGroup( 1 ) );
        Ogre::Terrain* terrain = terrains->getTerrain( 0, 0 );
        ASSERT_TRUE( GUCEF_NULL != terrain && terrain->isLoaded() && 2 == terrain->getLayerCount() );

        // the grid starts at the node: column c at x = 10 + 2c, row r at z = 20 + 2r, the heights on top of the node height of 5
        // (the terrain sits at that height, its heights are relative to it). Sample (2, 6) is 500 * 2 + 100 * 6 = 1600 -> 16 metres;
        // the same column in row 2 would be 12 metres
        ASSERT_TRUE( Near( 5.0f, terrain->getPosition().y, 0.001f ) );
        ASSERT_TRUE( Near( 16.0f, terrain->getHeightAtWorldPosition( 14.0f, 0.0f, 32.0f ), 0.05f ) );
        ASSERT_TRUE( Near( 24.0f, terrain->getHeightAtWorldPosition( 18.0f, 0.0f, 28.0f ), 0.05f ) );
        ASSERT_TRUE( Near( 0.0f, terrain->getHeightAtWorldPosition( 10.0f, 0.0f, 20.0f ), 0.05f ) );

        // the blend map of the second layer: the left half of the image is red, the right half is not
        Ogre::TerrainLayerBlendMap* blend = terrain->getLayerBlendMap( 1 );
        ASSERT_TRUE( GUCEF_NULL != blend );
        const UInt32 last = (UInt32) terrain->getLayerBlendMapSize() - 1;
        ASSERT_TRUE( blend->getBlendValue( 0, 0 ) > 0.9f && blend->getBlendValue( last, 0 ) < 0.1f );

        // the box of the terrain is in the frame of the scene
        COrbitController::SVector3 low, high;
        ASSERT_TRUE( scene.GetBoundingBox( low, high ) );
        ASSERT_TRUE( Near( 10.0f, low.x, 0.01f ) && Near( 26.0f, high.x, 0.01f ) && Near( 20.0f, low.z, 0.01f ) && Near( 36.0f, high.z, 0.01f ) );
        ASSERT_TRUE( Near( 5.0f, low.y, 0.01f ) && Near( 53.0f, high.y, 0.01f ) );

        // the inspector tells about the terrain of the selected node
        ASSERT_TRUE( scene.Select( "/Ground" ) );
        CORE::CDataNode data;
        scene.WriteInspectorData( data );
        const CORE::CDataNode* info = data.FindChild( "Terrain" );
        ASSERT_TRUE( GUCEF_NULL != info && "TestHill" == info->GetAttributeValue( "Name" ).AsString() && "2" == info->GetAttributeValue( "Layers" ).AsString() );

        // drawn
        COrbitController center;
        COrbitController::SVector3 middle;
        Float32 radius = 0.0f;
        scene.GetBoundingSphere( middle, radius );
        ASSERT_TRUE( radius > 5.0f );
        center.SetBounds( middle, radius );
        OgreStageOf( capture ).ApplyController( center );
        IMAGE::TPixelMapPtr picture;
        ASSERT_TRUE( capture.RenderStage( picture ) );
        DumpPicture( picture, "terrain_" + CORE::CString( GetTestRenderer() ) );

        // the terrain goes with the scene
        scene.Unload();
        ASSERT_FALSE( scene.IsLoaded() );
        ASSERT_TRUE( 0 == scene.GetTerrainCount() && GUCEF_NULL == OgreSceneOf( scene ).GetTerrainGroup( 0 ) );
        ASSERT_TRUE( scene.Load( group, relative ) && 1 == scene.GetTerrainCount() );

        // the user data of the node moves the terrain from the place of the node: column c at x = -6 + 2c, row r at z = 24 + 2r
        ASSERT_TRUE( scene.Load( group, "level/moved.scene" ) && 1 == scene.GetTerrainCount() );
        ASSERT_TRUE( scene.GetBoundingBox( low, high ) );
        ASSERT_TRUE( Near( -6.0f, low.x, 0.01f ) && Near( 10.0f, high.x, 0.01f ) && Near( 24.0f, low.z, 0.01f ) && Near( 40.0f, high.z, 0.01f ) );
        scene.Unload();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Terrain: a terrain that cannot be read is reported and the scene still loads" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "terrain_broken" );
        ASSERT_TRUE( WriteTerrainFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avterrainbroken", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView scene( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avterrainbroken/level/broken.scene", relative );
        ASSERT_TRUE( scene.Load( group, relative ) && scene.IsLoaded() );
        ASSERT_TRUE( 0 == scene.GetTerrainCount() && 1 == scene.GetTerrainProblems().size() );
        ASSERT_TRUE( scene.GetTerrainProblems()[ 0 ].HasSubstr( "Ground" ) >= 0 );

        // a definition whose heights file is not there
        ASSERT_TRUE( scene.Load( group, "level/noheights.scene" ) && 0 == scene.GetTerrainCount() && 1 == scene.GetTerrainProblems().size() );
        scene.Unload();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    {
    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.ReferencedScenes" );

    GUCEF_TESTFW_TESTCASE( "Referenced scenes: nodes with the user data prefabScene and no entity get the scene loaded below them, with names prefixed per node, and the scene file is read once" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "referenced_scene" );
        ASSERT_TRUE( WriteReferenceFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avref", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView scene( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avref/level/level.scene", relative );
        ASSERT_TRUE( scene.Load( group, relative ) && scene.IsLoaded() );
        ASSERT_TRUE( 2 == scene.GetReferencedSceneCount() && scene.GetReferenceProblems().empty() );
        // two nodes of the level and two nodes of the referenced scene below each
        ASSERT_TRUE( 6 == scene.GetNodeCount() );
        ASSERT_TRUE( scene.Select( "/HouseA/HouseA:Body/HouseA:Roof" ) );
        // the second house is its own copy: its roof is a node of its own at its own place
        Ogre::SceneNode* root = OgreSceneOf( scene ).GetRoot();
        ASSERT_TRUE( GUCEF_NULL != root && root->numChildren() == 2 );
        Ogre::SceneNode* houseB = static_cast< Ogre::SceneNode* >( root->getChild( "HouseB" ) );
        ASSERT_TRUE( 1 == houseB->numChildren() );
        Ogre::SceneNode* body = static_cast< Ogre::SceneNode* >( houseB->getChild( "HouseB:Body" ) );
        ASSERT_TRUE( 1 == body->numChildren() );
        Ogre::SceneNode* roof = static_cast< Ogre::SceneNode* >( body->getChild( "HouseB:Roof" ) );
        ASSERT_TRUE( Near( 20.0f, roof->_getDerivedPosition().x, 0.001f ) && Near( 3.0f, roof->_getDerivedPosition().y, 0.001f ) );

        scene.Unload();
        ASSERT_TRUE( 0 == scene.GetReferencedSceneCount() );
        // loading again after the unload gives the same
        ASSERT_TRUE( scene.Load( group, relative ) && 2 == scene.GetReferencedSceneCount() );
        scene.Unload();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Referenced scenes: a referenced scene that is not there is reported with its node and the rest of the scene still loads" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "referenced_scene_missing" );
        ASSERT_TRUE( WriteReferenceFolder( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avrefmissing", dir ) );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( TileSize ) );
        CSceneView scene( OgreStageOf( capture ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avrefmissing/level/missing.scene", relative );
        ASSERT_TRUE( scene.Load( group, relative ) && scene.IsLoaded() );
        ASSERT_TRUE( 1 == scene.GetReferencedSceneCount() && 1 == scene.GetReferenceProblems().size() );
        ASSERT_TRUE( scene.GetReferenceProblems()[ 0 ].HasSubstr( "HouseB" ) >= 0 && scene.GetReferenceProblems()[ 0 ].HasSubstr( "Gone.scene" ) >= 0 );
        ASSERT_TRUE( 4 == scene.GetNodeCount() );
        scene.Unload();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    }
}

/*-------------------------------------------------------------------------*/
