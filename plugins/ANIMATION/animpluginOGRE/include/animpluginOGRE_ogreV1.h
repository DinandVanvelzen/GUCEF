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

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREV1_H
#define GUCEF_ANIMPLUGIN_OGRE_OGREV1_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H
#include "animpluginOGRE_ogreline.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGRELINE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H
#include "pluginglueOGRECOMMON_OgreV1Names.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H ? */

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #include "OgreVector3.h"
#else
  #include "OgreVector.h"
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */
#include "OgreQuaternion.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE {

/** The skeleton and animation classes of the Ogre 1.x API under the names that both lines share */
namespace OgreV1Names = PLUGINGLUE::GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE;

}  /* namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREV1_H ? */
