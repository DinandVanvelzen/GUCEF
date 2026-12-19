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

#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHTARGETS_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHTARGETS_H

/**
 *  The cases of the cook targets that need no window and no engine, on two recording backends (CTestStageBackend) that stand for
 *  the targets ogre and ogrenext: the choice of the cook target of the main window (command line, settings, the fallbacks and
 *  their notes), the lookup of the backend of a window, the settings member startCookTarget and --cook-target
 */
void PerformAssetWorkbenchTargetTests( void );

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTASSETWORKBENCHTARGETS_H ? */
