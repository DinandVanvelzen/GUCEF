/*
 *  gucefMATERIAL: GUCEF module providing the engine-neutral material graph: the IR, its CPU evaluator, the intrinsics and parameter collections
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

#ifndef GUCEF_MATERIAL_MACROS_H
#define GUCEF_MATERIAL_MACROS_H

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

#ifndef GUCEF_MATERIAL_ETYPES_H
#include "gucefMATERIAL_ETypes.h"        /* simple types */
#define GUCEF_MATERIAL_ETYPES_H
#endif /* GUCEF_MATERIAL_ETYPES_H ? */

#ifndef GUCEF_MATERIAL_CONFIG_H
#include "gucefMATERIAL_config.h"        /* Module build configuration */
#define GUCEF_MATERIAL_CONFIG_H
#endif /* GUCEF_MATERIAL_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Auto detection of debug mode
 */
#ifndef GUCEF_MATERIAL_DEBUG_MODE
  #if defined( _DEBUG ) || !defined( NDEBUG )
    #define GUCEF_MATERIAL_DEBUG_MODE
  #endif /* compiler DEBUG switches */
#endif /* GUCEF_MATERIAL_DEBUG_MODE ? */

/*-------------------------------------------------------------------------*/

#ifdef GUCEFMATERIAL_BUILD_MODULE
  #define GUCEF_MATERIAL_BUILD_MODULE
#endif /* GUCEFMATERIAL_BUILD_MODULE ? */

/*
 *      When compiling the gucefMATERIAL library you should define GUCEF_MATERIAL_BUILD_MODULE
 *      before including this macro file.
 */
#undef GUCEF_MATERIAL_EXPORTSPEC
#ifdef GUCEF_MATERIAL_BUILD_MODULE
  #define GUCEF_MATERIAL_EXPORTSPEC GUCEF_EXPORT
#else
  #define GUCEF_MATERIAL_EXPORTSPEC GUCEF_IMPORT
#endif /* GUCEF_MATERIAL_BUILD_MODULE ? */

/*-------------------------------------------------------------------------*/

#undef GUCEF_MATERIAL_PUBLIC_CPP
#ifdef GUCEF_MATERIAL_PUBLIC_CPP_CODE
  #define GUCEF_MATERIAL_PUBLIC_CPP GUCEF_MATERIAL_EXPORTSPEC
#else
  #define GUCEF_MATERIAL_PUBLIC_CPP GUCEF_HIDDEN
#endif /* GUCEF_MATERIAL_PUBLIC_CPP_CODE */

#undef GUCEF_MATERIAL_PUBLIC_C
#ifdef GUCEF_MATERIAL_PUBLIC_C_CODE
  #define GUCEF_MATERIAL_PUBLIC_C GUCEF_MATERIAL_EXPORTSPEC
#else
  #define GUCEF_MATERIAL_PUBLIC_C GUCEF_HIDDEN
#endif /* GUCEF_MATERIAL_PUBLIC_C_CODE */

#undef GUCEF_MATERIAL_PRIVATE_CPP
#define GUCEF_MATERIAL_PRIVATE_CPP GUCEF_HIDDEN
#undef GUCEF_MATERIAL_PRIVATE_C
#define GUCEF_MATERIAL_PRIVATE_C GUCEF_HIDDEN

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_MACROS_H ? */
