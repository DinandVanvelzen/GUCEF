/*
 *  AssetWorkbenchStageOGRENEXT: the stage backend of the asset workbench for OgreNext, a GUCEF plugin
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_CONFIG_H
#include "AssetWorkbenchStageOGRENEXT_config.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_CONFIG_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#undef ASSETWORKBENCHSTAGEOGRENEXT_EXPORTSPEC
#ifdef ASSETWORKBENCHSTAGEOGRENEXT_BUILD_MODULE
  #define ASSETWORKBENCHSTAGEOGRENEXT_EXPORTSPEC GUCEF_EXPORT
#else
  #define ASSETWORKBENCHSTAGEOGRENEXT_EXPORTSPEC GUCEF_IMPORT
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_BUILD_MODULE ? */

#undef ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP
#ifdef ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP_CODE
  #define ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP ASSETWORKBENCHSTAGEOGRENEXT_EXPORTSPEC
#else
  #define ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP GUCEF_HIDDEN
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP_CODE ? */

#define ASSETWORKBENCHSTAGEOGRENEXT_PRIVATE_CPP GUCEF_HIDDEN

#undef ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_C
#ifdef ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_C_CODE
  #define ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_C ASSETWORKBENCHSTAGEOGRENEXT_EXPORTSPEC
#else
  #define ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_C GUCEF_HIDDEN
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_C_CODE ? */

#define ASSETWORKBENCHSTAGEOGRENEXT_PRIVATE_C GUCEF_HIDDEN

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */
