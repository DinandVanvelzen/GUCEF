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

#ifndef GUCEF_CORE_TESTAPP_TESTJOBREQUESTWORKSOURCE_H
#define GUCEF_CORE_TESTAPP_TESTJOBREQUESTWORKSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The keyed request source of the job scheduler (CJobRequestWorkSource): coalescing, a request while the key runs, persistence round
 *  trip, crash recovery, retry with backoff, lane limits, no busy idle loop, bounded memory, follow-ups, outcomes and the custom actions
 */
void
PerformJobRequestWorkSourceTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTJOBREQUESTWORKSOURCE_H ? */
