/*
 *  gucefLabLink_TestApp: tests of gucefLabLink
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

#ifndef GUCEF_LABLINK_TESTAPP_TESTLABLINKFLEET_H
#define GUCEF_LABLINK_TESTAPP_TESTLABLINKFLEET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests of the patch endpoint of the hub (force push to the fleet): the share of the release repository, the
 *  requests of the command line, the order documents, and in this process over loopback a cluster role with the
 *  patch endpoint and a node of gucefPRODMAN (CFleetHubLink over an update coordinator) that pairs through the
 *  command line, reads a signed release from the share of the hub through vfspluginDRN and vfspluginPATCHER, takes
 *  a pushed order, and is seen in the node list; orders through a restart of the hub, halt, resume and cancel, a
 *  target that refuses, a revoked node, a wrong code and a wrong key. Skipped without codecspluginMONOCYPHER or
 *  dstorepluginJSONPARSER. Set GUCEF_LABLINK_TEST_ONLY=fleet to run only these.
 */
void
PerformLabLinkFleetTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LABLINK_TESTAPP_TESTLABLINKFLEET_H ? */
