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

#ifndef TESTASSETWORKBENCHCHANGESUI_H
#define TESTASSETWORKBENCHCHANGESUI_H

/**
 *  The publication of the working copies in the interface: the asynchronous forms of the change set on the pool (publish,
 *  refresh, resolve, rebase, fetch, make current), the Changes page of the drawer, the Publish revision dialog and its states, the
 *  History tab with make current, the badge and the filter of the revisions in the search, the console commands, the ingest of
 *  a pack that holds the files of another one, and the layout lint and pictures of the forms
 */
void PerformAssetWorkbenchChangesUiTests( void );

#endif /* TESTASSETWORKBENCHCHANGESUI_H ? */
