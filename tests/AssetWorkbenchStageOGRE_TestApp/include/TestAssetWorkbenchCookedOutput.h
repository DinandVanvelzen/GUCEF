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

#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTCOOKEDOUTPUT_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTCOOKEDOUTPUT_H

/** The cooked Ogre output (gucef-ogre3d) of a model, scene or pack: finding it, current and stale, the setting, and the shell showing it instead of the quick look */
void PerformAssetWorkbenchCookedOutputTests( void );

/** The members of a zip file of a pack: after every other suite, because the zip plugin that it loads takes over the zip type of the process */
void PerformAssetWorkbenchMemberOutputTests( void );

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTCOOKEDOUTPUT_H ? */
