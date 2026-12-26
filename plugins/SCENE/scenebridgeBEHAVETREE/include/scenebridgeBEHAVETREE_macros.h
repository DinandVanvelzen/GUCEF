/*
 *  scenebridgeBEHAVETREE: GUCEF scene bridge plugin for gucefBEHAVETREE & gucefGEOMETRY pathfinding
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

#ifndef GUCEF_SCENEBRIDGEBEHAVETREE_MACROS_H
#define GUCEF_SCENEBRIDGEBEHAVETREE_MACROS_H

#ifndef GUCEF_SCENE_MACROS_H
#include "gucefSCENE_macros.h"
#define GUCEF_SCENE_MACROS_H
#endif /* GUCEF_SCENE_MACROS_H ? */

#ifndef GUCEF_SCENEBRIDGEBEHAVETREE_CONFIG_H
#include "scenebridgeBEHAVETREE_config.h"
#define GUCEF_SCENEBRIDGEBEHAVETREE_CONFIG_H
#endif /* GUCEF_SCENEBRIDGEBEHAVETREE_CONFIG_H ? */

#undef SCENEBRIDGEBEHAVETREE_EXPORTSPEC
#ifdef SCENEBRIDGEBEHAVETREE_BUILD_MODULE
  #define SCENEBRIDGEBEHAVETREE_EXPORTSPEC GUCEF_EXPORT
#else
  #define SCENEBRIDGEBEHAVETREE_EXPORTSPEC GUCEF_IMPORT
#endif /* SCENEBRIDGEBEHAVETREE_BUILD_MODULE ? */

#undef SCENEBRIDGEBEHAVETREE_PUBLIC_CPP
#ifdef SCENEBRIDGEBEHAVETREE_PUBLIC_CPP_CODE
  #define SCENEBRIDGEBEHAVETREE_PUBLIC_CPP SCENEBRIDGEBEHAVETREE_EXPORTSPEC
#else
  #define SCENEBRIDGEBEHAVETREE_PUBLIC_CPP GUCEF_HIDDEN
#endif /* SCENEBRIDGEBEHAVETREE_PUBLIC_CPP_CODE ? */

#endif /* GUCEF_SCENEBRIDGEBEHAVETREE_MACROS_H ? */
