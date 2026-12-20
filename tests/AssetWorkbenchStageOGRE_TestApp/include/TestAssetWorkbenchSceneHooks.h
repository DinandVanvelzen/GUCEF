/*
 *  AssetWorkbenchStageOGRE_TestApp: The hooks that run when the scene view loads a cooked scene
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

#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTSCENEHOOKS_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTSCENEHOOKS_H

/**
 *  The hooks of CSceneLoaderHooks through CSceneView: the text and path rules (no window needed), and synthetic cooked scenes with
 *  parameter collections, wind, light profiles, instance expansion, level sequences, the mesh terrain path, grass and runtime virtual
 *  textures (need a window)
 */
void PerformAssetWorkbenchSceneHooksTests( void );

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTSCENEHOOKS_H ? */
