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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "TestCanonicalText.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace CORETEST {

CORE::CString
CanonicalText( const char* bytes, UInt32 byteCount )
{GUCEF_TRACE;

    static const char* hexDigits = "0123456789ABCDEF";
    static const char* structure = "\\{}[]<>=,:\"";
    CORE::CString text;
    for ( UInt32 i=0; i<byteCount; ++i )
    {
        const UInt8 byte = (UInt8) bytes[ i ];
        bool isPlain = byte >= 0x20 && byte < 0x7F;
        for ( const char* s=structure; isPlain && '\0' != *s; ++s )
            isPlain = *s != (char) byte;
        if ( isPlain )
        {
            text += (char) byte;
        }
        else
        {
            text += '\\';
            text += hexDigits[ byte >> 4 ];
            text += hexDigits[ byte & 0x0F ];
        }
    }
    return text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CanonicalText( const CORE::CString& text )
{GUCEF_TRACE;

    return CanonicalText( text.C_String(), text.ByteSize() > 0 ? text.ByteSize()-1 : 0 );
}

/*-------------------------------------------------------------------------*/

UInt32
Utf8SequenceAt( const char* bytes, UInt32 byteCount, UInt32& codePoint )
{GUCEF_TRACE;

    if ( 0 == byteCount )
        return 0;
    const UInt8 lead = (UInt8) bytes[ 0 ];
    UInt32 size = 1;
    UInt32 smallest = 0;
    codePoint = lead;
    if ( lead >= 0x80 )
    {
        if ( 0xC0 == ( lead & 0xE0 ) )      { size = 2; smallest = 0x80; codePoint = lead & 0x1F; }
        else if ( 0xE0 == ( lead & 0xF0 ) ) { size = 3; smallest = 0x800; codePoint = lead & 0x0F; }
        else if ( 0xF0 == ( lead & 0xF8 ) ) { size = 4; smallest = 0x10000; codePoint = lead & 0x07; }
        else
            return 0;
    }
    if ( size > byteCount )
        return 0;
    for ( UInt32 i=1; i<size; ++i )
    {
        if ( 0x80 != ( (UInt8) bytes[ i ] & 0xC0 ) )
            return 0;
        codePoint = ( codePoint << 6 ) | ( (UInt8) bytes[ i ] & 0x3F );
    }
    if ( codePoint < smallest || codePoint > 0x10FFFF || ( codePoint >= 0xD800 && codePoint <= 0xDFFF ) )
        return 0;
    return size;
}

}; /* namespace CORETEST */

/*-------------------------------------------------------------------------*/

