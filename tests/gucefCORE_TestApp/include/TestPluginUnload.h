/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */


#ifndef GUCEF_CORE_TESTAPP_TESTPLUGINUNLOAD_H
#define GUCEF_CORE_TESTAPP_TESTPLUGINUNLOAD_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests unloading and loading again of plugins through the plugin control, also of plugins that misbehave
 */
void
PerformPluginUnloadTests( void );

/*-------------------------------------------------------------------------*/

/** The command line argument that runs the test application as one case of a process of its own, followed by the name of the case */
#define GUCEF_CORE_TESTAPP_PLUGIN_PROCESS_CASE_ARG "--pluginprocesscase"

/**
 *  Runs a case that needs a process of its own: "shutdown" (the application stops while a codec of a plugin is in use),
 *  "unload" (the group of a codec plugin in use is unloaded) or "probe" (modules loaded with and without a plugin type)
 *
 *  @return the exit code of the process, 0 when the case behaved
 */
int
RunPluginProcessCase( const char* caseName );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTPLUGINUNLOAD_H ? */
