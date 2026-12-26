/*
 *  scenebridgeOGRENEXT: GUCEF scene bridge plugin for OgreNext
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

#ifndef GUCEF_SCENEBRIDGEOGRENEXT_MACROS_H
#define GUCEF_SCENEBRIDGEOGRENEXT_MACROS_H

#ifndef GUCEF_SCENE_MACROS_H
#include "gucefSCENE_macros.h"
#define GUCEF_SCENE_MACROS_H
#endif /* GUCEF_SCENE_MACROS_H ? */

#ifndef GUCEF_SCENEBRIDGEOGRENEXT_CONFIG_H
#include "scenebridgeOGRENEXT_config.h"
#define GUCEF_SCENEBRIDGEOGRENEXT_CONFIG_H
#endif /* GUCEF_SCENEBRIDGEOGRENEXT_CONFIG_H ? */

#undef SCENEBRIDGEOGRENEXT_EXPORTSPEC
#ifdef SCENEBRIDGEOGRENEXT_BUILD_MODULE
  #define SCENEBRIDGEOGRENEXT_EXPORTSPEC GUCEF_EXPORT
#else
  #define SCENEBRIDGEOGRENEXT_EXPORTSPEC GUCEF_IMPORT
#endif /* SCENEBRIDGEOGRENEXT_BUILD_MODULE ? */

#undef SCENEBRIDGEOGRENEXT_PUBLIC_CPP
#ifdef SCENEBRIDGEOGRENEXT_PUBLIC_CPP_CODE
  #define SCENEBRIDGEOGRENEXT_PUBLIC_CPP SCENEBRIDGEOGRENEXT_EXPORTSPEC
#else
  #define SCENEBRIDGEOGRENEXT_PUBLIC_CPP GUCEF_HIDDEN
#endif /* SCENEBRIDGEOGRENEXT_PUBLIC_CPP_CODE ? */

#endif /* GUCEF_SCENEBRIDGEOGRENEXT_MACROS_H ? */
