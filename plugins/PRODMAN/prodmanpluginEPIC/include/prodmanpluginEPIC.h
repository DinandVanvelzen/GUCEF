/*
 *  prodmanpluginEPIC: gucefPRODMAN plugin: the store integration of the Epic Games launcher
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

#ifndef GUCEF_PRODMANPLUGIN_EPIC_H
#define GUCEF_PRODMANPLUGIN_EPIC_H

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

#ifndef GUCEF_PRODMANPLUGIN_EPIC_MACROS_H
#include "prodmanpluginEPIC_macros.h"
#define GUCEF_PRODMANPLUGIN_EPIC_MACROS_H
#endif /* GUCEF_PRODMANPLUGIN_EPIC_MACROS_H ? */

#ifndef GUCEF_PRODMANPLUGIN_EPIC_CEPICSTOREINTEGRATION_H
#include "prodmanpluginEPIC_CEpicStoreIntegration.h"
#define GUCEF_PRODMANPLUGIN_EPIC_CEPICSTOREINTEGRATION_H
#endif /* GUCEF_PRODMANPLUGIN_EPIC_CEPICSTOREINTEGRATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANPLUGIN {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Registers the provider "epic" in the registry. What GUCEFPlugin_Load() does with the registry of CProdManGlobal; separate so
 *  that a test can use a registry of its own. False when the registry has a provider of that name already.
 */
GUCEF_PRODMANPLUGIN_EPIC_EXPORT_CPP bool
RegisterEpicStoreIntegration( PRODMAN::CStoreIntegrationRegistry& registry );

/** Takes the provider "epic" out of the registry again; false when it is not registered */
GUCEF_PRODMANPLUGIN_EPIC_EXPORT_CPP bool
UnregisterEpicStoreIntegration( PRODMAN::CStoreIntegrationRegistry& registry );

/*-------------------------------------------------------------------------*/

/*
 *      Prevent C++ name mangling
 */
#ifdef __cplusplus
extern "C" {
#endif

/*-------------------------------------------------------------------------*/

/**
 *  Registers the store integration "epic" in the store integration registry of gucefPRODMAN (CProdManGlobal). GUCEFPlugin_Unload()
 *  takes it away again. The plugin loads whether or not the Epic Games launcher is on the machine: the integration then finds no install that the launcher owns
 *  and says so in its answers, and the installs stay direct ones.
 *
 *  Parameters of the plugin, "key=value" entries of the plugin group of the bootstrap ini ("Param"):
 *  - LaunchUriTemplate: the URI that has the launcher start an app, {app} standing for the AppName of the app; the default is the
 *    form of CEpicStoreIntegration::DefaultLaunchUriTemplate(), which is UNVERIFIED. A text that is not usable is refused and
 *    the default stays.
 */
GUCEF_PRODMANPLUGIN_EPIC_EXPORT_C CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PRODMANPLUGIN_EPIC_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PRODMANPLUGIN_EPIC_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetVersion( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PRODMANPLUGIN_EPIC_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PRODMANPLUGIN_EPIC_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PRODMANPLUGIN_EPIC_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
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

}; /* namespace EPIC */
}; /* namespace PRODMANPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANPLUGIN_EPIC_H ? */
