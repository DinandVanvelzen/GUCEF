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

#include <math.h>
#include <string.h>

#ifndef GUCEF_MATH_CFLOAT16_H
#include "gucefMATH_CFloat16.h"
#define GUCEF_MATH_CFLOAT16_H
#endif /* GUCEF_MATH_CFLOAT16_H ? */

#ifndef GUCEF_IMAGE_CBC6HFORMAT_H
#include "gucefIMAGE_CBc6hFormat.h"
#define GUCEF_IMAGE_CBC6HFORMAT_H
#endif /* GUCEF_IMAGE_CBC6HFORMAT_H ? */

#include "gucefIMAGE_CBc6hBlockEncoder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 TexelCount = 16;
const UInt32 SinglePartition = 0xFFFFFFFFU;     /**< stands for a block with one subset */
const UInt32 PartitionCount = 32;
const UInt32 FirstSingleSubsetMode = 10;
const Float32 LargestValue = 65535.0f;          /**< of the values that are interpolated */
const Float32 NoError = 1e30f;

/** The modes with two subsets and those with one, the most precise endpoints first */
const UInt8 TwoSubsetModeOrder[ 10 ] = { 2, 3, 4, 0, 5, 6, 7, 8, 1, 9 };
const UInt8 OneSubsetModeOrder[ 4 ] = { 13, 12, 11, 10 };

/*-------------------------------------------------------------------------*/

/** A block in the making. A struct of plain arrays, as it is copied for each better candidate */
struct SCandidate
{
    Float32 error;
    UInt32 mode;
    UInt32 partition;
    Int32 endpoints[ 4 ][ 3 ];  /**< quantized, not yet deltas */
    UInt8 indices[ 16 ];
};

/** The two ends of the line of colours of each subset. A struct of plain arrays, as it is copied for each fit */
struct SLines
{
    Float32 ends[ 4 ][ 3 ];
};

/*-------------------------------------------------------------------------*/

/** Writes the bits of a 16 byte block from the least significant bit of the first byte on */
class CBlockBitWriter
{
    public:

    explicit CBlockBitWriter( UInt8* block )
        : m_block( block )
        , m_position( 0 )
    {GUCEF_TRACE;

        memset( block, 0, 16 );
    }

    void Put( UInt32 value, UInt32 count )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<count; ++i, ++m_position )
            m_block[ m_position >> 3 ] = (UInt8) ( m_block[ m_position >> 3 ] | ( ( ( value >> i ) & 1 ) << ( m_position & 7 ) ) );
    }

    private:

    UInt8* m_block;
    UInt32 m_position;
};

/*-------------------------------------------------------------------------*/

inline Float32
Limit( Float32 value, Float32 lowest, Float32 highest )
{
    return value > lowest ? ( value < highest ? value : highest ) : lowest;
}

/*-------------------------------------------------------------------------*/

inline UInt32
GetSubset( UInt32 partition, UInt32 texel )
{
    return SinglePartition == partition ? 0 : ( CBc6hFormat::Partitions[ partition ] >> texel ) & 1;
}

/*-------------------------------------------------------------------------*/

inline bool
IsAnchor( UInt32 partition, UInt32 texel )
{
    return 0 == texel || ( SinglePartition != partition && texel == CBc6hFormat::Anchors[ partition ] );
}

/*-------------------------------------------------------------------------*/

/** The value that is interpolated and gives a channel of a texel after the decoder made a 16 bit float of it */
Float32
GetInterpolationValue( Float32 channel )
{GUCEF_TRACE;

    // written so that a channel that is not a number becomes 0
    if ( !( channel > 0.0f ) )
        return 0.0f;
    const UInt32 bits = MATH::CFloat16::FromFloat32( channel < 65504.0f ? channel : 65504.0f ).GetBits();
    // the decoder takes 31/64 of the value and drops the fraction: the middle of the values that give 'bits'
    return 0 == bits ? 0.0f : ( (Float32) bits + 0.5f ) * ( 64.0f / 31.0f );
}

/*-------------------------------------------------------------------------*/

/** The endpoint of 'bitCount' bits that comes closest to a value */
Int32
Quantize( Float32 value, UInt32 bitCount )
{GUCEF_TRACE;

    const Int32 largest = (Int32) ( ( 1u << bitCount ) - 1 );
    if ( bitCount >= 15 )
        return (Int32) Limit( value + 0.5f, 0.0f, (Float32) largest );
    const Int32 estimate = (Int32) Limit( value * ( (Float32) ( largest + 1 ) / 65536.0f ), 0.0f, (Float32) largest );
    Int32 best = estimate;
    Float32 bestDistance = NoError;
    for ( Int32 q=estimate-1; q<=estimate+1; ++q )
    {
        if ( q < 0 || q > largest )
            continue;
        const Float32 distance = fabsf( (Float32) CBc6hFormat::Unquantize( q, bitCount, false ) - value );
        if ( distance < bestDistance )
        {
            bestDistance = distance;
            best = q;
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

/** Fits a line to the texels of a subset, from the end next to its anchor on; returns the sum of the squared distances to the line */
Float32
FitLine( const Float32 texels[ 16 ][ 3 ], UInt32 partition, UInt32 subset, Float32 start[ 3 ], Float32 end[ 3 ] )
{GUCEF_TRACE;

    Float32 mean[ 3 ] = { 0.0f, 0.0f, 0.0f };
    UInt32 count = 0;
    for ( UInt32 i=0; i<TexelCount; ++i )
    {
        if ( GetSubset( partition, i ) != subset )
            continue;
        for ( UInt32 c=0; c<3; ++c )
            mean[ c ] += texels[ i ][ c ];
        ++count;
    }
    for ( UInt32 c=0; c<3; ++c )
        mean[ c ] /= (Float32) count;

    // the covariance: rr, rg, rb, gg, gb, bb
    Float32 covariance[ 6 ] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    for ( UInt32 i=0; i<TexelCount; ++i )
    {
        if ( GetSubset( partition, i ) != subset )
            continue;
        const Float32 r = texels[ i ][ 0 ] - mean[ 0 ], g = texels[ i ][ 1 ] - mean[ 1 ], b = texels[ i ][ 2 ] - mean[ 2 ];
        covariance[ 0 ] += r * r;
        covariance[ 1 ] += r * g;
        covariance[ 2 ] += r * b;
        covariance[ 3 ] += g * g;
        covariance[ 4 ] += g * b;
        covariance[ 5 ] += b * b;
    }
    const Float32 variance = covariance[ 0 ] + covariance[ 3 ] + covariance[ 5 ];

    // the direction of the line is the largest eigenvector, found from the row with the largest variance
    Float32 axis[ 3 ] = { covariance[ 0 ], covariance[ 1 ], covariance[ 2 ] };
    if ( covariance[ 3 ] > covariance[ 0 ] && covariance[ 3 ] >= covariance[ 5 ] )
    {
        axis[ 0 ] = covariance[ 1 ]; axis[ 1 ] = covariance[ 3 ]; axis[ 2 ] = covariance[ 4 ];
    }
    else
    if ( covariance[ 5 ] > covariance[ 0 ] )
    {
        axis[ 0 ] = covariance[ 2 ]; axis[ 1 ] = covariance[ 4 ]; axis[ 2 ] = covariance[ 5 ];
    }
    Float32 eigenvalue = 0.0f;
    for ( UInt32 round=0; round<6; ++round )
    {
        const Float32 length = sqrtf( axis[ 0 ] * axis[ 0 ] + axis[ 1 ] * axis[ 1 ] + axis[ 2 ] * axis[ 2 ] );
        if ( !( length > 1e-6f ) )
        {
            axis[ 0 ] = axis[ 1 ] = axis[ 2 ] = 0.0f;
            eigenvalue = 0.0f;
            break;
        }
        const Float32 x = axis[ 0 ] / length, y = axis[ 1 ] / length, z = axis[ 2 ] / length;
        axis[ 0 ] = covariance[ 0 ] * x + covariance[ 1 ] * y + covariance[ 2 ] * z;
        axis[ 1 ] = covariance[ 1 ] * x + covariance[ 3 ] * y + covariance[ 4 ] * z;
        axis[ 2 ] = covariance[ 2 ] * x + covariance[ 4 ] * y + covariance[ 5 ] * z;
        eigenvalue = axis[ 0 ] * x + axis[ 1 ] * y + axis[ 2 ] * z;
    }
    const Float32 length = sqrtf( axis[ 0 ] * axis[ 0 ] + axis[ 1 ] * axis[ 1 ] + axis[ 2 ] * axis[ 2 ] );
    if ( length > 1e-6f )
        for ( UInt32 c=0; c<3; ++c )
            axis[ c ] /= length;

    Float32 lowest = 0.0f, highest = 0.0f, anchorPlace = 0.0f;
    const UInt32 anchor = 0 == subset ? 0 : CBc6hFormat::Anchors[ partition ];
    for ( UInt32 i=0; i<TexelCount; ++i )
    {
        if ( GetSubset( partition, i ) != subset )
            continue;
        Float32 place = 0.0f;
        for ( UInt32 c=0; c<3; ++c )
            place += ( texels[ i ][ c ] - mean[ c ] ) * axis[ c ];
        lowest = place < lowest ? place : lowest;
        highest = place > highest ? place : highest;
        if ( i == anchor )
            anchorPlace = place;
    }

    // the index of the anchor has to be in the lower half
    const bool isReversed = highest - anchorPlace < anchorPlace - lowest;
    for ( UInt32 c=0; c<3; ++c )
    {
        start[ c ] = Limit( mean[ c ] + axis[ c ] * ( isReversed ? highest : lowest ), 0.0f, LargestValue );
        end[ c ] = Limit( mean[ c ] + axis[ c ] * ( isReversed ? lowest : highest ), 0.0f, LargestValue );
    }
    const Float32 residual = variance - eigenvalue;
    return residual > 0.0f ? residual : 0.0f;
}

/*-------------------------------------------------------------------------*/

/** Quantizes the ends of the lines for a mode; false when the deltas of the mode are too narrow for them */
bool
QuantizeLines( const SLines& lines, UInt32 modeIndex, Int32 endpoints[ 4 ][ 3 ] )
{GUCEF_TRACE;

    const CBc6hFormat::SMode& mode = CBc6hFormat::Modes[ modeIndex ];
    const UInt32 endpointCount = (UInt32) mode.subsetCount * 2;
    for ( UInt32 c=0; c<3; ++c )
    {
        const Int32 deltaLimit = 1 << ( mode.deltaBits[ c ] - 1 );
        for ( UInt32 i=0; i<endpointCount; ++i )
        {
            endpoints[ i ][ c ] = Quantize( lines.ends[ i ][ c ], mode.endpointBits );
            if ( 0 != mode.isTransformed && i > 0 )
            {
                const Int32 delta = endpoints[ i ][ c ] - endpoints[ 0 ][ c ];
                if ( delta < -deltaLimit || delta >= deltaLimit )
                    return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Gives every texel the colour of its line that comes closest and sums the squared errors; stops at 'errorLimit' */
Float32
ChooseIndices( const Float32 texels[ 16 ][ 3 ], SCandidate& candidate, Float32 errorLimit )
{GUCEF_TRACE;

    const CBc6hFormat::SMode& mode = CBc6hFormat::Modes[ candidate.mode ];
    const UInt32 subsetCount = mode.subsetCount;
    const UInt32 levelCount = 1 == subsetCount ? 16 : 8;
    const UInt8* weights = 1 == subsetCount ? CBc6hFormat::Weights4 : CBc6hFormat::Weights3;

    // the colours with the arithmetic of the decoder, channel by channel
    Float32 palette[ 2 ][ 3 ][ 16 ];
    for ( UInt32 s=0; s<subsetCount; ++s )
        for ( UInt32 c=0; c<3; ++c )
        {
            const Int32 e0 = CBc6hFormat::Unquantize( candidate.endpoints[ s * 2 ][ c ], mode.endpointBits, false );
            const Int32 e1 = CBc6hFormat::Unquantize( candidate.endpoints[ s * 2 + 1 ][ c ], mode.endpointBits, false );
            for ( UInt32 n=0; n<levelCount; ++n )
                palette[ s ][ c ][ n ] = (Float32) ( ( e0 * ( 64 - weights[ n ] ) + e1 * weights[ n ] + 32 ) >> 6 );
        }

    Float32 error = 0.0f;
    for ( UInt32 i=0; i<TexelCount; ++i )
    {
        const Float32 (*colours)[ 16 ] = palette[ GetSubset( candidate.partition, i ) ];
        const UInt32 choiceCount = IsAnchor( candidate.partition, i ) ? levelCount / 2 : levelCount;
        Float32 bestDistance = NoError;
        UInt32 best = 0;
        for ( UInt32 n=0; n<choiceCount; ++n )
        {
            const Float32 r = colours[ 0 ][ n ] - texels[ i ][ 0 ], g = colours[ 1 ][ n ] - texels[ i ][ 1 ], b = colours[ 2 ][ n ] - texels[ i ][ 2 ];
            const Float32 distance = r * r + g * g + b * b;
            if ( distance < bestDistance )
            {
                bestDistance = distance;
                best = n;
            }
        }
        candidate.indices[ i ] = (UInt8) best;
        error += bestDistance;
        if ( error >= errorLimit )
            return error;
    }
    return error;
}

/*-------------------------------------------------------------------------*/

/** Moves the ends of the lines to where the chosen indices have the smallest squared error */
void
FitLinesToIndices( const Float32 texels[ 16 ][ 3 ], const SCandidate& candidate, SLines& lines )
{GUCEF_TRACE;

    const UInt32 subsetCount = CBc6hFormat::Modes[ candidate.mode ].subsetCount;
    const UInt8* weights = 1 == subsetCount ? CBc6hFormat::Weights4 : CBc6hFormat::Weights3;
    for ( UInt32 s=0; s<subsetCount; ++s )
    {
        Float32 aa = 0.0f, ab = 0.0f, bb = 0.0f;
        Float32 at[ 3 ] = { 0.0f, 0.0f, 0.0f }, bt[ 3 ] = { 0.0f, 0.0f, 0.0f };
        for ( UInt32 i=0; i<TexelCount; ++i )
        {
            if ( GetSubset( candidate.partition, i ) != s )
                continue;
            const Float32 b = (Float32) weights[ candidate.indices[ i ] ] / 64.0f;
            const Float32 a = 1.0f - b;
            aa += a * a;
            ab += a * b;
            bb += b * b;
            for ( UInt32 c=0; c<3; ++c )
            {
                at[ c ] += a * texels[ i ][ c ];
                bt[ c ] += b * texels[ i ][ c ];
            }
        }
        const Float32 determinant = aa * bb - ab * ab;
        if ( !( determinant > 1e-4f ) )
            continue;
        for ( UInt32 c=0; c<3; ++c )
        {
            lines.ends[ s * 2 ][ c ] = Limit( ( at[ c ] * bb - bt[ c ] * ab ) / determinant, 0.0f, LargestValue );
            lines.ends[ s * 2 + 1 ][ c ] = Limit( ( bt[ c ] * aa - at[ c ] * ab ) / determinant, 0.0f, LargestValue );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Tries the modes that can hold the lines, the most precise first, and keeps the candidate when it is better than 'best' */
void
TryModes( const Float32 texels[ 16 ][ 3 ], const SLines& lines, UInt32 partition, UInt32 modeCount, UInt32 roundCount, SCandidate& best )
{GUCEF_TRACE;

    const bool isSingle = SinglePartition == partition;
    const UInt8* order = isSingle ? OneSubsetModeOrder : TwoSubsetModeOrder;
    const UInt32 orderCount = isSingle ? sizeof( OneSubsetModeOrder ) : sizeof( TwoSubsetModeOrder );
    SCandidate candidate;
    candidate.partition = partition;
    UInt32 triedCount = 0;
    for ( UInt32 m=0; m<orderCount && triedCount < modeCount; ++m )
    {
        SLines fitted = lines;
        candidate.mode = order[ m ];
        Float32 previousError = NoError;
        for ( UInt32 round=0; round<=roundCount; ++round )
        {
            if ( !QuantizeLines( fitted, candidate.mode, candidate.endpoints ) )
                break;
            if ( 0 == round )
                ++triedCount;
            candidate.error = ChooseIndices( texels, candidate, previousError );
            if ( candidate.error >= previousError )
                break;
            previousError = candidate.error;
            if ( candidate.error < best.error )
                best = candidate;
            if ( round < roundCount )
                FitLinesToIndices( texels, candidate, fitted );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
WriteBlock( const SCandidate& candidate, UInt8* block )
{GUCEF_TRACE;

    const CBc6hFormat::SMode& mode = CBc6hFormat::Modes[ candidate.mode ];
    CBlockBitWriter bits( block );
    bits.Put( mode.modeBits, mode.modeBitCount );
    for ( const CBc6hFormat::SBits* entry = mode.layout; CBc6hFormat::FIELD_END != entry->field; ++entry )
    {
        UInt32 value = candidate.partition;
        if ( CBc6hFormat::FIELD_PARTITION != entry->field )
        {
            const UInt32 channel = entry->field / 4u, endpoint = entry->field % 4u;
            Int32 number = candidate.endpoints[ endpoint ][ channel ];
            if ( 0 != mode.isTransformed && endpoint > 0 )
                number -= candidate.endpoints[ 0 ][ channel ];
            value = (UInt32) number;
        }
        const Int32 step = entry->last >= entry->first ? 1 : -1;
        for ( Int32 position=entry->first; position != entry->last + step; position += step )
            bits.Put( ( value >> position ) & 1, 1 );
    }
    const UInt32 indexBits = 1 == mode.subsetCount ? 4 : 3;
    for ( UInt32 i=0; i<TexelCount; ++i )
        bits.Put( candidate.indices[ i ], indexBits - ( IsAnchor( candidate.partition, i ) ? 1 : 0 ) );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CBc6hBlockEncoder::CBc6hBlockEncoder( Float32 quality )
    : CBlockRowEncoder()
    , m_partitionCount( 0 )
    , m_roundCount( 0 )
    , m_modeCount( 0 )
{GUCEF_TRACE;

    const Float32 limited = Limit( quality, 0.0f, 1.0f );
    m_partitionCount = (UInt32) ( limited * limited * (Float32) PartitionCount + 0.99f );
    m_roundCount = 1 + (UInt32) ( limited * 3.0f + 0.5f );
    m_modeCount = 1 + (UInt32) ( limited * 2.0f + 0.5f );
}

/*-------------------------------------------------------------------------*/

CBc6hBlockEncoder::~CBc6hBlockEncoder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CBc6hBlockEncoder::GetBlockWidth( void ) const
{GUCEF_TRACE;

    return 4;
}

/*-------------------------------------------------------------------------*/

UInt32
CBc6hBlockEncoder::GetBlockHeight( void ) const
{GUCEF_TRACE;

    return 4;
}

/*-------------------------------------------------------------------------*/

UInt32
CBc6hBlockEncoder::GetBlockSize( void ) const
{GUCEF_TRACE;

    return 16;
}

/*-------------------------------------------------------------------------*/

bool
CBc6hBlockEncoder::IsHighDynamicRange( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBc6hBlockEncoder::EncodeRow( const void* pixels, UInt32 blockCount, UInt8* blocks )
{GUCEF_TRACE;

    const Float32* source = static_cast< const Float32* >( pixels );
    Float32 texels[ 64 ];
    for ( UInt32 i=0; i<blockCount; ++i )
    {
        for ( UInt32 y=0; y<4; ++y )
            memcpy( texels + y * 16, source + ( (size_t) y * blockCount + i ) * 16, 16 * sizeof( Float32 ) );
        EncodeBlock( texels, blocks + (size_t) i * 16 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBc6hBlockEncoder::EncodeBlock( const Float32* texels, UInt8* block ) const
{GUCEF_TRACE;

    Float32 values[ 16 ][ 3 ];
    for ( UInt32 i=0; i<TexelCount; ++i )
        for ( UInt32 c=0; c<3; ++c )
            values[ i ][ c ] = GetInterpolationValue( texels[ i * 4 + c ] );

    SCandidate best;
    memset( &best, 0, sizeof( best ) );
    best.error = NoError;
    best.mode = FirstSingleSubsetMode;
    best.partition = SinglePartition;

    SLines lines;
    memset( &lines, 0, sizeof( lines ) );
    FitLine( values, SinglePartition, 0, lines.ends[ 0 ], lines.ends[ 1 ] );
    TryModes( values, lines, SinglePartition, m_modeCount, m_roundCount, best );

    // an error of a few steps of a 16 bit float per channel cannot be seen: such a block needs no second line
    if ( m_partitionCount > 0 && best.error > 48.0f * 4.0f * 4.0f )
    {
        // the partitions with the smallest distances to their lines, sorted by insertion
        SLines partitionLines[ PartitionCount ];
        Float32 distances[ PartitionCount ];
        UInt8 order[ PartitionCount ];
        for ( UInt32 p=0; p<PartitionCount; ++p )
        {
            distances[ p ] = FitLine( values, p, 0, partitionLines[ p ].ends[ 0 ], partitionLines[ p ].ends[ 1 ] ) +
                             FitLine( values, p, 1, partitionLines[ p ].ends[ 2 ], partitionLines[ p ].ends[ 3 ] );
            UInt32 place = p;
            for ( ; place > 0 && distances[ order[ place - 1 ] ] > distances[ p ]; --place )
                order[ place ] = order[ place - 1 ];
            order[ place ] = (UInt8) p;
        }
        for ( UInt32 n=0; n<m_partitionCount && distances[ order[ n ] ] < best.error; ++n )
            TryModes( values, partitionLines[ order[ n ] ], order[ n ], m_modeCount, m_roundCount, best );
    }
    WriteBlock( best, block );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
