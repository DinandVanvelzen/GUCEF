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

#include <exception>

#include "OgreRoot.h"
#include "OgreAbiUtils.h"
#include "OgreException.h"
#include "OgrePlugin.h"
#include "OgreRenderSystem.h"
#include "OgreTextureGpu.h"
#include "OgreWindow.h"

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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CPLUGINMETADATA_H
#include "gucefCORE_CPluginMetaData.h"
#define GUCEF_CORE_CPLUGINMETADATA_H
#endif /* GUCEF_CORE_CPLUGINMETADATA_H ? */

#include "TestOgreNextSupport.h"
#include "TestOgreNextPluginLoading.h"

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

const CORE::CString OgreNextPluginGroup = "ogrenextplugintests";

typedef PLUGINGLUE::OGRENEXT::COgreNextPluginAdapter TAdapter;
typedef PLUGINGLUE::OGRENEXT::COgreNextPluginManager TManager;

/** The kinds of plugin object that the tests hand to the plugin manager */
enum ETestPluginKind
{
    TESTPLUGIN_GOOD         ,
    TESTPLUGIN_WRONGABI     ,
    TESTPLUGIN_THROWS
};

/** A plugin object as an application that links its plugins in hands it over: with a good or a wrong ABI cookie, or one that throws when it installs */
class CTestPlugin : public Ogre::Plugin
{
    public:

    CTestPlugin( ETestPluginKind kind, const Ogre::String& name )
        : Ogre::Plugin(), m_kind( kind ), m_name( name ), m_installed( false ), m_uninstalled( false ) {}

    virtual const Ogre::String& getName() const { return m_name; }

    virtual void install( const Ogre::NameValuePairList* options )
    {
        if ( TESTPLUGIN_THROWS == m_kind )
            OGRE_EXCEPT( Ogre::Exception::ERR_RENDERINGAPI_ERROR, "No Vulkan devices found", "CTestPlugin::install" );
        m_installed = true;
    }

    virtual void initialise() {}

    virtual void shutdown() {}

    virtual void uninstall() { m_uninstalled = true; m_installed = false; }

    virtual void getAbiCookie( Ogre::AbiCookie& outAbiCookie )
    {
        outAbiCookie = Ogre::generateAbiCookie();
        if ( TESTPLUGIN_WRONGABI == m_kind )
            outAbiCookie.val[ 0 ] ^= 0x5a5a5a5a5a5a5a5aULL;
    }

    bool IsInstalled( void ) const { return m_installed; }
    bool WasUninstalled( void ) const { return m_uninstalled; }

    private:

    ETestPluginKind m_kind;
    Ogre::String m_name;
    bool m_installed;
    bool m_uninstalled;
};

/*-------------------------------------------------------------------------*/

bool
IsInstalledInRoot( Ogre::Plugin* plugin )
{GUCEF_TRACE;

    const Ogre::Root::PluginInstanceList& installed = Ogre::Root::getSingleton().getInstalledPlugins();
    for ( size_t i=0; i<installed.size(); ++i )
        if ( installed[ i ] == plugin )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** Loads or unloads the support library of the line, with the Root it makes */
bool
LoadSupportLibrary( void )
{GUCEF_TRACE;

    return 1 == PLUGINGLUE::OGRENEXT::GUCEFPlugin_Load( 0, GUCEF_NULL );
}

}

/*-------------------------------------------------------------------------*/

static void
TestOgre1xModuleIsRefused( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Plugin loading: a module named as a plugin of the Ogre 1.x line, or typed OgrePlugin, is refused with a logged reason before any symbol lookup" )
        try
        {
            #ifdef GUCEF_DEBUG_MODE
            const CORE::CString moduleName = "gucefMT_d";
            #else
            const CORE::CString moduleName = "gucefMT";
            #endif
            void* module = LoadTestModule( moduleName );
            ASSERT_TRUE( GUCEF_NULL != module );
            if ( GUCEF_NULL != module )
            {
                const char* const names[] = { "libOgrePlugin_GucefVFS_d.so", "OgreCodec_GucefIMAGE.dll", "libOgreRenderSystem_GL3Plus.so" };
                for ( size_t i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
                {
                    CORE::TPluginMetaDataStoragePtr metaData( GUCEF_NEW CORE::CPluginMetaData() );
                    metaData->SetModuleFilename( names[ i ] );
                    TESTFW::CLogTextCapture capture;
                    TAdapter adapter;
                    ASSERT_FALSE( adapter.Link( module, metaData ) );
                    ASSERT_TRUE( capture.Contains( "belongs to the Ogre 1.x line" ) );
                    ASSERT_FALSE( capture.Contains( "Failed to locate" ) );
                    ASSERT_FALSE( capture.Contains( "There is no OgreNext Root" ) );
                }
                {
                    // a typed entry of the other line
                    CORE::TPluginMetaDataStoragePtr metaData( GUCEF_NEW CORE::CPluginMetaData() );
                    metaData->SetModuleFilename( moduleName );
                    metaData->SetPluginType( "OgrePlugin" );
                    TESTFW::CLogTextCapture capture;
                    TAdapter adapter;
                    ASSERT_FALSE( adapter.Link( module, metaData ) );
                    ASSERT_TRUE( capture.Contains( "belongs to the Ogre 1.x line" ) );
                }
                CORE::UnloadModuleDynamicly( module );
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
TestOtherModuleIsNoPlugin( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Plugin loading: a module that is not an OgreNext plugin, offered to the adapter, is refused without an error" )
        try
        {
            #ifdef GUCEF_DEBUG_MODE
            const CORE::CString moduleName = "gucefMT_d";
            #else
            const CORE::CString moduleName = "gucefMT";
            #endif
            void* module = LoadTestModule( moduleName );
            ASSERT_TRUE( GUCEF_NULL != module );
            if ( GUCEF_NULL != module )
            {
                {
                    CORE::TPluginMetaDataStoragePtr metaData( GUCEF_NEW CORE::CPluginMetaData() );
                    metaData->SetModuleFilename( moduleName );
                    TESTFW::CLogTextCapture capture;
                    TAdapter adapter;
                    ASSERT_FALSE( adapter.Link( module, metaData ) );
                    ASSERT_FALSE( capture.Contains( "Failed to locate" ) );
                    ASSERT_FALSE( capture.Contains( "There is no OgreNext Root" ) );
                }
                CORE::UnloadModuleDynamicly( module );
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
TestStaticPluginRegistry( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Plugin loading: OgreNext plugin objects that an application hands over are found by the name of their module, for platforms that link the plugins in" )
        try
        {
            ASSERT_TRUE( GUCEF_NULL == TManager::GetStaticOgreNextPlugin( "OgreNextPlugin_Test" ) );
            ASSERT_FALSE( TManager::RegisterStaticOgreNextPlugin( "", GUCEF_NULL ) );

            Ogre::Plugin* marker = reinterpret_cast< Ogre::Plugin* >( (size_t) 16 );
            ASSERT_TRUE( TManager::RegisterStaticOgreNextPlugin( "OgreNextPlugin_Test", marker ) );
            ASSERT_FALSE( TManager::RegisterStaticOgreNextPlugin( "OgreNextPlugin_Test", marker ) );
            ASSERT_TRUE( marker == TManager::GetStaticOgreNextPlugin( "OgreNextPlugin_Test" ) );
            ASSERT_TRUE( TManager::UnregisterStaticOgreNextPlugin( "OgreNextPlugin_Test" ) );
            ASSERT_FALSE( TManager::UnregisterStaticOgreNextPlugin( "OgreNextPlugin_Test" ) );
            ASSERT_TRUE( GUCEF_NULL == TManager::GetStaticOgreNextPlugin( "OgreNextPlugin_Test" ) );

            ASSERT_TRUE( "OgreNextRenderSystem_NULL" == TManager::GetOgreNextPluginNameOfModule( "/some/dir/libOgreNextRenderSystem_NULL_d.so" ) );
            ASSERT_TRUE( "OgreNextRenderSystem_NULL" == TManager::GetOgreNextPluginNameOfModule( "OgreNextRenderSystem_NULL.dll" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPluginObjects( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Plugin loading: a plugin object is installed in the Root and taken out again, one with a wrong ABI cookie is refused and logged, one that throws is not available" )
        try
        {
            ASSERT_TRUE( LoadSupportLibrary() );
            Ogre::Root* root = Ogre::Root::getSingletonPtr();
            ASSERT_TRUE( GUCEF_NULL != root );

            #ifdef GUCEF_DEBUG_MODE
            const CORE::CString moduleName = "gucefMT_d";
            #else
            const CORE::CString moduleName = "gucefMT";
            #endif
            void* module = LoadTestModule( moduleName );
            ASSERT_TRUE( GUCEF_NULL != module );
            if ( GUCEF_NULL != module && GUCEF_NULL != root )
            {
                CTestPlugin good( TESTPLUGIN_GOOD, "TestPlugin Good" );
                CTestPlugin wrongAbi( TESTPLUGIN_WRONGABI, "TestPlugin WrongAbi" );
                CTestPlugin throws( TESTPLUGIN_THROWS, "TestPlugin Throws" );
                ASSERT_TRUE( TManager::RegisterStaticOgreNextPlugin( "OgreNextPlugin_TestGood", &good ) );
                ASSERT_TRUE( TManager::RegisterStaticOgreNextPlugin( "OgreNextPlugin_TestWrongAbi", &wrongAbi ) );
                ASSERT_TRUE( TManager::RegisterStaticOgreNextPlugin( "OgreNextPlugin_TestThrows", &throws ) );
                const size_t installedBefore = root->getInstalledPlugins().size();

                {
                    CORE::TPluginMetaDataStoragePtr metaData( GUCEF_NEW CORE::CPluginMetaData() );
                    metaData->SetModuleFilename( "libOgreNextPlugin_TestGood_d.so" );
                    TESTFW::CLogTextCapture capture;
                    TAdapter adapter;
                    ASSERT_TRUE( adapter.Link( module, metaData ) );
                    ASSERT_TRUE( good.IsInstalled() && IsInstalledInRoot( &good ) );
                    ASSERT_TRUE( installedBefore + 1 == root->getInstalledPlugins().size() );
                    ASSERT_TRUE( capture.Contains( "OgreNextPlugin_TestGood is installed" ) );
                    ASSERT_TRUE( "OgreNextPlugin" == adapter.GetMetaData()->GetPluginType() );
                    ASSERT_TRUE( adapter.Unlink() );
                    ASSERT_TRUE( good.WasUninstalled() && !IsInstalledInRoot( &good ) );
                    ASSERT_TRUE( installedBefore == root->getInstalledPlugins().size() );
                }
                {
                    CORE::TPluginMetaDataStoragePtr metaData( GUCEF_NEW CORE::CPluginMetaData() );
                    metaData->SetModuleFilename( "libOgreNextPlugin_TestWrongAbi_d.so" );
                    TESTFW::CLogTextCapture capture;
                    TAdapter adapter;
                    ASSERT_FALSE( adapter.Link( module, metaData ) );
                    ASSERT_FALSE( wrongAbi.IsInstalled() || IsInstalledInRoot( &wrongAbi ) );
                    ASSERT_TRUE( installedBefore == root->getInstalledPlugins().size() );
                    ASSERT_TRUE( capture.Contains( "OgreNextPlugin_TestWrongAbi is refused: its ABI cookie does not match" ) );
                    ASSERT_TRUE( capture.Contains( "Plugin failed ABI test" ) );
                }
                {
                    CORE::TPluginMetaDataStoragePtr metaData( GUCEF_NEW CORE::CPluginMetaData() );
                    metaData->SetModuleFilename( "libOgreNextPlugin_TestThrows_d.so" );
                    TESTFW::CLogTextCapture capture;
                    TAdapter adapter;
                    ASSERT_FALSE( adapter.Link( module, metaData ) );
                    ASSERT_FALSE( IsInstalledInRoot( &throws ) );
                    ASSERT_TRUE( installedBefore == root->getInstalledPlugins().size() );
                    ASSERT_TRUE( capture.Contains( "No Vulkan devices found" ) );
                    ASSERT_TRUE( capture.Contains( "OgreNextPlugin_TestThrows is not available" ) );
                }

                ASSERT_TRUE( TManager::UnregisterStaticOgreNextPlugin( "OgreNextPlugin_TestGood" ) );
                ASSERT_TRUE( TManager::UnregisterStaticOgreNextPlugin( "OgreNextPlugin_TestWrongAbi" ) );
                ASSERT_TRUE( TManager::UnregisterStaticOgreNextPlugin( "OgreNextPlugin_TestThrows" ) );
            }
            if ( GUCEF_NULL != module )
                CORE::UnloadModuleDynamicly( module );
            PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestNullRenderSystemFromBootstrap( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Plugin loading: a bootstrap configuration with OgrePlugin and OgreNextPlugin entries installs the OgreNext entry only, the NULL render system provides the renderer Null, and unloading takes it out" )
        try
        {
            ASSERT_TRUE( LoadSupportLibrary() );
            PLUGINGLUE::OGRENEXT::COgreNextGlobal* global = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance();
            Ogre::Root* root = Ogre::Root::getSingletonPtr();
            ASSERT_TRUE( GUCEF_NULL != root );
            if ( GUCEF_NULL == root )
                throw std::exception();
            ASSERT_TRUE( 0 == root->getAvailableRenderers().size() );

            // entries of the other line are not installed: no manager of the type OgrePlugin exists in this process, and
            // an entry that may fail does not fail the configuration
            CORE::CDataNode config;
            CORE::CDataNode* group = config.AddChild( "PluginGroup" );
            group->SetAttribute( "GroupName", OgreNextPluginGroup );
            group->SetAttribute( "LoadImmediately", true );
            AddBootstrapEntry( *group, "OgreRenderSystem_GL3Plus", "OgrePlugin", true );
            AddBootstrapEntry( *group, "OgreNextPlugin_DoesNotExist", "OgreNextPlugin", true );
            AddBootstrapEntry( *group, "OgreNextRenderSystem_NULL", "OgreNextPlugin", false );
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) );

            ASSERT_TRUE( 1 == root->getInstalledPlugins().size() );
            ASSERT_TRUE( 1 == root->getAvailableRenderers().size() );
            ASSERT_TRUE( "NULL Rendering Subsystem" == root->getAvailableRenderers()[ 0 ]->getName() );

            CORE::CString::StringVector renderers;
            global->GetRootSetup().GetAvailableRenderers( renderers );
            ASSERT_TRUE( 1 == renderers.size() && "Null" == renderers[ 0 ] );
            ASSERT_TRUE( global->GetRootSetup().GetActiveRenderer().IsNULLOrEmpty() );

            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgreNextPluginGroup ) );
            CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( OgreNextPluginGroup );
            ASSERT_TRUE( 0 == root->getInstalledPlugins().size() );
            ASSERT_TRUE( 0 == root->getAvailableRenderers().size() );
            PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestNullRenderSystemInitialises( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Plugin loading: the Root initialises on the NULL render system by renderer name, and taking the plugin out of an initialised Root destroys the Root first" )
        try
        {
            ASSERT_TRUE( LoadSupportLibrary() );
            PLUGINGLUE::OGRENEXT::COgreNextGlobal* global = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance();
            ASSERT_TRUE( GUCEF_NULL != Ogre::Root::getSingletonPtr() );

            CORE::CDataNode config;
            CORE::CDataNode* group = config.AddChild( "PluginGroup" );
            group->SetAttribute( "GroupName", OgreNextPluginGroup );
            group->SetAttribute( "LoadImmediately", true );
            AddBootstrapEntry( *group, "OgreNextRenderSystem_NULL", "OgreNextPlugin", false );
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config ) );

            // a renderer that is not there falls back to the configured order, which is whatever is available
            {
                TESTFW::CLogTextCapture capture;
                ASSERT_TRUE( global->GetRootSetup().InitialiseRoot( "Vulkan" ) );
                ASSERT_TRUE( capture.Contains( "The renderer Vulkan is not there" ) );
            }
            ASSERT_TRUE( Ogre::Root::getSingleton().isInitialised() );
            ASSERT_TRUE( "Null" == global->GetRootSetup().GetActiveRenderer() );
            ASSERT_TRUE( global->GetRootSetup().InitialiseRoot( "null" ) );

            // a pass on a window asks for the depth buffer of the colour texture: that of its window
            {
                Ogre::Window* window = Ogre::Root::getSingleton().createRenderWindow( "NullWindow", 64, 32, false );
                ASSERT_TRUE( GUCEF_NULL != window && GUCEF_NULL != window->getTexture() && GUCEF_NULL != window->getDepthBuffer() );
                Ogre::TextureGpu* colour = window->getTexture();
                Ogre::Window* windowOfTexture = GUCEF_NULL;
                colour->getCustomAttribute( "Window", &windowOfTexture );
                ASSERT_TRUE( window == windowOfTexture );
                Ogre::TextureGpu* depth = Ogre::Root::getSingleton().getRenderSystem()->getDepthBufferFor( colour, colour->getDepthBufferPoolId(),
                    colour->getPreferDepthTexture(), colour->getDesiredDepthBufferFormat() );
                ASSERT_TRUE( window->getDepthBuffer() == depth );
            }

            TESTFW::CLogTextCapture capture;
            ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( OgreNextPluginGroup ) );
            CORE::CCoreGlobal::Instance()->GetPluginControl().ClearMetaDataFromGroup( OgreNextPluginGroup );
            ASSERT_TRUE( capture.Contains( "the Root is destroyed first" ) );
            ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
            PLUGINGLUE::OGRENEXT::GUCEFPlugin_Unload();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformPluginLoadingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRENEXT.PluginLoading" );

    TestOgre1xModuleIsRefused();
    TestOtherModuleIsNoPlugin();
    TestStaticPluginRegistry();
    TestPluginObjects();
    TestNullRenderSystemFromBootstrap();
    TestNullRenderSystemInitialises();
}

/*-------------------------------------------------------------------------*/
