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

#include "OgreRoot.h"
#include "OgreAbiUtils.h"
#include "OgreAssert.h"
#include "OgreLogManager.h"
#include "OgreLodStrategyManager.h"
#include "OgreLodStrategy.h"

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

#ifndef GUCEF_TEST_LOG_CAPTURE_H
#include "gucef_test_log_capture.h"
#define GUCEF_TEST_LOG_CAPTURE_H
#endif /* GUCEF_TEST_LOG_CAPTURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#include "pluginglueOGRENEXT_pluginAPI.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINMANAGER_H
#include "pluginglueOGRENEXT_COgreNextPluginManager.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINMANAGER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINMANAGER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINADAPTER_H
#include "pluginglueOGRENEXT_COgreNextPluginAdapter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINADAPTER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINADAPTER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H
#include "pluginglueOGRENEXT_COgreNextLogAdapter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLOGADAPTER_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextRoot.h"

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

typedef PLUGINGLUE::OGRENEXT::COgreNextRootSetup TRootSetup;

}

/*-------------------------------------------------------------------------*/

static void
TestSetupConfiguration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Root setup: the defaults, and the section OgreNext of the configuration is loaded and saved" )
        try
        {
            TRootSetup setup;
            ASSERT_TRUE( GUCEF_NULL == setup.GetRoot() );
            ASSERT_FALSE( setup.IsRootOwned() );
            ASSERT_TRUE( 0 == setup.GetSceneManagerWorkerThreads() );
            ASSERT_TRUE( 512 * 1024 == setup.GetHlmsTextureBufferSize() );
            ASSERT_TRUE( setup.GetShaderCachePath().IsNULLOrEmpty() );
            ASSERT_TRUE( setup.GetRenderSystems().empty() && setup.GetResourceGroups().empty() );
            ASSERT_TRUE( CORE::CString( "screen_ratio_pixel_count" ) == TRootSetup::DefaultLodStrategyName );
            ASSERT_TRUE( CORE::CString( "GucefVFS" ) == TRootSetup::DefaultArchiveType );

            // without a Root nothing can be initialised or declared
            ASSERT_FALSE( setup.InitialiseRoot() );
            ASSERT_TRUE( 0 == setup.DeclareResourceGroups() );
            CORE::CString::StringVector renderers;
            setup.GetAvailableRenderers( renderers );
            ASSERT_TRUE( renderers.empty() );
            ASSERT_TRUE( setup.GetActiveRenderer().IsNULLOrEmpty() );

            // the section of the other line is not read
            CORE::CDataNode otherLine;
            CORE::CDataNode* ogre = otherLine.AddChild( "Ogre" );
            ogre->SetAttribute( "shaderCachePath", "ignored" );
            ASSERT_TRUE( setup.LoadConfig( otherLine ) );
            ASSERT_TRUE( setup.GetShaderCachePath().IsNULLOrEmpty() );

            TRootSetup configured;
            CORE::CString::StringVector systems;
            systems.push_back( "Vulkan" );
            systems.push_back( "OpenGL" );
            configured.SetRenderSystems( systems );
            configured.SetSceneManagerWorkerThreads( 2 );
            configured.SetShaderCachePath( "cache/shaders" );
            configured.SetHlmsTextureBufferSize( 1024 * 1024 );
            ASSERT_TRUE( configured.GetOcclusionMaps() );
            configured.SetOcclusionMaps( false );
            TRootSetup::SResourceGroup group;
            group.name = "Meshes";
            group.path = "/meshes";
            group.recursive = false;
            group.archiveType = "GucefVFS";
            configured.AddResourceGroup( group );
            TRootSetup::SRenderSystemOption option;
            option.renderer = "OpenGL";
            option.name = "Interface";
            option.value = "Headless EGL / PBuffer";
            configured.AddRenderSystemOption( option );

            CORE::CDataNode saved;
            ASSERT_TRUE( configured.SaveConfig( saved ) );
            ASSERT_TRUE( GUCEF_NULL != saved.Find( "OgreNext" ) && GUCEF_NULL == saved.Find( "Ogre" ) );

            TRootSetup loaded;
            ASSERT_TRUE( loaded.LoadConfig( saved ) );
            ASSERT_TRUE( 2 == loaded.GetRenderSystems().size() && "Vulkan" == loaded.GetRenderSystems()[ 0 ] && "OpenGL" == loaded.GetRenderSystems()[ 1 ] );
            ASSERT_TRUE( 2 == loaded.GetSceneManagerWorkerThreads() );
            ASSERT_TRUE( CORE::CString( "cache/shaders" ) == loaded.GetShaderCachePath() );
            ASSERT_TRUE( 1024 * 1024 == loaded.GetHlmsTextureBufferSize() );
            ASSERT_FALSE( loaded.GetOcclusionMaps() );
            ASSERT_TRUE( 1 == loaded.GetResourceGroups().size() );
            if ( 1 == loaded.GetResourceGroups().size() )
            {
                ASSERT_TRUE( "Meshes" == loaded.GetResourceGroups()[ 0 ].name && "/meshes" == loaded.GetResourceGroups()[ 0 ].path );
                ASSERT_FALSE( loaded.GetResourceGroups()[ 0 ].recursive );
                ASSERT_TRUE( "GucefVFS" == loaded.GetResourceGroups()[ 0 ].archiveType );
            }
            ASSERT_TRUE( 1 == loaded.GetRenderSystemOptions().size() );
            if ( 1 == loaded.GetRenderSystemOptions().size() )
                ASSERT_TRUE( "Interface" == loaded.GetRenderSystemOptions()[ 0 ].name && "Headless EGL / PBuffer" == loaded.GetRenderSystemOptions()[ 0 ].value );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRendererNames( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Root setup: the renderer names of the OgreNext render systems" )
        try
        {
            ASSERT_TRUE( "Vulkan" == TRootSetup::GetRendererName( "Vulkan Rendering Subsystem" ) );
            ASSERT_TRUE( "OpenGL" == TRootSetup::GetRendererName( "OpenGL 3+ Rendering Subsystem" ) );
            ASSERT_TRUE( "Metal" == TRootSetup::GetRendererName( "Metal Rendering Subsystem" ) );
            ASSERT_TRUE( "Direct3D 11" == TRootSetup::GetRendererName( "Direct3D11 Rendering Subsystem" ) );
            ASSERT_TRUE( "Null" == TRootSetup::GetRendererName( "NULL Rendering Subsystem" ) );
            ASSERT_TRUE( "Other" == TRootSetup::GetRendererName( "Other" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRootMadeWithoutFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Root: the support library makes the OgreNext Root without files, with the ABI cookie and the lod strategy of the screen ratio, and the asserts go to the GUCEF log" )
        try
        {
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
            const Ogre::Assert::Handler handlerBefore = Ogre::Assert::GetHandler();

            ASSERT_TRUE( 1 == PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) );
            ASSERT_TRUE( GUCEF_NULL != Ogre::Root::getSingletonPtr() );
            ASSERT_TRUE( GUCEF_NULL != Ogre::LogManager::getSingletonPtr() );
            PLUGINGLUE::OGRENEXT::COgreNextGlobal* global = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance();
            ASSERT_TRUE( "OgreNextPlugin" == global->GetPluginManager().GetPluginType() );
            ASSERT_TRUE( global->GetRootSetup().IsRootOwned() );
            ASSERT_TRUE( global->GetRootSetup().GetRoot() == Ogre::Root::getSingletonPtr() );
            ASSERT_TRUE( 0 == global->GetRootSetup().GetRoot()->getAvailableRenderers().size() );
            ASSERT_TRUE( 0 == global->GetRootSetup().GetRoot()->getInstalledPlugins().size() );
            ASSERT_FALSE( global->GetRootSetup().GetRoot()->isInitialised() );

            // and again: the same systems
            ASSERT_TRUE( 1 == PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL ) );
            ASSERT_TRUE( global == PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance() );

            // no file of OgreNext: not its log, not its configuration, not its plugin list
            ASSERT_FALSE( CORE::FileExists( "Ogre.log" ) || CORE::FileExists( "OgreGucef" ) || CORE::FileExists( "ogre.cfg" ) || CORE::FileExists( "plugins.cfg" ) );

            // the lod strategy that meshes without one get
            Ogre::LodStrategy* strategy = Ogre::LodStrategyManager::getSingleton().getDefaultStrategy();
            ASSERT_TRUE( GUCEF_NULL != strategy && "screen_ratio_pixel_count" == strategy->getName() );

            // the cookie of this build is the one that the Root tests plugins against
            ASSERT_TRUE( Ogre::testAbiCookie( Ogre::generateAbiCookie(), false ) );

            // the assert handler logs and continues
            const Ogre::Assert::Handler handler = Ogre::Assert::GetHandler();
            ASSERT_TRUE( GUCEF_NULL != handler && handler != handlerBefore );
            if ( GUCEF_NULL != handler )
            {
                TESTFW::CLogTextCapture capture;
                ASSERT_TRUE( Ogre::Assert::Continue == handler( "a == b", "the message", "TestFile.cpp", 42 ) );
                ASSERT_TRUE( capture.Contains( "OgreNext assert failed: a == b: the message (TestFile.cpp:42)" ) );
            }

            // the log of OgreNext is in the GUCEF logs
            {
                TESTFW::CLogTextCapture capture;
                Ogre::LogManager::getSingleton().logMessage( "roottest message", Ogre::LML_NORMAL );
                ASSERT_TRUE( capture.Contains( "OgreNext: roottest message" ) );
            }

            PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
            ASSERT_TRUE( GUCEF_NULL == Ogre::LogManager::getSingletonPtr() );
            ASSERT_TRUE( handlerBefore == Ogre::Assert::GetHandler() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRootThatExists( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Root: a Root that something else made is used and left to its owner" )
        try
        {
            Ogre::LogManager* logManager = new Ogre::LogManager();
            logManager->createLog( "owner", true, false, true );
            const Ogre::AbiCookie abiCookie = Ogre::generateAbiCookie();
            Ogre::Root* ownRoot = new Ogre::Root( &abiCookie, "", "", "", "test" );
            {
                TRootSetup setup;
                ASSERT_TRUE( setup.CreateRoot() );
                ASSERT_TRUE( ownRoot == setup.GetRoot() );
                ASSERT_FALSE( setup.IsRootOwned() );
            }
            ASSERT_TRUE( ownRoot == Ogre::Root::getSingletonPtr() );
            delete ownRoot;
            delete logManager;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformRootTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.Root" );

    TestSetupConfiguration();
    TestRendererNames();
    TestRootMadeWithoutFiles();
    TestRootThatExists();
}

/*-------------------------------------------------------------------------*/
