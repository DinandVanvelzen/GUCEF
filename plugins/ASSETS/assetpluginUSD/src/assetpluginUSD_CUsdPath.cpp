/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include "assetpluginUSD_CUsdPath.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The number of bytes of the text without the terminator */
static UInt32
ByteLength( const CORE::CString& text )
{GUCEF_TRACE;

    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

/** The bytes from 'from' up to 'to' as a string */
static CORE::CString
Slice( const CORE::CString& text, UInt32 from, UInt32 to )
{GUCEF_TRACE;

    return CORE::CString( text.C_String() + from, to - from );
}

/*-------------------------------------------------------------------------*/

/** The byte offset where the last element of the text starts, and its kind: '/' prim, '.' property, '{' variant, '[' target */
static bool
FindLastElement( const CORE::CString& text, UInt32& start, char& kind )
{GUCEF_TRACE;

    const UInt32 size = ByteLength( text );
    if ( size < 2 )
        return false;
    const char* bytes = text.C_String();
    const char last = bytes[ size - 1 ];
    if ( '}' == last || ']' == last )
    {
        // the matching open bracket, nested brackets of a target path included
        const char open = '}' == last ? '{' : '[';
        Int32 depth = 0;
        for ( UInt32 i=size; i>0; --i )
        {
            const char c = bytes[ i - 1 ];
            if ( c == last )
                ++depth;
            else
            if ( c == open && --depth == 0 )
            {
                start = i - 1;
                kind = open;
                return true;
            }
        }
        return false;
    }
    for ( UInt32 i=size; i>0; --i )
    {
        const char c = bytes[ i - 1 ];
        if ( '/' == c || '.' == c )
        {
            start = i - 1;
            kind = c;
            return true;
        }
        if ( '}' == c || ']' == c )
        {
            // a prim name straight after a variant selection or a target
            start = i;
            kind = '}';
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CUsdPath::CUsdPath( void )
    : m_text()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdPath::CUsdPath( const CORE::CString& text )
    : m_text( text )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdPath::CUsdPath( const char* text )
    : m_text( text )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdPath
CUsdPath::AbsoluteRoot( void )
{GUCEF_TRACE;

    return CUsdPath( "/" );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdPath::GetText( void ) const
{GUCEF_TRACE;

    return m_text;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPath::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_text.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CUsdPath::IsAbsoluteRoot( void ) const
{GUCEF_TRACE;

    return "/" == m_text;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPath::IsPropertyPath( void ) const
{GUCEF_TRACE;

    UInt32 start = 0;
    char kind = 0;
    return FindLastElement( m_text, start, kind ) && ( '.' == kind || '[' == kind );
}

/*-------------------------------------------------------------------------*/

bool
CUsdPath::IsPrimPath( void ) const
{GUCEF_TRACE;

    if ( m_text.IsNULLOrEmpty() || IsAbsoluteRoot() )
        return false;
    UInt32 start = 0;
    char kind = 0;
    return FindLastElement( m_text, start, kind ) && ( '/' == kind || '}' == kind || '{' == kind );
}

/*-------------------------------------------------------------------------*/

CUsdPath
CUsdPath::AppendChild( const CORE::CString& primName ) const
{GUCEF_TRACE;

    if ( IsAbsoluteRoot() )
        return CUsdPath( "/" + primName );
    const UInt32 size = ByteLength( m_text );
    const char last = size > 0 ? m_text.C_String()[ size - 1 ] : '\0';
    if ( '}' == last )
        return CUsdPath( m_text + primName );
    return CUsdPath( m_text + "/" + primName );
}

/*-------------------------------------------------------------------------*/

CUsdPath
CUsdPath::AppendProperty( const CORE::CString& propertyName ) const
{GUCEF_TRACE;

    return CUsdPath( m_text + "." + propertyName );
}

/*-------------------------------------------------------------------------*/

CUsdPath
CUsdPath::AppendElementToken( const CORE::CString& token ) const
{GUCEF_TRACE;

    if ( !token.IsNULLOrEmpty() && ( '{' == token[ 0 ] || '[' == token[ 0 ] ) )
        return CUsdPath( m_text + token );
    return AppendChild( token );
}

/*-------------------------------------------------------------------------*/

CUsdPath
CUsdPath::GetParentPath( void ) const
{GUCEF_TRACE;

    UInt32 start = 0;
    char kind = 0;
    if ( !FindLastElement( m_text, start, kind ) )
        return CUsdPath();
    if ( 0 == start )
        return AbsoluteRoot();
    return CUsdPath( Slice( m_text, 0, start ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdPath::GetName( void ) const
{GUCEF_TRACE;

    UInt32 start = 0;
    char kind = 0;
    if ( !FindLastElement( m_text, start, kind ) )
        return CORE::CString();
    if ( '/' == kind || '.' == kind )
        return Slice( m_text, start + 1, ByteLength( m_text ) );
    return Slice( m_text, start, ByteLength( m_text ) );
}

/*-------------------------------------------------------------------------*/

bool
CUsdPath::operator==( const CUsdPath& other ) const
{GUCEF_TRACE;

    return m_text == other.m_text;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPath::operator!=( const CUsdPath& other ) const
{GUCEF_TRACE;

    return m_text != other.m_text;
}

/*-------------------------------------------------------------------------*/

bool
CUsdPath::operator<( const CUsdPath& other ) const
{GUCEF_TRACE;

    return m_text < other.m_text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
