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

#ifndef GUCEF_CORE_TESTAPP_TESTDSTORECODECSTORERESULT_H
#define GUCEF_CORE_TESTAPP_TESTDSTORECODECSTORERESULT_H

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
 *  Storing a document tells whether it was written: on an output that takes all, one that refuses a write at any place
 *  and one whose loss is only known when it is closed. The same for a file and for the node by node writer
 */
void
PerformDStoreCodecStoreResultTests( CORETEST::TConformanceCodecPtr codec, const GUCEF::CORE::CDataNode& tree );

/** The tests above with a tree of their own */
void
PerformDStoreCodecStoreResultTests( CORETEST::TConformanceCodecPtr codec );

/** For a codec that reads only: it does not claim to have stored anything */
void
PerformDStoreCodecStoreRefusedTests( CORETEST::TConformanceCodecPtr codec );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTDSTORECODECSTORERESULT_H ? */
