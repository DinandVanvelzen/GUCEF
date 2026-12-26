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

#ifndef GUCEF_COMCORE_TESTAPP_TESTIPADDRESSFAMILIES_H
#define GUCEF_COMCORE_TESTAPP_TESTIPADDRESSFAMILIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** First argument of the process the fallback case starts: the second one is the file the outcome goes into */
#define GUCEF_COMCORE_TESTAPP_WITHOUT_IPV6_ARG  "--without-ipv6"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  CIPAddress (text, normal form, order, hash) and the UDP and TCP sockets with it: IPv6, both families on one socket,
 *  a socket per family on one port, and what happens on a system without IPv6
 */
void PerformIPAddressFamiliesTests( void );

/*-------------------------------------------------------------------------*/

/** What the process of the fallback case runs. @return 0 when all went well, also written to the file */
int RunSocketsWithoutIPv6( const char* resultFile );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMCORE_TESTAPP_TESTIPADDRESSFAMILIES_H ? */
