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

#include "TestDRNControlledLinkSender.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;
using namespace GUCEF::DRN;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 InitialSentCount = 256;

/** Room for the messages of a packet, so that the places of the packets do not grow one after the other */
static const UInt32 InitialMessagesPerPacket = 8;

/** Most messages fit without their buffer growing */
static const UInt32 InitialMessageBuffer = 256;

/** The longest time between two passes of a link */
static const UInt32 PulseUs = 5000;

/** Less room than this is not worth a message of its own */
static const UInt32 MinAllowance = 64;

/*-------------------------------------------------------------------------*/

CControlledLinkSender::CMessage::CMessage( void )
    : serial( 0 )
    , inUse( false )
    , reliable( false )
    , wantsAck( false )
    , lane( 0 )
    , packetKind( 0 )
    , sendClass( 0 )
    , laneSequence( 0 )
    , packetSequence( 0 )
    , encoded( InitialMessageBuffer, true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CControlledLinkSender::CMessageRef::CMessageRef( void )
    : index( 0 )
    , serial( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CControlledLinkSender::CMessageRef::CMessageRef( UInt32 messageIndex, UInt32 messageSerial )
    : index( messageIndex )
    , serial( messageSerial )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CControlledLinkSender::CMessageQueue::CMessageQueue( void )
    : refs()
    , read( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkSender::CMessageQueue::IsEmpty( void ) const
{GUCEF_TRACE;

    return read >= refs.size();
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::CMessageQueue::Push( const CMessageRef& ref )
{GUCEF_TRACE;

    // what was read makes room before the memory grows
    if ( refs.size() == refs.capacity() && read > 0 && read >= refs.size() / 2 )
    {
        size_t left = refs.size() - read;
        for ( size_t i=0; i<left; ++i )
            refs[ i ] = refs[ read + i ];
        refs.resize( left );
        read = 0;
    }
    refs.push_back( ref );
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::CMessageQueue::Pop( void )
{GUCEF_TRACE;

    ++read;
    if ( IsEmpty() )
        Clear();
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::CMessageQueue::Clear( void )
{GUCEF_TRACE;

    refs.clear();
    read = 0;
}

/*-------------------------------------------------------------------------*/

CControlledLinkSender::CSentPacket::CSentPacket( void )
    : sequence( 0 )
    , awaited( false )
    , messages()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CControlledLinkSender::CControlledLinkSender( void )
    : CIDRNLinkSender()
    , m_plan()
    , m_receiver( GUCEF_NULL )
    , m_linkEpoch( 0 )
    , m_recovery()
    , m_headerRanges()
    , m_pacer()
    , m_scheduler()
    , m_ownBudget()
    , m_ownConnection( 0 )
    , m_budget( GUCEF_NULL )
    , m_connection( 0 )
    , m_maxSendRate( DRN_UNLIMITED )
    , m_messages()
    , m_freeMessages()
    , m_nextSerial( 1 )
    , m_keptBytes( 0 )
    , m_now( 0 )
    , m_unackedCount( 0 )
    , m_sent()
    , m_carried()
    , m_nextSequence( 1 )
    , m_lastSequence( 0 )
    , m_packet()
    , m_header()
    , m_payload()
    , m_stats()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
        m_queuedBytes[ i ] = 0;
}

/*-------------------------------------------------------------------------*/

CControlledLinkSender::~CControlledLinkSender()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::Clear( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_messages.size(); ++i )
        GUCEF_DELETE m_messages[ i ];
    m_messages.clear();
    m_freeMessages.clear();
    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
    {
        m_fresh[ i ].Clear();
        m_repairs[ i ].Clear();
        m_queuedBytes[ i ] = 0;
    }
    m_keptBytes = 0;
    m_unackedCount = 0;
    m_sent.clear();
    m_carried.clear();
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkSender::Reset( UInt64 now, UInt64 linkEpoch, const CDRNLinkPlan& plan, CIDRNLinkReceiver& receiver, const CIDRNLatencyMeter& /* meter */ )
{GUCEF_TRACE;

    CIDRNCongestionControllerPtr controller( CDRNGlobal::Instance()->GetCongestionControllerFactory().Create( plan.m_controller ) );
    if ( controller.IsNULL() )
        return false;
    controller->Start( now, plan );

    Clear();
    m_receiver = &receiver;
    m_linkEpoch = linkEpoch;
    m_now = now;
    m_nextSequence = 0 != plan.m_firstSequence ? plan.m_firstSequence : 1;
    m_lastSequence = 0;
    m_sent.resize( InitialSentCount );
    for ( size_t i=0; i<m_sent.size(); ++i )
        m_sent[ i ].messages.reserve( InitialMessagesPerPacket );
    m_carried.reserve( InitialMessagesPerPacket );
    m_recovery.Reset( m_nextSequence, plan.m_ackDelayUs, plan.m_minRetransmitTimeoutUs );
    m_pacer.Reset( now, 0 != plan.m_maxPacketSize ? plan.m_maxPacketSize : DRN_DEFAULT_DATAGRAM_SIZE, plan.m_initialPackets, PulseUs );
    m_scheduler.Reset();
    m_groups[ 0 ].Reset( DRN_RELIABLE_LANE_WINDOW );
    m_groups[ 1 ].Reset( DRN_RELIABLE_LANE_WINDOW );
    m_ownBudget.Reset( controller );
    m_ownConnection = m_ownBudget.AddConnection( plan.m_priority, plan.m_maxBytesPerSecond, plan.m_allowedQueueUs, true );
    m_budget = GUCEF_NULL;
    m_connection = m_ownConnection;
    m_maxSendRate = DRN_UNLIMITED;
    m_stats.Clear();
    ApplyPlan( plan );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::ApplyPlan( const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_plan = plan;
    m_recovery.SetTimes( plan.m_ackDelayUs, plan.m_minRetransmitTimeoutUs );
    m_pacer.SetLimits( 0 != plan.m_maxPacketSize ? plan.m_maxPacketSize : DRN_DEFAULT_DATAGRAM_SIZE, PulseUs );
    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
        m_scheduler.SetWeight( i, plan.m_classWeights[ i ] );
    if ( GUCEF_NULL != m_ownBudget.GetController() )
        m_ownBudget.GetController()->ApplyPlan( plan );
    GetBudget().SetConnectionLimits( m_connection, plan.m_maxBytesPerSecond, plan.m_allowedQueueUs );
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::SetOperational( bool /* isOperational */ )
{GUCEF_TRACE;

    // the loss recovery has its own pace
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::SetPathBudget( CDRNPathBudget* budget, UInt32 connection )
{GUCEF_TRACE;

    m_budget = budget;
    m_connection = GUCEF_NULL != budget ? connection : m_ownConnection;
}

/*-------------------------------------------------------------------------*/

CDRNPathBudget&
CControlledLinkSender::GetBudget( void )
{GUCEF_TRACE;

    return GUCEF_NULL != m_budget ? *m_budget : m_ownBudget;
}

/*-------------------------------------------------------------------------*/

const CDRNPathBudget&
CControlledLinkSender::GetBudget( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_budget ? *m_budget : m_ownBudget;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::SetMaxSendRate( UInt64 maxBytesPerSecond )
{GUCEF_TRACE;

    m_maxSendRate = maxBytesPerSecond;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::OnTransportQueue( UInt64 now, UInt32 queuedBytes )
{GUCEF_TRACE;

    if ( GUCEF_NULL != GetBudget().GetController() )
        GetBudget().GetController()->OnTransportQueue( now, queuedBytes );
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkSender::GetBodyBudget( void ) const
{GUCEF_TRACE;

    return ( 0 != m_plan.m_maxPacketSize ? m_plan.m_maxPacketSize : DRN_MAX_STREAM_PACKET_SIZE ) - DRN_MAX_PACKET_HEADER_SIZE;
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkSender::GetMaxUnfragmentedPayload( void ) const
{GUCEF_TRACE;

    return GetBodyBudget() - DRN_MAX_MESSAGE_HEADER_SIZE;
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkSender::GetMaxPayload( UInt8 /* lane */ ) const
{GUCEF_TRACE;

    return GetMaxUnfragmentedPayload();
}

/*-------------------------------------------------------------------------*/

CControlledLinkSender::CMessage*
CControlledLinkSender::GetMessage( const CMessageRef& ref ) const
{GUCEF_TRACE;

    CMessage* message = m_messages[ ref.index ];
    return message->inUse && message->serial == ref.serial ? message : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::Release( const CMessageRef& ref )
{GUCEF_TRACE;

    CMessage* message = GetMessage( ref );
    if ( GUCEF_NULL == message )
        return;
    message->inUse = false;
    if ( message->reliable || m_plan.m_transportIsReliable )
        m_keptBytes -= message->encoded.GetDataSize();
    m_freeMessages.push_back( ref.index );
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkSender::QueueMessage( const CDRNOutgoingMessage& message )
{GUCEF_TRACE;

    UInt32 maxPayload = GetMaxPayload( message.m_lane );
    if ( message.m_lane >= DRN_LANE_COUNT || message.m_sendClass >= DRN_SENDCLASS_COUNT || message.m_packetKind >= DRN_PACKETKIND_COUNT )
        return false;
    if ( message.m_size1 > maxPayload || message.m_size2 > maxPayload - message.m_size1 )
        return false;

    UInt32 index = 0;
    if ( m_freeMessages.empty() )
    {
        index = (UInt32) m_messages.size();
        m_messages.push_back( GUCEF_NEW CMessage() );
    }
    else
    {
        index = m_freeMessages.back();
        m_freeMessages.pop_back();
    }

    CMessage& entry = *m_messages[ index ];
    entry.serial = m_nextSerial++;
    entry.inUse = true;
    entry.lane = message.m_lane;
    entry.packetKind = DRN_PACKETKIND_PLAIN == message.m_packetKind ? (UInt8) DRN_PACKETKIND_MAC : message.m_packetKind;
    entry.sendClass = message.m_sendClass;
    entry.reliable = DRNIsReliableLane( message.m_lane ) && !m_plan.m_transportIsReliable;
    entry.wantsAck = !m_plan.m_transportIsReliable && !( DRN_MSGCLASS_LINK == message.m_msgClass && DRN_LINK_ECHO == message.m_opcode );
    entry.laneSequence = DRNIsReliableLane( message.m_lane ) ? m_groups[ message.m_lane ].TakeSequence( 0 ) : 0;
    entry.packetSequence = 0;

    const void* payload = message.m_part1;
    if ( 0 != message.m_size2 )
    {
        CDRNWireWriter joined( m_payload );
        joined.WriteBytes( message.m_part1, message.m_size1 );
        joined.WriteBytes( message.m_part2, message.m_size2 );
        payload = m_payload.GetConstBufferPtr();
    }
    entry.encoded.SetDataSize( 0 );
    CDRNWireWriter writer( entry.encoded );
    CDRNPacketCodec::WriteMessage( writer, message.m_msgClass, message.m_opcode, message.m_lane, entry.laneSequence, payload, message.m_size1 + message.m_size2 );

    m_fresh[ entry.sendClass ].Push( CMessageRef( index, entry.serial ) );
    m_queuedBytes[ entry.sendClass ] += entry.encoded.GetDataSize();
    if ( entry.reliable )
        ++m_unackedCount;
    if ( entry.reliable || m_plan.m_transportIsReliable )
        m_keptBytes += entry.encoded.GetDataSize();
    GetBudget().SetActive( m_connection, m_now, true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::Commit( UInt64 /* now */ )
{GUCEF_TRACE;

    // nothing waits on purpose
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkSender::HasQueuedOutput( void ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
        if ( !m_fresh[ i ].IsEmpty() || !m_repairs[ i ].IsEmpty() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** As HasQueuedOutput(), without what has to wait for an acknowledgement */
bool
CControlledLinkSender::HasSendableOutput( void ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
    {
        if ( !m_repairs[ i ].IsEmpty() )
            return true;
        if ( m_fresh[ i ].IsEmpty() )
            continue;
        const CMessage* message = GetMessage( m_fresh[ i ].refs[ m_fresh[ i ].read ] );
        if ( GUCEF_NULL == message || !message->reliable || m_groups[ message->lane ].MaySend( 0, message->laneSequence ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt64
CControlledLinkSender::GetQueuedBytes( UInt32 sendClass ) const
{GUCEF_TRACE;

    return m_queuedBytes[ sendClass ];
}

/*-------------------------------------------------------------------------*/

UInt64
CControlledLinkSender::GetKeptBytes( void ) const
{GUCEF_TRACE;

    return m_keptBytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkSender::GetSendAllowance( UInt64 now, UInt32 sendClass )
{GUCEF_TRACE;

    m_now = now;
    if ( m_recovery.GetBytesInFlight() >= GetBudget().GetMaxBytesInFlight( m_connection ) )
        return 0;
    UInt64 room = m_pacer.GetCredit( now, GetSendRate( now ) );
    for ( UInt32 i=0; i<=sendClass; ++i )
    {
        if ( m_queuedBytes[ i ] >= room )
            return 0;
        room -= m_queuedBytes[ i ];
    }
    if ( room < MinAllowance )
        return 0;
    return room < GetMaxUnfragmentedPayload() ? (UInt32) room : GetMaxUnfragmentedPayload();
}

/*-------------------------------------------------------------------------*/

/** The queue the next message of a class comes from, NULL when none may go now */
CControlledLinkSender::CMessageQueue*
CControlledLinkSender::GetNextQueue( UInt32 sendClass )
{GUCEF_TRACE;

    CMessageQueue& repairs = m_repairs[ sendClass ];
    while ( !repairs.IsEmpty() )
    {
        if ( GUCEF_NULL != GetMessage( repairs.refs[ repairs.read ] ) )
            return &repairs;
        repairs.Pop();      // acknowledged after all
    }
    CMessageQueue& fresh = m_fresh[ sendClass ];
    if ( fresh.IsEmpty() )
        return GUCEF_NULL;
    const CMessage* message = GetMessage( fresh.refs[ fresh.read ] );
    if ( message->reliable && !m_groups[ message->lane ].MaySend( 0, message->laneSequence ) )
        return GUCEF_NULL;
    return &fresh;
}

/*-------------------------------------------------------------------------*/

/** The place for a packet that leaves; those that are awaited keep theirs */
CControlledLinkSender::CSentPacket&
CControlledLinkSender::GetSentPacket( UInt32 sequence )
{GUCEF_TRACE;

    while ( m_sent[ sequence & ( (UInt32) m_sent.size() - 1 ) ].awaited )
    {
        TSentVector larger;
        larger.resize( m_sent.size() * 2 );
        for ( size_t i=0; i<m_sent.size(); ++i )
        {
            if ( 0 == m_sent[ i ].sequence )
                continue;       // never used
            CSentPacket& target = larger[ m_sent[ i ].sequence & ( (UInt32) larger.size() - 1 ) ];
            target.sequence = m_sent[ i ].sequence;
            target.awaited = m_sent[ i ].awaited;
            target.messages.swap( m_sent[ i ].messages );
        }
        m_sent.swap( larger );
    }
    return m_sent[ sequence & ( (UInt32) m_sent.size() - 1 ) ];
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkSender::BuildPacket( UInt64 now, bool force, const UInt8*& packet, UInt32& packetSize, UInt8& packetKind )
{GUCEF_TRACE;

    bool mayCarry = m_recovery.GetBytesInFlight() < GetBudget().GetMaxBytesInFlight( m_connection ) && 0 != m_pacer.GetCredit( now, GetSendRate( now ) );
    if ( !mayCarry && !force && !m_receiver->IsAckOwed() )
        return false;

    // the header goes in front of the body when its size is known
    CDRNWireWriter writer( m_packet, DRN_MAX_PACKET_HEADER_SIZE );
    UInt32 bodyEnd = DRN_MAX_PACKET_HEADER_SIZE + GetBodyBudget();
    UInt8 kind = DRN_PACKETKIND_COUNT;
    bool wantsAck = false;
    m_carried.clear();
    while ( mayCarry )
    {
        UInt32 sendClass = 0;
        CMessageQueue* queues[ DRN_SENDCLASS_COUNT ];
        for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
        {
            // a packet has messages of one kind only
            queues[ i ] = GetNextQueue( i );
            const CMessage* next = GUCEF_NULL != queues[ i ] ? GetMessage( queues[ i ]->refs[ queues[ i ]->read ] ) : GUCEF_NULL;
            bool fits = GUCEF_NULL != next && ( DRN_PACKETKIND_COUNT == kind || next->packetKind == kind );
            m_scheduler.SetWaiting( i, fits ? next->encoded.GetDataSize() : 0 );
        }
        if ( DRN_PACKETKIND_COUNT != kind && writer.GetOffset() >= bodyEnd )
            break;
        UInt32 rangesSize = 0;
        if ( DRN_PACKETKIND_COUNT == kind )
        {
            if ( !m_scheduler.SelectNext( bodyEnd - writer.GetOffset(), sendClass ) )
                break;
            kind = GetMessage( queues[ sendClass ]->refs[ queues[ sendClass ]->read ] )->packetKind;
            UInt32 messageSize = GetMessage( queues[ sendClass ]->refs[ queues[ sendClass ]->read ] )->encoded.GetDataSize();
            rangesSize = DRN_PACKETKIND_AEAD == kind ? m_receiver->GetAckRangesSize( now ) : 0;
            if ( 0 != rangesSize && messageSize + rangesSize <= bodyEnd - writer.GetOffset() )
                m_receiver->WriteAckRanges( now, writer );
        }
        else
        if ( !m_scheduler.SelectNext( bodyEnd - writer.GetOffset(), sendClass ) )
            break;

        CMessageQueue& queue = *queues[ sendClass ];
        CMessageRef ref = queue.refs[ queue.read ];
        CMessage& message = *GetMessage( ref );
        UInt32 size = message.encoded.GetDataSize();
        writer.WriteBytes( message.encoded.GetConstBufferPtr(), size );
        m_scheduler.OnSent( sendClass, size );
        if ( &queue == &m_fresh[ sendClass ] )
        {
            m_queuedBytes[ sendClass ] -= size;
            ++m_stats.m_messagesSent;
        }
        else
            ++m_stats.m_messagesResent;
        queue.Pop();

        // an older peer acknowledges packets with reliable messages only
        wantsAck = wantsAck || message.reliable || ( message.wantsAck && m_plan.HasFeature( DRN_FEATURE_ACK_RANGES ) );
        if ( message.reliable )
        {
            message.packetSequence = m_nextSequence;
            m_carried.push_back( ref );
        }
        else
            Release( ref );
    }
    if ( DRN_PACKETKIND_COUNT == kind )
    {
        if ( !force && !m_receiver->IsAckOwed() )
            return false;
        kind = DRN_PACKETKIND_AEAD;
        UInt32 rangesSize = m_receiver->GetAckRangesSize( now );
        if ( 0 != rangesSize && rangesSize <= bodyEnd - writer.GetOffset() )
            m_receiver->WriteAckRanges( now, writer );
    }

    CDRNPacketHeader header;
    header.sequence = m_nextSequence;
    header.sendTime = now - m_linkEpoch;
    m_receiver->FillHeader( now, header );
    CDRNWireWriter headerWriter( m_header );
    CDRNPacketCodec::WriteHeader( headerWriter, header );
    UInt32 headerSize = headerWriter.GetOffset();
    UInt32 packetStart = DRN_MAX_PACKET_HEADER_SIZE - headerSize;
    m_packet.CopyFrom( packetStart, headerSize, m_header.GetConstBufferPtr() );
    packet = static_cast< const UInt8* >( m_packet.GetConstBufferPtr( packetStart ) );
    packetSize = writer.GetOffset() - packetStart;
    packetKind = kind;

    bool moreWaits = HasSendableOutput();
    CSentPacket& sent = GetSentPacket( m_nextSequence );
    sent.sequence = m_nextSequence;
    sent.awaited = wantsAck;
    sent.messages.swap( m_carried );
    UInt32 flags = wantsAck ? CDRNLossRecovery::PACKETFLAG_WANTS_ACK : CDRNLossRecovery::PACKETFLAG_NONE;
    if ( !moreWaits )
        flags |= CDRNLossRecovery::PACKETFLAG_SENDER_LIMITED;
    m_recovery.OnPacketSent( now, m_nextSequence, packetSize, flags );
    m_pacer.Take( packetSize );
    GetBudget().OnPacketSent( m_connection, now, packetSize, m_recovery.GetBytesInFlight(), !moreWaits );
    m_lastSequence = m_nextSequence++;
    if ( 0 == m_nextSequence )
        m_nextSequence = 1;     // 0 means "none" as an ack sequence
    m_receiver->OnAckSent( now );
    ++m_stats.m_packetsSent;
    m_stats.m_bytesSent += packetSize;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkSender::RepairLost( UInt64 now )
{GUCEF_TRACE;

    bool any = false;
    UInt32 sequence = 0;
    while ( m_recovery.TakeLost( now, sequence ) )
    {
        any = true;
        CSentPacket& sent = m_sent[ sequence & ( (UInt32) m_sent.size() - 1 ) ];
        if ( sent.sequence != sequence )
            continue;
        // the messages stay with the packet: it may be acknowledged after all
        sent.awaited = false;
        for ( size_t i=0; i<sent.messages.size(); ++i )
        {
            const CMessage* message = GetMessage( sent.messages[ i ] );
            if ( GUCEF_NULL != message && message->packetSequence == sequence )
                m_repairs[ message->sendClass ].Push( sent.messages[ i ] );
        }
    }
    return any;
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkSender::OnAcknowledged( UInt64 now, const CDRNPacketHeader& header, const CDRNAckRanges* ranges )
{GUCEF_TRACE;

    if ( m_plan.m_transportIsReliable )
        return true;
    if ( GUCEF_NULL == ranges )
    {
        m_headerRanges.SetFromHeader( header.ackSequence, header.ackBits );
        m_headerRanges.SetAckDelay( header.echoHold < GUCEF_UINT32MAX ? (UInt32) header.echoHold : GUCEF_UINT32MAX );
        ranges = &m_headerRanges;
    }
    CDRNDeliverySample sample;
    if ( !m_recovery.OnAcknowledged( now, *ranges, sample ) )
        return false;

    UInt32 sequence = 0;
    while ( m_recovery.TakeAcknowledged( sequence ) )
    {
        ++m_stats.m_packetsAcked;
        CSentPacket& sent = m_sent[ sequence & ( (UInt32) m_sent.size() - 1 ) ];
        if ( sent.sequence != sequence )
            continue;
        sent.awaited = false;
        for ( size_t i=0; i<sent.messages.size(); ++i )
        {
            const CMessage* message = GetMessage( sent.messages[ i ] );
            if ( GUCEF_NULL == message )
                continue;
            m_groups[ message->lane ].OnAcknowledged( 0, message->laneSequence );
            Release( sent.messages[ i ] );
            --m_unackedCount;
        }
        sent.messages.clear();
    }
    if ( 0 != sample.m_packetsAcked || 0 != sample.m_packetsLost )
        GetBudget().OnAcknowledged( m_connection, sample );
    RepairLost( now );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkSender::Tick( UInt64 now )
{GUCEF_TRACE;

    m_now = now;
    if ( !m_plan.m_transportIsReliable )
    {
        if ( RepairLost( now ) )
        {
            CDRNAckRanges nothing;
            CDRNDeliverySample sample;
            m_recovery.OnAcknowledged( now, nothing, sample );
            GetBudget().OnAcknowledged( m_connection, sample );
        }
        if ( m_recovery.TakePersistentLoss( now ) )
            GetBudget().OnPersistentLoss( m_connection, now );
    }
    GetBudget().SetActive( m_connection, now, HasQueuedOutput() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::OnPathChanged( UInt64 now )
{GUCEF_TRACE;

    m_recovery.OnPathChanged( now );
    if ( GUCEF_NULL == m_budget )
        m_ownBudget.OnPathChanged( now );
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::SetMaxPacketSize( UInt32 maxPacketSize )
{GUCEF_TRACE;

    m_plan.m_maxPacketSize = maxPacketSize;
    m_pacer.SetLimits( 0 != maxPacketSize ? maxPacketSize : DRN_DEFAULT_DATAGRAM_SIZE, PulseUs );
    if ( GUCEF_NULL != GetBudget().GetController() )
        GetBudget().GetController()->SetPacketSize( maxPacketSize );
}

/*-------------------------------------------------------------------------*/

UInt64
CControlledLinkSender::GetNextTime( UInt64 now ) const
{GUCEF_TRACE;

    UInt64 next = m_plan.m_transportIsReliable ? DRN_TIME_NEVER : m_recovery.GetNextTime();
    if ( HasSendableOutput() && m_recovery.GetBytesInFlight() < GetBudget().GetMaxBytesInFlight( m_connection ) )
    {
        UInt64 credit = m_pacer.GetNextTime( 1 );
        if ( credit < next )
            next = credit;
    }
    return next > now ? next : now;
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkSender::GetLastSequence( void ) const
{GUCEF_TRACE;

    return m_lastSequence;
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkSender::WasSentAt( UInt32 /* sequence */, UInt64 /* sendTime */ ) const
{GUCEF_TRACE;

    // it takes part in no handshake
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkSender::GetNextSequence( void ) const
{GUCEF_TRACE;

    return m_nextSequence;
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkSender::GetUnackedCount( void ) const
{GUCEF_TRACE;

    return m_unackedCount;
}

/*-------------------------------------------------------------------------*/

UInt64
CControlledLinkSender::GetBytesInFlight( void ) const
{GUCEF_TRACE;

    return m_recovery.GetBytesInFlight();
}

/*-------------------------------------------------------------------------*/

UInt64
CControlledLinkSender::GetSendRate( UInt64 now ) const
{GUCEF_TRACE;

    UInt64 rate = GetBudget().GetSendRate( m_connection, now );
    return rate < m_maxSendRate ? rate : m_maxSendRate;
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkSender::GetSmoothedRtt( void ) const
{GUCEF_TRACE;

    return m_recovery.GetSmoothedRtt();
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkSender::AddStats( CDRNLinkStats& stats ) const
{GUCEF_TRACE;

    stats.m_packetsSent += m_stats.m_packetsSent;
    stats.m_bytesSent += m_stats.m_bytesSent;
    stats.m_messagesSent += m_stats.m_messagesSent;
    stats.m_messagesResent += m_stats.m_messagesResent;
    stats.m_packetsAcked += m_stats.m_packetsAcked;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
