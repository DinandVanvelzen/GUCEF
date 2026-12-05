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

#include <math.h>
#include <string.h>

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

/** A position in the text with what the grammar of path data needs */
struct SReader
{
    const char* text;
    UInt32 length;
    UInt32 position;

    bool AtEnd( void ) const { return position >= length; }

    void SkipSeparators( void )
    {
        while ( position < length && ( ' ' == text[ position ] || '\t' == text[ position ] || '\n' == text[ position ] || '\r' == text[ position ] || ',' == text[ position ] ) )
            ++position;
    }

    void SkipWhitespace( void )
    {
        while ( position < length && ( ' ' == text[ position ] || '\t' == text[ position ] || '\n' == text[ position ] || '\r' == text[ position ] ) )
            ++position;
    }

    /** True when a number starts here */
    bool AtNumber( void ) const
    {
        if ( position >= length )
            return false;
        const char c = text[ position ];
        return ( c >= '0' && c <= '9' ) || '-' == c || '+' == c || '.' == c;
    }

    /** Reads a number: sign, digits, a point, digits, an exponent. Locale independent. */
    bool ReadNumber( Float64& value )
    {
        SkipSeparators();
        UInt32 p = position;
        bool negative = false;
        if ( p < length && ( '-' == text[ p ] || '+' == text[ p ] ) )
        {
            negative = '-' == text[ p ];
            ++p;
        }
        // all digits form one whole number and the point and exponent only move the decimal position: up to 15 digits and a power of
        // ten that is exact in a double, the result is the double that is closest to the text
        Float64 mantissa = 0.0;
        UInt32 digits = 0;
        Int32 exponent10 = 0;
        while ( p < length && text[ p ] >= '0' && text[ p ] <= '9' )
        {
            if ( digits < 18 )
                mantissa = mantissa * 10.0 + (Float64) ( text[ p ] - '0' );
            else
                ++exponent10;
            ++p;
            ++digits;
        }
        if ( p < length && '.' == text[ p ] )
        {
            ++p;
            while ( p < length && text[ p ] >= '0' && text[ p ] <= '9' )
            {
                if ( digits < 18 )
                {
                    mantissa = mantissa * 10.0 + (Float64) ( text[ p ] - '0' );
                    --exponent10;
                }
                ++p;
                ++digits;
            }
        }
        if ( 0 == digits )
            return false;
        if ( p < length && ( 'e' == text[ p ] || 'E' == text[ p ] ) )
        {
            UInt32 q = p + 1;
            bool expNegative = false;
            if ( q < length && ( '-' == text[ q ] || '+' == text[ q ] ) )
            {
                expNegative = '-' == text[ q ];
                ++q;
            }
            if ( q < length && text[ q ] >= '0' && text[ q ] <= '9' )
            {
                Int32 exponent = 0;
                while ( q < length && text[ q ] >= '0' && text[ q ] <= '9' )
                {
                    if ( exponent < 1000 )
                        exponent = exponent * 10 + ( text[ q ] - '0' );
                    ++q;
                }
                exponent10 += expNegative ? -exponent : exponent;
                p = q;
            }
        }
        if ( exponent10 < 0 )
        {
            Float64 divisor = 1.0;
            for ( Int32 i=exponent10; i<0 && divisor < 1e300; ++i )
                divisor *= 10.0;
            mantissa /= divisor;
        }
        else
        if ( exponent10 > 0 )
        {
            Float64 factor = 1.0;
            for ( Int32 i=0; i<exponent10 && factor < 1e300; ++i )
                factor *= 10.0;
            mantissa *= factor;
        }
        position = p;
        value = negative ? -mantissa : mantissa;
        return true;
    }

    /** An arc flag: a single '0' or '1', that needs no separator behind it */
    bool ReadFlag( bool& flag )
    {
        SkipSeparators();
        if ( position < length && ( '0' == text[ position ] || '1' == text[ position ] ) )
        {
            flag = '1' == text[ position ];
            ++position;
            return true;
        }
        return false;
    }
};

/** The number of values a command takes */
UInt32
ArgumentCount( char command )
{
    switch ( command )
    {
        case 'M': case 'L': case 'T': return 2;
        case 'H': case 'V': return 1;
        case 'C': return 6;
        case 'S': case 'Q': return 4;
        case 'A': return 7;
        default: return 0;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CSvgPathData::Parse( const char* text, UInt32 length, CShapePath& path )
{GUCEF_TRACE;

    if ( GUCEF_NULL == text )
        return 0 == length;

    SReader in;
    in.text = text;
    in.length = length;
    in.position = 0;

    Float64 cx = 0.0, cy = 0.0;             // the current point
    Float64 sx = 0.0, sy = 0.0;             // the start of the contour
    Float64 lastControlX = 0.0, lastControlY = 0.0;
    char previous = 0;                      // the previous command in capitals (for the smooth ones)
    bool first = true;

    in.SkipWhitespace();
    while ( !in.AtEnd() )
    {
        char command = text[ in.position ];
        const bool relative = command >= 'a' && command <= 'z';
        const char upper = relative ? (char) ( command - 'a' + 'A' ) : command;
        if ( 'Z' != upper && 0 == ArgumentCount( upper ) )
            return false;
        if ( first && 'M' != upper )
            return false;
        first = false;
        ++in.position;

        if ( 'Z' == upper )
        {
            path.Close();
            cx = sx;
            cy = sy;
            previous = 'Z';
            in.SkipWhitespace();
            continue;
        }

        // the command and its repeats: a number where a command could start repeats the command
        bool firstOfCommand = true;
        char active = upper;
        do
        {
            Float64 v[ 7 ];
            const UInt32 count = ArgumentCount( active );
            for ( UInt32 i=0; i<count; ++i )
            {
                if ( 'A' == active && ( 3 == i || 4 == i ) )
                {
                    bool flag = false;
                    if ( !in.ReadFlag( flag ) )
                        return false;
                    v[ i ] = flag ? 1.0 : 0.0;
                }
                else
                if ( !in.ReadNumber( v[ i ] ) )
                    return false;
            }
            const Float64 ox = relative ? cx : 0.0, oy = relative ? cy : 0.0;
            switch ( active )
            {
                case 'M':
                    cx = v[ 0 ] + ox;
                    cy = v[ 1 ] + oy;
                    path.MoveTo( cx, cy );
                    sx = cx;
                    sy = cy;
                    // the numbers after the first pair of a move are lines
                    active = 'L';
                    previous = 'M';
                    break;
                case 'L':
                    cx = v[ 0 ] + ox;
                    cy = v[ 1 ] + oy;
                    path.LineTo( cx, cy );
                    previous = 'L';
                    break;
                case 'H':
                    cx = v[ 0 ] + ox;
                    path.LineTo( cx, cy );
                    previous = 'H';
                    break;
                case 'V':
                    cy = v[ 0 ] + oy;
                    path.LineTo( cx, cy );
                    previous = 'V';
                    break;
                case 'C':
                    path.CubicTo( v[ 0 ] + ox, v[ 1 ] + oy, v[ 2 ] + ox, v[ 3 ] + oy, v[ 4 ] + ox, v[ 5 ] + oy );
                    lastControlX = v[ 2 ] + ox;
                    lastControlY = v[ 3 ] + oy;
                    cx = v[ 4 ] + ox;
                    cy = v[ 5 ] + oy;
                    previous = 'C';
                    break;
                case 'S':
                {
                    // the first control point is the reflection of the last control point of a cubic before it
                    const Float64 c1x = 'C' == previous || 'S' == previous ? 2.0 * cx - lastControlX : cx;
                    const Float64 c1y = 'C' == previous || 'S' == previous ? 2.0 * cy - lastControlY : cy;
                    path.CubicTo( c1x, c1y, v[ 0 ] + ox, v[ 1 ] + oy, v[ 2 ] + ox, v[ 3 ] + oy );
                    lastControlX = v[ 0 ] + ox;
                    lastControlY = v[ 1 ] + oy;
                    cx = v[ 2 ] + ox;
                    cy = v[ 3 ] + oy;
                    previous = 'S';
                    break;
                }
                case 'Q':
                    path.QuadTo( v[ 0 ] + ox, v[ 1 ] + oy, v[ 2 ] + ox, v[ 3 ] + oy );
                    lastControlX = v[ 0 ] + ox;
                    lastControlY = v[ 1 ] + oy;
                    cx = v[ 2 ] + ox;
                    cy = v[ 3 ] + oy;
                    previous = 'Q';
                    break;
                case 'T':
                {
                    const Float64 qx = 'Q' == previous || 'T' == previous ? 2.0 * cx - lastControlX : cx;
                    const Float64 qy = 'Q' == previous || 'T' == previous ? 2.0 * cy - lastControlY : cy;
                    path.QuadTo( qx, qy, v[ 0 ] + ox, v[ 1 ] + oy );
                    lastControlX = qx;
                    lastControlY = qy;
                    cx = v[ 0 ] + ox;
                    cy = v[ 1 ] + oy;
                    previous = 'T';
                    break;
                }
                case 'A':
                    path.ArcTo( v[ 0 ], v[ 1 ], v[ 2 ], v[ 3 ] != 0.0, v[ 4 ] != 0.0, v[ 5 ] + ox, v[ 6 ] + oy );
                    cx = v[ 5 ] + ox;
                    cy = v[ 6 ] + oy;
                    previous = 'A';
                    break;
                default:
                    return false;
            }
            firstOfCommand = false;
            in.SkipSeparators();
        }
        while ( !firstOfCommand && in.AtNumber() );
        in.SkipWhitespace();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSvgPathData::Parse( const CORE::CString& text, CShapePath& path )
{GUCEF_TRACE;

    return Parse( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0, path );
}

/*-------------------------------------------------------------------------*/

bool
CSvgPathData::ParseNumber( const CORE::CString& text, Float64& value )
{GUCEF_TRACE;

    SReader in;
    in.text = text.C_String();
    in.length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    in.position = 0;
    in.SkipWhitespace();
    if ( !in.ReadNumber( value ) )
        return false;
    in.SkipWhitespace();
    return in.AtEnd();
}

/*-------------------------------------------------------------------------*/

bool
CSvgPathData::ParseNumberList( const CORE::CString& text, GUCEF::vector< Float64 >& values )
{GUCEF_TRACE;

    SReader in;
    in.text = text.C_String();
    in.length = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    in.position = 0;
    in.SkipSeparators();
    while ( !in.AtEnd() )
    {
        Float64 value = 0.0;
        if ( !in.ReadNumber( value ) )
            return false;
        values.push_back( value );
        in.SkipSeparators();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSvgPathData::FormatNumber( Float64 value, UInt32 decimals )
{GUCEF_TRACE;

    if ( value != value )
        return "0";
    if ( decimals > 9 )
        decimals = 9;
    const bool negative = value < 0.0;
    Float64 magnitude = negative ? -value : value;
    if ( magnitude > 1e15 )
        magnitude = 1e15;
    Float64 scale = 1.0;
    for ( UInt32 i=0; i<decimals; ++i )
        scale *= 10.0;
    const Float64 scaled = floor( magnitude * scale + 0.5 );
    const Float64 whole = floor( scaled / scale );
    Int64 fraction = (Int64) ( scaled - whole * scale );
    char digits[ 40 ];
    UInt32 n = 0;
    Float64 w = whole;
    if ( w < 1.0 )
        digits[ n++ ] = '0';
    while ( w >= 1.0 && n < 24 )
    {
        const Float64 next = floor( w / 10.0 );
        digits[ n++ ] = (char) ( '0' + (int) ( w - next * 10.0 ) );
        w = next;
    }
    char out[ 64 ];
    UInt32 o = 0;
    if ( negative && ( scaled > 0.0 ) )
        out[ o++ ] = '-';
    while ( n > 0 )
        out[ o++ ] = digits[ --n ];
    if ( decimals > 0 && fraction > 0 )
    {
        char frac[ 12 ];
        for ( UInt32 i=decimals; i>0; --i )
        {
            frac[ i - 1 ] = (char) ( '0' + (int) ( fraction % 10 ) );
            fraction /= 10;
        }
        UInt32 end = decimals;
        while ( end > 0 && '0' == frac[ end - 1 ] )
            --end;
        out[ o++ ] = '.';
        for ( UInt32 i=0; i<end; ++i )
            out[ o++ ] = frac[ i ];
    }
    out[ o ] = '\0';
    return CORE::CString( out );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSvgPathData::Write( const CShapePath& path, UInt32 decimals )
{GUCEF_TRACE;

    CORE::CString result;
    const Float64* p = path.GetPointData();
    UInt32 used = 0;
    for ( UInt32 i=0; i<path.GetCommandCount(); ++i )
    {
        if ( i > 0 )
            result += " ";
        switch ( path.GetCommand( i ) )
        {
            case PATHCOMMAND_MOVE_TO:
                result += "M " + FormatNumber( p[ used * 2 ], decimals ) + " " + FormatNumber( p[ used * 2 + 1 ], decimals );
                used += 1;
                break;
            case PATHCOMMAND_LINE_TO:
                result += "L " + FormatNumber( p[ used * 2 ], decimals ) + " " + FormatNumber( p[ used * 2 + 1 ], decimals );
                used += 1;
                break;
            case PATHCOMMAND_QUAD_TO:
                result += "Q";
                for ( UInt32 k=0; k<2; ++k )
                    result += " " + FormatNumber( p[ ( used + k ) * 2 ], decimals ) + " " + FormatNumber( p[ ( used + k ) * 2 + 1 ], decimals );
                used += 2;
                break;
            case PATHCOMMAND_CUBIC_TO:
                result += "C";
                for ( UInt32 k=0; k<3; ++k )
                    result += " " + FormatNumber( p[ ( used + k ) * 2 ], decimals ) + " " + FormatNumber( p[ ( used + k ) * 2 + 1 ], decimals );
                used += 3;
                break;
            case PATHCOMMAND_CLOSE:
                result += "Z";
                break;
            default:
                break;
        }
    }
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
