/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <string.h>
#include <algorithm>

#include "OgreRoot.h"
#include "OgrePlugin.h"

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINMANAGER_H
#include "pluginglueOGRENEXT_COgreNextPluginManager.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINMANAGER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPLUGINMANAGER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRENDERCONTEXTSCOPE_H ? */

#include "pluginglueOGRENEXT_COgreNextPluginAdapter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** dllStartPlugin of an OgreNext plugin takes the options of the plugin, a pointer to a name value pair list */
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TOGRENEXTPLUGFPTR_StartPlugin ) ( const void* options ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef void ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TOGRENEXTPLUGFPTR_StopPlugin ) ( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextPluginAdapter::COgreNextPluginAdapter( void )
    : CORE::CIPlugin()
    , m_moduleHandle( GUCEF_NULL )
    , m_staticPlugin( GUCEF_NULL )
    , m_params()
    , m_metaData()
{GUCEF_TRACE;

    memset( m_funcPointers, 0, sizeof( m_funcPointers ) );
}

/*-------------------------------------------------------------------------*/

COgreNextPluginAdapter::~COgreNextPluginAdapter()
{GUCEF_TRACE;

    Unlink();
}

/*-------------------------------------------------------------------------*/

void
COgreNextPluginAdapter::SetPluginParams( const CORE::CValueList& pluginParams )
{GUCEF_TRACE;

    m_params = pluginParams;
}

/*-------------------------------------------------------------------------*/

const CORE::CValueList&
COgreNextPluginAdapter::GetPluginParams( void ) const
{GUCEF_TRACE;

    return m_params;
}

/*-------------------------------------------------------------------------*/

CORE::TPluginMetaDataPtr
COgreNextPluginAdapter::GetMetaData( void ) const
{GUCEF_TRACE;

    return m_metaData;
}

/*-------------------------------------------------------------------------*/

void*
COgreNextPluginAdapter::GetModulePointer( void )
{GUCEF_TRACE;

    return m_moduleHandle;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPluginAdapter::IsLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_moduleHandle;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPluginAdapter::Link( void* modulePtr                         ,
                              CORE::TPluginMetaDataPtr pluginMetaData )
{GUCEF_TRACE;

    if ( IsLoaded() || GUCEF_NULL == modulePtr || pluginMetaData.IsNULL() )
        return false;

    // The name by which an application can hand over a plugin object: the module file name without directory,
    // extension and the prefix and debug suffix of the platform, "libOgreNextPlugin_x_d.so" is "OgreNextPlugin_x"
    const CORE::CString pluginName = COgreNextPluginManager::GetOgreNextPluginNameOfModule( pluginMetaData->GetModuleFilename() );

    // A module of the Ogre 1.x line is refused before any symbol is looked up: its dllStartPlugin takes the options
    // of an Ogre 1.x Root and must not be called against an OgreNext Root. The module naming rule of the two lines is
    // that the modules of OgreNext start with "OgreNext" and the other modules of Ogre start with "Ogre"
    if ( "OgrePlugin" == pluginMetaData->GetPluginType() ||
         ( 0 == strncmp( pluginName.C_String(), "Ogre", 4 ) && 0 != strncmp( pluginName.C_String(), "OgreNext", 8 ) ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Refusing module " << pluginMetaData->GetModuleFilename() <<
            ": it belongs to the Ogre 1.x line and is not an OgreNext plugin" );
        return false;
    }

    Ogre::Plugin* staticPlugin = COgreNextPluginManager::GetStaticOgreNextPlugin( pluginName );
    CORE::TDefaultFuncPtr startFunc = GUCEF_NULL;
    CORE::TDefaultFuncPtr stopFunc = GUCEF_NULL;
    if ( GUCEF_NULL == staticPlugin )
    {
        startFunc = CORE::GetFunctionAddress( modulePtr, "dllStartPlugin", 0 ).funcPtr;
        stopFunc = CORE::GetFunctionAddress( modulePtr, "dllStopPlugin", 0 ).funcPtr;
        if ( GUCEF_NULL == startFunc && GUCEF_NULL == stopFunc )
        {
            // Not an error here: a module without a given type is offered to every plugin manager, and the plugin
            // control reports a module that none, or not the one of its given type, takes
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Module " << CORE::PointerToString( modulePtr ) <<
                " is not an OgreNext plugin, it has neither dllStartPlugin nor dllStopPlugin and no plugin object is registered under the name " << pluginName );
            return false;
        }
        if ( GUCEF_NULL == startFunc || GUCEF_NULL == stopFunc )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Failed to locate dllStartPlugin and dllStopPlugin in module: "
                << CORE::PointerToString( modulePtr ) << " and no plugin object is registered under the name " << pluginName );
            return false;
        }
    }

    // the render system plugins build their GL support when they start, with the context of the line current
    COgreNextRenderContextScope contextScope;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: There is no OgreNext Root to install the OgreNext plugin "
            << pluginMetaData->GetModuleFilename() << " in, the support library of OgreNext must be loaded first" );
        return false;
    }

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Linking OgreNext plugin using module pointer: " << CORE::PointerToString( modulePtr ) );

    // The Root checks the ABI cookie of a plugin when it installs it, and a plugin that fails the check is only logged
    // and left out: the list of installed plugins tells whether the plugin was installed
    const size_t installedBefore = root->getInstalledPlugins().size();

    // The Root keeps the render systems that plugins add to it by address and does not drop them when the plugin
    // deletes its render system on uninstall: the set at this point tells which ones the plugin added
    m_renderSystemsAtLink.clear();
    {
        const Ogre::RenderSystemList& renderers = root->getAvailableRenderers();
        for ( size_t i=0; i<renderers.size(); ++i )
            m_renderSystemsAtLink.push_back( renderers[ i ] );
    }
    const char* failureReason = GUCEF_NULL;

    if ( GUCEF_NULL != staticPlugin )
    {
        // the application owns the plugin object and handed it over: no exports are needed
        try
        {
            root->installPlugin( staticPlugin, GUCEF_NULL );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Exception while installing the plugin object " << pluginName
                << ": " << e.getFullDescription() );
            failureReason = "exception";
        }
        catch ( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Exception while installing the plugin object " << pluginName
                << ": " << e.what() );
            failureReason = "exception";
        }
        catch ( ... )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Unknown exception while installing the plugin object " << pluginName );
            failureReason = "exception";
        }
        if ( GUCEF_NULL == failureReason && root->getInstalledPlugins().size() == installedBefore )
            failureReason = "abi";
        if ( GUCEF_NULL != failureReason )
        {
            // a plugin that threw may be in the list of the Root half installed
            if ( root->getInstalledPlugins().size() != installedBefore )
                root->uninstallPlugin( staticPlugin );
        }
        else
        {
            m_staticPlugin = staticPlugin;
        }
    }
    else
    {
        m_funcPointers[ FUNCPTR_STARTPLUGIN ] = startFunc;
        m_funcPointers[ FUNCPTR_STOPPLUGIN ] = stopFunc;

        try
        {
            // installs the plugin in the OgreNext Root. The render system of Vulkan throws when there is no Vulkan
            // device: that makes the plugin not available and does not end the process
            reinterpret_cast< TOGRENEXTPLUGFPTR_StartPlugin >( m_funcPointers[ FUNCPTR_STARTPLUGIN ] )( GUCEF_NULL );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Exception while invoking dllStartPlugin of module "
                << CORE::PointerToString( modulePtr ) << ": " << e.getFullDescription() );
            failureReason = "exception";
        }
        catch ( const std::exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Exception while invoking dllStartPlugin of module "
                << CORE::PointerToString( modulePtr ) << ": " << e.what() );
            failureReason = "exception";
        }
        catch ( ... )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Unknown exception while invoking dllStartPlugin of module "
                << CORE::PointerToString( modulePtr ) );
            failureReason = "exception";
        }
        if ( GUCEF_NULL == failureReason && root->getInstalledPlugins().size() == installedBefore )
            failureReason = "abi";

        if ( GUCEF_NULL != failureReason )
        {
            // lets the module take out and destroy the plugin object that it made
            try
            {
                reinterpret_cast< TOGRENEXTPLUGFPTR_StopPlugin >( m_funcPointers[ FUNCPTR_STOPPLUGIN ] )();
            }
            catch ( ... )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Exception while cleaning up after the failed start of module "
                    << CORE::PointerToString( modulePtr ) );
            }
            memset( m_funcPointers, 0, sizeof( m_funcPointers ) );
        }
    }

    if ( GUCEF_NULL != failureReason )
    {
        if ( 0 == strcmp( failureReason, "abi" ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: The OgreNext plugin " << pluginName << " is refused: its ABI cookie does not "
                "match the OgreNext of this process, the plugin is built with other build settings or another OgreNext version" );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: The OgreNext plugin " << pluginName << " is not available" );
        }
        return false;
    }

    m_moduleHandle = modulePtr;
    m_metaData = CORE::TPluginMetaDataStoragePtr( GUCEF_NEW CORE::CPluginMetaData( *pluginMetaData ) );
    m_metaData->SetPluginType( "OgreNextPlugin" );
    m_metaData->SetCopyright( "Please refer to the OgreNext plugin module, most are MIT License" );

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: OgreNext plugin " << pluginName << " is installed" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextPluginAdapter::Unlink( void )
{GUCEF_TRACE;

    if ( IsLoaded() )
    {
        COgreNextRenderContextScope contextScope;

        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL != root && root->isInitialised() && GUCEF_NULL == m_staticPlugin )
        {
            // An initialised Root has resources, render windows and a render system made by the code of its plugins, and
            // destroys them when it shuts down: a plugin module must not go before that. Taking out a plugin of an
            // initialised Root therefore destroys the Root first (Ogre uninstalls its plugins in it), as Ogre itself
            // unloads plugins only after its shutdown
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: An OgreNext plugin is taken out while the OgreNext Root is initialised: "
                "the Root is destroyed first" );
            COgreNextGlobal::Instance()->GetRootSetup().DestroyRoot();
        }
        if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
        {
            // the render systems that this plugin added, which it deletes when it is uninstalled
            GUCEF::vector< const void* > addedRenderSystems;
            {
                const Ogre::RenderSystemList& renderers = Ogre::Root::getSingleton().getAvailableRenderers();
                for ( size_t i=0; i<renderers.size(); ++i )
                {
                    if ( m_renderSystemsAtLink.end() == std::find( m_renderSystemsAtLink.begin(), m_renderSystemsAtLink.end(), static_cast< const void* >( renderers[ i ] ) ) )
                        addedRenderSystems.push_back( renderers[ i ] );
                }
            }

            try
            {
                if ( GUCEF_NULL != m_staticPlugin )
                    Ogre::Root::getSingleton().uninstallPlugin( m_staticPlugin );
                else
                    reinterpret_cast< TOGRENEXTPLUGFPTR_StopPlugin >( m_funcPointers[ FUNCPTR_STOPPLUGIN ] )();
            }
            catch ( const std::exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Exception while taking out an OgreNext plugin: " << e.what() );
            }
            catch ( ... )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextPluginAdapter: Unknown exception while taking out an OgreNext plugin" );
            }

            // the list of the Root is only read through its interface: the entries of the deleted render systems are
            // taken out so that nothing reads them afterwards
            Ogre::RenderSystemList& rootRenderers = const_cast< Ogre::RenderSystemList& >( Ogre::Root::getSingleton().getAvailableRenderers() );
            for ( size_t i=0; i<addedRenderSystems.size(); ++i )
            {
                Ogre::RenderSystemList::iterator r = rootRenderers.begin();
                while ( r != rootRenderers.end() )
                {
                    if ( static_cast< const void* >( *r ) == addedRenderSystems[ i ] )
                        r = rootRenderers.erase( r );
                    else
                        ++r;
                }
            }
        }

        // the module is unloaded after this, nothing may call into it again
        memset( m_funcPointers, 0, sizeof( m_funcPointers ) );
        m_staticPlugin = GUCEF_NULL;
        m_renderSystemsAtLink.clear();
        m_moduleHandle = GUCEF_NULL;
        m_metaData.Unlink();
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
