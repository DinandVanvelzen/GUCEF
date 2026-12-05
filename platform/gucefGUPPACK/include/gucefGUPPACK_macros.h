/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_MACROS_H
#define GUCEF_GUPPACK_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef GUCEF_GUPPACK_CONFIG_H
#include "gucefGUPPACK_config.h"
#define GUCEF_GUPPACK_CONFIG_H
#endif /* GUCEF_GUPPACK_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEFGUPPACK_BUILD_MODULE
  #define GUCEF_GUPPACK_BUILD_MODULE
#endif /* GUCEFGUPPACK_BUILD_MODULE ? */

#undef GUCEF_GUPPACK_EXPORT
#ifdef GUCEF_GUPPACK_BUILD_MODULE
  #define GUCEF_GUPPACK_EXPORT GUCEF_EXPORT
#else
  #define GUCEF_GUPPACK_EXPORT GUCEF_IMPORT
#endif /* GUCEF_GUPPACK_BUILD_MODULE ? */

#undef GUCEF_GUPPACK_EXPORT_CPP
#ifdef GUCEF_GUPPACK_EXPORT_CPP_CODE
  #define GUCEF_GUPPACK_EXPORT_CPP GUCEF_GUPPACK_EXPORT
#else
  #define GUCEF_GUPPACK_EXPORT_CPP GUCEF_HIDDEN
#endif /* GUCEF_GUPPACK_EXPORT_CPP_CODE ? */

#undef GUCEF_GUPPACK_EXPORT_C
#ifdef GUCEF_GUPPACK_EXPORT_C_CODE
  #define GUCEF_GUPPACK_EXPORT_C GUCEF_GUPPACK_EXPORT
#else
  #define GUCEF_GUPPACK_EXPORT_C GUCEF_HIDDEN
#endif /* GUCEF_GUPPACK_EXPORT_C_CODE ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_MACROS_H ? */
