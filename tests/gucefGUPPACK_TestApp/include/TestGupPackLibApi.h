/*
 *  gucefGUPPACK_TestApp: GUCEF tests of the guppack library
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

#ifndef GUCEF_GUPPACK_TESTAPP_TESTGUPPACK_LIBAPI_H
#define GUCEF_GUPPACK_TESTAPP_TESTGUPPACK_LIBAPI_H

/**
 *  Tests the parts of the library that a consumer uses to work with packs without a VFS: the file access seam and its
 *  native implementation, the loader, the tree of directories of a pack set, the digests of entries, the paths that
 *  a set resolves, the global systems and the reading of damaged packs.
 */
void
PerformGupPackLibApiTests( void );

#endif /* GUCEF_GUPPACK_TESTAPP_TESTGUPPACK_LIBAPI_H ? */
