/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#ifndef GUCEF_SCENE_MACROS_H
#define GUCEF_SCENE_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef GUCEF_SCENE_ETYPES_H
#include "gucefSCENE_ETypes.h"
#define GUCEF_SCENE_ETYPES_H
#endif /* GUCEF_SCENE_ETYPES_H ? */

#ifndef GUCEF_SCENE_CONFIG_H
#include "gucefSCENE_config.h"
#define GUCEF_SCENE_CONFIG_H
#endif /* GUCEF_SCENE_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SCENE_DEBUG_MODE
  #if defined( _DEBUG ) || !defined( NDEBUG )
    #define GUCEF_SCENE_DEBUG_MODE
  #endif
#endif

#ifdef GUCEFSCENE_BUILD_MODULE
  #define GUCEF_SCENE_BUILD_MODULE
#endif

#undef GUCEF_SCENE_EXPORTSPEC
#ifdef GUCEF_SCENE_BUILD_MODULE
  #define GUCEF_SCENE_EXPORTSPEC GUCEF_EXPORT
#else
  #define GUCEF_SCENE_EXPORTSPEC GUCEF_IMPORT
#endif

#undef GUCEF_SCENE_PUBLIC_CPP
#ifdef GUCEF_SCENE_PUBLIC_CPP_CODE
  #define GUCEF_SCENE_PUBLIC_CPP GUCEF_SCENE_EXPORTSPEC
#else
  #define GUCEF_SCENE_PUBLIC_CPP GUCEF_HIDDEN
#endif

#undef GUCEF_SCENE_PUBLIC_C
#ifdef GUCEF_SCENE_PUBLIC_C_CODE
  #define GUCEF_SCENE_PUBLIC_C GUCEF_SCENE_EXPORTSPEC
#else
  #define GUCEF_SCENE_PUBLIC_C GUCEF_HIDDEN
#endif

#undef GUCEF_SCENE_PRIVATE_CPP
#define GUCEF_SCENE_PRIVATE_CPP GUCEF_HIDDEN
#undef GUCEF_SCENE_PRIVATE_C
#define GUCEF_SCENE_PRIVATE_C GUCEF_HIDDEN

#undef GUCEF_SCENE_TEMPLATE_PUBLIC
#undef GUCEF_SCENE_TEMPLATE_FORWARD
#undef GUCEF_SCENE_TEMPLATE_EXTERN
#if defined( _MSC_VER )
  #define GUCEF_SCENE_TEMPLATE_PUBLIC   GUCEF_SCENE_PUBLIC_CPP
  #define GUCEF_SCENE_TEMPLATE_FORWARD
  #ifdef GUCEF_SCENE_BUILD_MODULE
    #define GUCEF_SCENE_TEMPLATE_EXTERN
  #else
    #define GUCEF_SCENE_TEMPLATE_EXTERN extern
  #endif
#else
  #define GUCEF_SCENE_TEMPLATE_PUBLIC   GUCEF_SCENE_PUBLIC_CPP
  #define GUCEF_SCENE_TEMPLATE_FORWARD
  #define GUCEF_SCENE_TEMPLATE_EXTERN   extern
#endif

#undef GUCEF_SCENE_FORCE_INLINE
#if defined( _MSC_VER )
  #define GUCEF_SCENE_FORCE_INLINE __forceinline
#elif defined( __GNUC__ ) || defined( __clang__ )
  #define GUCEF_SCENE_FORCE_INLINE __attribute__(( always_inline )) inline
#else
  #define GUCEF_SCENE_FORCE_INLINE inline
#endif

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_MACROS_H ? */
