/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#include "gucefGUPPACK_CGupPackChunker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackChunker::CGupPackChunker( UInt32 minSize, UInt32 avgSize, UInt32 maxSize )
    : m_min( minSize )
    , m_avg( avgSize )
    , m_max( maxSize )
    , m_maskSmall( 0 )
    , m_maskLarge( 0 )
{GUCEF_TRACE;

    // the gear table: SplitMix64 from a fixed seed, so that every implementation has the same one
    UInt64 state = 0x47555050414B3031ull;     // "GUPPAK01"
    for ( UInt32 i = 0; i < 256; ++i )
    {
        state += 0x9E3779B97F4A7C15ull;
        UInt64 z = state;
        z = ( z ^ ( z >> 30 ) ) * 0xBF58476D1CE4E5B9ull;
        z = ( z ^ ( z >> 27 ) ) * 0x94D049BB133111EBull;
        m_gear[ i ] = z ^ ( z >> 31 );
    }

    // the masks cover the high bits of the hash, which depend on the last 64 bytes: with bits = log2( average ) the
    // small mask has bits + 2 bits and the large one bits - 2
    UInt32 bits = 0;
    while ( bits < 31 && ( (UInt32) 1 << ( bits + 1 ) ) <= m_avg )
        ++bits;
    if ( bits >= 4 )
    {
        m_maskSmall = ~(UInt64) 0 << ( 64 - ( bits + 2 ) );
        m_maskLarge = ~(UInt64) 0 << ( 64 - ( bits - 2 ) );
    }
}


/*-------------------------------------------------------------------------*/


UInt32
CGupPackChunker::DefaultMinSize( UInt32 avgSize )
{GUCEF_TRACE;

    return avgSize / 4;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackChunker::DefaultMaxSize( UInt32 avgSize )
{GUCEF_TRACE;

    const UInt64 maxSize = (UInt64) avgSize * 4;
    return maxSize > (UInt64) CGupPackFormat::MaxBlockPlainSize ? (UInt32) CGupPackFormat::MaxBlockPlainSize : (UInt32) maxSize;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackChunker::IsValid( void ) const
{GUCEF_TRACE;

    return m_min >= 64 && m_min < m_avg && m_avg < m_max && m_max <= (UInt32) CGupPackFormat::MaxBlockPlainSize && 0 != m_maskSmall;
}


/*-------------------------------------------------------------------------*/


UInt32
CGupPackChunker::GetMinSize( void ) const
{GUCEF_TRACE;

    return m_min;
}


/*-------------------------------------------------------------------------*/


UInt32
CGupPackChunker::GetAvgSize( void ) const
{GUCEF_TRACE;

    return m_avg;
}


/*-------------------------------------------------------------------------*/


UInt32
CGupPackChunker::GetMaxSize( void ) const
{GUCEF_TRACE;

    return m_max;
}


/*-------------------------------------------------------------------------*/


UInt64
CGupPackChunker::GetGear( UInt32 index ) const
{GUCEF_TRACE;

    return m_gear[ index & 0xFF ];
}


/*-------------------------------------------------------------------------*/


UInt32
CGupPackChunker::NextCut( const UInt8* data, UInt32 size ) const
{GUCEF_TRACE;

    if ( size <= m_min )
        return size;

    const UInt32 limit = size < m_max ? size : m_max;
    const UInt32 normal = m_avg < limit ? m_avg : limit;
    UInt64 hash = 0;
    UInt32 i = m_min;
    while ( i < normal )
    {
        hash = ( hash << 1 ) + m_gear[ data[ i ] ];
        ++i;
        if ( 0 == ( hash & m_maskSmall ) )
            return i;
    }
    while ( i < limit )
    {
        hash = ( hash << 1 ) + m_gear[ data[ i ] ];
        ++i;
        if ( 0 == ( hash & m_maskLarge ) )
            return i;
    }
    return limit;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
