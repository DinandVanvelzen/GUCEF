/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_PRODMANGUI_MACROS_H
#define GUCEF_PRODMANGUI_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_PRODMANGUI_CONFIG_H
#include "gucefPRODMANGUI_config.h"
#define GUCEF_PRODMANGUI_CONFIG_H
#endif /* GUCEF_PRODMANGUI_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      When compiling the gucefPRODMANGUI library GUCEF_PRODMANGUI_BUILD_MODULE is defined (by the build files).
 *      Macros for dynamic linking, controlled by the switches in the config file.
 */
#undef GUCEF_PRODMANGUI_EXPORTSPEC
#if defined( GUCEF_PRODMANGUI_BUILD_MODULE )
  #define GUCEF_PRODMANGUI_EXPORTSPEC GUCEF_EXPORT
#elif defined( GUCEF_PRODMANGUI_EMBED_CODE )
  #define GUCEF_PRODMANGUI_EXPORTSPEC GUCEF_HIDDEN
#else
  #define GUCEF_PRODMANGUI_EXPORTSPEC GUCEF_IMPORT
#endif /* GUCEF_PRODMANGUI_BUILD_MODULE ? */

#undef GUCEF_PRODMANGUI_PUBLIC_CPP
#ifdef GUCEF_PRODMANGUI_PUBLIC_CPP_CODE
  #define GUCEF_PRODMANGUI_PUBLIC_CPP GUCEF_PRODMANGUI_EXPORTSPEC
#else
  #define GUCEF_PRODMANGUI_PUBLIC_CPP GUCEF_HIDDEN
#endif /* GUCEF_PRODMANGUI_PUBLIC_CPP_CODE ? */

#undef GUCEF_PRODMANGUI_PUBLIC_C
#ifdef GUCEF_PRODMANGUI_PUBLIC_C_CODE
  #define GUCEF_PRODMANGUI_PUBLIC_C GUCEF_PRODMANGUI_EXPORTSPEC
#else
  #define GUCEF_PRODMANGUI_PUBLIC_C GUCEF_HIDDEN
#endif /* GUCEF_PRODMANGUI_PUBLIC_C_CODE ? */

#define GUCEF_PRODMANGUI_PRIVATE_CPP GUCEF_HIDDEN
#define GUCEF_PRODMANGUI_PRIVATE_C GUCEF_HIDDEN

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_MACROS_H ? */
