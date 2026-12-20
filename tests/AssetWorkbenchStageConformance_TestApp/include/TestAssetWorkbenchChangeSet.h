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

#ifndef TESTASSETWORKBENCHCHANGESET_H
#define TESTASSETWORKBENCHCHANGESET_H

/**
 *  The working copies of store assets (CWorkbenchChangeSet): rig edits saved into them for a pack of a store of this process and
 *  for a read only remote share, kept over a restart, diff and discard, publication as revisions on a real service (in process and
 *  over loopback DRN), a conflict with a rebase, a service too old for revisions, and the place of the shell for a pack asset
 */
void PerformAssetWorkbenchChangeSetTests( void );

#endif /* TESTASSETWORKBENCHCHANGESET_H ? */
