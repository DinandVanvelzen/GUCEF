/*
 *  computebridgePHYSICS: GUCEF compute bridge plugin for gucefPHYSICS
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

#ifndef GUCEF_COMPUTEBRIDGEPHYSICS_MACROS_H
#define GUCEF_COMPUTEBRIDGEPHYSICS_MACROS_H

#ifndef GUCEF_COMPUTE_MACROS_H
#include "gucefCOMPUTE_macros.h"
#define GUCEF_COMPUTE_MACROS_H
#endif /* GUCEF_COMPUTE_MACROS_H ? */

#ifndef GUCEF_COMPUTEBRIDGEPHYSICS_CONFIG_H
#include "computebridgePHYSICS_config.h"
#define GUCEF_COMPUTEBRIDGEPHYSICS_CONFIG_H
#endif /* GUCEF_COMPUTEBRIDGEPHYSICS_CONFIG_H ? */

#undef COMPUTEBRIDGEPHYSICS_EXPORTSPEC
#ifdef COMPUTEBRIDGEPHYSICS_BUILD_MODULE
  #define COMPUTEBRIDGEPHYSICS_EXPORTSPEC GUCEF_EXPORT
#else
  #define COMPUTEBRIDGEPHYSICS_EXPORTSPEC GUCEF_IMPORT
#endif /* COMPUTEBRIDGEPHYSICS_BUILD_MODULE ? */

#undef COMPUTEBRIDGEPHYSICS_PUBLIC_CPP
#ifdef COMPUTEBRIDGEPHYSICS_PUBLIC_CPP_CODE
  #define COMPUTEBRIDGEPHYSICS_PUBLIC_CPP COMPUTEBRIDGEPHYSICS_EXPORTSPEC
#else
  #define COMPUTEBRIDGEPHYSICS_PUBLIC_CPP GUCEF_HIDDEN
#endif /* COMPUTEBRIDGEPHYSICS_PUBLIC_CPP_CODE ? */

#undef COMPUTEBRIDGEPHYSICS_PUBLIC_C
#ifdef COMPUTEBRIDGEPHYSICS_PUBLIC_C_CODE
  #define COMPUTEBRIDGEPHYSICS_PUBLIC_C COMPUTEBRIDGEPHYSICS_EXPORTSPEC
#else
  #define COMPUTEBRIDGEPHYSICS_PUBLIC_C GUCEF_HIDDEN
#endif /* COMPUTEBRIDGEPHYSICS_PUBLIC_C_CODE ? */

#endif /* GUCEF_COMPUTEBRIDGEPHYSICS_MACROS_H ? */
