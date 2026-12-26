/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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

#include <algorithm>

#include "OgreHlmsManager.h"
#include "OgreItem.h"
#include "OgreMeshManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneFormatImporter.h"
#include "OgreSceneManager.h"
#include "OgreSubMesh.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#include "pluginglueOGRENEXT_COgreNextGraphMaterials.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CAUTHOREDLODMESH_H
#include "assetcookerOGRENEXT_CAuthoredLodMesh.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CAUTHOREDLODMESH_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CAUTHOREDLODMESH_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextLevels.h"
#include "TestOgreNextReadMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const LevelPluginGroup = "assetcookerOGRENEXT_TestApp_Levels";
const Float32 QuarterPi = 0.785398163f;

/*-------------------------------------------------------------------------*/

/** Cooks a scene as models/<name>.fbx for OgreNext to work/<name>/out, with the lod rules */
bool
CookLevels( const CORE::CString& name, const CAssetScene& scene, const CORE::CString& policy, const CORE::CDataNode* rules, CConversionReport& report )
{GUCEF_TRACE;

    CCookSettings settings;
    settings.lodPolicy = policy;
    if ( GUCEF_NULL != rules )
        settings.lodSettings = *rules;
    return WriteCookTestAsset( scene, name, "models/" + name + ".fbx", settings ) && CookTestAssets( "ogrenext", name, "out", settings, report );
}

/*-------------------------------------------------------------------------*/

/** The path in the VFS of a mesh of CookLevels(); empty when it was not cooked */
CORE::CString
FindMesh( const CORE::CString& name, const CORE::CString& meshName, const CConversionReport& report )
{GUCEF_TRACE;

    const CORE::CString root = "work/" + name + "/out";
    const CORE::CString file = FindCookedFile( report, root, "/" + meshName + ".mesh" );
    return file.IsNULLOrEmpty() ? file : root + "/" + file;
}

/*-------------------------------------------------------------------------*/

/** The value of the LOD strategy at which a level of the mesh starts */
Float32
GetLevelValue( const Ogre::MeshPtr& mesh, UInt32 level )
{GUCEF_TRACE;

    return fabsf( (Float32) (*mesh->_getLodValueArray())[ level ] );
}

/*-------------------------------------------------------------------------*/

/** The lod rules of a pack with two generated levels */
CORE::CDataNode
MakeLevelRules( void )
{GUCEF_TRACE;

    static const Float32 values[ 2 ][ 2 ] = { { 0.5f, 0.5f }, { 0.2f, 0.75f } };
    CORE::CDataNode lod( "lod", GUCEF_DATATYPE_OBJECT );
    lod.SetAttribute( "policy", "generate" );
    CORE::CDataNode* levels = lod.AddChild( "levels", GUCEF_DATATYPE_ARRAY );
    for ( UInt32 l=0; l<2; ++l )
    {
        CORE::CDataNode* level = levels->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        level->SetAttribute( "screenRelativeHeight", values[ l ][ 0 ] );
        level->SetAttribute( "reduction", values[ l ][ 1 ] );
    }
    return lod;
}

/*-------------------------------------------------------------------------*/

/** A scene of one node "Sheet" with a bumped grid of n x n quads, the mesh SheetMesh */
void
BuildSheetScene( CAssetScene& scene, UInt32 n )
{GUCEF_TRACE;

    CAssetMesh mesh;
    mesh.name = "SheetMesh";
    CAssetSubMesh subMesh;
    subMesh.materialIndex = -1;
    for ( UInt32 z=0; z<=n; ++z )
        for ( UInt32 x=0; x<=n; ++x )
        {
            const Float32 fx = -1.0f + 2.0f * (Float32) x / (Float32) n;
            const Float32 fz = -1.0f + 2.0f * (Float32) z / (Float32) n;
            subMesh.positions.push_back( fx );
            subMesh.positions.push_back( 0.2f * sinf( 3.0f * fx ) * cosf( 2.0f * fz ) );
            subMesh.positions.push_back( fz );
            subMesh.normals.push_back( 0.0f );
            subMesh.normals.push_back( 1.0f );
            subMesh.normals.push_back( 0.0f );
        }
    for ( UInt32 z=0; z<n; ++z )
        for ( UInt32 x=0; x<n; ++x )
        {
            const UInt32 a = z * ( n + 1 ) + x;
            const UInt32 corners[ 6 ] = { a, a + n + 1, a + 1, a + 1, a + n + 1, a + n + 2 };
            subMesh.indices.insert( subMesh.indices.end(), corners, corners + 6 );
        }
    mesh.subMeshes.push_back( subMesh );
    scene.meshes.push_back( mesh );
    const UInt32 node = scene.AddNode( "Sheet" );
    scene.nodes[ node ].mesh = 0;
}

/*-------------------------------------------------------------------------*/

/** The character with a second level of its body: a triangle of the first submesh, skinned when asked for */
void
BuildCharacterLevels( CAssetScene& scene, bool skinned )
{GUCEF_TRACE;

    BuildCharacterScene( scene, "work/mesh" );
    CAssetMesh simple;
    simple.name = "BodySimple";
    simple.subMeshes.push_back( scene.meshes[ 0 ].subMeshes[ 0 ] );
    simple.subMeshes[ 0 ].indices.resize( 3 );
    if ( !skinned )
    {
        simple.subMeshes[ 0 ].joints.clear();
        simple.subMeshes[ 0 ].weights.clear();
        simple.subMeshes[ 0 ].influencesPerVertex = 0;
    }
    const Int32 meshIndex = (Int32) scene.meshes.size();
    scene.meshes.push_back( simple );
    const Int32 body = scene.FindNode( "Body" );
    const UInt32 level = scene.AddNode( "BodyFar", 0 );
    scene.nodes[ level ].mesh = meshIndex;
    scene.nodes[ level ].skin = skinned ? 0 : -1;
    CAssetLodGroup group;
    group.name = "Body";
    group.AddLevel( (UInt32) body, 0.5f );
    group.AddLevel( level, 0.25f );
    scene.lodGroups.push_back( group );
    scene.nodes[ 0 ].lodGroup = 0;
}

} // namespace

/*-------------------------------------------------------------------------*/

static void
TestAuthoredLevels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Levels: the levels of a LOD group are in the mesh of the first level, with their vertices behind its own and the heights as values of the strategy" )
    try
    {
        CAssetScene scene;
        BuildLodScene( scene );
        CConversionReport report;
        ASSERT_TRUE( CookLevels( "lodsource", scene, "source", GUCEF_NULL, report ) );
        CAssetScene unstatedScene( scene );
        for ( size_t g=0; g<unstatedScene.lodGroups.size(); ++g )
            for ( size_t l=0; l<unstatedScene.lodGroups[ g ].levels.size(); ++l )
                unstatedScene.lodGroups[ g ].levels[ l ].screenRelativeHeight = -1.0f;
        // the simpler levels are off the surface of the first one
        for ( size_t m=1; m<3; ++m )
        {
            GUCEF::vector< Float32 >& positions = unstatedScene.meshes[ m ].subMeshes[ 0 ].positions;
            for ( size_t p=1; p<positions.size(); p+=3 )
                positions[ p ] += 0.1f * (Float32) m;
        }
        CConversionReport unstatedReport;
        ASSERT_TRUE( CookLevels( "lodunstated", unstatedScene, "source", GUCEF_NULL, unstatedReport ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_INFO, "2 authored level(s) of detail" ) );
        const CORE::CString path = FindMesh( "lodsource", "CrateHigh", report );
        const CORE::CString gridPath = FindMesh( "lodsource", "GridMesh", report );
        ASSERT_TRUE( !path.IsNULLOrEmpty() && !gridPath.IsNULLOrEmpty() );
        ASSERT_TRUE( FindMesh( "lodsource", "CrateMid", report ).IsNULLOrEmpty() && FindMesh( "lodsource", "CrateLow", report ).IsNULLOrEmpty() );
        const CORE::CString sceneText = ReadTestText( "work/lodsource/out/" + FindCookedFile( report, "work/lodsource/out", ".scene.json" ) );
        ASSERT_TRUE( sceneText.HasSubstr( "Crate_LOD0" ) >= 0 && sceneText.HasSubstr( "Crate_LOD1" ) < 0 && sceneText.HasSubstr( "Crate_LOD2" ) < 0 );

        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh read( environment, path );
        ASSERT_TRUE( read.Get() && 1 == read.Get()->getNumSubMeshes() && 3 == read.Get()->getNumLodLevels() );
        if ( read.Get() && 1 == read.Get()->getNumSubMeshes() && 3 == read.Get()->getNumLodLevels() )
        {
            ASSERT_TRUE( "screen_ratio_pixel_count" == read.Get()->getLodStrategyName() );
            ASSERT_TRUE( 3 == read.Get()->getSubMesh( 0 )->mVao[ Ogre::VpNormal ].size() && 3 == read.Get()->getSubMesh( 0 )->mVao[ Ogre::VpShadow ].size() );
            ASSERT_TRUE( IsNearValue( GetLevelValue( read.Get(), 1 ), QuarterPi * 0.09f ) && IsNearValue( GetLevelValue( read.Get(), 2 ), QuarterPi * 0.01f ) );
            ASSERT_TRUE( 121 + 16 + 4 == read.GetVertexCount( 0 ) );
            const GUCEF::vector< UInt32 > first = read.GetIndices( 0, 0 );
            const GUCEF::vector< UInt32 > middle = read.GetIndices( 0, 1 );
            const GUCEF::vector< UInt32 > last = read.GetIndices( 0, 2 );
            ASSERT_TRUE( 600 == first.size() && 54 == middle.size() && 6 == last.size() );
            bool own = true;
            for ( size_t i=0; i<first.size(); ++i )
                own = own && first[ i ] < 121;
            for ( size_t i=0; i<middle.size(); ++i )
                own = own && middle[ i ] >= 121 && middle[ i ] < 137;
            // the last level is a quad over the whole surface
            const GUCEF::vector< Float32 > positions = read.GetFloats( 0, Ogre::VES_POSITION );
            for ( size_t i=0; i<last.size() && own; ++i )
                own = last[ i ] >= 137 && last[ i ] < 141 && IsNearValue( fabsf( positions[ last[ i ] * 3 ] ), 1.0f ) && IsNearValue( fabsf( positions[ last[ i ] * 3 + 2 ] ), 1.0f );
            ASSERT_TRUE( own );
        }
        const CTestOgreNextReadMesh grid( environment, gridPath );
        ASSERT_TRUE( grid.Get() && 1 == grid.Get()->getNumLodLevels() );

        // levels that state no height have one below that of the level before them
        const CTestOgreNextReadMesh unstated( environment, FindMesh( "lodunstated", "CrateHigh", unstatedReport ) );
        ASSERT_TRUE( unstated.Get() && 3 == unstated.Get()->getNumLodLevels() );
        if ( unstated.Get() && 3 == unstated.Get()->getNumLodLevels() )
        {
            const Float32 middleValue = fabsf( GetLevelValue( unstated.Get(), 1 ) ), lastValue = fabsf( GetLevelValue( unstated.Get(), 2 ) );
            ASSERT_TRUE( middleValue < QuarterPi * 0.99f && lastValue < middleValue && lastValue > 0.0f );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestGeneratedLevels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Levels: the policy generate reduces a mesh with the table of the pack to the sizes that Ogre 1.x reduces it to, and the policy none keeps the first level only" )
    try
    {
        CAssetScene scene;
        BuildLodScene( scene );
        const CORE::CDataNode rules = MakeLevelRules();
        CConversionReport report;
        ASSERT_TRUE( CookLevels( "lodgenerate", scene, "generate", &rules, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        CCookSettings ogreSettings;
        ogreSettings.lodPolicy = "generate";
        ogreSettings.lodSettings = rules;
        CConversionReport ogreReport;
        ASSERT_TRUE( WriteCookTestAsset( scene, "lodogre", "models/lodogre.fbx", ogreSettings ) && CookTestAssets( "ogre", "lodogre", "out", ogreSettings, ogreReport ) );
        CConversionReport none;
        ASSERT_TRUE( CookLevels( "lodnone", scene, "none", GUCEF_NULL, none ) );
        ASSERT_TRUE( ReportHasItem( none, REPORTITEM_SKIPPED, "LOD policy none" ) );
        CCookSettings startSettings;
        startSettings.lodPolicy = "generate";
        startSettings.lodSettings = rules;
        startSettings.profile.minLod = 1;
        CConversionReport startReport;
        ASSERT_TRUE( WriteCookTestAsset( scene, "lodstart", "models/lodstart.fbx", startSettings ) && CookTestAssets( "ogrenext", "lodstart", "out", startSettings, startReport ) );
        ASSERT_TRUE( 0 == CountReportedErrors( startReport ) );

        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh grid( environment, FindMesh( "lodgenerate", "GridMesh", report ) );
        ASSERT_TRUE( grid.Get() && 3 == grid.Get()->getNumLodLevels() );
        if ( grid.Get() && 3 == grid.Get()->getNumLodLevels() )
        {
            ASSERT_TRUE( IsNearValue( GetLevelValue( grid.Get(), 1 ), QuarterPi * 0.25f ) && IsNearValue( GetLevelValue( grid.Get(), 2 ), QuarterPi * 0.04f ) );
            const size_t counts[ 3 ] = { grid.GetIndices( 0, 0 ).size(), grid.GetIndices( 0, 1 ).size(), grid.GetIndices( 0, 2 ).size() };
            ASSERT_TRUE( 864 == counts[ 0 ] && counts[ 1 ] < counts[ 0 ] && counts[ 2 ] < counts[ 1 ] && counts[ 2 ] > 0 );
            ASSERT_TRUE( 169 == grid.GetVertexCount( 0 ) );
            Ogre::v1::MeshPtr ogreGrid = ReadTestV1Mesh( environment, FindMesh( "lodogre", "GridMesh", ogreReport ) );
            ASSERT_TRUE( ogreGrid && 1 == ogreGrid->getNumSubMeshes() && 2 == ogreGrid->getSubMesh( 0 )->mLodFaceList[ Ogre::VpNormal ].size() );
            if ( ogreGrid && 1 == ogreGrid->getNumSubMeshes() && 2 == ogreGrid->getSubMesh( 0 )->mLodFaceList[ Ogre::VpNormal ].size() )
            {
                // the generators of the two lines can differ by a triangle where edges cost the same
                for ( UInt32 l=0; l<2; ++l )
                    ASSERT_TRUE( abs( (int) counts[ l + 1 ] - (int) ogreGrid->getSubMesh( 0 )->mLodFaceList[ Ogre::VpNormal ][ l ]->indexCount ) <= 3 );
            }
            if ( ogreGrid )
                Ogre::v1::MeshManager::getSingleton().remove( ogreGrid->getHandle() );
        }
        // with a first level of 1 the mesh starts at the first generated one, with the vertices that its levels use
        const CTestOgreNextReadMesh reduced( environment, FindMesh( "lodstart", "GridMesh", startReport ) );
        ASSERT_TRUE( reduced.Get() && 2 == reduced.Get()->getNumLodLevels() );
        if ( grid.Get() && 3 == grid.Get()->getNumLodLevels() && reduced.Get() && 2 == reduced.Get()->getNumLodLevels() )
        {
            ASSERT_TRUE( IsNearValue( GetLevelValue( reduced.Get(), 1 ), QuarterPi * 0.04f ) );
            const GUCEF::vector< UInt32 > shown = reduced.GetIndices( 0, 0 ), far = reduced.GetIndices( 0, 1 );
            const GUCEF::vector< UInt32 > wholeShown = grid.GetIndices( 0, 1 ), wholeFar = grid.GetIndices( 0, 2 );
            ASSERT_TRUE( shown.size() == wholeShown.size() && far.size() == wholeFar.size() );
            const GUCEF::set< UInt32 > used( wholeShown.begin(), wholeShown.end() );
            ASSERT_TRUE( reduced.GetVertexCount( 0 ) < 169 && reduced.GetVertexCount( 0 ) >= used.size() );
            // the triangles are where those of the level are in the whole mesh
            const GUCEF::vector< Float32 > positions = reduced.GetFloats( 0, Ogre::VES_POSITION ), wholePositions = grid.GetFloats( 0, Ogre::VES_POSITION );
            bool isSame = shown.size() == wholeShown.size();
            for ( size_t i=0; i<shown.size() && isSame; ++i )
                for ( UInt32 c=0; c<3; ++c )
                    isSame = isSame && positions[ shown[ i ] * 3 + c ] == wholePositions[ wholeShown[ i ] * 3 + c ];
            ASSERT_TRUE( isSame );
        }
        ASSERT_TRUE( ReportHasItem( startReport, REPORTITEM_INFO, "the first 1 level(s) are left out" ) );

        // the authored levels stay
        const CTestOgreNextReadMesh crate( environment, FindMesh( "lodgenerate", "CrateHigh", report ) );
        ASSERT_TRUE( crate.Get() && 3 == crate.Get()->getNumLodLevels() && 141 == crate.GetVertexCount( 0 ) );
        const CTestOgreNextReadMesh only( environment, FindMesh( "lodnone", "CrateHigh", none ) );
        ASSERT_TRUE( only.Get() && 1 == only.Get()->getNumLodLevels() && 121 == only.GetVertexCount( 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSettingsLevels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Levels: the policy auto makes the levels that the settings of the source describe, or a chain that halves the triangles for a mesh that has none" )
    try
    {
        CAssetScene scene;
        BuildSheetScene( scene, 24 );
        CAssetLodGroup group;
        group.name = "Sheet";
        group.AddLevel( 0, 1.0f );
        group.autoScreenSize = false;
        CAssetLodGroup::SGeneratedLevel first;
        first.lodIndex = 1;
        first.baseLevel = 0;
        first.percentTriangles = 0.5f;
        first.screenRelativeHeight = 0.5f;
        CAssetLodGroup::SGeneratedLevel second;
        second.lodIndex = 2;
        second.baseLevel = 1;
        second.percentTriangles = 0.5f;
        second.screenRelativeHeight = 0.2f;
        group.generated.push_back( first );
        group.generated.push_back( second );
        CAssetScene described( scene );
        described.lodGroups.push_back( group );
        described.nodes[ 0 ].lodGroup = 0;
        CConversionReport report;
        ASSERT_TRUE( CookLevels( "lodsettings", described, "auto", GUCEF_NULL, report ) );
        CAssetScene large;
        BuildSheetScene( large, 40 );
        CConversionReport chainReport;
        ASSERT_TRUE( CookLevels( "lodchain", large, "auto", GUCEF_NULL, chainReport ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) && 0 == CountReportedErrors( chainReport ) );

        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh sheet( environment, FindMesh( "lodsettings", "SheetMesh", report ) );
        ASSERT_TRUE( sheet.Get() && 3 == sheet.Get()->getNumLodLevels() );
        if ( sheet.Get() && 3 == sheet.Get()->getNumLodLevels() )
        {
            const Float32 whole = (Float32) sheet.GetIndices( 0, 0 ).size();
            ASSERT_TRUE( IsNearValue( (Float32) sheet.GetIndices( 0, 1 ).size() / whole, 0.5f, 0.05f ) && IsNearValue( (Float32) sheet.GetIndices( 0, 2 ).size() / whole, 0.25f, 0.025f ) );
            ASSERT_TRUE( IsNearValue( GetLevelValue( sheet.Get(), 1 ), QuarterPi * 0.25f ) && IsNearValue( GetLevelValue( sheet.Get(), 2 ), QuarterPi * 0.04f ) );
        }
        const CTestOgreNextReadMesh chain( environment, FindMesh( "lodchain", "SheetMesh", chainReport ) );
        ASSERT_TRUE( chain.Get() && chain.Get()->getNumLodLevels() > 2 );
        for ( UInt32 l=1; chain.Get() && l<chain.Get()->getNumLodLevels(); ++l )
        {
            const Float32 share = (Float32) chain.GetIndices( 0, l ).size() / (Float32) chain.GetIndices( 0, l-1 ).size();
            ASSERT_TRUE( IsNearValue( share, 0.5f, 0.06f ) );
            ASSERT_TRUE( 1 == l || GetLevelValue( chain.Get(), l ) < GetLevelValue( chain.Get(), l-1 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSkinnedLevels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Levels: a skinned mesh has authored and generated levels, and a submesh that a level does not have is an empty triangle there" )
    try
    {
        CAssetScene scene;
        BuildCharacterLevels( scene, true );
        CConversionReport report;
        ASSERT_TRUE( CookLevels( "lodskinned", scene, "source", GUCEF_NULL, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        CAssetScene chain;
        BuildManyBonesScene( chain, 40 );
        const CORE::CDataNode rules = MakeLevelRules();
        CConversionReport chainReport;
        ASSERT_TRUE( CookLevels( "lodbones", chain, "generate", &rules, chainReport ) );
        ASSERT_TRUE( 0 == CountReportedErrors( chainReport ) );

        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh body( environment, FindMesh( "lodskinned", "BodyMesh", report ) );
        ASSERT_TRUE( body.Get() && 2 == body.Get()->getNumSubMeshes() && 2 == body.Get()->getNumLodLevels() );
        if ( body.Get() && 2 == body.Get()->getNumSubMeshes() && 2 == body.Get()->getNumLodLevels() )
        {
            // the level brings the three vertices that its triangle uses
            ASSERT_TRUE( 8 + 3 == body.GetVertexCount( 0 ) && 3 == body.GetVertexCount( 1 ) );
            const GUCEF::vector< UInt32 > far = body.GetIndices( 0, 1 );
            ASSERT_TRUE( 3 == far.size() && far[ 0 ] >= 8 && far[ 1 ] >= 8 && far[ 2 ] >= 8 );
            const GUCEF::vector< UInt32 > none = body.GetIndices( 1, 1 );
            ASSERT_TRUE( 3 == none.size() && none[ 0 ] == none[ 1 ] && none[ 1 ] == none[ 2 ] );
            ASSERT_TRUE( body.HasElement( 0, Ogre::VES_BLEND_INDICES ) && !body.Get()->getSkeletonName().empty() );
        }
        const CTestOgreNextReadMesh ribbon( environment, FindMesh( "lodbones", "RibbonMesh", chainReport ) );
        ASSERT_TRUE( ribbon.Get() && ribbon.Get()->getNumLodLevels() > 1 );
        if ( ribbon.Get() && ribbon.Get()->getNumLodLevels() > 1 )
            ASSERT_TRUE( ribbon.GetIndices( 0, 1 ).size() < ribbon.GetIndices( 0, 0 ).size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSeparateLevels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Levels: levels that cannot be in one mesh are meshes of their own, which the node of the first level names in the extras of the scene" )
    try
    {
        CAssetScene scene;
        BuildCharacterLevels( scene, false );
        CConversionReport report;
        ASSERT_TRUE( CookLevels( "lodseparate", scene, "source", GUCEF_NULL, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_APPROXIMATION, "the authored levels of detail are not in the mesh" ) );
        const CORE::CString body = FindMesh( "lodseparate", "BodyMesh", report );
        const CORE::CString simple = FindMesh( "lodseparate", "BodySimple", report );
        ASSERT_TRUE( !body.IsNULLOrEmpty() && !simple.IsNULLOrEmpty() );
        const CORE::CString extras = ReadTestText( "work/lodseparate/out/" + FindCookedFile( report, "work/lodseparate/out", ".scene.gucef.json" ) );
        ASSERT_TRUE( extras.HasSubstr( "\"lodMeshes\"" ) >= 0 && extras.HasSubstr( "BodySimple.mesh" ) >= 0 );

        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh first( environment, body );
        const CTestOgreNextReadMesh second( environment, simple );
        ASSERT_TRUE( first.Get() && 1 == first.Get()->getNumLodLevels() && second.Get() && 3 == second.GetIndices( 0 ).size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestJoinedLevels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Levels: the streams, morph targets and submeshes that only one of the joined levels has are filled in for the others, and what cannot be joined is refused" )
    try
    {
        CAssetScene scene;
        BuildCharacterScene( scene, "work/mesh" );
        CAssetMesh first( scene.meshes[ 1 ] );
        CAssetMesh second( scene.meshes[ 1 ] );
        // the level has its targets the other way around with one more, colours, and a submesh of another material
        CAssetMorphTarget extra( second.subMeshes[ 0 ].morphTargets[ 0 ] );
        extra.name = "Frown";
        std::swap( second.subMeshes[ 0 ].morphTargets[ 0 ], second.subMeshes[ 0 ].morphTargets[ 1 ] );
        second.subMeshes[ 0 ].morphTargets.push_back( extra );
        second.subMeshes[ 0 ].colours.assign( 16, 0.5f );
        second.subMeshes[ 0 ].coloursAreBaseColour = true;
        CAssetSubMesh other( scene.meshes[ 0 ].subMeshes[ 2 ] );
        other.joints.clear();
        other.weights.clear();
        other.influencesPerVertex = 0;
        second.subMeshes.push_back( other );

        CAuthoredLodMesh joined( first );
        CORE::CString problem;
        ASSERT_TRUE( joined.AddLevel( second, problem ) && 1 == joined.GetLevelCount() && 2 == joined.GetMesh().subMeshes.size() );
        if ( 2 == joined.GetMesh().subMeshes.size() )
        {
            const CAssetSubMesh& subMesh = joined.GetMesh().subMeshes[ 0 ];
            ASSERT_TRUE( 8 == subMesh.GetVertexCount() && 6 == subMesh.indices.size() && 32 == subMesh.colours.size() );
            ASSERT_TRUE( subMesh.coloursAreBaseColour && 32 == subMesh.colours.size() && 1.0f == subMesh.colours[ 0 ] && 0.5f == subMesh.colours[ 16 ] );
            ASSERT_TRUE( 3 == subMesh.morphTargets.size() );
            if ( 3 == subMesh.morphTargets.size() )
            {
                ASSERT_TRUE( "Smile" == subMesh.morphTargets[ 0 ].name && "Blink" == subMesh.morphTargets[ 1 ].name && "Frown" == subMesh.morphTargets[ 2 ].name );
                // vertex 3 of the smile goes up by 0.3 in both levels; the frown is only in the second
                ASSERT_TRUE( IsNearValue( subMesh.morphTargets[ 0 ].positionDeltas[ 10 ], 0.3f ) && IsNearValue( subMesh.morphTargets[ 0 ].positionDeltas[ 22 ], 0.3f ) );
                ASSERT_TRUE( IsNearValue( subMesh.morphTargets[ 2 ].positionDeltas[ 10 ], 0.0f ) && IsNearValue( subMesh.morphTargets[ 2 ].positionDeltas[ 22 ], 0.3f ) );
            }
            ASSERT_TRUE( 6 == joined.GetIndices( 0, 0 ).size() && 4 == joined.GetIndices( 0, 0 )[ 0 ] );
            // the new submesh has an empty triangle at the first level
            const CAssetSubMesh& added = joined.GetMesh().subMeshes[ 1 ];
            ASSERT_TRUE( 3 == added.indices.size() && added.indices[ 0 ] == added.indices[ 2 ] && 3 == joined.GetIndices( 1, 0 ).size() && 2 == joined.GetIndices( 1, 0 )[ 2 ] );
        }

        CAssetMesh broken( first );
        broken.subMeshes[ 0 ].indices[ 0 ] = 99;
        CAuthoredLodMesh withBroken( first );
        ASSERT_FALSE( withBroken.AddLevel( broken, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "does not match its vertices" ) >= 0 );
        CAssetMesh skinned( scene.meshes[ 0 ] );
        skinned.subMeshes.resize( 1 );
        CAuthoredLodMesh withSkin( first );
        ASSERT_FALSE( withSkin.AddLevel( skinned, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "is skinned and that of the levels before is not" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The rules of MakeLevelRules() with an impostor of 2 x 2 frames in 64 texel atlases */
CORE::CDataNode
MakeImpostorRules( Float32 minRadius )
{GUCEF_TRACE;

    CORE::CDataNode rules( MakeLevelRules() );
    CORE::CDataNode* impostor = rules.AddChild( "impostor", GUCEF_DATATYPE_OBJECT );
    impostor->SetAttribute( "enabled", true );
    impostor->SetAttribute( "minRadius", minRadius );
    impostor->SetAttribute( "framesPerSide", (UInt32) 2 );
    impostor->SetAttribute( "atlasSize", (UInt32) 64 );
    impostor->SetAttribute( "screenRelativeHeight", 0.9f );
    return rules;
}

/*-------------------------------------------------------------------------*/

/** A tree of cards with a level of its own that has another material: the nodes, the LOD group, and the rules without the word "enabled" */
static void
BuildCardTree( CAssetScene& scene )
{GUCEF_TRACE;

    const char* const names[ 2 ] = { "Leaves", "Clusters" };
    for ( UInt32 m=0; m<2; ++m )
    {
        CAssetMaterial material;
        material.name = names[ m ];
        material.alphaMode = ALPHAMODE_MASK;
        scene.materials.push_back( material );
        CAssetMesh mesh;
        mesh.name = 0 == m ? "CardTree" : "CardTreeClusters";
        CAssetSubMesh subMesh;
        subMesh.materialIndex = (Int32) scene.materials.size() - 1;
        const UInt32 cards = 0 == m ? 120 : 6;
        for ( UInt32 c=0; c<cards; ++c )
        {
            const Float32 turn = 2.399963f * (Float32) c, up = 6.0f * (Float32) c / (Float32) cards;
            for ( UInt32 v=0; v<4; ++v )
            {
                const Float32 s = 0 == ( v & 1 ) ? 1.0f : 1.8f, t = 0 == ( v & 2 ) ? 0.0f : 0.8f;
                const Float32 position[ 3 ] = { cosf( turn ) * s, up + t, sinf( turn ) * s }, normal[ 3 ] = { -sinf( turn ), 0.0f, cosf( turn ) };
                subMesh.positions.insert( subMesh.positions.end(), position, position + 3 );
                subMesh.normals.insert( subMesh.normals.end(), normal, normal + 3 );
                subMesh.uvSets[ 0 ].push_back( (Float32) ( v & 1 ) );
                subMesh.uvSets[ 0 ].push_back( (Float32) ( v >> 1 ) );
            }
            const UInt32 corners[ 6 ] = { c*4, c*4+1, c*4+2, c*4+2, c*4+1, c*4+3 };
            subMesh.indices.insert( subMesh.indices.end(), corners, corners + 6 );
        }
        mesh.subMeshes.push_back( subMesh );
        scene.meshes.push_back( mesh );
        const UInt32 node = scene.AddNode( mesh.name );
        scene.nodes[ node ].mesh = (Int32) scene.meshes.size() - 1;
    }
    CAssetLodGroup group;
    group.name = "CardTree";
    group.AddLevel( (UInt32) scene.nodes.size() - 2, -1.0f );
    group.AddLevel( (UInt32) scene.nodes.size() - 1, 0.22f );
    scene.lodGroups.push_back( group );
}

/*-------------------------------------------------------------------------*/

/** The scene in OgreNext: the item has the impostor behind its own levels, with a material that has the definition */
static void
CheckImpostor( const CConversionReport& report )
{GUCEF_TRACE;

    const char* const group = "SceneFormatImporter";
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.addResourceLocation( "work/lodimpostor/out", "GucefVFS", group, true );
    groups.initialiseResourceGroup( group, false );
    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1 );
    const CORE::CString sceneName = FindCookedFile( report, "work/lodimpostor/out", ".scene.json" );
    const CORE::CString text = ReadTestText( "work/lodimpostor/out/" + sceneName );
    {
        Ogre::SceneFormatImporter importer( Ogre::Root::getSingletonPtr(), sceneManager, Ogre::BLANKSTRING );
        importer.importScene( sceneName.STL_String(), text.C_String(), (Ogre::uint32) ( Ogre::SceneFlags::SceneNodes | Ogre::SceneFlags::Items ) );
    }
    PLUGINGLUE::OGRENEXT::COgreNextSceneExtras extras;
    ASSERT_TRUE( extras.Load( sceneName, group, group ) );
    extras.Apply( *sceneManager, *sceneManager->getRootSceneNode(), GUCEF_NULL, GUCEF_NULL );
    ASSERT_TRUE( extras.GetProblems().empty() );
    PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs* hlms = PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs::Get( Ogre::Root::getSingleton().getHlmsManager() );
    ASSERT_TRUE( GUCEF_NULL != hlms );
    UInt32 impostors = 0, items = 0;
    Ogre::SceneManager::MovableObjectIterator iterator = sceneManager->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
    while ( GUCEF_NULL != hlms && iterator.hasMoreElements() )
    {
        const Ogre::Item* item = static_cast< const Ogre::Item* >( iterator.getNext() );
        ++items;
        const CORE::CString definition = hlms->GetGraphMaterials().GetImpostor( *item->getSubItem( 0 )->getDatablock() );
        if ( definition.IsNULLOrEmpty() )
            continue;
        ++impostors;
        ASSERT_TRUE( definition.EndsWith( "SheetMesh_impostor.gupimpostor.json" ) );
        const Ogre::Aabb bounds = item->getLocalAabb();
        ASSERT_TRUE( IsNearValue( bounds.mHalfSize.x, bounds.mHalfSize.y ) && IsNearValue( bounds.mHalfSize.y, bounds.mHalfSize.z ) && bounds.mHalfSize.x > 1.4f );
    }
    ASSERT_TRUE( 2 == items && 1 == impostors );
    extras.Clear();
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    groups.destroyResourceGroup( group );
}

/*-------------------------------------------------------------------------*/

static void
TestImpostors( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Levels: those of a tree of cards are meshes of their own with an impostor behind them, and the second level casts its shadow; the rules switch the impostor off" )
    try
    {
        for ( UInt32 r=0; r<2; ++r )
        {
            CAssetScene scene;
            BuildCardTree( scene );
            CORE::CDataNode rules( "lod", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode* const impostor = rules.AddChild( "impostor", GUCEF_DATATYPE_OBJECT );
            impostor->SetAttribute( "framesPerSide", (UInt32) 2 );
            impostor->SetAttribute( "atlasSize", (UInt32) 64 );
            if ( 1 == r )
                impostor->SetAttribute( "enabled", false );
            const CORE::CString folder = 0 == r ? "lodtree" : "lodtreeoff";
            CConversionReport report;
            ASSERT_TRUE( CookLevels( folder, scene, "source", &rules, report ) );
            ASSERT_TRUE( 0 == CountReportedErrors( report ) );
            CORE::CDataNode document;
            ASSERT_TRUE( CCanonicalJson::Parse( ReadTestText( "work/" + folder + "/out/" + FindCookedFile( report, "work/" + folder + "/out", ".scene.gucef.json" ) ), document ) );
            const CORE::CDataNode* const nodes = document.FindChild( "nodes" );
            const CORE::CDataNode* tree = GUCEF_NULL;
            for ( CORE::CDataNode::const_iterator n=GUCEF_NULL != nodes ? nodes->ConstBegin() : document.ConstEnd(); GUCEF_NULL != nodes && n != nodes->ConstEnd(); ++n )
                if ( GUCEF_NULL != (*n)->FindChild( "lodMeshes" ) )
                    tree = (*n);
            ASSERT_TRUE( GUCEF_NULL != tree );
            if ( GUCEF_NULL == tree )
                continue;
            ASSERT_TRUE( 1 == tree->GetAttributeValue( "shadowLevel" ).AsUInt32( 0 ) );
            const CORE::CDataNode* const levels = tree->FindChild( "lodMeshes" );
            ASSERT_TRUE( ( 0 == r ? 2u : 1u ) == (UInt32) levels->GetNrOfDirectChildNodes() );
            ASSERT_TRUE( (*levels->ConstBegin())->GetAttributeValue( "mesh" ).AsString().HasSubstr( "CardTreeClusters.mesh" ) >= 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Levels: a mesh above the radius has an impostor as its last level, a mesh of its own behind the generated levels; blended surfaces, small meshes and other policies" )
    try
    {
        CAssetScene scene;
        BuildSheetScene( scene, 24 );
        const CORE::CDataNode rules = MakeImpostorRules( 1.0f );
        CConversionReport report;
        ASSERT_TRUE( CookLevels( "lodimpostor", scene, "generate", &rules, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) && ReportHasItem( report, REPORTITEM_INFO, "impostor of 2x2 frames in 64 texel atlases (lit)" ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_INFO, "the impostor takes over below the last level of detail" ) );
        const char* const files[ 5 ] = { "SheetMesh_impostor_albedo.dds", "SheetMesh_impostor_normal.dds", "SheetMesh_impostor.gupimpostor.json", "SheetMesh_impostor.material.json", "SheetMesh_impostor.mesh" };
        for ( UInt32 f=0; f<5; ++f )
            ASSERT_FALSE( FindCookedFile( report, "work/lodimpostor/out", files[ f ] ).IsNULLOrEmpty() );
        const CORE::CString material = ReadTestText( "work/lodimpostor/out/" + FindCookedFile( report, "work/lodimpostor/out", files[ 3 ] ) );
        ASSERT_TRUE( material.HasSubstr( "\"impostor\"" ) >= 0 && material.HasSubstr( "SheetMesh_impostor.gupimpostor.json" ) >= 0 && material.HasSubstr( "transparency" ) < 0 );
        const CORE::CString extras = ReadTestText( "work/lodimpostor/out/" + FindCookedFile( report, "work/lodimpostor/out", ".scene.gucef.json" ) );
        ASSERT_TRUE( extras.HasSubstr( "\"lodMeshes\"" ) >= 0 && extras.HasSubstr( "SheetMesh_impostor.mesh" ) >= 0 );

        const bool ready = StartTestOgreNext( LevelPluginGroup );
        ASSERT_TRUE( ready );
        if ( ready )
        {
            try
            {
                CheckImpostor( report );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "OgreNext does not read the cooked files: " << e.getFullDescription() );
                ERRORHERE;
            }
        }
        StopTestOgreNext( LevelPluginGroup );
        LoadCookTestPlugin( "assetcookerOGRENEXT", LevelPluginGroup );

        CAssetScene glass( scene );
        CAssetMaterial blended;
        blended.name = "Glass";
        blended.alphaMode = ALPHAMODE_BLEND;
        blended.baseColorFactor[ 3 ] = 0.5f;
        glass.materials.push_back( blended );
        glass.meshes[ 0 ].subMeshes[ 0 ].materialIndex = 0;
        CConversionReport glassReport;
        ASSERT_TRUE( CookLevels( "lodimpostorglass", glass, "auto", &rules, glassReport ) );
        const CORE::CString glassMaterial = ReadTestText( "work/lodimpostorglass/out/" + FindCookedFile( glassReport, "work/lodimpostorglass/out", files[ 3 ] ) );
        ASSERT_TRUE( glassMaterial.HasSubstr( "\"Fade\"" ) >= 0 && glassMaterial.HasSubstr( "one_minus_src_alpha" ) >= 0 );

        const CORE::CDataNode high = MakeImpostorRules( 50.0f );
        CConversionReport smallReport, noneReport, offReport;
        ASSERT_TRUE( CookLevels( "lodimpostorsmall", scene, "auto", &high, smallReport ) && CookLevels( "lodimpostornone", scene, "none", &rules, noneReport ) && CookLevels( "lodimpostoroff", scene, "auto", GUCEF_NULL, offReport ) );
        ASSERT_TRUE( FindMesh( "lodimpostorsmall", "SheetMesh_impostor", smallReport ).IsNULLOrEmpty() && FindMesh( "lodimpostornone", "SheetMesh_impostor", noneReport ).IsNULLOrEmpty() &&
                     FindMesh( "lodimpostoroff", "SheetMesh_impostor", offReport ).IsNULLOrEmpty() );
        ASSERT_TRUE( ReportHasItem( noneReport, REPORTITEM_SKIPPED, "no impostors are made" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextLevelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.Levels" );
    LoadCookTestPlugin( "assetcookerOGRE", LevelPluginGroup );
    LoadCookTestPlugin( "assetcookerOGRENEXT", LevelPluginGroup );
    TestAuthoredLevels();
    TestGeneratedLevels();
    TestSettingsLevels();
    TestSkinnedLevels();
    TestSeparateLevels();
    TestJoinedLevels();
    TestImpostors();
    UnloadCookTestPlugins( LevelPluginGroup );
}

/*-------------------------------------------------------------------------*/
