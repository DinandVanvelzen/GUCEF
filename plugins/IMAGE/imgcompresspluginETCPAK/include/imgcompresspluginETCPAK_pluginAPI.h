/*
 *  imgcompresspluginETCPAK: Image compressor "etcpak": ETC2 and EAC with etcpak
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

#ifndef GUCEF_IMGCOMPRESSPLUGINETCPAK_PLUGINAPI_H
#define GUCEF_IMGCOMPRESSPLUGINETCPAK_PLUGINAPI_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ESTRUCTS_H
#include "EStructs.h"
#define GUCEF_CORE_ESTRUCTS_H
#endif /* GUCEF_CORE_ESTRUCTS_H ? */

#ifndef GUCEF_IMGCOMPRESSPLUGINETCPAK_MACROS_H
#include "imgcompresspluginETCPAK_macros.h"
#define GUCEF_IMGCOMPRESSPLUGINETCPAK_MACROS_H
#endif /* GUCEF_IMGCOMPRESSPLUGINETCPAK_MACROS_H ? */

/*
 *  On the web there is no loading of modules: the plugin is linked into the application and its entry points get
 *  unique names (imgcompresspluginETCPAK_GUCEFPlugin_Load ...), which the application calls itself
 */
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
  #define IMGCOMPRESSPLUGINETCPAK_ENTRY( func ) imgcompresspluginETCPAK_##func
#else
  #define IMGCOMPRESSPLUGINETCPAK_ENTRY( func ) func
#endif

#ifdef __cplusplus
namespace GUCEF {
namespace IMGCOMPRESSPLUGINETCPAK {
extern "C" {
#endif /* __cplusplus ? */

IMGCOMPRESSPLUGINETCPAK_PUBLIC_C CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINETCPAK_ENTRY( GUCEFPlugin_Load )( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

IMGCOMPRESSPLUGINETCPAK_PUBLIC_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINETCPAK_ENTRY( GUCEFPlugin_Unload )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

IMGCOMPRESSPLUGINETCPAK_PUBLIC_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINETCPAK_ENTRY( GUCEFPlugin_GetVersion )( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

IMGCOMPRESSPLUGINETCPAK_PUBLIC_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINETCPAK_ENTRY( GUCEFPlugin_GetCopyright )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

IMGCOMPRESSPLUGINETCPAK_PUBLIC_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINETCPAK_ENTRY( GUCEFPlugin_GetDescription )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

#ifdef __cplusplus
}; /* extern "C" */
}; /* namespace IMGCOMPRESSPLUGINETCPAK */
}; /* namespace GUCEF */
#endif /* __cplusplus ? */

#endif /* GUCEF_IMGCOMPRESSPLUGINETCPAK_PLUGINAPI_H ? */
