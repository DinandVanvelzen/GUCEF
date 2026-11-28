/*
 *  pluginglueSTEAM: Library that detects the Steam client, its libraries and the games installed through it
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

#ifndef GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#include "pluginglueSTEAM_TextUtils.h"
#define GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUTHPLUGIN {
namespace STEAM {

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

bool
ParseDecimal( const CORE::CString& text, UInt64& value )
{GUCEF_TRACE;

    const char* p = text.C_String();
    value = 0;
    if ( GUCEF_NULL == p || '\0' == *p )
        return false;
    UInt32 digits = 0;
    while ( '\0' != *p )
    {
        if ( *p < '0' || *p > '9' || ++digits > 20 )
            return false;
        const UInt64 digit = (UInt64)( *p - '0' );
        if ( value > ( 0xFFFFFFFFFFFFFFFFULL - digit ) / 10 )
            return false;
        value = value * 10 + digit;
        ++p;
    }
    return true;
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

bool
IsSafePathComponent( const CORE::CString& name )
{GUCEF_TRACE;

    const char* chars = name.C_String();
    if ( GUCEF_NULL == chars || '\0' == *chars )
        return false;
    if ( 0 == strcmp( chars, "." ) || 0 == strcmp( chars, ".." ) )
        return false;
    for ( const char* p = chars; '\0' != *p; ++p )
    {
        const unsigned char c = (unsigned char) *p;
        if ( '/' == c || '\\' == c || c < 0x20 || 0x7F == c )
            return false;
    }
    return true;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace AUTHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
