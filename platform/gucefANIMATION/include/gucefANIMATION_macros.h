/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_MACROS_H
#define GUCEF_ANIMATION_MACROS_H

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

#ifndef GUCEF_ANIMATION_ETYPES_H
#include "gucefANIMATION_ETypes.h"      /* simple types */
#define GUCEF_ANIMATION_ETYPES_H
#endif /* GUCEF_ANIMATION_ETYPES_H ? */

#ifndef GUCEF_ANIMATION_CONFIG_H
#include "gucefANIMATION_config.h"      /* Module build configuration */
#define GUCEF_ANIMATION_CONFIG_H
#endif /* GUCEF_ANIMATION_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Auto detection of debug mode
 */
#ifndef GUCEF_ANIMATION_DEBUG_MODE
  #if defined( _DEBUG ) || !defined( NDEBUG )
    #define GUCEF_ANIMATION_DEBUG_MODE
  #endif /* compiler DEBUG switches */
#endif /* GUCEF_ANIMATION_DEBUG_MODE ? */

/*-------------------------------------------------------------------------*/

#ifdef GUCEFANIMATION_BUILD_MODULE
  #define GUCEF_ANIMATION_BUILD_MODULE
#endif /* GUCEFANIMATION_BUILD_MODULE ? */

/*
 *      When compiling the gucefANIMATION library you should define GUCEF_ANIMATION_BUILD_MODULE
 *      before including this macro file.
 */
#undef GUCEF_ANIMATION_EXPORTSPEC
#ifdef GUCEF_ANIMATION_BUILD_MODULE
  #define GUCEF_ANIMATION_EXPORTSPEC GUCEF_EXPORT
#else
  #define GUCEF_ANIMATION_EXPORTSPEC GUCEF_IMPORT
#endif /* GUCEF_ANIMATION_BUILD_MODULE ? */

/*-------------------------------------------------------------------------*/

#undef GUCEF_ANIMATION_PUBLIC_CPP
#ifdef GUCEF_ANIMATION_PUBLIC_CPP_CODE
  #define GUCEF_ANIMATION_PUBLIC_CPP GUCEF_ANIMATION_EXPORTSPEC
#else
  #define GUCEF_ANIMATION_PUBLIC_CPP GUCEF_HIDDEN
#endif /* GUCEF_ANIMATION_PUBLIC_CPP_CODE */

#undef GUCEF_ANIMATION_PUBLIC_C
#ifdef GUCEF_ANIMATION_PUBLIC_C_CODE
  #define GUCEF_ANIMATION_PUBLIC_C GUCEF_ANIMATION_EXPORTSPEC
#else
  #define GUCEF_ANIMATION_PUBLIC_C GUCEF_HIDDEN
#endif /* GUCEF_ANIMATION_PUBLIC_C_CODE */

#undef GUCEF_ANIMATION_PRIVATE_CPP
#define GUCEF_ANIMATION_PRIVATE_CPP GUCEF_HIDDEN
#undef GUCEF_ANIMATION_PRIVATE_C
#define GUCEF_ANIMATION_PRIVATE_C GUCEF_HIDDEN

/*-------------------------------------------------------------------------*/

/*
 *      Marks a function as running in a real time context (no allocation, no locks, no blocking calls).
 *      Placed after the declarator of the function definition. Only has an effect in a build with the Clang
 *      RealtimeSanitizer (-fsanitize=realtime), which then reports every unsafe call made while the function runs.
 *      Other compilers and builds ignore it. The expansion is the one of gucefMATH, so both modules switch together.
 */
#ifndef GUCEF_MATH_MACROS_H
#include "gucefMATH_macros.h"
#define GUCEF_MATH_MACROS_H
#endif /* GUCEF_MATH_MACROS_H ? */

#undef GUCEF_ANIMATION_REALTIME_CONTEXT
#define GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_MATH_REALTIME_CONTEXT

/*-------------------------------------------------------------------------*/

/*
 *      Compile time assertion. The name must be a valid identifier that is unique in its scope: it is what the
 *      compiler reports when the condition is false. The C++98 form is a typedef of an array with a negative
 *      size, a language standard that has static_assert uses that and carries the name in the message.
 */
#undef GUCEF_ANIMATION_STATIC_ASSERT
#if defined( __cplusplus ) && ( __cplusplus >= 201103L )
  #define GUCEF_ANIMATION_STATIC_ASSERT( condition, name )  static_assert( ( condition ), #name )
#elif defined( __GNUC__ ) || defined( __clang__ )
  /* the attribute keeps -Wunused-local-typedefs quiet for the C++98 form inside functions */
  #define GUCEF_ANIMATION_STATIC_ASSERT( condition, name )  typedef char name[ ( condition ) ? 1 : -1 ] __attribute__(( unused ))
#else
  #define GUCEF_ANIMATION_STATIC_ASSERT( condition, name )  typedef char name[ ( condition ) ? 1 : -1 ]
#endif

/*-------------------------------------------------------------------------*/

/*
 *      Assertion that only exists in debug mode
 */
#undef GUCEF_ANIMATION_ASSERT
#ifdef GUCEF_ANIMATION_DEBUG_MODE
  #define GUCEF_ANIMATION_ASSERT( condition )  GUCEF_ASSERT( condition )
#else
  #define GUCEF_ANIMATION_ASSERT( condition )
#endif /* GUCEF_ANIMATION_DEBUG_MODE ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_MACROS_H ? */
