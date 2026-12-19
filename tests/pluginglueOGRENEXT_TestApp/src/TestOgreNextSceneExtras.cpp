/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#include "OgreCamera.h"
#include "OgreLight.h"
#include "OgreParticleSystem.h"
#include "OgreParticleSystemManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "pluginglueOGRENEXT_pluginAPI.h"
#include "pluginglueOGRENEXT_CIOgreNextSceneImporter.h"
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#include "pluginglueOGRENEXT_COgreNextParticleStepping.h"
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"

#include "TestOgreNextSupport.h"
#include "TestOgreNextSceneExtras.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRENEXT::COgreNextSceneExtras TExtras;

const CORE::CString ExtrasPluginGroup = "ogrenextsceneextras";
const CORE::CString ExtrasGroup = "OgreNextSceneExtras";
const char* const ExtrasMount = "/ogn_scene_extras";
const char* const ExtrasArchive = "ogn_scene_extras";

/** Makes a post with a lamp on it, and a socket for the prefab that the document of the scene names; fails for the scene "broken" */
class CPostImporter : public PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter
{
    public:

    CPostImporter( void )
        : PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter()
        , importCount( 0 )
    {GUCEF_TRACE;
    }

    virtual ~CPostImporter()
    {GUCEF_TRACE;
    }

    virtual bool ImportScene( const CORE::CString& sceneName, const CORE::CString& group, Ogre::SceneManager& sceneManager,
                              Ogre::SceneNode& dynamicRoot, Ogre::SceneNode& staticRoot, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++importCount;
        Ogre::SceneNode* post = dynamicRoot.createChildSceneNode();
        post->setName( "Post" );
        post->setPosition( 0.0f, 2.0f, 0.0f );
        Ogre::SceneNode* lamp = post->createChildSceneNode();
        lamp->setName( "Lamp" );
        Ogre::Light* light = sceneManager.createLight();
        light->setType( Ogre::Light::LT_SPOTLIGHT );
        light->setPowerScale( 3.0f );
        light->setName( "LampLight" );
        lamp->attachObject( light );
        Ogre::SceneNode* socket = post->createChildSceneNode();
        socket->setName( "Socket" );
        Ogre::SceneNode* stone = staticRoot.createChildSceneNode( Ogre::SCENE_STATIC );
        stone->setName( "Stone" );
        problem = "it is broken";
        return "broken.scene.json" != sceneName && ExtrasGroup == group;
    }

    UInt32 importCount;
};

/*-------------------------------------------------------------------------*/

/** Loads the support library with the NULL render system and the VFS plugin, and initialises the Root with a window */
bool
LoadSystems( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", ExtrasPluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, "OgreNextRenderSystem_NULL", "OgreNextPlugin", false );
    AddBootstrapEntry( *group, "OgreNextPlugin_GucefVFS", "OgreNextPlugin", false );
    if ( !CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) )
        return false;
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& setup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    return setup.InitialiseRoot( "Null" ) && GUCEF_NULL != Ogre::Root::getSingleton().createRenderWindow( "SceneExtrasWindow", 64, 64, false ) && setup.RegisterHlms();
}

void
UnloadSystems( void )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    pluginControl.UnloadPluginGroup( ExtrasPluginGroup );
    pluginControl.ClearMetaDataFromGroup( ExtrasPluginGroup );
    PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

bool
WriteDocuments( void )
{GUCEF_TRACE;

    const CORE::CString dir = MakeCleanTestDir( "sceneextras" );
    return WriteTestFile( dir + "/pack/yard.scene.json", "{}" ) &&
           WriteTestFile( dir + "/pack/yard.scene.gucef.json", "{\"version\":1,\"instanceBatches\":[{\"prefabInstance\":\"post\",\"prefabScene\":\"pack/post.scene.json\",\"nodes\":[\"yard/0/0\",\"yard/0/1\",\"gone\"]}],"
                                                               "\"nodes\":{\"Gate\":{\"prefabScene\":\"pack/post.scene.json\"},\"Fence\":{\"prefabScene\":\"pack/post.scene.json\"},"
                                                               "\"Statue\":{\"morph\":{\"targets\":[\"Smile\"],\"weights\":[0.5]}}}}" ) &&
           WriteTestFile( dir + "/pack/post.scene.json", "{}" ) &&
           // the socket of the post has a lantern
           WriteTestFile( dir + "/pack/post.scene.gucef.json", "{\"version\":1,\"nodes\":{\"Socket\":{\"prefabScene\":\"pack/lantern.scene.json\"}}}" ) &&
           WriteTestFile( dir + "/pack/lantern.scene.json", "{}" ) &&
           WriteTestFile( dir + "/loop.scene.gucef.json", "{\"version\":1,\"nodes\":{\"Socket\":{\"prefabScene\":\"loop.scene.json\"}}}" ) &&
           WriteTestFile( dir + "/usesbroken.scene.gucef.json", "{\"version\":1,\"nodes\":{\"Gate\":{\"prefabScene\":\"broken.scene.json\"}}}" ) &&
           WriteTestFile( dir + "/sparks.scene.gucef.json", "{\"version\":1,\"nodes\":{\"Fire\":{\"particleSystem\":{\"template\":\"fx/ExtrasFire\",\"playOnAwake\":true,\"prewarm\":1.5}},"
                                                            "\"Idle\":{\"particleSystem\":{\"template\":\"fx/ExtrasFire\",\"playOnAwake\":false}},\"Lost\":{\"particleSystem\":{\"template\":\"fx/ExtrasNone\"}}}}" ) &&
           WriteTestFile( dir + "/damaged.scene.gucef.json", "{\"nodes\":{" ) &&
           WriteTestFile( dir + "/swing.scene.gucef.json", "{\"version\":1,\"nodes\":{\"Gate\":{\"prefabScene\":\"bell.scene.json\"},\"Fence\":{\"prefabScene\":\"bell.scene.json\"},"
                                                           "\"Door\":{\"animations\":[{\"name\":\"open/Door\",\"length\":2,\"loop\":false,\"keys\":[{\"time\":0},{\"time\":2,\"position\":[4,0,0]}]}]}}}" ) &&
           WriteTestFile( dir + "/bell.scene.json", "{}" ) &&
           WriteTestFile( dir + "/bell.scene.gucef.json", "{\"version\":1,\"nodes\":{\"Post\":{\"animations\":[{\"name\":\"ring/Post\",\"length\":1,\"loop\":true,\"keys\":[{\"time\":0},{\"time\":1,\"position\":[0,1,0]}]}]}}}" ) &&
           VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( dir, ExtrasArchive, false, false, ExtrasMount );
}

bool
HasProblem( const TExtras& extras, const char* text )
{GUCEF_TRACE;

    for ( size_t p=0; p<extras.GetProblems().size(); ++p )
        if ( extras.GetProblems()[ p ].HasSubstr( text ) >= 0 )
            return true;
    return false;
}

Ogre::SceneNode*
AddNode( Ogre::SceneNode* parent, const char* name )
{GUCEF_TRACE;

    Ogre::SceneNode* node = parent->createChildSceneNode();
    node->setName( name );
    return node;
}

/** The lights that OgreNext sees in the scene manager: those of the hidden import of a prefab are not shown */
UInt32
CountShownLights( Ogre::SceneNode* node )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<node->numAttachedObjects(); ++i )
        if ( "Light" == node->getAttachedObject( i )->getMovableType() && node->getAttachedObject( i )->getVisible() )
            ++count;
    for ( size_t c=0; c<node->numChildren(); ++c )
        count += CountShownLights( static_cast< Ogre::SceneNode* >( node->getChild( c ) ) );
    return count;
}

}

/*-------------------------------------------------------------------------*/

static void
TestPrefabInstances( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Scene extras: every node of an instance batch and every empty node with a prefab scene gets the content of the prefab, with the prefabs in it, from one import per prefab" )
        try
        {
            ASSERT_TRUE( "pack/yard.scene.gucef.json" == TExtras::GetNameForScene( "pack/yard.scene.json" ) );
            ASSERT_TRUE( TExtras::GetNameForScene( "yard.scene" ).IsNULLOrEmpty() && TExtras::GetNameForScene( ".scene.json" ).IsNULLOrEmpty() );

            Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1, "SceneExtras" );
            Ogre::SceneNode* root = sceneManager->getRootSceneNode()->createChildSceneNode();
            Ogre::SceneNode* first = AddNode( root, "yard/0/0" );
            first->setPosition( 5.0f, 0.0f, 0.0f );
            Ogre::SceneNode* second = AddNode( root, "yard/0/1" );
            Ogre::SceneNode* gate = AddNode( root, "Gate" );
            Ogre::SceneNode* fence = AddNode( root, "Fence" );
            AddNode( fence, "Plank" );
            AddNode( root, "Statue" );

            CPostImporter importer;
            TExtras extras;
            ASSERT_TRUE( extras.Load( "pack/yard.scene.json", ExtrasGroup, "Meshes" ) );
            CORE::CString::StringVector prefabs;
            extras.GetPrefabScenes( prefabs );
            ASSERT_TRUE( 2 == prefabs.size() && "pack/lantern.scene.json" == prefabs[ 0 ] && "pack/post.scene.json" == prefabs[ 1 ] );
            ASSERT_TRUE( extras.ImportMeshes() && 0 == extras.GetImportedMeshCount() );
            extras.Apply( *sceneManager, *root, GUCEF_NULL, &importer );

            // three posts with a lantern each; the fence has content of its own
            ASSERT_TRUE( 2 == importer.importCount && 6 == extras.GetPrefabInstanceCount() );
            ASSERT_TRUE( 2 == first->numChildren() && 2 == second->numChildren() && 2 == gate->numChildren() && 1 == fence->numChildren() );
            ASSERT_TRUE( 6 == CountShownLights( root ) );
            if ( 2 == first->numChildren() )
            {
                Ogre::SceneNode* post = static_cast< Ogre::SceneNode* >( first->getChild( 0 ) );
                ASSERT_TRUE( "Post" == post->getName() && 2 == post->numChildren() );
                ASSERT_TRUE( post->_getDerivedPositionUpdated().positionEquals( Ogre::Vector3( 5.0f, 2.0f, 0.0f ), 0.001f ) );
                Ogre::SceneNode* lamp = static_cast< Ogre::SceneNode* >( post->getChild( 0 ) );
                ASSERT_TRUE( 1 == lamp->numAttachedObjects() );
                if ( 1 == lamp->numAttachedObjects() )
                {
                    Ogre::Light* light = static_cast< Ogre::Light* >( lamp->getAttachedObject( 0 ) );
                    ASSERT_TRUE( Ogre::Light::LT_SPOTLIGHT == light->getType() && 3.0f == light->getPowerScale() && "LampLight" == light->getName() && light->getVisible() );
                }
                ASSERT_TRUE( 2 == static_cast< Ogre::SceneNode* >( post->getChild( 1 ) )->numChildren() );
                ASSERT_TRUE( "Stone" == first->getChild( 1 )->getName() && !first->getChild( 1 )->isStatic() );
            }
            ASSERT_TRUE( 2 == extras.GetProblems().size() && HasProblem( extras, "The node gone of an instance" ) && HasProblem( extras, "The morph targets of the node Statue cannot be shown: it has no item" ) );
            extras.Update( GUCEF_NULL, 0.1f );

            extras.Clear();
            ASSERT_TRUE( 0 == first->numChildren() && 0 == second->numChildren() && 0 == gate->numChildren() && 1 == fence->numChildren() );
            ASSERT_TRUE( extras.GetProblems().empty() && 0 == extras.GetPrefabInstanceCount() );

            // without an importer the instances stay empty, which is said once
            ASSERT_TRUE( extras.Load( "pack/yard.scene.json", ExtrasGroup, "Meshes" ) );
            extras.Apply( *sceneManager, *root, GUCEF_NULL, GUCEF_NULL );
            ASSERT_TRUE( 0 == first->numChildren() && 3 == extras.GetProblems().size() && HasProblem( extras, "pack/post.scene.json cannot be imported, its instances are empty: the application has no importer" ) );
            extras.Clear();
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestProblems( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Scene extras: a prefab with itself in it ends, a prefab that cannot be imported leaves nothing behind, and a document that is missing or damaged is told apart" )
        try
        {
            Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1, "SceneExtras" );
            Ogre::SceneNode* root = sceneManager->getRootSceneNode()->createChildSceneNode();
            Ogre::SceneNode* socket = AddNode( root, "Socket" );
            Ogre::SceneNode* gate = AddNode( root, "Gate" );
            CPostImporter importer;
            {
                TExtras extras;
                ASSERT_TRUE( extras.Load( "loop.scene.json", ExtrasGroup, "Meshes" ) );
                extras.Apply( *sceneManager, *root, GUCEF_NULL, &importer );
                ASSERT_TRUE( 1 == importer.importCount && (UInt32) TExtras::MaxPrefabDepth == extras.GetPrefabInstanceCount() );
                ASSERT_TRUE( 1 == extras.GetProblems().size() && HasProblem( extras, "loop.scene.json is too deep in other prefabs or has itself in it" ) );
            }
            ASSERT_TRUE( 0 == socket->numChildren() );

            TExtras extras;
            ASSERT_TRUE( extras.Load( "usesbroken.scene.json", ExtrasGroup, "Meshes" ) );
            extras.Apply( *sceneManager, *root, GUCEF_NULL, &importer );
            ASSERT_TRUE( 0 == extras.GetPrefabInstanceCount() && 0 == gate->numChildren() && HasProblem( extras, "its instances are empty: it is broken" ) );

            ASSERT_TRUE( extras.Load( "nodocument.scene.json", ExtrasGroup, "Meshes" ) && extras.GetProblems().empty() );
            extras.Apply( *sceneManager, *root, GUCEF_NULL, &importer );
            ASSERT_FALSE( extras.Load( "damaged.scene.json", ExtrasGroup, "Meshes" ) );
            ASSERT_TRUE( 1 == extras.GetProblems().size() && HasProblem( extras, "damaged.scene.gucef.json" ) );
            extras.Clear();
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestParticleSystems( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Scene extras: a node with a particle system gets a system of the template in the queue group of the particles, which emits when it plays on awake, and an unknown template is told" )
        try
        {
            Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1, "SceneExtras" );
            Ogre::SceneNode* root = sceneManager->getRootSceneNode()->createChildSceneNode();
            Ogre::SceneNode* fire = AddNode( root, "Fire" );
            Ogre::SceneNode* idle = AddNode( root, "Idle" );
            Ogre::SceneNode* lost = AddNode( root, "Lost" );
            Ogre::ParticleSystemManager::getSingleton().createTemplate( "fx/ExtrasFire", ExtrasGroup.STL_String() );

            TExtras extras;
            ASSERT_TRUE( extras.Load( "sparks.scene.json", ExtrasGroup, "Meshes" ) );
            extras.Apply( *sceneManager, *root, GUCEF_NULL, GUCEF_NULL );
            ASSERT_TRUE( 2 == extras.GetParticleSystemCount() && 1 == fire->numAttachedObjects() && 1 == idle->numAttachedObjects() && 0 == lost->numAttachedObjects() );
            if ( 1 == fire->numAttachedObjects() && 1 == idle->numAttachedObjects() )
            {
                ASSERT_TRUE( Ogre::ParticleSystemFactory::FACTORY_TYPE_NAME == fire->getAttachedObject( 0 )->getMovableType() );
                const Ogre::ParticleSystem* burning = static_cast< Ogre::ParticleSystem* >( fire->getAttachedObject( 0 ) );
                ASSERT_TRUE( burning->getEmitting() && 230 == burning->getRenderQueueGroup() );
                ASSERT_FALSE( static_cast< Ogre::ParticleSystem* >( idle->getAttachedObject( 0 ) )->getEmitting() );
            }
            ASSERT_TRUE( fabsf( PLUGINGLUE::OGRENEXT::COgreNextParticleStepping::GetPrewarm( fire ) - 1.5f ) < 0.0001f );
            ASSERT_TRUE( fabsf( PLUGINGLUE::OGRENEXT::COgreNextParticleStepping::GetPrewarm( idle ) ) < 0.0001f );
            ASSERT_TRUE( 1 == extras.GetProblems().size() && HasProblem( extras, "the template fx/ExtrasNone is not known" ) );
            extras.Clear();
            ASSERT_TRUE( 0 == extras.GetParticleSystemCount() && 0 == fire->numAttachedObjects() && 0 == idle->numAttachedObjects() );
            Ogre::ParticleSystemManager::getSingleton().removeTemplate( "fx/ExtrasFire" );
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestNodeClips( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Scene extras: the clips of nodes are animations of the scene manager that start switched off and move their node from its place, each instance of a prefab has its own" )
        try
        {
            Ogre::SceneManager* sceneManager = Ogre::Root::getSingleton().createSceneManager( Ogre::ST_GENERIC, 1, "SceneExtras" );
            Ogre::SceneNode* root = sceneManager->getRootSceneNode()->createChildSceneNode();
            Ogre::SceneNode* gate = AddNode( root, "Gate" );
            Ogre::SceneNode* fence = AddNode( root, "Fence" );
            Ogre::SceneNode* door = AddNode( root, "Door" );
            door->setPosition( 1.0f, 2.0f, 3.0f );

            CPostImporter importer;
            TExtras extras;
            ASSERT_TRUE( extras.Load( "swing.scene.json", ExtrasGroup, "Meshes" ) );
            extras.Apply( *sceneManager, *root, GUCEF_NULL, &importer );
            ASSERT_TRUE( extras.GetProblems().empty() && 3 == extras.GetAnimationNames().size() );
            const char* const names[ 3 ] = { "open/Door", "Gate/ring/Post", "Fence/ring/Post" };
            bool found = true;
            for ( UInt32 n=0; n<3; ++n )
                found = found && sceneManager->hasAnimation( names[ n ] ) && sceneManager->hasAnimationState( names[ n ] ) && !sceneManager->getAnimationState( names[ n ] )->getEnabled();
            ASSERT_TRUE( found && 2 == gate->numChildren() && 2 == fence->numChildren() );
            if ( found && 2 == gate->numChildren() && 2 == fence->numChildren() )
            {
                ASSERT_FALSE( sceneManager->getAnimationState( "open/Door" )->getLoop() );
                ASSERT_TRUE( sceneManager->getAnimationState( "Gate/ring/Post" )->getLoop() );
                sceneManager->getAnimationState( "open/Door" )->setEnabled( true );
                sceneManager->getAnimationState( "open/Door" )->setTimePosition( 1.0f );
                sceneManager->getAnimationState( "Fence/ring/Post" )->setEnabled( true );
                sceneManager->getAnimationState( "Fence/ring/Post" )->setTimePosition( 0.5f );
                // the second time the scene manager has put the nodes back to where they were
                sceneManager->_applySceneAnimations();
                sceneManager->_applySceneAnimations();
                ASSERT_TRUE( door->getPosition().positionEquals( Ogre::Vector3( 3.0f, 2.0f, 3.0f ), 0.001f ) );
                ASSERT_TRUE( fence->getChild( 0 )->getPosition().positionEquals( Ogre::Vector3( 0.0f, 2.5f, 0.0f ), 0.001f ) );
                ASSERT_TRUE( gate->getChild( 0 )->getPosition().positionEquals( Ogre::Vector3( 0.0f, 2.0f, 0.0f ), 0.001f ) );
            }
            extras.Clear();
            ASSERT_TRUE( extras.GetAnimationNames().empty() && !sceneManager->hasAnimation( "open/Door" ) && !sceneManager->hasAnimationState( "Gate/ring/Post" ) );
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformSceneExtrasTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.SceneExtras" );

    GUCEF_TESTFW_TESTCASE( "Scene extras: the systems and the documents of the tests" )
        ASSERT_TRUE( LoadJsonCodec() && WriteDocuments() && LoadSystems() );
        if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
        {
            Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
            groups.addResourceLocation( ExtrasMount, "GucefVFS", ExtrasGroup.STL_String() );
            groups.initialiseResourceGroup( ExtrasGroup.STL_String(), false );
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        TestPrefabInstances();
        TestParticleSystems();
        TestNodeClips();
        TestProblems();
    }
    UnloadSystems();
    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( ExtrasArchive );
    RemoveTestWorkDir();
}

/*-------------------------------------------------------------------------*/
