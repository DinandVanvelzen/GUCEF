/*
 *  assetcookerOGRE: The macros of the cook steps that the cookers of both Ogre lines compile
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

#ifndef GUCEF_ASSETCOOKER_OGRE_OGRELINE_H
#define GUCEF_ASSETCOOKER_OGRE_OGRELINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#include "pluginglueOGRE_ogreline.h"
#define GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_OGRELINE_H ? */

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
  #include "assetcookerOGRENEXT_macros.h"
  #define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
  #endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */
#else
  #ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
  #include "assetcookerOGRE_macros.h"
  #define GUCEF_ASSETCOOKER_OGRE_MACROS_H
  #endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The macros of the sources that the cookers of both Ogre lines compile from this folder. Each cooker has its own copy of these classes in the
 *  namespace of its line, GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE, as the support libraries do.
 *
 *      GUCEF_ASSETCOOKER_OGRELINE_EXPORT_CPP       the export macro of the classes
 *      GUCEF_ASSETCOOKER_OGRELINE_TARGET_NAME      the name of the target in the report of a cook
 */
#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #define GUCEF_ASSETCOOKER_OGRELINE_EXPORT_CPP   GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP
  #define GUCEF_ASSETCOOKER_OGRELINE_TARGET_NAME  "ogrenext"
#else
  #define GUCEF_ASSETCOOKER_OGRELINE_EXPORT_CPP   GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP
  #define GUCEF_ASSETCOOKER_OGRELINE_TARGET_NAME  "ogre"
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_OGRELINE_H ? */
