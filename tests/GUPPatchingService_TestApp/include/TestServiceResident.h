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

#ifndef GUPPATCHINGSERVICE_TESTAPP_TESTSERVICERESIDENT_H
#define GUPPATCHINGSERVICE_TESTAPP_TESTSERVICERESIDENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the resident service, run as a child process: it updates by itself at its start and when a newer release is published, answers its health endpoints, and stops in order on the termination signal
 */
void
PerformServiceResidentTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUPPATCHINGSERVICE_TESTAPP_TESTSERVICERESIDENT_H ? */
