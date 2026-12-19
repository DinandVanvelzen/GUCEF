/*
 *  AssetWorkbenchStageConformance_TestApp: Test application for what every stage backend of the asset workbench has to do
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


#ifndef ASSETWORKBENCHSTAGECONFORMANCE_TESTAPP_TESTCONFORMANCE_H
#define ASSETWORKBENCHSTAGECONFORMANCE_TESTAPP_TESTCONFORMANCE_H

/**
 *  The conformance suite: what every stage backend does through the interfaces of the library, run for the cook target that
 *  SetTestTarget() made current, with the target in the name of every case. The expectations that differ between the lines are in
 *  CStageConformanceExpectations
 */
void PerformAssetWorkbenchConformanceTests( void );

/**
 *  The cases that need the backends of all loaded cook targets in one process: the registry holds one backend per target, every
 *  backend has its own window backend and GUI driver, and a second backend for a target is refused. Run once, after the suites of
 *  the targets
 */
void PerformAssetWorkbenchCrossTargetTests( void );

#endif /* ASSETWORKBENCHSTAGECONFORMANCE_TESTAPP_TESTCONFORMANCE_H ? */
