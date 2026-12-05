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

#ifndef GUCEF_GUPPACK_TESTAPP_TESTGUPPACK_LIB_H
#define GUCEF_GUPPACK_TESTAPP_TESTGUPPACK_LIB_H

/**
 *  Tests the format, the builder and the protection of guppack packs with the library alone: packs written with the
 *  builder are loaded from files, read back with every compression mode, checked against corruption, signed,
 *  encrypted, split over volumes, chained with patch packs and read from many threads.
 */
void
PerformGupPackLibTests( void );

#endif /* GUCEF_GUPPACK_TESTAPP_TESTGUPPACK_LIB_H ? */
