/*
 *  gucefSFX: GUCEF module providing engine independent definitions of special effects: visual and audio effect layers, libraries and the interfaces the players use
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

#ifndef GUCEF_SFX_MACROS_H
#define GUCEF_SFX_MACROS_H

/*
 *      Build configuration specific macros.
 *      Also includes the generic macros which are build config independant.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"                /* generic often used macros */
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef GUCEF_SFX_CONFIG_H
#include "gucefSFX_config.h"      /* Module build configuration */
#define GUCEF_SFX_CONFIG_H
#endif /* GUCEF_SFX_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Auto detection of debug mode
 */
#ifndef GUCEF_SFX_DEBUG_MODE
  #if defined( _DEBUG ) || !defined( NDEBUG )
    #define GUCEF_SFX_DEBUG_MODE
  #endif /* compiler DEBUG switches */
#endif /* GUCEF_SFX_DEBUG_MODE ? */

/*-------------------------------------------------------------------------*/

#ifdef GUCEFSFX_BUILD_MODULE
  #define GUCEF_SFX_BUILD_MODULE
#endif /* GUCEFSFX_BUILD_MODULE ? */

/*
 *      When compiling the gucefSFX library you should define GUCEF_SFX_BUILD_MODULE
 *      before including this macro file.
 */
#undef GUCEF_SFX_EXPORTSPEC
#ifdef GUCEF_SFX_BUILD_MODULE
  #define GUCEF_SFX_EXPORTSPEC GUCEF_EXPORT
#else
  #define GUCEF_SFX_EXPORTSPEC GUCEF_IMPORT
#endif /* GUCEF_SFX_BUILD_MODULE ? */

/*-------------------------------------------------------------------------*/

#undef GUCEF_SFX_PUBLIC_CPP
#ifdef GUCEF_SFX_PUBLIC_CPP_CODE
  #define GUCEF_SFX_PUBLIC_CPP GUCEF_SFX_EXPORTSPEC
#else
  #define GUCEF_SFX_PUBLIC_CPP GUCEF_HIDDEN
#endif /* GUCEF_SFX_PUBLIC_CPP_CODE */

#undef GUCEF_SFX_PUBLIC_C
#ifdef GUCEF_SFX_PUBLIC_C_CODE
  #define GUCEF_SFX_PUBLIC_C GUCEF_SFX_EXPORTSPEC
#else
  #define GUCEF_SFX_PUBLIC_C GUCEF_HIDDEN
#endif /* GUCEF_SFX_PUBLIC_C_CODE */

#undef GUCEF_SFX_PRIVATE_CPP
#define GUCEF_SFX_PRIVATE_CPP GUCEF_HIDDEN
#undef GUCEF_SFX_PRIVATE_C
#define GUCEF_SFX_PRIVATE_C GUCEF_HIDDEN

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SFX_MACROS_H ? */
