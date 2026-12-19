/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#define GUCEF_PLUGINGLUE_OGRE_OGRELINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#include "pluginglueOGRECOMMON_macros.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H ? */

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
  #include "pluginglueOGRENEXT_macros.h"
  #define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
  #endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */
#else
  #ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
  #include "pluginglueOGRE_macros.h"
  #define GUCEF_PLUGINGLUE_OGRE_MACROS_H
  #endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The export macro of the sources that the support libraries of both Ogre lines compile from this folder. Each
 *  support library exports its own copy of these classes under the namespace of its line,
 *  GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE, with the build symbol of its own module.
 *
 *      GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP        the export macro of the classes
 *      GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME    the namespace of the line as a string literal, for the names of events
 *                                                  and class types, which are unique in the process
 */
#undef GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP
#undef GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME
#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #define GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP      GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP
  #define GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME  "OGRENEXT"
#else
  #define GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP      GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP
  #define GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME  "OGRE"
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_OGRELINE_H ? */
