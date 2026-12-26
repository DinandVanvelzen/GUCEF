/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#include "gucefDRN_DRNLinkTypes.h"
#define GUCEF_DRN_DRNLINKTYPES_H
#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */

#include "gucefDRN_CDRNGridChangeList.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt32
CountBits( UInt64 bits )
{GUCEF_TRACE;

    bits = bits - ( ( bits >> 1 ) & 0x5555555555555555ULL );
    bits = ( bits & 0x3333333333333333ULL ) + ( ( bits >> 2 ) & 0x3333333333333333ULL );
    bits = ( bits + ( bits >> 4 ) ) & 0x0F0F0F0F0F0F0F0FULL;
    return (UInt32) ( ( bits * 0x0101010101010101ULL ) >> 56 );
}

/*-------------------------------------------------------------------------*/

/** The lowest bit that is set, of a value that is not 0. The product has another top for each of the 64 bits */
static inline UInt32
GetLowestBit( UInt64 bits )
{GUCEF_TRACE;

    static const UInt8 positions[ 64 ] =
    {
         0,  1,  2, 53,  3,  7, 54, 27,  4, 38, 41,  8, 34, 55, 48, 28,
        62,  5, 39, 46, 44, 42, 22,  9, 24, 35, 59, 56, 49, 18, 29, 11,
        63, 52,  6, 26, 37, 40, 33, 47, 61, 45, 43, 21, 23, 58, 17, 10,
        51, 25, 36, 32, 60, 20, 57, 16, 50, 31, 19, 15, 30, 14, 13, 12
    };
    return positions[ ( ( bits & ( 0 - bits ) ) * 0x022FDD63CC95386DULL ) >> 58 ];
}

/*-------------------------------------------------------------------------*/

static UInt32
GetHighestBit( UInt64 bits )
{GUCEF_TRACE;

    for ( UInt32 shift=1; shift<64; shift*=2 )
        bits |= bits >> shift;
    return CountBits( bits ) - 1;
}

/*-------------------------------------------------------------------------*/

CDRNGridChangeList::CDRNGridChangeList( void )
    : m_bits()
    , m_words()
    , m_size( 0 )
    , m_count( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNGridChangeList::Reserve( UInt32 count )
{GUCEF_TRACE;

    size_t words = ( (size_t) count + 63 ) / 64;
    m_bits.reserve( words );
    m_words.reserve( ( words + 63 ) / 64 );
}

/*-------------------------------------------------------------------------*/

void
CDRNGridChangeList::Resize( UInt32 count )
{GUCEF_TRACE;

    if ( count < m_size )
        RemoveRange( count, m_size - count );
    size_t words = ( (size_t) count + 63 ) / 64;
    m_bits.resize( words, 0 );
    m_words.resize( ( words + 63 ) / 64, 0 );
    m_size = count;
}

/*-------------------------------------------------------------------------*/

void
CDRNGridChangeList::AddBits( UInt32 word, UInt64 bits )
{GUCEF_TRACE;

    UInt64 added = bits & ~m_bits[ word ];
    if ( 0 == added )
        return;
    m_bits[ word ] |= added;
    m_words[ word >> 6 ] |= (UInt64) 1 << ( word & 63 );
    m_count += CountBits( added );
}

/*-------------------------------------------------------------------------*/

void
CDRNGridChangeList::RemoveBits( UInt32 word, UInt64 bits )
{GUCEF_TRACE;

    UInt64 removed = bits & m_bits[ word ];
    if ( 0 == removed )
        return;
    m_bits[ word ] &= ~removed;
    if ( 0 == m_bits[ word ] )
        m_words[ word >> 6 ] &= ~( (UInt64) 1 << ( word & 63 ) );
    m_count -= CountBits( removed );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNGridChangeList::GetNextWord( UInt32 word ) const
{GUCEF_TRACE;

    UInt32 wordCount = (UInt32) m_bits.size();
    if ( word >= wordCount )
        return wordCount;
    UInt32 group = word >> 6;
    UInt64 bits = m_words[ group ] & ( ~(UInt64) 0 << ( word & 63 ) );
    while ( 0 == bits )
    {
        if ( ++group >= m_words.size() )
            return wordCount;
        bits = m_words[ group ];
    }
    return ( group << 6 ) + GetLowestBit( bits );
}

/*-------------------------------------------------------------------------*/

void
CDRNGridChangeList::AddAll( void )
{GUCEF_TRACE;

    AddRange( 0, m_size );
}

/*-------------------------------------------------------------------------*/

void
CDRNGridChangeList::RemoveAll( void )
{GUCEF_TRACE;

    UInt32 wordCount = (UInt32) m_bits.size();
    for ( UInt32 word=GetNextWord( 0 ); word<wordCount; word=GetNextWord( word + 1 ) )
        m_bits[ word ] = 0;
    for ( size_t i=0; i<m_words.size(); ++i )
        m_words[ i ] = 0;
    m_count = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNGridChangeList::AddRange( UInt32 first, UInt32 length )
{GUCEF_TRACE;

    while ( length > 0 )
    {
        UInt32 bit = first & 63;
        UInt32 count = 64 - bit < length ? 64 - bit : length;
        AddBits( first >> 6, ( ~(UInt64) 0 >> ( 64 - count ) ) << bit );
        first += count;
        length -= count;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNGridChangeList::RemoveRange( UInt32 first, UInt32 length )
{GUCEF_TRACE;

    while ( length > 0 )
    {
        UInt32 bit = first & 63;
        UInt32 count = 64 - bit < length ? 64 - bit : length;
        RemoveBits( first >> 6, ( ~(UInt64) 0 >> ( 64 - count ) ) << bit );
        first += count;
        length -= count;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNGridChangeList::AddList( const CDRNGridChangeList& other, const CDRNGridChangeList* except )
{GUCEF_TRACE;

    UInt32 wordCount = (UInt32) other.m_bits.size();
    for ( UInt32 word=other.GetNextWord( 0 ); word<wordCount; word=other.GetNextWord( word + 1 ) )
        AddBits( word, GUCEF_NULL != except ? other.m_bits[ word ] & ~except->m_bits[ word ] : other.m_bits[ word ] );
}

/*-------------------------------------------------------------------------*/

void
CDRNGridChangeList::KeepList( const CDRNGridChangeList& other )
{GUCEF_TRACE;

    UInt32 wordCount = (UInt32) m_bits.size();
    for ( UInt32 word=GetNextWord( 0 ); word<wordCount; word=GetNextWord( word + 1 ) )
        RemoveBits( word, ~other.m_bits[ word ] );
}

/*-------------------------------------------------------------------------*/

bool
CDRNGridChangeList::IsSame( const CDRNGridChangeList& other ) const
{GUCEF_TRACE;

    return m_count == other.m_count && m_size == other.m_size && ( 0 == m_count || 0 == memcmp( &m_bits[ 0 ], &other.m_bits[ 0 ], m_bits.size() * sizeof( UInt64 ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNGridChangeList::HasOther( const CDRNGridChangeList& except ) const
{GUCEF_TRACE;

    UInt32 wordCount = (UInt32) m_bits.size();
    for ( UInt32 word=GetNextWord( 0 ); word<wordCount; word=GetNextWord( word + 1 ) )
        if ( 0 != ( m_bits[ word ] & ~except.m_bits[ word ] ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNGridChangeList::GetNext( UInt32 from ) const
{GUCEF_TRACE;

    if ( from >= m_size )
        return DRN_INVALID_INDEX;
    UInt32 word = from >> 6;
    UInt64 bits = m_bits[ word ] & ( ~(UInt64) 0 << ( from & 63 ) );
    if ( 0 == bits )
    {
        word = GetNextWord( word + 1 );
        if ( word >= m_bits.size() )
            return DRN_INVALID_INDEX;
        bits = m_bits[ word ];
    }
    return ( word << 6 ) + GetLowestBit( bits );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNGridChangeList::GetPrevious( UInt32 before ) const
{GUCEF_TRACE;

    before = before < m_size ? before : m_size;
    if ( 0 == before )
        return DRN_INVALID_INDEX;
    UInt32 word = ( before - 1 ) >> 6;
    UInt64 bits = m_bits[ word ] & ( ~(UInt64) 0 >> ( 63 - ( ( before - 1 ) & 63 ) ) );
    if ( 0 == bits )
    {
        UInt32 group = word >> 6;
        UInt64 words = m_words[ group ] & ( ( (UInt64) 1 << ( word & 63 ) ) - 1 );
        while ( 0 == words )
        {
            if ( 0 == group )
                return DRN_INVALID_INDEX;
            words = m_words[ --group ];
        }
        word = ( group << 6 ) + GetHighestBit( words );
        bits = m_bits[ word ];
    }
    return ( word << 6 ) + GetHighestBit( bits );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNGridChangeList::GetRunEnd( UInt32 from ) const
{GUCEF_TRACE;

    if ( from >= m_size )
        return m_size;
    UInt32 word = from >> 6;
    UInt64 bits = ~m_bits[ word ] & ( ~(UInt64) 0 << ( from & 63 ) );
    while ( 0 == bits )
    {
        if ( ++word >= m_bits.size() )
            return m_size;
        bits = ~m_bits[ word ];
    }
    UInt32 index = ( word << 6 ) + GetLowestBit( bits );
    return index < m_size ? index : m_size;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
