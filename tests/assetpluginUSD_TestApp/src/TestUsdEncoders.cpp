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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#include "TestUsdEncoders.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
AppendU8( TByteVector& out, UInt8 value )
{GUCEF_TRACE;

    out.push_back( value );
}

/*-------------------------------------------------------------------------*/

void
AppendU16( TByteVector& out, UInt16 value )
{GUCEF_TRACE;

    out.push_back( (UInt8) ( value & 0xFF ) );
    out.push_back( (UInt8) ( value >> 8 ) );
}

/*-------------------------------------------------------------------------*/

void
AppendU32( TByteVector& out, UInt32 value )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        out.push_back( (UInt8) ( ( value >> ( 8 * i ) ) & 0xFF ) );
}

/*-------------------------------------------------------------------------*/

void
AppendU64( TByteVector& out, UInt64 value )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<8; ++i )
        out.push_back( (UInt8) ( ( value >> ( 8 * i ) ) & 0xFF ) );
}

/*-------------------------------------------------------------------------*/

void
AppendDouble( TByteVector& out, Float64 value )
{GUCEF_TRACE;

    UInt64 bits = 0;
    memcpy( &bits, &value, sizeof( bits ) );
    AppendU64( out, bits );
}

/*-------------------------------------------------------------------------*/

void
AppendBytes( TByteVector& out, const void* data, size_t size )
{GUCEF_TRACE;

    if ( size > 0 )
        out.insert( out.end(), static_cast< const UInt8* >( data ), static_cast< const UInt8* >( data ) + size );
}

/*-------------------------------------------------------------------------*/

void
PatchU64( TByteVector& out, size_t position, UInt64 value )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<8; ++i )
        out[ position + i ] = (UInt8) ( ( value >> ( 8 * i ) ) & 0xFF );
}

/*-------------------------------------------------------------------------*/

/**
 *  The integer coding for a width of 32 or 64 bits; the differences are in 64 bit signed arithmetic. The small, medium
 *  and large codes are 8, 16 and 32 bit integers for 32 bit values and 16, 32 and 64 bit integers for 64 bit values.
 */
static void
EncodeIntegers( const GUCEF::vector< Int64 >& values, UInt32 width, TByteVector& out, UInt32* codesUsed )
{GUCEF_TRACE;

    if ( values.empty() )
        return;
    const UInt32 smallBytes = 32 == width ? 1 : 2;
    const UInt32 mediumBytes = 32 == width ? 2 : 4;
    const UInt32 largeBytes = 32 == width ? 4 : 8;

    // the differences; a 32 bit difference wraps around in 32 bits
    GUCEF::vector< Int64 > differences;
    Int64 previous = 0;
    for ( size_t i=0; i<values.size(); ++i )
    {
        Int64 difference = values[ i ] - previous;
        if ( 32 == width )
            difference = (Int64) (Int32) (UInt32) ( (UInt64) difference & 0xFFFFFFFFULL );
        differences.push_back( difference );
        previous = values[ i ];
    }

    // the most common difference; on a tie the largest one
    Int64 common = 0;
    size_t commonCount = 0;
    for ( size_t i=0; i<differences.size(); ++i )
    {
        size_t count = 0;
        for ( size_t j=0; j<differences.size(); ++j )
            if ( differences[ j ] == differences[ i ] )
                ++count;
        if ( count > commonCount || ( count == commonCount && differences[ i ] > common ) )
        {
            common = differences[ i ];
            commonCount = count;
        }
    }
    if ( 32 == width )
        AppendU32( out, (UInt32) common );
    else
        AppendU64( out, (UInt64) common );

    const size_t codeBytes = ( differences.size() * 2 + 7 ) / 8;
    GUCEF::vector< UInt8 > codes( codeBytes, 0 );
    TByteVector data;
    UInt32 used = 0;
    for ( size_t i=0; i<differences.size(); ++i )
    {
        const Int64 d = differences[ i ];
        UInt32 code = INTEGERCODE_LARGE;
        const Int64 smallLimit = (Int64) 1 << ( 8 * smallBytes - 1 );
        const Int64 mediumLimit = (Int64) 1 << ( 8 * mediumBytes - 1 );
        if ( d == common )
            code = INTEGERCODE_COMMON;
        else
        if ( d >= -smallLimit && d < smallLimit )
            code = INTEGERCODE_SMALL;
        else
        if ( d >= -mediumLimit && d < mediumLimit )
            code = INTEGERCODE_MEDIUM;
        used |= 1u << code;
        codes[ i / 4 ] = (UInt8) ( codes[ i / 4 ] | ( code << ( 2 * ( i % 4 ) ) ) );
        const UInt32 bytes = INTEGERCODE_SMALL == code ? smallBytes : ( INTEGERCODE_MEDIUM == code ? mediumBytes : largeBytes );
        if ( INTEGERCODE_COMMON != code )
            for ( UInt32 b=0; b<bytes; ++b )
                data.push_back( (UInt8) ( ( (UInt64) d >> ( 8 * b ) ) & 0xFF ) );
    }
    out.insert( out.end(), codes.begin(), codes.end() );
    out.insert( out.end(), data.begin(), data.end() );
    if ( GUCEF_NULL != codesUsed )
        *codesUsed |= used;
}

/*-------------------------------------------------------------------------*/

void
EncodeIntegers32( const GUCEF::vector< UInt32 >& values, TByteVector& out, UInt32* codesUsed )
{GUCEF_TRACE;

    GUCEF::vector< Int64 > wide;
    for ( size_t i=0; i<values.size(); ++i )
        wide.push_back( (Int64) (Int32) values[ i ] );
    EncodeIntegers( wide, 32, out, codesUsed );
}

/*-------------------------------------------------------------------------*/

void
EncodeIntegers64( const GUCEF::vector< UInt64 >& values, TByteVector& out, UInt32* codesUsed )
{GUCEF_TRACE;

    GUCEF::vector< Int64 > wide;
    for ( size_t i=0; i<values.size(); ++i )
        wide.push_back( (Int64) values[ i ] );
    EncodeIntegers( wide, 64, out, codesUsed );
}

/*-------------------------------------------------------------------------*/

void
BuildLiteralOnlyLz4Block( const UInt8* data, size_t size, TByteVector& out )
{GUCEF_TRACE;

    // the token: the high nibble is the literal length (15 means that length bytes follow), the low nibble the match
    // length, which the last sequence of a block does not have
    if ( size < 15 )
        out.push_back( (UInt8) ( size << 4 ) );
    else
    {
        out.push_back( 0xF0 );
        size_t rest = size - 15;
        while ( rest >= 255 )
        {
            out.push_back( 255 );
            rest -= 255;
        }
        out.push_back( (UInt8) rest );
    }
    AppendBytes( out, data, size );
}

/*-------------------------------------------------------------------------*/

bool
CompressLz4Block( const UInt8* data, size_t size, TByteVector& out )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtrVector codecs;
    if ( !CORE::CCoreGlobal::Instance()->GetCodecRegistry().GetCodecs( CORE::CoreCodecTypes::CompressionCodec, "lz4-block", codecs ) || codecs.empty() )
        return false;
    CORE::CDynamicBuffer source;
    source.CopyFrom( (UInt32) size, data );
    CORE::CDynamicBuffer encoded;
    CORE::CDynamicBufferAccess sourceAccess( &source, false );
    CORE::CDynamicBufferAccess encodedAccess( &encoded, false );
    if ( !codecs.front()->Encode( sourceAccess, encodedAccess ) )
        return false;
    AppendBytes( out, encoded.GetConstBufferPtr(), encoded.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
FastCompress( const UInt8* data, size_t size, UInt32 chunkSize, bool literalOnly, TByteVector& out )
{GUCEF_TRACE;

    const size_t chunk = 0 == chunkSize ? size : chunkSize;
    const size_t chunkCount = 0 == size ? 0 : ( size + chunk - 1 ) / chunk;
    if ( 0 == chunkSize || chunkCount <= 1 )
    {
        out.push_back( 0 );
        if ( literalOnly )
        {
            BuildLiteralOnlyLz4Block( data, size, out );
            return true;
        }
        return CompressLz4Block( data, size, out );
    }
    out.push_back( (UInt8) chunkCount );
    for ( size_t c=0; c<chunkCount; ++c )
    {
        const size_t from = c * chunk;
        const size_t length = from + chunk > size ? size - from : chunk;
        TByteVector block;
        if ( literalOnly )
            BuildLiteralOnlyLz4Block( data + from, length, block );
        else
        if ( !CompressLz4Block( data + from, length, block ) )
            return false;
        AppendU32( out, (UInt32) block.size() );
        AppendBytes( out, &block[ 0 ], block.size() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CompressIntegers32( const GUCEF::vector< UInt32 >& values, bool literalOnly, TByteVector& out, UInt32* codesUsed )
{GUCEF_TRACE;

    TByteVector encoded;
    EncodeIntegers32( values, encoded, codesUsed );
    return FastCompress( encoded.empty() ? GUCEF_NULL : &encoded[ 0 ], encoded.size(), 0, literalOnly, out );
}

/*-------------------------------------------------------------------------*/

bool
CompressIntegers64( const GUCEF::vector< UInt64 >& values, bool literalOnly, TByteVector& out, UInt32* codesUsed )
{GUCEF_TRACE;

    TByteVector encoded;
    EncodeIntegers64( values, encoded, codesUsed );
    return FastCompress( encoded.empty() ? GUCEF_NULL : &encoded[ 0 ], encoded.size(), 0, literalOnly, out );
}
