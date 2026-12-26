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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#include "TestDRNSimulatedBottleneck.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

CSimulatedBottleneck::CFlowStats::CFlowStats( void )
    : packetsSent( 0 )
    , bytesSent( 0 )
    , packetsLost( 0 )
    , packetsFiltered( 0 )
    , packetsDropped( 0 )
    , packetsReceived( 0 )
    , bytesReceived( 0 )
    , packetsInterrupted( 0 )
    , packetsDroppedOwnLine( 0 )
    , packetsDuplicated( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSimulatedBottleneck::CAccessLine::CAccessLine( void )
    : bytesPerSecond( 0 )
    , lineFreeNs( 0 )
    , delayUs( 0 )
    , queueBytes( 0 )
    , used( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSimulatedBottleneck::CChange::CChange( void )
    : atTime( 0 )
    , durationUs( 0 )
    , bytesPerSecond( 0 )
    , delayUs( 0 )
    , queueBytes( 0 )
    , lossRate( 0 )
    , holds( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSimulatedBottleneck::CSimulatedBottleneck( void )
    : m_bytesPerSecond( 0 )
    , m_delayUs( 0 )
    , m_queueBytes( 0 )
    , m_lossRate( 0 )
    , m_random()
    , m_filters()
    , m_approaching()
    , m_onTheirWay()
    , m_free()
    , m_received( GUCEF_NULL )
    , m_lineFreeNs( 0 )
    , m_maxQueueDelayUs( 0 )
    , m_stats()
    , m_accessLines()
    , m_changes()
    , m_nextChange( 0 )
    , m_downUntil( 0 )
    , m_holdUntilNs( 0 )
    , m_lastOrderedArrival( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSimulatedBottleneck::~CSimulatedBottleneck()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_approaching.GetCount(); ++i )
        GUCEF_DELETE m_approaching.Get( i );
    for ( UInt32 i=0; i<m_onTheirWay.GetCount(); ++i )
        GUCEF_DELETE m_onTheirWay.Get( i );
    for ( size_t i=0; i<m_free.size(); ++i )
        GUCEF_DELETE m_free[ i ];
    GUCEF_DELETE m_received;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBottleneck::Configure( UInt64 bytesPerSecond, UInt32 delayUs, UInt32 queueBytes, Float64 lossRate )
{GUCEF_TRACE;

    m_bytesPerSecond = bytesPerSecond;
    m_delayUs = delayUs;
    m_queueBytes = queueBytes;
    m_lossRate = lossRate;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBottleneck::SetSeed( UInt32 seed )
{GUCEF_TRACE;

    m_random.Seed( seed );
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBottleneck::AddFilter( CSimulatedPacketFilter& filter )
{GUCEF_TRACE;

    m_filters.push_back( &filter );
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBottleneck::SetAccessLine( UInt32 flow, UInt64 bytesPerSecond, UInt32 delayUs, UInt32 queueBytes )
{GUCEF_TRACE;

    if ( flow >= m_accessLines.size() )
        m_accessLines.resize( flow + 1 );
    CAccessLine& line = m_accessLines[ flow ];
    line.bytesPerSecond = bytesPerSecond;
    line.delayUs = delayUs;
    line.queueBytes = queueBytes;
    line.used = true;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBottleneck::AddChange( UInt64 atTime, UInt64 bytesPerSecond, UInt32 delayUs, UInt32 queueBytes, Float64 lossRate )
{GUCEF_TRACE;

    CChange change;
    change.atTime = atTime;
    change.bytesPerSecond = bytesPerSecond;
    change.delayUs = delayUs;
    change.queueBytes = queueBytes;
    change.lossRate = lossRate;
    m_changes.push_back( change );
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBottleneck::AddInterruption( UInt64 atTime, UInt64 durationUs, bool holds )
{GUCEF_TRACE;

    if ( 0 == durationUs )
        return;
    CChange change;
    change.atTime = atTime;
    change.durationUs = durationUs;
    change.holds = holds;
    m_changes.push_back( change );
}

/*-------------------------------------------------------------------------*/

CSimulatedPacket*
CSimulatedBottleneck::GetFreePacket( void )
{GUCEF_TRACE;

    if ( m_free.empty() )
        return GUCEF_NEW CSimulatedPacket();
    CSimulatedPacket* packet = m_free.back();
    m_free.pop_back();
    return packet;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBottleneck::Retime( UInt64 fromNs, UInt64 oldRate, UInt64 newRate, UInt64 shiftNs )
{GUCEF_TRACE;

    UInt64 lastOrdered = 0;
    for ( UInt32 i=0; i<m_onTheirWay.GetCount(); ++i )
    {
        CSimulatedPacket* packet = m_onTheirWay.Get( i );
        if ( packet->lineEndNs > fromNs )
        {
            UInt64 lineEnd = 0 != shiftNs ? packet->lineEndNs + shiftNs :
                             0 == newRate ? fromNs : fromNs + ( packet->lineEndNs - fromNs ) * oldRate / newRate;
            packet->arrivalTime = packet->arrivalTime - ( packet->lineEndNs + 999 ) / 1000 + ( lineEnd + 999 ) / 1000;
            packet->lineEndNs = lineEnd;
        }
        if ( packet->keepsOrder )
        {
            if ( packet->arrivalTime < lastOrdered )
                packet->arrivalTime = lastOrdered;
            lastOrdered = packet->arrivalTime;
        }
    }
    m_onTheirWay.Sort();
    m_lastOrderedArrival = lastOrdered;
    if ( m_lineFreeNs > fromNs )
        m_lineFreeNs = 0 != shiftNs ? m_lineFreeNs + shiftNs :
                       0 == newRate ? fromNs : fromNs + ( m_lineFreeNs - fromNs ) * oldRate / newRate;
    else
    if ( 0 != shiftNs )
        m_lineFreeNs = fromNs + shiftNs;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBottleneck::Apply( const CChange& change )
{GUCEF_TRACE;

    UInt64 atNs = change.atTime * 1000;
    if ( 0 == change.durationUs )
    {
        // what a held line has waited is not sent at any rate
        if ( change.bytesPerSecond != m_bytesPerSecond && 0 != m_bytesPerSecond )
            Retime( m_holdUntilNs > atNs ? m_holdUntilNs : atNs, m_bytesPerSecond, change.bytesPerSecond, 0 );
        Configure( change.bytesPerSecond, change.delayUs, change.queueBytes, change.lossRate );
    }
    else
    if ( change.holds )
    {
        Retime( atNs, 1, 1, change.durationUs * 1000 );
        m_holdUntilNs = atNs + change.durationUs * 1000;
    }
    else
        m_downUntil = change.atTime + change.durationUs;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBottleneck::Advance( UInt64 now )
{GUCEF_TRACE;

    for (;;)
    {
        UInt64 changeTime = m_nextChange < m_changes.size() ? m_changes[ m_nextChange ].atTime : DRN::DRN_TIME_NEVER;
        CSimulatedPacket* packet = m_approaching.GetFront();
        UInt64 packetTime = GUCEF_NULL != packet ? packet->arrivalTime : DRN::DRN_TIME_NEVER;
        if ( changeTime <= packetTime && changeTime <= now )
        {
            Apply( m_changes[ m_nextChange ] );
            ++m_nextChange;
        }
        else
        if ( GUCEF_NULL != packet && packetTime <= now )
        {
            m_approaching.PopFront();
            EnterLine( packetTime, packet );
        }
        else
            return;
    }
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBottleneck::Send( UInt64 now, UInt32 flow, const void* data, UInt32 size, UInt8 packetKind, UInt64 from, UInt64 to )
{GUCEF_TRACE;

    Advance( now );
    if ( flow >= m_stats.size() )
        m_stats.resize( flow + 1 );
    CFlowStats& stats = m_stats[ flow ];
    ++stats.packetsSent;
    stats.bytesSent += size;

    CSimulatedPacket* packet = GetFreePacket();
    packet->flow = flow;
    packet->from = from;
    packet->to = to;
    packet->packetKind = packetKind;
    packet->sendTime = now;
    packet->extraDelayUs = 0;
    packet->keepsOrder = false;
    packet->copies = 0;
    packet->copyDelayUs = 0;
    packet->data.SetDataSize( 0 );
    packet->data.CopyFrom( size, data );
    for ( size_t i=0; i<m_filters.size(); ++i )
    {
        if ( !m_filters[ i ]->OnPacket( now, *packet ) )
        {
            ++stats.packetsFiltered;
            m_free.push_back( packet );
            return;
        }
    }

    if ( flow >= m_accessLines.size() || !m_accessLines[ flow ].used )
    {
        EnterLine( now, packet );
        return;
    }
    CAccessLine& line = m_accessLines[ flow ];
    UInt64 nowNs = now * 1000;
    UInt64 startNs = line.lineFreeNs > nowNs ? line.lineFreeNs : nowNs;
    if ( 0 != line.bytesPerSecond )
    {
        if ( 0 != line.queueBytes && (Float64) ( startNs - nowNs ) * (Float64) line.bytesPerSecond / 1e9 + size > line.queueBytes )
        {
            ++stats.packetsDropped;
            ++stats.packetsDroppedOwnLine;
            m_free.push_back( packet );
            return;
        }
        line.lineFreeNs = startNs + (UInt64) packet->GetSize() * 1000000000 / line.bytesPerSecond;
    }
    else
        line.lineFreeNs = startNs;
    packet->arrivalTime = ( line.lineFreeNs + 999 ) / 1000 + line.delayUs;
    m_approaching.Insert( packet );
    Advance( now );
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBottleneck::EnterLine( UInt64 now, CSimulatedPacket* packet )
{GUCEF_TRACE;

    CFlowStats& stats = m_stats[ packet->flow ];
    // the number is drawn always, so that a change of the rate does not move the later ones
    bool lost = m_random.GetFraction() < m_lossRate;
    if ( now < m_downUntil )
    {
        ++stats.packetsInterrupted;
        m_free.push_back( packet );
        return;
    }
    if ( lost )
    {
        ++stats.packetsLost;
        m_free.push_back( packet );
        return;
    }

    UInt64 nowNs = now * 1000;
    UInt64 startNs = m_lineFreeNs > nowNs ? m_lineFreeNs : nowNs;
    if ( 0 != m_bytesPerSecond )
    {
        UInt64 heldNs = m_holdUntilNs > nowNs ? m_holdUntilNs - nowNs : 0;
        if ( 0 != m_queueBytes && (Float64) ( startNs - nowNs - heldNs ) * (Float64) m_bytesPerSecond / 1e9 + packet->GetSize() > m_queueBytes )
        {
            ++stats.packetsDropped;
            m_free.push_back( packet );
            return;
        }
        m_lineFreeNs = startNs + (UInt64) packet->GetSize() * 1000000000 / m_bytesPerSecond;
    }
    else
        m_lineFreeNs = startNs;
    UInt32 waitUs = (UInt32) ( ( startNs - nowNs ) / 1000 );
    if ( waitUs > m_maxQueueDelayUs )
        m_maxQueueDelayUs = waitUs;
    packet->lineEndNs = m_lineFreeNs;
    packet->arrivalTime = ( m_lineFreeNs + 999 ) / 1000 + m_delayUs + packet->extraDelayUs;
    if ( packet->keepsOrder )
    {
        if ( packet->arrivalTime < m_lastOrderedArrival )
            packet->arrivalTime = m_lastOrderedArrival;
        m_lastOrderedArrival = packet->arrivalTime;
    }
    m_onTheirWay.Insert( packet );

    for ( UInt32 i=1; i<=packet->copies; ++i )
    {
        CSimulatedPacket* copy = GetFreePacket();
        copy->flow = packet->flow;
        copy->from = packet->from;
        copy->to = packet->to;
        copy->packetKind = packet->packetKind;
        copy->sendTime = packet->sendTime;
        copy->extraDelayUs = packet->extraDelayUs;
        copy->keepsOrder = false;
        copy->copies = 0;
        copy->copyDelayUs = 0;
        copy->lineEndNs = packet->lineEndNs;
        copy->arrivalTime = packet->arrivalTime + (UInt64) i * packet->copyDelayUs;
        copy->data.SetDataSize( 0 );
        copy->data.CopyFrom( packet->GetSize(), packet->GetData() );
        ++stats.packetsDuplicated;
        m_onTheirWay.Insert( copy );
    }
}

/*-------------------------------------------------------------------------*/

const CSimulatedPacket*
CSimulatedBottleneck::Receive( UInt64 now )
{GUCEF_TRACE;

    Advance( now );
    if ( GUCEF_NULL != m_received )
    {
        m_free.push_back( m_received );
        m_received = GUCEF_NULL;
    }
    for (;;)
    {
        CSimulatedPacket* packet = m_onTheirWay.GetFront();
        if ( GUCEF_NULL == packet || packet->arrivalTime > now )
            return GUCEF_NULL;
        m_onTheirWay.PopFront();
        CFlowStats& stats = m_stats[ packet->flow ];
        size_t i = 0;
        while ( i < m_filters.size() && m_filters[ i ]->OnDelivery( packet->arrivalTime, *packet ) )
            ++i;
        if ( i < m_filters.size() )
        {
            ++stats.packetsFiltered;
            m_free.push_back( packet );
            continue;
        }
        ++stats.packetsReceived;
        stats.bytesReceived += packet->GetSize();
        m_received = packet;
        return m_received;
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CSimulatedBottleneck::GetNextTime( void ) const
{GUCEF_TRACE;

    const CSimulatedPacket* arriving = m_onTheirWay.GetFront();
    const CSimulatedPacket* approaching = m_approaching.GetFront();
    UInt64 next = GUCEF_NULL != arriving ? arriving->arrivalTime : DRN::DRN_TIME_NEVER;
    if ( GUCEF_NULL != approaching && approaching->arrivalTime < next )
        next = approaching->arrivalTime;
    return next;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedBottleneck::GetQueueDelay( UInt64 now ) const
{GUCEF_TRACE;

    return m_lineFreeNs > now * 1000 ? (UInt32) ( ( m_lineFreeNs - now * 1000 ) / 1000 ) : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedBottleneck::TakeMaxQueueDelay( void )
{GUCEF_TRACE;

    UInt32 delay = m_maxQueueDelayUs;
    m_maxQueueDelayUs = 0;
    return delay;
}

/*-------------------------------------------------------------------------*/

const CSimulatedBottleneck::CFlowStats&
CSimulatedBottleneck::GetStats( UInt32 flow )
{GUCEF_TRACE;

    if ( flow >= m_stats.size() )
        m_stats.resize( flow + 1 );
    return m_stats[ flow ];
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
