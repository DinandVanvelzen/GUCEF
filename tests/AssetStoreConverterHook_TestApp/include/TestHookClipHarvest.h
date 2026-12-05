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

#ifndef TESTHOOKCLIPHARVEST_H
#define TESTHOOKCLIPHARVEST_H

/**
 *  The clip harvest through the asset store service and the converter hook on synthetic skinned animated glTF packs that the
 *  real converter converts: the job harvest-clips, rig-templates.json beside the pack indexes, one candidate for an identical
 *  clip of two packs with both sources and their licences, the learning filter, the incremental run, the decisions accept
 *  (a role space clip of the library), reject, tag and reset, and the decisions kept by a later harvest
 */
void PerformHookClipHarvestTests( void );

/**
 *  The harvest of real animated originals: GUCEF_TEST_HARVEST_ORIGINALS names a folder of this computer whose sub folders are
 *  packs. They are read (never changed), ingested into a scratch store below the working directory, converted and harvested;
 *  the templates are written to harvest_realdata_report.txt in the working directory for review. Skipped without the variable
 */
void PerformHookClipHarvestRealDataTests( void );

#endif /* TESTHOOKCLIPHARVEST_H ? */
