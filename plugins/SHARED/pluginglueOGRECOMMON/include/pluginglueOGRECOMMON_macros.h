/*
 *  pluginglueOGRECOMMON: Header only adapters between GUCEF and the Ogre 1.x and Ogre-Next APIs, compiled into the plugins that use them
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

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#define GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #ifndef __OgrePrerequisites_H__
  #include "OgrePrerequisites.h"
  #define __OgrePrerequisites_H__
  #endif /* __OgrePrerequisites_H__ ? */
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      GENERAL MACROS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The line of Ogre that the including module is compiled against: 1 for Ogre-Next, 0 for Ogre 1.x. The module that
 *  includes these headers names its line through the include directories it depends on; this header does not name one.
 *  A module can define the macro before including the headers to select the line itself. Ogre-Next defines
 *  OGRE_NEXT_VERSION in OgrePrerequisites.h, Ogre 1.x does not.
 */
#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #if defined( OGRE_NEXT_VERSION )
    #define GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT  1
  #else
    #define GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT  0
  #endif
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/**
 *  The methods of the Ogre archive interface are const in the Ogre 1.x line and not const in Ogre-Next. The archive
 *  classes of this module are written once and take their constness from this macro, which a module can define
 *  before including the headers to override the choice of the line.
 */
#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_ARCHIVE_CONST
  #if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
    #define GUCEF_PLUGINGLUE_OGRECOMMON_ARCHIVE_CONST
  #else
    #define GUCEF_PLUGINGLUE_OGRECOMMON_ARCHIVE_CONST const
  #endif
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_ARCHIVE_CONST ? */

/**
 *  The type of the archive pointer of Ogre::FileInfo: pointer to const in the Ogre 1.x line and pointer to non-const in
 *  Ogre-Next, where the archive methods that fill the listing are not const.
 */
#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_FILEINFO_ARCHIVE_PTR
  #if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
    #define GUCEF_PLUGINGLUE_OGRECOMMON_FILEINFO_ARCHIVE_PTR  Ogre::Archive*
  #else
    #define GUCEF_PLUGINGLUE_OGRECOMMON_FILEINFO_ARCHIVE_PTR  const Ogre::Archive*
  #endif
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_FILEINFO_ARCHIVE_PTR ? */

/**
 *  The names that depend on the line. The classes of this module are compiled into a module of each line, and the
 *  two lines can be loaded in one process: a class of the same name with members of the types of the other line
 *  must not exist in both modules, so the GUCEF namespaces carry the line.
 *
 *      GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE       the namespace of the classes of this module within GUCEF::PLUGINGLUE
 *      GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE  the namespace of the plugin glue of the line within GUCEF::PLUGINGLUE
 *      GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAME       the name of the line as a string literal, for messages
 */
#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE
  #if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
    #define GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE  OGRENEXTCOMMON
  #else
    #define GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE  OGRECOMMON
  #endif
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE
  #if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
    #define GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE  OGRENEXT
  #else
    #define GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE  OGRE
  #endif
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAME
  #if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
    #define GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAME  "OgreNext"
  #else
    #define GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAME  "Ogre"
  #endif
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAME ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H ? */
