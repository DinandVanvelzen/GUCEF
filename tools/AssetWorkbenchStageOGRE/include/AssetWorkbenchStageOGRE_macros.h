/*
 *  AssetWorkbenchStageOGRE: the stage backend of the asset workbench for Ogre 1.x, a GUCEF plugin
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

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_CONFIG_H
#include "AssetWorkbenchStageOGRE_config.h"
#define ASSETWORKBENCHSTAGEOGRE_CONFIG_H
#endif /* ASSETWORKBENCHSTAGEOGRE_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#undef ASSETWORKBENCHSTAGEOGRE_EXPORTSPEC
#ifdef ASSETWORKBENCHSTAGEOGRE_BUILD_MODULE
  #define ASSETWORKBENCHSTAGEOGRE_EXPORTSPEC GUCEF_EXPORT
#else
  #define ASSETWORKBENCHSTAGEOGRE_EXPORTSPEC GUCEF_IMPORT
#endif /* ASSETWORKBENCHSTAGEOGRE_BUILD_MODULE ? */

#undef ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP
#ifdef ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP_CODE
  #define ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP ASSETWORKBENCHSTAGEOGRE_EXPORTSPEC
#else
  #define ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP GUCEF_HIDDEN
#endif /* ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP_CODE ? */

#define ASSETWORKBENCHSTAGEOGRE_PRIVATE_CPP GUCEF_HIDDEN

#undef ASSETWORKBENCHSTAGEOGRE_PUBLIC_C
#ifdef ASSETWORKBENCHSTAGEOGRE_PUBLIC_C_CODE
  #define ASSETWORKBENCHSTAGEOGRE_PUBLIC_C ASSETWORKBENCHSTAGEOGRE_EXPORTSPEC
#else
  #define ASSETWORKBENCHSTAGEOGRE_PUBLIC_C GUCEF_HIDDEN
#endif /* ASSETWORKBENCHSTAGEOGRE_PUBLIC_C_CODE ? */

#define ASSETWORKBENCHSTAGEOGRE_PRIVATE_C GUCEF_HIDDEN

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */
