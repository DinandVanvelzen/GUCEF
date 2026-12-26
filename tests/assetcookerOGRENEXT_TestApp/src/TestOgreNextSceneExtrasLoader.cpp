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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreCamera.h"
#include "OgreItem.h"
#include "OgreMesh2.h"
#include "OgreMeshManager2.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubItem.h"
#include "OgreSceneFormatImporter.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#include "pluginglueOGRENEXT_CIOgreNextSceneImporter.h"
#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextSceneExtrasLoader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const LoaderCookerGroup = "assetcookerOGRENEXT_TestApp_LoaderCooker";
const char* const LoaderEngineGroup = "assetcookerOGRENEXT_TestApp_LoaderEngine";
const char* const LoaderImportGroup = "SceneFormatImporter";
const UInt32 LoaderInstanceCount = 3;

/** Imports scene files with the component of OgreNext */
class CSceneFormatSceneImporter : public PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter
{
    public:

    CSceneFormatSceneImporter( void )
        : PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter()
    {GUCEF_TRACE;
    }

    virtual ~CSceneFormatSceneImporter()
    {GUCEF_TRACE;
    }

    virtual bool ImportScene( const CORE::CString& sceneName, const CORE::CString& group, Ogre::SceneManager& sceneManager,
                              Ogre::SceneNode& dynamicRoot, Ogre::SceneNode& staticRoot, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const Ogre::String text = Ogre::ResourceGroupManager::getSingleton().openResource( sceneName.STL_String(), group.STL_String() )->getAsString();
        Ogre::SceneFormatImporter importer( Ogre::Root::getSingletonPtr(), &sceneManager, Ogre::BLANKSTRING );
        importer.setRootNodes( &dynamicRoot, &staticRoot );
        importer.setParentlessRootNodes( &dynamicRoot, &staticRoot );
        importer.importScene( sceneName.STL_String(), text.c_str(), (Ogre::uint32) ( Ogre::SceneFlags::SceneNodes | Ogre::SceneFlags::Items | Ogre::SceneFlags::Lights ) );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** The character with a far level that is not skinned, which cannot be in the mesh of the body, and a field with instances of a prefab of all of it */
void
BuildFieldScene( CAssetScene& scene )
{GUCEF_TRACE;

    WriteTestPicture( "work/extras/src/skin.png", 200, 150, 100, 255 );
    WriteTestPicture( "work/extras/src/normal.png", 128, 128, 255, 255 );
    BuildCharacterScene( scene, "work/extras/src" );
    CAssetMesh simple;
    simple.name = "BodySimple";
    simple.subMeshes.push_back( scene.meshes[ 0 ].subMeshes[ 0 ] );
    simple.subMeshes[ 0 ].indices.resize( 3 );
    simple.subMeshes[ 0 ].joints.clear();
    simple.subMeshes[ 0 ].weights.clear();
    simple.subMeshes[ 0 ].influencesPerVertex = 0;
    const Int32 meshIndex = (Int32) scene.meshes.size();
    scene.meshes.push_back( simple );
    const UInt32 level = scene.AddNode( "BodyFar", 0 );
    scene.nodes[ level ].mesh = meshIndex;
    CAssetLodGroup group;
    group.name = "Body";
    group.AddLevel( (UInt32) scene.FindNode( "Body" ), 0.5f );
    group.AddLevel( level, 0.25f );
    scene.lodGroups.push_back( group );
    scene.nodes[ 0 ].lodGroup = 0;

    CAssetPrefab prefab;
    prefab.name = "Statue";
    prefab.rootNode = 0;
    scene.prefabs.push_back( prefab );
    CAssetInstanceBatch batch;
    batch.name = "Statues";
    batch.node = (Int32) scene.AddNode( "Field" );
    batch.prefab = "Statue";
    const Float32 rotation[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
    const Float32 scale[ 3 ] = { 1.0f, 1.0f, 1.0f };
    for ( UInt32 i=0; i<LoaderInstanceCount; ++i )
    {
        const Float32 position[ 3 ] = { 10.0f * (Float32) i, 0.0f, 50.0f };
        batch.AddInstance( position, rotation, scale );
    }
    scene.instanceBatches.push_back( batch );
}

/*-------------------------------------------------------------------------*/

/** The node with the name below the parent, that of the scene before those of the instances, which are deeper */
Ogre::SceneNode*
FindNodeBelow( Ogre::SceneNode* parent, const Ogre::String& name )
{GUCEF_TRACE;

    GUCEF::vector< Ogre::SceneNode* > nodes( 1, parent );
    for ( size_t n=0; n<nodes.size() && GUCEF_NULL != parent; ++n )
    {
        for ( size_t c=0; c<nodes[ n ]->numChildren(); ++c )
        {
            Ogre::SceneNode* child = static_cast< Ogre::SceneNode* >( nodes[ n ]->getChild( c ) );
            if ( child->getName() == name )
                return child;
            nodes.push_back( child );
        }
    }
    return GUCEF_NULL;
}

/** An item of the node with the name below the parent */
Ogre::Item*
GetItemBelow( Ogre::SceneNode* parent, const Ogre::String& name, size_t index )
{GUCEF_TRACE;

    Ogre::SceneNode* node = FindNodeBelow( parent, name );
    return GUCEF_NULL != node && index < node->numAttachedObjects() ? dynamic_cast< Ogre::Item* >( node->getAttachedObject( index ) ) : GUCEF_NULL;
}

/** Whether the first and the second morph target of the prop below the parent have the weights */
bool
HasPropWeights( Ogre::SceneNode* parent, Float32 smile, Float32 blink )
{GUCEF_TRACE;

    Ogre::Item* prop = GetItemBelow( parent, "Prop", 0 );
    return GUCEF_NULL != prop && 2 == prop->getSubItem( 0 )->getNumPoses() && IsNearValue( prop->getSubItem( 0 )->getPoseWeight( "Smile" ), smile, 0.001f ) &&
           IsNearValue( prop->getSubItem( 0 )->getPoseWeight( "Blink" ), blink, 0.001f );
}

/** Whether the body below the parent shows the item of the level and not the other */
bool
ShowsBodyLevel( Ogre::SceneNode* parent, size_t level )
{GUCEF_TRACE;

    Ogre::Item* first = GetItemBelow( parent, "Body.skin", 0 );
    Ogre::Item* second = GetItemBelow( parent, "Body.skin", 1 );
    return GUCEF_NULL != first && GUCEF_NULL != second && ( 0 != first->getVisibilityFlags() ) == ( 0 == level ) && ( 0 != second->getVisibilityFlags() ) == ( 1 == level );
}

/*-------------------------------------------------------------------------*/

void
CheckLoader( const CConversionReport& report )
{GUCEF_TRACE;

    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.addResourceLocation( "work/extras/out", "GucefVFS", LoaderImportGroup, true );
    groups.initialiseResourceGroup( LoaderImportGroup, false );
    Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1 );
    Ogre::SceneNode* root = sceneManager->getRootSceneNode()->createChildSceneNode();
    Ogre::SceneNode* staticRoot = sceneManager->getRootSceneNode( Ogre::SCENE_STATIC )->createChildSceneNode( Ogre::SCENE_STATIC );
    const CORE::CString sceneName = FindCookedFile( report, "work/extras/out", "field.scene.json" );
    CSceneFormatSceneImporter importer;
    PLUGINGLUE::OGRENEXT::COgreNextSceneExtras extras;
    ASSERT_TRUE( extras.Load( sceneName, LoaderImportGroup, LoaderImportGroup ) );
    CORE::CString::StringVector prefabs;
    extras.GetPrefabScenes( prefabs );
    ASSERT_TRUE( 1 == prefabs.size() );
    // the prop of the scene and of the prefab is one mesh
    ASSERT_TRUE( extras.ImportMeshes() && 1 == extras.GetImportedMeshCount() );
    CORE::CString problem;
    ASSERT_TRUE( importer.ImportScene( sceneName, LoaderImportGroup, *sceneManager, *root, *staticRoot, problem ) );
    extras.Apply( *sceneManager, *root, staticRoot, &importer );
    ASSERT_TRUE( extras.GetProblems().empty() && LoaderInstanceCount == extras.GetPrefabInstanceCount() );
    ASSERT_TRUE( LoaderInstanceCount + 1 == extras.GetMorphs().GetNodeCount() && LoaderInstanceCount + 1 == extras.GetLevels().GetItemCount() );

    // the scene has the character once, and each instance has all of it
    Ogre::SceneNode* parents[ LoaderInstanceCount + 1 ];
    parents[ 0 ] = root;
    for ( UInt32 i=0; i<LoaderInstanceCount; ++i )
    {
        parents[ i+1 ] = FindNodeBelow( root, "field/0/" + Ogre::StringConverter::toString( i ) );
        ASSERT_TRUE( GUCEF_NULL != parents[ i+1 ] && parents[ i+1 ]->numChildren() > 0 );
        Ogre::Item* body = GetItemBelow( parents[ i+1 ], "Body.skin", 0 );
        ASSERT_TRUE( GUCEF_NULL != body && body->hasSkeleton() && body->getMesh() == GetItemBelow( root, "Body.skin", 0 )->getMesh() );
        ASSERT_TRUE( GUCEF_NULL != body && body->getSubItem( 0 )->getDatablock() == GetItemBelow( root, "Body.skin", 0 )->getSubItem( 0 )->getDatablock() );
    }

    // the weights at rest, the clip in its middle, at its end, and at rest again
    CORE::CString::StringVector clips;
    extras.GetMorphs().GetClipNames( clips );
    ASSERT_TRUE( 1 == clips.size() && "Blink" == clips[ 0 ] );
    ASSERT_TRUE( !extras.GetMorphs().Play( "Walk" ) && !extras.GetMorphs().IsPlaying() );
    for ( UInt32 p=0; p<=LoaderInstanceCount; ++p )
        ASSERT_TRUE( HasPropWeights( parents[ p ], 0.0f, 0.0f ) );
    ASSERT_TRUE( extras.GetMorphs().Play( "Blink" ) && extras.GetMorphs().IsPlaying() );
    extras.Update( GUCEF_NULL, 0.25f );
    for ( UInt32 p=0; p<=LoaderInstanceCount; ++p )
        ASSERT_TRUE( HasPropWeights( parents[ p ], 0.5f, 0.125f ) );
    extras.Update( GUCEF_NULL, 0.25f );
    for ( UInt32 p=0; p<=LoaderInstanceCount; ++p )
        ASSERT_TRUE( HasPropWeights( parents[ p ], 1.0f, 0.25f ) );
    extras.Update( GUCEF_NULL, 5.0f );
    ASSERT_TRUE( HasPropWeights( root, 0.0f, 1.0f ) && !extras.GetMorphs().IsPlaying() );
    extras.GetMorphs().Stop();
    ASSERT_TRUE( HasPropWeights( root, 0.0f, 0.0f ) );
    Float32 weight = 0.0f;
    ASSERT_TRUE( extras.GetMorphs().SetWeight( "Prop", "Smile", 0.75f ) && extras.GetMorphs().GetWeight( "Prop", "Smile", weight ) && 0.75f == weight && HasPropWeights( root, 0.75f, 0.0f ) );
    ASSERT_TRUE( !extras.GetMorphs().SetWeight( "Prop", "Frown", 0.75f ) && !extras.GetMorphs().SetWeight( "Body", "Smile", 0.75f ) );

    // the far level starts at a quarter of the height of the screen, for each by its own distance
    Ogre::Camera* camera = sceneManager->createCamera( "LoaderCamera" );
    camera->setAspectRatio( 1.0f );
    camera->setFOVy( Ogre::Degree( 90.0f ) );
    sceneManager->updateSceneGraph();
    Ogre::Item* body = GetItemBelow( root, "Body.skin", 0 );
    const Ogre::Vector3 centre = body->getWorldAabb().mCenter;
    const Float32 radius = body->getWorldRadius();
    camera->setPosition( centre + Ogre::Vector3( 0.0f, 0.0f, -radius / 0.35f ) );
    camera->getDerivedPosition();
    extras.Update( camera, 0.0f );
    ASSERT_TRUE( ShowsBodyLevel( root, 0 ) );
    for ( UInt32 p=1; p<=LoaderInstanceCount; ++p )
        ASSERT_TRUE( ShowsBodyLevel( parents[ p ], 1 ) );
    camera->setPosition( centre + Ogre::Vector3( 0.0f, 0.0f, -radius / 0.18f ) );
    camera->getDerivedPosition();
    extras.Update( camera, 1.0f );
    ASSERT_TRUE( ShowsBodyLevel( root, 1 ) );

    extras.Clear();
    ASSERT_TRUE( 0 == parents[ 1 ]->numChildren() && GUCEF_NULL == GetItemBelow( root, "Body.skin", 1 ) && 0 != body->getVisibilityFlags() );
    ASSERT_TRUE( HasPropWeights( root, 0.75f, 0.0f ) );
    sceneManager->clearScene( true );
    Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    groups.destroyResourceGroup( LoaderImportGroup );
}

}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextSceneExtrasLoaderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.SceneExtrasLoader" );

    GUCEF_TESTFW_TESTCASE( "Scene extras: a cooked scene with morph targets, levels that are meshes of their own and instances of a prefab is complete with the loader of pluginglueOGRENEXT" )
    try
    {
        ASSERT_TRUE( LoadCookTestPlugin( "assetcookerOGRENEXT", LoaderCookerGroup ) );
        CAssetScene scene;
        BuildFieldScene( scene );
        CCookSettings settings;
        settings.lodPolicy = "source";
        settings.settings.SetAttribute( "instanceBatchOutput", CORE::CString( "expanded" ) );
        ASSERT_TRUE( WriteCookTestAsset( scene, "extras", "models/field.fbx", settings ) );
        CConversionReport report;
        ASSERT_TRUE( CookTestAssets( "ogrenext", "extras", "out", settings, report ) );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        const bool ready = StartTestOgreNext( LoaderEngineGroup );
        ASSERT_TRUE( ready );
        if ( ready )
        {
            try
            {
                CheckLoader( report );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "OgreNext does not read the cooked files: " << e.getFullDescription() );
                ERRORHERE;
            }
        }
        StopTestOgreNext( LoaderEngineGroup );
        UnloadCookTestPlugins( LoaderCookerGroup );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
