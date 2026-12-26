/*
 *  gucefCOMCORE_TestApp: GUCEF test application for the COMCORE module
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

#ifndef GUCEF_COMCORE_TESTAPP_TESTUDPBATCHES_H
#define GUCEF_COMCORE_TESTAPP_TESTUDPBATCHES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  First argument of the process which checks the sockets in a network of its own, the second one is the file the
 *  outcome goes into
 */
#define GUCEF_COMCORE_TESTAPP_OWN_NETWORK_ARG  "--udp-own-network"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  CUDPSocket with many datagrams per call, "do not fragment" and the sizes of the socket buffers
 */
void PerformUdpBatchesTests( void );

/*-------------------------------------------------------------------------*/

/** What the process with a network of its own runs. @return 0 when all went well */
int RunUdpSocketsInOwnNetwork( const char* resultFile );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMCORE_TESTAPP_TESTUDPBATCHES_H ? */
