/*
 *  gucefDEVICECONTROL: GUCEF module providing control of devices through backend plugins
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

#ifndef GUCEF_DEVICECONTROL_PLUGINAPI_H
#define GUCEF_DEVICECONTROL_PLUGINAPI_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DEVICECONTROL_MACROS_H
#include "gucefDEVICECONTROL_macros.h"
#define GUCEF_DEVICECONTROL_MACROS_H
#endif /* GUCEF_DEVICECONTROL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  A device control plugin is a generic GUCEF plugin (GUCEFPlugin_Load() and the rest, see gucefCORE_GenericPluginAPI.h)
 *  whose Load() registers its backend types with the backend factory of CDeviceControlGlobal and whose Unload() takes
 *  them away. It also exports the function below, which tells CDeviceControlPluginManager that the module is a device
 *  control plugin and which backend types it brings.
 */

/** The name of the export */
#define GUCEF_DEVICECONTROL_PLUGIN_GETBACKENDTYPES_NAME     "GUCEFDeviceControlPlugin_GetBackendTypes"

/** Returns the backend type names of the plugin, comma separated */
typedef const char* ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TDeviceControlPluginGetBackendTypesFunc )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DEVICECONTROL_PLUGINAPI_H ? */
