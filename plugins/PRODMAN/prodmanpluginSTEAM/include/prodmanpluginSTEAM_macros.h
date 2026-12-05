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

#ifndef GUCEF_PRODMANPLUGIN_STEAM_MACROS_H
#define GUCEF_PRODMANPLUGIN_STEAM_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_PRODMANPLUGIN_STEAM_CONFIG_H
#include "prodmanpluginSTEAM_config.h"
#define GUCEF_PRODMANPLUGIN_STEAM_CONFIG_H
#endif /* GUCEF_PRODMANPLUGIN_STEAM_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      When compiling the plugin GUCEF_PRODMANPLUGIN_STEAM_BUILD_MODULE is defined.
 *      The provider class is exported as well so that the tests can link it.
 */
#undef GUCEF_PRODMANPLUGIN_STEAM_EXPORT
#ifdef GUCEF_PRODMANPLUGIN_STEAM_BUILD_MODULE
  #define GUCEF_PRODMANPLUGIN_STEAM_EXPORT GUCEF_EXPORT
#else
  #define GUCEF_PRODMANPLUGIN_STEAM_EXPORT GUCEF_IMPORT
#endif /* GUCEF_PRODMANPLUGIN_STEAM_BUILD_MODULE ? */

#undef GUCEF_PRODMANPLUGIN_STEAM_EXPORT_CPP
#ifdef GUCEF_PRODMANPLUGIN_STEAM_EXPORT_CPP_CODE
  #define GUCEF_PRODMANPLUGIN_STEAM_EXPORT_CPP GUCEF_PRODMANPLUGIN_STEAM_EXPORT
#else
  #define GUCEF_PRODMANPLUGIN_STEAM_EXPORT_CPP
#endif /* GUCEF_PRODMANPLUGIN_STEAM_EXPORT_CPP_CODE */

#undef GUCEF_PRODMANPLUGIN_STEAM_EXPORT_C
#ifdef GUCEF_PRODMANPLUGIN_STEAM_EXPORT_C_CODE
  #define GUCEF_PRODMANPLUGIN_STEAM_EXPORT_C GUCEF_PRODMANPLUGIN_STEAM_EXPORT
#else
  #define GUCEF_PRODMANPLUGIN_STEAM_EXPORT_C
#endif /* GUCEF_PRODMANPLUGIN_STEAM_EXPORT_C_CODE */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANPLUGIN_STEAM_MACROS_H ? */
