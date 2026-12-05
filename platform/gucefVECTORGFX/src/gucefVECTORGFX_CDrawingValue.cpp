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
      m_text()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingValue::CDrawingValue( const CORE::CString& text )
    : m_isParameter( false ) ,
      m_text( text )
{GUCEF_TRACE;

    if ( text.Length() > 1 && '$' == text.C_String()[ 0 ] )
    {
        m_isParameter = true;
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

    return m_isParameter ? CORE::CString( "$" ) + m_text : m_text;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingValue::operator==( const CDrawingValue& other ) const
{GUCEF_TRACE;

    return m_isParameter == other.m_isParameter && m_text == other.m_text;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingValue::ResolveText( const CDrawingParameters& parameters, CORE::CString& text ) const
{GUCEF_TRACE;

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
