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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_CONFIG_H
#include "animpluginOGRENEXT_config.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_CONFIG_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#undef GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT
#ifdef GUCEF_ANIMPLUGIN_OGRENEXT_BUILD_MODULE
  #define GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT GUCEF_EXPORT
#else
  #define GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT GUCEF_IMPORT
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_BUILD_MODULE ? */

#undef GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP
#ifdef GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP_CODE
  #define GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT
#else
  #define GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP_CODE */

#undef GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C
#ifdef GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C_CODE
  #define GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT
#else
  #define GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_C_CODE */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H ? */
