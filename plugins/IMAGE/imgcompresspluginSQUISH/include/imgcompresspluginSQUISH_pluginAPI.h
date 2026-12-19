/*
 *  imgcompresspluginSQUISH: Image compressor "squish": BC1, BC3, BC4 and BC5 with libsquish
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

#ifndef GUCEF_IMGCOMPRESSPLUGINSQUISH_PLUGINAPI_H
#define GUCEF_IMGCOMPRESSPLUGINSQUISH_PLUGINAPI_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ESTRUCTS_H
#include "EStructs.h"
#define GUCEF_CORE_ESTRUCTS_H
#endif /* GUCEF_CORE_ESTRUCTS_H ? */

#ifndef GUCEF_IMGCOMPRESSPLUGINSQUISH_MACROS_H
#include "imgcompresspluginSQUISH_macros.h"
#define GUCEF_IMGCOMPRESSPLUGINSQUISH_MACROS_H
#endif /* GUCEF_IMGCOMPRESSPLUGINSQUISH_MACROS_H ? */

/*
 *  On the web there is no loading of modules: the plugin is linked into the application and its entry points get
 *  unique names (imgcompresspluginSQUISH_GUCEFPlugin_Load ...), which the application calls itself
 */
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
  #define IMGCOMPRESSPLUGINSQUISH_ENTRY( func ) imgcompresspluginSQUISH_##func
#else
  #define IMGCOMPRESSPLUGINSQUISH_ENTRY( func ) func
#endif

#ifdef __cplusplus
namespace GUCEF {
namespace IMGCOMPRESSPLUGINSQUISH {
extern "C" {
#endif /* __cplusplus ? */

IMGCOMPRESSPLUGINSQUISH_PUBLIC_C CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINSQUISH_ENTRY( GUCEFPlugin_Load )( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

IMGCOMPRESSPLUGINSQUISH_PUBLIC_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINSQUISH_ENTRY( GUCEFPlugin_Unload )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

IMGCOMPRESSPLUGINSQUISH_PUBLIC_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINSQUISH_ENTRY( GUCEFPlugin_GetVersion )( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

IMGCOMPRESSPLUGINSQUISH_PUBLIC_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINSQUISH_ENTRY( GUCEFPlugin_GetCopyright )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

IMGCOMPRESSPLUGINSQUISH_PUBLIC_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINSQUISH_ENTRY( GUCEFPlugin_GetDescription )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

#ifdef __cplusplus
}; /* extern "C" */
}; /* namespace IMGCOMPRESSPLUGINSQUISH */
}; /* namespace GUCEF */
#endif /* __cplusplus ? */

#endif /* GUCEF_IMGCOMPRESSPLUGINSQUISH_PLUGINAPI_H ? */
