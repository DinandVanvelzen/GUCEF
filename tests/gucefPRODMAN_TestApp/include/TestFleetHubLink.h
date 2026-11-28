/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_PRODMAN_TESTAPP_TESTFLEETHUBLINK_H
#define GUCEF_PRODMAN_TESTAPP_TESTFLEETHUBLINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the link of a node to a fleet hub (CFleetHubLink) and the hub side on a remote service host
 *  (CFleetHubServiceHost): pairing, the session over loopback tcp with the pinned key, announce, a pushed order carried
 *  out, reconnects, a hub that is away, refuses the device or has no fleet support, and the settings of the section Hub
 */
void
PerformFleetHubLinkTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_TESTAPP_TESTFLEETHUBLINK_H ? */
