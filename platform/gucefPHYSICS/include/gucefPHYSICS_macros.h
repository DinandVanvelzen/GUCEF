/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_PHYSICS_MACROS_H
#define GUCEF_PHYSICS_MACROS_H

/*
 *      Build configuration specific macros.
 *      Also includes the generic macros which are build config independent.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"              /* generic often used macros */
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef GUCEF_PHYSICS_ETYPES_H
#include "gucefPHYSICS_ETypes.h"       /* simple types */
#define GUCEF_PHYSICS_ETYPES_H
#endif /* GUCEF_PHYSICS_ETYPES_H ? */

#ifndef GUCEF_PHYSICS_CONFIG_H
#include "gucefPHYSICS_config.h"       /* Module build configuration */
#define GUCEF_PHYSICS_CONFIG_H
#endif /* GUCEF_PHYSICS_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Auto detection of debug mode
 */
#ifndef GUCEF_PHYSICS_DEBUG_MODE
  #if defined( _DEBUG ) || !defined( NDEBUG )
    #define GUCEF_PHYSICS_DEBUG_MODE
  #endif /* compiler DEBUG switches */
#endif /* GUCEF_PHYSICS_DEBUG_MODE ? */

/*-------------------------------------------------------------------------*/

#ifdef GUCEFPHYSICS_BUILD_MODULE
  #define GUCEF_PHYSICS_BUILD_MODULE
#endif /* GUCEFPHYSICS_BUILD_MODULE ? */

/*
 *      When compiling the gucefPHYSICS library you should define GUCEF_PHYSICS_BUILD_MODULE
 *      before including this macro file.
 */
#undef GUCEF_PHYSICS_EXPORTSPEC
#ifdef GUCEF_PHYSICS_BUILD_MODULE
  #define GUCEF_PHYSICS_EXPORTSPEC GUCEF_EXPORT
#else
  #define GUCEF_PHYSICS_EXPORTSPEC GUCEF_IMPORT
#endif /* GUCEF_PHYSICS_BUILD_MODULE ? */

/*-------------------------------------------------------------------------*/

#undef GUCEF_PHYSICS_PUBLIC_CPP
#ifdef GUCEF_PHYSICS_PUBLIC_CPP_CODE
  #define GUCEF_PHYSICS_PUBLIC_CPP GUCEF_PHYSICS_EXPORTSPEC
#else
  #define GUCEF_PHYSICS_PUBLIC_CPP GUCEF_HIDDEN
#endif /* GUCEF_PHYSICS_PUBLIC_CPP_CODE */

#undef GUCEF_PHYSICS_PUBLIC_C
#ifdef GUCEF_PHYSICS_PUBLIC_C_CODE
  #define GUCEF_PHYSICS_PUBLIC_C GUCEF_PHYSICS_EXPORTSPEC
#else
  #define GUCEF_PHYSICS_PUBLIC_C GUCEF_HIDDEN
#endif /* GUCEF_PHYSICS_PUBLIC_C_CODE */

#undef GUCEF_PHYSICS_PRIVATE_CPP
#define GUCEF_PHYSICS_PRIVATE_CPP GUCEF_HIDDEN
#undef GUCEF_PHYSICS_PRIVATE_C
#define GUCEF_PHYSICS_PRIVATE_C GUCEF_HIDDEN

/*-------------------------------------------------------------------------*/

/*
 *      Inlining that is forced where the compiler supports it
 */
#undef GUCEF_PHYSICS_FORCE_INLINE
#if defined( _MSC_VER )
  #define GUCEF_PHYSICS_FORCE_INLINE __forceinline
#elif defined( __GNUC__ ) || defined( __clang__ )
  #define GUCEF_PHYSICS_FORCE_INLINE __attribute__(( always_inline )) inline
#else
  #define GUCEF_PHYSICS_FORCE_INLINE inline
#endif

/*-------------------------------------------------------------------------*/

/*
 *      Compile time assertion (C++98 and C++11+ forms)
 */
#undef GUCEF_PHYSICS_STATIC_ASSERT
#if defined( __cplusplus ) && ( __cplusplus >= 201103L )
  #define GUCEF_PHYSICS_STATIC_ASSERT( condition, name )  static_assert( ( condition ), #name )
#elif defined( __GNUC__ ) || defined( __clang__ )
  #define GUCEF_PHYSICS_STATIC_ASSERT( condition, name )  typedef char name[ ( condition ) ? 1 : -1 ] __attribute__(( unused ))
#else
  #define GUCEF_PHYSICS_STATIC_ASSERT( condition, name )  typedef char name[ ( condition ) ? 1 : -1 ]
#endif

/*-------------------------------------------------------------------------*/

/*
 *      Assertion that only exists in debug mode
 */
#undef GUCEF_PHYSICS_ASSERT
#ifdef GUCEF_PHYSICS_DEBUG_MODE
  #define GUCEF_PHYSICS_ASSERT( condition )  GUCEF_ASSERT( condition )
#else
  #define GUCEF_PHYSICS_ASSERT( condition )
#endif /* GUCEF_PHYSICS_DEBUG_MODE ? */

/*-------------------------------------------------------------------------*/

/*
 *      Exported instantiations of the predefined numeric kinds.
 *      gucefPHYSICS is compiled with floating-point contraction disabled (-ffp-contract=off, /fp:precise).
 *      GUCEF_PHYSICS_INLINE_ALL is implied by GUCEF_MATH_INLINE_ALL or GUCEF_GEOMETRY_INLINE_ALL.
 */
#if ( defined( GUCEF_MATH_INLINE_ALL ) || defined( GUCEF_GEOMETRY_INLINE_ALL ) ) && !defined( GUCEF_PHYSICS_INLINE_ALL )
  #define GUCEF_PHYSICS_INLINE_ALL
#endif

#undef GUCEF_PHYSICS_PRECISE_INLINE
#ifdef GUCEF_PHYSICS_INLINE_ALL
  #define GUCEF_PHYSICS_PRECISE_INLINE inline
#else
  #define GUCEF_PHYSICS_PRECISE_INLINE
#endif /* GUCEF_PHYSICS_INLINE_ALL ? */

#undef GUCEF_PHYSICS_TEMPLATE_PUBLIC
#undef GUCEF_PHYSICS_INSTANTIATION_SPEC
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
  #define GUCEF_PHYSICS_TEMPLATE_PUBLIC
  #define GUCEF_PHYSICS_INSTANTIATION_SPEC  GUCEF_PHYSICS_PUBLIC_CPP
#elif defined( __GNUC__ ) || defined( __clang__ )
  #define GUCEF_PHYSICS_TEMPLATE_PUBLIC  __attribute__(( visibility( "default" ) ))
  #define GUCEF_PHYSICS_INSTANTIATION_SPEC
#else
  #define GUCEF_PHYSICS_TEMPLATE_PUBLIC
  #define GUCEF_PHYSICS_INSTANTIATION_SPEC
#endif

#undef GUCEF_PHYSICS_TEMPLATE_FORWARD
#if ( GUCEF_COMPILER == GUCEF_COMPILER_CLANG )
  #define GUCEF_PHYSICS_TEMPLATE_FORWARD  GUCEF_PHYSICS_TEMPLATE_PUBLIC
#else
  #define GUCEF_PHYSICS_TEMPLATE_FORWARD
#endif /* GUCEF_COMPILER ? */

#undef GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS
#if defined( GUCEF_PHYSICS_INLINE_ALL )
  #define GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( declaration )
#elif ( defined( __cplusplus ) && ( __cplusplus >= 201103L ) ) || defined( _MSC_VER )
  #define GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( declaration )  extern template class GUCEF_PHYSICS_INSTANTIATION_SPEC declaration;
#elif defined( __GNUC__ ) || defined( __clang__ )
  #define GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( declaration )  __extension__ extern template class GUCEF_PHYSICS_INSTANTIATION_SPEC declaration;
#else
  #define GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS( declaration )
#endif

#undef GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
#undef GUCEF_PHYSICS_EXTERN_TEMPLATE
#undef GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX
#if !defined( GUCEF_PHYSICS_INLINE_ALL ) && ( ( defined( __cplusplus ) && ( __cplusplus >= 201103L ) ) || defined( _MSC_VER ) )
  #define GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
  #define GUCEF_PHYSICS_EXTERN_TEMPLATE               extern template GUCEF_PHYSICS_PUBLIC_CPP
  #define GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX  extern template class GUCEF_PHYSICS_INSTANTIATION_SPEC
#elif !defined( GUCEF_PHYSICS_INLINE_ALL ) && ( defined( __GNUC__ ) || defined( __clang__ ) )
  #define GUCEF_PHYSICS_EXTERN_TEMPLATES_ENABLED
  #define GUCEF_PHYSICS_EXTERN_TEMPLATE               __extension__ extern template GUCEF_PHYSICS_PUBLIC_CPP
  #define GUCEF_PHYSICS_EXTERN_TEMPLATE_CLASS_PREFIX  __extension__ extern template class GUCEF_PHYSICS_INSTANTIATION_SPEC
#endif

#undef GUCEF_PHYSICS_INSTANTIATE_TEMPLATE
#define GUCEF_PHYSICS_INSTANTIATE_TEMPLATE  template GUCEF_PHYSICS_PUBLIC_CPP

#undef GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS
#define GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS( declaration )  template class GUCEF_PHYSICS_INSTANTIATION_SPEC declaration;

#undef GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX
#define GUCEF_PHYSICS_INSTANTIATE_TEMPLATE_CLASS_PREFIX  template class GUCEF_PHYSICS_INSTANTIATION_SPEC

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_MACROS_H ? */
