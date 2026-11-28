/*
 *  prodmanpluginSTEAM: gucefPRODMAN plugin: the store integration of Steam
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

#ifndef GUCEF_PRODMAN_CPRODMANGLOBAL_H
#include "gucefPRODMAN_CProdManGlobal.h"
#define GUCEF_PRODMAN_CPRODMANGLOBAL_H
#endif /* GUCEF_PRODMAN_CPRODMANGLOBAL_H ? */

#ifndef GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H
#include "prodmanpluginSTEAM_CSteamStoreIntegration.h"
#define GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H
#endif /* GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H ? */

#include "prodmanpluginSTEAM.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANPLUGIN {
namespace STEAM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool g_registeredInGlobal = false;     /**< this module registered its provider: only then there is something to take away */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The name of the provider as a new string. The plugin is unloaded when the module gucefPRODMAN goes away, which can be at the end of
 *  the process, after the static strings of this library were destroyed: what it takes away at that time is looked up with a name that
 *  does not depend on them.
 */
static CORE::CString
MakeProviderName( void )
{GUCEF_TRACE;

    return CORE::CString( CSteamStoreIntegration::StoreIdText() );
}

/*-------------------------------------------------------------------------*/

bool
RegisterSteamStoreIntegration( PRODMAN::CStoreIntegrationRegistry& registry )
{GUCEF_TRACE;

    PRODMAN::CStoreIntegrationPtr provider( GUCEF_NEW CSteamStoreIntegration() );
    if ( !registry.RegisterProvider( MakeProviderName(), provider ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ProdMan plugin STEAM: a store integration named \"" << MakeProviderName() << "\" is registered already" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
UnregisterSteamStoreIntegration( PRODMAN::CStoreIntegrationRegistry& registry )
{GUCEF_TRACE;

    return registry.UnregisterProvider( MakeProviderName() );
}

/*-------------------------------------------------------------------------*/

CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Load called on ProdMan plugin STEAM" );

    // The module is in the process already and has registered its provider: one registration serves
    if ( g_registeredInGlobal )
        return 1;

    if ( !RegisterSteamStoreIntegration( PRODMAN::CProdManGlobal::Instance()->GetStoreIntegrationRegistry() ) )
        return 0;
    g_registeredInGlobal = true;
    return 1;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Unload called on ProdMan plugin STEAM" );

    // Also called for a Load that failed, because a provider of that name was there already: what is not ours stays
    if ( !g_registeredInGlobal )
        return;
    g_registeredInGlobal = false;

    UnregisterSteamStoreIntegration( PRODMAN::CProdManGlobal::Instance()->GetStoreIntegrationRegistry() );
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetVersion( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( GUCEF_NULL != versionInfo )
    {
        versionInfo->major = 0;
        versionInfo->minor = 1;
        versionInfo->patch = 0;
        versionInfo->release = 0;
    }
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "Copyright (C) Dinand Vanvelzen, Apache License 2.0";
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "gucefPRODMAN plugin: the store integration \"steam\": the installs Steam owns, how its games are started and the page of the Steam store of a product";
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetLinkBackModuleDependencies( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "gucefMT,gucefCORE,gucefPRODMAN";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace PRODMANPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
