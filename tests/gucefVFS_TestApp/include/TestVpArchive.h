/*
 *  gucefVFS_TestApp: GUCEF test application for the VFS module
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

#ifndef GUCEF_VFS_TESTAPP_TESTVPARCHIVE_H
#define GUCEF_VFS_TESTAPP_TESTVPARCHIVE_H

/**
 *  Tests the VP plugin on archives that the test builds itself: the name filters and the limit on the number of entries
 *  of the file and directory lists, with the archive loaded from a path and from a stream
 */
void
PerformVpArchiveTests( void );

#endif /* GUCEF_VFS_TESTAPP_TESTVPARCHIVE_H ? */
