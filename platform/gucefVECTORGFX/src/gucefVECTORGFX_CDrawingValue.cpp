/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#include "gucefVECTORGFX_CDrawingValue.h"
#include "gucefVECTORGFX_CSvgPathData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Recursive descent over the characters of an expression: sum, product, unary minus, brackets, numbers, parameters and the functions min and max */
class CExpressionParser
{
    public:

    CExpressionParser( const char* text, const CDrawingParameters& parameters ) : m_at( text ), m_parameters( parameters ), m_ok( true ) {}

    bool Parse( Float64& result )
    {
        result = Sum();
        SkipSpace();
        return m_ok && '\0' == *m_at;
    }

    private:

    void SkipSpace( void )
    {
        while ( ' ' == *m_at || '\t' == *m_at )
            ++m_at;
    }

    Float64 Sum( void )
    {
        Float64 value = Product();
        for ( ;; )
        {
            SkipSpace();
            if ( '+' == *m_at ) { ++m_at; value += Product(); }
            else
            if ( '-' == *m_at ) { ++m_at; value -= Product(); }
            else
                return value;
        }
    }

    Float64 Product( void )
    {
        Float64 value = Unary();
        for ( ;; )
        {
            SkipSpace();
            if ( '*' == *m_at ) { ++m_at; value *= Unary(); }
            else
            if ( '/' == *m_at )
            {
                ++m_at;
                const Float64 divisor = Unary();
                if ( 0.0 == divisor ) { m_ok = false; return 0.0; }
                value /= divisor;
            }
            else
                return value;
        }
    }

    Float64 Unary( void )
    {
        SkipSpace();
        if ( '-' == *m_at ) { ++m_at; return -Unary(); }
        if ( '+' == *m_at ) { ++m_at; return Unary(); }
        return Primary();
    }

    Float64 Primary( void )
    {
        SkipSpace();
        if ( '(' == *m_at )
        {
            ++m_at;
            const Float64 value = Sum();
            SkipSpace();
            if ( ')' != *m_at ) { m_ok = false; return 0.0; }
            ++m_at;
            return value;
        }
        if ( ( *m_at >= '0' && *m_at <= '9' ) || '.' == *m_at )
        {
            char* end = GUCEF_NULL;
            const Float64 value = strtod( m_at, &end );
            if ( end == m_at ) { m_ok = false; return 0.0; }
            m_at = end;
            return value;
        }
        const bool isParameter = '$' == *m_at;
        if ( isParameter )
            ++m_at;
        const char* start = m_at;
        while ( ( *m_at >= 'a' && *m_at <= 'z' ) || ( *m_at >= 'A' && *m_at <= 'Z' ) || '_' == *m_at || ( m_at > start && *m_at >= '0' && *m_at <= '9' ) )
            ++m_at;
        if ( m_at == start ) { m_ok = false; return 0.0; }
        const CORE::CString name( start, (UInt32) ( m_at - start ) );
        SkipSpace();
        if ( !isParameter && '(' == *m_at )
        {
            // min( a, b ) and max( a, b )
            ++m_at;
            const Float64 first = Sum();
            SkipSpace();
            if ( ',' != *m_at ) { m_ok = false; return 0.0; }
            ++m_at;
            const Float64 second = Sum();
            SkipSpace();
            if ( ')' != *m_at ) { m_ok = false; return 0.0; }
            ++m_at;
            if ( name == "min" ) return first < second ? first : second;
            if ( name == "max" ) return first > second ? first : second;
            m_ok = false;
            return 0.0;
        }
        CORE::CString text;
        Float64 value = 0.0;
        if ( !m_parameters.Get( name, text ) || !CSvgPathData::ParseNumber( text, value ) )
            m_ok = false;
        return value;
    }

    const char* m_at;
    const CDrawingParameters& m_parameters;
    bool m_ok;
};

int
HexDigit( char c )
{
    if ( c >= '0' && c <= '9' ) return c - '0';
    if ( c >= 'a' && c <= 'f' ) return c - 'a' + 10;
    if ( c >= 'A' && c <= 'F' ) return c - 'A' + 10;
    return -1;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDrawingValue::CDrawingValue( void )
    : m_isParameter( false ) ,
      m_isExpression( false ) ,
      m_text()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingValue::CDrawingValue( const CORE::CString& text )
    : m_isParameter( false ) ,
      m_isExpression( false ) ,
      m_text( text )
{GUCEF_TRACE;

    if ( text.Length() > 1 && '$' == text.C_String()[ 0 ] )
    {
        m_isParameter = true;
        m_text = CORE::CString( text.C_String() + 1 );
    }
    else
    if ( text.Length() > 1 && '=' == text.C_String()[ 0 ] )
    {
        m_isExpression = true;
        m_text = CORE::CString( text.C_String() + 1 );
    }
}

/*-------------------------------------------------------------------------*/

CDrawingValue
CDrawingValue::FromNumber( Float64 number )
{GUCEF_TRACE;

    return CDrawingValue( CSvgPathData::FormatNumber( number, 6 ) );
}

/*-------------------------------------------------------------------------*/

CDrawingValue
CDrawingValue::FromColour( const SRgba8& colour )
{GUCEF_TRACE;

    return CDrawingValue( FormatColour( colour ) );
}

/*-------------------------------------------------------------------------*/

CDrawingValue
CDrawingValue::FromParameter( const CORE::CString& name )
{GUCEF_TRACE;

    CDrawingValue value;
    value.m_isParameter = true;
    value.m_text = name;
    return value;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingValue::IsEmpty( void ) const
{GUCEF_TRACE;

    return 0 == m_text.Length();
}

/*-------------------------------------------------------------------------*/

bool
CDrawingValue::IsParameter( void ) const
{GUCEF_TRACE;

    return m_isParameter;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDrawingValue::GetText( void ) const
{GUCEF_TRACE;

    return m_text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDrawingValue::ToString( void ) const
{GUCEF_TRACE;

    return m_isParameter ? CORE::CString( "$" ) + m_text : ( m_isExpression ? CORE::CString( "=" ) + m_text : m_text );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingValue::operator==( const CDrawingValue& other ) const
{GUCEF_TRACE;

    return m_isParameter == other.m_isParameter && m_isExpression == other.m_isExpression && m_text == other.m_text;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingValue::ResolveText( const CDrawingParameters& parameters, CORE::CString& text ) const
{GUCEF_TRACE;

    if ( m_isExpression )
    {
        Float64 value = 0.0;
        if ( !Evaluate( m_text, parameters, value ) )
            return false;
        text = CSvgPathData::FormatNumber( value, 6 );
        return true;
    }
    if ( !m_isParameter )
    {
        text = m_text;
        return true;
    }
    return parameters.Get( m_text, text );
}

/*-------------------------------------------------------------------------*/

Float64
CDrawingValue::ResolveNumber( const CDrawingParameters& parameters, Float64 fallback ) const
{GUCEF_TRACE;

    CORE::CString text;
    Float64 number = 0.0;
    if ( m_text.Length() > 0 && ResolveText( parameters, text ) && CSvgPathData::ParseNumber( text, number ) )
        return number;
    return fallback;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingValue::IsExpression( void ) const
{GUCEF_TRACE;

    return m_isExpression;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingValue::Evaluate( const CORE::CString& expression, const CDrawingParameters& parameters, Float64& result )
{GUCEF_TRACE;

    CExpressionParser parser( expression.C_String(), parameters );
    return parser.Parse( result );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingValue::Expand( const CORE::CString& text, const CDrawingParameters& parameters, CORE::CString& expanded )
{GUCEF_TRACE;

    const char* in = text.C_String();
    expanded.Clear();
    while ( GUCEF_NULL != in && '\0' != *in )
    {
        // the next place that needs work: an {expression}, or a $name that stands outside of braces for the text of a parameter
        const char* open = in;
        while ( '\0' != *open && '{' != *open && '$' != *open )
            ++open;
        if ( '\0' == *open )
        {
            expanded += CORE::CString( in );
            break;
        }
        expanded += CORE::CString( in, (UInt32) ( open - in ) );
        if ( '$' == *open )
        {
            const char* nameStart = open + 1;
            const char* nameEnd = nameStart;
            while ( ( *nameEnd >= 'a' && *nameEnd <= 'z' ) || ( *nameEnd >= 'A' && *nameEnd <= 'Z' ) || ( *nameEnd >= '0' && *nameEnd <= '9' ) || '_' == *nameEnd )
                ++nameEnd;
            CORE::CString value;
            if ( nameEnd == nameStart || !parameters.Get( CORE::CString( nameStart, (UInt32) ( nameEnd - nameStart ) ), value ) )
                return false;
            expanded += value;
            in = nameEnd;
            continue;
        }
        const char* close = strchr( open, '}' );
        if ( GUCEF_NULL == close )
            return false;
        Float64 value = 0.0;
        if ( !Evaluate( CORE::CString( open + 1, (UInt32) ( close - open - 1 ) ), parameters, value ) )
            return false;
        expanded += CSvgPathData::FormatNumber( value, 6 );
        in = close + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingValue::ResolveColour( const CDrawingParameters& parameters, SRgba8& colour ) const
{GUCEF_TRACE;

    CORE::CString text;
    return m_text.Length() > 0 && ResolveText( parameters, text ) && ParseColour( text, colour );
}

/*-------------------------------------------------------------------------*/

bool
CDrawingValue::ParseColour( const CORE::CString& text, SRgba8& colour )
{GUCEF_TRACE;

    const char* t = text.C_String();
    const size_t length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    if ( 11 == length && 0 == strcmp( t, "transparent" ) )
    {
        colour = SRgba8( 0, 0, 0, 0 );
        return true;
    }
    if ( length < 4 || '#' != t[ 0 ] )
        return false;
    int d[ 8 ];
    const size_t digits = length - 1;
    if ( 3 != digits && 4 != digits && 6 != digits && 8 != digits )
        return false;
    for ( size_t i=0; i<digits; ++i )
    {
        d[ i ] = HexDigit( t[ i + 1 ] );
        if ( d[ i ] < 0 )
            return false;
    }
    if ( digits <= 4 )
        colour = SRgba8( (UInt8) ( d[ 0 ] * 17 ), (UInt8) ( d[ 1 ] * 17 ), (UInt8) ( d[ 2 ] * 17 ), 4 == digits ? (UInt8) ( d[ 3 ] * 17 ) : 255 );
    else
        colour = SRgba8( (UInt8) ( d[ 0 ] * 16 + d[ 1 ] ), (UInt8) ( d[ 2 ] * 16 + d[ 3 ] ), (UInt8) ( d[ 4 ] * 16 + d[ 5 ] ), 8 == digits ? (UInt8) ( d[ 6 ] * 16 + d[ 7 ] ) : 255 );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDrawingValue::FormatColour( const SRgba8& colour )
{GUCEF_TRACE;

    static const char digits[] = "0123456789abcdef";
    char text[ 10 ];
    text[ 0 ] = '#';
    const UInt8 v[ 4 ] = { colour.r, colour.g, colour.b, colour.a };
    const size_t count = 255 == colour.a ? 3 : 4;
    for ( size_t i=0; i<count; ++i )
    {
        text[ 1 + i * 2 ] = digits[ v[ i ] >> 4 ];
        text[ 2 + i * 2 ] = digits[ v[ i ] & 15 ];
    }
    text[ 1 + count * 2 ] = '\0';
    return CORE::CString( text );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
