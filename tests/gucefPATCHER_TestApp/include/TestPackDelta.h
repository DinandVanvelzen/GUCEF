/*
 *  gucefPATCHER_TestApp: Test application for the gucefPATCHER module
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

#ifndef GUCEF_PATCHER_TESTAPP_TESTPACKDELTA_H
#define GUCEF_PATCHER_TESTAPP_TESTPACKDELTA_H

/**
 *  Tests the delivery of packs by deltas with a strategy that has no pack format: the data model of the packs of a
 *  manifest, the planner decision, the registry and the settings, the publisher with its window and its limits, the
 *  repository checks, and the update engine with its fallback to the base
 */
void
PerformPackDeltaTests( void );

#endif /* GUCEF_PATCHER_TESTAPP_TESTPACKDELTA_H ? */
