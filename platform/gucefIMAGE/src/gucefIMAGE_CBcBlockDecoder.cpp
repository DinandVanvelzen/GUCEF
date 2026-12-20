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

#ifndef GUCEF_MATH_CFLOAT16_H
#include "gucefMATH_CFloat16.h"
#define GUCEF_MATH_CFLOAT16_H
#endif /* GUCEF_MATH_CFLOAT16_H ? */

#ifndef GUCEF_IMAGE_CBC6HFORMAT_H
#include "gucefIMAGE_CBc6hFormat.h"
#define GUCEF_IMAGE_CBC6HFORMAT_H
#endif /* GUCEF_IMAGE_CBC6HFORMAT_H ? */

#include "gucefIMAGE_CBcBlockDecoder.h"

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

const UInt32 CBcBlockDecoder::SmallBlockSize = 8;
const UInt32 CBcBlockDecoder::LargeBlockSize = 16;
const UInt32 CBcBlockDecoder::BlockOutputSize8Bit = 64;
const UInt32 CBcBlockDecoder::BlockOutputFloatCount = 64;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 Bc7Partition3[ 64 ] =
{
    0xAA685050U, 0x6A5A5040U, 0x5A5A4200U, 0x5450A0A8U, 0xA5A50000U, 0xA0A05050U, 0x5555A0A0U, 0x5A5A5050U,
    0xAA550000U, 0xAA555500U, 0xAAAA5500U, 0x90909090U, 0x94949494U, 0xA4A4A4A4U, 0xA9A59450U, 0x2A0A4250U,
    0xA5945040U, 0x0A425054U, 0xA5A5A500U, 0x55A0A0A0U, 0xA8A85454U, 0x6A6A4040U, 0xA4A45000U, 0x1A1A0500U,
    0x0050A4A4U, 0xAAA59090U, 0x14696914U, 0x69691400U, 0xA08585A0U, 0xAA821414U, 0x50A4A450U, 0x6A5A0200U,
    0xA9A58000U, 0x5090A0A8U, 0xA8A09050U, 0x24242424U, 0x00AA5500U, 0x24924924U, 0x24499224U, 0x50A50A50U,
    0x500AA550U, 0xAAAA4444U, 0x66660000U, 0xA5A0A5A0U, 0x50A050A0U, 0x69286928U, 0x44AAAA44U, 0x66666600U,
    0xAA444444U, 0x54A854A8U, 0x95809580U, 0x96969600U, 0xA85454A8U, 0x80959580U, 0xAA141414U, 0x96960000U,
    0xAAAA1414U, 0xA05050A0U, 0xA0A5A5A0U, 0x96000000U, 0x40804080U, 0xA9A8A9A8U, 0xAAAAAA44U, 0x2A4A5254U
};

const UInt8 Bc7Anchor3Second[ 64 ] =
{
    3, 3, 15, 15, 8, 3, 15, 15,
    8, 8, 6, 6, 6, 5, 3, 3,
    3, 3, 8, 15, 3, 3, 6, 10,
    5, 8, 8, 6, 8, 5, 15, 15,
    8, 15, 3, 5, 6, 10, 8, 15,
    15, 3, 15, 5, 15, 15, 15, 15,
    3, 15, 5, 5, 5, 8, 5, 10,
    5, 10, 8, 13, 15, 12, 3, 3
};

const UInt8 Bc7Anchor3Third[ 64 ] =
{
    15, 8, 8, 3, 15, 15, 3, 8,
    15, 15, 15, 15, 15, 15, 15, 8,
    15, 8, 15, 3, 15, 8, 15, 8,
    3, 15, 6, 10, 15, 15, 10, 8,
    15, 3, 15, 10, 10, 8, 9, 10,
    6, 15, 8, 15, 3, 6, 6, 8,
    15, 3, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 15, 3, 15, 15, 8
};


/*-------------------------------------------------------------------------*/

/** Interpolation weights of the indices of 2 bits, out of 64 */
const UInt8 Weights2[ 4 ] = { 0, 21, 43, 64 };

/*-------------------------------------------------------------------------*/

/** Reads the bits of a 16 byte block from the least significant bit of the first byte on */
class CBlockBitReader
{
    public:

    explicit CBlockBitReader( const UInt8* block )
        : m_block( block ) ,
          m_position( 0 )
    {
    }

    UInt32 Take( UInt32 count )
    {
        UInt32 result = 0;
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( m_position < 128 )
                result |= (UInt32) ( ( m_block[ m_position >> 3 ] >> ( m_position & 7 ) ) & 1 ) << i;
            ++m_position;
        }
        return result;
    }

    UInt32 GetPosition( void ) const
    {
        return m_position;
    }

    void SetPosition( UInt32 position )
    {
        m_position = position;
    }

    private:

    const UInt8* m_block;
    UInt32 m_position;
};

/*-------------------------------------------------------------------------*/

inline UInt32
ReadLe16( const UInt8* data )
{
    return (UInt32) data[ 0 ] | ( (UInt32) data[ 1 ] << 8 );
}

/*-------------------------------------------------------------------------*/

inline UInt32
ReadLe32( const UInt8* data )
{
    return (UInt32) data[ 0 ] | ( (UInt32) data[ 1 ] << 8 ) | ( (UInt32) data[ 2 ] << 16 ) | ( (UInt32) data[ 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

/** The 4 colours of the colour block of BC1 to BC3 as RGBA bytes; 'allowsAlpha' is set for BC1, where c0 <= c1 selects 3 colours and transparent black */
void
GetBcColourPalette( const UInt8* block, bool allowsAlpha, UInt8 palette[ 4 ][ 4 ] )
{GUCEF_TRACE;

    const UInt32 c0 = ReadLe16( block );
    const UInt32 c1 = ReadLe16( block + 2 );
    UInt32 channels0[ 3 ], channels1[ 3 ];
    channels0[ 0 ] = ( c0 >> 11 ) & 31; channels0[ 1 ] = ( c0 >> 5 ) & 63; channels0[ 2 ] = c0 & 31;
    channels1[ 0 ] = ( c1 >> 11 ) & 31; channels1[ 1 ] = ( c1 >> 5 ) & 63; channels1[ 2 ] = c1 & 31;
    for ( UInt32 i=0; i<3; ++i )
    {
        const UInt32 e0 = i == 1 ? ( ( channels0[ i ] << 2 ) | ( channels0[ i ] >> 4 ) ) : ( ( channels0[ i ] << 3 ) | ( channels0[ i ] >> 2 ) );
        const UInt32 e1 = i == 1 ? ( ( channels1[ i ] << 2 ) | ( channels1[ i ] >> 4 ) ) : ( ( channels1[ i ] << 3 ) | ( channels1[ i ] >> 2 ) );
        palette[ 0 ][ i ] = (UInt8) e0;
        palette[ 1 ][ i ] = (UInt8) e1;
        if ( c0 > c1 || !allowsAlpha )
        {
            palette[ 2 ][ i ] = (UInt8) ( ( 2 * e0 + e1 ) / 3 );
            palette[ 3 ][ i ] = (UInt8) ( ( e0 + 2 * e1 ) / 3 );
        }
        else
        {
            palette[ 2 ][ i ] = (UInt8) ( ( e0 + e1 ) / 2 );
            palette[ 3 ][ i ] = 0;
        }
    }
    palette[ 0 ][ 3 ] = 255;
    palette[ 1 ][ 3 ] = 255;
    palette[ 2 ][ 3 ] = 255;
    palette[ 3 ][ 3 ] = ( c0 > c1 || !allowsAlpha ) ? 255 : 0;
}

/*-------------------------------------------------------------------------*/

/** Writes the 16 texels of the colour block, the alpha of the texels is left to the caller when 'writeAlpha' is not set */
void
DecodeColourBlock( const UInt8* block, bool allowsAlpha, bool writeAlpha, UInt8* texels )
{GUCEF_TRACE;

    UInt8 palette[ 4 ][ 4 ];
    GetBcColourPalette( block, allowsAlpha, palette );
    const UInt32 indices = ReadLe32( block + 4 );
    for ( UInt32 i=0; i<16; ++i )
    {
        const UInt8* colour = palette[ ( indices >> ( 2 * i ) ) & 3 ];
        texels[ i * 4 ] = colour[ 0 ];
        texels[ i * 4 + 1 ] = colour[ 1 ];
        texels[ i * 4 + 2 ] = colour[ 2 ];
        if ( writeAlpha )
            texels[ i * 4 + 3 ] = colour[ 3 ];
    }
}

/*-------------------------------------------------------------------------*/

/** The 16 values of the single channel block of BC3 alpha and BC4 and BC5 (unsigned), as 8 bit values */
void
DecodeUnsignedChannelBlock( const UInt8* block, UInt8 values[ 16 ] )
{GUCEF_TRACE;

    const UInt32 a0 = block[ 0 ];
    const UInt32 a1 = block[ 1 ];
    UInt32 palette[ 8 ];
    palette[ 0 ] = a0;
    palette[ 1 ] = a1;
    if ( a0 > a1 )
    {
        for ( UInt32 i=1; i<7; ++i )
            palette[ i + 1 ] = ( ( 7 - i ) * a0 + i * a1 ) / 7;
    }
    else
    {
        for ( UInt32 i=1; i<5; ++i )
            palette[ i + 1 ] = ( ( 5 - i ) * a0 + i * a1 ) / 5;
        palette[ 6 ] = 0;
        palette[ 7 ] = 255;
    }
    UInt32 bits = 0;
    UInt32 bitCount = 0;
    UInt32 position = 2;
    for ( UInt32 i=0; i<16; ++i )
    {
        while ( bitCount < 3 )
        {
            bits |= (UInt32) block[ position++ ] << bitCount;
            bitCount += 8;
        }
        values[ i ] = (UInt8) palette[ bits & 7 ];
        bits >>= 3;
        bitCount -= 3;
    }
}

/*-------------------------------------------------------------------------*/

/** The 16 values of the single channel block of BC4 and BC5 (signed), mapped from [ -1, 1 ] to [ 0, 255 ] */
void
DecodeSignedChannelBlock( const UInt8* block, UInt8 values[ 16 ] )
{GUCEF_TRACE;

    Int32 a0 = (Int8) block[ 0 ];
    Int32 a1 = (Int8) block[ 1 ];
    if ( a0 < -127 )
        a0 = -127;
    if ( a1 < -127 )
        a1 = -127;
    // in units of 1/( 127 * 35 ): the interpolation by 7 and by 5 has a common denominator
    Int32 palette[ 8 ];
    palette[ 0 ] = a0 * 35;
    palette[ 1 ] = a1 * 35;
    if ( a0 > a1 )
    {
        for ( Int32 i=1; i<7; ++i )
            palette[ i + 1 ] = ( ( 7 - i ) * a0 + i * a1 ) * 5;
    }
    else
    {
        for ( Int32 i=1; i<5; ++i )
            palette[ i + 1 ] = ( ( 5 - i ) * a0 + i * a1 ) * 7;
        palette[ 6 ] = -127 * 35;
        palette[ 7 ] = 127 * 35;
    }
    UInt32 bits = 0;
    UInt32 bitCount = 0;
    UInt32 position = 2;
    for ( UInt32 i=0; i<16; ++i )
    {
        while ( bitCount < 3 )
        {
            bits |= (UInt32) block[ position++ ] << bitCount;
            bitCount += 8;
        }
        const Int32 value = palette[ bits & 7 ];
        bits >>= 3;
        bitCount -= 3;
        // ( value / ( 127 * 35 ) + 1 ) / 2 * 255, rounded
        const Int32 scale = 127 * 35 * 2;
        values[ i ] = (UInt8) ( ( ( value + 127 * 35 ) * 255 + scale / 2 ) / scale );
    }
}

/*-------------------------------------------------------------------------*/

/** What a BC7 mode holds. A struct as the rows of a constant table that the compiler initialises as an aggregate */
struct SBc7Mode
{
    UInt8 subsetCount;
    UInt8 partitionBits;
    UInt8 rotationBits;
    UInt8 indexSelectionBits;
    UInt8 colourBits;
    UInt8 alphaBits;
    UInt8 hasUniquePBits;       /**< one p-bit per endpoint */
    UInt8 hasSharedPBits;       /**< one p-bit per subset */
    UInt8 indexBits;
    UInt8 indexBits2;           /**< the width of the second index set of the modes with separate alpha indices, else 0 */
};

const SBc7Mode Bc7Modes[ 8 ] =
{
    { 3, 4, 0, 0, 4, 0, 1, 0, 3, 0 },
    { 2, 6, 0, 0, 6, 0, 0, 1, 3, 0 },
    { 3, 6, 0, 0, 5, 0, 0, 0, 2, 0 },
    { 2, 6, 0, 0, 7, 0, 1, 0, 2, 0 },
    { 1, 0, 2, 1, 5, 6, 0, 0, 2, 3 },
    { 1, 0, 2, 0, 7, 8, 0, 0, 2, 2 },
    { 1, 0, 0, 0, 7, 7, 1, 0, 4, 0 },
    { 2, 6, 0, 0, 5, 5, 1, 0, 2, 0 }
};

/*-------------------------------------------------------------------------*/

inline UInt32
ExpandBits( UInt32 value, UInt32 bitCount )
{
    return ( value << ( 8 - bitCount ) ) | ( value >> ( 2 * bitCount - 8 ) );
}

/*-------------------------------------------------------------------------*/

inline UInt32
GetBc7Weight( UInt32 indexBits, UInt32 index )
{
    switch ( indexBits )
    {
        case 2 : return Weights2[ index & 3 ];
        case 3 : return CBc6hFormat::Weights3[ index & 7 ];
        default : return CBc6hFormat::Weights4[ index & 15 ];
    }
}

/*-------------------------------------------------------------------------*/

inline UInt32
Interpolate( UInt32 e0, UInt32 e1, UInt32 weight )
{
    return ( ( 64 - weight ) * e0 + weight * e1 + 32 ) >> 6;
}

/*-------------------------------------------------------------------------*/

/** Subset of texel 'i' for the partition of a mode with 'subsetCount' subsets */
inline UInt32
GetBc7Subset( UInt32 subsetCount, UInt32 partition, UInt32 i )
{
    if ( 1 == subsetCount )
        return 0;
    if ( 2 == subsetCount )
        return ( CBc6hFormat::Partitions[ partition ] >> i ) & 1;
    return ( Bc7Partition3[ partition ] >> ( 2 * i ) ) & 3;
}

/*-------------------------------------------------------------------------*/

/** Whether texel 'i' is the one of its subset whose index has one bit less */
inline bool
IsBc7AnchorTexel( UInt32 subsetCount, UInt32 partition, UInt32 i )
{
    if ( 0 == i )
        return true;
    if ( 2 == subsetCount )
        return i == CBc6hFormat::Anchors[ partition ];
    if ( 3 == subsetCount )
        return i == Bc7Anchor3Second[ partition ] || i == Bc7Anchor3Third[ partition ];
    return false;
}

/*-------------------------------------------------------------------------*/


inline Int32
SignExtend( Int32 value, UInt32 bitCount )
{
    const Int32 shift = (Int32) ( 32 - bitCount );
    return (Int32) ( (UInt32) value << shift ) >> shift;
}

/*-------------------------------------------------------------------------*/

Float32
FinishBc6h( Int32 value, bool isSigned )
{GUCEF_TRACE;

    UInt32 half = 0;
    if ( !isSigned )
    {
        half = (UInt32) ( ( value * 31 ) >> 6 );
    }
    else
    {
        UInt32 sign = 0;
        if ( value < 0 )
        {
            sign = 0x8000;
            value = -value;
        }
        half = ( (UInt32) ( ( value * 31 ) >> 5 ) ) | sign;
    }
    return MATH::CFloat16::FromBits( (UInt16) half ).ToFloat32();
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CBcBlockDecoder::DecodeBc1( const UInt8* block, UInt8* texels )
{GUCEF_TRACE;

    DecodeColourBlock( block, true, true, texels );
}

/*-------------------------------------------------------------------------*/

void
CBcBlockDecoder::DecodeBc2( const UInt8* block, UInt8* texels )
{GUCEF_TRACE;

    DecodeColourBlock( block + 8, false, false, texels );
    for ( UInt32 i=0; i<16; ++i )
    {
        const UInt32 nibble = ( block[ i >> 1 ] >> ( ( i & 1 ) * 4 ) ) & 15;
        texels[ i * 4 + 3 ] = (UInt8) ( nibble * 17 );
    }
}

/*-------------------------------------------------------------------------*/

void
CBcBlockDecoder::DecodeBc3( const UInt8* block, UInt8* texels )
{GUCEF_TRACE;

    DecodeColourBlock( block + 8, false, false, texels );
    UInt8 alpha[ 16 ];
    DecodeUnsignedChannelBlock( block, alpha );
    for ( UInt32 i=0; i<16; ++i )
        texels[ i * 4 + 3 ] = alpha[ i ];
}

/*-------------------------------------------------------------------------*/

void
CBcBlockDecoder::DecodeBc4( const UInt8* block, bool isSigned, UInt8* texels )
{GUCEF_TRACE;

    UInt8 red[ 16 ];
    if ( isSigned )
        DecodeSignedChannelBlock( block, red );
    else
        DecodeUnsignedChannelBlock( block, red );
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
CBcBlockDecoder::DecodeBc5( const UInt8* block, bool isSigned, UInt8* texels )
{GUCEF_TRACE;

    UInt8 red[ 16 ];
    UInt8 green[ 16 ];
    if ( isSigned )
    {
        DecodeSignedChannelBlock( block, red );
        DecodeSignedChannelBlock( block + 8, green );
    }
    else
    {
        DecodeUnsignedChannelBlock( block, red );
        DecodeUnsignedChannelBlock( block + 8, green );
    }
    for ( UInt32 i=0; i<16; ++i )
    {
        texels[ i * 4 ] = red[ i ];
        texels[ i * 4 + 1 ] = green[ i ];
        texels[ i * 4 + 2 ] = 0;
        texels[ i * 4 + 3 ] = 255;
    }
}

/*-------------------------------------------------------------------------*/

void
CBcBlockDecoder::DecodeBc7( const UInt8* block, UInt8* texels )
{GUCEF_TRACE;

    // the mode is the position of the first set bit
    UInt32 mode = 0;
    while ( mode < 8 && 0 == ( ( block[ 0 ] >> mode ) & 1 ) )
        ++mode;
    if ( mode >= 8 )
    {
        memset( texels, 0, BlockOutputSize8Bit );
        return;
    }
    const SBc7Mode& info = Bc7Modes[ mode ];

    CBlockBitReader bits( block );
    bits.Take( mode + 1 );
    const UInt32 partition = bits.Take( info.partitionBits );
    const UInt32 rotation = bits.Take( info.rotationBits );
    const UInt32 indexSelection = bits.Take( info.indexSelectionBits );

    const UInt32 endpointCount = (UInt32) info.subsetCount * 2;
    UInt32 endpoints[ 6 ][ 4 ];
    for ( UInt32 channel=0; channel<3; ++channel )
        for ( UInt32 i=0; i<endpointCount; ++i )
            endpoints[ i ][ channel ] = bits.Take( info.colourBits );
    for ( UInt32 i=0; i<endpointCount; ++i )
        endpoints[ i ][ 3 ] = info.alphaBits > 0 ? bits.Take( info.alphaBits ) : 255;

    UInt32 pBits[ 6 ] = { 0, 0, 0, 0, 0, 0 };
    if ( 0 != info.hasUniquePBits )
    {
        for ( UInt32 i=0; i<endpointCount; ++i )
            pBits[ i ] = bits.Take( 1 );
    }
    else
    if ( 0 != info.hasSharedPBits )
    {
        for ( UInt32 s=0; s<info.subsetCount; ++s )
        {
            pBits[ s * 2 ] = bits.Take( 1 );
            pBits[ s * 2 + 1 ] = pBits[ s * 2 ];
        }
    }
    const bool hasPBits = 0 != info.hasUniquePBits || 0 != info.hasSharedPBits;

    for ( UInt32 i=0; i<endpointCount; ++i )
    {
        for ( UInt32 channel=0; channel<3; ++channel )
        {
            UInt32 value = endpoints[ i ][ channel ];
            UInt32 bitCount = info.colourBits;
            if ( hasPBits )
            {
                value = ( value << 1 ) | pBits[ i ];
                ++bitCount;
            }
            endpoints[ i ][ channel ] = ExpandBits( value, bitCount );
        }
        if ( info.alphaBits > 0 )
        {
            UInt32 value = endpoints[ i ][ 3 ];
            UInt32 bitCount = info.alphaBits;
            if ( hasPBits )
            {
                value = ( value << 1 ) | pBits[ i ];
                ++bitCount;
            }
            endpoints[ i ][ 3 ] = ExpandBits( value, bitCount );
        }
    }

    // the first index set, then the second one of the modes that have separate alpha indices
    UInt32 indices[ 16 ];
    UInt32 indices2[ 16 ];
    for ( UInt32 i=0; i<16; ++i )
    {
        const bool isAnchor = IsBc7AnchorTexel( info.subsetCount, partition, i );
        indices[ i ] = bits.Take( info.indexBits - ( isAnchor ? 1 : 0 ) );
    }
    if ( info.indexBits2 > 0 )
    {
        for ( UInt32 i=0; i<16; ++i )
            indices2[ i ] = bits.Take( info.indexBits2 - ( 0 == i ? 1 : 0 ) );
    }

    for ( UInt32 i=0; i<16; ++i )
    {
        const UInt32 subset = GetBc7Subset( info.subsetCount, partition, i );
        const UInt32* e0 = endpoints[ subset * 2 ];
        const UInt32* e1 = endpoints[ subset * 2 + 1 ];

        UInt32 colourIndex = indices[ i ];
        UInt32 colourIndexBits = info.indexBits;
        UInt32 alphaIndex = indices[ i ];
        UInt32 alphaIndexBits = info.indexBits;
        if ( info.indexBits2 > 0 )
        {
            if ( 0 == indexSelection )
            {
                alphaIndex = indices2[ i ];
                alphaIndexBits = info.indexBits2;
            }
            else
            {
                colourIndex = indices2[ i ];
                colourIndexBits = info.indexBits2;
                alphaIndex = indices[ i ];
                alphaIndexBits = info.indexBits;
            }
        }

        const UInt32 colourWeight = GetBc7Weight( colourIndexBits, colourIndex );
        const UInt32 alphaWeight = GetBc7Weight( alphaIndexBits, alphaIndex );
        UInt32 texel[ 4 ];
        for ( UInt32 channel=0; channel<3; ++channel )
            texel[ channel ] = Interpolate( e0[ channel ], e1[ channel ], colourWeight );
        texel[ 3 ] = info.alphaBits > 0 ? Interpolate( e0[ 3 ], e1[ 3 ], alphaWeight ) : 255;

        if ( rotation > 0 )
        {
            const UInt32 swapped = texel[ 3 ];
            texel[ 3 ] = texel[ rotation - 1 ];
            texel[ rotation - 1 ] = swapped;
        }
        for ( UInt32 channel=0; channel<4; ++channel )
            texels[ i * 4 + channel ] = (UInt8) texel[ channel ];
    }
}

/*-------------------------------------------------------------------------*/

void
CBcBlockDecoder::DecodeBc6h( const UInt8* block, bool isSigned, Float32* texels )
{GUCEF_TRACE;

    // the mode takes the first 2 or 5 bits
    const UInt32 first2 = block[ 0 ] & 3;
    const UInt32 first5 = block[ 0 ] & 31;
    const CBc6hFormat::SMode* mode = GUCEF_NULL;
    for ( UInt32 i=0; i<CBc6hFormat::ModeCount && GUCEF_NULL == mode; ++i )
    {
        const CBc6hFormat::SMode& candidate = CBc6hFormat::Modes[ i ];
        if ( 2 == candidate.modeBitCount ? first2 == candidate.modeBits : first5 == candidate.modeBits )
            mode = &candidate;
    }
    if ( GUCEF_NULL == mode )
    {
        for ( UInt32 i=0; i<16; ++i )
        {
            texels[ i * 4 ] = 0.0f;
            texels[ i * 4 + 1 ] = 0.0f;
            texels[ i * 4 + 2 ] = 0.0f;
            texels[ i * 4 + 3 ] = 1.0f;
        }
        return;
    }

    // the fields: [ channel ][ endpoint W, X, Y, Z ]
    Int32 fields[ 3 ][ 4 ];
    memset( fields, 0, sizeof( fields ) );
    UInt32 partition = 0;
    CBlockBitReader bits( block );
    bits.Take( mode->modeBitCount );
    for ( const CBc6hFormat::SBits* entry = mode->layout; CBc6hFormat::FIELD_END != entry->field; ++entry )
    {
        const Int32 step = entry->last >= entry->first ? 1 : -1;
        Int32 position = entry->first;
        const UInt32 count = (UInt32) ( ( entry->last >= entry->first ? entry->last - entry->first : entry->first - entry->last ) + 1 );
        for ( UInt32 i=0; i<count; ++i, position += step )
        {
            const UInt32 bit = bits.Take( 1 );
            if ( CBc6hFormat::FIELD_PARTITION == entry->field )
                partition |= bit << position;
            else
                fields[ entry->field / 4 ][ entry->field % 4 ] |= (Int32) ( bit << position );
        }
    }

    const UInt32 endpointCount = 1 == mode->subsetCount ? 2 : 4;
    const Int32 precisionMask = (Int32) ( ( 1u << mode->endpointBits ) - 1 );
    Int32 endpoints[ 4 ][ 3 ];
    for ( UInt32 channel=0; channel<3; ++channel )
    {
        Int32 base = fields[ channel ][ 0 ];
        if ( isSigned )
            base = SignExtend( base, mode->endpointBits );
        endpoints[ 0 ][ channel ] = base;
        for ( UInt32 i=1; i<endpointCount; ++i )
        {
            Int32 value = fields[ channel ][ i ];
            if ( 0 != mode->isTransformed )
            {
                value = SignExtend( value, mode->deltaBits[ channel ] );
                value = ( value + base ) & precisionMask;
                if ( isSigned )
                    value = SignExtend( value, mode->endpointBits );
            }
            else
            if ( isSigned )
            {
                value = SignExtend( value, mode->endpointBits );
            }
            endpoints[ i ][ channel ] = value;
        }
    }
    for ( UInt32 i=0; i<endpointCount; ++i )
        for ( UInt32 channel=0; channel<3; ++channel )
            endpoints[ i ][ channel ] = CBc6hFormat::Unquantize( endpoints[ i ][ channel ], mode->endpointBits, isSigned );

    // the indices follow the endpoints and the partition: 3 bits per texel with two subsets, 4 with one
    const UInt32 indexBits = 1 == mode->subsetCount ? 4 : 3;
    bits.SetPosition( 1 == mode->subsetCount ? 65 : 82 );
    for ( UInt32 i=0; i<16; ++i )
    {
        UInt32 subset = 0;
        bool isAnchor = 0 == i;
        if ( 2 == mode->subsetCount )
        {
            subset = ( CBc6hFormat::Partitions[ partition ] >> i ) & 1;
            isAnchor = 0 == i || i == CBc6hFormat::Anchors[ partition ];
        }
        const UInt32 index = bits.Take( indexBits - ( isAnchor ? 1 : 0 ) );
        const UInt32 weight = 4 == indexBits ? CBc6hFormat::Weights4[ index & 15 ] : CBc6hFormat::Weights3[ index & 7 ];
        const Int32* e0 = endpoints[ subset * 2 ];
        const Int32* e1 = endpoints[ subset * 2 + 1 ];
        for ( UInt32 channel=0; channel<3; ++channel )
        {
            const Int32 value = ( e0[ channel ] * (Int32) ( 64 - weight ) + e1[ channel ] * (Int32) weight + 32 ) >> 6;
            texels[ i * 4 + channel ] = FinishBc6h( value, isSigned );
        }
        texels[ i * 4 + 3 ] = 1.0f;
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
