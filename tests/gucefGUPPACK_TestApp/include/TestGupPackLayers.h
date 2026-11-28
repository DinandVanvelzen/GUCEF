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

#ifndef GUCEF_GUPPACK_TESTAPP_TESTGUPPACKLAYERS_H
#define GUCEF_GUPPACK_TESTAPP_TESTGUPPACKLAYERS_H

/**
 *  Tests the layers and the compaction: the chain of delta packs over a pack as one merged tree (whiteouts, directories,
 *  the binding of every layer to the version below it, reads that cross the layers), the compaction policy and the
 *  compaction itself, reassembled and rebuilt, in place, cut at every step, and as a task.
 */
void
PerformGupPackLayerTests( void );

#endif /* GUCEF_GUPPACK_TESTAPP_TESTGUPPACKLAYERS_H ? */
