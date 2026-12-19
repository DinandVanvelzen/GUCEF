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

#ifndef TESTHOOKTARGETS_H
#define TESTHOOKTARGETS_H

/**
 *  The list of cook targets of the hook settings: a run with the real Ogre cooker and a second cooker of the tests fills the
 *  cooked area of each target of the request, with one report and one cache entry for both; a run of one target keeps the
 *  files of the other; a listed target without a cooker is reported and the other target is cooked
 */
void PerformHookCookTargetTests( void );

#endif /* TESTHOOKTARGETS_H ? */
