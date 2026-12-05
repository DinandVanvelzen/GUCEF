/*
 *  AssetStoreConverterHook_TestApp: Test application for the converter hook of the primary asset store (AssetStoreConverterHook)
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

#ifndef TESTHOOKRIGEDITREALDATA_H
#define TESTHOOKRIGEDITREALDATA_H

/**
 *  Opt-in: a rig edit (a two-bone chain) applied to a real glTF model through the real glTF importer, the rig edit
 *  post-processor and the real Ogre cooker. Runs only when the environment variable GUCEF_TEST_RIGEDIT_GLTF names a
 *  .glb or .gltf file on the disk (it is copied, never changed); GUCEF_TEST_RIGEDIT_WORKDIR names the folder the run
 *  works in (default: a folder of the temporary directory) and GUCEF_TEST_RIGEDIT_ATTACH the bone the chain hangs from
 *  (default: the last joint of the first skin; a model without a skin gets a root bone first). Without the variable no
 *  test case is registered.
 */
void PerformHookRigEditRealDataTests( void );

#endif /* TESTHOOKRIGEDITREALDATA_H ? */
