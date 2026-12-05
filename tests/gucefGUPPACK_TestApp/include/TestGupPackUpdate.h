/*
 *  gucefGUPPACK_TestApp: tests of the guppack library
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

#ifndef GUCEF_GUPPACK_TESTAPP_TESTGUPPACKUPDATE_H
#define GUCEF_GUPPACK_TESTAPP_TESTGUPPACKUPDATE_H

/**
 *  Tests the block level updater: the application of a delta to a pack and to a tree, the refusals before anything is
 *  written, the journal and the recovery of an update that was cut at every step, cancellation, the asynchronous form and
 *  the deltas that were damaged by hand.
 */
void
PerformGupPackUpdateTests( void );

#endif /* GUCEF_GUPPACK_TESTAPP_TESTGUPPACKUPDATE_H ? */
