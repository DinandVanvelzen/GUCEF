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

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#include "gucefDRN_DRNLinkTypes.h"
#define GUCEF_DRN_DRNLINKTYPES_H
#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */

#include "gucefDRN_CDRNLossRecovery.h"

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

/** Little memory at first: a handshake is a few packets, and a node may hold many of them */
static const UInt32 InitialSentCount = 16;
static const UInt32 InitialTimeoutUs = 200000;
static const UInt32 DefaultMaxProbeIntervalUs = 500000;

/** No setting makes probes due sooner */
static const UInt32 LeastTimeoutUs = 10000;

static const UInt32 MaxProbes = 2;
static const UInt32 PersistentLossTimeouts = 3;

/** Clocks and callers are not more precise than this */
static const UInt32 MinWaitUs = 1000;

static const UInt32 MinReorderTolerance = 3;
static const UInt32 MaxReorderTolerance = 16;
static const UInt32 MinTimeTolerance = 9;
static const UInt32 MaxTimeTolerance = 16;

/** For so long no packet arrived that was declared lost, and the tolerances fall by one step */
static const UInt32 ToleranceStepUs = 5000000;

/** A caller that comes this much later than it was asked to did not run */
static const UInt32 CallerPauseUs = 50000;

/** What a caller gets to read what waited for it during a pause: a pass */
static const UInt32 ReadTimeUs = 5000;

/*-------------------------------------------------------------------------*/

/** How many sequences a is newer than b: 0 is none, it is never sent */
static UInt32
GetSequenceDistance( UInt32 a, UInt32 b )
{GUCEF_TRACE;

    return a < b ? a - b - 1 : a - b;
}

/*-------------------------------------------------------------------------*/

CDRNLossRecovery::CSentPacket::CSentPacket( void )
    : sendTime( 0 )
    , delivered( 0 )
    , pathDelivered( 0 )
    , deliveredTime( 0 )
    , firstSentTime( 0 )
    , sequence( 0 )
    , size( 0 )
    , older( 0 )
    , path( 0 )
    , flags( 0 )
    , state( STATE_NEVER_SENT )
    , senderLimited( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLossRecovery::CDRNLossRecovery( void )
    : m_sent()
    , m_nextSequence( 1 )
    , m_oldest( 1 )
    , m_newestAcknowledged( 0 )
    , m_newestSkipped( 0 )
    , m_acknowledged()
    , m_acknowledgedRead( 0 )
    , m_lost()
    , m_lostRead( 0 )
    , m_maxAckDelayUs( 0 )
    , m_minTimeoutUs( 0 )
    , m_bytesInFlight( 0 )
    , m_packetsInFlight( 0 )
    , m_smoothedRttUs( 0 )
    , m_latestRttUs( 0 )
    , m_latestTripUs( 0 )
    , m_minRttUs( 0 )
    , m_rttVarianceUs( 0 )
    , m_delivered( 0 )
    , m_pathDelivered( 0 )
    , m_deliveredTime( 0 )
    , m_firstSentTime( 0 )
    , m_senderLimitedUntil( 0 )
    , m_bytesLost( 0 )
    , m_packetsLost( 0 )
    , m_silentSince( DRN_TIME_NEVER )
    , m_probeBase( 0 )
    , m_lastProbe( 0 )
    , m_maxProbeIntervalUs( DefaultMaxProbeIntervalUs )
    , m_probeFromOldest( false )
    , m_steadyProbingUs( 0 )
    , m_steadyFrom( 0 )
    , m_probeCount( 0 )
    , m_callerProbes( false )
    , m_lastCall( 0 )
    , m_resumeTime( 0 )
    , m_notBefore( 0 )
    , m_hadTimeToRead( false )
    , m_measuredSinceResume( true )
    , m_path( 0 )
    , m_reorderTolerance( MinReorderTolerance )
    , m_timeTolerance( MinTimeTolerance )
    , m_timeToleranceSince( 0 )
    , m_toleranceTime( 0 )
    , m_totalAcknowledged( 0 )
    , m_totalLost( 0 )
    , m_totalNotLost( 0 )
{GUCEF_TRACE;

    Reset( 1, 0, 0 );
}

/*-------------------------------------------------------------------------*/

CDRNLossRecovery::~CDRNLossRecovery()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::Reset( UInt32 firstSequence, UInt32 maxAckDelayUs, UInt32 minTimeoutUs )
{GUCEF_TRACE;

    if ( m_sent.size() > InitialSentCount )
    {
        // a link that starts again does not keep the memory of the one before
        TSentVector().swap( m_sent );
        TSequenceVector().swap( m_acknowledged );
        TSequenceVector().swap( m_lost );
    }
    m_sent.clear();
    m_sent.resize( InitialSentCount );
    m_nextSequence = 0 != firstSequence ? firstSequence : 1;
    m_oldest = m_nextSequence;
    m_newestAcknowledged = 0;
    m_newestSkipped = 0;
    m_acknowledged.clear();
    m_acknowledged.reserve( InitialSentCount );
    m_acknowledgedRead = 0;
    m_lost.clear();
    m_lost.reserve( InitialSentCount );
    m_lostRead = 0;
    m_maxAckDelayUs = maxAckDelayUs;
    m_minTimeoutUs = minTimeoutUs;
    m_bytesInFlight = 0;
    m_packetsInFlight = 0;
    m_delivered = 0;
    m_pathDelivered = 0;
    m_deliveredTime = 0;
    m_firstSentTime = 0;
    m_senderLimitedUntil = 0;
    m_bytesLost = 0;
    m_packetsLost = 0;
    m_silentSince = DRN_TIME_NEVER;
    m_probeBase = 0;
    m_lastProbe = 0;
    m_maxProbeIntervalUs = DefaultMaxProbeIntervalUs;
    m_probeFromOldest = false;
    m_steadyProbingUs = 0;
    m_steadyFrom = 0;
    m_callerProbes = false;
    m_lastCall = 0;
    m_path = 0;
    m_totalAcknowledged = 0;
    m_totalLost = 0;
    m_totalNotLost = 0;
    ResetPath();
}

/*-------------------------------------------------------------------------*/

/** What was learned about the path */
void
CDRNLossRecovery::ResetPath( void )
{GUCEF_TRACE;

    m_smoothedRttUs = 0;
    m_latestRttUs = 0;
    m_latestTripUs = 0;
    m_minRttUs = 0;
    m_rttVarianceUs = 0;
    m_probeCount = 0;
    m_resumeTime = 0;
    m_notBefore = 0;
    m_hadTimeToRead = false;
    m_measuredSinceResume = true;
    m_reorderTolerance = MinReorderTolerance;
    m_timeTolerance = MinTimeTolerance;
    m_timeToleranceSince = 0;
    m_toleranceTime = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::Reserve( UInt32 packets )
{GUCEF_TRACE;

    while ( m_sent.size() < packets )
        GrowSent();
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::SetTimes( UInt32 maxAckDelayUs, UInt32 minTimeoutUs )
{GUCEF_TRACE;

    m_maxAckDelayUs = maxAckDelayUs;
    m_minTimeoutUs = minTimeoutUs;
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::SetProbing( UInt32 maxProbeIntervalUs, bool fromOldestPacket, UInt32 steadyProbingUs )
{GUCEF_TRACE;

    m_maxProbeIntervalUs = maxProbeIntervalUs;
    m_probeFromOldest = fromOldestPacket;
    m_steadyProbingUs = steadyProbingUs;
}

/*-------------------------------------------------------------------------*/

CDRNLossRecovery::CSentPacket&
CDRNLossRecovery::GetPlace( UInt32 sequence )
{GUCEF_TRACE;

    return m_sent[ sequence & ( (UInt32) m_sent.size() - 1 ) ];
}

/*-------------------------------------------------------------------------*/

const CDRNLossRecovery::CSentPacket&
CDRNLossRecovery::GetPlace( UInt32 sequence ) const
{GUCEF_TRACE;

    return m_sent[ sequence & ( (UInt32) m_sent.size() - 1 ) ];
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::GrowSent( void )
{GUCEF_TRACE;

    TSentVector larger;
    larger.resize( m_sent.size() * 2 );
    UInt32 newMask = (UInt32) larger.size() - 1;
    for ( size_t i=0; i<m_sent.size(); ++i )
        if ( 0 != m_sent[ i ].sequence )
            larger[ m_sent[ i ].sequence & newMask ] = m_sent[ i ];
    m_sent.swap( larger );
    // one acknowledgement can settle all of them
    m_acknowledged.reserve( m_sent.size() );
    m_lost.reserve( m_sent.size() );
}

/*-------------------------------------------------------------------------*/

/** Remembers the sequences before this one that were left out */
void
CDRNLossRecovery::SkipSequences( UInt32 sequence )
{GUCEF_TRACE;

    UInt32 skipped = sequence - m_nextSequence < m_sent.size() ? m_nextSequence : sequence - (UInt32) m_sent.size();
    for ( ; skipped != sequence; ++skipped )
    {
        if ( 0 == skipped )
            continue;
        CSentPacket& place = GetPlace( skipped );
        place = CSentPacket();
        place.sequence = skipped;
        m_newestSkipped = skipped;
    }
}

/*-------------------------------------------------------------------------*/

/** Notices that the caller did not run for a while: what arrived in that time was not read */
void
CDRNLossRecovery::NoteTime( UInt64 now )
{GUCEF_TRACE;

    if ( now <= m_lastCall )
        return;
    UInt64 lastCall = m_lastCall;
    m_lastCall = now;
    UInt64 due = GetTimerTime();
    if ( m_hadTimeToRead || due <= lastCall )
        return;     // it ran since that was due, and read what there was
    UInt64 expected = due > m_notBefore ? due : m_notBefore;
    if ( now < expected || now - expected < CallerPauseUs )     // DRN_TIME_NEVER is later than any time
        return;

    m_silentSince += now - expected;        // a timer runs, so it has a value, not later than expected
    m_notBefore = now + ReadTimeUs;
    m_steadyFrom = now;
    m_hadTimeToRead = true;
    if ( m_measuredSinceResume )
    {
        // not again before something was measured: a caller that is always late has to see a longer round trip too
        m_resumeTime = now;
        m_measuredSinceResume = false;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::OnPacketSent( UInt64 now, UInt32 sequence, UInt32 size, UInt32 flags )
{GUCEF_TRACE;

    if ( 0 == sequence || DRNIsNewerSequence( m_nextSequence, sequence ) )
        return;
    NoteTime( now );

    while ( 0 != m_packetsInFlight && sequence - m_oldest >= MaxInFlight )
        DeclareOldestLost( STATE_GIVEN_UP );
    if ( 0 == m_packetsInFlight )
        m_oldest = sequence;
    // half of the places are for packets that are settled: one that was declared lost can still arrive
    while ( sequence - m_oldest >= m_sent.size() / 2 )
        GrowSent();
    if ( sequence != m_nextSequence )
        SkipSequences( sequence );
    m_nextSequence = sequence + 1;
    if ( 0 == m_nextSequence )
        m_nextSequence = 1;

    bool wantsAck = 0 != ( flags & PACKETFLAG_WANTS_ACK );
    if ( wantsAck && 0 == m_packetsInFlight )
    {
        if ( DRN_TIME_NEVER == m_silentSince )
            m_silentSince = now;
        m_probeBase = now;
        m_hadTimeToRead = false;
        // the time without packets says nothing about the path
        m_deliveredTime = now;
        m_firstSentTime = now;
    }

    CSentPacket& packet = GetPlace( sequence );
    packet.sendTime = now;
    packet.delivered = m_delivered;
    packet.pathDelivered = m_pathDelivered;
    packet.deliveredTime = m_deliveredTime;
    packet.firstSentTime = m_firstSentTime;
    packet.sequence = sequence;
    packet.size = size;
    packet.older = 0;
    packet.path = m_path;
    packet.flags = (UInt8) flags;
    packet.state = (UInt8) ( wantsAck ? STATE_IN_FLIGHT : STATE_SENT );
    packet.senderLimited = 0 != m_senderLimitedUntil || 0 != ( flags & PACKETFLAG_SENDER_LIMITED );
    if ( wantsAck )
    {
        m_bytesInFlight += size;
        ++m_packetsInFlight;
    }
    if ( 0 != ( flags & PACKETFLAG_SENDER_LIMITED ) )
    {
        // a gap follows what is in flight, it is past when more than that has arrived
        m_senderLimitedUntil = m_delivered + m_bytesInFlight;
        if ( 0 == m_senderLimitedUntil )
            m_senderLimitedUntil = 1;
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::MeasureRtt( UInt64 now, const CSentPacket& packet, UInt32 ackDelayUs, CDRNDeliverySample& sample )
{GUCEF_TRACE;

    if ( packet.path != m_path || now < packet.sendTime )
        return;
    UInt64 trip = now - packet.sendTime;
    if ( ackDelayUs > trip )
        return;     // it did not wait longer at the receiver than the whole trip took
    UInt64 rtt64 = trip - ackDelayUs;
    UInt32 rttUs = rtt64 < GUCEF_UINT32MAX ? (UInt32) rtt64 : GUCEF_UINT32MAX;
    if ( 0 == rttUs )
        rttUs = 1;
    // the acknowledgement may have waited for the caller: only a value that is not longer than usual says something
    if ( packet.sendTime < m_resumeTime && ( 0 == m_smoothedRttUs || rttUs > m_smoothedRttUs + 4 * (UInt64) m_rttVarianceUs ) )
        return;

    m_measuredSinceResume = true;
    m_latestTripUs = (UInt64) rttUs + ( ackDelayUs < m_maxAckDelayUs ? ackDelayUs : m_maxAckDelayUs );
    m_latestRttUs = rttUs;
    sample.m_rttUs = rttUs;
    if ( 0 == m_minRttUs || rttUs < m_minRttUs )
        m_minRttUs = rttUs;
    if ( 0 == m_smoothedRttUs )
    {
        m_smoothedRttUs = rttUs;
        m_rttVarianceUs = rttUs / 2;
        return;
    }
    UInt32 difference = rttUs > m_smoothedRttUs ? rttUs - m_smoothedRttUs : m_smoothedRttUs - rttUs;
    m_rttVarianceUs = (UInt32) ( ( (UInt64) m_rttVarianceUs * 3 + difference ) / 4 );
    m_smoothedRttUs = (UInt32) ( ( (UInt64) m_smoothedRttUs * 7 + rttUs ) / 8 );
    if ( 0 == m_smoothedRttUs )
        m_smoothedRttUs = 1;        // 0 means that nothing was measured
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::SkipSettled( void )
{GUCEF_TRACE;

    if ( 0 == m_packetsInFlight )
        return;
    while ( STATE_IN_FLIGHT != GetPlace( m_oldest ).state || GetPlace( m_oldest ).sequence != m_oldest )
        ++m_oldest;
}

/*-------------------------------------------------------------------------*/

/**
 *  The sequence itself, or else the newest one before it that is not known to be acknowledged. Shortens the way for the
 *  next time, so that a range that is repeated in every acknowledgement costs a few steps and not its length
 */
UInt32
CDRNLossRecovery::FindNotAcknowledged( UInt32 sequence )
{GUCEF_TRACE;

    for (;;)
    {
        CSentPacket& packet = GetPlace( sequence );
        if ( packet.sequence != sequence || STATE_ACKNOWLEDGED != packet.state )
            return sequence;
        const CSentPacket& next = GetPlace( packet.older );
        if ( next.sequence == packet.older && STATE_ACKNOWLEDGED == next.state )
            packet.older = next.older;
        sequence = packet.older;
    }
}

/*-------------------------------------------------------------------------*/

/** False when the ranges name a sequence that is newer than the last packet or was left out */
bool
CDRNLossRecovery::WereAllSent( const CDRNAckRanges& ranges )
{GUCEF_TRACE;

    if ( ranges.IsEmpty() )
        return true;
    if ( !DRNIsNewerSequence( m_nextSequence, ranges.GetNewest() ) )
        return false;
    if ( 0 == m_newestSkipped )
        return true;
    if ( GetPlace( m_newestSkipped ).sequence != m_newestSkipped )
    {
        m_newestSkipped = 0;        // its place was taken
        return true;
    }
    for ( UInt32 i=0; i<ranges.GetRangeCount(); ++i )
    {
        const CDRNAckRanges::CRange& range = ranges.GetRange( i );
        UInt32 sequence = FindNotAcknowledged( range.newest );
        while ( range.newest - sequence < range.length )
        {
            const CSentPacket& packet = GetPlace( sequence );
            if ( packet.sequence != sequence )
                return true;        // forgotten, as are all older ones
            if ( STATE_NEVER_SENT == packet.state )
                return false;
            sequence = FindNotAcknowledged( sequence - 1 );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A packet that was declared lost arrived: the tolerance that was too small rises */
void
CDRNLossRecovery::OnNotLost( const CSentPacket& packet, UInt32 newestBefore )
{GUCEF_TRACE;

    ++m_totalNotLost;
    if ( packet.path != m_path )
        return;
    m_toleranceTime = m_lastCall;
    if ( STATE_LOST_BY_ORDER == packet.state )
    {
        UInt32 needed = GetSequenceDistance( newestBefore, packet.sequence ) + 1;
        if ( needed > MaxReorderTolerance )
            needed = MaxReorderTolerance;
        if ( needed > m_reorderTolerance )
            m_reorderTolerance = needed;
    }
    else
    if ( STATE_LOST_BY_TIME == packet.state && packet.sendTime >= m_timeToleranceSince )
    {
        // once for all packets of a round trip
        if ( m_timeTolerance < MaxTimeTolerance )
            ++m_timeTolerance;
        m_timeToleranceSince = m_lastCall;
    }
}

/*-------------------------------------------------------------------------*/

/** The path before the present one has its own room: packets on it leave none of this one's */
void
CDRNLossRecovery::LeaveFlight( const CSentPacket& packet )
{GUCEF_TRACE;

    if ( packet.path == m_path )
        m_bytesInFlight -= packet.size;
    --m_packetsInFlight;
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::Acknowledge( CSentPacket& packet, UInt32 newestBefore, CDRNDeliverySample& sample )
{GUCEF_TRACE;

    bool isLate = STATE_SENT != packet.state && STATE_IN_FLIGHT != packet.state;
    if ( isLate )
        OnNotLost( packet, newestBefore );
    if ( STATE_IN_FLIGHT == packet.state )
    {
        LeaveFlight( packet );
    }
    packet.state = STATE_ACKNOWLEDGED;
    packet.older = packet.sequence - 1;
    if ( 0 == m_newestAcknowledged || DRNIsNewerSequence( packet.sequence, m_newestAcknowledged ) )
        m_newestAcknowledged = packet.sequence;
    if ( 0 == ( packet.flags & PACKETFLAG_WANTS_ACK ) )
        return;

    m_delivered += packet.size;
    if ( packet.path == m_path )
        m_pathDelivered += packet.size;
    sample.m_bytesAcked += packet.size;
    ++sample.m_packetsAcked;
    if ( isLate && CountsForPath( packet ) )
    {
        sample.m_bytesNotLost += packet.size;
        ++sample.m_packetsNotLost;
    }
    ++m_totalAcknowledged;
    m_acknowledged.push_back( packet.sequence );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLossRecovery::OnAcknowledged( UInt64 now, const CDRNAckRanges& ranges, CDRNDeliverySample& sample, bool isComplete )
{GUCEF_TRACE;

    sample.Clear();
    sample.m_now = now;
    if ( !WereAllSent( ranges ) )
        return false;
    NoteTime( now );

    UInt32 newestBefore = m_newestAcknowledged;
    UInt64 flightUs = 0;
    UInt64 flightStart = 0;
    bool anyNew = false;
    bool forgotten = false;
    for ( UInt32 i=0; i<ranges.GetRangeCount() && !forgotten; ++i )
    {
        const CDRNAckRanges::CRange& range = ranges.GetRange( i );
        UInt32 sequence = FindNotAcknowledged( range.newest );
        while ( range.newest - sequence < range.length )
        {
            CSentPacket& packet = GetPlace( sequence );
            if ( packet.sequence != sequence )
            {
                forgotten = true;       // as are all older ones
                break;
            }
            anyNew = true;
            if ( sequence == ranges.GetNewest() )
                MeasureRtt( now, packet, ranges.GetAckDelay(), sample );
            bool isNewest = 0 == sample.m_packetsAcked;
            Acknowledge( packet, newestBefore, sample );
            if ( isNewest && 0 != sample.m_packetsAcked )
            {
                sample.m_deliveredAtSend = packet.delivered;
                sample.m_isSenderLimited = packet.senderLimited || packet.sendTime < m_resumeTime;
                if ( packet.path == m_path )
                {
                    // acknowledgements that arrive together make the path look faster than the packets left
                    UInt64 sendUs = packet.sendTime > packet.firstSentTime ? packet.sendTime - packet.firstSentTime : 0;
                    flightUs = now > packet.deliveredTime ? now - packet.deliveredTime : 0;
                    flightUs = sendUs > flightUs ? sendUs : flightUs;
                    flightStart = packet.pathDelivered;
                }
                if ( packet.sendTime > m_firstSentTime )
                    m_firstSentTime = packet.sendTime;
            }
            sequence = FindNotAcknowledged( sequence - 1 );
        }
    }

    if ( !isComplete )
        m_newestAcknowledged = newestBefore;
    else
    if ( !ranges.IsEmpty() && ( 0 == m_newestAcknowledged || DRNIsNewerSequence( ranges.GetNewest(), m_newestAcknowledged ) ) )
        m_newestAcknowledged = ranges.GetNewest();      // it may have been acknowledged by ranges that were not complete

    if ( 0 != sample.m_packetsAcked )
    {
        sample.m_deliveryRate = 0 != flightUs ? ( m_pathDelivered - flightStart ) * 1000000 / flightUs : 0;
        m_deliveredTime = now;
        if ( m_delivered > m_senderLimitedUntil )
            m_senderLimitedUntil = 0;
    }
    if ( anyNew )
    {
        m_silentSince = 0 != m_packetsInFlight ? now : DRN_TIME_NEVER;

        // the rest that the peer has to tell may be lost: the probes that ask for it are not put off by acknowledgements of
        // packets that nothing waits for
        if ( isComplete || 0 != sample.m_packetsAcked )
            m_probeBase = now;
        m_probeCount = 0;
        m_hadTimeToRead = false;
    }
    SkipSettled();
    DetectLost( now );
    sample.m_bytesLost = m_bytesLost;
    sample.m_packetsLost = m_packetsLost;
    m_bytesLost = 0;
    m_packetsLost = 0;
    sample.m_bytesInFlight = m_bytesInFlight;
    sample.m_smoothedRttUs = m_smoothedRttUs;
    sample.m_minRttUs = m_minRttUs;
    sample.m_delivered = m_delivered;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLossRecovery::TakeAcknowledged( UInt32& sequence )
{GUCEF_TRACE;

    if ( m_acknowledgedRead >= m_acknowledged.size() )
    {
        m_acknowledged.clear();
        m_acknowledgedRead = 0;
        return false;
    }
    sequence = m_acknowledged[ m_acknowledgedRead++ ];
    return true;
}

/*-------------------------------------------------------------------------*/

/** The time without an acknowledgement after which probes are due for the first time */
UInt32
CDRNLossRecovery::GetBaseTimeout( void ) const
{GUCEF_TRACE;

    UInt64 timeout = InitialTimeoutUs;
    if ( 0 != m_smoothedRttUs )
    {
        UInt64 margin = 4 * (UInt64) m_rttVarianceUs;
        timeout = (UInt64) m_smoothedRttUs + ( margin > MinWaitUs ? margin : MinWaitUs ) + m_maxAckDelayUs;
        // the variance stays high long after a path that stood still delivers again: the latest round trip knows better
        UInt64 limit = 2 * m_latestTripUs + m_maxAckDelayUs;
        if ( limit < m_maxProbeIntervalUs )
            limit = m_maxProbeIntervalUs;
        if ( limit < InitialTimeoutUs )
            limit = InitialTimeoutUs;
        if ( timeout > limit )
            timeout = limit;
    }
    UInt32 least = m_minTimeoutUs > LeastTimeoutUs ? m_minTimeoutUs : LeastTimeoutUs;
    if ( timeout < least )
        return least;
    return timeout < GUCEF_UINT32MAX ? (UInt32) timeout : GUCEF_UINT32MAX;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLossRecovery::GetTimeout( void ) const
{GUCEF_TRACE;

    // the limit is one of the doubling: on a path that is slower than it probes are not due before an answer can come
    UInt32 base = GetBaseTimeout();
    UInt32 limit = base > m_maxProbeIntervalUs ? base : m_maxProbeIntervalUs;
    UInt64 timeout = (UInt64) base << ( m_probeCount < 16 ? m_probeCount : 16 );
    return timeout < limit ? (UInt32) timeout : limit;
}

/*-------------------------------------------------------------------------*/

/** How long after it left a packet is lost, when a newer one was acknowledged */
UInt64
CDRNLossRecovery::GetLossDelay( void ) const
{GUCEF_TRACE;

    if ( 0 == m_smoothedRttUs )
        return GetBaseTimeout();
    UInt64 trip = m_latestTripUs > m_smoothedRttUs ? m_latestTripUs : m_smoothedRttUs;
    UInt64 delay = trip * m_timeTolerance / 8;
    return delay > MinWaitUs ? delay : MinWaitUs;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLossRecovery::GetLossTime( void ) const
{GUCEF_TRACE;

    if ( 0 == m_packetsInFlight || 0 == m_newestAcknowledged || !DRNIsNewerSequence( m_newestAcknowledged, m_oldest ) )
        return DRN_TIME_NEVER;
    return GetPlace( m_oldest ).sendTime + GetLossDelay();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLossRecovery::GetProbeTime( void ) const
{GUCEF_TRACE;

    if ( 0 == m_packetsInFlight )
        return DRN_TIME_NEVER;
    UInt64 start = m_probeBase;
    if ( m_probeFromOldest && 0 == m_probeCount && DRN_TIME_NEVER == GetLossTime() )
    {
        // acknowledgements of others go on: without the last probes this one would be due again with each of them
        start = GetPlace( m_oldest ).sendTime;
        if ( start < m_lastProbe )
            start = m_lastProbe;
    }
    return start + GetTimeout();
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLossRecovery::GetPersistentLossTime( void ) const
{GUCEF_TRACE;

    if ( DRN_TIME_NEVER == m_silentSince )
        return DRN_TIME_NEVER;
    return m_silentSince + PersistentLossTimeouts * (UInt64) GetBaseTimeout();
}

/*-------------------------------------------------------------------------*/

/** When the first timer is due, for a caller that runs all the time */
UInt64
CDRNLossRecovery::GetTimerTime( void ) const
{GUCEF_TRACE;

    UInt64 time = GetLossTime();
    UInt64 other = GetProbeTime();
    if ( other < time )
        time = other;
    other = GetPersistentLossTime();
    return other < time ? other : time;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLossRecovery::GetNextTime( void ) const
{GUCEF_TRACE;

    if ( m_lostRead < m_lost.size() )
        return m_lastCall;
    UInt64 time = GetTimerTime();
    return time > m_notBefore ? time : m_notBefore;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLossRecovery::IsDue( UInt64 now, UInt64 time ) const
{GUCEF_TRACE;

    return now >= time && now >= m_notBefore;
}

/*-------------------------------------------------------------------------*/

/** Whether the loss of a packet says something about the path that is in use */
bool
CDRNLossRecovery::CountsForPath( const CSentPacket& packet ) const
{GUCEF_TRACE;

    return packet.path == m_path && 0 == ( packet.flags & PACKETFLAG_SIZE_TEST );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLossRecovery::IsAnyInFlightBefore( UInt32 sequence ) const
{GUCEF_TRACE;

    return 0 != m_packetsInFlight && DRNIsNewerSequence( sequence, m_oldest );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLossRecovery::IsFull( void ) const
{GUCEF_TRACE;

    return 0 != m_packetsInFlight && m_nextSequence - m_oldest >= MaxInFlight;
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::DeclareOldestLost( TPacketState state )
{GUCEF_TRACE;

    CSentPacket& packet = GetPlace( m_oldest );
    packet.state = (UInt8) state;
    LeaveFlight( packet );
    m_lost.push_back( packet.sequence );
    ++m_totalLost;
    if ( CountsForPath( packet ) )
    {
        m_bytesLost += packet.size;
        ++m_packetsLost;
    }
    SkipSettled();
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::LowerTolerance( UInt64 now )
{GUCEF_TRACE;

    while ( now >= m_toleranceTime + ToleranceStepUs && ( m_reorderTolerance > MinReorderTolerance || m_timeTolerance > MinTimeTolerance ) )
    {
        m_toleranceTime += ToleranceStepUs;
        if ( m_reorderTolerance > MinReorderTolerance )
            --m_reorderTolerance;
        if ( m_timeTolerance > MinTimeTolerance )
            --m_timeTolerance;
    }
}

/*-------------------------------------------------------------------------*/

/** Packets leave in order: when the oldest one in flight is not lost, no other is */
void
CDRNLossRecovery::DetectLost( UInt64 now )
{GUCEF_TRACE;

    LowerTolerance( now );
    if ( 0 == m_newestAcknowledged || 0 == m_packetsInFlight )
        return;
    while ( 0 != m_packetsInFlight && DRNIsNewerSequence( m_newestAcknowledged, m_oldest ) )
    {
        if ( GetSequenceDistance( m_newestAcknowledged, m_oldest ) >= m_reorderTolerance )
            DeclareOldestLost( STATE_LOST_BY_ORDER );
        else
        if ( IsDue( now, GetLossTime() ) )
            DeclareOldestLost( STATE_LOST_BY_TIME );
        else
            return;
    }
    if ( 0 == m_packetsInFlight )
        m_silentSince = DRN_TIME_NEVER;     // the newest packet was acknowledged: the path is not silent
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::GiveUpOldest( UInt64 now )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaxProbes && 0 != m_packetsInFlight; ++i )
        DeclareOldestLost( STATE_GIVEN_UP );
    m_probeBase = now;
    m_lastProbe = now;
    ++m_probeCount;
}

/*-------------------------------------------------------------------------*/

/** Whether the time to the next probes stays as it is */
bool
CDRNLossRecovery::IsProbingSteadily( UInt64 now ) const
{GUCEF_TRACE;

    UInt64 start = GetPlace( m_oldest ).sendTime;
    if ( start < m_steadyFrom )
        start = m_steadyFrom;
    return now < start + m_steadyProbingUs;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLossRecovery::TakeLost( UInt64 now, UInt32& sequence )
{GUCEF_TRACE;

    NoteTime( now );
    if ( m_lostRead >= m_lost.size() )
    {
        DetectLost( now );
        if ( m_lostRead >= m_lost.size() && !m_callerProbes && IsDue( now, GetProbeTime() ) )
            GiveUpOldest( now );
    }
    while ( m_lostRead < m_lost.size() )
    {
        sequence = m_lost[ m_lostRead++ ];
        const CSentPacket& packet = GetPlace( sequence );
        if ( packet.sequence != sequence || STATE_ACKNOWLEDGED != packet.state )
            return true;
        // it arrived before the caller asked
    }
    m_lost.clear();
    m_lostRead = 0;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLossRecovery::TakeProbes( UInt64 now )
{GUCEF_TRACE;

    m_callerProbes = true;
    NoteTime( now );
    if ( !IsDue( now, GetProbeTime() ) )
        return 0;
    m_probeBase = now;
    m_lastProbe = now;
    if ( !IsProbingSteadily( now ) )
        ++m_probeCount;
    return m_packetsInFlight < MaxProbes ? m_packetsInFlight : MaxProbes;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLossRecovery::TakePersistentLoss( UInt64 now )
{GUCEF_TRACE;

    NoteTime( now );
    if ( !IsDue( now, GetPersistentLossTime() ) )
        return false;
    m_silentSince = 0 != m_packetsInFlight ? now : DRN_TIME_NEVER;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLossRecovery::OnPathChanged( UInt64 now )
{GUCEF_TRACE;

    NoteTime( now );
    ResetPath();
    ++m_path;
    m_steadyFrom = now;
    m_bytesInFlight = 0;
    m_bytesLost = 0;
    m_packetsLost = 0;
    m_probeBase = now;
    m_lastProbe = now;
    m_deliveredTime = now;
    m_firstSentTime = now;
    m_silentSince = 0 != m_packetsInFlight ? now : DRN_TIME_NEVER;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLossRecovery::GetBytesInFlight( void ) const
{GUCEF_TRACE;

    return m_bytesInFlight;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLossRecovery::GetPacketsInFlight( void ) const
{GUCEF_TRACE;

    return m_packetsInFlight;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLossRecovery::GetSmoothedRtt( void ) const
{GUCEF_TRACE;

    return m_smoothedRttUs;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLossRecovery::GetLatestRtt( void ) const
{GUCEF_TRACE;

    return m_latestRttUs;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLossRecovery::GetMinRtt( void ) const
{GUCEF_TRACE;

    return m_minRttUs;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLossRecovery::GetRttVariance( void ) const
{GUCEF_TRACE;

    return m_rttVarianceUs;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLossRecovery::GetPacketsAcknowledged( void ) const
{GUCEF_TRACE;

    return m_totalAcknowledged;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLossRecovery::GetPacketsLost( void ) const
{GUCEF_TRACE;

    return m_totalLost;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLossRecovery::GetPacketsNotLost( void ) const
{GUCEF_TRACE;

    return m_totalNotLost;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLossRecovery::GetReorderTolerance( void ) const
{GUCEF_TRACE;

    return m_reorderTolerance;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
