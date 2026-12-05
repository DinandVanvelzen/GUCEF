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

#ifndef GUCEF_PRODMANPLUGIN_STEAM_H
#define GUCEF_PRODMANPLUGIN_STEAM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ESTRUCTS_H
#include "EStructs.h"
#define GUCEF_CORE_ESTRUCTS_H
#endif /* GUCEF_CORE_ESTRUCTS_H ? */

#ifndef GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H
#include "gucefPRODMAN_CStoreIntegrationRegistry.h"
#define GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H
#endif /* GUCEF_PRODMAN_CSTOREINTEGRATIONREGISTRY_H ? */

#ifndef GUCEF_PRODMANPLUGIN_STEAM_MACROS_H
#include "prodmanpluginSTEAM_macros.h"
#define GUCEF_PRODMANPLUGIN_STEAM_MACROS_H
#endif /* GUCEF_PRODMANPLUGIN_STEAM_MACROS_H ? */

#ifndef GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H
#include "prodmanpluginSTEAM_CSteamStoreIntegration.h"
#define GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H
#endif /* GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Registers the provider "steam" in the registry. What GUCEFPlugin_Load() does with the registry of CProdManGlobal; separate so
 *  that a test can use a registry of its own. False when the registry has a provider of that name already.
 */
GUCEF_PRODMANPLUGIN_STEAM_EXPORT_CPP bool
RegisterSteamStoreIntegration( PRODMAN::CStoreIntegrationRegistry& registry );

/** Takes the provider "steam" out of the registry again; false when it is not registered */
GUCEF_PRODMANPLUGIN_STEAM_EXPORT_CPP bool
UnregisterSteamStoreIntegration( PRODMAN::CStoreIntegrationRegistry& registry );

/*-------------------------------------------------------------------------*/

/*
 *      Prevent C++ name mangling
 */
#ifdef __cplusplus
extern "C" {
#endif

/*-------------------------------------------------------------------------*/

/**
 *  Registers the store integration "steam" in the store integration registry of gucefPRODMAN (CProdManGlobal). GUCEFPlugin_Unload()
 *  takes it away again. The plugin loads whether or not Steam is on the machine: the integration then finds no install that Steam owns
 *  and says so in its answers, and the installs stay direct ones.
 */
GUCEF_PRODMANPLUGIN_STEAM_EXPORT_C CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PRODMANPLUGIN_STEAM_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PRODMANPLUGIN_STEAM_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetVersion( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PRODMANPLUGIN_STEAM_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PRODMANPLUGIN_STEAM_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PRODMANPLUGIN_STEAM_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetLinkBackModuleDependencies( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*-------------------------------------------------------------------------*/

#ifdef __cplusplus
   }
#endif /* __cplusplus */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace PRODMANPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANPLUGIN_STEAM_H ? */
