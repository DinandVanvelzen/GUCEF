/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_TESTAPP_TESTJSONCODECCONFORMANCE_H
#define GUCEF_CORE_TESTAPP_TESTJSONCODECCONFORMANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_TESTAPP_TESTDSTORECODECCONFORMANCE_H
#include "TestDStoreCodecConformance.h"
#define GUCEF_CORE_TESTAPP_TESTDSTORECODECCONFORMANCE_H
#endif /* GUCEF_CORE_TESTAPP_TESTDSTORECODECCONFORMANCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The conformance set of JSON (RFC 8259) for a data storage codec: valid documents are read as the data they hold,
 *  invalid ones are refused, and what the codec writes is strictly valid and holds the data of the tree.
 *  What is valid is decided by fixed data and by CTestJsonReader, never by the codec.
 */
void
PerformJsonCodecConformanceTests( const CORETEST::TConformanceCodecPtr& codec );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTJSONCODECCONFORMANCE_H ? */
