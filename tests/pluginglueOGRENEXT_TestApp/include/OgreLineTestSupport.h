/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_OGRELINETESTSUPPORT_H
#define GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_OGRELINETESTSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreArchiveManager.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The namespace of the Perform...Tests functions of the test sources that both test applications compile, so
 *  an executable that links the sources of both lines has no clashing names
 */
#define GUCEF_OGRELINE_TEST_NAMESPACE  OgreLineTestOgreNext

/** The suite name of the tests of the plugin that registers the archive factories that read through the VFS */
#define GUCEF_OGRELINE_TEST_VFS_PLUGIN_NAME  "OgreNextPlugin_GucefVFS"

/** The suite name of the tests of the glue module of the line */
#define GUCEF_OGRELINE_TEST_GLUE_NAME  "pluginglueOGRENEXT"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF_OGRELINE_TEST_NAMESPACE {

/** The functions of the shared test sources that differ between the lines */
namespace OgreLineTestSupport {

/** True when the archive manager of the line has a factory for the archive type */
inline bool
IsArchiveTypeRegistered( const GUCEF::CORE::CString& archiveType )
{GUCEF_TRACE;

    return Ogre::ArchiveManager::getSingleton().hasArchiveFactory( archiveType.C_String() );
}

/**
 *  Loads the support library of the line and, through the bootstrap configuration, the plugin of the archive factories
 *  that read through the VFS: the systems the shared test sources run in. False when they did not load
 */
bool
LoadSharedTestPlugins( void );

/** Unloads what LoadSharedTestPlugins loaded, with the support library */
void
UnloadSharedTestPlugins( void );

} // namespace OgreLineTestSupport

} // namespace GUCEF_OGRELINE_TEST_NAMESPACE

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_OGRELINETESTSUPPORT_H ? */
