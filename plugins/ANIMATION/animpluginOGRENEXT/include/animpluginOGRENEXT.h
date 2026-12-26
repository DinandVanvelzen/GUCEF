/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ESTRUCTS_H
#include "EStructs.h"
#define GUCEF_CORE_ESTRUCTS_H
#endif /* GUCEF_CORE_ESTRUCTS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#include "animpluginOGRENEXT_macros.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H ? */

/*
 *  The entry points of this module. Each has two names:
 *    - a name of its own (animpluginOGRENEXT_GUCEFPlugin_Load ...), which a program that links the module calls;
 *    - the name that the plugin loader looks up in a module that it loads (GUCEFPlugin_Load ...). Every plugin has it, and
 *      it has C linkage, so in a program that links more than one plugin it reaches the first of them in the link order,
 *      whatever namespace the call names. On the web no modules are loaded and it is left out.
 */
#define ANIMPLUGINOGRENEXT_ENTRY( func ) animpluginOGRENEXT_##func

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Prevent C++ name mangling
 */
#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
ANIMPLUGINOGRENEXT_ENTRY( GUCEFPlugin_Load )( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*---------------------------------------------------------------------------*/

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
ANIMPLUGINOGRENEXT_ENTRY( GUCEFPlugin_Unload )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*---------------------------------------------------------------------------*/

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
ANIMPLUGINOGRENEXT_ENTRY( GUCEFPlugin_GetVersion )( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*---------------------------------------------------------------------------*/

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
ANIMPLUGINOGRENEXT_ENTRY( GUCEFPlugin_GetCopyright )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*---------------------------------------------------------------------------*/

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
ANIMPLUGINOGRENEXT_ENTRY( GUCEFPlugin_GetDescription )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*---------------------------------------------------------------------------*/

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
ANIMPLUGINOGRENEXT_ENTRY( GUCEFPlugin_GetLinkBackModuleDependencies )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*---------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetVersion( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetLinkBackModuleDependencies( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

#endif /* GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN ? */

#ifdef __cplusplus
   }
#endif /* __cplusplus */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_H ? */
