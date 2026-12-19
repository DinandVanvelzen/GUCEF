/*
 *  AssetWorkbenchStageOGRENEXT: the stage backend of the asset workbench for OgreNext, a GUCEF plugin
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#define ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHGLOBAL_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSTAGEBACKENDREGISTRY_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKEND_H
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageBackend.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKEND_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEBACKEND_H ? */

#include "AssetWorkbenchStageOGRENEXT.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The backend that RegisterOgreNextStageBackend() made; the render thread and the plugin loader are the only callers */
static COgreNextStageBackend* g_ogreNextStageBackend = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
RegisterOgreNextStageBackend( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != g_ogreNextStageBackend )
        return true;

    ASSETWORKBENCH::CWorkbenchGlobal* global = ASSETWORKBENCH::CWorkbenchGlobal::Instance();
    if ( GUCEF_NULL == global )
        return false;

    COgreNextStageBackend* backend = GUCEF_NEW COgreNextStageBackend();
    if ( !global->GetStageBackendRegistry().Register( *backend ) )
    {
        GUCEF_DELETE backend;
        return false;
    }
    g_ogreNextStageBackend = backend;
    return true;
}

/*--------------------------------------------------------------------------*/

void
UnregisterOgreNextStageBackend( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_ogreNextStageBackend )
        return;

    ASSETWORKBENCH::CWorkbenchGlobal* global = ASSETWORKBENCH::CWorkbenchGlobal::InstanceIfCreated();
    if ( GUCEF_NULL != global )
        global->GetStageBackendRegistry().Unregister( *g_ogreNextStageBackend );
    GUCEF_DELETE g_ogreNextStageBackend;
    g_ogreNextStageBackend = GUCEF_NULL;
}

/*--------------------------------------------------------------------------*/

CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( !RegisterOgreNextStageBackend() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetWorkbenchStageOGRENEXT: The stage backend of the cook target \"ogrenext\" cannot be registered" );
        return 0;
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetWorkbenchStageOGRENEXT: Loaded, the cook target \"ogrenext\" has a stage backend" );
    return 1;
}

/*--------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    UnregisterOgreNextStageBackend();
}

/*--------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetVersion( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    versionInfo->major = 0;
    versionInfo->minor = 1;
    versionInfo->patch = 0;
    versionInfo->release = 0;
}

/*--------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "Copyright (C) Dinand Vanvelzen, Apache License 2.0. Uses OgreNext, MIT license";
}

/*--------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "GUCEF plugin of the asset workbench: the stage backend of the cook target ogrenext, which renders with OgreNext";
}

/*--------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetLinkBackModuleDependencies( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "gucefCORE,gucefVFS,gucefGUI,AssetWorkbenchLib,pluginglueOGRENEXT";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*--------------------------------------------------------------------------*/
