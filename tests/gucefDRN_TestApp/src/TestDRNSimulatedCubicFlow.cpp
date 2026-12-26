/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDCUBICFLOW_H
#include "TestDRNSimulatedCubicFlow.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDCUBICFLOW_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDCUBICFLOW_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

CSimulatedCubicFlow::CSimulatedCubicFlow( void )
    : m_line( GUCEF_NULL )
    , m_flow( 0 )
    , m_packetSize( 0 )
    , m_ackDelayUs( 0 )
    , m_running( false )
    , m_payload()
    , m_sent()
    , m_acks()
    , m_ackHead( 0 )
    , m_ackCount( 0 )
    , m_oldest( 0 )
    , m_next( 0 )
    , m_highestAcked( 0 )
    , m_recoveryEnd( 0 )
    , m_window( 0 )
    , m_threshold( 0 )
    , m_maxWindow( 0 )
    , m_friendlyWindow( 0 )
    , m_origin( 0 )
    , m_epochStart( 0 )
    , m_kMs( 0 )
    , m_rttUs( 0 )
    , m_bytesInFlight( 0 )
    , m_bytesAcked( 0 )
    , m_progressTime( 0 )
    , m_startTime( 0 )
    , m_lastCutWindow( 0 )
    , m_lastCutTime( 0 )
    , m_cuts( 0 )
    , m_timeouts( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSimulatedCubicFlow::Start( UInt64 now, CSimulatedBottleneck& line, UInt32 flow, UInt32 packetSize, UInt32 ackDelayUs )
{GUCEF_TRACE;

    m_line = &line;
    m_flow = flow;
    m_packetSize = packetSize;
    m_ackDelayUs = ackDelayUs;
    m_running = true;
    m_payload.resize( packetSize, 0 );
    m_sent.resize( 256 );
    m_acks.resize( 256 );
    m_window = (UInt64) 10 * packetSize << 16;
    m_threshold = (UInt64) 1 << 62;
    m_startTime = now;
    m_progressTime = now;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedCubicFlow::Stop( void )
{GUCEF_TRACE;

    m_running = false;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedCubicFlow::GetFlow( void ) const
{GUCEF_TRACE;

    return m_flow;
}

/*-------------------------------------------------------------------------*/

UInt64
CSimulatedCubicFlow::CubeRoot( UInt64 value )
{GUCEF_TRACE;

    // bit by bit, so that it gives the same on every platform
    UInt64 root = 0;
    for ( int shift=63; shift>=0; shift-=3 )
    {
        root *= 2;
        UInt64 step = 3 * root * ( root + 1 ) + 1;
        if ( ( value >> shift ) >= step )
        {
            value -= step << shift;
            ++root;
        }
    }
    return root;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedCubicFlow::OnDelivered( const CSimulatedPacket& packet )
{GUCEF_TRACE;

    if ( m_ackCount == m_acks.size() )
    {
        GUCEF::vector< CAck > acks;
        acks.resize( m_acks.size() * 2 );
        for ( UInt32 i=0; i<m_ackCount; ++i )
            acks[ i ] = m_acks[ ( m_ackHead + i ) & ( m_acks.size() - 1 ) ];
        m_acks.swap( acks );
        m_ackHead = 0;
    }
    CAck& ack = m_acks[ ( m_ackHead + m_ackCount ) & ( m_acks.size() - 1 ) ];
    ack.time = packet.arrivalTime + m_ackDelayUs;
    ack.sequence = 0;
    for ( UInt32 i=0; i<8; ++i )
        ack.sequence |= (UInt64) packet.GetData()[ i ] << ( 8 * i );
    ++m_ackCount;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedCubicFlow::Grow( UInt64 now )
{GUCEF_TRACE;

    UInt64 segment = (UInt64) m_packetSize << 16;
    if ( m_window < m_threshold )
    {
        m_window += segment;
        return;
    }
    UInt64 window = m_window >> 16;
    if ( 0 == m_epochStart )
    {
        m_epochStart = now;
        m_origin = m_maxWindow > m_window ? m_maxWindow : m_window;
        // the time in ms the curve needs to get back: cube root of the difference in packets over 0.4 per second cubed
        m_kMs = CubeRoot( ( ( m_origin - m_window ) >> 16 ) * 2500000000ULL / m_packetSize );
        m_friendlyWindow = m_window;
    }
    UInt64 timeMs = ( now - m_epochStart + m_rttUs ) / 1000;
    bool before = timeMs < m_kMs;
    UInt64 distance = before ? m_kMs - timeMs : timeMs - m_kMs;
    if ( distance > 50000 )
        distance = 50000;
    UInt64 offset = distance * distance * distance * m_packetSize / 2500000000ULL;
    UInt64 origin = m_origin >> 16;
    UInt64 target = before ? ( origin > offset ? origin - offset : 0 ) : origin + offset;
    if ( target > window + window / 2 )
        target = window + window / 2;
    if ( target > window )
        m_window += ( ( target - window ) * m_packetSize << 16 ) / window;

    // the window an additive increase of 9/17 packets per round trip would have after the same cut
    m_friendlyWindow += ( ( (UInt64) 9 * m_packetSize * m_packetSize ) << 16 ) / ( 17 * window );
    if ( m_friendlyWindow > m_window )
        m_window = m_friendlyWindow;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedCubicFlow::OnLoss( UInt64 now, UInt64 sequence )
{GUCEF_TRACE;

    if ( sequence < m_recoveryEnd )
        return;
    m_recoveryEnd = m_next;
    ++m_cuts;
    m_lastCutWindow = m_window >> 16;
    m_lastCutTime = now;
    m_maxWindow = m_window < m_maxWindow ? m_window / 20 * 17 : m_window;
    m_window = m_window / 10 * 7;
    UInt64 smallest = (UInt64) 2 * m_packetSize << 16;
    if ( m_window < smallest )
        m_window = smallest;
    m_threshold = m_window;
    m_epochStart = 0;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedCubicFlow::OnAck( UInt64 ackTime, UInt64 sequence )
{GUCEF_TRACE;

    if ( sequence < m_oldest || sequence >= m_next )
        return;
    CSent& sent = m_sent[ (size_t) sequence & ( m_sent.size() - 1 ) ];
    if ( sent.done )
        return;                 // a duplicate
    sent.done = true;
    m_bytesInFlight -= m_packetSize;
    m_bytesAcked += m_packetSize;
    m_progressTime = ackTime;
    UInt64 rtt = ackTime - sent.sendTime;
    m_rttUs = 0 == m_rttUs ? rtt : ( 7 * m_rttUs + rtt ) / 8;
    if ( sequence > m_highestAcked )
        m_highestAcked = sequence;
    for ( ; m_oldest < m_next; ++m_oldest )
    {
        if ( m_sent[ (size_t) m_oldest & ( m_sent.size() - 1 ) ].done )
            continue;
        if ( m_oldest + 3 > m_highestAcked )
            break;
        m_bytesInFlight -= m_packetSize;
        OnLoss( ackTime, m_oldest );
    }
    if ( sequence >= m_recoveryEnd )
        Grow( ackTime );
}

/*-------------------------------------------------------------------------*/

void
CSimulatedCubicFlow::Pass( UInt64 now )
{GUCEF_TRACE;

    while ( 0 != m_ackCount && m_acks[ m_ackHead ].time <= now )
    {
        CAck ack = m_acks[ m_ackHead ];
        m_ackHead = ( m_ackHead + 1 ) & ( (UInt32) m_acks.size() - 1 );
        --m_ackCount;
        OnAck( ack.time, ack.sequence );
    }
    if ( 0 != m_bytesInFlight && now >= GetNextTime() && 0 == m_ackCount )
    {
        ++m_timeouts;
        m_recoveryEnd = 0;
        OnLoss( now, m_next );
        m_window = (UInt64) 2 * m_packetSize << 16;
        m_oldest = m_next;
        m_bytesInFlight = 0;
    }
    while ( m_running && m_bytesInFlight + m_packetSize <= ( m_window >> 16 ) )
    {
        if ( m_next - m_oldest == m_sent.size() )
        {
            GUCEF::vector< CSent > ring;
            ring.resize( m_sent.size() * 2 );
            for ( UInt64 s=m_oldest; s<m_next; ++s )
                ring[ (size_t) s & ( ring.size() - 1 ) ] = m_sent[ (size_t) s & ( m_sent.size() - 1 ) ];
            m_sent.swap( ring );
        }
        CSent& sent = m_sent[ (size_t) m_next & ( m_sent.size() - 1 ) ];
        sent.sendTime = now;
        sent.done = false;
        for ( UInt32 i=0; i<8; ++i )
            m_payload[ i ] = (UInt8) ( m_next >> ( 8 * i ) );
        if ( 0 == m_bytesInFlight )
            m_progressTime = now;
        ++m_next;
        m_bytesInFlight += m_packetSize;
        m_line->Send( now, m_flow, &m_payload[ 0 ], m_packetSize );
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CSimulatedCubicFlow::GetNextTime( void ) const
{GUCEF_TRACE;

    if ( 0 != m_ackCount )
        return m_acks[ m_ackHead ].time;
    if ( 0 != m_bytesInFlight )
    {
        UInt64 timeout = 4 * m_rttUs > 1000000 ? 4 * m_rttUs : 1000000;
        return m_progressTime + timeout;
    }
    return m_running ? m_startTime : DRN::DRN_TIME_NEVER;
}

/*-------------------------------------------------------------------------*/

UInt64
CSimulatedCubicFlow::GetCongestionWindow( void ) const
{GUCEF_TRACE;

    return m_window >> 16;
}

/*-------------------------------------------------------------------------*/

UInt64
CSimulatedCubicFlow::GetBytesInFlight( void ) const
{GUCEF_TRACE;

    return m_bytesInFlight;
}

/*-------------------------------------------------------------------------*/

UInt64
CSimulatedCubicFlow::GetBytesAcknowledged( void ) const
{GUCEF_TRACE;

    return m_bytesAcked;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedCubicFlow::GetCongestionEvents( void ) const
{GUCEF_TRACE;

    return m_cuts;
}

/*-------------------------------------------------------------------------*/

UInt64
CSimulatedCubicFlow::GetLastCutWindow( void ) const
{GUCEF_TRACE;

    return m_lastCutWindow;
}

/*-------------------------------------------------------------------------*/

UInt64
CSimulatedCubicFlow::GetLastCutTime( void ) const
{GUCEF_TRACE;

    return m_lastCutTime;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedCubicFlow::GetTimeouts( void ) const
{GUCEF_TRACE;

    return m_timeouts;
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
