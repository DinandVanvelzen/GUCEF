/*
 *  gucefPRODMAN_TestApp: Test application for the gucefPRODMAN module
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

#ifndef GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETPACKDELTAS_H
#define GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETPACKDELTAS_H

/**
 *  Tests the policy of the update target for packs that are delivered by deltas: the settings and their refusals, the strategies
 *  that a coordinator hands to its targets, what the status and the job end of a target report, and the base as the fallback
 */
void
PerformUpdateTargetPackDeltaTests( void );

#endif /* GUCEF_PRODMAN_TESTAPP_TESTUPDATETARGETPACKDELTAS_H ? */
