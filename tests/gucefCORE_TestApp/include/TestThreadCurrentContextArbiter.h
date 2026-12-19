/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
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

#ifndef GUCEF_CORE_TESTAPP_TESTTHREADCURRENTCONTEXTARBITER_H
#define GUCEF_CORE_TESTAPP_TESTTHREADCURRENTCONTEXTARBITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests CORE::CThreadCurrentContextArbiter with recording owners: the release of the active owner comes before
 *  the restore of the next one, no call is made when the owner is active already, the active owner is kept per
 *  thread (two task manager threads), unregistering the active owner releases it, null and unregistered owners
 *  are refused, and an activation allocates nothing once its thread has been seen
 */
void
PerformThreadCurrentContextArbiterTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTTHREADCURRENTCONTEXTARBITER_H ? */
