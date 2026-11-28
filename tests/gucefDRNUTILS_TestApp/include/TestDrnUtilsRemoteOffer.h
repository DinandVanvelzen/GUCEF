/*
 *  gucefDRNUTILS_TestApp: GUCEF test application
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

#ifndef GUCEF_TESTDRNUTILSREMOTEOFFER_H
#define GUCEF_TESTDRNUTILSREMOTEOFFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The services a client offers on its connection and the host calling them back over the session the client opened:
 *  offered in the HELLO, kept over a resume, offered again by a new RPC session, taken away on request and at
 *  destruction; the host's RPC host events; the roles of the device for the host's own services
 */
void PerformDrnUtilsRemoteOfferTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_TESTDRNUTILSREMOTEOFFER_H ? */
