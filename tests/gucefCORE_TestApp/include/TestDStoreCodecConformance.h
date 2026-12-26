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

#ifndef GUCEF_CORE_TESTAPP_TESTDSTORECODECCONFORMANCE_H
#define GUCEF_CORE_TESTAPP_TESTDSTORECODECCONFORMANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Command line argument that runs the suites of the data storage codecs only */
#define GUCEF_CORE_TESTAPP_DSTORE_CODEC_SUITES_ARG  "--dstore-codec-suites"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Runs every "json" and every "xml" codec of the codec registry through the conformance set of its format, see
 *  TestJsonCodecConformance.h and TestXmlCodecConformance.h. The codec plugins that provide the formats are loaded when
 *  they are not yet. A format without a codec is reported as a skipped test.
 *  A plugin with a codec for one of these formats is added to the list of providers in the source file.
 */
void
PerformDStoreCodecConformanceTests( void );

/*-------------------------------------------------------------------------*/

namespace CORETEST {

typedef GUCEF::CORE::CDStoreCodecRegistry::TDStoreCodecPtr TConformanceCodecPtr;

/** Reads exactly the bytes given with the codec: a read past them is a read past the buffer */
bool
ReadWithCodec( const TConformanceCodecPtr& codec, const char* bytes, GUCEF::UInt32 byteCount, GUCEF::CORE::CDataNode& tree );

/** The document the codec writes for the tree */
bool
WriteWithCodec( const TConformanceCodecPtr& codec, const GUCEF::CORE::CDataNode& tree, GUCEF::CORE::CDynamicBuffer& document );

/** The bytes of a document for a log message */
GUCEF::CORE::CString
DocumentForLog( const char* bytes, GUCEF::UInt32 byteCount );

}; /* namespace CORETEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTDSTORECODECCONFORMANCE_H ? */
