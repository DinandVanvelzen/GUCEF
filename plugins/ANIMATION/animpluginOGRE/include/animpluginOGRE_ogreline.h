/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H
#define GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H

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
  #ifndef GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
  #include "animpluginOGRENEXT_macros.h"
  #define GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
  #endif /* GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H ? */
#else
  #ifndef GUCEF_ANIMPLUGIN_OGRE_MACROS_H
  #include "animpluginOGRE_macros.h"
  #define GUCEF_ANIMPLUGIN_OGRE_MACROS_H
  #endif /* GUCEF_ANIMPLUGIN_OGRE_MACROS_H ? */
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The names of the sources that the animation plugins of both Ogre lines compile from the folder of animpluginOGRE.
 *  Each plugin holds its own copy of these classes under the namespace of its line, so two plugins of different
 *  lines in one process never define the same class.
 *
 *      GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE             the namespace within GUCEF of the classes of the plugin
 *      GUCEF_ANIMPLUGINOGRE_LINE_EXPORT_CPP            the export macro of the classes of the plugin
 *      GUCEF_ANIMPLUGINOGRE_LINE_PLUGIN_NAME           the name of the plugin module, as a string literal for messages
 *      GUCEF_ANIMPLUGINOGRE_SKELETON_CODEC_TYPE_NAME   the type name of the skeleton codec in the codec registry of gucefANIMATION
 */
#undef GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE
#undef GUCEF_ANIMPLUGINOGRE_LINE_EXPORT_CPP
#undef GUCEF_ANIMPLUGINOGRE_LINE_PLUGIN_NAME
#undef GUCEF_ANIMPLUGINOGRE_SKELETON_CODEC_TYPE_NAME
#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #define GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE             ANIMPLUGINOGRENEXT
  #define GUCEF_ANIMPLUGINOGRE_LINE_EXPORT_CPP            GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP
  #define GUCEF_ANIMPLUGINOGRE_LINE_PLUGIN_NAME           "animpluginOGRENEXT"
  #define GUCEF_ANIMPLUGINOGRE_SKELETON_CODEC_TYPE_NAME   "ogrenext-skeleton"
#else
  #define GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE             ANIMPLUGINOGRE
  #define GUCEF_ANIMPLUGINOGRE_LINE_EXPORT_CPP            GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP
  #define GUCEF_ANIMPLUGINOGRE_LINE_PLUGIN_NAME           "animpluginOGRE"
  #define GUCEF_ANIMPLUGINOGRE_SKELETON_CODEC_TYPE_NAME   "ogre-skeleton"
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H ? */
