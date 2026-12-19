/*
 *  guidriverRmlUIOgreNext: gucefGUI driver drawing RmlUi through OgreNext, over the 3D scene of an OgreNext window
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

#ifndef GUIDRIVERRMLUIOGRENEXT_MACROS_H
#define GUIDRIVERRMLUIOGRENEXT_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

#ifndef GUIDRIVERRMLUIOGRENEXT_CONFIG_H
#include "guidriverRmlUIOgreNext_config.h"
#define GUIDRIVERRMLUIOGRENEXT_CONFIG_H
#endif /* GUIDRIVERRMLUIOGRENEXT_CONFIG_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#undef GUIDRIVERRMLUIOGRENEXT_EXPORTSPEC
#ifdef GUIDRIVERRMLUIOGRENEXT_BUILD_MODULE
  #define GUIDRIVERRMLUIOGRENEXT_EXPORTSPEC GUCEF_EXPORT
#else
  #define GUIDRIVERRMLUIOGRENEXT_EXPORTSPEC GUCEF_IMPORT
#endif /* GUIDRIVERRMLUIOGRENEXT_BUILD_MODULE ? */

#undef GUIDRIVERRMLUIOGRENEXT_PUBLIC_CPP
#ifdef GUIDRIVERRMLUIOGRENEXT_PUBLIC_CPP_CODE
  #define GUIDRIVERRMLUIOGRENEXT_PUBLIC_CPP GUIDRIVERRMLUIOGRENEXT_EXPORTSPEC
#else
  #define GUIDRIVERRMLUIOGRENEXT_PUBLIC_CPP GUCEF_HIDDEN
#endif /* GUIDRIVERRMLUIOGRENEXT_PUBLIC_CPP_CODE ? */

#define GUIDRIVERRMLUIOGRENEXT_PRIVATE_CPP GUCEF_HIDDEN

#undef GUIDRIVERRMLUIOGRENEXT_PUBLIC_C
#ifdef GUIDRIVERRMLUIOGRENEXT_PUBLIC_C_CODE
  #define GUIDRIVERRMLUIOGRENEXT_PUBLIC_C GUIDRIVERRMLUIOGRENEXT_EXPORTSPEC
#else
  #define GUIDRIVERRMLUIOGRENEXT_PUBLIC_C GUCEF_HIDDEN
#endif /* GUIDRIVERRMLUIOGRENEXT_PUBLIC_C_CODE ? */

#define GUIDRIVERRMLUIOGRENEXT_PRIVATE_C GUCEF_HIDDEN

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVERRMLUIOGRENEXT_MACROS_H ? */
