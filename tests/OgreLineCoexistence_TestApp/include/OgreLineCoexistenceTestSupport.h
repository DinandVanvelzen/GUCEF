/*
 *  OgreLineCoexistence_TestApp: Test application for Ogre 1.x and OgreNext in one process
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

#ifndef GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINECOEXISTENCETESTSUPPORT_H
#define GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINECOEXISTENCETESTSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The two engine lines that the test application loads at run time */
enum EOgreLine
{
    OGRELINE_OGRE1X       = 0 ,
    OGRELINE_OGRENEXT       = 1
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The name of the line as its log prefix and its configuration section spell it: "Ogre" or "OgreNext" */
GUCEF::CORE::CString
GetOgreLineName( EOgreLine line );

/** The name of the support library module of the line: "pluginglueOGRE" or "pluginglueOGRENEXT" */
GUCEF::CORE::CString
GetOgreLineSupportModuleName( EOgreLine line );

/** The type of the plugin manager that the support library of the line registers: "OgrePlugin" or "OgreNextPlugin" */
GUCEF::CORE::CString
GetOgreLinePluginType( EOgreLine line );

/**
 *  Adds the entry of a plugin module to a group of a bootstrap configuration, as the .ini of an application makes it.
 *  An empty plugin type leaves the type out, so the plugin control finds the plugin manager by trial
 */
void
AddBootstrapEntry( GUCEF::CORE::CDataNode& group             ,
                   const GUCEF::CORE::CString& pluginName    ,
                   const GUCEF::CORE::CString& pluginType    ,
                   bool loadFailAllowed                      );

/**
 *  Takes the entries of an unloaded plugin group out of the plugin control. With GUCEF_TEST_KEEP_PLUGIN_ENTRIES=1 they stay, so that
 *  the process ends with stale entries of plugins that are gone
 */
void
ClearPluginEntries( const GUCEF::CORE::CString& groupName );

/** Loads the support library of the line through a bootstrap configuration, which makes the Root of the line */
bool
LoadOgreLine( EOgreLine line );

/** Unloads the support library of the line, which destroys the Root of the line */
bool
UnloadOgreLine( EOgreLine line );

/** Loads the NULL render system plugin and the plugin of the VFS archive factories into the Root of OgreNext, which has to exist */
bool
LoadOgreNextNullPlugins( void );

/** Takes the plugins that LoadOgreNextNullPlugins loaded out of OgreNext again, which destroys the Root when it is initialised */
bool
UnloadOgreNextNullPlugins( void );

/** Why windows cannot be made here (no X server for tests on Linux, a skip request on Windows), empty when they can */
GUCEF::CORE::CString
GetNoWindowReason( void );

/** The name of the window backend of the platform that the windows of both lines are made on ("XWinGL" on Linux, "Win32" on Windows) */
GUCEF::CORE::CString
GetPlatformWindowBackendName( void );

/** The module name of the plugin that registers the window backend of the platform */
GUCEF::CORE::CString
GetPlatformWindowPluginName( void );

/** The module name of a library of the test application with the debug suffix of the build */
GUCEF::CORE::CString
GetBuildModuleName( const GUCEF::CORE::CString& moduleName );

/** Loads a module of the test application from the folder of the modules, NULL when it is not there */
void*
LoadTestModule( const GUCEF::CORE::CString& moduleName );

/** The folder that holds the modules of the test application */
GUCEF::CORE::CString
GetModuleFolder( void );

/** The number of external threads of the task manager that OgreNext started and the glue registered, by the prefix of their names */
GUCEF::UInt32
CountOgreNextThreads( void );

/** Waits until the number of OgreNext threads in the task manager is what is wanted, false when it is not reached */
bool
WaitForOgreNextThreads( GUCEF::UInt32 wanted );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRELINECOEXISTENCE_TESTAPP_OGRELINECOEXISTENCETESTSUPPORT_H ? */
