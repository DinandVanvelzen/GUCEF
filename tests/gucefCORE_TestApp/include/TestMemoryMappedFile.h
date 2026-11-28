/*
 *  gucefCORE_TestApp: Test application for the gucefCORE library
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

#ifndef GUCEF_CORE_TESTAPP_TESTMEMORYMAPPEDFILE_H
#define GUCEF_CORE_TESTAPP_TESTMEMORYMAPPEDFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the read-only memory mapped file: views of ranges at and between
 *  the mapping boundaries, invalid ranges, views that outlive the file object,
 *  views that are used from several threads.
 */
void
PerformMemoryMappedFileTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTMEMORYMAPPEDFILE_H ? */
