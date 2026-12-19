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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDFASTDECOMPRESSOR_H
#include "assetpluginUSD_CUsdFastDecompressor.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDFASTDECOMPRESSOR_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDFASTDECOMPRESSOR_H ? */

#include "assetpluginUSD_CUsdIntegerDecoder.h"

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

/** A little endian number of 'bytes' bytes from the data, sign extended to 64 bits */
static UInt64
ReadSigned( const UInt8* data, UInt32 bytes )
{GUCEF_TRACE;

    UInt64 value = 0;
    for ( UInt32 i=0; i<bytes; ++i )
        value |= ( (UInt64) data[ i ] ) << ( 8 * i );
    if ( bytes < 8 && 0 != ( value & ( ( (UInt64) 1 ) << ( bytes * 8 - 1 ) ) ) )
        value |= ~( ( ( (UInt64) 1 ) << ( bytes * 8 ) ) - 1 );
    return value;
}

/*-------------------------------------------------------------------------*/

/** Decodes integers of 'width' bytes (4 or 8) into 64 bit values; the caller narrows them */
static bool
DecodeIntegers( const UInt8* compressed, UInt64 size, UInt64 count, UInt32 width, GUCEF::vector< UInt64 >& out, bool& codecMissing, CORE::CString& error )
{GUCEF_TRACE;

    out.clear();
    codecMissing = false;
    if ( 0 == count )
        return true;
    const UInt64 maxEncoded = ( 4 == width ? CUsdIntegerDecoder::GetMaxEncodedSize32( count ) : CUsdIntegerDecoder::GetMaxEncodedSize64( count ) );
    GUCEF::vector< UInt8 > encoded;
    if ( !CUsdFastDecompressor::Decompress( compressed, size, 0, maxEncoded, encoded, codecMissing, error ) )
        return false;

    const UInt64 codesBytes = ( count * 2 + 7 ) / 8;
    if ( encoded.size() < width + codesBytes )
    {
        error = "The integer data holds " + CORE::UInt64ToString( (UInt64) encoded.size() ) + " bytes, too few for " + CORE::UInt64ToString( count ) + " integers";
        return false;
    }
    const UInt64 common = ReadSigned( &encoded[ 0 ], width );
    const UInt8* codes = &encoded[ width ];
    UInt64 at = width + codesBytes;
    const UInt32 small = 4 == width ? 1 : 2;
    const UInt32 medium = 4 == width ? 2 : 4;
    out.reserve( (size_t) count );
    UInt64 previous = 0;
    for ( UInt64 i=0; i<count; ++i )
    {
        const UInt32 code = ( codes[ i / 4 ] >> ( 2 * ( i % 4 ) ) ) & 3;
        UInt64 delta = common;
        if ( 0 != code )
        {
            const UInt32 bytes = 1 == code ? small : ( 2 == code ? medium : width );
            if ( encoded.size() - at < bytes )
            {
                error = "The integer data ends in the differences of integer " + CORE::UInt64ToString( i );
                return false;
            }
            delta = ReadSigned( &encoded[ (size_t) at ], bytes );
            at += bytes;
        }
        previous += delta;
        out.push_back( 4 == width ? ( previous & 0xFFFFFFFFULL ) : previous );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CUsdIntegerDecoder::GetMaxEncodedSize32( UInt64 count )
{GUCEF_TRACE;

    return 0 == count ? 0 : 4 + ( count * 2 + 7 ) / 8 + count * 4;
}

/*-------------------------------------------------------------------------*/

UInt64
CUsdIntegerDecoder::GetMaxEncodedSize64( UInt64 count )
{GUCEF_TRACE;

    return 0 == count ? 0 : 8 + ( count * 2 + 7 ) / 8 + count * 8;
}

/*-------------------------------------------------------------------------*/

bool
CUsdIntegerDecoder::Decode32( const UInt8* compressed, UInt64 size, UInt64 count, GUCEF::vector< UInt32 >& out, bool& codecMissing, CORE::CString& error )
{GUCEF_TRACE;

    GUCEF::vector< UInt64 > wide;
    out.clear();
    if ( !DecodeIntegers( compressed, size, count, 4, wide, codecMissing, error ) )
        return false;
    out.reserve( wide.size() );
    for ( size_t i=0; i<wide.size(); ++i )
        out.push_back( (UInt32) wide[ i ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdIntegerDecoder::Decode64( const UInt8* compressed, UInt64 size, UInt64 count, GUCEF::vector< UInt64 >& out, bool& codecMissing, CORE::CString& error )
{GUCEF_TRACE;

    return DecodeIntegers( compressed, size, count, 8, out, codecMissing, error );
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
