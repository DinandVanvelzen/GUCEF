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

#ifndef GUCEF_DRN_CIDRNLINKSENDER_H
#include "gucefDRN_CIDRNLinkSender.h"
#define GUCEF_DRN_CIDRNLINKSENDER_H
#endif /* GUCEF_DRN_CIDRNLINKSENDER_H ? */

#ifndef GUCEF_DRN_CDRNPACKETCODEC_H
#include "gucefDRN_CDRNPacketCodec.h"
#define GUCEF_DRN_CDRNPACKETCODEC_H
#endif /* GUCEF_DRN_CDRNPACKETCODEC_H ? */

#include "gucefDRN_CDRNBalancedLinkReceiver.h"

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

static const UInt32 HeldRingSize = DRN_RELIABLE_LANE_WINDOW;

/** The sequences the header of a packet reaches: the newest and the 32 before it */
static const UInt32 HeaderSpan = 33;

/** So many packets later a packet that leaves anyway has the ranges again: half of what the header reaches */
static const UInt32 PacketsPerRanges = 16;

/** After this time packets that cannot carry ranges leave the acknowledgement owed as well: a peer that waits for ranges sends few packets */
static const UInt32 RangesIntervalUs = 25000;

/** Beside a connection that goes first */
static const UInt32 UrgentAckPackets = 2;
static const UInt32 UrgentAckDelayUs = 1000;

/** While a reliable message is missing: its lane goes on only when the peer hears of the loss and of what came in place of it */
static const UInt32 MissingAckPackets = 8;
static const UInt32 MissingAckDelayUs = 1000;

/** What a packet that only acknowledges takes of a line: UDP and IP headers, header and tag of the packet, a few ranges */
static const UInt32 AckPacketBytes = 100;

/** The part of the path such packets may take: one in so many bytes */
static const UInt32 AckPathShare = 20;

/** The most that a slow path makes an acknowledgement wait, in microseconds */
static const UInt32 MaxAckIntervalUs = 100000;

/**
 *  When even the shortest wait of so many packets on the way back is this much longer than without a queue, and by more than a delay
 *  that varies explains, more is sent there than the path takes. The packets that only acknowledge go half as often then, and
 *  slowly more often again without such a queue
 */
static const UInt32 WayBackQueueUs = 5000;
static const UInt32 WayBackSamples = 8;
static const UInt32 FirstWayBackIntervalUs = 4000;
static const UInt32 WayBackFadePart = 32;

/**
 *  The most that such a queue makes an acknowledgement wait. A way that became longer, or a clock that was set, looks the same for some
 *  seconds: it must not cost a transfer much
 */
static const UInt32 MaxWayBackIntervalUs = 40000;

/** For so long, and up to twice as long, the shortest time on the way back counts as the one without a queue */
static const UInt64 WayBackBaseUs = 5000000;

/** In microseconds: how soon the peer hears again of a longest wait that became longer, or less than half */
static const UInt32 LongerWaitIntervalUs = 100000;
static const UInt32 ShorterWaitIntervalUs = 1000000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNBalancedLinkReceiver::CHeldMessage::CHeldMessage( void )
    : used( false )
    , laneSequence( 0 )
    , msgClass( 0 )
    , opcode( 0 )
    , packetKind( DRN_PACKETKIND_AEAD )
    , payload()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkReceiver::CFragmentAssembly::CFragmentAssembly( void )
    : msgClass( 0 )
    , opcode( 0 )
    , lane( 0 )
    , totalSize( 0 )
    , count( 0 )
    , partSize( 0 )
    , heldBytes( 0 )
    , received( 0 )
    , packetKind( DRN_PACKETKIND_AEAD )
    , got()
    , data()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkReceiver::CDRNBalancedLinkReceiver( void )
    : CIDRNLinkReceiver()
    , m_sender( GUCEF_NULL )
    , m_transportIsReliable( true )
    , m_ackDelayUs( 0 )
    , m_ackEveryPackets( 0 )
    , m_receiveWindow()
    , m_plainReceiveWindow()
    , m_highestReceivedSendTime( 0 )
    , m_highestReceivedLocalTime( 0 )
    , m_ackOwed( false )
    , m_ackOwedSince( 0 )
    , m_packetsSinceAck( 0 )
    , m_gapUnacked( false )
    , m_lastGapAckTime( 0 )
    , m_lastAckTime( 0 )
    , m_cannotWait( false )
    , m_isProtectedAwaited( false )
    , m_isAckChecked( false )
    , m_lastBeforeKeys( 0 )
    , m_isPeerOperational( false )
    , m_peerOperationalFrom( 0 )
    , m_isUrgent( false )
    , m_ackIntervalUs( 0 )
    , m_wayBackIntervalUs( 0 )
    , m_wayBackEchoTime( 0 )
    , m_wayBackSamples( 0 )
    , m_wayBackLeastUs( 0 )
    , m_wayBackMostUs( 0 )
    , m_wayBackBaseTime( 0 )
    , m_rangesEnabled( false )
    , m_ranges()
    , m_peerRanges()
    , m_toldUpTo( 0 )
    , m_tellingSequence( 0 )
    , m_tellingUpTo( 0 )
    , m_packetsSinceRanges( 0 )
    , m_lastRangesTime( 0 )
    , m_isAllTold( false )
    , m_plainReceived( 0 )
    , m_lastPassTime( 0 )
    , m_passIntervalUs( 0 )
    , m_lastPassIntervalUs( 0 )
    , m_announcedWaitUs( 0 )
    , m_announceTime( 0 )
    , m_peerAckWaitUs( CDRNLinkReliability::DefaultAckWait )
    , m_lane2Any( false )
    , m_lane2Newest( 0 )
    , m_lane0Expected( 0 )
    , m_held()
    , m_heldCount( 0 )
    , m_heldRingSize( 0 )
    , m_lane1Base( 0 )
    , m_lane1Ahead( 0 )
    , m_wasMissing( false )
    , m_fragments()
    , m_fragmentBytes( 0 )
    , m_preAuthRestricted( false )
    , m_maxMessageSize( 0 )
    , m_maxFragmentGroups( 0 )
    , m_maxFragmentBytes( 0 )
    , m_limitViolation( CDRNLinkReliability::LIMIT_NONE )
    , m_refusal( CDRNLinkReliability::PACKET_ACCEPTED )
    , m_stats()
{GUCEF_TRACE;

    memset( m_lane1Received, 0, sizeof( m_lane1Received ) );
    m_wayBackBaseUs[ 0 ] = 0;
    m_wayBackBaseUs[ 1 ] = 0;
}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkReceiver::~CDRNBalancedLinkReceiver()
{GUCEF_TRACE;

    ClearFragments();
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::ClearFragments( void )
{GUCEF_TRACE;
    TFragmentMap::iterator i = m_fragments.begin();
    while ( i != m_fragments.end() )
    {
        GUCEF_DELETE (*i).second;
        ++i;
    }
    m_fragments.clear();
    m_fragmentBytes = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::Reset( UInt64 now, const CDRNLinkPlan& plan, CIDRNLinkSender& sender )
{GUCEF_TRACE;

    m_sender = &sender;
    m_transportIsReliable = plan.m_transportIsReliable;
    m_plainReceiveWindow.Reset();
    m_lastAckTime = 0;
    m_isProtectedAwaited = false;
    m_isAckChecked = false;
    m_lastBeforeKeys = 0;
    m_isPeerOperational = false;
    m_peerOperationalFrom = 0;
    m_isUrgent = false;
    m_ackIntervalUs = 0;
    m_wayBackIntervalUs = 0;
    m_wayBackEchoTime = 0;
    m_wayBackSamples = 0;
    m_wayBackLeastUs = 0;
    m_wayBackMostUs = 0;
    m_wayBackBaseTime = 0;
    m_isAllTold = false;
    m_plainReceived = 0;
    m_lastPassTime = 0;
    m_passIntervalUs = 0;
    m_lastPassIntervalUs = 0;
    m_announcedWaitUs = 0;
    m_announceTime = 0;
    m_peerAckWaitUs = CDRNLinkReliability::DefaultAckWait;
    m_held.clear();
    m_heldRingSize = 0;
    if ( !m_transportIsReliable )
    {
        m_held.resize( HeldRingSize );
        m_heldRingSize = HeldRingSize;
    }
    ForgetReceived( now );
    m_preAuthRestricted = false;
    m_limitViolation = CDRNLinkReliability::LIMIT_NONE;
    m_stats.Clear();
    ApplyPlan( plan );
}

/*-------------------------------------------------------------------------*/

/** As if no packet with a sequence, and no message, came yet */
void
CDRNBalancedLinkReceiver::ForgetReceived( UInt64 now )
{GUCEF_TRACE;

    m_receiveWindow.Reset();
    m_highestReceivedSendTime = 0;
    m_highestReceivedLocalTime = 0;
    m_ackOwed = false;
    m_ackOwedSince = 0;
    m_cannotWait = false;
    m_packetsSinceAck = 0;
    m_gapUnacked = false;
    m_lastGapAckTime = now;
    m_toldUpTo = 0;
    m_tellingSequence = 0;
    m_tellingUpTo = 0;
    m_packetsSinceRanges = 0;
    m_lastRangesTime = 0;

    m_lane2Any = false;
    m_lane2Newest = 0;
    m_lane0Expected = 0;
    for ( size_t i=0; i<m_held.size(); ++i )
        m_held[ i ].used = false;
    m_heldCount = 0;
    m_lane1Base = 0;
    m_lane1Ahead = 0;
    m_wasMissing = false;
    memset( m_lane1Received, 0, sizeof( m_lane1Received ) );
    ClearFragments();
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::AwaitProtected( void )
{GUCEF_TRACE;

    m_isProtectedAwaited = true;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::ForgetUnprotected( UInt64 now )
{GUCEF_TRACE;

    ForgetReceived( now );
    m_lane0Expected = 1;
    m_isProtectedAwaited = false;
    m_isAckChecked = true;
    m_lastBeforeKeys = m_sender->GetLastSequence();
    m_isPeerOperational = false;
}

/*-------------------------------------------------------------------------*/

/**
 *  Whether the acknowledgement in the header of a packet with the keys says what the peer got: any does from the first packet on
 *  that shows that the peer is operational, as it forgot by then what came without the keys. In one before that it can only be
 *  known by the time it echoes, which nobody knows who did not see the packet
 *  @param isOperational the packet has a message that only an operational link sends
 */
bool
CDRNBalancedLinkReceiver::IsAckGenuine( const CDRNPacketHeader& header, bool isOperational )
{GUCEF_TRACE;

    if ( m_isPeerOperational && !DRNIsNewerSequence( m_peerOperationalFrom, header.sequence ) )
        return true;
    if ( !isOperational )
    {
        if ( !m_sender->WasSentAt( header.ackSequence, header.echoTime ) )
            return false;
        if ( !DRNIsNewerSequence( header.ackSequence, m_lastBeforeKeys ) )
            return true;
    }
    m_isPeerOperational = true;
    m_peerOperationalFrom = header.sequence;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::ApplyPlan( const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_ackDelayUs = plan.m_ackDelayUs;
    m_ackEveryPackets = plan.m_ackEveryPackets;
    m_rangesEnabled = !m_transportIsReliable && plan.HasFeature( DRN_FEATURE_ACK_RANGES );
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::ResizeHeldRing( UInt32 newSize )
{GUCEF_TRACE;

    if ( m_transportIsReliable || newSize == m_heldRingSize )
        return;

    // the messages held back move to their slot in the ring of the new size
    THeldVector resized( newSize );
    for ( UInt32 i=0; i<m_held.size(); ++i )
    {
        CHeldMessage& from = m_held[ i ];
        if ( !from.used )
            continue;
        CHeldMessage& to = resized[ from.laneSequence & ( newSize - 1 ) ];
        to.used = true;
        to.laneSequence = from.laneSequence;
        to.msgClass = from.msgClass;
        to.opcode = from.opcode;
        to.packetKind = from.packetKind;
        to.payload.Swap( from.payload );
    }
    m_held.swap( resized );
    m_heldRingSize = newSize;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::SetPreAuthRestricted( bool restricted )
{GUCEF_TRACE;

    m_preAuthRestricted = restricted;
    ResizeHeldRing( restricted ? DRN_PREAUTH_HOLD_SLOTS : HeldRingSize );
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::SetReceiveLimits( UInt32 maxMessageSize, UInt32 maxFragmentGroups, UInt32 maxFragmentBytes )
{GUCEF_TRACE;

    m_maxMessageSize = maxMessageSize;
    m_maxFragmentGroups = maxFragmentGroups;
    m_maxFragmentBytes = maxFragmentBytes;
}

/*-------------------------------------------------------------------------*/

CDRNLinkReliability::TLimitViolation
CDRNBalancedLinkReceiver::GetLimitViolation( void ) const
{GUCEF_TRACE;
    return m_limitViolation;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkReceiver::GetOpenFragmentGroups( void ) const
{GUCEF_TRACE;
    return (UInt32) m_fragments.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkReceiver::GetOpenFragmentBytes( void ) const
{GUCEF_TRACE;
    return m_fragmentBytes;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkReceiver::IsAckOwed( void ) const
{GUCEF_TRACE;

    return m_ackOwed && !m_rangesEnabled;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkReceiver::GetAckDelay( void ) const
{GUCEF_TRACE;

    if ( m_wasMissing && m_ackDelayUs > MissingAckDelayUs )
        return MissingAckDelayUs;
    return m_isUrgent && m_ackDelayUs > UrgentAckDelayUs ? UrgentAckDelayUs : m_ackDelayUs;
}

/*-------------------------------------------------------------------------*/

/** Reliable messages came after one that did not */
bool
CDRNBalancedLinkReceiver::IsAnythingMissing( void ) const
{GUCEF_TRACE;

    return m_heldCount > 0 || m_lane1Ahead > 0;
}

/*-------------------------------------------------------------------------*/

/** So many packets wait for an acknowledgement that it does not wait for the delay */
bool
CDRNBalancedLinkReceiver::IsEnoughOwed( void ) const
{GUCEF_TRACE;

    // the header tells of 33 packets and no more
    const UInt32 most = m_rangesEnabled || ( 0 != m_ackEveryPackets && m_ackEveryPackets < 32 ) ? m_ackEveryPackets : 32;
    if ( ( 0 != most && m_packetsSinceAck >= most ) || ( m_wasMissing && ( m_packetsSinceAck >= MissingAckPackets || !IsAnythingMissing() ) ) )
        return true;
    return m_isUrgent && m_packetsSinceAck >= UrgentAckPackets;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::SetAckConditions( bool isUrgent, UInt64 bytesPerSecond )
{GUCEF_TRACE;

    m_isUrgent = isUrgent;
    m_ackIntervalUs = m_wayBackIntervalUs;
    if ( DRN_UNLIMITED == bytesPerSecond )
        return;
    UInt64 interval = MaxAckIntervalUs;
    if ( bytesPerSecond > 0 )
        interval = (UInt64) AckPacketBytes * AckPathShare * 1000000 / bytesPerSecond;
    interval = interval < MaxAckIntervalUs ? interval : MaxAckIntervalUs;
    m_ackIntervalUs = interval > m_ackIntervalUs ? (UInt32) interval : m_ackIntervalUs;
}

/*-------------------------------------------------------------------------*/

/**
 *  How long the packets of this side are on their way, by the clocks of both sides: only the differences say something. Unlike the
 *  time of a round trip it has nothing of the queue that the packets of the peer make, and it needs no message of this side
 */
void
CDRNBalancedLinkReceiver::MeasureWayBack( UInt64 now, const CDRNPacketHeader& header )
{GUCEF_TRACE;

    if ( 0 == header.echoTime || header.echoTime == m_wayBackEchoTime )
        return;
    m_wayBackEchoTime = header.echoTime;
    const Int64 onTheWayUs = (Int64) ( header.sendTime - header.echoHold - header.echoTime );
    if ( 0 == m_wayBackBaseTime || now >= m_wayBackBaseTime + WayBackBaseUs )
    {
        m_wayBackBaseUs[ 0 ] = 0 == m_wayBackBaseTime ? onTheWayUs : m_wayBackBaseUs[ 1 ];
        m_wayBackBaseUs[ 1 ] = onTheWayUs;
        m_wayBackBaseTime = now;
    }
    if ( onTheWayUs < m_wayBackBaseUs[ 1 ] )
        m_wayBackBaseUs[ 1 ] = onTheWayUs;
    if ( 0 == m_wayBackSamples || onTheWayUs < m_wayBackLeastUs )
        m_wayBackLeastUs = onTheWayUs;
    if ( 0 == m_wayBackSamples || onTheWayUs > m_wayBackMostUs )
        m_wayBackMostUs = onTheWayUs;
    if ( ++m_wayBackSamples < WayBackSamples )
        return;

    m_wayBackSamples = 0;
    const Int64 baseUs = m_wayBackBaseUs[ 0 ] < m_wayBackBaseUs[ 1 ] ? m_wayBackBaseUs[ 0 ] : m_wayBackBaseUs[ 1 ];
    const UInt64 variationUs = (UInt64) m_wayBackMostUs - (UInt64) m_wayBackLeastUs;
    if ( (UInt64) m_wayBackLeastUs - (UInt64) baseUs > WayBackQueueUs + variationUs / 2 )
    {
        m_wayBackIntervalUs = 0 == m_wayBackIntervalUs ? FirstWayBackIntervalUs : 2 * m_wayBackIntervalUs;
        m_wayBackIntervalUs = m_wayBackIntervalUs < MaxWayBackIntervalUs ? m_wayBackIntervalUs : MaxWayBackIntervalUs;
    }
    else
        m_wayBackIntervalUs = m_wayBackIntervalUs > FirstWayBackIntervalUs / 2 ? m_wayBackIntervalUs - m_wayBackIntervalUs / WayBackFadePart : 0;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkReceiver::TakeAckWait( UInt64 now, UInt32& waitUs )
{GUCEF_TRACE;

    if ( !m_rangesEnabled )
        return false;

    // whole milliseconds with a quarter to spare: small changes are not worth a message
    UInt64 longest = GetAckDelay() > m_ackIntervalUs ? GetAckDelay() : m_ackIntervalUs;
    longest += m_passIntervalUs;
    longest = longest < CDRNLinkReliability::MaxAckWait ? longest : CDRNLinkReliability::MaxAckWait;
    UInt64 spared = ( longest + longest / 4 + 999 ) / 1000 * 1000;
    UInt32 announced = spared < CDRNLinkReliability::MaxAckWait ? (UInt32) spared : CDRNLinkReliability::MaxAckWait;
    if ( 0 != m_announcedWaitUs )
    {
        UInt64 elapsed = CDRNLinkReliability::GetElapsed( now, m_announceTime );
        bool isLonger = longest > m_announcedWaitUs && elapsed >= LongerWaitIntervalUs;
        bool isShorter = announced <= m_announcedWaitUs / 2 && elapsed >= ShorterWaitIntervalUs;
        if ( !isLonger && !isShorter )
            return false;
    }
    m_announcedWaitUs = 0 != announced ? announced : 1;
    m_announceTime = now;
    waitUs = m_announcedWaitUs;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkReceiver::GetPeerAckWait( void ) const
{GUCEF_TRACE;

    return m_peerAckWaitUs;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkReceiver::IsAckDue( UInt64 now ) const
{GUCEF_TRACE;

    if ( m_transportIsReliable )
        return false;
    if ( m_rangesEnabled && CDRNLinkReliability::GetElapsed( now, m_lastAckTime ) < m_ackIntervalUs )
        return false;
    if ( m_gapUnacked && CDRNLinkReliability::GetElapsed( now, m_lastGapAckTime ) >= CDRNLinkReliability::GapAckInterval )
        return true;
    if ( !m_ackOwed )
        return false;
    if ( IsEnoughOwed() || m_cannotWait )
        return true;
    return CDRNLinkReliability::GetElapsed( now, m_ackOwedSince ) >= GetAckDelay();
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkReceiver::IsAckDueWithinPass( UInt64 now ) const
{GUCEF_TRACE;

    if ( !IsAckDue( now ) )
        return false;
    return !m_rangesEnabled || m_gapUnacked || IsEnoughOwed();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNBalancedLinkReceiver::GetNextAckTime( void ) const
{GUCEF_TRACE;

    if ( m_transportIsReliable )
        return DRN_TIME_NEVER;
    UInt64 next = m_gapUnacked ? m_lastGapAckTime + CDRNLinkReliability::GapAckInterval : DRN_TIME_NEVER;
    if ( m_ackOwed )
    {
        UInt64 owed = IsEnoughOwed() || m_cannotWait ? m_ackOwedSince : m_ackOwedSince + GetAckDelay();
        if ( owed < next )
            next = owed;
    }
    if ( m_rangesEnabled && next < m_lastAckTime + m_ackIntervalUs )
        next = m_lastAckTime + m_ackIntervalUs;
    return next;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::FillHeader( UInt64 now, CDRNPacketHeader& header ) const
{GUCEF_TRACE;

    if ( !m_receiveWindow.HasAny() )
        return;
    header.ackSequence = m_receiveWindow.GetHighest();
    header.ackBits = m_receiveWindow.GetAckBits();
    header.echoTime = m_highestReceivedSendTime;
    header.echoHold = now >= m_highestReceivedLocalTime ? now - m_highestReceivedLocalTime : 0;
}

/*-------------------------------------------------------------------------*/

/** How many of the newest sequences the peer may not know the fate of */
UInt32
CDRNBalancedLinkReceiver::GetUntoldSpan( void ) const
{GUCEF_TRACE;

    return m_receiveWindow.HasAny() ? m_receiveWindow.GetHighest() - m_toldUpTo : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNBalancedLinkReceiver::GetAckRangesSize( UInt64 now )
{GUCEF_TRACE;

    m_ranges.Clear();
    if ( !m_rangesEnabled )
        return 0;
    UInt32 span = GetUntoldSpan();
    if ( span <= HeaderSpan )
    {
        m_isAllTold = true;
        return 0;
    }
    if ( m_packetsSinceRanges < PacketsPerRanges && !IsAckDue( now ) )
        return 0;
    // also when they name nothing that the header does not: only they say that what came before it did not arrive
    m_receiveWindow.GetRanges( span, m_ranges );
    UInt64 hold = CDRNLinkReliability::GetElapsed( now, m_highestReceivedLocalTime );
    m_ranges.SetAckDelay( hold < GUCEF_UINT32MAX ? (UInt32) hold : GUCEF_UINT32MAX );
    m_ranges.SetPlainReceived( m_plainReceived );
    return CDRNPacketCodec::GetMessageSize( DRN_LINK_ACK_RANGES, DRN_LANE_UNRELIABLE, 0, m_ranges.GetEncodedSize() );
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::WriteAckRanges( UInt64 now, CDRNWireWriter& writer )
{GUCEF_TRACE;

    if ( m_ranges.IsEmpty() )
        return;
    writer.WriteUInt8( DRN_MSGCLASS_LINK );
    writer.WriteVarUInt32( DRN_LINK_ACK_RANGES );
    writer.WriteUInt8( DRN_LANE_UNRELIABLE );
    writer.WriteVarUInt32( m_ranges.GetEncodedSize() );
    m_ranges.Write( writer );
    m_isAllTold = true;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::OnAckSent( UInt64 now )
{GUCEF_TRACE;

    m_lastAckTime = now;
    if ( m_rangesEnabled )
    {
        bool isAllTold = m_isAllTold || GetUntoldSpan() <= HeaderSpan;
        m_isAllTold = false;
        if ( isAllTold )
        {
            m_packetsSinceRanges = 0;
            m_lastRangesTime = now;
        }
        if ( isAllTold && 0 == m_tellingSequence && m_receiveWindow.HasAny() )
        {
            m_tellingSequence = m_sender->GetLastSequence();
            m_tellingUpTo = m_receiveWindow.GetHighest();
        }

        // a packet of another kind cannot take the ranges: once the header alone no longer reaches back to the last ones, the
        // acknowledgement stays owed for a packet that can
        if ( !isAllTold && ( m_packetsSinceRanges >= 2 * PacketsPerRanges || CDRNLinkReliability::GetElapsed( now, m_lastRangesTime ) >= RangesIntervalUs ) )
            return;
    }
    m_ackOwed = false;
    m_cannotWait = false;
    m_packetsSinceAck = 0;
    m_wasMissing = IsAnythingMissing();
    if ( m_gapUnacked )
    {
        m_gapUnacked = false;
        m_lastGapAckTime = now;
    }
}

/*-------------------------------------------------------------------------*/

/** The peer acknowledged packets of this side: whether the one that tells it what arrived here is one of them */
void
CDRNBalancedLinkReceiver::NoteTold( const CDRNPacketHeader& header, const CDRNAckRanges* ranges )
{GUCEF_TRACE;

    UInt32 back = header.ackSequence - m_tellingSequence;
    bool arrived = 0 == back || ( back <= 32 && 0 != ( header.ackBits & ( 1u << ( back - 1 ) ) ) ) ||
                   ( GUCEF_NULL != ranges && ranges->Contains( m_tellingSequence ) );
    if ( arrived )
        m_toldUpTo = m_tellingUpTo;
    if ( arrived || DRNIsNewerSequence( header.ackSequence, m_tellingSequence ) )
        m_tellingSequence = 0;      // when it was lost the next packet tells the same
}

/*-------------------------------------------------------------------------*/

/** @param packetKind it came in; in another kind the message is refused like every message of the link */
bool
CDRNBalancedLinkReceiver::IsAckRanges( const CDRNMessageView& message, UInt8 packetKind ) const
{GUCEF_TRACE;

    return m_rangesEnabled && DRN_MSGCLASS_LINK == message.msgClass && DRN_LINK_ACK_RANGES == message.opcode && DRN_PACKETKIND_AEAD == packetKind;
}

/*-------------------------------------------------------------------------*/

/**
 *  What a group of fragments counts for in the bytes held: the message, and the mark per part beyond one for every 16
 *  bytes of the message. A sender never makes parts that small, so its messages count for their size alone.
 */
static UInt32
GetHeldBytesOfGroup( UInt32 totalSize, UInt32 count )
{GUCEF_TRACE;
    UInt32 included = totalSize / 16 + 1;
    return count > included ? totalSize + ( count - included ) : totalSize;
}

/*-------------------------------------------------------------------------*/

CDRNBalancedLinkReceiver::CFragment::CFragment( void )
    : group( 0 )
    , index( 0 )
    , count( 0 )
    , totalSize( 0 )
    , offset( 0 )
    , msgClass( 0 )
    , opcode( 0 )
    , partSize( 0 )
    , bytes( 0 )
    , data( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkReceiver::CFragment::Read( const CDRNMessageView& message )
{GUCEF_TRACE;

    CDRNWireReader reader( message.payload, message.payloadSize );
    if ( !reader.ReadVarUInt32( group ) || !reader.ReadVarUInt32( index ) || !reader.ReadVarUInt32( count ) ||
         !reader.ReadVarUInt32( totalSize ) || !reader.ReadVarUInt32( offset ) || !reader.ReadUInt8( msgClass ) ||
         !reader.ReadVarUInt32( opcode ) )
        return false;
    bytes = reader.GetRemaining();
    data = reader.GetCurrentPtr();

    // a fragment lies inside its message, and a message has no more fragments than bytes
    if ( 0 == count || index >= count || offset > totalSize || bytes > totalSize - offset || count > ( 0 == totalSize ? 1 : totalSize ) )
        return false;

    // a message is split in order into parts of one size, the last one has the rest: fragments that keep to that cover
    // it without a gap and without an overlap once all of them are there
    partSize = bytes;
    if ( index + 1 < count )
        return 0 != bytes && (UInt64) index * bytes == offset;
    if ( bytes != totalSize - offset || ( 0 == index ? 0 != offset : ( 0 == offset || 0 != offset % index ) ) )
        return false;
    if ( index > 0 )
        partSize = offset / index;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkReceiver::RefuseForLimit( CDRNLinkReliability::TLimitViolation violation )
{GUCEF_TRACE;

    m_limitViolation = violation;
    m_refusal = CDRNLinkReliability::PACKET_LIMIT_EXCEEDED;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkReceiver::HandleFragment( const CDRNMessageView& message, CIDRNLinkMessageSink& sink )
{GUCEF_TRACE;

    CFragment fragment;
    if ( !fragment.Read( message ) )
    {
        m_refusal = CDRNLinkReliability::PACKET_MALFORMED;
        return false;
    }
    UInt32 group = fragment.group, index = fragment.index, count = fragment.count, totalSize = fragment.totalSize;
    if ( totalSize > CDRNLinkReliability::GetMessageSizeLimit( m_maxMessageSize ) )
        return RefuseForLimit( CDRNLinkReliability::LIMIT_MESSAGE_SIZE );

    CFragmentAssembly* assembly = GUCEF_NULL;
    TFragmentMap::iterator i = m_fragments.find( group );
    if ( i == m_fragments.end() )
    {
        // a new group: within the number of groups and the bytes a peer may have us hold
        if ( 0 != m_maxFragmentGroups && m_fragments.size() >= m_maxFragmentGroups )
            return RefuseForLimit( CDRNLinkReliability::LIMIT_FRAGMENT_GROUPS );
        UInt32 heldBytes = GetHeldBytesOfGroup( totalSize, count );
        if ( 0 != m_maxFragmentBytes && (UInt64) m_fragmentBytes + heldBytes > (UInt64) m_maxFragmentBytes )
            return RefuseForLimit( CDRNLinkReliability::LIMIT_FRAGMENT_BYTES );
        assembly = GUCEF_NEW CFragmentAssembly();
        assembly->data.SetDataSize( totalSize );
        if ( assembly->data.GetDataSize() != totalSize )
        {
            // no memory for the message
            GUCEF_DELETE assembly;
            return RefuseForLimit( CDRNLinkReliability::LIMIT_FRAGMENT_BYTES );
        }
        m_fragmentBytes += heldBytes;
        assembly->msgClass = fragment.msgClass;
        assembly->opcode = fragment.opcode;
        assembly->lane = message.lane;
        assembly->totalSize = totalSize;
        assembly->packetKind = message.packetKind;
        assembly->count = count;
        assembly->partSize = fragment.partSize;
        assembly->heldBytes = heldBytes;
        assembly->got.resize( count, 0 );
        m_fragments[ group ] = assembly;
    }
    else
    {
        assembly = (*i).second;
        if ( assembly->count != count || assembly->totalSize != totalSize || assembly->partSize != fragment.partSize )
        {
            // its message can never be complete: in silence it would be lost, although it was acknowledged
            m_refusal = CDRNLinkReliability::PACKET_PROTOCOL_ERROR;
            return false;
        }
    }

    if ( 0 != assembly->got[ index ] )
        return true;
    assembly->got[ index ] = 1;
    if ( message.packetKind > assembly->packetKind )
        assembly->packetKind = message.packetKind;     // a message joined from fragments has the weakest kind of them
    ++assembly->received;
    if ( fragment.bytes > 0 )
        assembly->data.CopyFrom( fragment.offset, fragment.bytes, fragment.data );

    if ( assembly->received < assembly->count )
        return true;

    m_fragments.erase( group );
    m_fragmentBytes -= assembly->heldBytes;
    CDRNMessageView whole;
    whole.msgClass = assembly->msgClass;
    whole.opcode = assembly->opcode;
    whole.lane = assembly->lane;
    whole.packetKind = assembly->packetKind;
    whole.laneSequence = message.laneSequence;
    whole.payload = static_cast< const UInt8* >( assembly->data.GetConstBufferPtr() );
    whole.payloadSize = assembly->totalSize;
    ++m_stats.m_messagesReceived;
    bool proceed = sink.OnLinkMessage( whole );
    GUCEF_DELETE assembly;
    return proceed;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkReceiver::Deliver( const CDRNMessageView& message, CIDRNLinkMessageSink& sink )
{GUCEF_TRACE;
    if ( DRN_MSGCLASS_LINK == message.msgClass && DRN_LINK_FRAGMENT == message.opcode )
        return HandleFragment( message, sink );
    if ( m_rangesEnabled && DRN_MSGCLASS_LINK == message.msgClass && CDRNLinkReliability::AckWaitOpcode == message.opcode && DRN_PACKETKIND_AEAD == message.packetKind )
    {
        CDRNWireReader reader( message.payload, message.payloadSize );
        UInt32 waitUs = 0;
        if ( reader.ReadVarUInt32( waitUs ) )
            m_peerAckWaitUs = waitUs < CDRNLinkReliability::MaxAckWait ? waitUs : CDRNLinkReliability::MaxAckWait;
        return true;
    }
    ++m_stats.m_messagesReceived;
    return sink.OnLinkMessage( message );
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkReceiver::DeliverLaneOrdered( const CDRNMessageView& message, CIDRNLinkMessageSink& sink )
{GUCEF_TRACE;
    UInt32 laneSequence = message.laneSequence;
    if ( laneSequence == m_lane0Expected )
    {
        ++m_lane0Expected;
        if ( !Deliver( message, sink ) )
            return false;

        // hand out what was held back waiting for this one
        while ( m_heldCount > 0 )
        {
            CHeldMessage& held = m_held[ m_lane0Expected & ( m_heldRingSize - 1 ) ];
            if ( !held.used || held.laneSequence != m_lane0Expected )
                break;
            held.used = false;
            --m_heldCount;
            ++m_lane0Expected;

            // the slot is free for a message that comes while the sink has this one
            CORE::CDynamicBuffer payload;
            payload.Swap( held.payload );
            CDRNMessageView view;
            view.msgClass = held.msgClass;
            view.opcode = held.opcode;
            view.packetKind = held.packetKind;
            view.lane = DRN_LANE_RELIABLE_ORDERED;
            view.laneSequence = held.laneSequence;
            view.payload = static_cast< const UInt8* >( payload.GetConstBufferPtr() );
            view.payloadSize = payload.GetDataSize();
            if ( !Deliver( view, sink ) )
                return false;

            // the memory goes back to the slot, of the ring as it is after the message
            if ( 0 != m_heldRingSize )
            {
                CHeldMessage& slot = m_held[ view.laneSequence & ( m_heldRingSize - 1 ) ];
                if ( !slot.used )
                    payload.Swap( slot.payload );
            }
        }
        return true;
    }

    if ( DRNIsNewerSequence( laneSequence, m_lane0Expected ) )
    {
        if ( laneSequence - m_lane0Expected >= m_heldRingSize )
            return true;    // not reached: CheckBeforeTaking() refused the packet, unacknowledged, so it comes again
        CHeldMessage& held = m_held[ laneSequence & ( m_heldRingSize - 1 ) ];
        if ( held.used )
        {
            ++m_stats.m_duplicateMessages;
            return true;
        }
        held.used = true;
        held.laneSequence = laneSequence;
        held.msgClass = message.msgClass;
        held.opcode = message.opcode;
        held.packetKind = message.packetKind;
        held.payload.SetDataSize( 0 );
        if ( message.payloadSize > 0 )
            held.payload.CopyFrom( 0, message.payloadSize, message.payload );
        ++m_heldCount;
        return true;
    }

    ++m_stats.m_duplicateMessages;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNBalancedLinkReceiver::DeliverLaneUnordered( const CDRNMessageView& message, CIDRNLinkMessageSink& sink )
{GUCEF_TRACE;

    // every lane sequence from the oldest one not received on, within the lane window, is remembered: an older one
    // was received, a newer one is not taken (CheckBeforeTaking())
    UInt32 laneSequence = message.laneSequence;
    if ( DRNIsNewerSequence( m_lane1Base, laneSequence ) || laneSequence - m_lane1Base >= DRN_RELIABLE_LANE_WINDOW )
    {
        ++m_stats.m_duplicateMessages;
        return true;
    }
    UInt32 index = laneSequence & ( DRN_RELIABLE_LANE_WINDOW - 1 );
    UInt32 bit = 1u << ( index & 31 );
    if ( 0 != ( m_lane1Received[ index >> 5 ] & bit ) )
    {
        ++m_stats.m_duplicateMessages;
        return true;
    }
    m_lane1Received[ index >> 5 ] |= bit;
    ++m_lane1Ahead;

    // the oldest one not received moves on over what arrived, freeing the slots for the window's far end
    for ( ;; )
    {
        UInt32 baseIndex = m_lane1Base & ( DRN_RELIABLE_LANE_WINDOW - 1 );
        UInt32 baseBit = 1u << ( baseIndex & 31 );
        if ( 0 == ( m_lane1Received[ baseIndex >> 5 ] & baseBit ) )
            break;
        m_lane1Received[ baseIndex >> 5 ] &= ~baseBit;
        ++m_lane1Base;
        --m_lane1Ahead;
    }
    return Deliver( message, sink );
}

/*-------------------------------------------------------------------------*/

CDRNLinkReliability::TPacketResult
CDRNBalancedLinkReceiver::ProcessPacket( UInt64 now                    ,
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
    m_refusal = CDRNLinkReliability::PACKET_ACCEPTED;
    if ( DRN_PACKETKIND_PLAIN == packetKind )
        return ProcessPlainPacket( packet, packetSize, sink, refusedMessages );

    CDRNWireReader reader( packet, packetSize );
    if ( !CDRNPacketCodec::ReadHeader( reader, header ) )
        return CDRNLinkReliability::PACKET_MALFORMED;

    // a packet is acknowledged only when all of it is taken: before the link is operational nothing but the handshake
    // is, and on a datagram channel no reliable message beyond the window of its lane. Of a packet with more nothing is
    // taken, so the sender sends it again
    bool hasRanges = false;
    bool isOperational = false;
    if ( m_preAuthRestricted || !m_transportIsReliable || ( m_isAckChecked && !m_isPeerOperational ) )
    {
        CDRNLinkReliability::TPacketResult check = CheckBeforeTaking( reader, packetKind, hasRanges, isOperational );
        if ( CDRNLinkReliability::PACKET_ACCEPTED != check )
        {
            if ( CDRNLinkReliability::PACKET_REFUSED == check )
                ++m_stats.m_preAuthRefusedPackets;
            else
            if ( CDRNLinkReliability::PACKET_WINDOW_FULL == check )
                ++m_stats.m_windowRefusedPackets;
            return check;
        }
    }

    bool isCounted = !m_isProtectedAwaited;
    if ( isCounted )
    {
        UInt32 gap = 0;
        if ( !m_receiveWindow.HasAny() )
            m_toldUpTo = header.sequence - 1;
        CDRNSequenceWindow::TAcceptResult accept = m_receiveWindow.Accept( header.sequence, gap );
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
            m_highestReceivedSendTime = header.sendTime;
            m_highestReceivedLocalTime = now;
            lostBefore = gap;
            m_stats.m_packetsLost += gap;
            if ( gap > 0 )
                m_gapUnacked = true;
            if ( GetUntoldSpan() > CDRNSequenceWindow::WindowSize )
                m_toldUpTo = header.sequence - CDRNSequenceWindow::WindowSize;
        }
        else
        {
            // it was told as missing: everything from it on is told again
            if ( !DRNIsNewerSequence( header.sequence, m_toldUpTo ) )
                m_toldUpTo = header.sequence - 1;
            if ( 0 != m_tellingSequence && !DRNIsNewerSequence( header.sequence, m_tellingUpTo ) )
            {
                m_tellingUpTo = header.sequence - 1;
                if ( !DRNIsNewerSequence( m_tellingUpTo, m_toldUpTo ) )
                    m_tellingSequence = 0;
            }
        }
    }
    ++m_stats.m_packetsReceived;
    m_stats.m_bytesReceived += packetSize;

    if ( m_isAckChecked && 0 != header.ackSequence && !IsAckGenuine( header, isOperational ) )
    {
        // neither the sender nor the meter of the link gets it
        header.ackSequence = 0;
        header.ackBits = 0;
        header.echoTime = 0;
        header.echoHold = 0;
    }
    if ( m_rangesEnabled )
        MeasureWayBack( now, header );
    if ( 0 != header.ackSequence || hasRanges )
    {
        const CDRNAckRanges* ranges = hasRanges ? &m_peerRanges : GUCEF_NULL;
        if ( 0 != m_tellingSequence )
            NoteTold( header, ranges );
        if ( !m_sender->OnAcknowledged( now, header, ranges ) )
            return CDRNLinkReliability::PACKET_PROTOCOL_ERROR;
    }

    bool wantsAck = false;
    while ( reader.GetRemaining() > 0 )
    {
        CDRNMessageView message;
        if ( !CDRNPacketCodec::ReadMessage( reader, message ) )
            return CDRNLinkReliability::PACKET_MALFORMED;
        if ( 0 != m_maxMessageSize && message.payloadSize > m_maxMessageSize )
        {
            m_limitViolation = CDRNLinkReliability::LIMIT_MESSAGE_SIZE;
            return CDRNLinkReliability::PACKET_LIMIT_EXCEEDED;
        }
        message.packetKind = packetKind;
        if ( IsAckRanges( message, packetKind ) )
            continue;

        if ( isCounted && ( ( DRNIsReliableLane( message.lane ) && !m_transportIsReliable ) ||
                            ( m_rangesEnabled && !( DRN_MSGCLASS_LINK == message.msgClass && DRN_LINK_ECHO == message.opcode ) ) ) )
        {
            wantsAck = true;
            if ( !m_ackOwed )
            {
                m_ackOwed = true;
                m_ackOwedSince = now;
            }
        }

        bool proceed = true;
        switch ( message.lane )
        {
            case DRN_LANE_UNRELIABLE:
            {
                proceed = Deliver( message, sink );
                break;
            }
            case DRN_LANE_UNRELIABLE_SEQUENCED:
            {
                // newest only: nothing from a packet older than the newest one that delivered on this lane
                if ( m_lane2Any && DRNIsNewerSequence( m_lane2Newest, header.sequence ) )
                {
                    ++m_stats.m_staleMessages;
                    break;
                }
                m_lane2Any = true;
                m_lane2Newest = header.sequence;
                proceed = Deliver( message, sink );
                break;
            }
            case DRN_LANE_RELIABLE_ORDERED:
            {
                if ( m_transportIsReliable )
                    proceed = Deliver( message, sink );
                else
                    proceed = DeliverLaneOrdered( message, sink );
                break;
            }
            case DRN_LANE_RELIABLE_UNORDERED:
            {
                if ( m_transportIsReliable )
                    proceed = Deliver( message, sink );
                else
                    proceed = DeliverLaneUnordered( message, sink );
                break;
            }
            default:
                break;
        }
        if ( !proceed )
        {
            if ( CDRNLinkReliability::PACKET_ACCEPTED != m_refusal )
                return m_refusal;
            break;
        }
    }
    if ( m_ackOwed )
        ++m_packetsSinceAck;
    m_wasMissing = m_wasMissing || IsAnythingMissing();
    if ( wantsAck )
        ++m_packetsSinceRanges;
    return CDRNLinkReliability::PACKET_ACCEPTED;
}

/*-------------------------------------------------------------------------*/

/**
 *  A PLAIN packet (DRN_PROTOCOL_ID_PUBLIC_PLAIN): its own sequence space with a window that only drops duplicates;
 *  its ack and echo fields are not read, it acknowledges and measures nothing. Only lane 3 messages are taken,
 *  every other message is refused and counted (refused).
 *  A PLAIN sequence has no integrity: a sequence more than MaxPlainSequenceLead ahead of the newest one is not
 *  taken (PACKET_TOO_FAR_AHEAD), and one behind the window is delivered without the duplicate check, so that forged
 *  jumps of the window never shut out the genuine PLAIN packets.
 */
CDRNLinkReliability::TPacketResult
CDRNBalancedLinkReceiver::ProcessPlainPacket( const UInt8* data, UInt32 size, CIDRNLinkMessageSink& sink, UInt32& refused )
{GUCEF_TRACE;
    if ( m_preAuthRestricted )
    {
        ++m_stats.m_preAuthRefusedPackets;
        return CDRNLinkReliability::PACKET_REFUSED;
    }

    // the header of a PLAIN packet: its sequence counts in the plain window only; acks and echo are never read
    CDRNWireReader reader( data, size );
    UInt8 protocol = 0;
    UInt32 sequence = 0;
    UInt64 value = 0;
    UInt32 ackSequence = 0;
    UInt32 ackBits = 0;
    if ( !reader.ReadUInt8( protocol ) || DRN_PROTOCOL_ID_PUBLIC_PLAIN != protocol || !reader.ReadVarUInt32( sequence ) ||
         !reader.ReadVarUInt64( value ) || !reader.ReadVarUInt32( ackSequence ) || !reader.ReadUInt32( ackBits ) ||
         !reader.ReadVarUInt64( value ) || !reader.ReadVarUInt64( value ) )
        return CDRNLinkReliability::PACKET_MALFORMED;

    // anyone can write a PLAIN sequence: one far ahead would carry the window away from the genuine packets (the
    // sender's sequence starts at 1); one behind the window is not judged, it is delivered
    bool tooFar = false;
    if ( m_plainReceiveWindow.HasAny() )
    {
        UInt32 newest = m_plainReceiveWindow.GetHighest();
        tooFar = DRNIsNewerSequence( sequence, newest ) && sequence - newest > CDRNLinkReliability::MaxPlainSequenceLead;
    }
    else
    {
        tooFar = 0 == sequence || sequence > CDRNLinkReliability::MaxPlainSequenceLead;
    }
    if ( tooFar )
    {
        ++m_stats.m_plainTooFarPackets;
        return CDRNLinkReliability::PACKET_TOO_FAR_AHEAD;
    }
    UInt32 gap = 0;
    CDRNSequenceWindow::TAcceptResult accept = m_plainReceiveWindow.Accept( sequence, gap );
    if ( CDRNSequenceWindow::SEQUENCE_DUPLICATE == accept )
    {
        ++m_stats.m_duplicatePackets;
        return CDRNLinkReliability::PACKET_DUPLICATE;
    }
    ++m_plainReceived;
    ++m_stats.m_packetsReceived;
    m_stats.m_bytesReceived += size;

    while ( reader.GetRemaining() > 0 )
    {
        CDRNMessageView message;
        if ( !CDRNPacketCodec::ReadMessage( reader, message ) )
            return CDRNLinkReliability::PACKET_MALFORMED;
        if ( 0 != m_maxMessageSize && message.payloadSize > m_maxMessageSize )
        {
            m_limitViolation = CDRNLinkReliability::LIMIT_MESSAGE_SIZE;
            return CDRNLinkReliability::PACKET_LIMIT_EXCEEDED;
        }
        message.packetKind = DRN_PACKETKIND_PLAIN;

        // lane 3 only: a PLAIN message on another lane could suppress or reorder genuine reliable ones
        if ( DRN_LANE_UNRELIABLE != message.lane || DRN_MSGCLASS_LINK == message.msgClass )
        {
            ++refused;
            continue;
        }
        if ( !Deliver( message, sink ) )
            break;
    }
    return CDRNLinkReliability::PACKET_ACCEPTED;
}

/*-------------------------------------------------------------------------*/

/**
 *  @param hasRanges set when the packet has a DRN_LINK_ACK_RANGES, which is in m_peerRanges then
 *  @param isOperational set when it has a message that only an operational link sends
 */
CDRNLinkReliability::TPacketResult
CDRNBalancedLinkReceiver::CheckBeforeTaking( const CDRNWireReader& packetReader, UInt8 packetKind, bool& hasRanges, bool& isOperational )
{GUCEF_TRACE;

    CDRNWireReader reader( packetReader );
    bool restricted = m_preAuthRestricted;
    UInt32 expected = m_lane0Expected;
    while ( reader.GetRemaining() > 0 )
    {
        CDRNMessageView message;
        if ( !CDRNPacketCodec::ReadMessage( reader, message ) )
            return CDRNLinkReliability::PACKET_MALFORMED;
        if ( DRN_MSGCLASS_LINK != message.msgClass || ( message.opcode > DRN_LINK_AUTH && DRN_LINK_REFUSE != message.opcode && DRN_LINK_CLOSE != message.opcode ) )
            isOperational = true;

        bool inOrder = m_transportIsReliable || ( DRN_LANE_RELIABLE_ORDERED == message.lane && message.laneSequence == expected );
        if ( DRN_LANE_RELIABLE_ORDERED == message.lane && message.laneSequence == expected )
            ++expected;

        if ( restricted )
        {
            // the handshake: link messages without fragments on lane 0 or 3, within the slots held back before the
            // link is operational
            if ( DRN_MSGCLASS_LINK != message.msgClass || DRN_LINK_FRAGMENT == message.opcode )
                return CDRNLinkReliability::PACKET_REFUSED;
            if ( DRN_LANE_RELIABLE_UNORDERED == message.lane || DRN_LANE_UNRELIABLE_SEQUENCED == message.lane )
                return CDRNLinkReliability::PACKET_REFUSED;
            if ( DRN_LANE_RELIABLE_ORDERED == message.lane && !m_transportIsReliable &&
                 DRNIsNewerSequence( message.laneSequence, m_lane0Expected ) && message.laneSequence - m_lane0Expected >= m_heldRingSize )
                return CDRNLinkReliability::PACKET_REFUSED;

            // the link is operational once it takes a WELCOME, what follows it is for the operational link
            if ( DRN_LINK_WELCOME == message.opcode && DRN_LANE_RELIABLE_ORDERED == message.lane && inOrder )
                restricted = false;
            continue;
        }

        if ( m_transportIsReliable )
            continue;

        if ( IsAckRanges( message, packetKind ) )
        {
            CDRNWireReader rangesReader( message.payload, message.payloadSize );
            if ( hasRanges || DRN_LANE_UNRELIABLE != message.lane || !m_peerRanges.Read( rangesReader ) || 0 != rangesReader.GetRemaining() )
                return CDRNLinkReliability::PACKET_MALFORMED;
            hasRanges = true;
            continue;
        }

        // the lane windows of the operational link (the lane 0 ring has that size from the WELCOME on)
        if ( DRN_LANE_RELIABLE_ORDERED == message.lane &&
             DRNIsNewerSequence( message.laneSequence, m_lane0Expected ) && message.laneSequence - m_lane0Expected >= HeldRingSize )
            return CDRNLinkReliability::PACKET_WINDOW_FULL;
        if ( DRN_LANE_RELIABLE_UNORDERED == message.lane &&
             !DRNIsNewerSequence( m_lane1Base, message.laneSequence ) && message.laneSequence - m_lane1Base >= DRN_RELIABLE_LANE_WINDOW )
            return CDRNLinkReliability::PACKET_WINDOW_FULL;

        // a fragment that is none would be acknowledged and its message lost
        if ( DRN_MSGCLASS_LINK == message.msgClass && DRN_LINK_FRAGMENT == message.opcode )
        {
            CFragment fragment;
            if ( !fragment.Read( message ) )
                return CDRNLinkReliability::PACKET_MALFORMED;
        }
    }
    return CDRNLinkReliability::PACKET_ACCEPTED;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::EndPass( UInt64 now, CIDRNLinkMessageSink& /* sink */ )
{GUCEF_TRACE;

    // nothing is collected. The longest time between two passes fades when they come closer together
    if ( 0 != m_lastPassTime )
    {
        UInt64 elapsed = CDRNLinkReliability::GetElapsed( now, m_lastPassTime );
        UInt32 interval = elapsed < CDRNLinkReliability::MaxAckWait ? (UInt32) elapsed : CDRNLinkReliability::MaxAckWait;
        m_passIntervalUs = interval >= m_passIntervalUs ? interval : m_passIntervalUs - ( m_passIntervalUs - interval ) / 32;
        m_lastPassIntervalUs = interval;
    }
    m_lastPassTime = now;

    // an acknowledgement goes with the pass that is nearest to its time: when the next one comes more than half the delay
    // after that, with this one
    UInt64 delay = GetAckDelay();
    m_cannotWait = m_rangesEnabled && m_ackOwed && CDRNLinkReliability::GetElapsed( now, m_ackOwedSince ) + m_lastPassIntervalUs > delay + delay / 2;
}

/*-------------------------------------------------------------------------*/

void
CDRNBalancedLinkReceiver::AddStats( CDRNLinkStats& stats ) const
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
    stats.m_plainTooFarPackets += m_stats.m_plainTooFarPackets;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
