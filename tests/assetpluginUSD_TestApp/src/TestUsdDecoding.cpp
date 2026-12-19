/*
 *  assetpluginUSD_TestApp: Test application for the USD plugin of the asset converter (assetpluginUSD)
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

#include <string.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "assetpluginUSD_CUsdFastDecompressor.h"
#include "assetpluginUSD_CUsdIntegerDecoder.h"

#include "TestUsdSupport.h"
#include "TestUsdEncoders.h"
#include "TestUsdDecoding.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::USD;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

/** Bytes that do not compress much: a linear congruential generator */
static void
MakeNoise( TByteVector& bytes, size_t size, UInt32 seed )
{
    bytes.resize( size );
    UInt32 state = seed;
    for ( size_t i=0; i<size; ++i )
    {
        state = state * 1664525u + 1013904223u;
        bytes[ i ] = (UInt8) ( state >> 24 );
    }
}

/*-------------------------------------------------------------------------*/

/** Bytes that compress well: a short pattern repeated */
static void
MakePattern( TByteVector& bytes, size_t size )
{
    bytes.resize( size );
    for ( size_t i=0; i<size; ++i )
        bytes[ i ] = (UInt8) ( "usdcrate"[ i % 8 ] );
}

/*-------------------------------------------------------------------------*/

static bool
RoundTripFastCompression( const TByteVector& original, UInt32 chunkSize, bool literalOnly )
{
    TByteVector packed;
    if ( !FastCompress( original.empty() ? GUCEF_NULL : &original[ 0 ], original.size(), chunkSize, literalOnly, packed ) )
        return false;
    GUCEF::vector< UInt8 > out;
    bool codecMissing = false;
    CORE::CString error;
    if ( !CUsdFastDecompressor::Decompress( &packed[ 0 ], packed.size(), original.size(), 1 << 28, out, codecMissing, error ) )
        return false;
    return out.size() == original.size() && ( original.empty() || 0 == memcmp( &out[ 0 ], &original[ 0 ], original.size() ) );
}

/*-------------------------------------------------------------------------*/

static GUCEF::vector< UInt32 >
MakeIntegers32( UInt32 count, UInt32 seed )
{
    GUCEF::vector< UInt32 > values;
    UInt32 state = seed;
    UInt32 value = 1000;
    for ( UInt32 i=0; i<count; ++i )
    {
        state = state * 1664525u + 1013904223u;
        switch ( ( state >> 28 ) & 7 )
        {
            case 0: case 1: case 2: value += 1; break;                          // the most common difference
            case 3: value += ( state >> 8 ) & 0x3F; break;                      // small
            case 4: value -= ( state >> 8 ) & 0x3F; break;
            case 5: value += ( state >> 8 ) & 0x3FFF; break;                    // medium
            case 6: value += ( state >> 4 ) & 0x3FFFFF; break;                  // large
            default: value = state; break;                                      // large, wrapping
        }
        values.push_back( value );
    }
    return values;
}

/*-------------------------------------------------------------------------*/

static GUCEF::vector< UInt64 >
MakeIntegers64( UInt32 count, UInt32 seed )
{
    GUCEF::vector< UInt64 > values;
    UInt32 state = seed;
    UInt64 value = 5000;
    for ( UInt32 i=0; i<count; ++i )
    {
        state = state * 1664525u + 1013904223u;
        switch ( ( state >> 28 ) & 7 )
        {
            case 0: case 1: case 2: value += 7; break;
            case 3: value += ( state >> 8 ) & 0x3F; break;
            case 4: value += ( state >> 8 ) & 0x3FFF; break;
            case 5: value += ( state >> 4 ) & 0x3FFFFFF; break;
            case 6: value += (UInt64) state << 32 | state; break;               // large: more than 32 bits
            default: value = (UInt64) state * 0x100000001ull; break;
        }
        values.push_back( value );
    }
    return values;
}

/*-------------------------------------------------------------------------*/

static bool
RoundTripIntegers32( const GUCEF::vector< UInt32 >& values, bool literalOnly, UInt32* codesUsed )
{
    TByteVector packed;
    if ( !CompressIntegers32( values, literalOnly, packed, codesUsed ) )
        return false;
    GUCEF::vector< UInt32 > out;
    bool codecMissing = false;
    CORE::CString error;
    if ( !CUsdIntegerDecoder::Decode32( &packed[ 0 ], packed.size(), values.size(), out, codecMissing, error ) )
        return false;
    return out == values;
}

/*-------------------------------------------------------------------------*/

static bool
RoundTripIntegers64( const GUCEF::vector< UInt64 >& values, bool literalOnly, UInt32* codesUsed )
{
    TByteVector packed;
    if ( !CompressIntegers64( values, literalOnly, packed, codesUsed ) )
        return false;
    GUCEF::vector< UInt64 > out;
    bool codecMissing = false;
    CORE::CString error;
    if ( !CUsdIntegerDecoder::Decode64( &packed[ 0 ], packed.size(), values.size(), out, codecMissing, error ) )
        return false;
    return out == values;
}

/*-------------------------------------------------------------------------*/

void
PerformUsdDecodingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUSD.Decoding" );

    GUCEF_TESTFW_TESTCASE( "Decoding: the lz4-block codec is loaded and the decompressor reports it" )
    try
    {
        ASSERT_TRUE( IsLz4CodecLoaded() );
        ASSERT_TRUE( CUsdFastDecompressor::IsCodecAvailable() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decoding: blocks that hold only literals (no codec involved in the writing) decompress, with the length extension bytes" )
    try
    {
        // 14 and 15 bytes are the sizes around the token field of 4 bits; 270 and 600 need extension bytes (255 and more)
        const size_t sizes[] = { 1, 2, 14, 15, 16, 269, 270, 271, 525, 600, 5000 };
        for ( size_t s=0; s<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++s )
        {
            TByteVector original;
            MakeNoise( original, sizes[ s ], 11 + (UInt32) s );
            ASSERT_TRUE( RoundTripFastCompression( original, 0, true ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decoding: blocks made by the lz4-block codec (matches, long matches, noise) decompress" )
    try
    {
        const size_t sizes[] = { 1, 7, 64, 1000, 4096, 100000 };
        for ( size_t s=0; s<sizeof( sizes ) / sizeof( sizes[ 0 ] ); ++s )
        {
            TByteVector pattern;
            MakePattern( pattern, sizes[ s ] );
            ASSERT_TRUE( RoundTripFastCompression( pattern, 0, false ) );
            TByteVector noise;
            MakeNoise( noise, sizes[ s ], 77 + (UInt32) s );
            ASSERT_TRUE( RoundTripFastCompression( noise, 0, false ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decoding: data in chunks (a chunk count byte, then a size and a block for each) decompresses, with and without the codec" )
    try
    {
        TByteVector original;
        MakePattern( original, 1000 );
        ASSERT_TRUE( RoundTripFastCompression( original, 100, false ) );
        ASSERT_TRUE( RoundTripFastCompression( original, 100, true ) );
        ASSERT_TRUE( RoundTripFastCompression( original, 333, false ) );       // a last chunk shorter than the others
        ASSERT_TRUE( RoundTripFastCompression( original, 7, true ) );          // 143 chunks
        ASSERT_TRUE( RoundTripFastCompression( original, 1000, false ) );      // one chunk: the single block form
        TByteVector empty;
        ASSERT_TRUE( RoundTripFastCompression( empty, 0, true ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decoding: the decoded size of a block is found from its sequences" )
    try
    {
        TByteVector original;
        MakePattern( original, 5000 );
        TByteVector block;
        ASSERT_TRUE( CompressLz4Block( &original[ 0 ], original.size(), block ) );
        UInt64 decoded = 0;
        ASSERT_TRUE( CUsdFastDecompressor::GetBlockDecodedSize( &block[ 0 ], block.size(), 1 << 28, decoded ) );
        ASSERT_TRUE( 5000 == decoded );

        TByteVector literals;
        BuildLiteralOnlyLz4Block( &original[ 0 ], 300, literals );
        ASSERT_TRUE( CUsdFastDecompressor::GetBlockDecodedSize( &literals[ 0 ], literals.size(), 1 << 28, decoded ) );
        ASSERT_TRUE( 300 == decoded );

        // the limit is applied to the size found
        ASSERT_FALSE( CUsdFastDecompressor::GetBlockDecodedSize( &block[ 0 ], block.size(), 4999, decoded ) );

        // a block cut short does not decode: the sequence runs past its end
        ASSERT_FALSE( CUsdFastDecompressor::GetBlockDecodedSize( &literals[ 0 ], literals.size() - 1, 1 << 28, decoded ) );
        ASSERT_FALSE( CUsdFastDecompressor::GetBlockDecodedSize( &literals[ 0 ], 0, 1 << 28, decoded ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decoding: damaged compressed data is refused with a message, without reading outside the data" )
    try
    {
        TByteVector original;
        MakePattern( original, 2000 );
        TByteVector packed;
        ASSERT_TRUE( FastCompress( &original[ 0 ], original.size(), 500, false, packed ) );
        GUCEF::vector< UInt8 > out;
        bool codecMissing = false;
        CORE::CString error;

        // the right expected size works, a wrong one does not
        ASSERT_TRUE( CUsdFastDecompressor::Decompress( &packed[ 0 ], packed.size(), 2000, 1 << 28, out, codecMissing, error ) );
        ASSERT_FALSE( CUsdFastDecompressor::Decompress( &packed[ 0 ], packed.size(), 1999, 1 << 28, out, codecMissing, error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
        ASSERT_FALSE( CUsdFastDecompressor::Decompress( &packed[ 0 ], packed.size(), 2001, 1 << 28, out, codecMissing, error ) );

        // the size limit
        ASSERT_FALSE( CUsdFastDecompressor::Decompress( &packed[ 0 ], packed.size(), 2000, 1999, out, codecMissing, error ) );

        // every shorter prefix is refused
        for ( size_t cut=0; cut<packed.size(); ++cut )
            ASSERT_FALSE( CUsdFastDecompressor::Decompress( packed.empty() ? GUCEF_NULL : &packed[ 0 ], cut, 2000, 1 << 28, out, codecMissing, error ) );

        // a chunk whose size says more than there is
        TByteVector lying = packed;
        lying[ 1 ] = 0xFF; lying[ 2 ] = 0xFF; lying[ 3 ] = 0x7F; lying[ 4 ] = 0x00;
        ASSERT_FALSE( CUsdFastDecompressor::Decompress( &lying[ 0 ], lying.size(), 2000, 1 << 28, out, codecMissing, error ) );

        // a negative chunk size
        TByteVector negative = packed;
        negative[ 1 ] = 0xFF; negative[ 2 ] = 0xFF; negative[ 3 ] = 0xFF; negative[ 4 ] = 0xFF;
        ASSERT_FALSE( CUsdFastDecompressor::Decompress( &negative[ 0 ], negative.size(), 2000, 1 << 28, out, codecMissing, error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decoding: 32 bit integers decode, all four codes occur, for every count around the packing of four codes per byte" )
    try
    {
        // the codes 0 (the most common difference), 1 (8 bit), 2 (16 bit), 3 (32 bit)
        UInt32 codes = 0;
        for ( UInt32 count=0; count<=17; ++count )
            ASSERT_TRUE( RoundTripIntegers32( MakeIntegers32( count, 5 + count ), false, &codes ) );
        ASSERT_TRUE( RoundTripIntegers32( MakeIntegers32( 3000, 99 ), false, &codes ) );
        ASSERT_TRUE( 0xF == codes );

        // the same data in literal-only blocks
        ASSERT_TRUE( RoundTripIntegers32( MakeIntegers32( 3000, 99 ), true, GUCEF_NULL ) );

        // extremes: the wrap-around of the 32 bit differences
        GUCEF::vector< UInt32 > extremes;
        extremes.push_back( 0 ); extremes.push_back( 0xFFFFFFFFu ); extremes.push_back( 0 ); extremes.push_back( 0x80000000u );
        extremes.push_back( 0x7FFFFFFFu ); extremes.push_back( 1 ); extremes.push_back( 0x80000001u );
        ASSERT_TRUE( RoundTripIntegers32( extremes, false, GUCEF_NULL ) );

        // all the same: the most common difference is 0; only the first difference (from 0 to 4242, a 16 bit one) is not
        GUCEF::vector< UInt32 > same( 100, 4242 );
        UInt32 sameCodes = 0;
        ASSERT_TRUE( RoundTripIntegers32( same, false, &sameCodes ) );
        ASSERT_TRUE( 0x5 == sameCodes );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decoding: 64 bit integers decode, all four codes occur (8, 16 and 32 bits are the codes 1 and 2, and 64 bits the code 3)" )
    try
    {
        UInt32 codes = 0;
        for ( UInt32 count=0; count<=17; ++count )
            ASSERT_TRUE( RoundTripIntegers64( MakeIntegers64( count, 9 + count ), false, &codes ) );
        ASSERT_TRUE( RoundTripIntegers64( MakeIntegers64( 3000, 123 ), false, &codes ) );
        ASSERT_TRUE( 0xF == codes );
        ASSERT_TRUE( RoundTripIntegers64( MakeIntegers64( 3000, 123 ), true, GUCEF_NULL ) );

        GUCEF::vector< UInt64 > extremes;
        extremes.push_back( 0 ); extremes.push_back( 0xFFFFFFFFFFFFFFFFull ); extremes.push_back( 0 ); extremes.push_back( 0x8000000000000000ull );
        extremes.push_back( 0x7FFFFFFFFFFFFFFFull ); extremes.push_back( 5000000000ull );
        ASSERT_TRUE( RoundTripIntegers64( extremes, false, GUCEF_NULL ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Decoding: the integer decoder refuses data that does not hold the number of integers asked for" )
    try
    {
        const GUCEF::vector< UInt32 > values = MakeIntegers32( 200, 31 );
        TByteVector packed;
        ASSERT_TRUE( CompressIntegers32( values, false, packed, GUCEF_NULL ) );
        GUCEF::vector< UInt32 > out;
        bool codecMissing = false;
        CORE::CString error;
        ASSERT_TRUE( CUsdIntegerDecoder::Decode32( &packed[ 0 ], packed.size(), 200, out, codecMissing, error ) );
        ASSERT_FALSE( CUsdIntegerDecoder::Decode32( &packed[ 0 ], packed.size(), 5000, out, codecMissing, error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
        ASSERT_FALSE( CUsdIntegerDecoder::Decode32( &packed[ 0 ], packed.size() / 2, 200, out, codecMissing, error ) );
        ASSERT_FALSE( CUsdIntegerDecoder::Decode32( &packed[ 0 ], 0, 200, out, codecMissing, error ) );

        // the largest encoded size is an upper bound of what an encoder makes
        TByteVector raw;
        EncodeIntegers32( values, raw );
        ASSERT_TRUE( raw.size() <= CUsdIntegerDecoder::GetMaxEncodedSize32( 200 ) );
        const GUCEF::vector< UInt64 > values64 = MakeIntegers64( 200, 31 );
        TByteVector raw64;
        EncodeIntegers64( values64, raw64 );
        ASSERT_TRUE( raw64.size() <= CUsdIntegerDecoder::GetMaxEncodedSize64( 200 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
