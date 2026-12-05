/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
 *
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
JoinPath( const CORE::CString& folder, const CORE::CString& name )
{GUCEF_TRACE;

    size_t bytes = strlen( folder.C_String() );
    while ( bytes > 1 && ( '/' == folder.C_String()[ bytes - 1 ] || '\\' == folder.C_String()[ bytes - 1 ] ) )
        --bytes;
    return CORE::CString( folder.C_String(), (UInt32) bytes ) + "/" + name;
}

/*-------------------------------------------------------------------------*/

CORE::CString
TrimBlanks( const CORE::CString& text )
{GUCEF_TRACE;

    const char* chars = text.C_String();
    if ( GUCEF_NULL == chars )
        return CORE::CString::Empty;
    size_t begin = 0;
    size_t end = strlen( chars );
    while ( begin < end && ( ' ' == chars[ begin ] || '\t' == chars[ begin ] || '\r' == chars[ begin ] || '\n' == chars[ begin ] ) )
        ++begin;
    while ( end > begin && ( ' ' == chars[ end - 1 ] || '\t' == chars[ end - 1 ] || '\r' == chars[ end - 1 ] || '\n' == chars[ end - 1 ] ) )
        --end;
    return CORE::CString( chars + begin, (UInt32)( end - begin ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
NormalizeFolder( const CORE::CString& folder, bool foldCase )
{GUCEF_TRACE;

    const char* chars = folder.C_String();
    if ( GUCEF_NULL == chars )
        return CORE::CString::Empty;
    size_t bytes = strlen( chars );
    char* buffer = GUCEF_NEW char[ bytes + 1 ];
    for ( size_t i=0; i<bytes; ++i )
        buffer[ i ] = '\\' == chars[ i ] ? '/' : chars[ i ];
    while ( bytes > 1 && '/' == buffer[ bytes - 1 ] )
        --bytes;
    buffer[ bytes ] = '\0';
    CORE::CString result( buffer, (UInt32) bytes );
    delete [] buffer;
    return foldCase ? result.Lowercase() : result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeSafeText( const CORE::CString& text, UInt32 maxBytes )
{GUCEF_TRACE;

    const char* chars = text.C_String();
    if ( GUCEF_NULL == chars )
        return CORE::CString::Empty;
    const size_t inBytes = strlen( chars );
    char* buffer = GUCEF_NEW char[ inBytes + 1 ];
    size_t out = 0;
    for ( size_t i=0; i<inBytes; ++i )
    {
        const unsigned char c = (unsigned char) chars[ i ];
        if ( c < 0x20 || 0x7F == c )
            continue;
        buffer[ out++ ] = (char) c;
    }
    // never cut a code point in two: back up to the byte that starts one
    if ( out > maxBytes )
    {
        out = maxBytes;
        while ( out > 0 && 0x80 == ( (unsigned char) buffer[ out ] & 0xC0 ) )
            --out;
    }
    buffer[ out ] = '\0';
    CORE::CString result( buffer, (UInt32) out );
    delete [] buffer;
    return TrimBlanks( result );
}

/*-------------------------------------------------------------------------*/

bool
EqualsNoCase( const CORE::CString& a, const CORE::CString& b )
{GUCEF_TRACE;

    return a.Lowercase() == b.Lowercase();
}

/*-------------------------------------------------------------------------*/

/**
 *  The argument in the form CommandLineToArgvW() reads back as that argument: in double quotes when it is empty or has a
 *  blank or a quote in it, a quote after backslashes preceded by a backslash for each of them and one more.
 */
CORE::CString
QuoteArgument( const CORE::CString& argument )
{GUCEF_TRACE;

    const char* chars = argument.C_String();
    const size_t bytes = GUCEF_NULL != chars ? strlen( chars ) : 0;
    bool needsQuotes = 0 == bytes;
    for ( size_t i=0; i<bytes && !needsQuotes; ++i )
        needsQuotes = ' ' == chars[ i ] || '\t' == chars[ i ] || '\n' == chars[ i ] || '\r' == chars[ i ] || '"' == chars[ i ];
    if ( !needsQuotes )
        return argument;

    char* buffer = GUCEF_NEW char[ bytes * 2 + 3 ];
    size_t out = 0;
    buffer[ out++ ] = '"';
    size_t backslashes = 0;
    for ( size_t i=0; i<bytes; ++i )
    {
        if ( '\\' == chars[ i ] )
        {
            ++backslashes;
            continue;
        }
        if ( '"' == chars[ i ] )
        {
            for ( size_t b=0; b<backslashes * 2 + 1; ++b )
                buffer[ out++ ] = '\\';
        }
        else
        {
            for ( size_t b=0; b<backslashes; ++b )
                buffer[ out++ ] = '\\';
        }
        backslashes = 0;
        buffer[ out++ ] = chars[ i ];
    }
    for ( size_t b=0; b<backslashes * 2; ++b )
        buffer[ out++ ] = '\\';
    buffer[ out++ ] = '"';
    buffer[ out ] = '\0';
    CORE::CString quoted( buffer, (UInt32) out );
    CORE::SecureWipe( buffer, (UInt32) out );
    delete [] buffer;
    return quoted;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
