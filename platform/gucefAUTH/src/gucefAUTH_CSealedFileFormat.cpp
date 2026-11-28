/*
 *  gucefAUTH: GUCEF module providing player and service authentication through external identity providers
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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_AUTH_CAUTHCRYPTO_H
#include "gucefAUTH_CAuthCrypto.h"
#define GUCEF_AUTH_CAUTHCRYPTO_H
#endif /* GUCEF_AUTH_CAUTHCRYPTO_H ? */

#include "gucefAUTH_CSealedFileFormat.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUTH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt8 CSealedFileFormat::Magic[ 8 ] = { 'G', 'U', 'C', 'E', 'F', 'S', 'E', 'F' };
const UInt16 CSealedFileFormat::FormatVersion;
const UInt32 CSealedFileFormat::KeySize;
const UInt32 CSealedFileFormat::NoncePrefixSize;
const UInt32 CSealedFileFormat::KeyCheckSize;
const UInt32 CSealedFileFormat::TagSize;
const UInt32 CSealedFileFormat::FixedHeaderSize;
const UInt32 CSealedFileFormat::MaxContextSize;
const UInt32 CSealedFileFormat::DefaultSegmentSize;
const UInt32 CSealedFileFormat::MinSegmentSize;
const UInt32 CSealedFileFormat::MaxSegmentSize;
const UInt32 CSealedFileFormat::SegmentAadSize;

static const char KeyDerivationInfo[] = "gucefAUTH sealed file v1";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PutUInt16( UInt8* target, UInt16 value )
{GUCEF_TRACE;

    target[ 0 ] = (UInt8) ( value & 0xFF );
    target[ 1 ] = (UInt8) ( ( value >> 8 ) & 0xFF );
}

/*-------------------------------------------------------------------------*/

static void
PutUInt32( UInt8* target, UInt32 value )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        target[ i ] = (UInt8) ( ( value >> ( 8 * i ) ) & 0xFF );
}

/*-------------------------------------------------------------------------*/

static UInt16
GetUInt16( const UInt8* source )
{GUCEF_TRACE;

    return (UInt16) ( source[ 0 ] | ( source[ 1 ] << 8 ) );
}

/*-------------------------------------------------------------------------*/

static UInt32
GetUInt32( const UInt8* source )
{GUCEF_TRACE;

    UInt32 value = 0;
    for ( UInt32 i=0; i<4; ++i )
        value |= ( (UInt32) source[ i ] ) << ( 8 * i );
    return value;
}

/*-------------------------------------------------------------------------*/

static void
PutUInt64BigEndian( UInt8* target, UInt64 value )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<8; ++i )
        target[ i ] = (UInt8) ( ( value >> ( 8 * ( 7 - i ) ) ) & 0xFF );
}

/*-------------------------------------------------------------------------*/

const char*
CSealedFileFormat::ResultToString( EResult result )
{GUCEF_TRACE;

    switch ( result )
    {
        case RESULT_OK:                     return "OK";
        case RESULT_INVALID_ARGUMENT:       return "INVALID_ARGUMENT";
        case RESULT_NO_AEAD:                return "NO_AEAD";
        case RESULT_NO_RANDOM:              return "NO_RANDOM";
        case RESULT_IO_ERROR:               return "IO_ERROR";
        case RESULT_NOT_SEALED_FILE:        return "NOT_SEALED_FILE";
        case RESULT_UNSUPPORTED_VERSION:    return "UNSUPPORTED_VERSION";
        case RESULT_WRONG_KEY:              return "WRONG_KEY";
        case RESULT_HEADER_DAMAGED:         return "HEADER_DAMAGED";
        case RESULT_SEGMENT_DAMAGED:        return "SEGMENT_DAMAGED";
        case RESULT_TRUNCATED:              return "TRUNCATED";
        case RESULT_CONTEXT_MISMATCH:       return "CONTEXT_MISMATCH";
        case RESULT_DIGEST_MISMATCH:        return "DIGEST_MISMATCH";
        default:                            return "UNKNOWN";
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CSealedFileFormat::GetHeaderSize( UInt32 contextSize )
{GUCEF_TRACE;

    return FixedHeaderSize + contextSize + TagSize;
}

/*-------------------------------------------------------------------------*/

UInt64
CSealedFileFormat::GetSealedSize( UInt64 plaintextSize, UInt32 segmentSize, UInt32 contextSize )
{GUCEF_TRACE;

    if ( 0 == segmentSize )
        return 0;
    // the last segment holds 1 to segmentSize bytes, or 0 for an empty file: there is always one
    UInt64 segments = plaintextSize / segmentSize;
    if ( 0 != ( plaintextSize % segmentSize ) || 0 == plaintextSize )
        ++segments;
    // a size near 2^64 has no sealed size: the sum saturates instead of wrapping to a small number
    const UInt64 headerSize = (UInt64) GetHeaderSize( contextSize );
    if ( segments > ( GUCEF_UINT64MAX - headerSize ) / TagSize )
        return GUCEF_UINT64MAX;
    const UInt64 overhead = headerSize + segments * TagSize;
    if ( plaintextSize > GUCEF_UINT64MAX - overhead )
        return GUCEF_UINT64MAX;
    return overhead + plaintextSize;
}

/*-------------------------------------------------------------------------*/

bool
CSealedFileFormat::DeriveFileKeys( const UInt8* key, const UInt8* noncePrefix, UInt8* fileKey, UInt8* keyCheck )
{GUCEF_TRACE;

    if ( GUCEF_NULL == key || GUCEF_NULL == noncePrefix || GUCEF_NULL == fileKey || GUCEF_NULL == keyCheck )
        return false;
    UInt8 derived[ 64 ];
    bool ok = CORE::CHkdfSha256::Derive( noncePrefix, NoncePrefixSize, key, KeySize, KeyDerivationInfo, (UInt32) ( sizeof( KeyDerivationInfo ) - 1 ), derived, sizeof( derived ) );
    if ( ok )
    {
        memcpy( fileKey, derived, KeySize );
        memcpy( keyCheck, derived + KeySize, KeyCheckSize );
    }
    else
    {
        CAuthCrypto::Wipe( fileKey, KeySize );
        CAuthCrypto::Wipe( keyCheck, KeyCheckSize );
    }
    CAuthCrypto::Wipe( derived, sizeof( derived ) );
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CSealedFileFormat::MakeNonce( const UInt8* noncePrefix, UInt64 index, UInt8* nonce )
{GUCEF_TRACE;

    memcpy( nonce, noncePrefix, NoncePrefixSize );
    PutUInt64BigEndian( nonce + NoncePrefixSize, index );
}

/*-------------------------------------------------------------------------*/

void
CSealedFileFormat::MakeSegmentAad( const UInt8* headerDigest, UInt64 index, bool isFinal, UInt8* aad )
{GUCEF_TRACE;

    memcpy( aad, headerDigest, CORE::CSha256::DigestSize );
    PutUInt64BigEndian( aad + CORE::CSha256::DigestSize, index );
    aad[ CORE::CSha256::DigestSize + 8 ] = isFinal ? 1 : 0;
}

/*-------------------------------------------------------------------------*/

void
CSealedFileFormat::BuildHeader( UInt32 segmentSize             ,
                                const UInt8* noncePrefix       ,
                                const UInt8* keyCheck          ,
                                const void* context            ,
                                UInt32 contextSize             ,
                                CORE::CDynamicBuffer& header   )
{GUCEF_TRACE;

    UInt8 fixed[ FixedHeaderSize ];
    memcpy( fixed, Magic, sizeof( Magic ) );
    PutUInt16( fixed + 8, FormatVersion );
    PutUInt16( fixed + 10, 0 );
    PutUInt32( fixed + 12, segmentSize );
    memcpy( fixed + 16, noncePrefix, NoncePrefixSize );
    memcpy( fixed + 32, keyCheck, KeyCheckSize );
    PutUInt16( fixed + 48, (UInt16) contextSize );
    header.SetDataSize( 0 );
    header.SetBufferSize( FixedHeaderSize + contextSize + TagSize );
    header.Append( fixed, FixedHeaderSize );
    if ( contextSize > 0 )
        header.Append( context, contextSize );
}

/*-------------------------------------------------------------------------*/

CSealedFileFormat::EResult
CSealedFileFormat::ParseFixedHeader( const UInt8* fixedHeader  ,
                                     UInt32& segmentSize        ,
                                     UInt8* noncePrefix         ,
                                     UInt8* keyCheck            ,
                                     UInt32& contextSize        )
{GUCEF_TRACE;

    if ( 0 != memcmp( fixedHeader, Magic, sizeof( Magic ) ) )
        return RESULT_NOT_SEALED_FILE;
    if ( FormatVersion != GetUInt16( fixedHeader + 8 ) )
        return RESULT_UNSUPPORTED_VERSION;
    if ( 0 != GetUInt16( fixedHeader + 10 ) )
        return RESULT_HEADER_DAMAGED;
    segmentSize = GetUInt32( fixedHeader + 12 );
    contextSize = GetUInt16( fixedHeader + 48 );
    if ( segmentSize < MinSegmentSize || segmentSize > MaxSegmentSize || contextSize > MaxContextSize )
        return RESULT_HEADER_DAMAGED;
    memcpy( noncePrefix, fixedHeader + 16, NoncePrefixSize );
    memcpy( keyCheck, fixedHeader + 32, KeyCheckSize );
    return RESULT_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUTH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
