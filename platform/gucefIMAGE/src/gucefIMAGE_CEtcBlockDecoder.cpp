/*
 *  gucefIMAGE: GUCEF module providing image utilities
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

#include "gucefIMAGE_CEtcBlockDecoder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CEtcBlockDecoder::SmallBlockSize = 8;
const UInt32 CEtcBlockDecoder::LargeBlockSize = 16;
const UInt32 CEtcBlockDecoder::BlockOutputSize = 64;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The intensity modifiers of ETC1 and ETC2 per codeword table, by pixel index ( most significant bit << 1 ) | least significant bit */
const Int32 EtcModifiers[ 8 ][ 4 ] =
{
    { 2, 8, -2, -8 }, { 5, 17, -5, -17 }, { 9, 29, -9, -29 }, { 13, 42, -13, -42 },
    { 18, 60, -18, -60 }, { 24, 80, -24, -80 }, { 33, 106, -33, -106 }, { 47, 183, -47, -183 }
};

/** The distances of the paint colours of the T and H modes */
const Int32 EtcDistances[ 8 ] = { 3, 6, 11, 16, 23, 32, 41, 64 };

/** The modifiers of EAC per table */
const Int32 EacModifiers[ 16 ][ 8 ] =
{
    { -3, -6, -9, -15, 2, 5, 8, 14 }, { -3, -7, -10, -13, 2, 6, 9, 12 }, { -2, -5, -8, -13, 1, 4, 7, 12 }, { -2, -4, -6, -13, 1, 3, 5, 12 },
    { -3, -6, -8, -12, 2, 5, 7, 11 }, { -3, -7, -9, -11, 2, 6, 8, 10 }, { -4, -7, -8, -11, 3, 6, 7, 10 }, { -3, -5, -8, -11, 2, 4, 7, 10 },
    { -2, -6, -8, -10, 1, 5, 7, 9 }, { -2, -5, -8, -10, 1, 4, 7, 9 }, { -2, -4, -8, -10, 1, 3, 7, 9 }, { -2, -5, -7, -10, 1, 4, 6, 9 },
    { -3, -4, -7, -10, 2, 3, 6, 9 }, { -1, -2, -3, -10, 0, 1, 2, 9 }, { -4, -6, -8, -9, 3, 5, 7, 8 }, { -3, -5, -7, -9, 2, 4, 6, 8 }
};

/*-------------------------------------------------------------------------*/

inline Int32
Clamp255( Int32 value )
{
    return value < 0 ? 0 : ( value > 255 ? 255 : value );
}

/*-------------------------------------------------------------------------*/

inline Int32
Expand4( Int32 value )
{
    return value * 17;
}

/*-------------------------------------------------------------------------*/

inline Int32
Expand5( Int32 value )
{
    return ( value << 3 ) | ( value >> 2 );
}

/*-------------------------------------------------------------------------*/

inline Int32
Expand6( Int32 value )
{
    return ( value << 2 ) | ( value >> 4 );
}

/*-------------------------------------------------------------------------*/

inline Int32
Expand7( Int32 value )
{
    return ( value << 1 ) | ( value >> 6 );
}

/*-------------------------------------------------------------------------*/

/** The two bit index of the texel at column x and row y: the bits are stored per column */
inline UInt32
GetEtcPixelIndex( const UInt8* block, UInt32 x, UInt32 y )
{
    const UInt32 bit = x * 4 + y;
    const UInt32 msb = ( (UInt32) block[ 4 ] << 8 ) | block[ 5 ];
    const UInt32 lsb = ( (UInt32) block[ 6 ] << 8 ) | block[ 7 ];
    return ( ( ( msb >> bit ) & 1 ) << 1 ) | ( ( lsb >> bit ) & 1 );
}

/*-------------------------------------------------------------------------*/

inline void
SetTexel( UInt8* texels, UInt32 x, UInt32 y, Int32 r, Int32 g, Int32 b, Int32 a )
{
    UInt8* texel = texels + ( y * 4 + x ) * 4;
    texel[ 0 ] = (UInt8) Clamp255( r );
    texel[ 1 ] = (UInt8) Clamp255( g );
    texel[ 2 ] = (UInt8) Clamp255( b );
    texel[ 3 ] = (UInt8) a;
}

/*-------------------------------------------------------------------------*/

inline Int32
SignExtend3( Int32 value )
{
    return value >= 4 ? value - 8 : value;
}

/*-------------------------------------------------------------------------*/

/** Individual and differential mode of ETC1 and ETC2 */
void
DecodeEtcColourModes( const UInt8* block, bool isDifferential, bool hasPunchThrough, bool isOpaque, UInt8* texels )
{GUCEF_TRACE;

    Int32 base[ 2 ][ 3 ];
    if ( isDifferential )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            Int32 first = block[ c ] >> 3;
            Int32 second = first + SignExtend3( block[ c ] & 7 );
            if ( second < 0 )
                second = 0;
            else
            if ( second > 31 )
                second = 31;
            base[ 0 ][ c ] = Expand5( first );
            base[ 1 ][ c ] = Expand5( second );
        }
    }
    else
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            base[ 0 ][ c ] = Expand4( block[ c ] >> 4 );
            base[ 1 ][ c ] = Expand4( block[ c ] & 15 );
        }
    }
    const UInt32 tables[ 2 ] = { (UInt32) ( block[ 3 ] >> 5 ) & 7, (UInt32) ( block[ 3 ] >> 2 ) & 7 };
    const bool isFlipped = 0 != ( block[ 3 ] & 1 );

    for ( UInt32 y=0; y<4; ++y )
    {
        for ( UInt32 x=0; x<4; ++x )
        {
            const UInt32 subBlock = isFlipped ? ( y >> 1 ) : ( x >> 1 );
            const UInt32 index = GetEtcPixelIndex( block, x, y );
            if ( hasPunchThrough && !isOpaque && 2 == index )
            {
                SetTexel( texels, x, y, 0, 0, 0, 0 );
                continue;
            }
            Int32 modifier = EtcModifiers[ tables[ subBlock ] ][ index ];
            if ( hasPunchThrough && !isOpaque && ( 0 == index || 2 == index ) )
                modifier = 0;
            SetTexel( texels, x, y, base[ subBlock ][ 0 ] + modifier, base[ subBlock ][ 1 ] + modifier, base[ subBlock ][ 2 ] + modifier, 255 );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Fills the texels from four paint colours, for the T and H modes */
void
DecodeEtcPaintColours( const UInt8* block, const Int32 paint[ 4 ][ 3 ], bool hasPunchThrough, bool isOpaque, UInt8* texels )
{GUCEF_TRACE;

    for ( UInt32 y=0; y<4; ++y )
    {
        for ( UInt32 x=0; x<4; ++x )
        {
            const UInt32 index = GetEtcPixelIndex( block, x, y );
            if ( hasPunchThrough && !isOpaque && 2 == index )
                SetTexel( texels, x, y, 0, 0, 0, 0 );
            else
                SetTexel( texels, x, y, paint[ index ][ 0 ], paint[ index ][ 1 ], paint[ index ][ 2 ], 255 );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
DecodeEtcTMode( const UInt8* block, bool hasPunchThrough, bool isOpaque, UInt8* texels )
{GUCEF_TRACE;

    const Int32 r1 = ( ( block[ 0 ] >> 1 ) & 12 ) | ( block[ 0 ] & 3 );
    const Int32 g1 = block[ 1 ] >> 4;
    const Int32 b1 = block[ 1 ] & 15;
    const Int32 r2 = block[ 2 ] >> 4;
    const Int32 g2 = block[ 2 ] & 15;
    const Int32 b2 = block[ 3 ] >> 4;
    const Int32 distance = EtcDistances[ ( ( block[ 3 ] >> 1 ) & 6 ) | ( block[ 3 ] & 1 ) ];

    Int32 paint[ 4 ][ 3 ];
    paint[ 0 ][ 0 ] = Expand4( r1 ); paint[ 0 ][ 1 ] = Expand4( g1 ); paint[ 0 ][ 2 ] = Expand4( b1 );
    paint[ 2 ][ 0 ] = Expand4( r2 ); paint[ 2 ][ 1 ] = Expand4( g2 ); paint[ 2 ][ 2 ] = Expand4( b2 );
    for ( UInt32 c=0; c<3; ++c )
    {
        paint[ 1 ][ c ] = Clamp255( paint[ 2 ][ c ] + distance );
        paint[ 3 ][ c ] = Clamp255( paint[ 2 ][ c ] - distance );
    }
    DecodeEtcPaintColours( block, paint, hasPunchThrough, isOpaque, texels );
}

/*-------------------------------------------------------------------------*/

void
DecodeEtcHMode( const UInt8* block, bool hasPunchThrough, bool isOpaque, UInt8* texels )
{GUCEF_TRACE;

    const Int32 r1 = ( block[ 0 ] >> 3 ) & 15;
    const Int32 g1 = ( ( block[ 0 ] & 7 ) << 1 ) | ( ( block[ 1 ] >> 4 ) & 1 );
    const Int32 b1 = ( block[ 1 ] & 8 ) | ( ( block[ 1 ] & 3 ) << 1 ) | ( ( block[ 2 ] >> 7 ) & 1 );
    const Int32 r2 = ( block[ 2 ] >> 3 ) & 15;
    const Int32 g2 = ( ( block[ 2 ] & 7 ) << 1 ) | ( ( block[ 3 ] >> 7 ) & 1 );
    const Int32 b2 = ( block[ 3 ] >> 3 ) & 15;
    const bool firstIsGreater = ( ( r1 << 8 ) | ( g1 << 4 ) | b1 ) >= ( ( r2 << 8 ) | ( g2 << 4 ) | b2 );
    const Int32 distance = EtcDistances[ ( block[ 3 ] & 4 ) | ( ( block[ 3 ] & 1 ) << 1 ) | ( firstIsGreater ? 1 : 0 ) ];

    Int32 paint[ 4 ][ 3 ];
    const Int32 colour1[ 3 ] = { Expand4( r1 ), Expand4( g1 ), Expand4( b1 ) };
    const Int32 colour2[ 3 ] = { Expand4( r2 ), Expand4( g2 ), Expand4( b2 ) };
    for ( UInt32 c=0; c<3; ++c )
    {
        paint[ 0 ][ c ] = Clamp255( colour1[ c ] + distance );
        paint[ 1 ][ c ] = Clamp255( colour1[ c ] - distance );
        paint[ 2 ][ c ] = Clamp255( colour2[ c ] + distance );
        paint[ 3 ][ c ] = Clamp255( colour2[ c ] - distance );
    }
    DecodeEtcPaintColours( block, paint, hasPunchThrough, isOpaque, texels );
}

/*-------------------------------------------------------------------------*/

void
DecodeEtcPlanarMode( const UInt8* block, UInt8* texels )
{GUCEF_TRACE;

    const Int32 ro = ( block[ 0 ] >> 1 ) & 63;
    const Int32 go = ( ( block[ 0 ] & 1 ) << 6 ) | ( ( block[ 1 ] >> 1 ) & 63 );
    const Int32 bo = ( ( block[ 1 ] & 1 ) << 5 ) | ( block[ 2 ] & 0x18 ) | ( ( block[ 2 ] & 3 ) << 1 ) | ( ( block[ 3 ] >> 7 ) & 1 );
    const Int32 rh = ( ( block[ 3 ] >> 1 ) & 0x3E ) | ( block[ 3 ] & 1 );
    const Int32 gh = ( block[ 4 ] >> 1 ) & 127;
    const Int32 bh = ( ( block[ 4 ] & 1 ) << 5 ) | ( ( block[ 5 ] >> 3 ) & 31 );
    const Int32 rv = ( ( block[ 5 ] & 7 ) << 3 ) | ( ( block[ 6 ] >> 5 ) & 7 );
    const Int32 gv = ( ( block[ 6 ] & 31 ) << 2 ) | ( ( block[ 7 ] >> 6 ) & 3 );
    const Int32 bv = block[ 7 ] & 63;

    const Int32 o[ 3 ] = { Expand6( ro ), Expand7( go ), Expand6( bo ) };
    const Int32 h[ 3 ] = { Expand6( rh ), Expand7( gh ), Expand6( bh ) };
    const Int32 v[ 3 ] = { Expand6( rv ), Expand7( gv ), Expand6( bv ) };
    for ( UInt32 y=0; y<4; ++y )
    {
        for ( UInt32 x=0; x<4; ++x )
        {
            Int32 rgb[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
                rgb[ c ] = ( (Int32) x * ( h[ c ] - o[ c ] ) + (Int32) y * ( v[ c ] - o[ c ] ) + 4 * o[ c ] + 2 ) >> 2;
            SetTexel( texels, x, y, rgb[ 0 ], rgb[ 1 ], rgb[ 2 ], 255 );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Decodes an ETC2 colour block: the mode follows from the differential bit and the overflow of the base colours */
void
DecodeEtc2Colour( const UInt8* block, bool hasPunchThrough, UInt8* texels )
{GUCEF_TRACE;

    const bool diffBit = 0 != ( block[ 3 ] & 2 );
    // with punch-through alpha the bit says the block is opaque and the differential mode is always the one in use
    const bool isDifferential = hasPunchThrough ? true : diffBit;
    const bool isOpaque = hasPunchThrough ? diffBit : true;
    if ( isDifferential )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 sum = ( block[ c ] >> 3 ) + SignExtend3( block[ c ] & 7 );
            if ( sum < 0 || sum > 31 )
            {
                if ( 0 == c )
                    DecodeEtcTMode( block, hasPunchThrough, isOpaque, texels );
                else
                if ( 1 == c )
                    DecodeEtcHMode( block, hasPunchThrough, isOpaque, texels );
                else
                    DecodeEtcPlanarMode( block, texels );
                return;
            }
        }
    }
    DecodeEtcColourModes( block, isDifferential, hasPunchThrough, isOpaque, texels );
}

/*-------------------------------------------------------------------------*/

/** The 16 modifier selections of an EAC block */
inline UInt32
GetEacIndex( const UInt8* block, UInt32 x, UInt32 y )
{
    const UInt32 pixel = x * 4 + y;
    const UInt32 shift = 45 - 3 * pixel;
    UInt64 bits = 0;
    for ( UInt32 i=2; i<8; ++i )
        bits = ( bits << 8 ) | block[ i ];
    return (UInt32) ( ( bits >> shift ) & 7 );
}

/*-------------------------------------------------------------------------*/

/** The 8 bit alpha of an EAC block */
void
DecodeEacAlpha( const UInt8* block, UInt8* texels )
{GUCEF_TRACE;

    const Int32 base = block[ 0 ];
    const Int32 multiplier = block[ 1 ] >> 4;
    const Int32* table = EacModifiers[ block[ 1 ] & 15 ];
    for ( UInt32 y=0; y<4; ++y )
        for ( UInt32 x=0; x<4; ++x )
            texels[ ( y * 4 + x ) * 4 + 3 ] = (UInt8) Clamp255( base + table[ GetEacIndex( block, x, y ) ] * multiplier );
}

/*-------------------------------------------------------------------------*/

/** The 11 bit values of an EAC block as 8 bit values */
void
DecodeEacChannel( const UInt8* block, bool isSigned, UInt8 values[ 16 ] )
{GUCEF_TRACE;

    const Int32 multiplier = ( block[ 1 ] >> 4 ) != 0 ? ( block[ 1 ] >> 4 ) * 8 : 1;
    const Int32* table = EacModifiers[ block[ 1 ] & 15 ];
    Int32 base = 0;
    if ( isSigned )
    {
        base = (Int32) (Int8) block[ 0 ];
        if ( base < -127 )
            base = -127;
        base *= 8;
    }
    else
    {
        base = (Int32) block[ 0 ] * 8 + 4;
    }
    for ( UInt32 y=0; y<4; ++y )
    {
        for ( UInt32 x=0; x<4; ++x )
        {
            Int32 value = base + table[ GetEacIndex( block, x, y ) ] * multiplier;
            if ( isSigned )
            {
                if ( value < -1023 )
                    value = -1023;
                else
                if ( value > 1023 )
                    value = 1023;
                values[ y * 4 + x ] = (UInt8) ( ( ( value + 1023 ) * 255 + 1023 ) / 2046 );
            }
            else
            {
                if ( value < 0 )
                    value = 0;
                else
                if ( value > 2047 )
                    value = 2047;
                values[ y * 4 + x ] = (UInt8) ( ( value * 255 + 1023 ) / 2047 );
            }
        }
    }
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CEtcBlockDecoder::DecodeEtc1( const UInt8* block, UInt8* texels )
{GUCEF_TRACE;

    DecodeEtcColourModes( block, 0 != ( block[ 3 ] & 2 ), false, true, texels );
}

/*-------------------------------------------------------------------------*/

void
CEtcBlockDecoder::DecodeEtc2Rgb( const UInt8* block, UInt8* texels )
{GUCEF_TRACE;

    DecodeEtc2Colour( block, false, texels );
}

/*-------------------------------------------------------------------------*/

void
CEtcBlockDecoder::DecodeEtc2Rgba1( const UInt8* block, UInt8* texels )
{GUCEF_TRACE;

    DecodeEtc2Colour( block, true, texels );
}

/*-------------------------------------------------------------------------*/

void
CEtcBlockDecoder::DecodeEtc2Rgba8( const UInt8* block, UInt8* texels )
{GUCEF_TRACE;

    DecodeEtc2Colour( block + 8, false, texels );
    DecodeEacAlpha( block, texels );
}

/*-------------------------------------------------------------------------*/

void
CEtcBlockDecoder::DecodeEacR11( const UInt8* block, bool isSigned, UInt8* texels )
{GUCEF_TRACE;

    UInt8 red[ 16 ];
    DecodeEacChannel( block, isSigned, red );
    for ( UInt32 i=0; i<16; ++i )
    {
        texels[ i * 4 ] = red[ i ];
        texels[ i * 4 + 1 ] = 0;
        texels[ i * 4 + 2 ] = 0;
        texels[ i * 4 + 3 ] = 255;
    }
}

/*-------------------------------------------------------------------------*/

void
CEtcBlockDecoder::DecodeEacRg11( const UInt8* block, bool isSigned, UInt8* texels )
{GUCEF_TRACE;

    UInt8 red[ 16 ];
    UInt8 green[ 16 ];
    DecodeEacChannel( block, isSigned, red );
    DecodeEacChannel( block + 8, isSigned, green );
    for ( UInt32 i=0; i<16; ++i )
    {
        texels[ i * 4 ] = red[ i ];
        texels[ i * 4 + 1 ] = green[ i ];
        texels[ i * 4 + 2 ] = 0;
        texels[ i * 4 + 3 ] = 255;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
