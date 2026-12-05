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

#ifndef GUCEF_CORE_TESTAPP_TESTZONEDCRONWORKSOURCE_H
#define GUCEF_CORE_TESTAPP_TESTZONEDCRONWORKSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The cron work source that reads its schedule in the wall time of a time zone (CZonedCronWorkSource): the weekdays across both changes of
 *  daylight saving time, local times that do not occur or occur twice, the kept state across a restart and the missed run policies, a zone or
 *  year the rules do not cover, replacing the schedule while it runs, the same result as the UTC cron schedule for UTC, and a scheduler run
 */
void
PerformZonedCronWorkSourceTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTZONEDCRONWORKSOURCE_H ? */
