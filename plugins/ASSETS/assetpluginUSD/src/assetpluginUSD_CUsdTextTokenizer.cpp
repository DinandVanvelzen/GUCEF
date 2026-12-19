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

#include <string.h>

#include "dvcppstringutils.h"

#ifndef GUCEF_CORE_CUTF8STRING_H
#include "gucefCORE_CUtf8String.h"
#define GUCEF_CORE_CUTF8STRING_H
#endif /* GUCEF_CORE_CUTF8STRING_H ? */

#include "assetpluginUSD_CUsdTextTokenizer.h"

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

static bool
IsDigit( char c )
{GUCEF_TRACE;

    return c >= '0' && c <= '9';
}

/*-------------------------------------------------------------------------*/

static bool
IsIdentifierStart( char c )
{GUCEF_TRACE;

    return ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || '_' == c || ( (unsigned char) c ) >= 0x80;
}

/*-------------------------------------------------------------------------*/

static bool
IsIdentifierPart( char c )
{GUCEF_TRACE;

    return IsIdentifierStart( c ) || IsDigit( c );
}

/*-------------------------------------------------------------------------*/

static Int32
HexValue( char c )
{GUCEF_TRACE;

    if ( c >= '0' && c <= '9' ) return c - '0';
    if ( c >= 'a' && c <= 'f' ) return c - 'a' + 10;
    if ( c >= 'A' && c <= 'F' ) return c - 'A' + 10;
    return -1;
}

/*-------------------------------------------------------------------------*/

CUsdTextTokenizer::CUsdTextTokenizer( const char* text, UInt64 size )
    : m_text( text )
    , m_size( size )
    , m_position( 0 )
    , m_line( 1 )
    , m_error()
    , m_buffer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenizer::HasMore( UInt64 count ) const
{GUCEF_TRACE;

    return m_position + count <= m_size;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenizer::Fail( const CORE::CString& message )
{GUCEF_TRACE;

    m_error = "Line " + CORE::UInt32ToString( m_line ) + ": " + message;
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUsdTextTokenizer::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

UInt32
CUsdTextTokenizer::GetLine( void ) const
{GUCEF_TRACE;

    return m_line;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUsdTextTokenizer::ReadLine( void )
{GUCEF_TRACE;

    const UInt64 start = m_position;
    while ( m_position < m_size && '\n' != m_text[ m_position ] )
        ++m_position;
    UInt64 end = m_position;
    if ( end > start && '\r' == m_text[ end - 1 ] )
        --end;
    if ( m_position < m_size )
    {
        ++m_position;
        ++m_line;
    }
    return CORE::CString( m_text + start, (UInt32) ( end - start ) );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenizer::SkipPadding( void )
{GUCEF_TRACE;

    while ( m_position < m_size )
    {
        const char c = m_text[ m_position ];
        if ( '\n' == c )
        {
            ++m_line;
            ++m_position;
        }
        else
        if ( ' ' == c || '\t' == c || '\r' == c || '\f' == c || '\v' == c )
            ++m_position;
        else
        if ( '#' == c || ( '/' == c && HasMore( 2 ) && '/' == m_text[ m_position + 1 ] ) )
        {
            while ( m_position < m_size && '\n' != m_text[ m_position ] )
                ++m_position;
        }
        else
        if ( '/' == c && HasMore( 2 ) && '*' == m_text[ m_position + 1 ] )
        {
            m_position += 2;
            bool closed = false;
            while ( m_position < m_size )
            {
                if ( '*' == m_text[ m_position ] && HasMore( 2 ) && '/' == m_text[ m_position + 1 ] )
                {
                    m_position += 2;
                    closed = true;
                    break;
                }
                if ( '\n' == m_text[ m_position ] )
                    ++m_line;
                ++m_position;
            }
            if ( !closed )
                return Fail( "A comment is not closed" );
        }
        else
            break;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUsdTextTokenizer::Flush( CORE::CString& out )
{GUCEF_TRACE;

    out = m_buffer.empty() ? CORE::CString() : CORE::CString( &m_buffer[ 0 ], (UInt32) m_buffer.size() );
    m_buffer.clear();
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenizer::Next( CUsdTextToken& token )
{GUCEF_TRACE;

    if ( !SkipPadding() )
        return false;
    const UInt32 line = m_line;
    if ( m_position >= m_size )
    {
        token.Set( CUsdTextToken::TYPE_END, CORE::CString(), line );
        return true;
    }
    const char c = m_text[ m_position ];
    const char next = HasMore( 2 ) ? m_text[ m_position + 1 ] : '\0';
    if ( IsDigit( c ) || ( '-' == c && ( IsDigit( next ) || '.' == next || 'i' == next ) ) || ( '.' == c && IsDigit( next ) ) )
        return ReadNumber( token );
    if ( IsIdentifierStart( c ) )
    {
        ReadIdentifier( token );
        return true;
    }
    if ( '"' == c || '\'' == c )
        return ReadString( token );
    if ( '@' == c )
        return ReadAssetReference( token );
    if ( '<' == c )
        return ReadScenePath( token );
    if ( NULL != strchr( "()[]{},;=:.&", c ) )
    {
        token.Set( CUsdTextToken::TYPE_PUNCTUATION, CORE::CString( m_text + m_position, 1 ), line );
        ++m_position;
        return true;
    }
    return Fail( CORE::CString( "The character '" ) + CORE::CString( m_text + m_position, 1 ) + "' is not part of the usda text format" );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenizer::ReadNumber( CUsdTextToken& token )
{GUCEF_TRACE;

    const UInt64 start = m_position;
    if ( '-' == m_text[ m_position ] )
        ++m_position;
    if ( HasMore( 3 ) && 0 == memcmp( m_text + m_position, "inf", 3 ) && !( HasMore( 4 ) && IsIdentifierPart( m_text[ m_position + 3 ] ) ) )
    {
        m_position += 3;
        token.Set( CUsdTextToken::TYPE_NUMBER, CORE::CString( m_text + start, (UInt32) ( m_position - start ) ), m_line );
        return true;
    }
    UInt32 digits = 0;
    while ( m_position < m_size && IsDigit( m_text[ m_position ] ) )
    {
        ++m_position;
        ++digits;
    }
    if ( m_position < m_size && '.' == m_text[ m_position ] )
    {
        ++m_position;
        while ( m_position < m_size && IsDigit( m_text[ m_position ] ) )
        {
            ++m_position;
            ++digits;
        }
    }
    if ( 0 == digits )
        return Fail( "A minus sign is not followed by a number" );
    if ( m_position < m_size && ( 'e' == m_text[ m_position ] || 'E' == m_text[ m_position ] ) )
    {
        UInt64 at = m_position + 1;
        if ( at < m_size && ( '+' == m_text[ at ] || '-' == m_text[ at ] ) )
            ++at;
        if ( at >= m_size || !IsDigit( m_text[ at ] ) )
            return Fail( "The exponent of a number has no digits" );
        while ( at < m_size && IsDigit( m_text[ at ] ) )
            ++at;
        m_position = at;
    }
    if ( m_position < m_size && IsIdentifierPart( m_text[ m_position ] ) )
        return Fail( "A number is followed by letters" );
    token.Set( CUsdTextToken::TYPE_NUMBER, CORE::CString( m_text + start, (UInt32) ( m_position - start ) ), m_line );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUsdTextTokenizer::ReadIdentifier( CUsdTextToken& token )
{GUCEF_TRACE;

    const UInt64 start = m_position;
    for ( ;; )
    {
        while ( m_position < m_size && IsIdentifierPart( m_text[ m_position ] ) )
            ++m_position;
        // a namespace: "xformOp:translate", but not the colon of "0: value" or "key : value"
        if ( HasMore( 2 ) && ':' == m_text[ m_position ] && IsIdentifierStart( m_text[ m_position + 1 ] ) )
        {
            ++m_position;
            continue;
        }
        break;
    }
    const CORE::CString text( m_text + start, (UInt32) ( m_position - start ) );
    const bool isNumber = "inf" == text || "nan" == text;
    token.Set( isNumber ? CUsdTextToken::TYPE_NUMBER : CUsdTextToken::TYPE_IDENTIFIER, text, m_line );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenizer::ReadEscape( void )
{GUCEF_TRACE;

    if ( m_position >= m_size )
        return Fail( "A string ends in a backslash" );
    const char c = m_text[ m_position++ ];
    UInt32 digitCount = 0;
    switch ( c )
    {
        case 'n': m_buffer.push_back( '\n' ); return true;
        case 't': m_buffer.push_back( '\t' ); return true;
        case 'r': m_buffer.push_back( '\r' ); return true;
        case 'a': m_buffer.push_back( '\a' ); return true;
        case 'b': m_buffer.push_back( '\b' ); return true;
        case 'f': m_buffer.push_back( '\f' ); return true;
        case 'v': m_buffer.push_back( '\v' ); return true;
        case 'x': digitCount = 2; break;
        case 'u': digitCount = 4; break;
        case 'U': digitCount = 8; break;
        default:
            if ( c >= '0' && c <= '7' )
            {
                UInt32 value = (UInt32) ( c - '0' );
                for ( UInt32 i=0; i<2 && m_position < m_size && m_text[ m_position ] >= '0' && m_text[ m_position ] <= '7'; ++i )
                    value = value * 8 + (UInt32) ( m_text[ m_position++ ] - '0' );
                char encoded[ 4 ];
                const UInt32 length = CORE::CUtf8String::EncodeCodepoint( value, encoded, 4 );
                m_buffer.insert( m_buffer.end(), encoded, encoded + length );
                return true;
            }
            // any other character stands for itself (\\ \" \')
            m_buffer.push_back( c );
            return true;
    }
    UInt32 value = 0;
    for ( UInt32 i=0; i<digitCount; ++i )
    {
        const Int32 digit = m_position < m_size ? HexValue( m_text[ m_position ] ) : -1;
        if ( digit < 0 )
            return Fail( "An escape sequence in a string has too few hexadecimal digits" );
        value = value * 16 + (UInt32) digit;
        ++m_position;
    }
    char encoded[ 4 ];
    const UInt32 length = CORE::CUtf8String::EncodeCodepoint( value, encoded, 4 );
    if ( 0 == length )
        return Fail( "An escape sequence in a string is not a valid character" );
    m_buffer.insert( m_buffer.end(), encoded, encoded + length );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenizer::ReadString( CUsdTextToken& token )
{GUCEF_TRACE;

    const UInt32 line = m_line;
    const char quote = m_text[ m_position ];
    const bool isTriple = HasMore( 3 ) && quote == m_text[ m_position + 1 ] && quote == m_text[ m_position + 2 ];
    m_position += isTriple ? 3 : 1;
    m_buffer.clear();
    for ( ;; )
    {
        if ( m_position >= m_size )
        {
            m_buffer.clear();
            return Fail( "A string is not closed" );
        }
        const char c = m_text[ m_position ];
        if ( '\\' == c )
        {
            ++m_position;
            if ( !ReadEscape() )
            {
                m_buffer.clear();
                return false;
            }
            continue;
        }
        if ( quote == c )
        {
            if ( !isTriple )
            {
                ++m_position;
                break;
            }
            if ( HasMore( 3 ) && quote == m_text[ m_position + 1 ] && quote == m_text[ m_position + 2 ] )
            {
                m_position += 3;
                break;
            }
        }
        if ( '\n' == c )
        {
            if ( !isTriple )
            {
                m_buffer.clear();
                return Fail( "A string with single quotes runs over the end of the line" );
            }
            ++m_line;
        }
        m_buffer.push_back( c );
        ++m_position;
    }
    CORE::CString text;
    Flush( text );
    token.Set( CUsdTextToken::TYPE_STRING, text, line );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenizer::ReadAssetReference( CUsdTextToken& token )
{GUCEF_TRACE;

    const UInt32 line = m_line;
    const bool isTriple = HasMore( 3 ) && '@' == m_text[ m_position + 1 ] && '@' == m_text[ m_position + 2 ];
    m_position += isTriple ? 3 : 1;
    m_buffer.clear();
    for ( ;; )
    {
        if ( m_position >= m_size || '\n' == m_text[ m_position ] )
        {
            m_buffer.clear();
            return Fail( "An asset reference is not closed" );
        }
        if ( !isTriple )
        {
            if ( '@' == m_text[ m_position ] )
            {
                ++m_position;
                break;
            }
        }
        else
        {
            if ( '\\' == m_text[ m_position ] && HasMore( 4 ) && 0 == memcmp( m_text + m_position + 1, "@@@", 3 ) )
            {
                m_buffer.push_back( '@' );
                m_buffer.push_back( '@' );
                m_buffer.push_back( '@' );
                m_position += 4;
                continue;
            }
            if ( HasMore( 3 ) && 0 == memcmp( m_text + m_position, "@@@", 3 ) )
            {
                // three to five at signs close it: the last three close, the ones before are part of the path
                UInt64 end = m_position + 3;
                for ( UInt32 extra=0; extra<2 && end < m_size && '@' == m_text[ end ]; ++extra )
                    ++end;
                for ( UInt64 i=m_position; i<end-3; ++i )
                    m_buffer.push_back( '@' );
                m_position = end;
                break;
            }
        }
        m_buffer.push_back( m_text[ m_position++ ] );
    }
    CORE::CString text;
    Flush( text );
    token.Set( CUsdTextToken::TYPE_ASSET, text, line );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextTokenizer::ReadScenePath( CUsdTextToken& token )
{GUCEF_TRACE;

    const UInt64 start = ++m_position;
    while ( m_position < m_size && '>' != m_text[ m_position ] && '\n' != m_text[ m_position ] )
        ++m_position;
    if ( m_position >= m_size || '>' != m_text[ m_position ] )
        return Fail( "A scene path is not closed" );
    token.Set( CUsdTextToken::TYPE_PATH, CORE::CString( m_text + start, (UInt32) ( m_position - start ) ), m_line );
    ++m_position;
    return true;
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
