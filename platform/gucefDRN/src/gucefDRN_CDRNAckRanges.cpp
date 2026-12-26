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

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

#include "gucefDRN_CDRNAckRanges.h"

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

CDRNAckRanges::CRange::CRange( void )
    : newest( 0 )
    , length( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNAckRanges::CRange::CRange( UInt32 newestSequence, UInt32 rangeLength )
    : newest( newestSequence )
    , length( rangeLength )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CDRNAckRanges::CRange::GetOldest( void ) const
{GUCEF_TRACE;

    return newest - ( length - 1 );
}

/*-------------------------------------------------------------------------*/

CDRNAckRanges::CDRNAckRanges( void )
    : m_rangeCount( 0 )
    , m_ackDelayUs( 0 )
    , m_plainReceived( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNAckRanges::Clear( void )
{GUCEF_TRACE;

    m_rangeCount = 0;
    m_ackDelayUs = 0;
    m_plainReceived = 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNAckRanges::IsEmpty( void ) const
{GUCEF_TRACE;

    return 0 == m_rangeCount;
}

/*-------------------------------------------------------------------------*/

bool
CDRNAckRanges::Insert( UInt32 sequence )
{GUCEF_TRACE;

    if ( 0 == sequence )
        return false;
    if ( 0 != m_rangeCount && !DRNIsNewerSequence( sequence, m_ranges[ 0 ].newest ) && m_ranges[ 0 ].newest - sequence >= MaxSpan )
        return false;

    // the first range the sequence does not lie before
    UInt32 i = 0;
    while ( i < m_rangeCount && DRNIsNewerSequence( m_ranges[ i ].GetOldest(), sequence ) )
        ++i;
    if ( i < m_rangeCount && !DRNIsNewerSequence( sequence, m_ranges[ i ].newest ) )
        return false;

    bool touchesOlder = i < m_rangeCount && sequence == m_ranges[ i ].newest + 1;
    bool touchesNewer = i > 0 && sequence + 1 == m_ranges[ i - 1 ].GetOldest();
    if ( touchesOlder && touchesNewer )
    {
        m_ranges[ i - 1 ].length += 1 + m_ranges[ i ].length;
        for ( UInt32 n=i+1; n<m_rangeCount; ++n )
            m_ranges[ n - 1 ] = m_ranges[ n ];
        --m_rangeCount;
    }
    else
    if ( touchesOlder )
    {
        m_ranges[ i ].newest = sequence;
        ++m_ranges[ i ].length;
    }
    else
    if ( touchesNewer )
    {
        ++m_ranges[ i - 1 ].length;
    }
    else
    {
        if ( i >= MaxRanges )
            return false;
        UInt32 last = m_rangeCount < MaxRanges ? m_rangeCount++ : MaxRanges - 1;
        for ( UInt32 n=last; n>i; --n )
            m_ranges[ n ] = m_ranges[ n - 1 ];
        m_ranges[ i ] = CRange( sequence, 1 );
    }

    // what lies outside the span goes
    UInt32 newest = m_ranges[ 0 ].newest;
    while ( newest - m_ranges[ m_rangeCount - 1 ].newest >= MaxSpan )
        --m_rangeCount;
    CRange& oldest = m_ranges[ m_rangeCount - 1 ];
    if ( newest - oldest.GetOldest() >= MaxSpan )
        oldest.length = MaxSpan - ( newest - oldest.newest );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNAckRanges::AddOlderRange( UInt32 newest, UInt32 length )
{GUCEF_TRACE;

    if ( 0 == newest || 0 == length || length > MaxSpan || m_rangeCount >= MaxRanges )
        return false;
    if ( length > newest )
        return false;       // it would run over 0, which is never sent
    UInt32 oldest = newest - ( length - 1 );
    if ( 0 != m_rangeCount )
    {
        UInt32 previousOldest = m_ranges[ m_rangeCount - 1 ].GetOldest();
        if ( previousOldest - newest < 2 || previousOldest - newest >= MaxSpan )
            return false;
        if ( m_ranges[ 0 ].newest - oldest >= MaxSpan )
            return false;
    }
    m_ranges[ m_rangeCount++ ] = CRange( newest, length );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNAckRanges::SetFromHeader( UInt32 ackSequence, UInt32 ackBits )
{GUCEF_TRACE;

    Clear();
    if ( 0 == ackSequence )
        return;
    m_ranges[ m_rangeCount++ ] = CRange( ackSequence, 1 );
    for ( UInt32 bit=0; bit<32; ++bit )
    {
        if ( 0 == ( ackBits & ( 1U << bit ) ) )
            continue;
        UInt32 sequence = ackSequence - 1 - bit;
        if ( 0 == sequence )
            continue;
        CRange& range = m_ranges[ m_rangeCount - 1 ];
        if ( sequence + 1 == range.GetOldest() )
            ++range.length;
        else
            m_ranges[ m_rangeCount++ ] = CRange( sequence, 1 );     // 33 sequences make at most 17 ranges
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNAckRanges::GetForHeader( UInt32& ackSequence, UInt32& ackBits ) const
{GUCEF_TRACE;

    ackSequence = GetNewest();
    ackBits = 0;
    if ( 0 == m_rangeCount )
        return;
    for ( UInt32 i=0; i<m_rangeCount; ++i )
    {
        // bit 0 is the sequence before the newest
        UInt32 first = ackSequence - m_ranges[ i ].newest;
        if ( first > 32 )
            break;
        UInt32 last = first + m_ranges[ i ].length - 1;
        if ( last > 32 )
            last = 32;
        for ( UInt32 distance=( 0 == first ? 1 : first ); distance<=last; ++distance )
            ackBits |= 1U << ( distance - 1 );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNAckRanges::ExceedsHeader( void ) const
{GUCEF_TRACE;

    return 0 != m_rangeCount && m_ranges[ 0 ].newest - m_ranges[ m_rangeCount - 1 ].GetOldest() > 32;
}

/*-------------------------------------------------------------------------*/

bool
CDRNAckRanges::Contains( UInt32 sequence ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_rangeCount; ++i )
        if ( m_ranges[ i ].newest - sequence < m_ranges[ i ].length )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNAckRanges::GetNewest( void ) const
{GUCEF_TRACE;

    return 0 != m_rangeCount ? m_ranges[ 0 ].newest : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNAckRanges::GetRangeCount( void ) const
{GUCEF_TRACE;

    return m_rangeCount;
}

/*-------------------------------------------------------------------------*/

const CDRNAckRanges::CRange&
CDRNAckRanges::GetRange( UInt32 index ) const
{GUCEF_TRACE;

    return m_ranges[ index ];
}

/*-------------------------------------------------------------------------*/

void
CDRNAckRanges::SetAckDelay( UInt32 ackDelayUs )
{GUCEF_TRACE;

    m_ackDelayUs = ackDelayUs;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNAckRanges::GetAckDelay( void ) const
{GUCEF_TRACE;

    return m_ackDelayUs;
}

/*-------------------------------------------------------------------------*/

void
CDRNAckRanges::SetPlainReceived( UInt32 plainReceived )
{GUCEF_TRACE;

    m_plainReceived = plainReceived;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNAckRanges::GetPlainReceived( void ) const
{GUCEF_TRACE;

    return m_plainReceived;
}

/*-------------------------------------------------------------------------*/

bool
CDRNAckRanges::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    if ( 0 == m_rangeCount )
        return false;
    writer.WriteVarUInt32( m_ranges[ 0 ].newest );
    writer.WriteVarUInt32( m_ackDelayUs );
    writer.WriteVarUInt32( m_plainReceived );
    writer.WriteVarUInt32( m_rangeCount );
    for ( UInt32 i=0; i<m_rangeCount; ++i )
    {
        writer.WriteVarUInt32( 0 == i ? 0 : m_ranges[ i - 1 ].GetOldest() - m_ranges[ i ].newest - 1 );
        writer.WriteVarUInt32( m_ranges[ i ].length );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNAckRanges::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    Clear();
    UInt32 newest = 0;
    UInt32 ackDelayUs = 0;
    UInt32 plainReceived = 0;
    UInt32 count = 0;
    if ( !reader.ReadVarUInt32( newest ) || !reader.ReadVarUInt32( ackDelayUs ) || !reader.ReadVarUInt32( plainReceived ) || !reader.ReadVarUInt32( count ) )
        return false;
    if ( 0 == newest || 0 == count || count > MaxRanges )
        return false;

    for ( UInt32 i=0; i<count; ++i )
    {
        UInt32 gap = 0;
        UInt32 length = 0;
        bool wellFormed = reader.ReadVarUInt32( gap ) && reader.ReadVarUInt32( length );
        wellFormed = wellFormed && gap < MaxSpan && ( 0 == gap ) == ( 0 == i );
        if ( !wellFormed || !AddOlderRange( 0 == i ? newest : m_ranges[ i - 1 ].GetOldest() - gap - 1, length ) )
        {
            Clear();
            return false;
        }
    }
    m_ackDelayUs = ackDelayUs;
    m_plainReceived = plainReceived;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNAckRanges::GetEncodedSize( void ) const
{GUCEF_TRACE;

    if ( 0 == m_rangeCount )
        return 0;
    UInt32 size = CDRNWireWriter::GetVarUInt32Size( m_ranges[ 0 ].newest )
                + CDRNWireWriter::GetVarUInt32Size( m_ackDelayUs )
                + CDRNWireWriter::GetVarUInt32Size( m_plainReceived )
                + CDRNWireWriter::GetVarUInt32Size( m_rangeCount );
    for ( UInt32 i=0; i<m_rangeCount; ++i )
    {
        size += CDRNWireWriter::GetVarUInt32Size( 0 == i ? 0 : m_ranges[ i - 1 ].GetOldest() - m_ranges[ i ].newest - 1 );
        size += CDRNWireWriter::GetVarUInt32Size( m_ranges[ i ].length );
    }
    return size;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
