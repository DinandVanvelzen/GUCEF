/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_PRODMAN_TESTAPP_TESTSTEAMSTOREPLUGIN_H
#define GUCEF_PRODMAN_TESTAPP_TESTSTEAMSTOREPLUGIN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the store integration of Steam (prodmanpluginSTEAM) over a made up Steam installation on the real file system: detection,
 *  the components Steam owns, a store-managed install in which nothing of Steam is written, the launch plans, the Steam only
 *  purchase filter, and the registration in the registry when the plugin loads and unloads
 */
void
PerformSteamStorePluginTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_TESTAPP_TESTSTEAMSTOREPLUGIN_H ? */
