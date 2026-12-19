/*
 *  pluginglueOGRE_TestApp: Tests of the instance expansion loader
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

#include "OgreArchiveManager.h"
#include "OgreEntity.h"
#include "OgreException.h"
#include "OgreInstancedEntity.h"
#include "OgreManualObject.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgrePass.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreStaticGeometry.h"
#include "OgreTechnique.h"
#include "OgreCodec.h"

#include "gucefCORE.h"
#include "CDynamicBuffer.h"
#include "CDynamicBufferAccess.h"
#include "pluginglueOGRECOMMON_COgreIOAccessArchive.h"
#include "pluginglueOGRE_COgreGlobal.h"
#include "pluginglueOGRE_COgreRootSetup.h"
#include "pluginglueOGRE_pluginAPI.h"
#include "pluginglueOGRE_CInstanceExpansionLoader.h"

#include "TestSupport.h"
#include "TestRenderScene.h"
#include "TestInstanceExpansionLoader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef PLUGINGLUE::OGRE::CInstanceExpansionLoader  TLoader;

const char* const OgrePluginGroup = "ogreexpansiontests";
const char* const ExpansionGroup = "pluginglueOGRE_TestApp/Expansion";
const char* const ExpansionLocation = "pluginglueOGRE_TestApp_ExpansionMemory";
const char* const QuadMesh = "ExpansionQuad.mesh";
const char* const QuadMaterial = "pluginglueOGRE_TestApp/ExpansionQuad";
const char* const GroupName = "Level/Trees";
const char* const ManagerName = "Level/Trees/0";
const char* const BatchNode = "Trees";

/*-------------------------------------------------------------------------*/

void
AddPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgrePlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

/*-------------------------------------------------------------------------*/

/** A cell of two instances of the quad as the cooker writes a chunk: a cell node with an instance node per instance */
CORE::CString
MakeChunk( const char* cell, UInt32 firstIndex, Float32 x, const char* entityAttributes )
{GUCEF_TRACE;

    CORE::CString text = "<scene formatVersion=\"1.1\">\n <nodes>\n  <node name=\"" + CORE::CString( BatchNode ) + "/" + cell + "\">\n";
    for ( UInt32 i=0; i<2; ++i )
    {
        const CORE::CString index = CORE::UInt32ToString( firstIndex + i );
        text += "   <node name=\"" + CORE::CString( BatchNode ) + "/" + index + "\">\n";
        text += "    <position x=\"" + CORE::FloatToString( x + 2.0f * i ) + "\" y=\"0\" z=\"0\" />\n";
        text += "    <entity name=\"" + CORE::CString( BatchNode ) + "/" + index + "\" meshFile=\"" + QuadMesh + "\" " + entityAttributes + " />\n";
        text += "   </node>\n";
    }
    text += "  </node>\n </nodes>\n</scene>\n";
    return text;
}

/*-------------------------------------------------------------------------*/

bool
AddMemoryFile( PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive& archive, const char* name, const CORE::CString& content )
{GUCEF_TRACE;

    CORE::CDynamicBuffer* buffer = GUCEF_NEW CORE::CDynamicBuffer( content.C_String(), content.Length(), true );
    return archive.AddResource( name, CORE::IOAccessPtr( GUCEF_NEW CORE::CDynamicBufferAccess( buffer, true ) ) );
}

/*-------------------------------------------------------------------------*/

/** The Ogre systems with the OpenGL 3+ render system, a headless window, the DotScene plugin, the quad mesh and the two chunk files in memory */
bool
SetUpOgre( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRE::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;
    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", OgrePluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddPluginEntry( *group, "OgreRenderSystem_GL3Plus" );
    AddPluginEntry( *group, "OgrePlugin_GucefVFS" );
    AddPluginEntry( *group, "OgrePlugin_DotScene" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

    PLUGINGLUE::OGRE::COgreRootSetup& setup = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup();
    CORE::CString::StringVector renderSystems;
    renderSystems.push_back( "OpenGL 3+ Rendering Subsystem" );
    setup.SetRenderSystems( renderSystems );
    if ( !setup.CreateRoot() || !setup.InitialiseRoot() )
        return false;
    Ogre::NameValuePairList params;
    params[ "hidden" ] = "true";
    if ( GUCEF_NULL == setup.GetRoot()->createRenderWindow( "pluginglueOGRE_TestApp_Expansion", 64, 64, false, &params ) )
        return false;

    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    groups.createResourceGroup( ExpansionGroup );
    Ogre::ArchiveManager& archives = Ogre::ArchiveManager::getSingleton();
    if ( !archives.hasArchiveFactory( "GucefIOAccess" ) )
        return false;
    Ogre::Archive* archive = archives.load( ExpansionLocation, "GucefIOAccess", true );
    PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive* memory = PLUGINGLUE::OGRECOMMON::COgreIOAccessArchive::FromArchive( archive, "GucefIOAccess" );
    if ( GUCEF_NULL == memory )
        return false;
    if ( !AddMemoryFile( *memory, "level.inst0_0.scene", MakeChunk( "cell_0_0", 0, 10.0f, "static=\"Level/Trees\"" ) ) ||
         !AddMemoryFile( *memory, "level.inst0_1.scene", MakeChunk( "cell_1_0", 2, 70.0f, "" ) ) ||
         !AddMemoryFile( *memory, "level.inst0_2.scene", MakeChunk( "cell_2_0", 4, 130.0f, ( "instanced=\"" + CORE::CString( ManagerName ) + "\" material=\"" + QuadMaterial + "\"" ).C_String() ) ) ||
         !AddMemoryFile( *memory, "broken.scene", "this is no scene" ) )
        return false;
    groups.addResourceLocation( ExpansionLocation, "GucefIOAccess", ExpansionGroup, true );
    groups.initialiseResourceGroup( ExpansionGroup );

    Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create( QuadMaterial, ExpansionGroup );
    material->getTechnique( 0 )->getPass( 0 )->setLightingEnabled( false );
    Ogre::ManualObject quad( "expansionQuad" );
    quad.begin( QuadMaterial, Ogre::RenderOperation::OT_TRIANGLE_LIST, ExpansionGroup );
    const float corners[ 4 ][ 2 ] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad.position( corners[ i ][ 0 ], corners[ i ][ 1 ], 0.0f );
        quad.normal( 0.0f, 0.0f, 1.0f );
    }
    quad.triangle( 0, 1, 2 );
    quad.triangle( 0, 2, 3 );
    quad.end();
    quad.convertToMesh( QuadMesh, ExpansionGroup );
    return true;
}

/*-------------------------------------------------------------------------*/

void
TearDownOgre( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::MeshManager::getSingletonPtr() && Ogre::MeshManager::getSingleton().resourceExists( QuadMesh, ExpansionGroup ) )
        Ogre::MeshManager::getSingleton().remove( QuadMesh, ExpansionGroup );
    if ( GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( ExpansionGroup ) )
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( ExpansionGroup );
    if ( GUCEF_NULL != Ogre::ArchiveManager::getSingletonPtr() )
        Ogre::ArchiveManager::getSingleton().unload( ExpansionLocation );
    PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().DestroyRoot();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgrePluginGroup );
    PLUGINGLUE::OGRE::GUCEFPlugin_Unload();
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
AddEntry( CORE::CDataNode& list )
{GUCEF_TRACE;

    return list.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
}

/*-------------------------------------------------------------------------*/

/** The manifest of a batch with one static geometry group, one instance manager and the given chunks */
CORE::CDataNode
MakeManifest( const char* technique, UInt32 chunkCount )
{GUCEF_TRACE;

    CORE::CDataNode manifest( "gupexp", GUCEF_DATATYPE_OBJECT );
    manifest.SetAttribute( "format", "gupexp" );
    manifest.SetAttribute( "version", 1 );
    manifest.SetAttribute( "output", "expanded" );
    manifest.SetAttribute( "method", "staticGeometry" );

    CORE::CDataNode* chunks = manifest.AddChild( "chunks", GUCEF_DATATYPE_ARRAY );
    static const char* const files[] = { "level.inst0_0.scene", "level.inst0_1.scene", "level.inst0_2.scene" };
    for ( UInt32 i=0; i<chunkCount && i<3; ++i )
    {
        CORE::CDataNode* chunk = AddEntry( *chunks );
        chunk->SetAttribute( "file", files[ i ] );
        chunk->SetAttribute( "parentNode", BatchNode );
        chunk->SetAttribute( "instances", 2 );
    }

    CORE::CDataNode* group = AddEntry( *manifest.AddChild( "staticGeometry", GUCEF_DATATYPE_ARRAY ) );
    group->SetAttribute( "name", GroupName );
    group->SetAttribute( "regionSize", 64.0f );
    group->SetAttribute( "renderingDistance", 250.0f );
    group->SetAttribute( "castShadows", true );
    group->SetAttribute( "visibilityFlags", 5 );

    CORE::CDataNode* manager = AddEntry( *manifest.AddChild( "instanceManagers", GUCEF_DATATYPE_ARRAY ) );
    manager->SetAttribute( "name", ManagerName );
    manager->SetAttribute( "mesh", QuadMesh );
    manager->SetAttribute( "subMesh", 0 );
    manager->SetAttribute( "technique", technique );
    manager->SetAttribute( "instancesPerBatch", 64 );
    return manifest;
}

/*-------------------------------------------------------------------------*/

bool
HasEntity( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    return sceneManager.hasMovableObject( name.STL_String(), "Entity" );
}

/*-------------------------------------------------------------------------*/

void
TestPrepare( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "InstanceExpansionLoader: Prepare creates the static geometry group and the instance manager the manifest names, Clear destroys them" )
        Ogre::SceneManager* sceneManager = GUCEF_NULL;
        try
        {
            sceneManager = Ogre::Root::getSingleton().createSceneManager();
            TLoader loader;
            const CORE::CDataNode manifest = MakeManifest( "HWInstancingBasic", 2 );
            ASSERT_TRUE( loader.Prepare( *sceneManager, manifest, ExpansionGroup ) );
            ASSERT_TRUE( loader.IsPrepared() );
            ASSERT_FALSE( loader.IsFinished() );
            ASSERT_TRUE( 1 == loader.GetStaticGeometryCount() );
            ASSERT_TRUE( 1 == loader.GetInstanceManagerCount() );
            ASSERT_TRUE( 2 == loader.GetManifestChunkCount() );
            ASSERT_TRUE( 0 == loader.GetChunkCount() );
            ASSERT_TRUE( "expanded" == loader.GetOutput() );
            ASSERT_TRUE( "staticGeometry" == loader.GetMethod() );
            ASSERT_TRUE( sceneManager->hasStaticGeometry( GroupName ) );
            ASSERT_TRUE( sceneManager->hasInstanceManager( ManagerName ) );
            Ogre::StaticGeometry* group = sceneManager->getStaticGeometry( GroupName );
            ASSERT_TRUE( Ogre::Vector3( 64.0f, 64.0f, 64.0f ) == group->getRegionDimensions() );
            ASSERT_TRUE( 250.0f == group->getRenderingDistance() );
            ASSERT_TRUE( group->getCastShadows() );
            ASSERT_TRUE( Ogre::InstanceManager::HWInstancingBasic == sceneManager->getInstanceManager( ManagerName )->getInstancingTechnique() );

            // a second loader cannot take the same names
            TLoader second;
            ASSERT_FALSE( second.Prepare( *sceneManager, manifest, ExpansionGroup ) );
            ASSERT_TRUE( second.GetProblem().HasSubstr( "exists already" ) >= 0 );
            ASSERT_FALSE( second.IsPrepared() );
            ASSERT_TRUE( sceneManager->hasStaticGeometry( GroupName ) );

            loader.Clear();
            ASSERT_FALSE( loader.IsPrepared() );
            ASSERT_TRUE( 0 == loader.GetStaticGeometryCount() );
            ASSERT_FALSE( sceneManager->hasStaticGeometry( GroupName ) );
            ASSERT_FALSE( sceneManager->hasInstanceManager( ManagerName ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "InstanceExpansionLoader tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( GUCEF_NULL != sceneManager )
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstanceExpansionLoader: a manifest that is not one, of a later version or with an unknown technique fails and leaves nothing behind" )
        Ogre::SceneManager* sceneManager = GUCEF_NULL;
        try
        {
            sceneManager = Ogre::Root::getSingleton().createSceneManager();
            TLoader loader;
            CORE::CDataNode other = MakeManifest( "HWInstancingBasic", 1 );
            other.SetAttribute( "format", "gupinst" );
            ASSERT_FALSE( loader.Prepare( *sceneManager, other, ExpansionGroup ) );
            ASSERT_TRUE( loader.GetProblem().HasSubstr( "gupinst" ) >= 0 );

            CORE::CDataNode later = MakeManifest( "HWInstancingBasic", 1 );
            later.SetAttribute( "version", 2 );
            ASSERT_FALSE( loader.Prepare( *sceneManager, later, ExpansionGroup ) );
            ASSERT_TRUE( loader.GetProblem().HasSubstr( "version 2" ) >= 0 );

            // the static geometry group comes first: the failing manager removes it again
            ASSERT_FALSE( loader.Prepare( *sceneManager, MakeManifest( "NoSuchTechnique", 1 ), ExpansionGroup ) );
            ASSERT_TRUE( loader.GetProblem().HasSubstr( "NoSuchTechnique" ) >= 0 );
            ASSERT_FALSE( sceneManager->hasStaticGeometry( GroupName ) );
            ASSERT_FALSE( sceneManager->hasInstanceManager( ManagerName ) );
            ASSERT_TRUE( 0 == loader.GetStaticGeometryCount() );

            // every technique name of the cooker
            static const char* const techniques[] = { "ShaderBased", "TextureVTF", "HWInstancingBasic", "HWInstancingVTF" };
            static const Ogre::InstanceManager::InstancingTechnique expected[] = { Ogre::InstanceManager::ShaderBased, Ogre::InstanceManager::TextureVTF,
                                                                                    Ogre::InstanceManager::HWInstancingBasic, Ogre::InstanceManager::HWInstancingVTF };
            for ( UInt32 i=0; i<4; ++i )
            {
                ASSERT_TRUE( loader.Prepare( *sceneManager, MakeManifest( techniques[ i ], 1 ), ExpansionGroup ) );
                ASSERT_TRUE( expected[ i ] == sceneManager->getInstanceManager( ManagerName )->getInstancingTechnique() );
                loader.Clear();
            }

            // a chunk without a file
            CORE::CDataNode noFile = MakeManifest( "HWInstancingBasic", 1 );
            noFile.FindChild( "chunks" )->GetFirstChild()->SetAttribute( "file", "" );
            ASSERT_FALSE( loader.Prepare( *sceneManager, noFile, ExpansionGroup ) );
            ASSERT_FALSE( sceneManager->hasStaticGeometry( GroupName ) );

            // LoadChunks and Finish need Prepare
            ASSERT_FALSE( loader.LoadChunks( *sceneManager, ExpansionGroup ) );
            ASSERT_FALSE( loader.Finish() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "InstanceExpansionLoader tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( GUCEF_NULL != sceneManager )
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestChunks( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "InstanceExpansionLoader: LoadChunks loads three chunk files below the batch node, Finish builds the static geometry, Clear removes all" )
        Ogre::SceneManager* sceneManager = GUCEF_NULL;
        try
        {
            ASSERT_TRUE( Ogre::Codec::isCodecRegistered( "scene" ) );
            sceneManager = Ogre::Root::getSingleton().createSceneManager();
            Ogre::SceneNode* level = sceneManager->getRootSceneNode()->createChildSceneNode( "Level" );
            Ogre::SceneNode* batch = level->createChildSceneNode( BatchNode );
            batch->setPosition( 0.0f, 5.0f, 0.0f );

            TLoader loader;
            ASSERT_TRUE( loader.Prepare( *sceneManager, MakeManifest( "HWInstancingBasic", 3 ), ExpansionGroup ) );
            ASSERT_TRUE( loader.LoadChunks( *sceneManager, ExpansionGroup ) );
            ASSERT_TRUE( 3 == loader.GetChunkCount() );
            ASSERT_TRUE( 6 == loader.GetInstanceCount() );
            ASSERT_TRUE( 3 == loader.GetChunkNodes().size() );
            ASSERT_TRUE( 3 == batch->numChildren() );

            // the cells and the instance nodes with their placement relative to the batch node
            ASSERT_TRUE( sceneManager->hasSceneNode( "Trees/cell_0_0" ) );
            ASSERT_TRUE( sceneManager->hasSceneNode( "Trees/cell_1_0" ) );
            ASSERT_TRUE( sceneManager->hasSceneNode( "Trees/cell_2_0" ) );
            for ( UInt32 i=0; i<6; ++i )
                ASSERT_TRUE( sceneManager->hasSceneNode( ( "Trees/" + CORE::UInt32ToString( i ) ).STL_String() ) );
            Ogre::SceneNode* third = sceneManager->getSceneNode( "Trees/3" );
            ASSERT_TRUE( third->getParentSceneNode() == sceneManager->getSceneNode( "Trees/cell_1_0" ) );
            ASSERT_TRUE( Ogre::Vector3( 72.0f, 0.0f, 0.0f ) == third->getPosition() );
            third->_update( true, true );
            ASSERT_TRUE( Ogre::Vector3( 72.0f, 5.0f, 0.0f ) == third->_getDerivedPosition() );

            // chunk 1: entities given to the static geometry group stay unattached; chunk 2: plain entities; chunk 3: instanced entities
            ASSERT_TRUE( HasEntity( *sceneManager, "Trees/0" ) );
            ASSERT_FALSE( sceneManager->getEntity( "Trees/0" )->isAttached() );
            ASSERT_TRUE( 0 == sceneManager->getSceneNode( "Trees/0" )->numAttachedObjects() );
            ASSERT_TRUE( sceneManager->getEntity( "Trees/2" )->isAttached() );
            ASSERT_TRUE( sceneManager->getSceneNode( "Trees/2" )->getAttachedObject( 0 ) == sceneManager->getEntity( "Trees/2" ) );
            for ( UInt32 i=4; i<6; ++i )
            {
                Ogre::SceneNode* node = sceneManager->getSceneNode( ( "Trees/" + CORE::UInt32ToString( i ) ).STL_String() );
                ASSERT_TRUE( 1 == node->numAttachedObjects() );
                ASSERT_TRUE( GUCEF_NULL != dynamic_cast< Ogre::InstancedEntity* >( node->getAttachedObject( 0 ) ) );
            }

            // Finish builds the group (regions of 64 m: the instances at 10 and 12 m share one) and drops the entities it copied
            Ogre::StaticGeometry* group = sceneManager->getStaticGeometry( GroupName );
            ASSERT_TRUE( group->getRegions().empty() );
            ASSERT_TRUE( loader.Finish() );
            ASSERT_TRUE( loader.IsFinished() );
            ASSERT_TRUE( 1 == group->getRegions().size() );
            ASSERT_TRUE( 5 == group->getVisibilityFlags() );
            ASSERT_TRUE( 250.0f == group->getRenderingDistance() );
            ASSERT_FALSE( HasEntity( *sceneManager, "Trees/0" ) );
            ASSERT_FALSE( HasEntity( *sceneManager, "Trees/1" ) );
            ASSERT_TRUE( HasEntity( *sceneManager, "Trees/2" ) );
            ASSERT_TRUE( sceneManager->hasSceneNode( "Trees/0" ) );

            loader.Clear();
            ASSERT_TRUE( 0 == batch->numChildren() );
            for ( UInt32 i=0; i<6; ++i )
                ASSERT_FALSE( sceneManager->hasSceneNode( ( "Trees/" + CORE::UInt32ToString( i ) ).STL_String() ) );
            ASSERT_FALSE( HasEntity( *sceneManager, "Trees/2" ) );
            ASSERT_FALSE( HasEntity( *sceneManager, "Trees/3" ) );
            ASSERT_FALSE( sceneManager->hasStaticGeometry( GroupName ) );
            ASSERT_FALSE( sceneManager->hasInstanceManager( ManagerName ) );
            ASSERT_TRUE( sceneManager->hasSceneNode( BatchNode ) );
            ASSERT_TRUE( 0 == loader.GetChunkCount() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "InstanceExpansionLoader tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( GUCEF_NULL != sceneManager )
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstanceExpansionLoader: a name prefix applies to the parent node and every chunk name; a missing parent node or a broken chunk fails" )
        Ogre::SceneManager* sceneManager = GUCEF_NULL;
        try
        {
            sceneManager = Ogre::Root::getSingleton().createSceneManager();
            Ogre::SceneNode* batch = sceneManager->getRootSceneNode()->createChildSceneNode( "copy:Trees" );

            TLoader loader;
            ASSERT_TRUE( loader.Prepare( *sceneManager, MakeManifest( "HWInstancingBasic", 2 ), ExpansionGroup ) );
            ASSERT_FALSE( loader.LoadChunks( *sceneManager, ExpansionGroup ) );
            ASSERT_TRUE( loader.GetProblem().HasSubstr( "which the scene does not have" ) >= 0 );
            ASSERT_TRUE( 0 == loader.GetChunkCount() );

            ASSERT_TRUE( loader.LoadChunks( *sceneManager, ExpansionGroup, "copy:" ) );
            ASSERT_TRUE( 2 == loader.GetChunkCount() );
            ASSERT_TRUE( 2 == batch->numChildren() );
            ASSERT_TRUE( sceneManager->hasSceneNode( "copy:Trees/cell_0_0" ) );
            ASSERT_TRUE( sceneManager->hasSceneNode( "copy:Trees/3" ) );
            ASSERT_TRUE( HasEntity( *sceneManager, "copy:Trees/3" ) );
            ASSERT_FALSE( sceneManager->hasSceneNode( "Trees/3" ) );
            ASSERT_TRUE( loader.Finish() );
            loader.Clear();
            ASSERT_TRUE( 0 == batch->numChildren() );

            // a chunk file that is no scene adds nothing: that is a failure
            CORE::CDataNode broken = MakeManifest( "HWInstancingBasic", 1 );
            broken.FindChild( "chunks" )->GetFirstChild()->SetAttribute( "file", "broken.scene" );
            ASSERT_TRUE( loader.Prepare( *sceneManager, broken, ExpansionGroup ) );
            ASSERT_FALSE( loader.LoadChunks( *sceneManager, ExpansionGroup, "copy:" ) );
            ASSERT_TRUE( loader.GetProblem().HasSubstr( "broken.scene" ) >= 0 );
            ASSERT_TRUE( 0 == loader.GetChunkCount() );

            // a chunk file that does not exist
            CORE::CDataNode missing = MakeManifest( "HWInstancingBasic", 1 );
            missing.FindChild( "chunks" )->GetFirstChild()->SetAttribute( "file", "missing.scene" );
            ASSERT_TRUE( loader.Prepare( *sceneManager, missing, ExpansionGroup ) );
            ASSERT_FALSE( loader.LoadChunks( *sceneManager, ExpansionGroup, "copy:" ) );
            ASSERT_TRUE( loader.GetProblem().HasSubstr( "missing.scene" ) >= 0 );

            // the scene manager goes first: Clear only forgets
            ASSERT_TRUE( loader.Prepare( *sceneManager, MakeManifest( "HWInstancingBasic", 1 ), ExpansionGroup ) );
            ASSERT_TRUE( loader.LoadChunks( *sceneManager, ExpansionGroup, "copy:" ) );
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
            sceneManager = GUCEF_NULL;
            loader.Clear();
            ASSERT_FALSE( loader.IsPrepared() );
            ASSERT_TRUE( 0 == loader.GetChunkNodes().size() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "InstanceExpansionLoader tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( GUCEF_NULL != sceneManager )
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformInstanceExpansionLoaderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.InstanceExpansionLoader" );

    GUCEF_TESTFW_TESTCASE( "InstanceExpansionLoader: a new loader holds no groups, managers or chunks and cannot finish" )
    try
    {
        TLoader loader;
        ASSERT_TRUE( 0 == loader.GetStaticGeometryCount() );
        ASSERT_TRUE( 0 == loader.GetInstanceManagerCount() );
        ASSERT_TRUE( 0 == loader.GetChunkCount() );
        ASSERT_FALSE( loader.IsPrepared() );
        ASSERT_FALSE( loader.Finish() );
        ASSERT_FALSE( loader.GetProblem().IsNULLOrEmpty() );
        loader.Clear();
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    const CORE::CString reason = GetNoRenderReason();
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "InstanceExpansionLoader: the Ogre systems with the OpenGL 3+ render system, a headless window, the DotScene plugin and the chunk files in memory" )
        if ( !reason.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( reason.C_String() );
        try
        {
            ready = SetUpOgre();
            ASSERT_TRUE( ready );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "InstanceExpansionLoader tests: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    if ( !reason.IsNULLOrEmpty() )
        return;

    if ( ready )
    {
        TestPrepare();
        TestChunks();
    }

    try
    {
        TearDownOgre();
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "InstanceExpansionLoader tests: the tear down of Ogre threw" );
    }
}

/*-------------------------------------------------------------------------*/
