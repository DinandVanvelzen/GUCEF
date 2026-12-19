/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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

#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHSTAGESEAM_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHSTAGESEAM_H

/**
 *  The tests that need no window and no render system: the registry of the stage backends (one backend per cook target, the
 *  events, the module global), the value classes of the stage interfaces (copy and compare), the resource locations and the image
 *  decoders that the neutral code takes from a backend
 */
void PerformAssetWorkbenchStageSeamTests( void );

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHSTAGESEAM_H ? */
