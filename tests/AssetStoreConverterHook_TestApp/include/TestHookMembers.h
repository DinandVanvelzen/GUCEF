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

#ifndef TESTHOOKMEMBERS_H
#define TESTHOOKMEMBERS_H

/**
 *  The assets inside archive files of a pack folder, converted and cooked by the real pipeline through the jobs of the local
 *  asset store service on a pack the storage scan adopted: a member, a member of a zip in a zip, the whole pack, a cook of one
 *  member, and requests that name what is not there
 */
void PerformHookArchiveMemberTests( void );

/**
 *  The cache of a stored pack after regenerations, which write into a staging folder that is put in place afterwards: the
 *  next plain conversion keeps every asset that did not change, with and without rig edits and cooked files, and still sees
 *  the changes that were made
 */
void PerformHookRegenerationCacheTests( void );

#endif /* TESTHOOKMEMBERS_H ? */
