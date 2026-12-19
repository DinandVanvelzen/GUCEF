/*
 *  guidriverImGuiOgreNext: gucefGUI driver drawing Dear ImGui through OgreNext, over the 3D scene of an OgreNext window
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

#ifndef GUIDRIVERIMGUIOGRENEXT_MACROS_H
#define GUIDRIVERIMGUIOGRENEXT_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

#ifndef GUIDRIVERIMGUIOGRENEXT_CONFIG_H
#include "guidriverImGuiOgreNext_config.h"
#define GUIDRIVERIMGUIOGRENEXT_CONFIG_H
#endif /* GUIDRIVERIMGUIOGRENEXT_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#undef GUIDRIVERIMGUIOGRENEXT_EXPORTSPEC
#ifdef GUIDRIVERIMGUIOGRENEXT_BUILD_MODULE
  #define GUIDRIVERIMGUIOGRENEXT_EXPORTSPEC GUCEF_EXPORT
#else
  #define GUIDRIVERIMGUIOGRENEXT_EXPORTSPEC GUCEF_IMPORT
#endif /* GUIDRIVERIMGUIOGRENEXT_BUILD_MODULE ? */

#undef GUIDRIVERIMGUIOGRENEXT_PUBLIC_CPP
#ifdef GUIDRIVERIMGUIOGRENEXT_PUBLIC_CPP_CODE
  #define GUIDRIVERIMGUIOGRENEXT_PUBLIC_CPP GUIDRIVERIMGUIOGRENEXT_EXPORTSPEC
#else
  #define GUIDRIVERIMGUIOGRENEXT_PUBLIC_CPP GUCEF_HIDDEN
#endif /* GUIDRIVERIMGUIOGRENEXT_PUBLIC_CPP_CODE ? */

#define GUIDRIVERIMGUIOGRENEXT_PRIVATE_CPP GUCEF_HIDDEN

#undef GUIDRIVERIMGUIOGRENEXT_PUBLIC_C
#ifdef GUIDRIVERIMGUIOGRENEXT_PUBLIC_C_CODE
  #define GUIDRIVERIMGUIOGRENEXT_PUBLIC_C GUIDRIVERIMGUIOGRENEXT_EXPORTSPEC
#else
  #define GUIDRIVERIMGUIOGRENEXT_PUBLIC_C GUCEF_HIDDEN
#endif /* GUIDRIVERIMGUIOGRENEXT_PUBLIC_C_CODE ? */

#define GUIDRIVERIMGUIOGRENEXT_PRIVATE_C GUCEF_HIDDEN

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVERIMGUIOGRENEXT_MACROS_H ? */
