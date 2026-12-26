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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H
#define GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ESTRUCTS_H
#include "EStructs.h"
#define GUCEF_CORE_ESTRUCTS_H
#endif /* GUCEF_CORE_ESTRUCTS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*
 *  The entry points of this module. Each has two names:
 *    - a name of its own (pluginglueOGRENEXT_GUCEFPlugin_Load ...), which a program that links the module calls;
 *    - the name that the plugin loader looks up in a module that it loads (GUCEFPlugin_Load ...). Every plugin has it, and
 *      it has C linkage, so in a program that links more than one plugin it reaches the first of them in the link order,
 *      whatever namespace the call names. On the web no modules are loaded and it is left out.
 */
#define PLUGINGLUEOGRENEXT_ENTRY( func ) pluginglueOGRENEXT_##func

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {
extern "C" {
#endif /* __cplusplus ? */

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
PLUGINGLUEOGRENEXT_ENTRY( GUCEFPlugin_Load )( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
PLUGINGLUEOGRENEXT_ENTRY( GUCEFPlugin_Unload )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
PLUGINGLUEOGRENEXT_ENTRY( GUCEFPlugin_GetVersion )( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
PLUGINGLUEOGRENEXT_ENTRY( GUCEFPlugin_GetCopyright )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
PLUGINGLUEOGRENEXT_ENTRY( GUCEFPlugin_GetDescription )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
PLUGINGLUEOGRENEXT_ENTRY( GUCEFPlugin_GetLinkBackModuleDependencies )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetVersion( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetLinkBackModuleDependencies( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

#endif /* GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN ? */

#ifdef __cplusplus
}; /* extern "C" */
}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */
#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_PLUGINAPI_H ? */
