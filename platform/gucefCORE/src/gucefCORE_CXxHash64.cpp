/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefCORE_CXxHash64.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt64 Prime1 = 11400714785074694791ULL;
const UInt64 Prime2 = 14029467366897019727ULL;
const UInt64 Prime3 = 1609587929392839161ULL;
const UInt64 Prime4 = 9650029242287828579ULL;
const UInt64 Prime5 = 2870177450012600261ULL;

inline UInt64
RotateLeft( UInt64 value, UInt32 bits )
{
    return ( value << bits ) | ( value >> ( 64 - bits ) );
}

/** 8 bytes as a little endian number, whatever the byte order of the platform */
inline UInt64
Read64( const UInt8* p )
{
    return (UInt64) p[ 0 ] | ( (UInt64) p[ 1 ] << 8 ) | ( (UInt64) p[ 2 ] << 16 ) | ( (UInt64) p[ 3 ] << 24 ) |
           ( (UInt64) p[ 4 ] << 32 ) | ( (UInt64) p[ 5 ] << 40 ) | ( (UInt64) p[ 6 ] << 48 ) | ( (UInt64) p[ 7 ] << 56 );
}

inline UInt64
Read32( const UInt8* p )
{
    return (UInt64) p[ 0 ] | ( (UInt64) p[ 1 ] << 8 ) | ( (UInt64) p[ 2 ] << 16 ) | ( (UInt64) p[ 3 ] << 24 );
}

inline UInt64
Round( UInt64 accumulator, UInt64 input )
{
    accumulator += input * Prime2;
    accumulator = RotateLeft( accumulator, 31 );
    return accumulator * Prime1;
}

inline UInt64
MergeRound( UInt64 hash, UInt64 value )
{
    hash ^= Round( 0, value );
    return hash * Prime1 + Prime4;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt64
CXxHash64::Hash( const void* data, UInt64 size, UInt64 seed )
{GUCEF_TRACE;

    const UInt8* p = static_cast< const UInt8* >( data );
    const UInt8* const end = p + size;
    UInt64 hash = 0;

    if ( size >= 32 )
    {
        // four lanes over the stripes of 32 bytes
        UInt64 v1 = seed + Prime1 + Prime2;
        UInt64 v2 = seed + Prime2;
        UInt64 v3 = seed;
        UInt64 v4 = seed - Prime1;
        const UInt8* const limit = end - 32;
        do
        {
            v1 = Round( v1, Read64( p ) );
            v2 = Round( v2, Read64( p + 8 ) );
            v3 = Round( v3, Read64( p + 16 ) );
            v4 = Round( v4, Read64( p + 24 ) );
            p += 32;
        }
        while ( p <= limit );
        hash = RotateLeft( v1, 1 ) + RotateLeft( v2, 7 ) + RotateLeft( v3, 12 ) + RotateLeft( v4, 18 );
        hash = MergeRound( hash, v1 );
        hash = MergeRound( hash, v2 );
        hash = MergeRound( hash, v3 );
        hash = MergeRound( hash, v4 );
    }
    else
    {
        hash = seed + Prime5;
    }
    hash += size;

    // the rest: 8, then 4, then single bytes
    while ( p + 8 <= end )
    {
        hash ^= Round( 0, Read64( p ) );
        hash = RotateLeft( hash, 27 ) * Prime1 + Prime4;
        p += 8;
    }
    if ( p + 4 <= end )
    {
        hash ^= Read32( p ) * Prime1;
        hash = RotateLeft( hash, 23 ) * Prime2 + Prime3;
        p += 4;
    }
    while ( p < end )
    {
        hash ^= (UInt64) *p * Prime5;
        hash = RotateLeft( hash, 11 ) * Prime1;
        ++p;
    }

    // the avalanche
    hash ^= hash >> 33;
    hash *= Prime2;
    hash ^= hash >> 29;
    hash *= Prime3;
    hash ^= hash >> 32;
    return hash;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
