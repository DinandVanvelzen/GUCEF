/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules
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

#include "OgreRoot.h"
#include "OgreArchiveManager.h"
#include "OgreArchive.h"
#include "OgreResourceGroupManager.h"
#include "OgreDataStream.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#include "pluginglueOGRENEXT_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_COGREIOACCESSARCHIVE_H
#include "pluginglueOGRECOMMON_COgreIOAccessArchive.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_COGREIOACCESSARCHIVE_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_COGREIOACCESSARCHIVE_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextVfsPlugin.h"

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

const CORE::CString VfsPluginGroup = "ogrenextvfspluginTests";
const CORE::CString VfsPluginMount = "/ogrenext_vfsplugin_test";
const CORE::CString VfsPluginArchive = "ogrenext_vfsplugin_test_archive";
const Ogre::String VfsPluginResourceGroup = "OgreNextVfsPluginTests";

/*-------------------------------------------------------------------------*/

/** Loads the plugin through the bootstrap configuration, as an application does */
bool
LoadVfsPlugin( void )
{GUCEF_TRACE;

    if ( 1 != PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) )
        return false;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", VfsPluginGroup );
    group->SetAttribute( "LoadImmediately", true );
    AddBootstrapEntry( *group, "OgreNextPlugin_GucefVFS", "OgreNextPlugin", false );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );
}

/*-------------------------------------------------------------------------*/

void
UnloadVfsPluginGroup( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( VfsPluginGroup );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( VfsPluginGroup );
}

/*-------------------------------------------------------------------------*/

/** Reads the whole resource of a resource group as text */
CORE::CString
ReadResource( const Ogre::String& name, const Ogre::String& group )
{GUCEF_TRACE;

    Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( name, group );
    return CORE::CString( stream->getAsString().c_str() );
}

}

/*-------------------------------------------------------------------------*/

static void
TestFactories( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "VFS plugin: the archive factories are registered while the plugin is loaded and removed when it is unloaded, with the archive manager alive" )
        try
        {
            ASSERT_TRUE( 1 == PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) );
            Ogre::ArchiveManager& archives = Ogre::ArchiveManager::getSingleton();
            ASSERT_FALSE( archives.hasArchiveFactory( "GucefVFS" ) );
            ASSERT_FALSE( archives.hasArchiveFactory( "GucefIOAccess" ) );
            PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();

            ASSERT_TRUE( LoadVfsPlugin() );
            Ogre::ArchiveManager& loaded = Ogre::ArchiveManager::getSingleton();
            ASSERT_TRUE( loaded.hasArchiveFactory( "GucefVFS" ) );
            ASSERT_TRUE( loaded.hasArchiveFactory( "GucefIOAccess" ) );
            ASSERT_TRUE( loaded.hasArchiveFactory( "FileSystem" ) );
            ASSERT_TRUE( loaded.hasArchiveFactory( "Zip" ) );

            UnloadVfsPluginGroup();
            ASSERT_FALSE( loaded.hasArchiveFactory( "GucefVFS" ) );
            ASSERT_FALSE( loaded.hasArchiveFactory( "GucefIOAccess" ) );
            PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();

            // loaded again after an unload: the factories are registered again
            ASSERT_TRUE( LoadVfsPlugin() );
            ASSERT_TRUE( Ogre::ArchiveManager::getSingleton().hasArchiveFactory( "GucefVFS" ) );
            UnloadVfsPluginGroup();
            ASSERT_FALSE( Ogre::ArchiveManager::getSingleton().hasArchiveFactory( "GucefVFS" ) );
            PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestArchives( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "VFS plugin: a resource group reads files through the VFS, and named resources are read from memory" )
        try
        {
            const CORE::CString dir = MakeCleanTestDir( "vfsplugin" );
            ASSERT_TRUE( WriteTestFile( CORE::CombinePath( dir, "hello.txt" ), "hello from the vfs" ) );
            ASSERT_TRUE( WriteTestFile( CORE::CombinePath( CORE::CombinePath( dir, "sub" ), "nested.txt" ), "nested file" ) );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, VfsPluginArchive, false, false, VfsPluginMount ) );

            ASSERT_TRUE( LoadVfsPlugin() );
            {
                Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
                groups.createResourceGroup( VfsPluginResourceGroup );
                groups.addResourceLocation( VfsPluginMount, "GucefVFS", VfsPluginResourceGroup, true );
                groups.initialiseResourceGroup( VfsPluginResourceGroup, false );
                ASSERT_TRUE( groups.resourceExists( VfsPluginResourceGroup, "hello.txt" ) );
                ASSERT_TRUE( groups.resourceExists( VfsPluginResourceGroup, "sub/nested.txt" ) );
                ASSERT_FALSE( groups.resourceExists( VfsPluginResourceGroup, "missing.txt" ) );
                ASSERT_TRUE( CORE::CString( "hello from the vfs" ) == ReadResource( "hello.txt", VfsPluginResourceGroup ) );
                ASSERT_TRUE( CORE::CString( "nested file" ) == ReadResource( "sub/nested.txt", VfsPluginResourceGroup ) );

                // named resources that the application holds in memory
                Ogre::Archive* archive = Ogre::ArchiveManager::getSingleton().load( "ogrenextvfsplugin", "GucefIOAccess", true );
                PLUGINGLUE::OGRENEXTCOMMON::COgreIOAccessArchive* memory = PLUGINGLUE::OGRENEXTCOMMON::COgreIOAccessArchive::FromArchive( archive, "GucefIOAccess" );
                ASSERT_TRUE( GUCEF_NULL != memory );
                if ( GUCEF_NULL != memory )
                {
                    CORE::CDynamicBuffer* content = GUCEF_NEW CORE::CDynamicBuffer( true );
                    content->CopyFrom( 9, "in memory" );
                    CORE::IOAccessPtr access( GUCEF_NEW CORE::CDynamicBufferAccess( content, true ) );
                    ASSERT_TRUE( memory->AddResource( "memory.txt", access ) );
                    groups.createResourceGroup( VfsPluginResourceGroup + "Memory" );
                    groups.addResourceLocation( "ogrenextvfsplugin", "GucefIOAccess", VfsPluginResourceGroup + "Memory", true );
                    ASSERT_TRUE( groups.resourceExists( VfsPluginResourceGroup + "Memory", "memory.txt" ) );
                    ASSERT_TRUE( CORE::CString( "in memory" ) == ReadResource( "memory.txt", VfsPluginResourceGroup + "Memory" ) );
                    groups.destroyResourceGroup( VfsPluginResourceGroup + "Memory" );
                }
                groups.destroyResourceGroup( VfsPluginResourceGroup );
            }

            // archives that are loaded when the plugin goes are unloaded with it
            Ogre::ResourceGroupManager::getSingleton().createResourceGroup( VfsPluginResourceGroup );
            Ogre::ResourceGroupManager::getSingleton().addResourceLocation( VfsPluginMount, "GucefVFS", VfsPluginResourceGroup, true );
            UnloadVfsPluginGroup();
            ASSERT_FALSE( Ogre::ArchiveManager::getSingleton().hasArchiveFactory( "GucefVFS" ) );
            PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();

            vfs.UnmountArchiveByName( VfsPluginArchive );
            RemoveTestWorkDir();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRootGoesFirst( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "VFS plugin: the Root and its archive manager can go before the plugin does, and the plugin loads again afterwards" )
        try
        {
            ASSERT_TRUE( LoadVfsPlugin() );
            ASSERT_TRUE( Ogre::ArchiveManager::getSingleton().hasArchiveFactory( "GucefVFS" ) );

            // the Root destroys its archive manager before it unloads its plugins: no unload of the group first
            PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
            ASSERT_TRUE( GUCEF_NULL == Ogre::ArchiveManager::getSingletonPtr() );
            UnloadVfsPluginGroup();

            ASSERT_TRUE( LoadVfsPlugin() );
            ASSERT_TRUE( Ogre::ArchiveManager::getSingleton().hasArchiveFactory( "GucefVFS" ) );
            ASSERT_TRUE( Ogre::ArchiveManager::getSingleton().hasArchiveFactory( "GucefIOAccess" ) );
            UnloadVfsPluginGroup();
            ASSERT_FALSE( Ogre::ArchiveManager::getSingleton().hasArchiveFactory( "GucefIOAccess" ) );
            PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformVfsPluginTests( void )
{GUCEF_TRACE;

    TestFactories();
    TestArchives();
    TestRootGoesFirst();
}

/*-------------------------------------------------------------------------*/
