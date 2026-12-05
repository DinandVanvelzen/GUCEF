/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_MACROS_H
#define GUCEF_VECTORGFX_MACROS_H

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

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"      /* simple types */
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CONFIG_H
#include "gucefVECTORGFX_config.h"      /* Module build configuration */
#define GUCEF_VECTORGFX_CONFIG_H
#endif /* GUCEF_VECTORGFX_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Auto detection of debug mode
 */
#ifndef GUCEF_VECTORGFX_DEBUG_MODE
  #if defined( _DEBUG ) || !defined( NDEBUG )
    #define GUCEF_VECTORGFX_DEBUG_MODE
  #endif /* compiler DEBUG switches */
#endif /* GUCEF_VECTORGFX_DEBUG_MODE ? */

/*-------------------------------------------------------------------------*/

#ifdef GUCEFVECTORGFX_BUILD_MODULE
  #define GUCEF_VECTORGFX_BUILD_MODULE
#endif /* GUCEFVECTORGFX_BUILD_MODULE ? */

/*
 *      When compiling the gucefVECTORGFX library you should define GUCEF_VECTORGFX_BUILD_MODULE
 *      before including this macro file.
 */
#undef GUCEF_VECTORGFX_EXPORTSPEC
#ifdef GUCEF_VECTORGFX_BUILD_MODULE
  #define GUCEF_VECTORGFX_EXPORTSPEC GUCEF_EXPORT
#else
  #define GUCEF_VECTORGFX_EXPORTSPEC GUCEF_IMPORT
#endif /* GUCEF_VECTORGFX_BUILD_MODULE ? */

/*-------------------------------------------------------------------------*/

#undef GUCEF_VECTORGFX_PUBLIC_CPP
#ifdef GUCEF_VECTORGFX_PUBLIC_CPP_CODE
  #define GUCEF_VECTORGFX_PUBLIC_CPP GUCEF_VECTORGFX_EXPORTSPEC
#else
  #define GUCEF_VECTORGFX_PUBLIC_CPP GUCEF_HIDDEN
#endif /* GUCEF_VECTORGFX_PUBLIC_CPP_CODE */

#undef GUCEF_VECTORGFX_PUBLIC_C
#ifdef GUCEF_VECTORGFX_PUBLIC_C_CODE
  #define GUCEF_VECTORGFX_PUBLIC_C GUCEF_VECTORGFX_EXPORTSPEC
#else
  #define GUCEF_VECTORGFX_PUBLIC_C GUCEF_HIDDEN
#endif /* GUCEF_VECTORGFX_PUBLIC_C_CODE */

#undef GUCEF_VECTORGFX_PRIVATE_CPP
#define GUCEF_VECTORGFX_PRIVATE_CPP GUCEF_HIDDEN
#undef GUCEF_VECTORGFX_PRIVATE_C
#define GUCEF_VECTORGFX_PRIVATE_C GUCEF_HIDDEN

/*-------------------------------------------------------------------------*/

/*
 *      Marks a function as running in a real time context (no allocation, no locks, no blocking calls).
 *      The expansion is the one of gucefMATH, so the modules switch together.
 */
#ifndef GUCEF_MATH_MACROS_H
#include "gucefMATH_macros.h"
#define GUCEF_MATH_MACROS_H
#endif /* GUCEF_MATH_MACROS_H ? */

#undef GUCEF_VECTORGFX_REALTIME_CONTEXT
#define GUCEF_VECTORGFX_REALTIME_CONTEXT GUCEF_MATH_REALTIME_CONTEXT

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_MACROS_H ? */
