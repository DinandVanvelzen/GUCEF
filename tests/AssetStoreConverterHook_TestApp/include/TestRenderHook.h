/*
 *  AssetStoreConverterHook_TestApp: tests of the render hook that captures with the workbench as a child process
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

#ifndef TESTRENDERHOOK_H
#define TESTRENDERHOOK_H

/**
 *  The render hook against a stand-in for the workbench (a shell script, on POSIX systems) and, when
 *  GUCEF_TEST_ASSETWORKBENCH_EXE names a built AssetWorkbench, against the workbench itself
 */
void PerformRenderHookTests( void );

#endif /* TESTRENDERHOOK_H ? */
