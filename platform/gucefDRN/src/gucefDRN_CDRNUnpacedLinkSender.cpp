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

#include <new>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CIDRNLINKRECEIVER_H
#include "gucefDRN_CIDRNLinkReceiver.h"
#define GUCEF_DRN_CIDRNLINKRECEIVER_H
#endif /* GUCEF_DRN_CIDRNLINKRECEIVER_H ? */

#ifndef GUCEF_DRN_CDRNPACKETCODEC_H
#include "gucefDRN_CDRNPacketCodec.h"
#define GUCEF_DRN_CDRNPACKETCODEC_H
#endif /* GUCEF_DRN_CDRNPACKETCODEC_H ? */

#include "gucefDRN_CDRNUnpacedLinkSender.h"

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

/** Upper bound of the size of the FRAGMENT header in front of the bytes of a fragment */
static const UInt32 FragmentHeaderMaxSize = 5 + 5 + 5 + 5 + 5 + 1 + 5;

static const UInt32 InitialSentRingSize = 256;

/** Room for the windows of both reliable lanes in a packet per message, and as much for what goes between and again */
static const UInt32 MaxSentRingSize = 4 * DRN_RELIABLE_LANE_WINDOW;
static const UInt32 InitialPendingRingSize = 256;

/** The time before a message is repeated as long as the round trip time was not measured */
static const UInt64 InitialRetransmitTimeoutUs = 200000;

/** That time doubles up to this while nothing is acknowledged */
static const UInt64 MaxRetransmitTimeoutUs = 2000000;

/** What the messages in one packet of a stream may take, so that the channel takes the packet with its header and protection */
static const UInt32 MaxStreamBodySize = DRN_MAX_STREAM_PACKET_SIZE - DRN_MAX_PACKET_HEADER_SIZE - DRN_PACKET_PROTECTION_OVERHEAD;

/** A packet counts as lost this much after the round trip time, when a later one is acknowledged */
static const UInt64 LossDelayMarginUs = 2000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNUnpacedLinkSender::CPendingMessage::CPendingMessage( void )
    : id( 0 )
    , inUse( false )
    , acked( false )
    , needsSend( false )
    , lastSendTime( 0 )
    , sendCount( 0 )
    , packetKind( DRN_PACKETKIND_AEAD )
    , lane( 0 )
    , laneSequence( 0 )
    , encoded()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNUnpacedLinkSender::CSentPacket::CSentPacket( void )
    : sequence( 0 )
    , valid( false )
    , acked( false )
    , lossHandled( false )
    , sendTime( 0 )
    , pendingIds()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNUnpacedLinkSender::CUnreliableQueue::CUnreliableQueue( void )
    : queue()
    , sizes()
    , readIndex( 0 )
    , readOffset( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNUnpacedLinkSender::CUnreliableQueue::HasMessages( void ) const
{GUCEF_TRACE;
    return readIndex < sizes.size();
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::CUnreliableQueue::Clear( void )
{GUCEF_TRACE;
    queue.SetDataSize( 0 );
    sizes.clear();
    readIndex = 0;
    readOffset = 0;
}

/*-------------------------------------------------------------------------*/

CDRNUnpacedLinkSender::CDRNUnpacedLinkSender( void )
    : CIDRNLinkSender()
    , m_receiver( GUCEF_NULL )
    , m_meter( GUCEF_NULL )
    , m_linkEpoch( 0 )
    , m_transportIsReliable( true )
    , m_isOperational( false )
    , m_maxPacketSize( 0 )
    , m_minRetransmitTimeoutUs( 0 )
    , m_nextSequence( 1 )
    , m_lastSequence( 0 )
    , m_nextFragmentGroup( 1 )
    , m_streamQueue()
    , m_streamQueueEnd( DRN_MAX_PACKET_HEADER_SIZE )
    , m_streamBodyStart( DRN_MAX_PACKET_HEADER_SIZE )
    , m_streamRuns()
    , m_streamRunsHead( 0 )
    , m_needsSendMacCount( 0 )
    , m_nextPlainSequence( 1 )
    , m_pending()
    , m_pendingHead( 0 )
    , m_pendingNext( 0 )
    , m_releaseNext( 0 )
    , m_pendingBytes( 0 )
    , m_needsSendCount( 0 )
    , m_timeoutCount( 0 )
    , m_sent()
    , m_packetIds()
    , m_datagram()
    , m_scratch()
    , m_stats()
{GUCEF_TRACE;

    m_nextLaneSequence[ 0 ] = 0;
    m_nextLaneSequence[ 1 ] = 0;
    m_laneFloorId[ 0 ] = 0;
    m_laneFloorId[ 1 ] = 0;
}

/*-------------------------------------------------------------------------*/

CDRNUnpacedLinkSender::~CDRNUnpacedLinkSender()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNUnpacedLinkSender::Reset( UInt64 /* now */, UInt64 linkEpoch, const CDRNLinkPlan& plan, CIDRNLinkReceiver& receiver, const CIDRNLatencyMeter& meter )
{GUCEF_TRACE;

    m_receiver = &receiver;
    m_meter = &meter;
    m_linkEpoch = linkEpoch;
    m_transportIsReliable = plan.m_transportIsReliable;
    m_isOperational = false;
    m_maxPacketSize = plan.m_maxPacketSize;
    m_nextSequence = 0 != plan.m_firstSequence ? plan.m_firstSequence : 1;
    m_lastSequence = 0;
    m_nextLaneSequence[ 0 ] = 0;
    m_nextLaneSequence[ 1 ] = 0;
    m_nextFragmentGroup = 1;

    m_streamQueue.SetDataSize( 0 );
    m_streamQueueEnd = DRN_MAX_PACKET_HEADER_SIZE;
    m_streamBodyStart = DRN_MAX_PACKET_HEADER_SIZE;
    m_streamRuns.clear();
    m_streamRunsHead = 0;
    for ( UInt32 k=0; k<DRN_PACKETKIND_COUNT; ++k )
        m_unreliable[ k ].Clear();
    m_needsSendMacCount = 0;
    m_nextPlainSequence = 1;

    m_pending.clear();
    if ( !m_transportIsReliable )
        m_pending.resize( InitialPendingRingSize );
    m_pendingHead = 0;
    m_pendingNext = 0;
    m_releaseNext = 0;
    m_laneFloorId[ 0 ] = 0;
    m_laneFloorId[ 1 ] = 0;
    m_pendingBytes = 0;
    m_needsSendCount = 0;
    m_timeoutCount = 0;

    m_sent.clear();
    m_sent.resize( InitialSentRingSize );
    m_packetIds.clear();
    m_stats.Clear();
    ApplyPlan( plan );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::ApplyPlan( const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_minRetransmitTimeoutUs = plan.m_minRetransmitTimeoutUs;
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::SetOperational( bool isOperational )
{GUCEF_TRACE;

    m_isOperational = isOperational;
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::SetPathBudget( CDRNPathBudget* /* budget */, UInt32 /* connection */ )
{GUCEF_TRACE;

    // nothing limits the rate
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::SetMaxSendRate( UInt64 /* maxBytesPerSecond */ )
{GUCEF_TRACE;

    // nothing limits the rate
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::OnTransportQueue( UInt64 /* now */, UInt32 /* queuedBytes */ )
{GUCEF_TRACE;

    // nothing limits the rate
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUnpacedLinkSender::GetBodyBudget( void ) const
{GUCEF_TRACE;
    if ( m_maxPacketSize <= DRN_MAX_PACKET_HEADER_SIZE + DRN_MAX_MESSAGE_HEADER_SIZE + FragmentHeaderMaxSize + 16 )
        return 512;
    return m_maxPacketSize - DRN_MAX_PACKET_HEADER_SIZE;
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::EncodeMessage( CDRNWireWriter& writer   ,
                                       UInt8 lane               ,
                                       UInt8 msgClass           ,
                                       UInt32 opcode            ,
                                       UInt32 laneSequence      ,
                                       const void* part1        ,
                                       UInt32 size1             ,
                                       const void* part2        ,
                                       UInt32 size2             )
{GUCEF_TRACE;
    writer.WriteUInt8( msgClass );
    writer.WriteVarUInt32( opcode );
    writer.WriteUInt8( lane );
    if ( DRNIsReliableLane( lane ) )
        writer.WriteVarUInt32( laneSequence );
    writer.WriteVarUInt32( size1 + size2 );
    if ( size1 > 0 )
        writer.WriteBytes( part1, size1 );
    if ( size2 > 0 )
        writer.WriteBytes( part2, size2 );
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::GrowPending( void )
{GUCEF_TRACE;

    UInt32 oldSize = (UInt32) m_pending.size();
    UInt32 newSize = oldSize > 0 ? oldSize * 2 : InitialPendingRingSize;
    TPendingVector grown( newSize );
    for ( UInt32 id = m_pendingHead; id != m_pendingNext; ++id )
    {
        CPendingMessage& from = m_pending[ id & ( oldSize - 1 ) ];
        CPendingMessage& to = grown[ id & ( newSize - 1 ) ];
        to.id = from.id;
        to.inUse = from.inUse;
        to.acked = from.acked;
        to.needsSend = from.needsSend;
        to.lastSendTime = from.lastSendTime;
        to.sendCount = from.sendCount;
        to.packetKind = from.packetKind;
        to.lane = from.lane;
        to.laneSequence = from.laneSequence;
        to.encoded.Swap( from.encoded );
    }
    m_pending.swap( grown );
}

/*-------------------------------------------------------------------------*/

bool
CDRNUnpacedLinkSender::IsAwaitingAck( const CSentPacket& record ) const
{GUCEF_TRACE;
    if ( !record.valid || record.acked || record.lossHandled )
        return false;
    for ( UInt32 i=0; i<record.pendingIds.size(); ++i )
    {
        UInt32 id = record.pendingIds[ i ];
        if ( (UInt32) ( id - m_pendingHead ) < (UInt32) ( m_pendingNext - m_pendingHead ) && !m_pending[ id & ( m_pending.size() - 1 ) ].acked )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::GrowSent( void )
{GUCEF_TRACE;

    UInt32 oldSize = (UInt32) m_sent.size();
    TSentVector grown( oldSize * 2 );
    for ( UInt32 i=0; i<oldSize; ++i )
    {
        CSentPacket& from = m_sent[ i ];
        if ( !from.valid )
            continue;
        CSentPacket& to = grown[ from.sequence & ( oldSize * 2 - 1 ) ];
        to.sequence = from.sequence;
        to.valid = true;
        to.acked = from.acked;
        to.lossHandled = from.lossHandled;
        to.sendTime = from.sendTime;
        to.pendingIds.swap( from.pendingIds );
    }
    m_sent.swap( grown );
}

/*-------------------------------------------------------------------------*/

CDRNUnpacedLinkSender::CPendingMessage&
CDRNUnpacedLinkSender::AddPending( UInt8 packetKind, UInt8 lane, UInt32 laneSequence )
{GUCEF_TRACE;
    if ( m_pendingNext - m_pendingHead >= (UInt32) m_pending.size() )
        GrowPending();

    // it waits for its lane window, ReleaseWithinLaneWindows() makes it due
    UInt32 id = m_pendingNext++;
    CPendingMessage& entry = m_pending[ id & ( m_pending.size() - 1 ) ];
    entry.id = id;
    entry.inUse = true;
    entry.acked = false;
    entry.needsSend = false;
    entry.lastSendTime = 0;
    entry.sendCount = 0;
    entry.packetKind = packetKind;
    entry.lane = lane;
    entry.laneSequence = laneSequence;
    entry.encoded.SetDataSize( 0 );
    return entry;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUnpacedLinkSender::GetLaneFloor( UInt8 lane )
{GUCEF_TRACE;

    // the lane sequence of the oldest message of the lane that is not acknowledged, the next lane sequence when there
    // is none. The search goes on from where it ended before: a message once acknowledged stays so, so it visits
    // every message once
    UInt32 mask = (UInt32) m_pending.size() - 1;
    UInt32 id = m_laneFloorId[ lane ];
    if ( (UInt32) ( id - m_pendingHead ) > (UInt32) ( m_pendingNext - m_pendingHead ) )
        id = m_pendingHead;
    while ( id != m_pendingNext )
    {
        const CPendingMessage& entry = m_pending[ id & mask ];
        if ( !entry.acked && entry.lane == lane )
            break;
        ++id;
    }
    m_laneFloorId[ lane ] = id;
    return id != m_pendingNext ? m_pending[ id & mask ].laneSequence : m_nextLaneSequence[ lane ];
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::ReleaseWithinLaneWindows( void )
{GUCEF_TRACE;

    // a message may go out once its lane sequence is within the window of its lane from the oldest message of the lane
    // not acknowledged: the receiver takes every lane sequence of that window, so nothing it acknowledges is dropped.
    // In the order of the queue: a message of one lane that waits holds back the later ones of the other lane, the
    // oldest one of every lane is always due, so the window always moves on
    UInt32 mask = (UInt32) m_pending.size() - 1;
    while ( m_releaseNext != m_pendingNext )
    {
        CPendingMessage& entry = m_pending[ m_releaseNext & mask ];
        if ( (UInt32) ( entry.laneSequence - GetLaneFloor( entry.lane ) ) >= DRN_RELIABLE_LANE_WINDOW )
            break;
        entry.needsSend = true;
        ++m_needsSendCount;
        if ( DRN_PACKETKIND_MAC == entry.packetKind )
            ++m_needsSendMacCount;
        ++m_releaseNext;
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  Room for so many messages more, each of them encoded in this size, before any of them has a number
 *  @throw std::bad_alloc without memory: nothing was added
 */
void
CDRNUnpacedLinkSender::MakePendingRoom( UInt32 count, UInt32 encodedSize )
{GUCEF_TRACE;

    while ( m_pendingNext - m_pendingHead + count > (UInt32) m_pending.size() )
        GrowPending();
    for ( UInt32 i=0; i<count; ++i )
        MakeRoom( m_pending[ ( m_pendingNext + i ) & ( m_pending.size() - 1 ) ].encoded, encodedSize );
}

/*-------------------------------------------------------------------------*/

/** @throw std::bad_alloc without memory: no number of the lane is taken, and nothing is queued */
void
CDRNUnpacedLinkSender::QueueReliableDatagram( const CDRNOutgoingMessage& message, UInt8 packetKind )
{GUCEF_TRACE;
    UInt8 lane = message.m_lane;
    UInt8 msgClass = message.m_msgClass;
    UInt32 opcode = message.m_opcode;
    const void* part1 = message.m_part1;
    const void* part2 = message.m_part2;
    UInt32 size1 = message.m_size1;
    UInt32 size2 = message.m_size2;
    UInt32 budget = GetBodyBudget();
    UInt32 payloadSize = size1 + size2;
    UInt32 encodedSize = CDRNPacketCodec::GetMessageSize( opcode, lane, m_nextLaneSequence[ lane ], payloadSize );
    if ( encodedSize <= budget )
    {
        MakePendingRoom( 1, encodedSize );
        CPendingMessage& entry = AddPending( packetKind, lane, m_nextLaneSequence[ lane ] );
        CDRNWireWriter writer( entry.encoded );
        EncodeMessage( writer, lane, msgClass, opcode, m_nextLaneSequence[ lane ]++, part1, size1, part2, size2 );
        m_pendingBytes += entry.encoded.GetDataSize();
        ReleaseWithinLaneWindows();
        return;
    }

    // too large for a datagram: FRAGMENT messages on the same lane, joined on arrival
    const UInt8* payload = static_cast< const UInt8* >( part1 );
    if ( size2 > 0 )
    {
        MakeRoom( m_scratch, payloadSize );
        m_scratch.SetDataSize( 0 );
        CDRNWireWriter scratchWriter( m_scratch );
        scratchWriter.WriteBytes( part1, size1 );
        scratchWriter.WriteBytes( part2, size2 );
        payload = static_cast< const UInt8* >( m_scratch.GetConstBufferPtr() );
    }

    UInt32 chunkSize = budget - DRN_MAX_MESSAGE_HEADER_SIZE - FragmentHeaderMaxSize;
    UInt32 count = ( payloadSize + chunkSize - 1 ) / chunkSize;
    MakePendingRoom( count, chunkSize < payloadSize ? budget : encodedSize );
    UInt32 group = m_nextFragmentGroup++;
    UInt8 header[ FragmentHeaderMaxSize + 8 ];
    for ( UInt32 i=0; i<count; ++i )
    {
        UInt32 offset = i * chunkSize;
        UInt32 bytes = payloadSize - offset < chunkSize ? payloadSize - offset : chunkSize;

        UInt32 headerSize = 0;
        headerSize += CDRNWireWriter::EncodeVarUInt64( group, header + headerSize );
        headerSize += CDRNWireWriter::EncodeVarUInt64( i, header + headerSize );
        headerSize += CDRNWireWriter::EncodeVarUInt64( count, header + headerSize );
        headerSize += CDRNWireWriter::EncodeVarUInt64( payloadSize, header + headerSize );
        headerSize += CDRNWireWriter::EncodeVarUInt64( offset, header + headerSize );
        header[ headerSize++ ] = msgClass;
        headerSize += CDRNWireWriter::EncodeVarUInt64( opcode, header + headerSize );

        CPendingMessage& entry = AddPending( packetKind, lane, m_nextLaneSequence[ lane ] );
        CDRNWireWriter writer( entry.encoded );
        EncodeMessage( writer, lane, DRN_MSGCLASS_LINK, DRN_LINK_FRAGMENT, m_nextLaneSequence[ lane ]++, header, headerSize, payload + offset, bytes );
        m_pendingBytes += entry.encoded.GetDataSize();
    }
    ++m_stats.m_fragmentedMessages;
    ReleaseWithinLaneWindows();
}

/*-------------------------------------------------------------------------*/

bool
CDRNUnpacedLinkSender::FitsInQueue( UInt32 queueSize, UInt64 payloadSize )
{GUCEF_TRACE;

    return (UInt64) queueSize + payloadSize + DRN_MAX_MESSAGE_HEADER_SIZE <= MaxQueueSize;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUnpacedLinkSender::QueueMessage( const CDRNOutgoingMessage& message )
{GUCEF_TRACE;

    const UInt64 sentBefore = m_stats.m_messagesSent;
    try
    {
        return AcceptMessage( message );
    }
    catch( const std::bad_alloc& )
    {
        m_stats.m_messagesSent = sentBefore;
        return false;       // a line in the log takes memory as well
    }
}

/*-------------------------------------------------------------------------*/

/** @throw std::bad_alloc without memory: the message is not accepted, and the ones before it are as they were */
bool
CDRNUnpacedLinkSender::AcceptMessage( const CDRNOutgoingMessage& message )
{GUCEF_TRACE;
    UInt8 lane = message.m_lane;
    UInt8 packetKind = message.m_packetKind;
    if ( lane >= DRN_LANE_COUNT )
        return false;

    // what no receiver takes is not accepted: it would never arrive
    UInt64 payloadSize = (UInt64) message.m_size1 + message.m_size2;
    if ( payloadSize > CDRNLinkReliability::MaxMessageSize || ( m_transportIsReliable && payloadSize > GetMaxUnfragmentedPayload() ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUnpacedLinkSender: Refused a message of " << payloadSize << " bytes on lane " << (UInt32) lane << ", the most is " << GetMaxPayload( lane ) );
        return false;
    }
    if ( m_transportIsReliable && !FitsInQueue( m_streamQueueEnd, payloadSize ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUnpacedLinkSender: Refused a message of " << payloadSize << " bytes: " << GetKeptBytes() << " bytes wait already" );
        return false;
    }
    ++m_stats.m_messagesSent;

    // PLAIN carries lane 3 only: anything else of a public item goes in MAC packets
    if ( DRN_PACKETKIND_PLAIN == packetKind && DRN_LANE_UNRELIABLE != lane )
        packetKind = DRN_PACKETKIND_MAC;
    if ( packetKind >= DRN_PACKETKIND_COUNT )
        packetKind = DRN_PACKETKIND_AEAD;

    if ( m_transportIsReliable )
    {
        MakeRoom( m_streamQueue, m_streamQueueEnd + CDRNPacketCodec::GetMessageSize( message.m_opcode, lane, GUCEF_UINT32MAX, (UInt32) payloadSize ) );
        if ( m_streamRuns.capacity() < m_streamRuns.size() + 2 )
            m_streamRuns.reserve( 2 * m_streamRuns.size() + 8 );
        if ( m_streamQueue.GetDataSize() < m_streamQueueEnd )
            m_streamQueue.SetDataSize( m_streamQueueEnd );
        UInt32 before = m_streamQueueEnd;
        CDRNWireWriter writer( m_streamQueue, m_streamQueueEnd );
        UInt32 laneSequence = DRNIsReliableLane( lane ) ? m_nextLaneSequence[ lane ]++ : 0;
        EncodeMessage( writer, lane, message.m_msgClass, message.m_opcode, laneSequence, message.m_part1, message.m_size1, message.m_part2, message.m_size2 );
        m_streamQueueEnd = writer.GetOffset();

        // runs of equal kind are only kept while something else than AEAD or more than a packet holds is queued: one
        // packet per run, in order
        UInt32 runStart = m_streamRunsHead + 1 < m_streamRuns.size() ? m_streamRuns[ m_streamRuns.size() - 2 ].end : m_streamBodyStart;
        bool isPacketFull = m_streamQueueEnd - runStart > MaxStreamBodySize;
        if ( DRN_PACKETKIND_AEAD != packetKind || isPacketFull || m_streamRunsHead < m_streamRuns.size() )
        {
            if ( m_streamRunsHead >= m_streamRuns.size() && before > m_streamBodyStart )
            {
                CStreamRun aeadRun;
                aeadRun.end = before;
                aeadRun.packetKind = DRN_PACKETKIND_AEAD;
                m_streamRuns.push_back( aeadRun );
            }
            if ( m_streamRunsHead < m_streamRuns.size() && m_streamRuns.back().packetKind == packetKind && !isPacketFull )
            {
                m_streamRuns.back().end = m_streamQueueEnd;
            }
            else
            {
                CStreamRun run;
                run.end = m_streamQueueEnd;
                run.packetKind = packetKind;
                m_streamRuns.push_back( run );
            }
        }
        return true;
    }

    if ( DRNIsReliableLane( lane ) )
    {
        QueueReliableDatagram( message, packetKind );
        return true;
    }

    // unreliable lanes on a datagram channel: never fragmented, the sender keeps them within the budget
    UInt32 encodedSize = CDRNPacketCodec::GetMessageSize( message.m_opcode, lane, 0, message.m_size1 + message.m_size2 );
    if ( encodedSize > GetBodyBudget() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUnpacedLinkSender: An unreliable message of " << ( message.m_size1 + message.m_size2 ) << " bytes does not fit in a datagram of " << m_maxPacketSize << " bytes" );
        --m_stats.m_messagesSent;
        return false;
    }
    CUnreliableQueue& unreliable = m_unreliable[ packetKind ];
    if ( !FitsInQueue( unreliable.queue.GetDataSize(), payloadSize ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNUnpacedLinkSender: Refused an unreliable message of " << payloadSize << " bytes: " << unreliable.queue.GetDataSize() << " bytes wait already" );
        --m_stats.m_messagesSent;
        return false;
    }
    MakeRoom( unreliable.queue, unreliable.queue.GetDataSize() + encodedSize );
    if ( unreliable.sizes.size() == unreliable.sizes.capacity() )
        unreliable.sizes.reserve( 2 * unreliable.sizes.size() + 8 );
    CDRNWireWriter writer( unreliable.queue, unreliable.queue.GetDataSize() );
    EncodeMessage( writer, lane, message.m_msgClass, message.m_opcode, 0, message.m_part1, message.m_size1, message.m_part2, message.m_size2 );
    unreliable.sizes.push_back( encodedSize );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUnpacedLinkSender::GetMaxPayload( UInt8 lane ) const
{GUCEF_TRACE;

    // on a datagram channel only the reliable lanes have fragments
    if ( !m_transportIsReliable && DRNIsReliableLane( lane ) )
        return CDRNLinkReliability::MaxMessageSize;
    return GetMaxUnfragmentedPayload();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUnpacedLinkSender::GetMaxUnfragmentedPayload( void ) const
{GUCEF_TRACE;
    if ( m_transportIsReliable )
    {
        // a stream channel carries every message whole, in a packet of the stream: the stream packet limit bounds a
        // message, no datagram does. Senders that want small messages (the replicator's message budget) cap this
        // themselves
        return MaxStreamBodySize - DRN_MAX_MESSAGE_HEADER_SIZE;
    }
    UInt32 budget = GetBodyBudget();
    return budget > DRN_MAX_MESSAGE_HEADER_SIZE ? budget - DRN_MAX_MESSAGE_HEADER_SIZE : 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::Commit( UInt64 /* now */ )
{GUCEF_TRACE;

    // nothing waits on purpose
}

/*-------------------------------------------------------------------------*/

bool
CDRNUnpacedLinkSender::HasQueuedOutput( void ) const
{GUCEF_TRACE;
    if ( m_transportIsReliable )
        return m_streamQueueEnd > m_streamBodyStart;
    return m_needsSendCount > 0 || m_unreliable[ DRN_PACKETKIND_AEAD ].HasMessages() || m_unreliable[ DRN_PACKETKIND_MAC ].HasMessages() ||
           m_unreliable[ DRN_PACKETKIND_PLAIN ].HasMessages();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNUnpacedLinkSender::GetQueuedBytes( UInt32 /* sendClass */ ) const
{GUCEF_TRACE;

    if ( m_transportIsReliable )
        return GetKeptBytes();
    UInt64 bytes = 0;
    for ( UInt32 k=0; k<DRN_PACKETKIND_COUNT; ++k )
        bytes += m_unreliable[ k ].queue.GetDataSize() - m_unreliable[ k ].readOffset;
    UInt32 mask = (UInt32) m_pending.size() - 1;
    for ( UInt32 id = m_pendingHead; id != m_pendingNext; ++id )
    {
        const CPendingMessage& entry = m_pending[ id & mask ];
        if ( !entry.acked && 0 == entry.sendCount )
            bytes += entry.encoded.GetDataSize();
    }
    return bytes;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNUnpacedLinkSender::GetKeptBytes( void ) const
{GUCEF_TRACE;

    // on a datagram channel the reliable messages only: the others leave with the next pass
    return m_transportIsReliable ? m_streamQueueEnd - m_streamBodyStart : m_pendingBytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUnpacedLinkSender::GetSendAllowance( UInt64 /* now */, UInt32 /* sendClass */ )
{GUCEF_TRACE;

    return GetMaxUnfragmentedPayload();
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::FinishPacket( CDRNWireWriter& writer, UInt32 bodyStart, UInt64 now, const UInt8*& packet, UInt32& packetSize, UInt8 packetKind )
{GUCEF_TRACE;
    bool plain = DRN_PACKETKIND_PLAIN == packetKind;
    CDRNPacketHeader header;
    header.sequence = plain ? m_nextPlainSequence : m_nextSequence;
    header.sendTime = now - m_linkEpoch;

    // a PLAIN packet can be forged by anyone on the path: it acknowledges and echoes nothing
    if ( !plain )
        m_receiver->FillHeader( now, header );

    // the header goes right in front of the body, in the room left for it
    CORE::CDynamicBuffer& buffer = writer.GetBuffer();
    UInt32 bodyEnd = writer.GetOffset();
    UInt8 headerBytes[ DRN_MAX_PACKET_HEADER_SIZE ];
    UInt32 headerSize = 0;
    {
        UInt8* p = headerBytes;
        p[ headerSize++ ] = plain ? DRN_PROTOCOL_ID_PUBLIC_PLAIN : DRN_PROTOCOL_ID;
        headerSize += CDRNWireWriter::EncodeVarUInt64( header.sequence, p + headerSize );
        headerSize += CDRNWireWriter::EncodeVarUInt64( header.sendTime, p + headerSize );
        headerSize += CDRNWireWriter::EncodeVarUInt64( header.ackSequence, p + headerSize );
        #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
        memcpy( p + headerSize, &header.ackBits, 4 );
        headerSize += 4;
        #else
        p[ headerSize++ ] = (UInt8) header.ackBits;
        p[ headerSize++ ] = (UInt8) ( header.ackBits >> 8 );
        p[ headerSize++ ] = (UInt8) ( header.ackBits >> 16 );
        p[ headerSize++ ] = (UInt8) ( header.ackBits >> 24 );
        #endif
        headerSize += CDRNWireWriter::EncodeVarUInt64( header.echoTime, p + headerSize );
        headerSize += CDRNWireWriter::EncodeVarUInt64( header.echoHold, p + headerSize );
    }
    UInt32 packetStart = bodyStart - headerSize;
    buffer.CopyFrom( packetStart, headerSize, headerBytes );
    packet = static_cast< const UInt8* >( buffer.GetConstBufferPtr( packetStart ) );
    packetSize = bodyEnd - packetStart;

    if ( plain )
    {
        ++m_nextPlainSequence;
        if ( 0 == m_nextPlainSequence )
            m_nextPlainSequence = 1;
        ++m_stats.m_packetsSent;
        m_stats.m_bytesSent += packetSize;
        return;
    }

    // a record that is still awaited makes way for nothing: its messages would go again although they arrived
    if ( !m_packetIds.empty() )
    {
        while ( m_sent.size() < MaxSentRingSize && IsAwaitingAck( m_sent[ header.sequence & ( m_sent.size() - 1 ) ] ) )
            GrowSent();
    }
    CSentPacket& record = m_sent[ header.sequence & ( m_sent.size() - 1 ) ];
    if ( !m_packetIds.empty() || !IsAwaitingAck( record ) )
    {
        record.sequence = header.sequence;
        record.valid = true;
        record.acked = false;
        record.lossHandled = false;
        record.sendTime = now;
        record.pendingIds.swap( m_packetIds );
    }
    m_packetIds.clear();

    m_lastSequence = m_nextSequence++;
    if ( 0 == m_nextSequence )
        m_nextSequence = 1;     // 0 means "none" as an ack sequence

    m_receiver->OnAckSent( now );
    ++m_stats.m_packetsSent;
    m_stats.m_bytesSent += packetSize;
}

/*-------------------------------------------------------------------------*/

UInt8
CDRNUnpacedLinkSender::ChooseDatagramKind( void ) const
{GUCEF_TRACE;
    // control and confidential first, then MAC, then PLAIN
    if ( m_needsSendCount > m_needsSendMacCount || m_unreliable[ DRN_PACKETKIND_AEAD ].HasMessages() )
        return DRN_PACKETKIND_AEAD;
    if ( m_needsSendMacCount > 0 || m_unreliable[ DRN_PACKETKIND_MAC ].HasMessages() )
        return DRN_PACKETKIND_MAC;
    if ( m_unreliable[ DRN_PACKETKIND_PLAIN ].HasMessages() )
        return DRN_PACKETKIND_PLAIN;
    return DRN_PACKETKIND_AEAD;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUnpacedLinkSender::BuildPacket( UInt64 now, bool force, const UInt8*& packet, UInt32& packetSize, UInt8& packetKind )
{GUCEF_TRACE;
    packetKind = DRN_PACKETKIND_AEAD;
    if ( m_transportIsReliable )
    {
        bool hasBody = m_streamQueueEnd > m_streamBodyStart;
        if ( !hasBody && !force )
            return false;
        MakeRoom( m_streamQueue, m_streamQueueEnd );
        if ( m_streamQueue.GetDataSize() < m_streamQueueEnd )
            m_streamQueue.SetDataSize( m_streamQueueEnd );

        if ( m_streamRunsHead < m_streamRuns.size() )
        {
            // one packet per run of equal kind, in queue order: the order of the stream is the order of delivery.
            // The header of a later run goes in front of it, over the end of the run before, which went out already
            const CStreamRun run = m_streamRuns[ m_streamRunsHead++ ];
            packetKind = run.packetKind;
            CDRNWireWriter writer( m_streamQueue, run.end );
            FinishPacket( writer, m_streamBodyStart, now, packet, packetSize, packetKind );
            m_streamBodyStart = run.end;
            if ( m_streamRunsHead >= m_streamRuns.size() )
            {
                m_streamRuns.clear();
                m_streamRunsHead = 0;
                if ( m_streamBodyStart >= m_streamQueueEnd )
                {
                    m_streamQueueEnd = DRN_MAX_PACKET_HEADER_SIZE;
                    m_streamBodyStart = DRN_MAX_PACKET_HEADER_SIZE;
                }
            }
            return true;
        }

        CDRNWireWriter writer( m_streamQueue, m_streamQueueEnd );
        FinishPacket( writer, m_streamBodyStart, now, packet, packetSize, DRN_PACKETKIND_AEAD );
        m_streamQueueEnd = DRN_MAX_PACKET_HEADER_SIZE;
        m_streamBodyStart = DRN_MAX_PACKET_HEADER_SIZE;
        return true;
    }

    // a datagram never mixes kinds; while everything is AEAD this is the one kind there is
    packetKind = ChooseDatagramKind();
    UInt32 budget = GetBodyBudget();
    MakeRoom( m_datagram, DRN_MAX_PACKET_HEADER_SIZE );
    if ( m_datagram.GetDataSize() < DRN_MAX_PACKET_HEADER_SIZE )
        m_datagram.SetDataSize( DRN_MAX_PACKET_HEADER_SIZE );
    CDRNWireWriter writer( m_datagram, DRN_MAX_PACKET_HEADER_SIZE );
    UInt32 bodySize = 0;
    bool full = false;

    // the ranges of the receiver first, in a packet that leaves anyway: a message that does not fit then has the next one
    if ( DRN_PACKETKIND_AEAD == packetKind && ( force || HasQueuedOutput() || m_receiver->IsAckOwed() ) )
    {
        UInt32 rangesSize = m_receiver->GetAckRangesSize( now );
        if ( rangesSize > 0 && rangesSize <= budget )
        {
            MakeRoom( m_datagram, writer.GetOffset() + rangesSize );
            m_receiver->WriteAckRanges( now, writer );
            bodySize = rangesSize;
        }
    }

    // reliable messages that are due go first
    UInt32 dueOfKind = DRN_PACKETKIND_AEAD == packetKind ? m_needsSendCount - m_needsSendMacCount : ( DRN_PACKETKIND_MAC == packetKind ? m_needsSendMacCount : 0 );
    if ( dueOfKind > 0 )
    {
        UInt32 mask = (UInt32) m_pending.size() - 1;
        for ( UInt32 id = m_pendingHead; id != m_pendingNext; ++id )
        {
            CPendingMessage& entry = m_pending[ id & mask ];
            if ( !entry.inUse || entry.acked || !entry.needsSend || entry.packetKind != packetKind )
                continue;
            UInt32 size = entry.encoded.GetDataSize();
            if ( bodySize + size > budget )
            {
                full = true;
                break;
            }
            MakeRoom( m_datagram, writer.GetOffset() + size );
            writer.WriteBytes( entry.encoded.GetConstBufferPtr(), size );
            bodySize += size;
            entry.needsSend = false;
            --m_needsSendCount;
            if ( DRN_PACKETKIND_MAC == entry.packetKind )
                --m_needsSendMacCount;
            --dueOfKind;
            if ( entry.sendCount > 0 )
                ++m_stats.m_messagesResent;
            ++entry.sendCount;
            entry.lastSendTime = now;
            m_packetIds.push_back( id );
            if ( 0 == dueOfKind )
                break;
        }
    }

    // then the unreliable ones while there is room
    if ( !full )
    {
        CUnreliableQueue& unreliable = m_unreliable[ packetKind ];
        while ( unreliable.readIndex < unreliable.sizes.size() )
        {
            UInt32 size = unreliable.sizes[ unreliable.readIndex ];
            if ( bodySize + size > budget )
                break;
            MakeRoom( m_datagram, writer.GetOffset() + size );
            writer.WriteBytes( unreliable.queue.GetConstBufferPtr( unreliable.readOffset ), size );
            bodySize += size;
            unreliable.readOffset += size;
            ++unreliable.readIndex;
        }
        if ( unreliable.readIndex >= unreliable.sizes.size() )
            unreliable.Clear();
    }

    if ( 0 == bodySize && !force && !m_receiver->IsAckOwed() )
        return false;
    if ( 0 == bodySize && DRN_PACKETKIND_PLAIN == packetKind )
        packetKind = DRN_PACKETKIND_AEAD;      // an ack only packet is never PLAIN

    FinishPacket( writer, DRN_MAX_PACKET_HEADER_SIZE, now, packet, packetSize, packetKind );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Twice the round trip time, at least the minimum of the plan; it doubles with every timeout until a packet is acknowledged */
UInt64
CDRNUnpacedLinkSender::GetRetransmitTimeout( void ) const
{GUCEF_TRACE;

    CDRNLatencyInfo info;
    m_meter->GetLatencyInfo( info );
    UInt64 timeout = InitialRetransmitTimeoutUs;
    if ( info.sampleCount > 0 )
    {
        timeout = 2 * (UInt64) info.smoothedRtt;
        if ( timeout < m_minRetransmitTimeoutUs )
            timeout = m_minRetransmitTimeoutUs;

        // a peer that said it may wait longer than usual before it acknowledges
        UInt64 peerWait = m_receiver->GetPeerAckWait();
        if ( peerWait > CDRNLinkReliability::DefaultAckWait && timeout < info.smoothedRtt + peerWait )
            timeout = info.smoothedRtt + peerWait;
    }

    // the few packets of the handshake and of the closing keep their pace: both have a deadline of their own
    for ( UInt32 i=0; m_isOperational && i<m_timeoutCount && timeout<MaxRetransmitTimeoutUs; ++i )
    {
        timeout *= 2;
        if ( timeout > MaxRetransmitTimeoutUs )
            timeout = MaxRetransmitTimeoutUs;
    }
    return timeout;
}

/*-------------------------------------------------------------------------*/

/** How long a packet that is not acknowledged while a later one is, may still be on its way */
UInt64
CDRNUnpacedLinkSender::GetLossDelay( void ) const
{GUCEF_TRACE;

    CDRNLatencyInfo info;
    m_meter->GetLatencyInfo( info );
    return info.sampleCount > 0 ? (UInt64) info.smoothedRtt + LossDelayMarginUs : (UInt64) m_minRetransmitTimeoutUs;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUnpacedLinkSender::Tick( UInt64 now )
{GUCEF_TRACE;
    if ( m_transportIsReliable || m_pendingHead == m_pendingNext )
        return true;

    UInt64 rto = GetRetransmitTimeout();

    // only the messages within their lane window were ever sent
    bool timedOut = false;
    UInt32 mask = (UInt32) m_pending.size() - 1;
    for ( UInt32 id = m_pendingHead; id != m_releaseNext; ++id )
    {
        CPendingMessage& entry = m_pending[ id & mask ];
        if ( entry.inUse && !entry.acked && !entry.needsSend && entry.sendCount > 0 && CDRNLinkReliability::GetElapsed( now, entry.lastSendTime ) >= rto )
        {
            timedOut = true;
            entry.needsSend = true;
            ++m_needsSendCount;
            if ( DRN_PACKETKIND_MAC == entry.packetKind )
                ++m_needsSendMacCount;
        }
    }
    if ( timedOut )
        ++m_timeoutCount;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUnpacedLinkSender::GetUnackedCount( void ) const
{GUCEF_TRACE;
    return m_pendingNext - m_pendingHead;
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::AckPending( UInt32 id )
{GUCEF_TRACE;
    if ( (UInt32) ( id - m_pendingHead ) >= (UInt32) ( m_pendingNext - m_pendingHead ) )
        return;

    UInt32 mask = (UInt32) m_pending.size() - 1;
    CPendingMessage& entry = m_pending[ id & mask ];
    if ( !entry.inUse || entry.id != id || entry.acked )
        return;
    entry.acked = true;
    if ( entry.needsSend )
    {
        entry.needsSend = false;
        --m_needsSendCount;
        if ( DRN_PACKETKIND_MAC == entry.packetKind )
            --m_needsSendMacCount;
    }

    // let go of the acknowledged messages at the front
    while ( m_pendingHead != m_pendingNext )
    {
        CPendingMessage& front = m_pending[ m_pendingHead & mask ];
        if ( !front.inUse || !front.acked )
            break;
        front.inUse = false;
        m_pendingBytes -= front.encoded.GetDataSize();
        front.encoded.SetDataSize( 0 );
        ++m_pendingHead;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::MarkForResend( UInt32 id )
{GUCEF_TRACE;
    if ( (UInt32) ( id - m_pendingHead ) >= (UInt32) ( m_pendingNext - m_pendingHead ) )
        return;

    CPendingMessage& entry = m_pending[ id & ( m_pending.size() - 1 ) ];
    if ( entry.inUse && entry.id == id && !entry.acked && !entry.needsSend )
    {
        entry.needsSend = true;
        ++m_needsSendCount;
        if ( DRN_PACKETKIND_MAC == entry.packetKind )
            ++m_needsSendMacCount;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::AckSentPacket( UInt32 sequence )
{GUCEF_TRACE;
    CSentPacket& record = m_sent[ sequence & ( m_sent.size() - 1 ) ];
    if ( !record.valid || record.sequence != sequence || record.acked )
        return;
    record.acked = true;
    m_timeoutCount = 0;
    ++m_stats.m_packetsAcked;
    for ( UInt32 i=0; i<record.pendingIds.size(); ++i )
        AckPending( record.pendingIds[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CDRNUnpacedLinkSender::OnAcknowledged( UInt64 now, const CDRNPacketHeader& header, const CDRNAckRanges* ranges )
{GUCEF_TRACE;

    // a packet that a range names arrived. No more of them count than there are records, whatever the peer says
    if ( GUCEF_NULL != ranges && !ranges->IsEmpty() )
    {
        UInt32 newest = ranges->GetNewest();
        if ( 0 == m_lastSequence || DRNIsNewerSequence( newest, m_lastSequence ) )
            return false;
        UInt32 ringSize = (UInt32) m_sent.size();
        for ( UInt32 i=0; i<ranges->GetRangeCount(); ++i )
        {
            const CDRNAckRanges::CRange& range = ranges->GetRange( i );
            for ( UInt32 n=0; n<range.length && m_lastSequence - ( range.newest - n ) < ringSize; ++n )
            {
                if ( !m_sent[ ( range.newest - n ) & ( ringSize - 1 ) ].acked )
                    AckSentPacket( range.newest - n );
            }
        }
    }

    UInt32 ackSequence = header.ackSequence;
    UInt32 ackBits = header.ackBits;
    if ( 0 == ackSequence )
    {
        if ( m_releaseNext != m_pendingNext )
            ReleaseWithinLaneWindows();
        return true;
    }

    // one that was never sent finds no record and is passed over
    AckSentPacket( ackSequence );
    UInt32 mask = (UInt32) m_sent.size() - 1;
    for ( UInt32 n=0; n<32; ++n )
    {
        // most of them were acknowledged by the packets before this one
        if ( 0 != ( ackBits & ( 1u << n ) ) && !m_sent[ ( ackSequence - 1 - n ) & mask ].acked )
            AckSentPacket( ackSequence - 1 - n );
    }

    if ( m_transportIsReliable )
        return true;

    // a packet older than an acknowledged one that is still not acknowledged after the loss delay is lost:
    // its reliable messages go out again with the next packet
    UInt64 lossDelay = 0;
    bool haveLossDelay = false;
    for ( UInt32 n=0; n<32; ++n )
    {
        if ( 0 != ( ackBits & ( 1u << n ) ) )
            continue;
        UInt32 sequence = ackSequence - 1 - n;
        CSentPacket& record = m_sent[ sequence & mask ];
        if ( !record.valid || record.sequence != sequence || record.acked || record.lossHandled )
            continue;
        if ( !haveLossDelay )
        {
            lossDelay = GetLossDelay();
            haveLossDelay = true;
        }
        if ( CDRNLinkReliability::GetElapsed( now, record.sendTime ) < lossDelay )
            continue;
        record.lossHandled = true;
        for ( UInt32 i=0; i<record.pendingIds.size(); ++i )
            MarkForResend( record.pendingIds[ i ] );
    }

    if ( m_releaseNext != m_pendingNext )
        ReleaseWithinLaneWindows();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::OnPathChanged( UInt64 /* now */ )
{GUCEF_TRACE;

    // all it knows of the path is what the meter of the link says
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::SetMaxPacketSize( UInt32 maxPacketSize )
{GUCEF_TRACE;

    // messages that are queued are not split again: a smaller size works only while there are none
    m_maxPacketSize = maxPacketSize;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNUnpacedLinkSender::GetNextTime( UInt64 now ) const
{GUCEF_TRACE;

    if ( HasQueuedOutput() )
        return now;
    if ( m_transportIsReliable || m_pendingHead == m_pendingNext )
        return DRN_TIME_NEVER;

    // the message that waits the longest for its acknowledgement
    UInt64 longest = 0;
    bool any = false;
    UInt32 mask = (UInt32) m_pending.size() - 1;
    for ( UInt32 id = m_pendingHead; id != m_releaseNext; ++id )
    {
        const CPendingMessage& entry = m_pending[ id & mask ];
        if ( !entry.inUse || entry.acked || 0 == entry.sendCount )
            continue;
        UInt64 age = now > entry.lastSendTime ? now - entry.lastSendTime : 0;
        if ( !any || age > longest )
            longest = age;
        any = true;
    }
    if ( !any )
        return DRN_TIME_NEVER;
    UInt64 timeout = GetRetransmitTimeout();
    return longest >= timeout ? now : now + ( timeout - longest );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUnpacedLinkSender::GetLastSequence( void ) const
{GUCEF_TRACE;
    return m_lastSequence;
}

/*-------------------------------------------------------------------------*/

bool
CDRNUnpacedLinkSender::WasSentAt( UInt32 sequence, UInt64 sendTime ) const
{GUCEF_TRACE;

    const CSentPacket& record = m_sent[ sequence & ( m_sent.size() - 1 ) ];
    return record.valid && record.sequence == sequence && record.sendTime - m_linkEpoch == sendTime;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUnpacedLinkSender::GetNextSequence( void ) const
{GUCEF_TRACE;
    return m_nextSequence;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNUnpacedLinkSender::GetBytesInFlight( void ) const
{GUCEF_TRACE;

    // it does not tell what is on its way from what waits for its lane window
    return m_transportIsReliable ? 0 : m_pendingBytes;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNUnpacedLinkSender::GetSendRate( UInt64 /* now */ ) const
{GUCEF_TRACE;

    return DRN_UNLIMITED;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNUnpacedLinkSender::GetSmoothedRtt( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_meter )
        return 0;
    CDRNLatencyInfo info;
    m_meter->GetLatencyInfo( info );
    return info.sampleCount > 0 ? info.smoothedRtt : 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNUnpacedLinkSender::AddStats( CDRNLinkStats& stats ) const
{GUCEF_TRACE;

    stats.m_packetsSent += m_stats.m_packetsSent;
    stats.m_bytesSent += m_stats.m_bytesSent;
    stats.m_messagesSent += m_stats.m_messagesSent;
    stats.m_packetsAcked += m_stats.m_packetsAcked;
    stats.m_messagesResent += m_stats.m_messagesResent;
    stats.m_fragmentedMessages += m_stats.m_fragmentedMessages;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
