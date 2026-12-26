/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMUTATOR_H
#include "FuzzDRNMutator.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNMUTATOR_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMUTATOR_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

CFuzzDRNMutator::CFuzzDRNMutator( UInt64 seed )
    : m_state( seed * 2685821657736338717ULL + 1 )
    , m_size( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt32
CFuzzDRNMutator::Next( UInt32 limit )
{GUCEF_TRACE;

    m_state ^= m_state >> 12;
    m_state ^= m_state << 25;
    m_state ^= m_state >> 27;
    return (UInt32) ( ( ( m_state * 2685821657736338717ULL ) >> 32 ) % limit );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNMutator::Change( const CFuzzDRNCorpus& corpus )
{GUCEF_TRACE;

    static const UInt32 interesting[] = { 0, 1, 2, 0x7F, 0x80, 0xFF, 0x100, 0x3FFF, 0x4000, 0x7FFF, 0xFFFF, 0x10000, 0xFFFFFF, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF };

    if ( 0 == m_size )
    {
        m_data[ 0 ] = (UInt8) Next( 256 );
        m_size = 1;
        return;
    }
    UInt32 at = Next( m_size );
    UInt32 length = 1 + Next( 0 == Next( 8 ) ? 256 : 16 );
    switch ( Next( 9 ) )
    {
        case 0: m_data[ at ] = (UInt8) ( m_data[ at ] ^ ( 1 << Next( 8 ) ) ); break;
        case 1: m_data[ at ] = (UInt8) Next( 256 ); break;
        case 2:
        {
            UInt32 value = interesting[ Next( sizeof( interesting ) / sizeof( interesting[ 0 ] ) ) ];
            UInt32 width = 1u << Next( 3 );
            for ( UInt32 i=0; i<width && at+i<m_size; ++i )
                m_data[ at+i ] = (UInt8) ( value >> ( 8*i ) );
            break;
        }
        case 3:
        {
            // a number of variable length with a large value
            static const UInt8 large[] = { 0xFF, 0xFF, 0xFF, 0xFF, 0x0F };
            UInt32 width = 1 + Next( sizeof( large ) );
            for ( UInt32 i=0; i<width && at+i<m_size; ++i )
                m_data[ at+i ] = i+1 == width ? (UInt8) ( large[ i ] & 0x7F ) : large[ i ];
            break;
        }
        case 4:     // insert
        {
            if ( m_size + length > MaxInputSize )
                break;
            memmove( m_data + at + length, m_data + at, m_size - at );
            for ( UInt32 i=0; i<length; ++i )
                m_data[ at+i ] = (UInt8) Next( 256 );
            m_size += length;
            break;
        }
        case 5:     // remove
        {
            if ( length > m_size - at )
                length = m_size - at;
            memmove( m_data + at, m_data + at + length, m_size - at - length );
            m_size -= length;
            break;
        }
        case 6:     // repeat
        {
            if ( length > m_size - at )
                length = m_size - at;
            UInt32 times = 1 + Next( 0 == Next( 16 ) ? 200 : 4 );
            for ( UInt32 n=0; n<times && m_size + length <= MaxInputSize; ++n )
            {
                memmove( m_data + at + length, m_data + at, m_size - at );
                m_size += length;
            }
            break;
        }
        case 7:     // cut
        {
            m_size = at;
            break;
        }
        default:    // a part of another input
        {
            const CORE::CDynamicBuffer& other = corpus.GetInput( Next( corpus.GetCount() ) );
            UInt32 otherSize = other.GetDataSize();
            if ( 0 == otherSize )
                break;
            UInt32 from = Next( otherSize );
            UInt32 count = 1 + Next( otherSize - from );
            if ( count > MaxInputSize - at )
                count = MaxInputSize - at;
            memcpy( m_data + at, static_cast< const UInt8* >( other.GetConstBufferPtr() ) + from, count );
            if ( at + count > m_size )
                m_size = at + count;
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNMutator::Make( const CFuzzDRNCorpus& corpus, CORE::CDynamicBuffer& input )
{GUCEF_TRACE;

    const CORE::CDynamicBuffer& base = corpus.GetInput( Next( corpus.GetCount() ) );
    m_size = base.GetDataSize() > MaxInputSize ? MaxInputSize : base.GetDataSize();
    if ( m_size > 0 )
        memcpy( m_data, base.GetConstBufferPtr(), m_size );
    UInt32 changes = 1u << Next( 4 );
    for ( UInt32 i=0; i<changes; ++i )
        Change( corpus );
    input.SetDataSize( 0 );
    input.CopyFrom( m_size, m_data );
    input.SetDataSize( m_size );
}

}; /* namespace DRNFUZZ */
