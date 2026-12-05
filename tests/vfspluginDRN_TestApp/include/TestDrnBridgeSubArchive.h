/*
 *  vfspluginDRN_TestApp: tests of the DRN VFS plugin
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


#ifndef GUCEF_VFSPLUGIN_DRN_TESTAPP_TESTDRNBRIDGESUBARCHIVE_H
#define GUCEF_VFSPLUGIN_DRN_TESTAPP_TESTDRNBRIDGESUBARCHIVE_H

/**
 *  Opening an archive file of a share as a folder in place, from the client side of the bridge: the state of the file, the open and the close, the folder that
 *  appears beside the file once, the listing and the reads below it without the client reading the archive file, the refusals (not an archive, damaged, a serving
 *  side that cannot), the listing that is patched and not fetched again, opening again after the serving side lost the archive, the leases that are given up when the
 *  mount goes, and the call of a thread that must not wait: suite "subarchive"
 */
void PerformDrnBridgeSubArchiveTests( void );

#endif /* GUCEF_VFSPLUGIN_DRN_TESTAPP_TESTDRNBRIDGESUBARCHIVE_H ? */
