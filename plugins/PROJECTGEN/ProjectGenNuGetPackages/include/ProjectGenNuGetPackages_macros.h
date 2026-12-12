/*
 *  ProjectGenNuGetPackages: ProjectGen plugin which provides packages from NuGet v3 package feeds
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

#ifndef PROJECTGENNUGETPACKAGES_MACROS_H
#define PROJECTGENNUGETPACKAGES_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PROJECTGEN_MACROS_H
#include "gucefProjectGen_macros.h"
#define GUCEF_PROJECTGEN_MACROS_H
#endif /* GUCEF_PROJECTGEN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#undef PROJECTGENNUGETPACKAGES_EXPORT_C
#ifdef PROJECTGENNUGETPACKAGES_BUILD_MODULE
  #define PROJECTGENNUGETPACKAGES_EXPORT_C GUCEF_EXPORT
#else
  #define PROJECTGENNUGETPACKAGES_EXPORT_C GUCEF_IMPORT
#endif /* PROJECTGENNUGETPACKAGES_BUILD_MODULE ? */

/* the C++ classes and functions the test application of ProjectGen uses */
#undef PROJECTGENNUGETPACKAGES_EXPORT_CPP
#ifdef PROJECTGENNUGETPACKAGES_BUILD_MODULE
  #define PROJECTGENNUGETPACKAGES_EXPORT_CPP GUCEF_EXPORT
#else
  #define PROJECTGENNUGETPACKAGES_EXPORT_CPP GUCEF_IMPORT
#endif /* PROJECTGENNUGETPACKAGES_BUILD_MODULE ? */

/*-------------------------------------------------------------------------*/

#endif /* PROJECTGENNUGETPACKAGES_MACROS_H ? */
