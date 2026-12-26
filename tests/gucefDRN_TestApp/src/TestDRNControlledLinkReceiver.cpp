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

#include "TestDRNControlledLinkReceiver.h"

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

CControlledLinkReceiver::CControlledLinkReceiver( void )
    : CIDRNLinkReceiver()
    , m_plan()
    , m_sender( GUCEF_NULL )
    , m_preAuthRestricted( false )
    , m_maxMessageSize( 0 )
    , m_limitViolation( CDRNLinkReliability::LIMIT_NONE )
    , m_window()
    , m_received()
    , m_acknowledged()
    , m_ordered()
    , m_unordered()
    , m_anySequenced( false )
    , m_newestSequenced( 0 )
    , m_newestSendTime( 0 )
    , m_newestReceiveTime( 0 )
    , m_plainReceived( 0 )
    , m_owedPackets( 0 )
    , m_owedSince( 0 )
    , m_rangesPayload()
    , m_stats()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CControlledLinkReceiver::~CControlledLinkReceiver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::Reset( UInt64 /* now */, const CDRNLinkPlan& plan, CIDRNLinkSender& sender )
{GUCEF_TRACE;

    m_plan = plan;
    m_sender = &sender;
    m_limitViolation = CDRNLinkReliability::LIMIT_NONE;
    m_window.Reset();
    m_received.Clear();
    m_acknowledged.Clear();
    m_ordered.Reset( DRN_RELIABLE_LANE_WINDOW, 1, 0 );
    m_unordered.Reset();
    m_anySequenced = false;
    m_newestSequenced = 0;
    m_newestSendTime = 0;
    m_newestReceiveTime = 0;
    m_plainReceived = 0;
    m_owedPackets = 0;
    m_owedSince = 0;
    m_stats.Clear();
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::ApplyPlan( const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_plan = plan;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::SetPreAuthRestricted( bool restricted )
{GUCEF_TRACE;

    m_preAuthRestricted = restricted;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::SetReceiveLimits( UInt32 maxMessageSize, UInt32 /* maxFragmentGroups */, UInt32 /* maxFragmentBytes */ )
{GUCEF_TRACE;

    m_maxMessageSize = maxMessageSize;
}

/*-------------------------------------------------------------------------*/

CDRNLinkReliability::TLimitViolation
CControlledLinkReceiver::GetLimitViolation( void ) const
{GUCEF_TRACE;

    return m_limitViolation;
}

/*-------------------------------------------------------------------------*/

/** Whether a packet can be taken as a whole, before anything of it is */
CDRNLinkReliability::TPacketResult
CControlledLinkReceiver::Check( const CDRNWireReader& messages, UInt8 packetKind, bool& hasRanges, bool& wantsAck )
{GUCEF_TRACE;

    CDRNWireReader reader( messages );
    while ( reader.GetRemaining() > 0 )
    {
        CDRNMessageView message;
        if ( !CDRNPacketCodec::ReadMessage( reader, message ) )
            return CDRNLinkReliability::PACKET_MALFORMED;
        bool isLink = DRN_MSGCLASS_LINK == message.msgClass;
        if ( isLink && DRN_LINK_FRAGMENT == message.opcode )
            return m_preAuthRestricted ? CDRNLinkReliability::PACKET_REFUSED : CDRNLinkReliability::PACKET_MALFORMED;
        if ( m_preAuthRestricted && ( !isLink || DRN_LANE_RELIABLE_UNORDERED == message.lane || DRN_LANE_UNRELIABLE_SEQUENCED == message.lane ) )
            return CDRNLinkReliability::PACKET_REFUSED;
        if ( 0 != m_maxMessageSize && message.payloadSize > m_maxMessageSize )
        {
            m_limitViolation = CDRNLinkReliability::LIMIT_MESSAGE_SIZE;
            return CDRNLinkReliability::PACKET_LIMIT_EXCEEDED;
        }
        if ( isLink && DRN_LINK_ACK_RANGES == message.opcode )
        {
            CDRNWireReader ranges( message.payload, message.payloadSize );
            if ( hasRanges || DRN_PACKETKIND_AEAD != packetKind || !m_acknowledged.Read( ranges ) )
                return CDRNLinkReliability::PACKET_MALFORMED;
            hasRanges = true;
            continue;
        }
        if ( DRN_LANE_RELIABLE_ORDERED == message.lane && !m_plan.m_transportIsReliable &&
             CDRNReceiveGroups::RESULT_WINDOW_FULL == m_ordered.Check( 0, message.laneSequence, message.payloadSize ) )
            return CDRNLinkReliability::PACKET_WINDOW_FULL;
        if ( DRNIsReliableLane( message.lane ) || !( isLink && DRN_LINK_ECHO == message.opcode ) )
            wantsAck = true;
    }
    return CDRNLinkReliability::PACKET_ACCEPTED;
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkReceiver::Deliver( const CDRNMessageView& message, CIDRNLinkMessageSink& sink )
{GUCEF_TRACE;

    ++m_stats.m_messagesReceived;
    return sink.OnLinkMessage( message );
}

/*-------------------------------------------------------------------------*/

/** @return false when the sink wants no more of the packet */
bool
CControlledLinkReceiver::TakeMessage( const CDRNMessageView& message, UInt32 sequence, CIDRNLinkMessageSink& sink )
{GUCEF_TRACE;

    if ( DRN_LANE_UNRELIABLE_SEQUENCED == message.lane )
    {
        // newest only: nothing from a packet older than the newest one that delivered on this lane
        if ( m_anySequenced && DRNIsNewerSequence( m_newestSequenced, sequence ) )
        {
            ++m_stats.m_staleMessages;
            return true;
        }
        m_anySequenced = true;
        m_newestSequenced = sequence;
        return Deliver( message, sink );
    }
    if ( !DRNIsReliableLane( message.lane ) || m_plan.m_transportIsReliable )
        return Deliver( message, sink );

    if ( DRN_LANE_RELIABLE_UNORDERED == message.lane )
    {
        UInt32 gap = 0;
        CDRNSequenceWindow::TAcceptResult result = m_unordered.Accept( message.laneSequence, gap );
        if ( CDRNSequenceWindow::SEQUENCE_NEWEST == result || CDRNSequenceWindow::SEQUENCE_LATE == result )
            return Deliver( message, sink );
        ++m_stats.m_duplicateMessages;
        return true;
    }

    CDRNReceiveGroups::TResult result = m_ordered.Take( 0, message );
    if ( CDRNReceiveGroups::RESULT_DUPLICATE == result )
        ++m_stats.m_duplicateMessages;
    if ( CDRNReceiveGroups::RESULT_DELIVER != result )
        return true;
    if ( !Deliver( message, sink ) )
        return false;
    CDRNMessageView held;
    while ( m_ordered.TakeNext( 0, held ) )
        if ( !Deliver( held, sink ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CDRNLinkReliability::TPacketResult
CControlledLinkReceiver::ProcessPacket( UInt64 now                    ,
                                         const UInt8* packet           ,
                                         UInt32 packetSize             ,
                                         UInt8 packetKind              ,
                                         CIDRNLinkMessageSink& sink    ,
                                         CDRNPacketHeader& header      ,
                                         UInt32& lostBefore            ,
                                         UInt32& refusedMessages       )
{GUCEF_TRACE;

    lostBefore = 0;
    refusedMessages = 0;
    m_limitViolation = CDRNLinkReliability::LIMIT_NONE;
    if ( DRN_PACKETKIND_PLAIN == packetKind )
    {
        ++m_plainReceived;
        return CDRNLinkReliability::PACKET_REFUSED;
    }
    CDRNWireReader reader( packet, packetSize );
    if ( !CDRNPacketCodec::ReadHeader( reader, header ) )
        return CDRNLinkReliability::PACKET_MALFORMED;
    bool hasRanges = false;
    bool wantsAck = false;
    CDRNLinkReliability::TPacketResult check = Check( reader, packetKind, hasRanges, wantsAck );
    if ( CDRNLinkReliability::PACKET_ACCEPTED != check )
    {
        if ( CDRNLinkReliability::PACKET_REFUSED == check )
            ++m_stats.m_preAuthRefusedPackets;
        if ( CDRNLinkReliability::PACKET_WINDOW_FULL == check )
            ++m_stats.m_windowRefusedPackets;
        return check;
    }

    CDRNSequenceWindow::TAcceptResult accept = m_window.Accept( header.sequence, lostBefore );
    if ( CDRNSequenceWindow::SEQUENCE_DUPLICATE == accept )
    {
        ++m_stats.m_duplicatePackets;
        return CDRNLinkReliability::PACKET_DUPLICATE;
    }
    if ( CDRNSequenceWindow::SEQUENCE_TOO_OLD == accept )
    {
        ++m_stats.m_tooOldPackets;
        return CDRNLinkReliability::PACKET_TOO_OLD;
    }
    if ( CDRNSequenceWindow::SEQUENCE_NEWEST == accept )
    {
        m_newestSendTime = header.sendTime;
        m_newestReceiveTime = now;
        m_stats.m_packetsLost += lostBefore;
    }
    else
        lostBefore = 0;
    m_received.Insert( header.sequence );
    ++m_stats.m_packetsReceived;
    m_stats.m_bytesReceived += packetSize;
    if ( wantsAck && !m_plan.m_transportIsReliable && 0 == m_owedPackets++ )
        m_owedSince = now;

    bool acknowledges = hasRanges ? !m_acknowledged.IsEmpty() : 0 != header.ackSequence;
    if ( acknowledges && !m_sender->OnAcknowledged( now, header, hasRanges ? &m_acknowledged : GUCEF_NULL ) )
        return CDRNLinkReliability::PACKET_PROTOCOL_ERROR;

    while ( reader.GetRemaining() > 0 )
    {
        CDRNMessageView message;
        CDRNPacketCodec::ReadMessage( reader, message );
        message.packetKind = packetKind;
        if ( DRN_MSGCLASS_LINK == message.msgClass && DRN_LINK_ACK_RANGES == message.opcode )
            continue;
        if ( !TakeMessage( message, header.sequence, sink ) )
            break;
    }
    return CDRNLinkReliability::PACKET_ACCEPTED;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::EndPass( UInt64 /* now */, CIDRNLinkMessageSink& /* sink */ )
{GUCEF_TRACE;

    // nothing is collected
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkReceiver::IsAckOwed( void ) const
{GUCEF_TRACE;

    return 0 != m_owedPackets;
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkReceiver::IsAckDue( UInt64 now ) const
{GUCEF_TRACE;

    return now >= GetNextAckTime();
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkReceiver::IsAckDueWithinPass( UInt64 now ) const
{GUCEF_TRACE;

    return now >= GetNextAckTime();
}

/*-------------------------------------------------------------------------*/

UInt64
CControlledLinkReceiver::GetNextAckTime( void ) const
{GUCEF_TRACE;

    if ( 0 == m_owedPackets )
        return DRN_TIME_NEVER;
    bool enough = 0 != m_plan.m_ackEveryPackets && m_owedPackets >= m_plan.m_ackEveryPackets;
    return enough ? m_owedSince : m_owedSince + m_plan.m_ackDelayUs;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::FillHeader( UInt64 now, CDRNPacketHeader& header ) const
{GUCEF_TRACE;

    if ( m_received.IsEmpty() )
        return;
    m_received.GetForHeader( header.ackSequence, header.ackBits );
    header.echoTime = m_newestSendTime;
    header.echoHold = now > m_newestReceiveTime ? now - m_newestReceiveTime : 0;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::SetAckDelay( UInt64 now )
{GUCEF_TRACE;

    UInt64 hold = now > m_newestReceiveTime ? now - m_newestReceiveTime : 0;
    m_received.SetAckDelay( hold < GUCEF_UINT32MAX ? (UInt32) hold : GUCEF_UINT32MAX );
    m_received.SetPlainReceived( m_plainReceived );
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkReceiver::GetAckRangesSize( UInt64 now )
{GUCEF_TRACE;

    if ( m_plan.m_transportIsReliable || !m_plan.HasFeature( DRN_FEATURE_ACK_RANGES ) || !m_received.ExceedsHeader() )
        return 0;
    SetAckDelay( now );
    return CDRNPacketCodec::GetMessageSize( DRN_LINK_ACK_RANGES, DRN_LANE_UNRELIABLE, 0, m_received.GetEncodedSize() );
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::WriteAckRanges( UInt64 now, CDRNWireWriter& writer )
{GUCEF_TRACE;

    SetAckDelay( now );
    CDRNWireWriter payload( m_rangesPayload );
    m_received.Write( payload );
    CDRNPacketCodec::WriteMessage( writer, DRN_MSGCLASS_LINK, DRN_LINK_ACK_RANGES, DRN_LANE_UNRELIABLE, 0, m_rangesPayload.GetConstBufferPtr(), payload.GetOffset() );
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::OnAckSent( UInt64 /* now */ )
{GUCEF_TRACE;

    m_owedPackets = 0;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::SetAckConditions( bool /* isUrgent */, UInt64 /* bytesPerSecond */ )
{GUCEF_TRACE;

    // the values of the plan are all it goes by
}

/*-------------------------------------------------------------------------*/

bool
CControlledLinkReceiver::TakeAckWait( UInt64 /* now */, UInt32& /* waitUs */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkReceiver::GetPeerAckWait( void ) const
{GUCEF_TRACE;

    return CDRNLinkReliability::DefaultAckWait;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::AwaitProtected( void )
{GUCEF_TRACE;

    // it takes part in no handshake
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::ForgetUnprotected( UInt64 /* now */ )
{GUCEF_TRACE;

    // it takes part in no handshake
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkReceiver::GetOpenFragmentGroups( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CControlledLinkReceiver::GetOpenFragmentBytes( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

void
CControlledLinkReceiver::AddStats( CDRNLinkStats& stats ) const
{GUCEF_TRACE;

    stats.m_packetsReceived += m_stats.m_packetsReceived;
    stats.m_bytesReceived += m_stats.m_bytesReceived;
    stats.m_messagesReceived += m_stats.m_messagesReceived;
    stats.m_packetsLost += m_stats.m_packetsLost;
    stats.m_duplicatePackets += m_stats.m_duplicatePackets;
    stats.m_tooOldPackets += m_stats.m_tooOldPackets;
    stats.m_staleMessages += m_stats.m_staleMessages;
    stats.m_duplicateMessages += m_stats.m_duplicateMessages;
    stats.m_preAuthRefusedPackets += m_stats.m_preAuthRefusedPackets;
    stats.m_windowRefusedPackets += m_stats.m_windowRefusedPackets;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
