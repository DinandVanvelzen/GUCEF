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

#ifndef GUCEF_CORE_TESTAPP_TESTCANONICALTEXT_H
#define GUCEF_CORE_TESTAPP_TESTCANONICALTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace CORETEST {

/**
 *  The bytes as text of printable ASCII that is different for different bytes: every other byte, the backslash and the
 *  characters that give the canonical forms of CTestJsonReader and CTestXmlReader their structure become \\XX
 */
GUCEF::CORE::CString
CanonicalText( const char* bytes, GUCEF::UInt32 byteCount );

/** The bytes of the string, without its terminator */
GUCEF::CORE::CString
CanonicalText( const GUCEF::CORE::CString& text );

/**
 *  The size of the UTF-8 sequence at the start of the bytes, 0 when there is no valid one (RFC 3629: no overlong forms,
 *  no surrogates, nothing above U+10FFFF). Gives the code point as well
 */
GUCEF::UInt32
Utf8SequenceAt( const char* bytes, GUCEF::UInt32 byteCount, GUCEF::UInt32& codePoint );

}; /* namespace CORETEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_TESTAPP_TESTCANONICALTEXT_H ? */
