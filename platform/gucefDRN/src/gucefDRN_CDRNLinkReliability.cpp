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

#include <string.h>

#ifndef GUCEF_DRN_CDRNACKRANGES_H
#include "gucefDRN_CDRNAckRanges.h"
#define GUCEF_DRN_CDRNACKRANGES_H
#endif /* GUCEF_DRN_CDRNACKRANGES_H ? */

#include "gucefDRN_CDRNLinkReliability.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CDRNLinkReliability::GapAckInterval;
const UInt32 CDRNLinkReliability::AckWaitOpcode;
const UInt32 CDRNLinkReliability::DefaultAckWait;
const UInt32 CDRNLinkReliability::MaxAckWait;
const UInt32 CDRNLinkReliability::MaxPlainSequenceLead;
const UInt32 CDRNLinkReliability::MaxMessageSize;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNSequenceWindow::CDRNSequenceWindow( void )
    : m_any( false )
    , m_highest( 0 )
{GUCEF_TRACE;
    Reset();
}

/*-------------------------------------------------------------------------*/

void
CDRNSequenceWindow::Reset( void )
{GUCEF_TRACE;
    m_any = false;
    m_highest = 0;
    memset( m_bits, 0, sizeof( m_bits ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNSequenceWindow::IsSet( UInt32 sequence ) const
{GUCEF_TRACE;
    UInt32 index = sequence & ( WindowSize - 1 );
    return 0 != ( m_bits[ index >> 5 ] & ( 1u << ( index & 31 ) ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNSequenceWindow::Set( UInt32 sequence )
{GUCEF_TRACE;
    UInt32 index = sequence & ( WindowSize - 1 );
    m_bits[ index >> 5 ] |= ( 1u << ( index & 31 ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNSequenceWindow::Unset( UInt32 sequence )
{GUCEF_TRACE;
    UInt32 index = sequence & ( WindowSize - 1 );
    m_bits[ index >> 5 ] &= ~( 1u << ( index & 31 ) );
}

/*-------------------------------------------------------------------------*/

CDRNSequenceWindow::TAcceptResult
CDRNSequenceWindow::Accept( UInt32 sequence, UInt32& gap )
{GUCEF_TRACE;
    gap = 0;
    if ( !m_any )
    {
        m_any = true;
        m_highest = sequence;
        memset( m_bits, 0, sizeof( m_bits ) );
        Set( sequence );
        return SEQUENCE_NEWEST;
    }

    if ( DRNIsNewerSequence( sequence, m_highest ) )
    {
        UInt32 distance = sequence - m_highest;
        if ( distance >= WindowSize )
        {
            memset( m_bits, 0, sizeof( m_bits ) );
        }
        else
        {
            for ( UInt32 s = m_highest + 1; s != sequence; ++s )
                Unset( s );
        }
        Set( sequence );
        gap = GetDistance( sequence, m_highest ) - 1;
        m_highest = sequence;
        return SEQUENCE_NEWEST;
    }

    UInt32 back = m_highest - sequence;
    if ( back >= WindowSize )
        return SEQUENCE_TOO_OLD;
    if ( IsSet( sequence ) )
        return SEQUENCE_DUPLICATE;
    Set( sequence );
    return SEQUENCE_LATE;
}

/*-------------------------------------------------------------------------*/

bool
CDRNSequenceWindow::HasAny( void ) const
{GUCEF_TRACE;
    return m_any;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSequenceWindow::GetHighest( void ) const
{GUCEF_TRACE;
    return m_highest;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNSequenceWindow::GetAckBits( void ) const
{GUCEF_TRACE;
    if ( !m_any )
        return 0;
    UInt32 bits = 0;
    for ( UInt32 n=0; n<32; ++n )
    {
        if ( IsSet( m_highest - 1 - n ) )
            bits |= ( 1u << n );
    }
    return bits;
}

/*-------------------------------------------------------------------------*/

/** The first distance from the highest sequence, from distance on, at which a sequence is not as isSet says; span when there is none */
UInt32
CDRNSequenceWindow::FindRunEnd( UInt32 distance, UInt32 span, bool isSet ) const
{GUCEF_TRACE;

    while ( distance < span )
    {
        // the top bit becomes the sequence at distance, the older ones of the word follow it
        UInt32 index = ( m_highest - distance ) & ( WindowSize - 1 );
        UInt32 shift = index & 31;
        UInt32 word = m_bits[ index >> 5 ];
        word = ( isSet ? ~word : word ) << ( 31 - shift );
        if ( 0 == word )
        {
            distance += shift + 1;
            continue;
        }
        while ( 0 == ( word & 0x80000000u ) )
        {
            word <<= 1;
            ++distance;
        }
        break;
    }
    return distance < span ? distance : span;
}

/*-------------------------------------------------------------------------*/

void
CDRNSequenceWindow::GetRanges( UInt32 span, CDRNAckRanges& ranges ) const
{GUCEF_TRACE;

    ranges.Clear();
    if ( !m_any )
        return;
    if ( span > WindowSize )
        span = WindowSize;
    UInt32 distance = 0;
    while ( distance < span )
    {
        distance = FindRunEnd( distance, span, false );
        if ( distance >= span )
            return;
        UInt32 end = FindRunEnd( distance, span, true );
        UInt32 newest = m_highest - distance;
        if ( newest < end - distance )
        {
            // 0 is in it, which only a peer that breaks the protocol sends: it is left out
            end = distance + newest + 1;
            if ( 0 != newest && !ranges.AddOlderRange( newest, newest ) )
                return;
        }
        else
        if ( !ranges.AddOlderRange( newest, end - distance ) )
            return;
        distance = end;
    }
}

/*-------------------------------------------------------------------------*/

CDRNLinkStats::CDRNLinkStats( void )
{GUCEF_TRACE;
    Clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkStats::Clear( void )
{GUCEF_TRACE;
    m_packetsSent = 0;
    m_packetsReceived = 0;
    m_bytesSent = 0;
    m_bytesReceived = 0;
    m_messagesSent = 0;
    m_messagesReceived = 0;
    m_packetsLost = 0;
    m_duplicatePackets = 0;
    m_tooOldPackets = 0;
    m_staleMessages = 0;
    m_duplicateMessages = 0;
    m_packetsAcked = 0;
    m_messagesResent = 0;
    m_fragmentedMessages = 0;
    m_preAuthRefusedPackets = 0;
    m_rateLimitedPackets = 0;
    m_windowRefusedPackets = 0;
    m_plainTooFarPackets = 0;
}

/*-------------------------------------------------------------------------*/

CIDRNLinkMessageSink::~CIDRNLinkMessageSink()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
