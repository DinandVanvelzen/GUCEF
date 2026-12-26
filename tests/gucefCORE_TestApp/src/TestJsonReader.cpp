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

#include <algorithm>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestCanonicalText.h"
#include "TestJsonReader.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace CORETEST {

CTestJsonReader::CTestJsonReader( const char* bytes, UInt32 byteCount )
    : m_bytes( bytes )
    , m_byteCount( byteCount )
    , m_position( 0 )
    , m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::GetCanonicalForm( const char* bytes, UInt32 byteCount, CORE::CString& result )
{GUCEF_TRACE;

    CTestJsonReader reader( bytes, byteCount );
    CORE::CString canonical;
    reader.SkipWhiteSpace();
    bool isValid = reader.ReadValue( canonical );
    if ( isValid )
    {
        reader.SkipWhiteSpace();
        isValid = reader.m_position == byteCount || reader.Fail( "text after the value" );
    }
    result = isValid ? canonical : reader.m_error;
    return isValid;
}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::Fail( const char* reason )
{GUCEF_TRACE;

    m_error = CORE::CString( "at byte " ) + CORE::ToString( m_position ) + ": " + reason;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::IsAt( char c ) const
{GUCEF_TRACE;

    return m_position < m_byteCount && c == m_bytes[ m_position ];
}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::Take( char c )
{GUCEF_TRACE;

    if ( !IsAt( c ) )
        return false;
    ++m_position;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTestJsonReader::SkipWhiteSpace( void )
{GUCEF_TRACE;

    while ( IsAt( ' ' ) || IsAt( '\t' ) || IsAt( '\n' ) || IsAt( '\r' ) )
        ++m_position;
}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::ReadValue( CORE::CString& canonical )
{GUCEF_TRACE;

    if ( IsAt( '{' ) )
        return ReadObject( canonical );
    if ( IsAt( '[' ) )
        return ReadArray( canonical );
    if ( IsAt( '"' ) )
    {
        canonical = "\"";
        CORE::CString text;
        if ( !ReadString( text ) )
            return false;
        canonical += text + "\"";
        return true;
    }
    if ( IsAt( 't' ) )
        return ReadLiteral( "true", canonical );
    if ( IsAt( 'f' ) )
        return ReadLiteral( "false", canonical );
    if ( IsAt( 'n' ) )
        return ReadLiteral( "null", canonical );
    return ReadNumber( canonical );
}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::ReadObject( CORE::CString& canonical )
{GUCEF_TRACE;

    GUCEF::vector< CORE::CString > members;
    Take( '{' );
    SkipWhiteSpace();
    if ( !Take( '}' ) )
    {
        do
        {
            CORE::CString name;
            CORE::CString value;
            SkipWhiteSpace();
            if ( !IsAt( '"' ) )
                return Fail( "a member name expected" );
            if ( !ReadString( name ) )
                return false;
            SkipWhiteSpace();
            if ( !Take( ':' ) )
                return Fail( "':' expected" );
            SkipWhiteSpace();
            if ( !ReadValue( value ) )
                return false;
            SkipWhiteSpace();
            members.push_back( name + ":" + value );
        }
        while ( Take( ',' ) );
        if ( !Take( '}' ) )
            return Fail( "',' or '}' expected" );
    }
    canonical = CanonicalObject( members );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::ReadArray( CORE::CString& canonical )
{GUCEF_TRACE;

    canonical = "[";
    Take( '[' );
    SkipWhiteSpace();
    if ( !Take( ']' ) )
    {
        do
        {
            CORE::CString value;
            SkipWhiteSpace();
            if ( !ReadValue( value ) )
                return false;
            SkipWhiteSpace();
            canonical += value + ",";
        }
        while ( Take( ',' ) );
        if ( !Take( ']' ) )
            return Fail( "',' or ']' expected" );
    }
    canonical += "]";
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::ReadDigits( void )
{GUCEF_TRACE;

    const UInt32 start = m_position;
    while ( m_position < m_byteCount && m_bytes[ m_position ] >= '0' && m_bytes[ m_position ] <= '9' )
        ++m_position;
    return m_position > start || Fail( "a digit expected" );
}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::ReadNumber( CORE::CString& canonical )
{GUCEF_TRACE;

    const UInt32 start = m_position;
    bool isInteger = true;
    Take( '-' );
    if ( !Take( '0' ) && !ReadDigits() )
        return false;
    if ( Take( '.' ) )
    {
        isInteger = false;
        if ( !ReadDigits() )
            return false;
    }
    if ( Take( 'e' ) || Take( 'E' ) )
    {
        isInteger = false;
        if ( !Take( '+' ) )
            Take( '-' );
        if ( !ReadDigits() )
            return false;
    }

    const CORE::CString text( m_bytes+start, m_position-start );
    if ( isInteger )
    {
        // an integer of 64 bits by its digits, a longer one is a double for every reader
        const CORE::CString integerText = CORE::Int64ToString( CORE::StringToInt64( text ) );
        if ( integerText == text )
        {
            canonical = integerText;
            return true;
        }
    }
    canonical = CanonicalNumber( strtod( text.C_String(), GUCEF_NULL ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::ReadHexQuad( UInt32& value )
{GUCEF_TRACE;

    value = 0;
    for ( UInt32 i=0; i<4; ++i )
    {
        const char c = m_position < m_byteCount ? m_bytes[ m_position ] : '\0';
        UInt32 digit = 0;
        if ( c >= '0' && c <= '9' )
            digit = c - '0';
        else if ( c >= 'a' && c <= 'f' )
            digit = c - 'a' + 10;
        else if ( c >= 'A' && c <= 'F' )
            digit = c - 'A' + 10;
        else
            return Fail( "a hexadecimal digit expected" );
        value = ( value << 4 ) | digit;
        ++m_position;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::ReadString( CORE::CString& canonical )
{GUCEF_TRACE;

    static const char* escapes = "\"\\/bfnrt";
    static const char* escaped = "\"\\/\b\f\n\r\t";
    Take( '"' );
    while ( !Take( '"' ) )
    {
        if ( m_position >= m_byteCount )
            return Fail( "a string without its closing quote" );
        if ( (UInt8) m_bytes[ m_position ] < 0x20 )
            return Fail( "a control character in a string" );
        if ( Take( '\\' ) )
        {
            if ( Take( 'u' ) )
            {
                UInt32 codePoint = 0;
                if ( !ReadHexQuad( codePoint ) )
                    return false;
                if ( codePoint >= 0xDC00 && codePoint <= 0xDFFF )
                    return Fail( "the second half of a surrogate pair without the first" );
                if ( codePoint >= 0xD800 && codePoint <= 0xDBFF )
                {
                    UInt32 second = 0;
                    if ( !Take( '\\' ) || !Take( 'u' ) )
                        return Fail( "the first half of a surrogate pair without the second" );
                    if ( !ReadHexQuad( second ) )
                        return false;
                    if ( second < 0xDC00 || second > 0xDFFF )
                        return Fail( "the first half of a surrogate pair without the second" );
                    codePoint = 0x10000 + ( ( codePoint - 0xD800 ) << 10 ) + ( second - 0xDC00 );
                }
                char bytes[ 4 ];
                UInt32 size = 0;
                if ( codePoint < 0x80 )
                    bytes[ size++ ] = (char) codePoint;
                else if ( codePoint < 0x800 )
                    bytes[ size++ ] = (char) ( 0xC0 | ( codePoint >> 6 ) );
                else if ( codePoint < 0x10000 )
                {
                    bytes[ size++ ] = (char) ( 0xE0 | ( codePoint >> 12 ) );
                    bytes[ size++ ] = (char) ( 0x80 | ( ( codePoint >> 6 ) & 0x3F ) );
                }
                else
                {
                    bytes[ size++ ] = (char) ( 0xF0 | ( codePoint >> 18 ) );
                    bytes[ size++ ] = (char) ( 0x80 | ( ( codePoint >> 12 ) & 0x3F ) );
                    bytes[ size++ ] = (char) ( 0x80 | ( ( codePoint >> 6 ) & 0x3F ) );
                }
                if ( codePoint >= 0x80 )
                    bytes[ size++ ] = (char) ( 0x80 | ( codePoint & 0x3F ) );
                canonical += CanonicalText( bytes, size );
                continue;
            }
            const char* escape = m_position < m_byteCount && '\0' != m_bytes[ m_position ] ? strchr( escapes, m_bytes[ m_position ] ) : GUCEF_NULL;
            if ( GUCEF_NULL == escape )
                return Fail( "an escape JSON does not have" );
            canonical += CanonicalText( escaped + ( escape - escapes ), 1 );
            ++m_position;
            continue;
        }
        UInt32 codePoint = 0;
        const UInt32 size = Utf8SequenceAt( m_bytes+m_position, m_byteCount-m_position, codePoint );
        if ( 0 == size )
            return Fail( "bytes that are not UTF-8" );
        canonical += CanonicalText( m_bytes+m_position, size );
        m_position += size;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestJsonReader::ReadLiteral( const char* literal, CORE::CString& canonical )
{GUCEF_TRACE;

    for ( const char* c=literal; '\0' != *c; ++c )
    {
        if ( !Take( *c ) )
            return Fail( "true, false or null expected" );
    }
    canonical = literal;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestJsonReader::CanonicalNumber( Float64 number )
{GUCEF_TRACE;

    // the doubles below 2^53 without a fraction are the same numbers as the integers
    if ( number > -9007199254740992.0 && number < 9007199254740992.0 && number == floor( number ) )
        return CORE::Int64ToString( (Int64) number );
    UInt64 bits = 0;
    memcpy( &bits, &number, sizeof( bits ) );
    return CORE::CString( "double " ) + CORE::UInt64ToString( bits );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestJsonReader::CanonicalObject( GUCEF::vector< CORE::CString >& members )
{GUCEF_TRACE;

    std::sort( members.begin(), members.end() );
    CORE::CString canonical = "{";
    for ( size_t i=0; i<members.size(); ++i )
        canonical += members[ i ] + ",";
    return canonical + "}";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestJsonReader::CanonicalValue( const CORE::CVariant& value )
{GUCEF_TRACE;

    if ( value.IsNIL() || GUCEF_DATATYPE_NULL == value.GetTypeId() )
        return "null";
    if ( value.IsBoolean() )
        return value.AsBool() ? "true" : "false";
    if ( value.IsInteger() )
        return value.IsUnsignedInteger() ? CORE::UInt64ToString( value.AsUInt64() ) : CORE::Int64ToString( value.AsInt64() );
    if ( value.IsFloat() )
        return CanonicalNumber( value.AsFloat64() );
    return CORE::CString( "\"" ) + CanonicalText( value.AsString() ) + "\"";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestJsonReader::GetCanonicalForm( const CORE::CDataNode& tree )
{GUCEF_TRACE;

    if ( GUCEF_DATATYPE_ARRAY == tree.GetNodeType() )
    {
        CORE::CString canonical = "[";
        for ( CORE::CDataNode::const_iterator i=tree.ConstBegin(); i!=tree.ConstEnd(); ++i )
            canonical += GetCanonicalForm( *(*i) ) + ",";
        return canonical + "]";
    }
    if ( tree.HasValue() && 0 == tree.GetAttCount() && !tree.HasChildren() )
        return CanonicalValue( tree.GetValue() );

    GUCEF::vector< CORE::CString > members;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a=tree.AttributeBegin(); a!=tree.AttributeEnd(); ++a )
        members.push_back( CanonicalText( (*a).first ) + ":" + CanonicalValue( (*a).second ) );
    for ( CORE::CDataNode::const_iterator i=tree.ConstBegin(); i!=tree.ConstEnd(); ++i )
        members.push_back( CanonicalText( (*i)->GetName() ) + ":" + GetCanonicalForm( *(*i) ) );
    return CanonicalObject( members );
}

}; /* namespace CORETEST */

/*-------------------------------------------------------------------------*/

