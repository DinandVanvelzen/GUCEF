/*
 *  GUPPatchingService_TestApp: Application for testing GUPPatchingService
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

#ifndef GUPPATCHINGSERVICE_TESTAPP_TESTSERVICEHUB_H
#define GUPPATCHINGSERVICE_TESTAPP_TESTSERVICEHUB_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the tool with a fleet hub, end to end: the hub runs in the test process (a remote service host with pairing and
 *  the fleet served on it, on a loopback port), the tool runs as a child process: pair, the resident service linked to the
 *  hub, force pushed orders carried out or refused, a wrong digest, a restart of the hub in the middle of an order, a
 *  revoked device, and a tool that keeps updating by its own policy while the hub is away or the node is not paired
 */
void
PerformServiceHubTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUPPATCHINGSERVICE_TESTAPP_TESTSERVICEHUB_H ? */
