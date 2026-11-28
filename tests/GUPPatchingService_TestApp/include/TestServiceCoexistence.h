/*
 *  GUPPatchingService_TestApp: Application for testing GUPPatchingService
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

#ifndef GUPPATCHINGSERVICE_TESTAPP_TESTSERVICECOEXISTENCE_H
#define GUPPATCHINGSERVICE_TESTAPP_TESTSERVICECOEXISTENCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the tool beside the install scripts of the packages (the real functions of host-node/update-coexistence.sh):
 *  an install of a package is adopted by the first update, a package upgrade behind the back of the tool is taken as
 *  the new baseline, the update lock keeps the two apart in both directions, and the self update of the tool: the
 *  resident service hands its apply to a helper (the verb apply-self-update, started by a stand-in of systemd-run),
 *  which switches the release and rolls back when the new service is not healthy
 */
void
PerformServiceCoexistenceTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUPPATCHINGSERVICE_TESTAPP_TESTSERVICECOEXISTENCE_H ? */
