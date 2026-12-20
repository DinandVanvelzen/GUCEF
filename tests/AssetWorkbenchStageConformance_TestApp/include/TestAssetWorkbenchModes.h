/*
 *  AssetWorkbenchStageConformance_TestApp: tests that the stages of the asset workbench behave the same on every engine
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

#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHMODES_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHMODES_H

/**
 *  The modes of the workbench: the asset context (veto, dirty documents, recent assets),
 *  the toggle sets of the shared 3D view, the re-parenting of the 3D view and the hidden workspaces (input, drawing), the cost
 *  of a switch, and the Asset Catalog (grid, viewer, handoffs to the other modes, Reveal, its own camera, the context
 *  menu of the browser). GUCEF_TEST_ONLY_MODES=1 runs only this suite.
 */
void PerformAssetWorkbenchModeTests( void );

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHMODES_H ? */
