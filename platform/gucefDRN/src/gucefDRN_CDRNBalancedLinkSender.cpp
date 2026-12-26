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
#include <new>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNDELIVERYSAMPLE_H
#include "gucefDRN_CDRNDeliverySample.h"
#define GUCEF_DRN_CDRNDELIVERYSAMPLE_H
#endif /* GUCEF_DRN_CDRNDELIVERYSAMPLE_H ? */

#ifndef GUCEF_DRN_CDRNGLOBAL_H
#include "gucefDRN_CDRNGlobal.h"
#define GUCEF_DRN_CDRNGLOBAL_H
#endif /* GUCEF_DRN_CDRNGLOBAL_H ? */

#ifndef GUCEF_DRN_CDRNPACKETCODEC_H
#include "gucefDRN_CDRNPacketCodec.h"
#define GUCEF_DRN_CDRNPACKETCODEC_H
#endif /* GUCEF_DRN_CDRNPACKETCODEC_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_DRN_CIDRNLINKRECEIVER_H
#include "gucefDRN_CIDRNLinkReceiver.h"
#define GUCEF_DRN_CIDRNLINKRECEIVER_H
#endif /* GUCEF_DRN_CIDRNLINKRECEIVER_H ? */

#include "gucefDRN_CDRNBalancedLinkSender.h"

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

static const UInt32 NoMessage = GUCEF_UINT32MAX;

/** Upper bound of the size of the FRAGMENT header in front of the bytes of a fragment */
static const UInt32 FragmentHeaderMaxSize = 5 + 5 + 5 + 5 + 5 + 1 + 5;

/** The most a packet of a stream holds */
static const UInt32 MaxStreamBodySize = DRN_MAX_STREAM_PACKET_SIZE - DRN_MAX_PACKET_HEADER_SIZE - DRN_PACKET_PROTECTION_OVERHEAD;

/** Messages of a stream share a packet up to this size, so that an urgent one has little before it. A larger one goes alone */
static const UInt32 StreamPacketBodySize = 16 * 1024;

/** Little memory for a handshake, of which a node may have many, and more for a working link */
static const UInt32 InitialSentCount = 16;
static const UInt32 WorkingSentCount = 256;
static const UInt32 InitialPartsPerPacket = 8;
static const UInt32 WorkingRepairs = 128;

/** Payloads up to this size are kept apart from larger ones: buffers are used again for messages of their own sort */
static const UInt32 SmallPayloadSize = 2048;

/** Of the buffers of either sort so many bytes are kept for later */
static const UInt64 MaxFreeBytes = 4 * 1024 * 1024;

/** What files leave of the window of the unordered lane for others: a lane sequence that is lost holds it for a round trip */
static const UInt32 WindowBesideFiles = 128;

/** Limits of the time that passes are apart: credit grows over so much, and in a longer pause no further */
static const UInt32 UsualPassIntervalUs = 5000;
static const UInt32 LeastPassIntervalUs = 1000;
static const UInt32 MostPassIntervalUs = 50000;

/** The longest time that both ends together are believed to need until an acknowledgement has its effect */
static const UInt32 MostEndsWaitUs = 200000;

/** Packets of the peer that leave this close to each other left in one pass */
static const UInt32 LeastPauseUs = 500;

static const UInt64 OneSecondUs = 1000000;

/** Limits of the bytes of files that wait for their turn: enough for so many passes at the rate of the path */
static const UInt32 PassesOfFiles = 2;
static const UInt32 LeastWaitingFileBytes = 128 * 1024;
static const UInt32 MostWaitingFileBytes = 4 * 1024 * 1024;

/** Sequences are left out after so many packets with files, and up to as many again and again */
static const UInt32 LeastSkipInterval = 256;
static const UInt32 SkipIntervalSpread = 768;

/** The least rate ends after so many windows in a row in which more than a quarter is lost, and comes back when less than a tenth is */
static const UInt64 LossWindowUs = 1000000;
static const UInt32 LossWindowsToEnd = 5;

/** What a stream may take is told as a rate: this many times what there is room for in its transport */
static const UInt32 StreamPassesPerSecond = 200;

/** For so long after something was held back an older peer is asked to acknowledge unreliable messages as well */
static const UInt64 HeldBackUs = 200000;

/** For so long after the last of them left files and other messages count as going beside each other, and the part of the allowed queue left then */
static const UInt64 MixedHoldUs = 1000000;
static const UInt32 MixedQueuePart = 2;

/** Packets that nobody acknowledges, of a full one's size, before an encrypted one goes that asks for an acknowledgement */
static const UInt32 PublicPacketsPerEcho = 4;

/** When unreliable messages of a queue waited longer than this all the time for MaxUnreliableWaitUs more come than can leave: then none waits longer */
static const UInt32 FreshUnreliableWaitUs = 50000;

/** For so long nothing goes that is as large as what the channel refused */
static const UInt64 RefusedWaitUs = 1000000;

/** For so long a peer may acknowledge what others sent it before the keys, and with it nothing of this end */
static const UInt64 MostForeignAcksUs = 2000000;

/** The header of a packet names no sequence that is further back than this */
static const UInt32 HeaderSpan = 32;

/** The room a DRN_LINK_ECHO on a reliable lane takes at most */
static const UInt32 ReliableEchoSize = 1 + 1 + 1 + 5 + 1;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::CPart::CPart( void )
    : laneSequence( 0 )
    , packetSequence( 0 )
    , state( PART_WAITING )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::CMessage::CMessage( void )
    : serial( 0 )
    , next( NoMessage )
    , order( 0 )
    , lane( 0 )
    , msgClass( 0 )
    , packetKind( DRN_PACKETKIND_AEAD )
    , queue( 0 )
    , opcode( 0 )
    , group( 0 )
    , partSize( 0 )
    , partsSent( 0 )
    , partsAcknowledged( 0 )
    , keptBytes( 0 )
    , payload()
    , parts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::CSentPacket::CSentPacket( void )
    : sequence( 0 )
    , sendTime( 0 )
    , isAwaited( false )
    , parts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::CPartQueue::CPartQueue( void )
    : m_parts()
    , m_first( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::CPartQueue::Clear( void )
{GUCEF_TRACE;

    m_parts.clear();
    m_first = 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::CPartQueue::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_first >= m_parts.size();
}

/*-------------------------------------------------------------------------*/

const CDRNBalancedLinkSender::CPartReference&
CDRNBalancedLinkSender::CPartQueue::GetFirst( void ) const
{GUCEF_TRACE;

    return m_parts[ m_first ];
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::CPartQueue::RemoveFirst( void )
{GUCEF_TRACE;

    ++m_first;
    if ( IsEmpty() )
        Clear();
    else
    if ( m_first >= 64 && m_first >= m_parts.size() / 2 )
    {
        m_parts.erase( m_parts.begin(), m_parts.begin() + m_first );
        m_first = 0;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::CPartQueue::Reserve( UInt32 parts )
{GUCEF_TRACE;

    m_parts.reserve( parts );
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::CPartQueue::Add( const CPartReference& reference )
{GUCEF_TRACE;

    m_parts.push_back( reference );
}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::CMessageQueue::CMessageQueue( void )
    : first( NoMessage )
    , last( NoMessage )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::CUnreliableQueue::CUnreliableQueue( void )
    : bytes()
    , entries()
    , firstEntry( 0 )
    , firstByte( 0 )
    , unseen( 0 )
    , lateSince( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::CUnreliableQueue::Clear( void )
{GUCEF_TRACE;

    bytes.SetDataSize( 0 );
    entries.clear();
    firstEntry = 0;
    firstByte = 0;
    unseen = 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::CUnreliableQueue::IsEmpty( void ) const
{GUCEF_TRACE;

    return firstEntry >= entries.size();
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::CUnreliableQueue::RemoveFirst( void )
{GUCEF_TRACE;

    firstByte += entries[ firstEntry ].size;
    ++firstEntry;
    if ( unseen > entries.size() - firstEntry )
        --unseen;
    if ( IsEmpty() )
    {
        Clear();
        return;
    }

    // a queue that never gets empty moves up now and then
    UInt32 dataSize = bytes.GetDataSize();
    if ( firstByte >= 4096 && firstByte >= dataSize / 2 )
    {
        UInt8* data = static_cast< UInt8* >( bytes.GetBufferPtr() );
        memmove( data, data + firstByte, dataSize - firstByte );
        bytes.SetDataSize( dataSize - firstByte );
        entries.erase( entries.begin(), entries.begin() + firstEntry );
        firstEntry = 0;
        firstByte = 0;
    }
}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::CLaneWindow::CLaneWindow( void )
    : next( 0 )
    , floor( 0 )
{GUCEF_TRACE;

    memset( acknowledged, 0, sizeof( acknowledged ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::CLaneWindow::Reset( void )
{GUCEF_TRACE;

    next = 0;
    floor = 0;
    memset( acknowledged, 0, sizeof( acknowledged ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::CLaneWindow::Acknowledge( UInt32 laneSequence )
{GUCEF_TRACE;

    UInt32 place = laneSequence % DRN_RELIABLE_LANE_WINDOW;
    acknowledged[ place / 32 ] |= 1u << ( place % 32 );
    while ( floor != next )
    {
        place = floor % DRN_RELIABLE_LANE_WINDOW;
        UInt32 bit = 1u << ( place % 32 );
        if ( 0 == ( acknowledged[ place / 32 ] & bit ) )
            break;
        acknowledged[ place / 32 ] &= ~bit;
        ++floor;
    }
}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::CLaneShares::CLaneShares( void )
    : position( 0 )
{GUCEF_TRACE;

    memset( served, 0, sizeof( served ) );
}

/*-------------------------------------------------------------------------*/

/** What did not wait saves nothing up but a packet */
UInt64
CDRNBalancedLinkSender::CLaneShares::GetServed( UInt32 source, UInt32 packetSize ) const
{GUCEF_TRACE;

    const UInt64 least = position > packetSize ? position - packetSize : 0;
    return served[ source ] > least ? served[ source ] : least;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::CLaneShares::OnSent( UInt32 source, UInt32 size, UInt32 packetSize )
{GUCEF_TRACE;

    const UInt64 before = GetServed( source, packetSize );
    position = before > position ? before : position;
    served[ source ] = before + size;
}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::CCandidate::CCandidate( void )
    : source( SOURCE_NONE )
    , queue( 0 )
    , packetKind( DRN_PACKETKIND_AEAD )
    , size( 0 )
    , order( 0 )
    , share( SOURCE_NONE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::CDRNBalancedLinkSender( void )
    : CIDRNLinkSender()
    , m_receiver( GUCEF_NULL )
    , m_linkEpoch( 0 )
    , m_now( 0 )
    , m_plan()
    , m_transportIsReliable( false )
    , m_isOperational( false )
    , m_isClosing( false )
    , m_areAcksAuthenticated( false )
    , m_peerHasRanges( false )
    , m_maxPacketSize( 0 )
    , m_recovery()
    , m_pacer()
    , m_scheduler()
    , m_ownBudget()
    , m_ownConnection( 0 )
    , m_budget( GUCEF_NULL )
    , m_connection( 0 )
    , m_maxSendRate( DRN_UNLIMITED )
    , m_peerAckWaitUs( 0 )
    , m_passTime( 0 )
    , m_passIntervalUs( UsualPassIntervalUs )
    , m_answeredTime( 0 )
    , m_answeredRttUs( 0 )
    , m_endsWaitUs( 0 )
    , m_ownWaitUs( 0 )
    , m_peerWaitUs( 0 )
    , m_peerPauseUs( 0 )
    , m_peerSendTime( 0 )
    , m_newestAnswered( 0 )
    , m_newestInAnswer( 0 )
    , m_firstAnswered( 0 )
    , m_lastAnswered( 0 )
    , m_answeredCount( 0 )
    , m_isBehindOthers( false )
    , m_latencyTime( 0 )
    , m_fileTime( 0 )
    , m_isQueueReduced( false )
    , m_heldBackTime( 0 )
    , m_messages()
    , m_nextSerial( 1 )
    , m_freeSmall()
    , m_freeLarge()
    , m_freePlaces()
    , m_freeSmallBytes( 0 )
    , m_freeLargeBytes( 0 )
    , m_nextOrder( 1 )
    , m_nextFragmentGroup( 1 )
    , m_ordered()
    , m_freshCount( 0 )
    , m_unreliableCount( 0 )
    , m_lostParts( 0 )
    , m_awaitedParts( 0 )
    , m_keptParts( 0 )
    , m_keptBytes( 0 )
    , m_unreliableBytes( 0 )
    , m_expiredMessages( 0 )
    , m_sent()
    , m_oldestAwaited( 1 )
    , m_packetParts()
    , m_packetLatencyBytes( 0 )
    , m_isShort( false )
    , m_packetHasFiles( false )
    , m_packetWantsAck( false )
    , m_nextSequence( 1 )
    , m_lastSequence( 0 )
    , m_nextPlainSequence( 1 )
    , m_isLastPlain( false )
    , m_isLastAckWanted( false )
    , m_untilSkip( 0 )
    , m_probesDue( 0 )
    , m_probeFrom( 1 )
    , m_datagram()
    , m_headerRanges()
    , m_publicBytes( 0 )
    , m_refused()
    , m_refusedUntil( 0 )
    , m_refusedSize( GUCEF_UINT32MAX )
    , m_firstProtected( 1 )
    , m_isPeerWindowOwn( false )
    , m_foreignAcksSince( 0 )
    , m_lastHeaderSize( 0 )
    , m_lastBodySize( 0 )
    , m_peerAllowance()
    , m_heldGroups()
    , m_packetMessages( 0 )
    , m_leastPacer()
    , m_isLeastRateOff( false )
    , m_lossWindowTime( 0 )
    , m_lossWindowAcknowledged( 0 )
    , m_lossWindowLost( 0 )
    , m_lossWindowsBad( 0 )
    , m_stats()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::~CDRNBalancedLinkSender()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::Clear( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_messages.size(); ++i )
        GUCEF_DELETE m_messages[ i ];
    m_messages.clear();
    m_freeSmall.clear();
    m_freeLarge.clear();
    m_freePlaces.clear();
    m_freeSmallBytes = 0;
    m_freeLargeBytes = 0;
    m_heldGroups.clear();
    m_refused.Clear();
    m_ordered = CMessageQueue();
    for ( UInt32 q=0; q<QueueCount; ++q )
    {
        m_orderedCount[ q ] = 0;
        m_waitingCount[ q ] = 0;
        for ( UInt32 k=0; k<DRN_PACKETKIND_COUNT; ++k )
        {
            m_unordered[ q ][ k ] = CMessageQueue();
            m_repairs[ q ][ k ].Clear();
            m_unreliable[ q ][ k ].Clear();
        }
    }
    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
        m_queuedBytes[ i ] = 0;
    m_lanes[ 0 ].Reset();
    m_lanes[ 1 ].Reset();
    m_freshCount = 0;
    m_unreliableCount = 0;
    m_lostParts = 0;
    m_awaitedParts = 0;
    m_keptParts = 0;
    m_keptBytes = 0;
    m_unreliableBytes = 0;
    m_sent.clear();
    m_packetParts.clear();
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::Reset( UInt64 now, UInt64 linkEpoch, const CDRNLinkPlan& plan, CIDRNLinkReceiver& receiver, const CIDRNLatencyMeter& /* meter */ )
{GUCEF_TRACE;

    m_transportIsReliable = plan.m_transportIsReliable;
    CIDRNCongestionControllerPtr controller( CDRNGlobal::Instance()->GetCongestionControllerFactory().Create( plan.m_controller ) );
    if ( controller.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNBalancedLinkSender: There is no congestion controller \"" << plan.m_controller << "\"" );
        return false;
    }
    controller->Start( now, plan );

    Clear();
    m_receiver = &receiver;
    m_linkEpoch = linkEpoch;
    m_now = now;
    m_isOperational = false;
    m_isClosing = false;
    m_areAcksAuthenticated = false;
    m_maxPacketSize = plan.m_maxPacketSize;
    m_ownBudget.Reset( controller );
    m_ownConnection = m_ownBudget.AddConnection( plan.m_priority, plan.m_maxBytesPerSecond, plan.m_allowedQueueUs, true );
    m_budget = GUCEF_NULL;
    m_connection = m_ownConnection;
    m_maxSendRate = DRN_UNLIMITED;

    m_passTime = 0;
    m_passIntervalUs = UsualPassIntervalUs;
    m_answeredTime = 0;
    m_answeredRttUs = 0;
    m_endsWaitUs = 0;
    m_isBehindOthers = false;
    m_latencyTime = 0;
    m_fileTime = 0;
    m_isQueueReduced = false;
    m_heldBackTime = 0;
    m_nextOrder = 1;
    m_nextFragmentGroup = 1;
    m_expiredMessages = 0;

    m_nextSequence = 0 != plan.m_firstSequence ? plan.m_firstSequence : 1;
    m_newestAnswered = m_nextSequence - 1;
    m_answeredCount = 0;
    m_ownWaitUs = 0;
    m_peerWaitUs = 0;
    m_peerPauseUs = 0;
    m_peerSendTime = 0;
    m_lastSequence = 0;
    m_nextPlainSequence = 1;
    m_isLastPlain = false;
    m_isLastAckWanted = false;
    m_untilSkip = 0;
    m_probesDue = 0;
    m_oldestAwaited = m_nextSequence;
    m_probeFrom = m_nextSequence;
    if ( !m_transportIsReliable )
    {
        m_sent.resize( InitialSentCount );
        for ( size_t i=0; i<m_sent.size(); ++i )
            m_sent[ i ].parts.reserve( InitialPartsPerPacket );
        m_packetParts.reserve( InitialPartsPerPacket );
    }

    m_peerAckWaitUs = receiver.GetPeerAckWait();
    m_recovery.Reset( m_nextSequence, m_peerAckWaitUs + UsualPassIntervalUs, plan.m_minRetransmitTimeoutUs );
    m_scheduler.Reset();
    m_pacer.Reset( now, GetLinePacketSize(), plan.m_initialPackets, UsualPassIntervalUs );
    m_leastPacer.Reset( now, GetLinePacketSize(), DRN_MIN_PACKETS_PER_ROUND, UsualPassIntervalUs );
    m_peerAllowance.Reset( now, plan );
    m_packetMessages = 0;
    m_publicBytes = 0;
    m_refusedUntil = 0;
    m_refusedSize = GUCEF_UINT32MAX;
    m_firstProtected = m_nextSequence;
    m_isPeerWindowOwn = false;
    m_foreignAcksSince = 0;
    m_lastHeaderSize = 0;
    m_lastBodySize = 0;
    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
        m_shares[ i ] = CLaneShares();
    m_isLeastRateOff = false;
    m_lossWindowTime = now;
    m_lossWindowAcknowledged = 0;
    m_lossWindowLost = 0;
    m_lossWindowsBad = 0;
    m_stats.Clear();
    ApplyPlan( plan );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::ApplyPlan( const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_plan = plan;
    m_peerHasRanges = !m_transportIsReliable && plan.HasFeature( DRN_FEATURE_ACK_RANGES );
    m_peerAllowance.SetGroupLimits( plan );
    m_recovery.SetTimes( m_peerAckWaitUs + UsualPassIntervalUs, plan.m_minRetransmitTimeoutUs );
    if ( m_isOperational )
        m_recovery.SetProbing( plan.m_maxProbeIntervalUs, plan.m_probeFromOldest, plan.m_steadyProbingUs );
    else
        m_recovery.SetProbing( 0, false, 0 );
    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
        m_scheduler.SetWeight( i, plan.m_classWeights[ i ] );
    if ( GUCEF_NULL != m_ownBudget.GetController() )
        m_ownBudget.GetController()->ApplyPlan( plan );
    m_ownBudget.SetConnectionLimits( m_ownConnection, plan.m_maxBytesPerSecond, m_isQueueReduced ? plan.m_allowedQueueUs / MixedQueuePart : plan.m_allowedQueueUs );
    if ( GUCEF_NULL != m_budget )
        m_budget->SetConnectionLimits( m_connection, plan.m_maxBytesPerSecond, plan.m_allowedQueueUs );
    ApplyPacketSize();
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::ApplyPacketSize( void )
{GUCEF_TRACE;

    SetPacerLimits();
    if ( GUCEF_NULL != GetBudget().GetController() )
        GetBudget().GetController()->SetPacketSize( GetLinePacketSize() );
}

/*-------------------------------------------------------------------------*/

/** Credit has to last from one pass to the next one, with a quarter to spare */
void
CDRNBalancedLinkSender::SetPacerLimits( void )
{GUCEF_TRACE;

    UInt32 pulseUs = m_passIntervalUs + m_passIntervalUs / 4;
    m_pacer.SetLimits( GetLinePacketSize(), pulseUs );
    m_leastPacer.SetLimits( GetLinePacketSize(), pulseUs );
}

/*-------------------------------------------------------------------------*/

/** A budget that is shared sees to it itself: there others go first by their priority */
void
CDRNBalancedLinkSender::UpdateAllowedQueue( UInt64 now )
{GUCEF_TRACE;

    bool isMixed = 0 != m_fileTime && now < m_fileTime + MixedHoldUs && 0 != m_latencyTime && now < m_latencyTime + MixedHoldUs;
    if ( isMixed == m_isQueueReduced )
        return;
    m_isQueueReduced = isMixed;
    m_ownBudget.SetConnectionLimits( m_ownConnection, m_plan.m_maxBytesPerSecond, isMixed ? m_plan.m_allowedQueueUs / MixedQueuePart : m_plan.m_allowedQueueUs );
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::SetOperational( bool isOperational )
{GUCEF_TRACE;

    if ( isOperational == m_isOperational )
        return;
    m_isClosing = !isOperational;
    m_isOperational = isOperational;

    if ( isOperational && !m_transportIsReliable )
    {
        while ( m_sent.size() < WorkingSentCount )
            GrowSent();
        m_recovery.Reserve( WorkingSentCount );
        m_datagram.SetBufferSize( DRN_MAX_PACKET_HEADER_SIZE + GetBodyBudget(), false );
        for ( UInt32 i=DRN_SENDCLASS_INTERACTIVE; i<DRN_SENDCLASS_COUNT; ++i )
            m_repairs[ i ][ DRN_PACKETKIND_AEAD ].Reserve( WorkingRepairs );
    }

    // the few packets of the handshake and of the closing keep their pace: both have a deadline of their own
    if ( isOperational )
        m_recovery.SetProbing( m_plan.m_maxProbeIntervalUs, m_plan.m_probeFromOldest, m_plan.m_steadyProbingUs );
    else
        m_recovery.SetProbing( 0, false, 0 );
}

/*-------------------------------------------------------------------------*/

CDRNPathBudget&
CDRNBalancedLinkSender::GetBudget( void )
{GUCEF_TRACE;

    return GUCEF_NULL != m_budget ? *m_budget : m_ownBudget;
}

/*-------------------------------------------------------------------------*/

const CDRNPathBudget&
CDRNBalancedLinkSender::GetBudget( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_budget ? *m_budget : m_ownBudget;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::SetPathBudget( CDRNPathBudget* budget, UInt32 connection )
{GUCEF_TRACE;

    m_budget = budget;
    m_connection = GUCEF_NULL != budget ? connection : m_ownConnection;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::SetMaxSendRate( UInt64 maxBytesPerSecond )
{GUCEF_TRACE;

    m_maxSendRate = maxBytesPerSecond;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::OnTransportQueue( UInt64 now, UInt32 queuedBytes )
{GUCEF_TRACE;

    if ( GUCEF_NULL != GetBudget().GetController() )
        GetBudget().GetController()->OnTransportQueue( now, queuedBytes );
}

/*-------------------------------------------------------------------------*/

/** What the messages of a packet take at most */
UInt32
CDRNBalancedLinkSender::GetBodyBudget( void ) const
{GUCEF_TRACE;

    if ( m_transportIsReliable )
        return StreamPacketBodySize;
    if ( m_maxPacketSize <= DRN_MAX_PACKET_HEADER_SIZE + DRN_MAX_MESSAGE_HEADER_SIZE + FragmentHeaderMaxSize + 16 )
        return 512;
    return m_maxPacketSize - DRN_MAX_PACKET_HEADER_SIZE;
}

/*-------------------------------------------------------------------------*/

/** What a full packet takes on the line */
UInt32
CDRNBalancedLinkSender::GetLinePacketSize( void ) const
{GUCEF_TRACE;

    return ( m_transportIsReliable || 0 == m_maxPacketSize ? DRN_DEFAULT_DATAGRAM_SIZE : m_maxPacketSize ) + m_plan.m_packetOverhead;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::NoteTime( UInt64 now )
{GUCEF_TRACE;

    if ( now > m_now )
        m_now = now;
}

/*-------------------------------------------------------------------------*/

template< class TVector >
static void
ReserveUpTo( TVector& entries, size_t count )
{GUCEF_TRACE;

    if ( entries.capacity() < count )
        entries.reserve( count );
}

/*-------------------------------------------------------------------------*/

/** So that one more entry needs no memory */
template< class TVector >
static void
ReserveOneMore( TVector& entries )
{GUCEF_TRACE;

    if ( entries.size() == entries.capacity() )
        entries.reserve( entries.empty() ? 16 : 2 * entries.size() );
}

/*-------------------------------------------------------------------------*/

/**
 *  An object for a message, with room for its payload
 *  @throw std::bad_alloc without memory: nothing was taken then
 */
UInt32
CDRNBalancedLinkSender::AllocateMessage( UInt32 payloadSize )
{GUCEF_TRACE;

    TIndexVector& available = payloadSize <= SmallPayloadSize ? m_freeSmall : m_freeLarge;
    if ( available.empty() )
    {
        if ( m_freePlaces.empty() )
        {
            // whatever is noted of a message later has its room from here on: nothing fails when it is released
            if ( m_messages.size() == m_messages.capacity() )
                m_messages.reserve( m_messages.empty() ? 64 : 2 * m_messages.size() );
            ReserveUpTo( m_freeSmall, m_messages.capacity() );
            ReserveUpTo( m_freeLarge, m_messages.capacity() );
            ReserveUpTo( m_freePlaces, m_messages.capacity() );
            m_messages.push_back( GUCEF_NULL );
            m_freePlaces.push_back( (UInt32) m_messages.size() - 1 );
        }
        m_messages[ m_freePlaces.back() ] = GUCEF_NEW CMessage();
        available.push_back( m_freePlaces.back() );
        m_freePlaces.pop_back();
    }
    const UInt32 index = available.back();
    CMessage& message = *m_messages[ index ];
    UInt64& freeBytes = &available == &m_freeLarge ? m_freeLargeBytes : m_freeSmallBytes;
    const UInt32 sizeBefore = message.payload.GetBufferSize();
    UInt32 room = 64;
    while ( room < payloadSize )
        room *= 2;
    if ( sizeBefore < room && !message.payload.SetBufferSize( room ) )
        throw std::bad_alloc();
    available.pop_back();
    freeBytes -= sizeBefore;
    message.serial = m_nextSerial++;
    message.next = NoMessage;
    message.partSize = 0;
    message.partsSent = 0;
    message.partsAcknowledged = 0;
    message.keptBytes = 0;
    message.parts.clear();
    return index;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::ReleaseMessage( UInt32 index )
{GUCEF_TRACE;

    CMessage& message = *m_messages[ index ];
    message.serial = m_nextSerial++;
    if ( 0 != message.partSize && message.partsSent > 0 )
        CompleteGroup( message );
    m_keptBytes -= message.keptBytes;
    m_keptParts -= (UInt32) message.parts.size();
    message.parts.clear();

    UInt32 bufferSize = message.payload.GetBufferSize();
    UInt64& freeBytes = bufferSize > SmallPayloadSize ? m_freeLargeBytes : m_freeSmallBytes;
    if ( freeBytes + bufferSize <= MaxFreeBytes )
    {
        freeBytes += bufferSize;
        ( bufferSize > SmallPayloadSize ? m_freeLarge : m_freeSmall ).push_back( index );
        return;
    }
    GUCEF_DELETE m_messages[ index ];
    m_messages[ index ] = GUCEF_NULL;
    m_freePlaces.push_back( index );
}

/*-------------------------------------------------------------------------*/

/** All parts are acknowledged. On the ordered lane the peer joins them only when it has everything before them: until then they count */
void
CDRNBalancedLinkSender::CompleteGroup( const CMessage& message )
{GUCEF_TRACE;

    CHeldGroup group;
    group.lastLaneSequence = message.parts.back().laneSequence;
    group.payloadSize = message.payload.GetDataSize();
    group.parts = (UInt32) message.parts.size();
    const bool isOrdered = DRN_LANE_RELIABLE_ORDERED == message.lane;
    if ( isOrdered && (Int32) ( m_lanes[ message.lane ].floor - group.lastLaneSequence ) <= 0 )
        m_heldGroups.push_back( group );
    else
        m_peerAllowance.OnComplete( group.payloadSize, group.parts, isOrdered );
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::ReleaseHeldGroups( void )
{GUCEF_TRACE;

    const UInt32 floor = m_lanes[ DRN_LANE_RELIABLE_ORDERED ].floor;
    for ( size_t i=0; i<m_heldGroups.size(); )
    {
        if ( (Int32) ( floor - m_heldGroups[ i ].lastLaneSequence ) <= 0 )
        {
            ++i;
            continue;
        }
        m_peerAllowance.OnComplete( m_heldGroups[ i ].payloadSize, m_heldGroups[ i ].parts, true );
        m_heldGroups[ i ] = m_heldGroups.back();
        m_heldGroups.pop_back();
    }
}

/*-------------------------------------------------------------------------*/

/** Into how many parts a message that did not leave yet goes */
void
CDRNBalancedLinkSender::SplitMessage( CMessage& message )
{GUCEF_TRACE;

    UInt32 payloadSize = message.payload.GetDataSize();
    UInt32 count = 1;
    UInt32 partSize = 0;
    if ( !m_transportIsReliable && CDRNPacketCodec::GetMessageSize( message.opcode, message.lane, GUCEF_UINT32MAX, payloadSize ) > GetBodyBudget() )
    {
        partSize = GetBodyBudget() - DRN_MAX_MESSAGE_HEADER_SIZE - FragmentHeaderMaxSize;
        count = ( payloadSize + partSize - 1 ) / partSize;
    }

    // without memory the message stays as it is
    ReserveUpTo( message.parts, count );
    message.partSize = partSize;
    if ( 0 != partSize && 0 == message.group )
    {
        message.group = m_nextFragmentGroup++;
        if ( 0 == m_nextFragmentGroup )
            m_nextFragmentGroup = 1;
        ++m_stats.m_fragmentedMessages;
    }
    m_keptParts -= (UInt32) message.parts.size();
    message.parts.clear();
    message.parts.resize( count );
    m_keptParts += count;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::Append( CMessageQueue& queue, UInt32 index )
{GUCEF_TRACE;

    m_messages[ index ]->next = NoMessage;
    if ( NoMessage == queue.last )
        queue.first = index;
    else
        m_messages[ queue.last ]->next = index;
    queue.last = index;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::RemoveFirst( CMessageQueue& queue )
{GUCEF_TRACE;

    CMessage& message = *m_messages[ queue.first ];
    queue.first = message.next;
    if ( NoMessage == queue.first )
        queue.last = NoMessage;
    message.next = NoMessage;
}

/*-------------------------------------------------------------------------*/

/** @throw std::bad_alloc without memory: there is no message then */
UInt32
CDRNBalancedLinkSender::AddMessage( const CDRNOutgoingMessage& source, UInt8 packetKind )
{GUCEF_TRACE;

    UInt32 payloadSize = source.m_size1 + source.m_size2;
    UInt32 index = AllocateMessage( payloadSize );
    CMessage& message = *m_messages[ index ];
    message.order = m_nextOrder++;
    message.lane = source.m_lane;
    message.msgClass = source.m_msgClass;
    message.packetKind = packetKind;
    message.queue = (UInt8) ( source.m_sendClass + ( DRN_MSGCLASS_STREAM == source.m_msgClass ? DRN_SENDCLASS_COUNT : 0 ) );
    message.opcode = source.m_opcode;
    message.group = 0;
    message.payload.SetDataSize( payloadSize );
    if ( source.m_size1 > 0 )
        message.payload.CopyFrom( 0, source.m_size1, source.m_part1 );
    if ( source.m_size2 > 0 )
        message.payload.CopyFrom( source.m_size1, source.m_size2, source.m_part2 );
    message.keptBytes = CDRNPacketCodec::GetMessageSize( source.m_opcode, source.m_lane, m_lanes[ source.m_lane ].next, payloadSize );
    m_keptBytes += message.keptBytes;
    try
    {
        SplitMessage( message );
    }
    catch( const std::bad_alloc& )
    {
        ReleaseMessage( index );
        throw;
    }
    return index;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::FitsInQueue( UInt32 queueSize, UInt64 payloadSize )
{GUCEF_TRACE;

    return (UInt64) queueSize + payloadSize + DRN_MAX_MESSAGE_HEADER_SIZE <= MaxQueueSize;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::QueueMessage( const CDRNOutgoingMessage& message )
{GUCEF_TRACE;

    if ( message.m_lane >= DRN_LANE_COUNT || message.m_sendClass >= DRN_SENDCLASS_COUNT )
        return false;

    // what no receiver takes is not accepted: it would never arrive
    UInt64 payloadSize = (UInt64) message.m_size1 + message.m_size2;
    if ( payloadSize > GetMaxPayload( message.m_lane ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNBalancedLinkSender: Refused a message of " << payloadSize << " bytes on lane " << (UInt32) message.m_lane << ", the most is " << GetMaxPayload( message.m_lane ) );
        return false;
    }
    UInt64 waiting = m_transportIsReliable ? GetKeptBytes() : m_unreliableBytes;
    bool isReliable = DRNIsReliableLane( message.m_lane );
    if ( ( m_transportIsReliable || !isReliable ) && ( waiting > MaxQueueSize || !FitsInQueue( (UInt32) waiting, payloadSize ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNBalancedLinkSender: Refused a message of " << payloadSize << " bytes: " << waiting << " bytes wait already" );
        return false;
    }

    // PLAIN carries the unreliable lane only: anything else of a public item goes in MAC packets
    UInt8 packetKind = message.m_packetKind;
    if ( DRN_PACKETKIND_PLAIN == packetKind && DRN_LANE_UNRELIABLE != message.m_lane )
        packetKind = DRN_PACKETKIND_MAC;
    if ( packetKind >= DRN_PACKETKIND_COUNT )
        packetKind = DRN_PACKETKIND_AEAD;

    try
    {
        AcceptMessage( message, packetKind, (UInt32) payloadSize );
    }
    catch( const std::bad_alloc& )
    {
        return false;       // a line in the log takes memory as well
    }
    ++m_stats.m_messagesSent;
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  Its number on a lane is taken when it leaves, not here
 *  @throw std::bad_alloc without memory: the message is not accepted, and nothing else changed
 */
void
CDRNBalancedLinkSender::AcceptMessage( const CDRNOutgoingMessage& message, UInt8 packetKind, UInt32 payloadSize )
{GUCEF_TRACE;

    if ( DRNIsReliableLane( message.m_lane ) )
    {
        UInt32 index = AddMessage( message, packetKind );
        const CMessage& added = *m_messages[ index ];
        ++m_freshCount;
        m_queuedBytes[ message.m_sendClass ] += added.keptBytes;
        if ( DRN_LANE_RELIABLE_ORDERED == message.m_lane )
        {
            ++m_orderedCount[ added.queue ];
            Append( m_ordered, index );
        }
        else
        {
            ++m_waitingCount[ added.queue ];
            Append( m_unordered[ added.queue ][ packetKind ], index );
        }
        return;
    }

    UInt32 queueIndex = message.m_sendClass + ( DRN_MSGCLASS_STREAM == message.m_msgClass ? DRN_SENDCLASS_COUNT : 0 );
    CUnreliableQueue& queue = m_unreliable[ queueIndex ][ packetKind ];
    CUnreliableQueue::CEntry entry;
    entry.time = 0;
    entry.size = CDRNPacketCodec::GetMessageSize( message.m_opcode, message.m_lane, 0, payloadSize );
    MakeRoom( queue.bytes, queue.bytes.GetDataSize() + entry.size );
    ReserveOneMore( queue.entries );
    entry.order = m_nextOrder++;
    CDRNWireWriter writer( queue.bytes, queue.bytes.GetDataSize() );
    writer.WriteUInt8( message.m_msgClass );
    writer.WriteVarUInt32( message.m_opcode );
    writer.WriteUInt8( message.m_lane );
    writer.WriteVarUInt32( payloadSize );
    if ( message.m_size1 > 0 )
        writer.WriteBytes( message.m_part1, message.m_size1 );
    if ( message.m_size2 > 0 )
        writer.WriteBytes( message.m_part2, message.m_size2 );
    queue.entries.push_back( entry );
    ++queue.unseen;
    ++m_waitingCount[ queueIndex ];
    ++m_unreliableCount;
    m_unreliableBytes += entry.size;
    m_queuedBytes[ message.m_sendClass ] += entry.size;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkSender::GetMaxPayload( UInt8 lane ) const
{GUCEF_TRACE;

    // on a datagram channel only the reliable lanes have fragments
    if ( !m_transportIsReliable && DRNIsReliableLane( lane ) )
        return CDRNLinkReliability::MaxMessageSize;
    UInt32 most = GetMaxUnfragmentedPayload();
    return most < CDRNLinkReliability::MaxMessageSize ? most : (UInt32) CDRNLinkReliability::MaxMessageSize;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkSender::GetMaxUnfragmentedPayload( void ) const
{GUCEF_TRACE;

    // a stream channel carries every message whole
    return ( m_transportIsReliable ? MaxStreamBodySize : GetBodyBudget() ) - DRN_MAX_MESSAGE_HEADER_SIZE;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::Commit( UInt64 now )
{GUCEF_TRACE;

    // nothing waits on purpose
    NoteTime( now );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::HasQueuedOutput( void ) const
{GUCEF_TRACE;

    return m_freshCount > 0 || m_unreliableCount > 0 || m_lostParts > 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBalancedLinkSender::GetQueuedBytes( UInt32 sendClass ) const
{GUCEF_TRACE;

    return sendClass < DRN_SENDCLASS_COUNT ? m_queuedBytes[ sendClass ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBalancedLinkSender::GetKeptBytes( void ) const
{GUCEF_TRACE;

    // on a datagram channel the reliable messages only: the others are dropped when they wait too long
    return m_transportIsReliable ? m_keptBytes + m_unreliableBytes : m_keptBytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkSender::GetSendAllowance( UInt64 now, UInt32 sendClass )
{GUCEF_TRACE;

    NoteTime( now );
    UInt32 most = GetMaxUnfragmentedPayload();
    if ( !m_isOperational )
        return most;
    if ( sendClass >= DRN_SENDCLASS_COUNT )
        return 0;
    UInt64 before = 0;
    for ( UInt32 i=0; i<=sendClass; ++i )
        before += m_queuedBytes[ i ];
    TPermit permit = GetPermit( now );
    if ( PERMIT_NOTHING == permit || ( PERMIT_LATENCY == permit && DRN_SENDCLASS_BACKGROUND == sendClass ) )
        return 0;
    UInt64 credit = PERMIT_ALL == permit ? GetCredit( now ) : m_leastPacer.GetCredit( now, GetLeastRate() );
    if ( credit <= before )
        return 0;

    // a packet that is begun may be full
    credit = credit - before > GetBodyBudget() ? credit - before : GetBodyBudget();
    return credit < most ? (UInt32) credit : most;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::IsValid( const CPartReference& reference ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_messages[ reference.message ] && m_messages[ reference.message ]->serial == reference.serial;
}

/*-------------------------------------------------------------------------*/

/**
 *  The class of the most urgent message on the ordered lane, DRN_SENDCLASS_COUNT = there is none. A control message that waits
 *  behind others does not put all of them before everything else: until its turn comes the lane has a share like any other.
 *  Files and streams do not leave under the least rate, whatever waits behind them: it is not made for as much as they can be
 *  @param latencyOnly what may leave under the least rate
 */
UInt32
CDRNBalancedLinkSender::GetOrderedClass( bool latencyOnly ) const
{GUCEF_TRACE;

    if ( NoMessage == m_ordered.first || ( latencyOnly && m_messages[ m_ordered.first ]->queue >= DRN_SENDCLASS_BACKGROUND ) )
        return DRN_SENDCLASS_COUNT;
    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
    {
        if ( DRN_SENDCLASS_CONTROL == i && m_orderedCount[ i ] > 0 && DRN_SENDCLASS_CONTROL != m_messages[ m_ordered.first ]->queue )
            return DRN_SENDCLASS_INTERACTIVE;
        if ( m_orderedCount[ i ] > 0 )
            return i;
        if ( !latencyOnly && m_orderedCount[ i + DRN_SENDCLASS_COUNT ] > 0 )
            return i;
    }
    return DRN_SENDCLASS_COUNT;
}

/*-------------------------------------------------------------------------*/

/** The peer takes the next part of the message: its lane sequence is within the window from the oldest that it may miss */
bool
CDRNBalancedLinkSender::HasWindow( const CMessage& message ) const
{GUCEF_TRACE;

    if ( m_transportIsReliable )
        return true;
    if ( 0 != message.partSize && 0 == message.partsSent &&
         !m_peerAllowance.CanBegin( message.payload.GetDataSize(), (UInt32) message.parts.size(), DRN_LANE_RELIABLE_ORDERED == message.lane, DRN_SENDCLASS_BACKGROUND == message.queue ) )
        return false;
    const CLaneWindow& lane = m_lanes[ message.lane ];
    UInt32 most = DRN_RELIABLE_LANE_WINDOW;
    if ( DRN_LANE_RELIABLE_UNORDERED == message.lane && DRN_SENDCLASS_BACKGROUND == message.queue )
        most -= WindowBesideFiles;
    return lane.next - lane.floor < most;
}

/*-------------------------------------------------------------------------*/

/** What a part takes in a packet */
UInt32
CDRNBalancedLinkSender::GetPartSize( const CMessage& message, UInt32 part, UInt32 laneSequence ) const
{GUCEF_TRACE;

    UInt32 payloadSize = message.payload.GetDataSize();
    if ( 0 == message.partSize )
        return CDRNPacketCodec::GetMessageSize( message.opcode, message.lane, laneSequence, payloadSize );

    UInt32 offset = part * message.partSize;
    UInt32 bytes = payloadSize - offset < message.partSize ? payloadSize - offset : message.partSize;
    bytes += CDRNWireWriter::GetVarUInt32Size( message.group ) + CDRNWireWriter::GetVarUInt32Size( part ) + CDRNWireWriter::GetVarUInt32Size( (UInt32) message.parts.size() ) +
             CDRNWireWriter::GetVarUInt32Size( payloadSize ) + CDRNWireWriter::GetVarUInt32Size( offset ) + 1 + CDRNWireWriter::GetVarUInt32Size( message.opcode );
    return CDRNPacketCodec::GetMessageSize( DRN_LINK_FRAGMENT, message.lane, laneSequence, bytes );
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::Consider( CCandidate& best, TSource source, UInt8 queue, UInt8 packetKind, UInt32 size, UInt64 order ) const
{GUCEF_TRACE;

    if ( SOURCE_NONE != best.source && best.order <= order )
        return;
    best.source = source;
    best.queue = queue;
    best.packetKind = packetKind;
    best.size = size;
    best.order = order;
}

/*-------------------------------------------------------------------------*/

/** @param packetKind DRN_PACKETKIND_COUNT = any */
void
CDRNBalancedLinkSender::FindCandidate( UInt32 sendClass, UInt8 packetKind, bool latencyOnly, CCandidate& candidate ) const
{GUCEF_TRACE;

    candidate.source = SOURCE_NONE;
    candidate.share = SOURCE_NONE;
    candidate.size = 0;
    if ( DRN_SENDCLASS_BACKGROUND == sendClass && ( latencyOnly || m_isClosing ) )
        return;

    // while more waits than can leave the lanes of a class share it, for a reliable message can wait behind any number of others and
    // an unreliable one is of no use later. Files keep the order of the queue: the end of a transfer comes after its data
    const bool isShared = m_isShort && DRN_SENDCLASS_CONTROL != sendClass && DRN_SENDCLASS_BACKGROUND != sendClass;
    CCandidate shared[ SOURCE_COUNT ];

    UInt8 firstKind = packetKind < DRN_PACKETKIND_COUNT ? packetKind : 0;
    UInt8 lastKind = packetKind < DRN_PACKETKIND_COUNT ? packetKind : (UInt8) ( DRN_PACKETKIND_COUNT - 1 );
    for ( UInt32 q=sendClass; q<( latencyOnly ? (UInt32) DRN_SENDCLASS_COUNT : (UInt32) QueueCount ); q+=DRN_SENDCLASS_COUNT )
    {
        for ( UInt8 kind=firstKind; kind<=lastKind && m_waitingCount[ q ] > 0; ++kind )
        {
            // what was acknowledged after all, or went with a probe, does not go again
            CPartQueue& repairs = m_repairs[ q ][ kind ];
            while ( !repairs.IsEmpty() )
            {
                const CPartReference& lost = repairs.GetFirst();
                if ( IsValid( lost ) && PART_LOST == m_messages[ lost.message ]->parts[ lost.part ].state )
                {
                    const CMessage& message = *m_messages[ lost.message ];
                    UInt32 size = GetPartSize( message, lost.part, message.parts[ lost.part ].laneSequence );
                    if ( size < m_refusedSize )
                    {
                        const TSource lane = DRN_LANE_RELIABLE_ORDERED == message.lane ? SOURCE_ORDERED : SOURCE_UNORDERED;
                        Consider( isShared ? shared[ lane ] : candidate, SOURCE_REPAIR, (UInt8) q, kind, size, 0 );
                        break;
                    }
                    m_refused.Add( lost );
                }
                repairs.RemoveFirst();
                --m_waitingCount[ q ];
            }

            UInt32 first = m_unordered[ q ][ kind ].first;
            if ( NoMessage != first && HasWindow( *m_messages[ first ] ) )
            {
                const CMessage& message = *m_messages[ first ];
                Consider( isShared ? shared[ SOURCE_UNORDERED ] : candidate, SOURCE_UNORDERED, (UInt8) q, kind, GetPartSize( message, message.partsSent, m_lanes[ message.lane ].next ), message.order );
            }

            const CUnreliableQueue& unreliable = m_unreliable[ q ][ kind ];
            if ( !unreliable.IsEmpty() )
                Consider( isShared ? shared[ SOURCE_UNRELIABLE ] : candidate, SOURCE_UNRELIABLE, (UInt8) q, kind, unreliable.entries[ unreliable.firstEntry ].size, unreliable.entries[ unreliable.firstEntry ].order );
        }
    }

    if ( GetOrderedClass( latencyOnly ) == sendClass )
    {
        const CMessage& message = *m_messages[ m_ordered.first ];
        if ( message.packetKind >= firstKind && message.packetKind <= lastKind && HasWindow( message ) )
            Consider( isShared ? shared[ SOURCE_ORDERED ] : candidate, SOURCE_ORDERED, message.queue, message.packetKind, GetPartSize( message, message.partsSent, m_lanes[ message.lane ].next ), message.order );
    }

    if ( !isShared )
        return;
    const CLaneShares& shares = m_shares[ sendClass ];
    const UInt32 packetSize = GetBodyBudget();
    for ( UInt8 i=SOURCE_REPAIR+1; i<SOURCE_COUNT; ++i )
    {
        if ( SOURCE_NONE == shared[ i ].source ||
             ( SOURCE_NONE != candidate.source && shares.GetServed( i, packetSize ) >= shares.GetServed( candidate.share, packetSize ) ) )
            continue;
        candidate = shared[ i ];
        candidate.share = i;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::FindCandidates( UInt8 packetKind, bool latencyOnly )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
    {
        FindCandidate( i, packetKind, latencyOnly, m_candidates[ i ] );
        m_scheduler.SetWaiting( i, m_candidates[ i ].size );
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  More waits than can leave: the classes have to share. Files count only while the ordered lane has them in front of a more urgent
 *  message: they leave with its class then, and were queued before most of what they would hold up
 */
bool
CDRNBalancedLinkSender::IsShort( UInt64 now, TPermit permit )
{GUCEF_TRACE;

    UInt64 waiting = 0;
    for ( UInt32 i=0; i<DRN_SENDCLASS_BACKGROUND; ++i )
        waiting += m_queuedBytes[ i ];
    if ( NoMessage != m_ordered.first && DRN_SENDCLASS_BACKGROUND == m_messages[ m_ordered.first ]->queue &&
         GetOrderedClass( PERMIT_LATENCY == permit ) < DRN_SENDCLASS_BACKGROUND )
        waiting += m_queuedBytes[ DRN_SENDCLASS_BACKGROUND ];
    if ( waiting <= GetBodyBudget() )
        return false;
    if ( PERMIT_LATENCY == permit )
        return waiting > m_leastPacer.GetCredit( now, GetLeastRate() );
    return waiting > GetCredit( now ) ||
           ( !m_transportIsReliable && m_recovery.GetBytesInFlight() + waiting > GetBudget().GetMaxBytesInFlight( m_connection ) );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::SelectClass( UInt32 room, UInt32& sendClass )
{GUCEF_TRACE;

    if ( m_isOperational && m_isShort )
        return m_scheduler.SelectNext( room, sendClass );

    // in the order of the queue: what is queued first may be needed to understand what comes after it on another lane. On a
    // working link control goes before that and files go last
    bool isFound = false;
    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
    {
        if ( m_isOperational && isFound && ( DRN_SENDCLASS_BACKGROUND == i || DRN_SENDCLASS_CONTROL == sendClass ) )
            break;
        const CCandidate& candidate = m_candidates[ i ];
        if ( SOURCE_NONE == candidate.source || ( isFound && m_candidates[ sendClass ].order <= candidate.order ) )
            continue;
        sendClass = i;
        isFound = true;
    }
    return isFound && m_candidates[ sendClass ].size <= room;
}

/*-------------------------------------------------------------------------*/

/** What goes in the order of the queue is no share that others have to catch up with */
void
CDRNBalancedLinkSender::ChargeClass( UInt32 sendClass, UInt32 size )
{GUCEF_TRACE;

    if ( m_isShort || DRN_SENDCLASS_BACKGROUND == sendClass )
        m_scheduler.OnSent( sendClass, size );
}

/*-------------------------------------------------------------------------*/

/** Something waits that the peer takes, whether or not the path does */
bool
CDRNBalancedLinkSender::IsAnythingSendable( bool latencyOnly ) const
{GUCEF_TRACE;

    if ( !HasQueuedOutput() )
        return false;
    CCandidate candidate;
    for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
    {
        FindCandidate( i, DRN_PACKETKIND_COUNT, latencyOnly, candidate );
        if ( SOURCE_NONE != candidate.source )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** What messages other than files and streams may always send: never more than the limits that were set */
UInt64
CDRNBalancedLinkSender::GetLeastRate( void ) const
{GUCEF_TRACE;

    UInt64 rate = m_plan.m_leastLatencyBytesPerSecond;
    rate = rate < m_plan.m_maxBytesPerSecond ? rate : m_plan.m_maxBytesPerSecond;
    return rate < m_maxSendRate ? rate : m_maxSendRate;
}

/*-------------------------------------------------------------------------*/

/** The bytes that may leave. On a stream without a rate of its own what its transport has room for: a message of any size does not hold up the next one for longer than the transport takes for it */
UInt32
CDRNBalancedLinkSender::GetCredit( UInt64 now )
{GUCEF_TRACE;

    UInt64 rate = GetSendRate( now );
    if ( !m_transportIsReliable || DRN_UNLIMITED != m_maxSendRate || DRN_UNLIMITED != m_plan.m_maxBytesPerSecond )
        return m_pacer.GetCredit( now, rate );
    UInt64 room = rate / StreamPassesPerSecond;
    return room < GUCEF_UINT32MAX ? (UInt32) room : GUCEF_UINT32MAX;
}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::TPermit
CDRNBalancedLinkSender::GetPermit( UInt64 now )
{GUCEF_TRACE;

    if ( !m_isOperational )
        return PERMIT_ALL;
    if ( !m_transportIsReliable && m_recovery.IsFull() )
        return PERMIT_NOTHING;
    if ( !m_peerAllowance.HasRoom( now ) )
        return PERMIT_NOTHING;
    if ( GetCredit( now ) > 0 && ( m_transportIsReliable || m_recovery.GetBytesInFlight() < GetBudget().GetMaxBytesInFlight( m_connection ) ) )
        return PERMIT_ALL;
    if ( 0 != GetLeastRate() && !m_isLeastRateOff && m_leastPacer.GetCredit( now, GetLeastRate() ) > 0 )
        return PERMIT_LATENCY;
    return PERMIT_NOTHING;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::WritePart( CDRNWireWriter& writer, UInt32 index, UInt32 part )
{GUCEF_TRACE;

    const CMessage& message = *m_messages[ index ];
    const UInt8* payload = static_cast< const UInt8* >( message.payload.GetConstBufferPtr() );
    UInt32 payloadSize = message.payload.GetDataSize();
    if ( 0 == message.partSize )
    {
        CDRNPacketCodec::WriteMessage( writer, message.msgClass, message.opcode, message.lane, message.parts[ part ].laneSequence, payload, payloadSize );
    }
    else
    {
        UInt32 offset = part * message.partSize;
        UInt32 bytes = payloadSize - offset < message.partSize ? payloadSize - offset : message.partSize;
        UInt8 header[ FragmentHeaderMaxSize + 32 ];
        UInt32 headerSize = CDRNWireWriter::EncodeVarUInt64( message.group, header );
        headerSize += CDRNWireWriter::EncodeVarUInt64( part, header + headerSize );
        headerSize += CDRNWireWriter::EncodeVarUInt64( message.parts.size(), header + headerSize );
        headerSize += CDRNWireWriter::EncodeVarUInt64( payloadSize, header + headerSize );
        headerSize += CDRNWireWriter::EncodeVarUInt64( offset, header + headerSize );
        header[ headerSize++ ] = message.msgClass;
        headerSize += CDRNWireWriter::EncodeVarUInt64( message.opcode, header + headerSize );

        writer.WriteUInt8( DRN_MSGCLASS_LINK );
        writer.WriteVarUInt32( DRN_LINK_FRAGMENT );
        writer.WriteUInt8( message.lane );
        writer.WriteVarUInt32( message.parts[ part ].laneSequence );
        writer.WriteVarUInt32( headerSize + bytes );
        writer.WriteBytes( header, headerSize );
        writer.WriteBytes( payload + offset, bytes );
    }

    if ( m_transportIsReliable )
        return;
    CPartReference reference;
    reference.message = index;
    reference.serial = message.serial;
    reference.part = part;
    reference.isFirstTime = false;
    m_packetParts.push_back( reference );
    m_packetWantsAck = true;
}

/*-------------------------------------------------------------------------*/

/** @throw std::bad_alloc without memory: the message waits as before then, but what is in the packet already does not leave */
void
CDRNBalancedLinkSender::WriteCandidate( CDRNWireWriter& writer, const CCandidate& candidate )
{GUCEF_TRACE;

    MakeRoom( writer.GetBuffer(), writer.GetOffset() + candidate.size );
    ReserveOneMore( m_packetParts );
    UInt32 sendClass = candidate.queue % DRN_SENDCLASS_COUNT;
    if ( SOURCE_NONE != candidate.share )
        m_shares[ SOURCE_ORDERED == candidate.source ? GetOrderedClass( false ) : sendClass ].OnSent( candidate.share, candidate.size, GetBodyBudget() );
    if ( candidate.queue < DRN_SENDCLASS_BACKGROUND )
        m_packetLatencyBytes += candidate.size;
    if ( DRN_SENDCLASS_BACKGROUND == sendClass )
    {
        m_packetHasFiles = true;
        m_fileTime = m_now;
    }
    else
    if ( DRN_SENDCLASS_CONTROL != sendClass )
        m_latencyTime = m_now;

    if ( SOURCE_REPAIR == candidate.source )
    {
        CPartQueue& repairs = m_repairs[ candidate.queue ][ candidate.packetKind ];
        CPartReference reference = repairs.GetFirst();
        repairs.RemoveFirst();
        --m_waitingCount[ candidate.queue ];
        m_messages[ reference.message ]->parts[ reference.part ].state = PART_SENT;
        --m_lostParts;
        ++m_awaitedParts;
        ++m_stats.m_messagesResent;
        WritePart( writer, reference.message, reference.part );
        return;
    }

    if ( SOURCE_UNRELIABLE == candidate.source )
    {
        CUnreliableQueue& queue = m_unreliable[ candidate.queue ][ candidate.packetKind ];
        const UInt8* encoded = static_cast< const UInt8* >( queue.bytes.GetConstBufferPtr( queue.firstByte ) );
        writer.WriteBytes( encoded, candidate.size );
        if ( m_peerHasRanges && !( DRN_MSGCLASS_LINK == encoded[ 0 ] && DRN_LINK_ECHO == encoded[ 1 ] ) )
            m_packetWantsAck = true;
        ++m_packetMessages;
        queue.RemoveFirst();
        --m_waitingCount[ candidate.queue ];
        --m_unreliableCount;
        m_unreliableBytes -= candidate.size;
        m_queuedBytes[ sendClass ] -= candidate.size;
        return;
    }

    bool isOrdered = SOURCE_ORDERED == candidate.source;
    CMessageQueue& queue = isOrdered ? m_ordered : m_unordered[ candidate.queue ][ candidate.packetKind ];
    UInt32 index = queue.first;
    CMessage& message = *m_messages[ index ];
    const bool isBegun = 0 != message.partSize && 0 == message.partsSent;
    if ( isBegun && isOrdered && m_heldGroups.capacity() <= m_peerAllowance.GetOrderedGroupCount() )
        m_heldGroups.reserve( 16 + 2 * (size_t) m_peerAllowance.GetOrderedGroupCount() );
    if ( isBegun )
        m_peerAllowance.OnBegin( message.payload.GetDataSize(), (UInt32) message.parts.size(), isOrdered );
    UInt32 part = message.partsSent++;
    message.parts[ part ].laneSequence = m_lanes[ message.lane ].next++;
    message.parts[ part ].state = PART_SENT;
    if ( !m_transportIsReliable )
        ++m_awaitedParts;
    WritePart( writer, index, part );
    if ( !m_transportIsReliable )
        m_packetParts.back().isFirstTime = true;
    if ( message.partsSent < message.parts.size() )
        return;

    // all of it left
    ++m_packetMessages;
    RemoveFirst( queue );
    --m_freshCount;
    m_queuedBytes[ sendClass ] -= message.keptBytes;
    if ( isOrdered )
        --m_orderedCount[ message.queue ];
    else
        --m_waitingCount[ message.queue ];
    if ( m_transportIsReliable )
        ReleaseMessage( index );
}

/*-------------------------------------------------------------------------*/

/**
 *  For a probe: the messages that wait longest for an acknowledgement, from where the probe before it ended
 *  @param packetKind only set when there are any
 *  @return the bytes written
 */
UInt32
CDRNBalancedLinkSender::WriteAwaited( CDRNWireWriter& writer, UInt32 room, UInt8& packetKind )
{GUCEF_TRACE;

    UInt32 bytes = 0;
    if ( 0 == m_awaitedParts )
        return 0;
    for ( UInt32 pass=0; pass<2 && 0 == bytes; ++pass )
    {
        // the second time from the start: the same ones once more
        UInt32 sequence = 0 == pass && DRNIsNewerSequence( m_probeFrom, m_oldestAwaited ) ? m_probeFrom : m_oldestAwaited;
        for ( ; sequence != m_nextSequence; ++sequence )
        {
            const CSentPacket& sent = m_sent[ sequence & ( (UInt32) m_sent.size() - 1 ) ];
            if ( !sent.isAwaited || sent.sequence != sequence )
                continue;
            bool isFull = false;
            for ( size_t i=0; i<sent.parts.size(); ++i )
            {
                const CPartReference& reference = sent.parts[ i ];
                if ( !IsValid( reference ) )
                    continue;
                const CMessage& message = *m_messages[ reference.message ];
                const CPart& part = message.parts[ reference.part ];
                if ( PART_SENT != part.state || part.packetSequence != sequence )
                    continue;
                if ( bytes > 0 && message.packetKind != packetKind )
                    continue;
                UInt32 size = GetPartSize( message, reference.part, part.laneSequence );
                MakeRoom( writer.GetBuffer(), writer.GetOffset() + size );
                ReserveOneMore( m_packetParts );
                if ( bytes > 0 && bytes + size > room )
                {
                    isFull = true;
                    break;
                }
                packetKind = message.packetKind;
                WritePart( writer, reference.message, reference.part );
                bytes += size;
                ++m_stats.m_messagesResent;
            }
            if ( isFull )
                break;
        }
        m_probeFrom = sequence;
    }
    return bytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkSender::DrawSkipInterval( void )
{GUCEF_TRACE;

    UInt32 random = 0;
    CDRNCrypto::RandomBytes( &random, sizeof( random ) );
    return LeastSkipInterval + random % SkipIntervalSpread;
}

/*-------------------------------------------------------------------------*/

/** Leaves a sequence out when it is time. A peer sees a packet that is lost: only beside files, where one more or less makes no difference */
void
CDRNBalancedLinkSender::SkipSequence( void )
{GUCEF_TRACE;

    if ( !m_areAcksAuthenticated || !m_packetHasFiles )
        return;
    if ( 0 == m_untilSkip )
        m_untilSkip = DrawSkipInterval();
    if ( 0 != --m_untilSkip )
        return;
    ++m_nextSequence;
    if ( 0 == m_nextSequence )
        m_nextSequence = 1;
}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkSender::CSentPacket&
CDRNBalancedLinkSender::GetSentPlace( UInt32 sequence )
{GUCEF_TRACE;

    return m_sent[ sequence & ( (UInt32) m_sent.size() - 1 ) ];
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::GrowSent( void )
{GUCEF_TRACE;

    TSentVector larger( m_sent.size() * 2 );
    UInt32 mask = (UInt32) larger.size() - 1;
    for ( size_t i=0; i<m_sent.size(); ++i )
    {
        CSentPacket& to = larger[ m_sent[ i ].sequence & mask ];
        if ( 0 == m_sent[ i ].sequence )
            continue;
        to.sequence = m_sent[ i ].sequence;
        to.sendTime = m_sent[ i ].sendTime;
        to.isAwaited = m_sent[ i ].isAwaited;
        to.parts.swap( m_sent[ i ].parts );
    }
    for ( size_t i=0; i<larger.size(); ++i )
        larger[ i ].parts.reserve( InitialPartsPerPacket );
    m_sent.swap( larger );
}

/*-------------------------------------------------------------------------*/

/**
 *  What a packet without messages takes from the pacer. The rate of the path is measured with messages: an end that receives
 *  much and sends little knows of a low one only, and all its acknowledgements together can be more than that. Its messages would
 *  wait behind them for as long as it receives. With a limit that was set it takes the time that it takes at that rate, so messages leave
 *  less of the limit to use. The acknowledgements themselves are not held back by it: with a peer without ranges, which gets one with
 *  every pass, they alone can be more than the limit
 */
UInt32
CDRNBalancedLinkSender::GetBarePacketCharge( UInt64 now, UInt32 lineSize ) const
{GUCEF_TRACE;

    const UInt64 limit = m_plan.m_maxBytesPerSecond < m_maxSendRate ? m_plan.m_maxBytesPerSecond : m_maxSendRate;
    if ( DRN_UNLIMITED == limit )
        return 0;
    const UInt64 rate = GetSendRate( now );
    return rate < limit ? (UInt32) ( (Float64) lineSize * (Float64) rate / (Float64) limit ) : lineSize;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::FinishPacket( CDRNWireWriter& writer, UInt64 now, const UInt8*& packet, UInt32& packetSize, UInt8 packetKind, UInt32 flags )
{GUCEF_TRACE;

    bool isPlain = DRN_PACKETKIND_PLAIN == packetKind;
    if ( !isPlain )
        SkipSequence();
    CDRNPacketHeader header;
    header.sequence = isPlain ? m_nextPlainSequence : m_nextSequence;
    header.sendTime = now - m_linkEpoch;

    // a PLAIN packet can be forged by anyone on the path: it acknowledges and echoes nothing
    if ( !isPlain )
        m_receiver->FillHeader( now, header );

    // the header goes right in front of the body, in the room left for it
    CORE::CDynamicBuffer& buffer = writer.GetBuffer();
    UInt8 headerBytes[ DRN_MAX_PACKET_HEADER_SIZE + 16 ];
    UInt32 headerSize = 0;
    headerBytes[ headerSize++ ] = isPlain ? DRN_PROTOCOL_ID_PUBLIC_PLAIN : DRN_PROTOCOL_ID;
    headerSize += CDRNWireWriter::EncodeVarUInt64( header.sequence, headerBytes + headerSize );
    headerSize += CDRNWireWriter::EncodeVarUInt64( header.sendTime, headerBytes + headerSize );
    headerSize += CDRNWireWriter::EncodeVarUInt64( header.ackSequence, headerBytes + headerSize );
    #if ( GUCEF_BYTEORDER_ENDIAN_COMPILE_TIME == GUCEF_BYTEORDER_LITTLE_ENDIAN )
    memcpy( headerBytes + headerSize, &header.ackBits, 4 );
    headerSize += 4;
    #else
    headerBytes[ headerSize++ ] = (UInt8) header.ackBits;
    headerBytes[ headerSize++ ] = (UInt8) ( header.ackBits >> 8 );
    headerBytes[ headerSize++ ] = (UInt8) ( header.ackBits >> 16 );
    headerBytes[ headerSize++ ] = (UInt8) ( header.ackBits >> 24 );
    #endif
    headerSize += CDRNWireWriter::EncodeVarUInt64( header.echoTime, headerBytes + headerSize );
    headerSize += CDRNWireWriter::EncodeVarUInt64( header.echoHold, headerBytes + headerSize );
    UInt32 packetStart = DRN_MAX_PACKET_HEADER_SIZE - headerSize;
    packetSize = writer.GetOffset() - packetStart;
    m_lastHeaderSize = headerSize;
    m_lastBodySize = writer.GetOffset() - DRN_MAX_PACKET_HEADER_SIZE;
    buffer.CopyFrom( packetStart, headerSize, headerBytes );
    packet = static_cast< const UInt8* >( buffer.GetConstBufferPtr( packetStart ) );
    ++m_stats.m_packetsSent;
    m_stats.m_bytesSent += packetSize;

    UInt32 lineSize = packetSize + m_plan.m_packetOverhead;
    m_peerAllowance.OnSent( lineSize, m_packetMessages );
    bool isIdle = 0 != ( flags & CDRNLossRecovery::PACKETFLAG_SENDER_LIMITED );
    m_isLastPlain = isPlain;
    m_isLastAckWanted = !isPlain && m_packetWantsAck;
    if ( isPlain )
    {
        ++m_nextPlainSequence;
        if ( 0 == m_nextPlainSequence )
            m_nextPlainSequence = 1;
        m_publicBytes += lineSize;
    }
    else
    {
        if ( !m_transportIsReliable )
        {
            while ( GetSentPlace( m_nextSequence ).isAwaited )
                GrowSent();
            CSentPacket& sent = GetSentPlace( m_nextSequence );
            sent.sequence = m_nextSequence;
            sent.sendTime = header.sendTime;
            sent.isAwaited = !m_packetParts.empty();
            sent.parts.clear();
            sent.parts.swap( m_packetParts );
            for ( size_t i=0; i<sent.parts.size(); ++i )
                m_messages[ sent.parts[ i ].message ]->parts[ sent.parts[ i ].part ].packetSequence = m_nextSequence;
            UInt32 countedSize = lineSize;
            if ( m_packetWantsAck )
            {
                // its acknowledgement answers for the packets before it that nobody acknowledges
                flags |= CDRNLossRecovery::PACKETFLAG_WANTS_ACK;
                countedSize += m_publicBytes;
                m_publicBytes = 0;
            }
            else
            if ( DRN_PACKETKIND_AEAD != packetKind )
                m_publicBytes += lineSize;
            m_recovery.OnPacketSent( now, m_nextSequence, countedSize, flags );
        }
        m_lastSequence = m_nextSequence++;
        if ( 0 == m_nextSequence )
            m_nextSequence = 1;     // 0 means "none" as an ack sequence
        m_receiver->OnAckSent( now );
    }
    if ( m_isOperational )
        m_pacer.Take( m_packetWantsAck || m_packetMessages > 0 ? lineSize : GetBarePacketCharge( now, lineSize ) );
    GetBudget().OnPacketSent( m_connection, now, lineSize, m_recovery.GetBytesInFlight(), isIdle );
}

/*-------------------------------------------------------------------------*/

/** The peer takes one more message on the lane of echoes */
bool
CDRNBalancedLinkSender::HasEchoWindow( void ) const
{GUCEF_TRACE;

    const CLaneWindow& lane = m_lanes[ DRN_LANE_RELIABLE_UNORDERED ];
    return lane.next - lane.floor < DRN_RELIABLE_LANE_WINDOW;
}

/*-------------------------------------------------------------------------*/

/**
 *  Nobody acknowledges a PLAIN packet, and an older peer no MAC packet with unreliable messages: anyone on the path could answer
 *  for the first kind. What the path carries of them shows by an encrypted packet that follows them
 */
bool
CDRNBalancedLinkSender::IsEchoDue( UInt64 now )
{GUCEF_TRACE;

    return m_isOperational && !m_transportIsReliable && m_publicBytes >= PublicPacketsPerEcho * GetLinePacketSize() &&
           HasEchoWindow() && !m_recovery.IsFull() && m_peerAllowance.HasRoom( now );
}

/*-------------------------------------------------------------------------*/

/** A reliable message without content: every peer acknowledges the packet it is in */
void
CDRNBalancedLinkSender::WriteEcho( CDRNWireWriter& writer )
{GUCEF_TRACE;

    MakeRoom( writer.GetBuffer(), writer.GetOffset() + ReliableEchoSize );
    ReserveOneMore( m_packetParts );
    UInt32 index = AddMessage( CDRNOutgoingMessage( DRN_LANE_RELIABLE_UNORDERED, DRN_MSGCLASS_LINK, DRN_LINK_ECHO, DRN_SENDCLASS_CONTROL, GUCEF_NULL, 0 ), DRN_PACKETKIND_AEAD );
    CMessage& echo = *m_messages[ index ];
    echo.partsSent = 1;
    echo.parts[ 0 ].laneSequence = m_lanes[ DRN_LANE_RELIABLE_UNORDERED ].next++;
    echo.parts[ 0 ].state = PART_SENT;
    ++m_awaitedParts;
    WritePart( writer, index, 0 );
    ++m_packetMessages;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::BuildPacket( UInt64 now, bool force, const UInt8*& packet, UInt32& packetSize, UInt8& packetKind )
{GUCEF_TRACE;

    NoteTime( now );
    m_packetParts.clear();
    m_packetLatencyBytes = 0;
    m_packetMessages = 0;
    m_packetHasFiles = false;
    m_packetWantsAck = false;
    packetKind = DRN_PACKETKIND_AEAD;

    MakeRoom( m_datagram, DRN_MAX_PACKET_HEADER_SIZE );
    if ( m_datagram.GetDataSize() < DRN_MAX_PACKET_HEADER_SIZE )
        m_datagram.SetDataSize( DRN_MAX_PACKET_HEADER_SIZE );
    CDRNWireWriter writer( m_datagram, DRN_MAX_PACKET_HEADER_SIZE );
    UInt32 budget = GetBodyBudget();
    if ( budget >= m_refusedSize )
        budget = m_refusedSize - 1;
    UInt32 flags = CDRNLossRecovery::PACKETFLAG_NONE;
    UInt8 kind = DRN_PACKETKIND_COUNT;
    TPermit permit = PERMIT_NOTHING;
    if ( m_probesDue > 0 )
    {
        --m_probesDue;
        if ( WriteAwaited( writer, budget, kind ) > 0 || IsAnythingSendable( false ) )
        {
            permit = PERMIT_ALL;
            flags |= CDRNLossRecovery::PACKETFLAG_PROBE;
        }
        else
            m_probesDue = 0;
    }
    if ( PERMIT_NOTHING == permit && HasQueuedOutput() )
    {
        permit = GetPermit( now );
        if ( PERMIT_ALL != permit )
            m_heldBackTime = m_now;
    }

    if ( DRN_PACKETKIND_COUNT == kind && IsEchoDue( now ) )
    {
        WriteEcho( writer );
        kind = DRN_PACKETKIND_AEAD;
    }

    // a packet has messages of one kind: that of the first one
    UInt32 sendClass = 0;
    UInt32 alone = 0;
    bool latencyOnly = PERMIT_LATENCY == permit;
    m_isShort = m_isOperational && PERMIT_NOTHING != permit && IsShort( now, permit );
    if ( PERMIT_NOTHING != permit && DRN_PACKETKIND_COUNT == kind )
    {
        FindCandidates( kind, latencyOnly );
        if ( SelectClass( budget, sendClass ) )
            kind = m_candidates[ sendClass ].packetKind;
        else
        {
            // one that is larger than a packet should be goes alone
            for ( UInt32 i=0; i<DRN_SENDCLASS_COUNT; ++i )
                alone = m_candidates[ i ].size > alone ? m_candidates[ i ].size : alone;
            if ( alone > 0 && SelectClass( alone, sendClass ) )
                kind = m_candidates[ sendClass ].packetKind;
        }
    }
    if ( DRN_PACKETKIND_COUNT == kind )
    {
        if ( !force && ( m_transportIsReliable || !m_receiver->IsAckOwed() ) )
            return false;
        permit = PERMIT_NOTHING;
        kind = DRN_PACKETKIND_AEAD;
    }

    if ( DRN_PACKETKIND_AEAD == kind && 0 == alone && !m_transportIsReliable )
    {
        UInt32 used = writer.GetOffset() - DRN_MAX_PACKET_HEADER_SIZE;
        UInt32 rangesSize = m_receiver->GetAckRangesSize( now );
        if ( rangesSize > 0 && used + rangesSize <= budget )
        {
            MakeRoom( writer.GetBuffer(), writer.GetOffset() + rangesSize );
            m_receiver->WriteAckRanges( now, writer );
        }
    }

    if ( alone > 0 )
    {
        UInt32 size = m_candidates[ sendClass ].size;
        WriteCandidate( writer, m_candidates[ sendClass ] );
        ChargeClass( sendClass, size );
    }
    else
    if ( PERMIT_NOTHING != permit )
    {
        FindCandidates( kind, latencyOnly );
        while ( writer.GetOffset() - DRN_MAX_PACKET_HEADER_SIZE < budget &&
                SelectClass( budget - ( writer.GetOffset() - DRN_MAX_PACKET_HEADER_SIZE ), sendClass ) )
        {
            UInt32 size = m_candidates[ sendClass ].size;
            bool isOrdered = SOURCE_ORDERED == m_candidates[ sendClass ].source;
            WriteCandidate( writer, m_candidates[ sendClass ] );
            ChargeClass( sendClass, size );
            if ( isOrdered )
                FindCandidates( kind, latencyOnly );    // the lane may have another class
            else
            {
                FindCandidate( sendClass, kind, latencyOnly, m_candidates[ sendClass ] );
                m_scheduler.SetWaiting( sendClass, m_candidates[ sendClass ].size );
            }
        }
    }

    // a peer without ranges acknowledges for reliable messages only, and then everything that came before. What is held back needs
    // to hear from it
    bool isHeldBack = 0 != m_heldBackTime && m_now < m_heldBackTime + HeldBackUs;
    if ( isHeldBack && !m_peerHasRanges && !m_transportIsReliable && !m_packetWantsAck && DRN_PACKETKIND_AEAD == kind && PERMIT_NOTHING != permit &&
         writer.GetOffset() - DRN_MAX_PACKET_HEADER_SIZE + ReliableEchoSize <= budget && HasEchoWindow() )
        WriteEcho( writer );

    if ( !IsAnythingSendable( false ) )
        flags |= CDRNLossRecovery::PACKETFLAG_SENDER_LIMITED;
    FinishPacket( writer, now, packet, packetSize, kind, flags );
    packetKind = kind;

    // all that leaves under the least rate counts. What went anyway is not on top of it, and does not take from it later
    const bool isLeastRate = PERMIT_LATENCY == permit;
    if ( ( isLeastRate || m_packetLatencyBytes > 0 ) && 0 != GetLeastRate() )
    {
        UInt32 credit = m_leastPacer.GetCredit( now, GetLeastRate() );
        UInt32 bytes = isLeastRate ? packetSize + m_plan.m_packetOverhead : m_packetLatencyBytes;
        m_leastPacer.Take( isLeastRate || bytes < credit ? bytes : credit );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** What a packet carried is lost: it goes again, unless it left in a newer packet as well */
void
CDRNBalancedLinkSender::Repair( UInt32 sequence )
{GUCEF_TRACE;

    CSentPacket& sent = GetSentPlace( sequence );
    if ( sent.sequence != sequence || !sent.isAwaited )
        return;
    sent.isAwaited = false;
    for ( size_t i=0; i<sent.parts.size(); ++i )
    {
        const CPartReference& reference = sent.parts[ i ];
        if ( !IsValid( reference ) )
            continue;
        CMessage& message = *m_messages[ reference.message ];
        CPart& part = message.parts[ reference.part ];
        if ( PART_SENT != part.state || part.packetSequence != sequence )
            continue;
        part.state = PART_LOST;
        --m_awaitedParts;
        ++m_lostParts;
        QueueRepair( reference );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::QueueRepair( const CPartReference& reference )
{GUCEF_TRACE;

    // what comes in order holds up all that follows
    const CMessage& message = *m_messages[ reference.message ];
    UInt32 queue = message.queue;
    if ( DRN_LANE_RELIABLE_ORDERED == message.lane && queue > DRN_SENDCLASS_INTERACTIVE )
        queue = DRN_SENDCLASS_INTERACTIVE;
    m_repairs[ queue ][ message.packetKind ].Add( reference );
    ++m_waitingCount[ queue ];
}

/*-------------------------------------------------------------------------*/

/**
 *  The channel refused the last packet for its size. A message of which nothing left before waits as if it had not been taken,
 *  and is split for the size that is known now. A part that left already has to go as it is, for the peer may have it: it waits
 *  for RefusedWaitUs, with all that are too large by themselves. The others go with the next packet
 *  @param maxPacketSize what the channel takes, header included
 */
void
CDRNBalancedLinkSender::TakeBack( UInt64 now, UInt32 sequence, UInt32 maxPacketSize )
{GUCEF_TRACE;

    CSentPacket& sent = GetSentPlace( sequence );
    if ( sent.sequence != sequence || !sent.isAwaited )
        return;
    UInt32 size = maxPacketSize > m_lastHeaderSize ? maxPacketSize - m_lastHeaderSize + 1 : 1;
    size = size < m_lastBodySize ? size : m_lastBodySize;
    m_refusedUntil = now + RefusedWaitUs;
    m_refusedSize = size < m_refusedSize ? size : m_refusedSize;

    sent.isAwaited = false;
    for ( size_t i=sent.parts.size(); i>0; --i )
    {
        const CPartReference& reference = sent.parts[ i - 1 ];
        if ( reference.isFirstTime && Unsend( reference ) )
            continue;
        m_messages[ reference.message ]->parts[ reference.part ].state = PART_LOST;
        --m_awaitedParts;
        ++m_lostParts;
        QueueRepair( reference );
    }
    sent.parts.clear();
}

/*-------------------------------------------------------------------------*/

/** @return false when the message has to go as it is */
bool
CDRNBalancedLinkSender::Unsend( const CPartReference& reference )
{GUCEF_TRACE;

    CMessage& message = *m_messages[ reference.message ];
    CLaneWindow& lane = m_lanes[ message.lane ];
    const UInt32 laneSequence = message.parts[ reference.part ].laneSequence;
    if ( 1 != message.partsSent || lane.next != laneSequence + 1 || GetPartSize( message, 0, laneSequence ) <= GetBodyBudget() )
        return false;

    --lane.next;
    --m_awaitedParts;
    if ( 0 != message.partSize )
        m_peerAllowance.OnComplete( message.payload.GetDataSize(), (UInt32) message.parts.size(), DRN_LANE_RELIABLE_ORDERED == message.lane );
    if ( 1 == message.parts.size() )
    {
        // all of it left its queue
        const bool isOrdered = DRN_LANE_RELIABLE_ORDERED == message.lane;
        CMessageQueue& queue = isOrdered ? m_ordered : m_unordered[ message.queue ][ message.packetKind ];
        message.next = queue.first;
        queue.first = reference.message;
        if ( NoMessage == queue.last )
            queue.last = reference.message;
        ++m_freshCount;
        ++( isOrdered ? m_orderedCount : m_waitingCount )[ message.queue ];
        m_queuedBytes[ message.queue % DRN_SENDCLASS_COUNT ] += message.keptBytes;
    }
    message.partsSent = 0;
    SplitMessage( message );
    return true;
}

/*-------------------------------------------------------------------------*/

/** It is time to try what the channel refused once more */
void
CDRNBalancedLinkSender::RetryRefused( void )
{GUCEF_TRACE;

    m_refusedSize = GUCEF_UINT32MAX;
    while ( !m_refused.IsEmpty() )
    {
        const CPartReference reference = m_refused.GetFirst();
        m_refused.RemoveFirst();
        if ( IsValid( reference ) && PART_LOST == m_messages[ reference.message ]->parts[ reference.part ].state )
            QueueRepair( reference );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::Acknowledge( UInt32 sequence )
{GUCEF_TRACE;

    CSentPacket& sent = GetSentPlace( sequence );
    if ( sent.sequence != sequence )
        return;
    sent.isAwaited = false;
    for ( size_t i=0; i<sent.parts.size(); ++i )
    {
        const CPartReference& reference = sent.parts[ i ];
        if ( !IsValid( reference ) )
            continue;
        CMessage& message = *m_messages[ reference.message ];
        CPart& part = message.parts[ reference.part ];
        if ( PART_ACKNOWLEDGED == part.state )
            continue;
        if ( PART_LOST == part.state )
            --m_lostParts;
        else
            --m_awaitedParts;
        part.state = PART_ACKNOWLEDGED;
        m_lanes[ message.lane ].Acknowledge( part.laneSequence );
        if ( !m_heldGroups.empty() )
            ReleaseHeldGroups();
        ++message.partsAcknowledged;
        if ( message.partsAcknowledged >= message.parts.size() )
            ReleaseMessage( reference.message );
    }
    sent.parts.clear();
}

/*-------------------------------------------------------------------------*/

/** For MeasureEndsWait(): a packet that an acknowledgement reports, in any order. One that was late says nothing */
void
CDRNBalancedLinkSender::NoteAnswered( UInt32 sequence )
{GUCEF_TRACE;

    const CSentPacket& sent = GetSentPlace( sequence );
    if ( sent.sequence != sequence || (Int32) ( sequence - m_newestAnswered ) <= 0 )
        return;
    if ( 0 == m_answeredCount || sent.sendTime < m_firstAnswered )
        m_firstAnswered = sent.sendTime;
    if ( 0 == m_answeredCount || sent.sendTime > m_lastAnswered )
        m_lastAnswered = sent.sendTime;
    if ( 0 == m_answeredCount || (Int32) ( sequence - m_newestInAnswer ) > 0 )
        m_newestInAnswer = sequence;
    ++m_answeredCount;
}

/*-------------------------------------------------------------------------*/

/**
 *  Once per pass. What this end waits for its own passes is known. Packets that left one after the other and are acknowledged at
 *  once waited at the peer for as long as they left apart, less what this pass collected. When both ends take their time that shows
 *  nothing: then the peer is taken to be as slow as this end, unless its packets leave with shorter pauses
 */
void
CDRNBalancedLinkSender::MeasureEndsWait( void )
{GUCEF_TRACE;

    if ( 0 == m_answeredCount )
        return;
    const UInt64 answeredUs = m_now - m_linkEpoch - m_answeredTime;
    UInt32 ownUs = m_ownWaitUs - m_ownWaitUs / 8;
    if ( 0 != m_answeredTime && answeredUs > m_answeredRttUs + (UInt64) ownUs )
        ownUs = (UInt32) ( answeredUs - m_answeredRttUs < MostEndsWaitUs ? answeredUs - m_answeredRttUs : MostEndsWaitUs );
    m_ownWaitUs = ownUs;
    m_answeredTime = 0;
    ownUs = ownUs > m_passIntervalUs ? ownUs : m_passIntervalUs;

    const UInt64 apartUs = m_lastAnswered - m_firstAnswered;
    UInt32 peerUs = m_peerWaitUs - m_peerWaitUs / 8;
    if ( apartUs > (UInt64) ownUs + peerUs )
        peerUs = (UInt32) ( apartUs - ownUs < MostEndsWaitUs ? apartUs - ownUs : MostEndsWaitUs );
    m_peerWaitUs = peerUs;
    const UInt32 likelyUs = ownUs < m_peerPauseUs ? ownUs : m_peerPauseUs;
    m_endsWaitUs = ownUs + ( peerUs > likelyUs ? peerUs : likelyUs );
    m_newestAnswered = m_newestInAnswer;
    m_answeredCount = 0;
}

/*-------------------------------------------------------------------------*/

/** How long the peer pauses between packets, when it does not send them together: hardly longer than between its passes */
void
CDRNBalancedLinkSender::MeasurePeerPause( UInt64 sendTime )
{GUCEF_TRACE;

    if ( sendTime < m_peerSendTime + LeastPauseUs )
        return;
    const UInt64 pauseUs = sendTime - m_peerSendTime < MostEndsWaitUs ? sendTime - m_peerSendTime : MostEndsWaitUs;
    m_peerPauseUs = pauseUs < m_peerPauseUs ? (UInt32) pauseUs : m_peerPauseUs + (UInt32) ( pauseUs - m_peerPauseUs ) / 8;
    m_peerSendTime = sendTime;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::TakeRanges( UInt64 now, const CDRNAckRanges& ranges, bool isComplete )
{GUCEF_TRACE;

    CDRNDeliverySample sample;
    if ( !m_recovery.OnAcknowledged( now, ranges, sample, isComplete ) )
        return false;
    UInt32 sequence = 0;
    while ( m_recovery.TakeAcknowledged( sequence ) )
    {
        ++m_stats.m_packetsAcked;
        if ( 0 != sample.m_rttUs && GetSentPlace( sequence ).sequence == sequence && GetSentPlace( sequence ).sendTime >= m_answeredTime )
        {
            m_answeredTime = GetSentPlace( sequence ).sendTime;
            m_answeredRttUs = sample.m_rttUs;
        }
        NoteAnswered( sequence );
        Acknowledge( sequence );
    }
    while ( m_recovery.TakeLost( now, sequence ) )
        Repair( sequence );
    sample.m_endsWaitUs = m_endsWaitUs;
    if ( m_passIntervalUs >= 2 * m_peerPauseUs && 0 != sample.m_rttUs )
    {
        // a pass collects what was acknowledged at several times: that may be as much as belongs to a longer time
        sample.m_deliveryRate = sample.m_deliveryRate * sample.m_rttUs / ( sample.m_rttUs + (UInt64) m_peerPauseUs );
    }
    if ( 0 != sample.m_packetsAcked || 0 != sample.m_packetsLost )
        GetBudget().OnAcknowledged( m_connection, sample );
    while ( m_oldestAwaited != m_nextSequence )
    {
        const CSentPacket& oldest = GetSentPlace( m_oldestAwaited );
        if ( oldest.isAwaited && oldest.sequence == m_oldestAwaited )
            break;
        ++m_oldestAwaited;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::OnAcknowledged( UInt64 now, const CDRNPacketHeader& header, const CDRNAckRanges* ranges )
{GUCEF_TRACE;

    NoteTime( now );
    if ( m_transportIsReliable )
    {
        // nothing is lost, and nothing waits for it
        return true;
    }

    MeasurePeerPause( header.sendTime );
    bool isKnown = true;
    bool isComplete = true;
    if ( GUCEF_NULL != ranges && !ranges->IsEmpty() )
        isKnown = TakeRanges( now, *ranges, true );
    else
    {
        // the peer may have more than the header of a packet without ranges reaches, and tells it in another one: what the header
        // does not name is not lost because of it
        isComplete = !m_peerHasRanges || 0 == header.ackSequence || !m_recovery.IsAnyInFlightBefore( header.ackSequence - HeaderSpan );
    }
    if ( isKnown && 0 != header.ackSequence )
    {
        m_headerRanges.SetFromHeader( header.ackSequence, header.ackBits );
        m_headerRanges.SetAckDelay( header.echoHold < GUCEF_UINT32MAX ? (UInt32) header.echoHold : GUCEF_UINT32MAX );
        isKnown = TakeRanges( now, m_headerRanges, isComplete );
    }
    if ( isKnown )
    {
        // no older packet that came without the keys is among what the header names from here on, and a newer one would have been named
        if ( m_areAcksAuthenticated && 0 != header.ackSequence && (Int32) ( header.ackSequence - m_firstProtected ) > (Int32) HeaderSpan )
            m_isPeerWindowOwn = true;
        m_foreignAcksSince = 0;
        return true;
    }
    if ( m_areAcksAuthenticated && !m_isPeerWindowOwn )
    {
        // nothing of this end is acknowledged meanwhile, and a peer that is far ahead does not even take it
        if ( 0 == m_foreignAcksSince )
            m_foreignAcksSince = now;
        if ( now <= m_foreignAcksSince + MostForeignAcksUs )
            return true;
    }
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNBalancedLinkSender: An acknowledgement of a packet that was never sent" );
    return !m_areAcksAuthenticated;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::SetAcksAuthenticated( bool areAuthenticated )
{GUCEF_TRACE;

    if ( areAuthenticated && !m_areAcksAuthenticated )
    {
        m_firstProtected = m_nextSequence;
        m_isPeerWindowOwn = false;
        m_foreignAcksSince = 0;
        m_peerSendTime = 0;
        m_peerPauseUs = 0;

        // anybody could have sent what was measured until here: it starts again, also for the packets that are on their way
        m_recovery.OnPathChanged( m_now );
        m_ownBudget.OnPathChanged( m_now );
        if ( GUCEF_NULL != m_ownBudget.GetController() )
            m_ownBudget.GetController()->Start( m_now, m_plan );
        ApplyPacketSize();
    }
    m_areAcksAuthenticated = areAuthenticated;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::OnPacketNotSent( UInt64 now, UInt32 maxPacketSize )
{GUCEF_TRACE;

    // to the controller it is a packet that is lost
    NoteTime( now );
    if ( m_transportIsReliable )
        return false;
    if ( 0 != maxPacketSize && maxPacketSize < m_maxPacketSize )
        SetMaxPacketSize( maxPacketSize );
    if ( m_isLastPlain || 0 == m_lastSequence )
        return 0 != maxPacketSize;
    if ( 0 != maxPacketSize )
        TakeBack( now, m_lastSequence, maxPacketSize );
    else
        Repair( m_lastSequence );
    return 0 != maxPacketSize;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::IsLastAckWanted( void ) const
{GUCEF_TRACE;

    return m_isLastAckWanted;
}

/*-------------------------------------------------------------------------*/

/** The least rate is for a path that carries packets */
void
CDRNBalancedLinkSender::WatchLoss( UInt64 now )
{GUCEF_TRACE;

    if ( now < m_lossWindowTime + LossWindowUs )
        return;
    UInt64 acknowledged = m_recovery.GetPacketsAcknowledged();
    UInt64 lost = m_recovery.GetPacketsLost() - m_recovery.GetPacketsNotLost();
    UInt64 newAcknowledged = acknowledged - m_lossWindowAcknowledged;
    UInt64 newLost = lost > m_lossWindowLost ? lost - m_lossWindowLost : 0;
    UInt64 all = newAcknowledged + newLost;
    m_lossWindowTime = now;
    m_lossWindowAcknowledged = acknowledged;
    m_lossWindowLost = lost;
    if ( 0 == all )
        return;
    m_lossWindowsBad = 4 * newLost > all ? m_lossWindowsBad + 1 : 0;
    if ( m_lossWindowsBad >= LossWindowsToEnd )
        m_isLeastRateOff = true;
    if ( 10 * newLost < all )
        m_isLeastRateOff = false;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::DropExpired( UInt64 now )
{GUCEF_TRACE;

    if ( 0 == m_unreliableCount )
        return;
    for ( UInt32 q=0; q<QueueCount; ++q )
    {
        for ( UInt32 k=0; k<DRN_PACKETKIND_COUNT; ++k )
        {
            // the wait begins with the first pass that sees a message, however long ago the one before it was
            CUnreliableQueue& queue = m_unreliable[ q ][ k ];
            for ( ; queue.unseen > 0; --queue.unseen )
                queue.entries[ queue.entries.size() - queue.unseen ].time = now;
            const UInt64 waited = queue.IsEmpty() ? 0 : now - queue.entries[ queue.firstEntry ].time;
            if ( waited <= FreshUnreliableWaitUs / 2 )
                queue.lateSince = 0;
            else
            if ( 0 == queue.lateSince && waited > FreshUnreliableWaitUs )
                queue.lateSince = now;
            const UInt32 mostWait = 0 != queue.lateSince && now > queue.lateSince + MaxUnreliableWaitUs ? FreshUnreliableWaitUs : MaxUnreliableWaitUs;
            while ( !queue.IsEmpty() && now > queue.entries[ queue.firstEntry ].time + mostWait )
            {
                UInt32 size = queue.entries[ queue.firstEntry ].size;
                queue.RemoveFirst();
                --m_waitingCount[ q ];
                --m_unreliableCount;
                m_unreliableBytes -= size;
                m_queuedBytes[ q % DRN_SENDCLASS_COUNT ] -= size;
                ++m_expiredMessages;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::SetAckConditions( void )
{GUCEF_TRACE;

    CIDRNCongestionController* controller = GetBudget().GetController();
    bool isMeasured = GUCEF_NULL != controller && controller->IsPathMeasured();
    m_receiver->SetAckConditions( m_isBehindOthers, isMeasured ? controller->GetBandwidth() : DRN_UNLIMITED );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::Tick( UInt64 now )
{GUCEF_TRACE;

    if ( 0 != m_passTime && now > m_passTime )
    {
        UInt64 interval = now - m_passTime;
        UInt32 usual = m_passIntervalUs - m_passIntervalUs / 8;
        usual = interval > usual ? (UInt32) ( interval < MostPassIntervalUs ? interval : MostPassIntervalUs ) : usual;
        m_passIntervalUs = usual > LeastPassIntervalUs ? usual : LeastPassIntervalUs;
        SetPacerLimits();
    }
    m_passTime = now;
    NoteTime( now );
    MeasureEndsWait();
    if ( GUCEF_UINT32MAX != m_refusedSize && now >= m_refusedUntil )
        RetryRefused();

    UpdateAllowedQueue( now );
    m_isBehindOthers = GetBudget().IsBehindOthers( m_connection );
    if ( !m_transportIsReliable )
    {
        UInt32 peerAckWaitUs = m_receiver->GetPeerAckWait();
        if ( peerAckWaitUs != m_peerAckWaitUs )
        {
            m_peerAckWaitUs = peerAckWaitUs;
            m_recovery.SetTimes( m_peerAckWaitUs + UsualPassIntervalUs, m_plan.m_minRetransmitTimeoutUs );
        }

        UInt32 sequence = 0;
        bool isAnyLost = false;
        while ( m_recovery.TakeLost( now, sequence ) )
        {
            Repair( sequence );
            isAnyLost = true;
        }
        if ( isAnyLost )
        {
            CDRNDeliverySample sample;
            m_headerRanges.Clear();
            m_recovery.OnAcknowledged( now, m_headerRanges, sample );
            GetBudget().OnAcknowledged( m_connection, sample );
        }

        // packets of which nothing has to arrive say little when the last of them are lost
        bool isAnythingOpen = m_awaitedParts > 0 || HasQueuedOutput();
        UInt32 probes = m_recovery.TakeProbes( now );
        if ( probes > 0 && isAnythingOpen )
            m_probesDue = m_isOperational ? probes : 1;
        if ( m_recovery.TakePersistentLoss( now ) && isAnythingOpen && m_isOperational )
        {
            GetBudget().OnPersistentLoss( m_connection, now );
            m_isLeastRateOff = true;
        }
        WatchLoss( now );
        if ( m_isOperational )
            DropExpired( now );
        SetAckConditions();
    }
    GetBudget().SetActive( m_connection, now, HasQueuedOutput() );
    if ( m_isOperational )
        m_pacer.GetCredit( now, GetSendRate( now ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::OnPathChanged( UInt64 now )
{GUCEF_TRACE;

    NoteTime( now );
    m_recovery.OnPathChanged( now );
    if ( GUCEF_NULL == m_budget )
        m_ownBudget.OnPathChanged( now );

    // the loss was that of the path before, and so was what it did not take
    m_refusedUntil = 0;
    m_isLeastRateOff = false;
    m_lossWindowsBad = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::SetMaxPacketSize( UInt32 maxPacketSize )
{GUCEF_TRACE;

    if ( maxPacketSize == m_maxPacketSize )
        return;
    m_refusedUntil = maxPacketSize > m_maxPacketSize ? 0 : m_refusedUntil;
    m_maxPacketSize = maxPacketSize;
    ApplyPacketSize();
    if ( m_transportIsReliable )
        return;

    // in the queues are messages of which nothing left, except for the first one of each
    for ( UInt32 q=0; q<=QueueCount; ++q )
    {
        for ( UInt32 k=0; k<( QueueCount == q ? 1 : (UInt32) DRN_PACKETKIND_COUNT ); ++k )
        {
            const CMessageQueue& queue = QueueCount == q ? m_ordered : m_unordered[ q ][ k ];
            for ( UInt32 index=queue.first; NoMessage != index; index=m_messages[ index ]->next )
                if ( 0 == m_messages[ index ]->partsSent )
                    SplitMessage( *m_messages[ index ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBalancedLinkSender::GetNextTime( UInt64 now ) const
{GUCEF_TRACE;

    if ( m_probesDue > 0 )
        return now;
    UInt64 next = m_transportIsReliable ? DRN_TIME_NEVER : m_recovery.GetNextTime();

    // on a path that carries nothing a probe has time until the next usual pass
    if ( m_isLeastRateOff && next < now + UsualPassIntervalUs )
        next = now + UsualPassIntervalUs;
    if ( IsAnythingSendable( false ) )
    {
        if ( !m_isOperational )
            return now;
        if ( m_transportIsReliable )
            return now + UsualPassIntervalUs;       // the transport is asked again then
        if ( m_recovery.IsFull() )
            return next > now ? next : now;         // an acknowledgement or a loss makes room
        UInt64 peerTime = m_peerAllowance.GetNextTime();
        if ( m_recovery.GetBytesInFlight() < GetBudget().GetMaxBytesInFlight( m_connection ) )
        {
            // files that nobody waits behind go as much at a time as one pass gives, others packet by packet
            UInt64 credit = m_pacer.GetNextTime( 1 );
            if ( credit > now && !m_isBehindOthers && !IsAnythingSendable( true ) )
                credit = credit > now + UsualPassIntervalUs ? credit : now + UsualPassIntervalUs;
            credit = credit > peerTime ? credit : peerTime;
            if ( credit < next )
                next = credit;
        }
        if ( 0 != GetLeastRate() && !m_isLeastRateOff && IsAnythingSendable( true ) )
        {
            UInt64 credit = m_leastPacer.GetNextTime( 1 );
            credit = credit > peerTime ? credit : peerTime;
            if ( credit < next )
                next = credit;
        }
    }
    return next > now ? next : now;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkSender::GetLastSequence( void ) const
{GUCEF_TRACE;

    return m_lastSequence;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkSender::WasSentAt( UInt32 sequence, UInt64 sendTime ) const
{GUCEF_TRACE;

    if ( 0 == sequence || m_sent.empty() )
        return false;
    const CSentPacket& sent = m_sent[ sequence & ( (UInt32) m_sent.size() - 1 ) ];
    return sent.sequence == sequence && sent.sendTime == sendTime;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkSender::GetNextSequence( void ) const
{GUCEF_TRACE;

    return m_nextSequence;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkSender::GetUnackedCount( void ) const
{GUCEF_TRACE;

    return m_transportIsReliable ? 0 : m_keptParts;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBalancedLinkSender::GetBytesInFlight( void ) const
{GUCEF_TRACE;

    return m_recovery.GetBytesInFlight();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBalancedLinkSender::GetSendRate( UInt64 now ) const
{GUCEF_TRACE;

    UInt64 rate = GetBudget().GetSendRate( m_connection, now );
    return rate < m_maxSendRate ? rate : m_maxSendRate;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkSender::GetSmoothedRtt( void ) const
{GUCEF_TRACE;

    return m_recovery.GetSmoothedRtt();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBalancedLinkSender::GetFileAllowance( UInt64 now ) const
{GUCEF_TRACE;

    const CIDRNCongestionController* controller = GetBudget().GetController();
    if ( GUCEF_NULL == controller )
        return 0;

    // on a stream the rate is that of filling its transport up, not that of the path
    UInt64 rate = m_transportIsReliable ? controller->GetBandwidth() : GetSendRate( now );
    UInt64 waiting = MostWaitingFileBytes;
    if ( rate < DRN_UNLIMITED / ( PassesOfFiles * (UInt64) MostPassIntervalUs ) )
        waiting = rate * PassesOfFiles * m_passIntervalUs / OneSecondUs;
    waiting = waiting > LeastWaitingFileBytes ? waiting : LeastWaitingFileBytes;
    waiting = waiting < MostWaitingFileBytes ? waiting : MostWaitingFileBytes;

    // what the path holds. The lane holds no more packets than its window
    UInt64 path = 0;
    if ( m_transportIsReliable )
    {
        path = rate * m_plan.m_allowedQueueUs / OneSecondUs;
    }
    else
    {
        const UInt64 lane = (UInt64) ( DRN_RELIABLE_LANE_WINDOW - WindowBesideFiles ) * GetLinePacketSize();
        path = GetBudget().GetMaxBytesInFlight( m_connection );
        path = path < lane ? path : lane;
    }
    return path + waiting;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBalancedLinkSender::GetExpiredMessageCount( void ) const
{GUCEF_TRACE;

    return m_expiredMessages;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkSender::AddStats( CDRNLinkStats& stats ) const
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
