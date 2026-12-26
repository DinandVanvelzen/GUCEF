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

#include "gucefDRN_CDRNModelController.h"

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

/** Gains in percent */
static const UInt32 StartGain = 277;
static const UInt32 StartFlightGain = 200;
static const UInt32 ProbeGain = 125;
static const UInt32 FastProbeGain = 200;
static const UInt32 GentleProbeGain = 108;
static const UInt32 YieldGain = 75;
static const UInt32 MeasureGain = 50;

/** Rounds between two probes; the number drawn is added, so that the flows of a path do not probe together forever */
static const UInt32 CruiseRounds = 4;
static const UInt32 CruiseRoundsDrawn = 2;

/** On a short path a round takes at least this long, so that it holds enough to measure */
static const UInt64 MinRoundUs = 10000;

/** The base delay is the shortest of five of these spans */
static const UInt64 DelaySpanUs = 2000000;

/**
 *  It grows by at most this much without measurements that agree. Beside senders that fill a queue of up to about 100 ms this
 *  growth is what gives a part of the path; without a limit senders that never see the queue empty would let it grow forever
 */
static const UInt32 UnconfirmedDelayUs = 50000;

/** After so long without a short round trip the queue is emptied to measure one */
static const UInt64 MeasureIntervalUs = 5000000;
static const UInt64 MaxMeasureIntervalUs = 10000000;
static const UInt64 MeasureUs = 50000;

/** It lasts until so many round trips were seen of packets that left while it did, or for so many rounds */
static const UInt32 LeastMeasuredDelays = 2;
static const UInt32 MostMeasureRounds = 4;

/** With so many round trips a measurement shows all of the variation of the path, with fewer it can miss most of it */
static const UInt32 FullMeasuredDelays = 8;

/** How often the start is repeated when it turns out that the variation of the path ended it. Each time it finds more of the variation */
static const UInt32 MostStartRepeats = 4;

/**
 *  A delay that stays after room was made for half of the allowed queue and more is tried as the base delay: with it a start
 *  gives what the path really holds. Where the path became longer the rate was low for want of packets on their way, and
 *  grows several times without a queue. Where others keep a queue, or the path varies, it does not, and the former base delay
 *  is taken again. Growth to less than this, in percent, also comes from a part that other senders leave
 */
static const UInt32 TrialGrowth = 400;
static const UInt32 TrialQueue = 20;

/**
 *  A path that became longer gives only a small part of the rate it gave, because what is on its way stays the same, and it
 *  goes on falling. Beside others the rate falls to a fair part, and comes back. In percent of the highest rate, both measured
 *  over a longer time: the bandwidth of single rounds goes up and down far more where the delay varies
 */
static const UInt32 TrialShare = 35;
static const UInt64 SustainedUs = 1000000;

/** So much of the highest rate is forgotten every time: about half of it in 20 seconds */
static const UInt32 HighestRateFall = 32;

/** The queue of others gets short now and then, a longer path does not: so long no short round trip was seen */
static const UInt64 NoShortDelayUs = 2000000;

/**
 *  After so long without one a trial needs no lost rate: a sender that had only a part of the path before it became longer has
 *  no higher rate to compare with. Several senders that keep a queue as short as is allowed see it empty more often
 */
static const UInt64 LongDelayUs = 20000000;

/** Every trial makes a queue: so long until the next, twice as long each time as long as the delay stays, up to the second */
static const UInt64 TrialWaitUs = 5000000;
static const UInt64 MostTrialWaitUs = 20000000;

/** Where the rate is lost the delay is measured this often */
static const UInt64 LostMeasureIntervalUs = 3000000;

/** So many measurements after the first have to give the same longer delay before it is the base delay */
static const UInt32 MeasuresToBelieve = 2;

/** Loss above what the path loses anyway, in 1/65536: 5 % while cruising, 20 % at the start */
static const UInt32 LossTolerated = 3277;
static const UInt32 StartLossTolerated = 13107;
static const UInt32 LossUnit = 65536;

/** An eighth more is sent at most to make up for loss */
static const UInt32 MaxLossMadeUp = 8192;

/** A queue shorter than this can come from packets that leave together */
static const UInt32 LeastQueueUs = 2000;

/** Acknowledgements come up to 5 ms late: so much more than the path holds has to be on its way to fill it */
static const UInt32 LeastAllowanceUs = 6000;

/** With less queue allowed than this a probe asks for little more, and only for much more once there is more */
static const UInt32 GentleQueueUs = 6000;

/** Whether the path gives less is judged over at least so much */
static const UInt32 CheckUs = 20000;
static const UInt32 CheckPackets = 8;

/** Delays that vary on the way need as much more on its way; sending in bursts and probing make the first of these themselves */
static const UInt32 OwnVariationUs = 3000;
static const UInt32 MaxVariationUs = 50000;

/** The most that is made up for because the delay of the path goes up and down */
static const UInt32 MaxJitterUs = 100000;

/** What packets that leave together, of this sender and of others, make the delay go up and down in a round: at least the first, so much per round trip measured in it, or so many packets */
static const UInt32 LeastSwingUs = 8000;
static const UInt32 SwingPerDelayUs = 200;
static const UInt32 SwingPackets = 4;

/** The start sends nearly three times what the path was seen to carry: what leaves together waits longer, and the queue is empty again before the next */
static const UInt32 StartSwingPerDelayUs = 1000;

/** A queue of others makes the delay go up and down by up to one part in so many of its length */
static const UInt32 QueueSwingPart = 4;

/** Loss is judged over at least so many packets */
static const UInt32 MinLossPackets = 32;

/** While competing, a queue in which more than one packet in so many is lost is full, whatever length it had before */
static const UInt32 FullQueueLossPart = 5;

/** The window grows to at most so many times what the path and its queue hold at the bandwidth */
static const UInt32 MostWindowParts = 2;

/** What stays of the window when packets were lost in a queue, in percent */
static const UInt32 LossReduction = 70;
static const UInt32 ProbeLossReduction = 85;

/** In a queue that is much shorter than what is allowed, the part of what the window allows more that is used */
static const UInt32 ShortQueuePart = 8;

/** Rounds with a queue made by others, before this side competes with them */
static const UInt32 FirstRoundsToCompete = 5;
static const UInt32 RoundsToCompete = 3;

/** While competing, how often it is seen whether the others are still there */
static const UInt32 CompeteRounds = 16;
static const UInt32 LeastCompeteRounds = 4;

/** Others that make a queue on purpose make at least this one */
static const UInt32 LeastCompetitionUs = 40000;

/** So long at most the base delay from before a competition is kept, and the window from a former one */
static const UInt64 HeldDelayUs = 30000000;

/** The round trip that rates are derived from before it is known, and at least */
static const UInt32 UnknownDelayUs = 100000;
static const UInt32 LeastDelayUs = 1000;

/** So long after a judgement packets that arrive after all change it */
static const UInt64 UndoUs = 10000000;

/** Limits that keep the products within 64 bits: about 270 GB per second, and 16 seconds */
static const UInt64 MaxRate = (UInt64) 1 << 38;
static const UInt32 MaxDelayUs = 1 << 24;

/** What the ends need to answer with the usual passes, but no more than four fifths of the allowed queue: it fits into that */
static const UInt32 UsualEndsWaitUs = 15000;

const CORE::CString CDRNModelController::ControllerName = "model";

/*-------------------------------------------------------------------------*/

static UInt64
Percent( UInt64 value, UInt32 percent )
{GUCEF_TRACE;

    return value / 100 * percent + value % 100 * percent / 100;
}

/*-------------------------------------------------------------------------*/

/** The largest number whose third power is not above the value */
static UInt64
CubeRoot( UInt64 value )
{GUCEF_TRACE;

    UInt64 root = 0;
    for ( UInt64 bit=(UInt64) 1 << 20; 0!=bit; bit>>=1 )
    {
        UInt64 larger = root + bit;
        if ( larger * larger * larger <= value )
            root = larger;
    }
    return root;
}

/*-------------------------------------------------------------------------*/

CDRNModelController::CDRNModelController( void )
    : CIDRNCongestionController()
    , m_maxBytesPerSecond( DRN_UNLIMITED )
    , m_allowedQueueUs( 25000 )
    , m_isQueueShared( false )
    , m_initialPackets( 10 )
    , m_packetSize( DRN_DEFAULT_DATAGRAM_SIZE )
    , m_state( STATE_START )
    , m_stateTime( 0 )
    , m_stateRounds( 0 )
    , m_delivered( 0 )
    , m_stateDelivered( 0 )
    , m_cruiseRounds( 0 )
    , m_random( 1 )
    , m_sendRate( DRN_UNLIMITED )
    , m_maxBytesInFlight( DRN_UNLIMITED )
    , m_rateIndex( 0 )
    , m_bandwidth( 0 )
    , m_isBandwidthMeasured( false )
    , m_filledRounds( 0 )
    , m_delayIndex( 0 )
    , m_delaySpanStart( 0 )
    , m_endsWaitUs( 0 )
    , m_baseDelayUs( 0 )
    , m_baseDelayTime( 0 )
    , m_confirmedDelayUs( 0 )
    , m_trialDelayUs( 0 )
    , m_trialConfirmedUs( 0 )
    , m_trialBandwidth( 0 )
    , m_trialMeanUs( 0 )
    , m_nextTrialTime( 0 )
    , m_trialWaitUs( TrialWaitUs )
    , m_shortDelayTime( 0 )
    , m_isBaseDelaySeen( false )
    , m_sustainedStart( 0 )
    , m_sustainedBytes( 0 )
    , m_sustainedRate( 0 )
    , m_highestRate( 0 )
    , m_isTrialQueueMeasured( false )
    , m_measureTime( 0 )
    , m_measuredDelayUs( 0 )
    , m_measuresAlike( 0 )
    , m_recentDelayIndex( 0 )
    , m_roundEnd( 0 )
    , m_roundStart( 0 )
    , m_roundDelivered( 0 )
    , m_roundSent( 0 )
    , m_roundRate( 0 )
    , m_roundFlight( 0 )
    , m_roundDelayUs( 0 )
    , m_roundDelays( 0 )
    , m_roundDelayCount( 0 )
    , m_variationUs( 0 )
    , m_lastDelayUs( 0 )
    , m_roundRisesUs( 0 )
    , m_roundFallsUs( 0 )
    , m_risesUs( 0 )
    , m_fallsUs( 0 )
    , m_swingUs( 0 )
    , m_averageDelayUs( 0 )
    , m_unqueuedDelayUs( 0 )
    , m_measuredDelays( 0 )
    , m_measuredDelayCount( 0 )
    , m_startsLeft( MostStartRepeats )
    , m_bytesPerSample( 0 )
    , m_roundLongestUs( 0 )
    , m_previousLongestUs( 0 )
    , m_previousQueueUs( 0 )
    , m_deepestQueueUs( 0 )
    , m_roundFilled( false )
    , m_roundSendRate( 0 )
    , m_previousSendRate( 0 )
    , m_checkStart( 0 )
    , m_checkDelivered( 0 )
    , m_checkRate( 0 )
    , m_growthRate( 0 )
    , m_growthRounds( 0 )
    , m_spanPackets( 0 )
    , m_spanLost( 0 )
    , m_lossShare( 0 )
    , m_queuedLossShare( 0 )
    , m_queuedRounds( 0 )
    , m_isCompeting( false )
    , m_isQueueMeasured( false )
    , m_competeRounds( 0 )
    , m_window( DRN_UNLIMITED )
    , m_windowMax( 0 )
    , m_windowTime( 0 )
    , m_windowQueueUs( 0 )
    , m_isPathDead( false )
    , m_pathTime( 0 )
    , m_undoBandwidth( 0 )
    , m_undoTime( 0 )
    , m_undoSent( 0 )
    , m_undoAcked( 0 )
    , m_undoWindow( 0 )
    , m_undoWindowMax( 0 )
    , m_undoLost( 0 )
    , m_unqueuedFlight( 0 )
    , m_competeWindow( 0 )
    , m_competeTime( 0 )
{GUCEF_TRACE;

    Restart( 0, 0, 0 );
}

/*-------------------------------------------------------------------------*/

CDRNModelController::~CDRNModelController()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const
CORE::CString& CDRNModelController::GetControllerName( void ) const
{GUCEF_TRACE;

    return ControllerName;
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::Start( UInt64 now, const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    ApplyPlan( plan );
    m_random = (UInt32) ( now ^ ( now >> 32 ) );
    m_lossShare = 0;
    m_undoBandwidth = 0;
    m_pathTime = 0;
    Restart( now, plan.m_startBytesPerSecond, plan.m_startBaseDelayUs );
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::ApplyPlan( const CDRNLinkPlan& plan )
{GUCEF_TRACE;

    m_maxBytesPerSecond = plan.m_fixedBytesPerSecond;
    m_allowedQueueUs = plan.m_allowedQueueUs < MaxDelayUs ? plan.m_allowedQueueUs : MaxDelayUs;
    m_initialPackets = plan.m_initialPackets > DRN_MIN_PACKETS_PER_ROUND ? plan.m_initialPackets : DRN_MIN_PACKETS_PER_ROUND;
    SetPacketSize( plan.m_maxPacketSize );
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::SetAllowedQueue( UInt32 allowedQueueUs )
{GUCEF_TRACE;

    allowedQueueUs = allowedQueueUs < MaxDelayUs ? allowedQueueUs : MaxDelayUs;
    if ( m_allowedQueueUs == allowedQueueUs )
        return;
    m_allowedQueueUs = allowedQueueUs;
    UpdateLimits();
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::SetQueueShared( bool isShared )
{GUCEF_TRACE;

    m_isQueueShared = isShared;
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::SetPacketSize( UInt32 maxPacketSize )
{GUCEF_TRACE;

    m_packetSize = 0 != maxPacketSize ? maxPacketSize : DRN_DEFAULT_DATAGRAM_SIZE;
    UpdateLimits();
}

/*-------------------------------------------------------------------------*/

/** Knows nothing of the path but what is given, 0 = unknown */
void
CDRNModelController::Restart( UInt64 now, UInt64 bytesPerSecond, UInt32 baseDelayUs )
{GUCEF_TRACE;

    bytesPerSecond = bytesPerSecond < MaxRate ? bytesPerSecond : MaxRate;
    baseDelayUs = baseDelayUs < MaxDelayUs ? baseDelayUs : MaxDelayUs;
    for ( UInt32 i=0; i<RateRounds; ++i )
        m_rates[ i ] = 0;
    m_rateIndex = 0;
    m_rates[ 0 ] = bytesPerSecond;
    m_bandwidth = bytesPerSecond;
    m_isBandwidthMeasured = false;
    m_filledRounds = 0;
    for ( UInt32 i=0; i<DelaySpans; ++i )
        m_delays[ i ] = 0;
    m_delayIndex = 0;
    m_delaySpanStart = now;
    m_delays[ 0 ] = baseDelayUs;
    m_endsWaitUs = 0;
    m_baseDelayUs = baseDelayUs;
    m_baseDelayTime = now;
    m_measureTime = now;
    m_measuredDelayUs = 0;
    m_measuresAlike = 0;
    for ( UInt32 i=0; i<RecentDelays; ++i )
        m_recentDelays[ i ] = 0;
    m_recentDelayIndex = 0;
    m_roundEnd = 0;
    m_roundStart = now;
    m_roundDelivered = 0;
    m_roundSent = 0;
    m_roundRate = 0;
    m_roundDelayUs = 0;
    m_roundDelays = 0;
    m_roundDelayCount = 0;
    m_variationUs = 0;
    m_lastDelayUs = 0;
    m_roundRisesUs = 0;
    m_roundFallsUs = 0;
    m_risesUs = 0;
    m_fallsUs = 0;
    m_swingUs = 0;
    m_averageDelayUs = 0;
    m_unqueuedDelayUs = 0;
    m_startsLeft = MostStartRepeats;
    m_bytesPerSample = 0;
    m_confirmedDelayUs = baseDelayUs;
    m_trialDelayUs = 0;
    m_nextTrialTime = 0;
    m_trialWaitUs = TrialWaitUs;
    m_shortDelayTime = now;
    m_isBaseDelaySeen = 0 == baseDelayUs;
    m_sustainedStart = now;
    m_sustainedBytes = 0;
    m_sustainedRate = 0;
    m_highestRate = bytesPerSecond;
    m_roundLongestUs = 0;
    m_previousLongestUs = 0;
    m_previousQueueUs = 0;
    m_deepestQueueUs = 0;
    m_roundFlight = 0;
    m_roundFilled = false;
    m_previousSendRate = 0;
    m_roundSendRate = 0;
    m_checkStart = now;
    m_checkDelivered = 0;
    m_checkRate = 0;
    m_unqueuedFlight = 0;
    m_growthRate = 0;
    m_growthRounds = 0;
    m_spanPackets = 0;
    m_spanLost = 0;
    m_queuedLossShare = m_lossShare;
    m_queuedRounds = 0;
    m_isCompeting = false;
    m_isQueueMeasured = false;
    m_competeWindow = 0;
    m_competeTime = 0;
    m_window = DRN_UNLIMITED;
    m_windowMax = 0;
    m_windowTime = 0;
    m_undoLost = 0;
    m_isPathDead = false;
    SetState( now, STATE_START );
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::SetState( UInt64 now, TState state )
{GUCEF_TRACE;

    if ( 0 != m_trialDelayUs && STATE_START != state )
        EndTrial( now, false );
    m_state = state;
    m_measuredDelays = 0;
    m_measuredDelayCount = 0;
    m_stateDelivered = m_delivered;
    m_stateTime = now;
    m_stateRounds = 0;
    UpdateLimits();
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::Cruise( UInt64 now )
{GUCEF_TRACE;

    m_random = m_random * 1664525 + 1013904223;
    m_cruiseRounds = CruiseRounds + ( m_random >> 16 ) % ( CruiseRoundsDrawn + 1 );
    SetState( now, STATE_CRUISE );
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::UpdateBandwidth( void )
{GUCEF_TRACE;

    m_bandwidth = 0;
    for ( UInt32 i=0; i<RateRounds; ++i )
        if ( m_rates[ i ] > m_bandwidth )
            m_bandwidth = m_rates[ i ];
}

/*-------------------------------------------------------------------------*/

/** What was measured before does not hold any more */
void
CDRNModelController::SetBandwidth( UInt64 bytesPerSecond )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<RateRounds; ++i )
        m_rates[ i ] = 0;
    m_rates[ m_rateIndex ] = bytesPerSecond;
    m_bandwidth = bytesPerSecond;
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::MeasureDelay( UInt64 now, UInt32 rttUs )
{GUCEF_TRACE;

    rttUs = rttUs < MaxDelayUs ? rttUs : MaxDelayUs;
    if ( ( m_isCompeting || 0 != m_queuedRounds ) && now < m_baseDelayTime + HeldDelayUs && now >= m_delaySpanStart + DelaySpanUs )
        m_delaySpanStart = now;             // the queue of others says nothing about the path
    if ( now >= m_delaySpanStart + DelaySpanUs )
    {
        UInt64 spans = ( now - m_delaySpanStart ) / DelaySpanUs;
        m_delaySpanStart += spans * DelaySpanUs;
        for ( UInt64 i=0; i<spans && i<DelaySpans; ++i )
        {
            m_delayIndex = ( m_delayIndex + 1 ) % DelaySpans;
            m_delays[ m_delayIndex ] = 0;
        }
    }
    if ( 0 == m_delays[ m_delayIndex ] || rttUs < m_delays[ m_delayIndex ] )
        m_delays[ m_delayIndex ] = rttUs;
    UInt32 before = m_baseDelayUs;
    m_baseDelayUs = 0;
    for ( UInt32 i=0; i<DelaySpans; ++i )
        if ( 0 != m_delays[ i ] && ( 0 == m_baseDelayUs || m_delays[ i ] < m_baseDelayUs ) )
            m_baseDelayUs = m_delays[ i ];
    if ( 0 == m_confirmedDelayUs || m_baseDelayUs < m_confirmedDelayUs )
        m_confirmedDelayUs = m_baseDelayUs;
    if ( m_baseDelayUs > m_confirmedDelayUs + UnconfirmedDelayUs )
        m_baseDelayUs = m_confirmedDelayUs + UnconfirmedDelayUs;
    if ( rttUs <= GetLeastTrialDelay( 0 != m_trialDelayUs ? m_trialDelayUs : m_baseDelayUs ) )
    {
        m_shortDelayTime = now;
        m_isBaseDelaySeen = true;
        if ( now >= m_nextTrialTime )
            m_trialWaitUs = TrialWaitUs;
    }
    if ( rttUs <= before + before / 32 + 500 )
        m_baseDelayTime = now;

    m_recentDelays[ m_recentDelayIndex ] = rttUs;
    m_recentDelayIndex = ( m_recentDelayIndex + 1 ) % RecentDelays;
    if ( 0 == m_roundDelayUs || rttUs < m_roundDelayUs )
        m_roundDelayUs = rttUs;
    if ( rttUs > m_roundLongestUs )
        m_roundLongestUs = rttUs;
    if ( 0 != m_lastDelayUs )
    {
        if ( rttUs > m_lastDelayUs )
            m_roundRisesUs += rttUs - m_lastDelayUs;
        else
            m_roundFallsUs += m_lastDelayUs - rttUs;
    }
    m_lastDelayUs = rttUs;
    m_roundDelays += rttUs;
    ++m_roundDelayCount;
}

/*-------------------------------------------------------------------------*/

/** What every one of the last round trips waited in queues, in microseconds; 0 until there are enough */
UInt32
CDRNModelController::GetRecentQueue( void ) const
{GUCEF_TRACE;

    UInt32 shortest = MaxDelayUs;
    for ( UInt32 i=0; i<RecentDelays; ++i )
        if ( m_recentDelays[ i ] < shortest )
            shortest = m_recentDelays[ i ];
    return shortest > m_baseDelayUs ? shortest - m_baseDelayUs : 0;
}

/*-------------------------------------------------------------------------*/

/** What the path holds with empty queues */
UInt64
CDRNModelController::GetPathBytes( void ) const
{GUCEF_TRACE;

    // while the ends take their time as well as much has to be on its way, else every round delivers less than the one before
    return m_bandwidth * ( (UInt64) m_baseDelayUs + m_endsWaitUs ) / 1000000;
}

/*-------------------------------------------------------------------------*/

/** For rates that follow from a number of packets per round trip. A round trip that is too short to be true gives no more than one of a millisecond */
UInt64
CDRNModelController::GetRoundTrip( void ) const
{GUCEF_TRACE;

    if ( 0 == m_baseDelayUs )
        return UnknownDelayUs;
    return m_baseDelayUs > LeastDelayUs ? m_baseDelayUs : LeastDelayUs;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNModelController::GetFloor( void ) const
{GUCEF_TRACE;

    return (UInt64) DRN_MIN_PACKETS_PER_ROUND * m_packetSize;
}

/*-------------------------------------------------------------------------*/

/**
 *  How much longer than the base delay packets are on their way without a queue of its own. A queue changes slowly from one
 *  packet to the next, also the queue of others: a delay that keeps going up and down is made by the path. What the packets
 *  waited while there was no queue of its own counts as far as the delay went up and down enough to explain it.
 */
UInt32
CDRNModelController::GetVariation( void ) const
{GUCEF_TRACE;

    UInt32 shortestUs = m_baseDelayUs + OwnVariationUs;
    UInt32 waitUs = m_unqueuedDelayUs > shortestUs ? m_unqueuedDelayUs - shortestUs : 0;
    UInt32 swingUs = m_swingUs;
    if ( STATE_START == m_state )
    {
        // neither the wait nor the bandwidth is known yet: the last round and the one that runs have to do
        waitUs = waitUs > MaxJitterUs ? waitUs : MaxJitterUs;
        UInt32 roundSwingUs = GetSwing( m_risesUs > m_roundRisesUs ? m_risesUs : m_roundRisesUs, m_fallsUs > m_roundFallsUs ? m_fallsUs : m_roundFallsUs );
        UInt32 burstsUs = GetBurstSwing();
        roundSwingUs = roundSwingUs > burstsUs ? roundSwingUs - burstsUs : 0;
        swingUs = swingUs > roundSwingUs ? swingUs : roundSwingUs;
    }
    else
    {
        // a long queue of others swings a little too
        UInt32 othersUs = waitUs / QueueSwingPart;
        swingUs = swingUs > othersUs ? swingUs - othersUs : 0;
    }
    swingUs = swingUs < MaxJitterUs / 2 ? 2 * swingUs : MaxJitterUs;
    UInt32 jitterUs = waitUs < swingUs ? waitUs : swingUs;
    jitterUs = m_variationUs > jitterUs ? m_variationUs : jitterUs;
    return m_endsWaitUs > jitterUs ? m_endsWaitUs : jitterUs;   // packets may have waited until a pass read them
}

/*-------------------------------------------------------------------------*/

/** What packets that leave together make of it in the round */
UInt32
CDRNModelController::GetBurstSwing( void ) const
{GUCEF_TRACE;

    UInt64 burstsUs = (UInt64) m_roundDelayCount * ( STATE_START == m_state ? StartSwingPerDelayUs : SwingPerDelayUs );
    burstsUs = burstsUs > LeastSwingUs ? burstsUs : LeastSwingUs;
    return burstsUs < MaxDelayUs ? (UInt32) burstsUs : MaxDelayUs;
}

/*-------------------------------------------------------------------------*/

/**
 *  At the end of a round. Rises and falls are averaged apart, because one swing can take longer than a round. At the start every
 *  round is another one: the first packets leave together, and in the last ones the queue only grows
 */
void
CDRNModelController::UpdateSwing( void )
{GUCEF_TRACE;

    UInt32 risesUs = m_roundRisesUs < MaxDelayUs ? (UInt32) m_roundRisesUs : MaxDelayUs;
    UInt32 fallsUs = m_roundFallsUs < MaxDelayUs ? (UInt32) m_roundFallsUs : MaxDelayUs;
    if ( STATE_START == m_state || ( 0 == m_risesUs && 0 == m_fallsUs ) )
    {
        m_risesUs = risesUs;
        m_fallsUs = fallsUs;
    }
    else
    {
        m_risesUs = (UInt32) ( (Int32) m_risesUs + ( (Int32) risesUs - (Int32) m_risesUs ) / 8 );
        m_fallsUs = (UInt32) ( (Int32) m_fallsUs + ( (Int32) fallsUs - (Int32) m_fallsUs ) / 8 );
    }
    UInt64 ownUs = 0 != m_bandwidth ? (UInt64) SwingPackets * m_packetSize * 1000000 / m_bandwidth : 0;
    // the time of a packet follows from the bandwidth, which is far too low where the variation keeps the sender small
    ownUs = ownUs < m_baseDelayUs / 2 ? ownUs : m_baseDelayUs / 2;
    UInt32 burstsUs = GetBurstSwing();
    ownUs = ownUs > burstsUs ? ownUs : burstsUs;
    UInt32 swingUs = GetSwing( m_risesUs, m_fallsUs );
    m_swingUs = swingUs > ownUs ? swingUs - (UInt32) ownUs : 0;
}

/*-------------------------------------------------------------------------*/

/** How far the delay went up and came down again: a queue that only grows, or only shrinks, gives nothing */
UInt32
CDRNModelController::GetSwing( UInt64 risesUs, UInt64 fallsUs ) const
{GUCEF_TRACE;

    UInt64 swingUs = 2 * ( risesUs < fallsUs ? risesUs : fallsUs );
    return swingUs < MaxDelayUs ? (UInt32) swingUs : MaxDelayUs;
}

/*-------------------------------------------------------------------------*/

/** A queue above it is not made by what is allowed */
UInt32
CDRNModelController::GetTooLongQueue( void ) const
{GUCEF_TRACE;

    UInt64 tooLongUs = m_allowedQueueUs + m_allowedQueueUs / 2 + GetVariation();
    if ( 0 != m_bandwidth )
    {
        // with two packets on their way one waits for the other, and the base delay holds the time of one: more says that the rate is low for another reason
        UInt64 packetsUs = (UInt64) 2 * m_packetSize * 1000000 / m_bandwidth;
        tooLongUs += packetsUs < m_baseDelayUs ? packetsUs : m_baseDelayUs;
    }
    return tooLongUs < MaxDelayUs ? (UInt32) tooLongUs : MaxDelayUs;
}

/*-------------------------------------------------------------------------*/

/** While there is a queue what arrives is what the path gives: when that is much less than it was it carries less, or others came */
void
CDRNModelController::CheckOverload( const CDRNDeliverySample& sample )
{GUCEF_TRACE;

    m_checkDelivered += sample.m_bytesAcked;
    UInt64 duration = sample.m_now - m_checkStart;
    if ( duration < CheckUs || m_checkDelivered < (UInt64) CheckPackets * m_packetSize )
        return;
    UInt64 rate = m_checkDelivered * 1000000 / duration;
    bool isOverloaded = !m_isCompeting && STATE_START != m_state && GetRecentQueue() > GetTooLongQueue() && rate < Percent( m_bandwidth, 70 );
    m_checkStart = sample.m_now;
    m_checkDelivered = 0;
    if ( !isOverloaded )
    {
        m_checkRate = 0;
        return;
    }
    if ( 0 == m_checkRate )
    {
        m_checkRate = rate;     // a pause of the path looks the same once
        return;
    }
    if ( m_roundFlight > m_unqueuedFlight )
        m_unqueuedFlight = m_roundFlight;
    SetBandwidth( rate > m_checkRate ? rate : m_checkRate );
    m_roundRate = 0;
    m_checkRate = 0;
    if ( STATE_MEASURE != m_state )
        SetState( sample.m_now, STATE_YIELD );
}

/*-------------------------------------------------------------------------*/

/** @param tolerated on top of what the path loses at any rate, in 1/65536 */
bool
CDRNModelController::IsLossExcessive( UInt64 packets, UInt64 lost, UInt32 tolerated ) const
{GUCEF_TRACE;

    // chance alone hardly ever gives three times the square root more than expected
    UInt64 expected = packets * ( (UInt64) m_lossShare + tolerated ) / LossUnit;
    if ( lost <= expected )
        return false;
    UInt64 excess = lost - expected;
    return excess * excess > 9 * expected;
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::OnPacketSent( UInt64 now, UInt32 size, UInt64 bytesInFlight, bool /* senderIsIdle */ )
{GUCEF_TRACE;

    if ( 0 == m_roundSent && 0 == m_roundDelivered )
        m_roundStart = now;
    m_roundSent += size;
    m_undoSent += size;
    if ( bytesInFlight > m_roundFlight )
        m_roundFlight = bytesInFlight;
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::OnAcknowledged( const CDRNDeliverySample& sample )
{GUCEF_TRACE;

    if ( 0 != m_pathTime )
    {
        if ( sample.m_now < m_pathTime + sample.m_rttUs )
            return;                         // left before the path changed
        if ( 0 != sample.m_packetsAcked )
            m_pathTime = 0;
    }
    if ( 0 != sample.m_rttUs )
    {
        MeasureDelay( sample.m_now, sample.m_rttUs );
        if ( STATE_MEASURE == m_state && sample.m_deliveredAtSend > m_stateDelivered )
        {
            // it left after there was room: the queue from before was gone
            m_measuredDelays += m_lastDelayUs;
            ++m_measuredDelayCount;
        }
    }
    if ( 0 != sample.m_packetsAcked )
    {
        UInt32 usualUs = m_allowedQueueUs / 5 * 4 < UsualEndsWaitUs ? m_allowedQueueUs / 5 * 4 : UsualEndsWaitUs;
        m_endsWaitUs = sample.m_endsWaitUs > usualUs ? sample.m_endsWaitUs - usualUs : 0;
    }
    m_roundDelivered += sample.m_bytesAcked;
    m_spanPackets += sample.m_packetsAcked + sample.m_packetsLost;
    m_spanLost += sample.m_packetsLost;
    OnNotLost( sample.m_now, sample.m_packetsNotLost );
    m_undoAcked += sample.m_bytesAcked;
    m_delivered = sample.m_delivered;
    if ( 0 != m_undoBandwidth && m_undoAcked > m_undoSent )
        UndoPersistentLoss( sample.m_now );       // older packets are among them, although none was declared lost

    if ( 0 != sample.m_packetsAcked )
    {
        m_isPathDead = false;
        // nothing arrives faster than it left, whatever the other side says
        UInt64 fastest = m_roundSendRate > m_previousSendRate ? m_roundSendRate : m_previousSendRate;
        fastest = fastest < MaxRate ? fastest / 4 * 5 : MaxRate;
        UInt64 rate = sample.m_deliveryRate < fastest ? sample.m_deliveryRate : fastest;
        if ( !sample.m_isSenderLimited )
            m_roundFilled = true;
        if ( ( !sample.m_isSenderLimited || rate > m_bandwidth ) && rate > m_roundRate )
            m_roundRate = rate;
        if ( rate > m_bandwidth )
        {
            m_rates[ m_rateIndex ] = rate;
            m_bandwidth = rate;
        }
    }
    CheckOverload( sample );
    if ( DRN_UNLIMITED != m_window && 0 != sample.m_bytesAcked && m_roundFlight >= m_window / 4 * 3 )
        GrowWindow( sample.m_now, sample.m_bytesAcked );
    if ( 0 != sample.m_packetsAcked && sample.m_deliveredAtSend >= m_roundEnd && sample.m_now >= m_roundStart + MinRoundUs )
        EndRound( sample );
    Advance( sample );
    UpdateLimits();
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::EndRound( const CDRNDeliverySample& sample )
{GUCEF_TRACE;

    UInt32 queueUs = m_roundDelayUs > m_baseDelayUs ? m_roundDelayUs - m_baseDelayUs : 0;
    ++m_stateRounds;

    UInt32 averageDelayUs = m_averageDelayUs;       // of the rounds before
    if ( 0 != m_roundDelayCount )
    {
        UpdateSwing();
        // a queue makes every packet wait, what differs between the packets of a round is not the queue
        UInt32 meanUs = (UInt32) ( m_roundDelays / m_roundDelayCount );
        m_averageDelayUs = 0 == m_averageDelayUs ? meanUs : ( m_averageDelayUs * 3 + meanUs ) / 4;
        UInt32 variationUs = meanUs > m_roundDelayUs + OwnVariationUs ? meanUs - m_roundDelayUs - OwnVariationUs : 0;
        variationUs = variationUs < MaxVariationUs ? variationUs : MaxVariationUs;
        bool isSteady = STATE_CRUISE == m_state && m_stateRounds > 2 && queueUs < m_allowedQueueUs / 2 + 1000;
        if ( variationUs > m_variationUs && !isSteady )
            variationUs = m_variationUs;        // the queue itself changes
        if ( variationUs > m_variationUs )
            m_variationUs += ( variationUs - m_variationUs + 1 ) / 2;
        else
            m_variationUs -= ( m_variationUs - variationUs ) / 16;
    }
    bool filled = m_roundFilled;
    if ( filled && 0 != m_roundDelayCount )
    {
        UInt64 bytes = m_roundDelivered / m_roundDelayCount;
        m_bytesPerSample = 0 == m_bytesPerSample ? bytes : ( m_bytesPerSample * 7 + bytes ) / 8;
    }

    if ( !filled )
        m_filledRounds = 0;
    else
    if ( m_filledRounds < RateRounds )
        ++m_filledRounds;

    // a round of a sender with little to send says nothing: what is known stays
    if ( m_roundFilled )
    {
        m_isBandwidthMeasured = true;
        m_rates[ m_rateIndex ] = m_roundRate;
        UpdateBandwidth();
        m_rateIndex = ( m_rateIndex + 1 ) % RateRounds;
        m_rates[ m_rateIndex ] = 0;
    }

    // loss in a round in which the queue was about as long as it gets is loss in that queue
    UInt32 longestUs = m_roundLongestUs > m_previousLongestUs ? m_roundLongestUs : m_previousLongestUs;
    UInt32 longestQueueUs = longestUs > m_baseDelayUs ? longestUs - m_baseDelayUs : 0;
    UInt32 previousQueueUs = m_previousLongestUs > m_baseDelayUs ? m_previousLongestUs - m_baseDelayUs : 0;
    bool isQueueFalling = m_roundLongestUs < m_baseDelayUs + previousQueueUs / 8 * 7;
    if ( longestQueueUs > m_deepestQueueUs )
        m_deepestQueueUs = longestQueueUs;
    else
        m_deepestQueueUs -= m_deepestQueueUs / 512;
    UInt32 shortestQueueUs = queueUs > m_previousQueueUs ? queueUs : m_previousQueueUs;
    m_previousQueueUs = queueUs;
    bool isQueueFull = longestQueueUs > LeastQueueUs && shortestQueueUs > longestQueueUs / 2 && longestQueueUs > m_deepestQueueUs / 8 * 7;
    if ( m_isCompeting && !isQueueFull && m_spanPackets >= MinLossPackets && m_spanLost > m_spanPackets / FullQueueLossPart )
    {
        // the longest one was a delay of the path, or the queue became shorter: without this no loss would ever end the growth
        m_deepestQueueUs = longestQueueUs;
        isQueueFull = true;
    }
    if ( isQueueFull && 0 != m_spanPackets )
        m_queuedLossShare = (UInt32) ( (Int64) m_queuedLossShare + ( (Int64) ( m_spanLost * LossUnit / m_spanPackets ) - (Int64) m_queuedLossShare ) / 8 );
    if ( isQueueFull && STATE_START != m_state && STATE_MEASURE != m_state && m_queuedLossShare > m_lossShare + m_lossShare / 2 && IsLossExcessive( m_spanPackets, m_spanLost, 0 ) &&
         ( DRN_UNLIMITED == m_window || sample.m_now >= m_windowTime + 2 * ( m_baseDelayUs + longestQueueUs ) ) )
    {
        ReduceWindow( sample.m_now, m_roundFlight, longestQueueUs );
        m_spanPackets = 0;
        m_spanLost = 0;
    }
    else
    if ( DRN_UNLIMITED != m_window && !m_isCompeting )
    {
        if ( longestQueueUs > m_windowQueueUs + m_windowQueueUs / 16 + 500 )
            m_window = DRN_UNLIMITED;       // the queue holds more: it was not full
        else
        if ( longestQueueUs < m_windowQueueUs / 2 && filled && m_roundFlight >= m_window / 4 * 3 )
            EnlargeWindow( m_window / 128 );    // it is far from full
    }
    if ( m_spanPackets >= MinLossPackets && STATE_PROBE != m_state )
        EndLossSpan( isQueueFull );

    UInt32 tooLongUs = GetTooLongQueue();
    if ( m_isCompeting && filled )
        EnlargeWindow( m_window / 32 );     // the others may have grown for long before
    if ( m_isCompeting && ( ++m_competeRounds > CompeteRounds || ( isQueueFalling && m_competeRounds > LeastCompeteRounds ) ) )
        EndCompetition( sample.m_now );       // without a part in the queue it shows whether others still make one; they do the same when it falls
    if ( queueUs > tooLongUs && STATE_START != m_state && STATE_DRAIN != m_state )
    {
        if ( 1 == ++m_queuedRounds && m_roundFlight > m_unqueuedFlight )
            m_unqueuedFlight = m_roundFlight;
        bool isTrial = 0 != m_competeWindow && sample.m_now < m_competeTime + HeldDelayUs;
        if ( isQueueFalling || STATE_MEASURE == m_state )
            m_queuedRounds = 1;
        if ( !m_isCompeting && queueUs > LeastCompetitionUs && m_queuedRounds >= ( isTrial ? RoundsToCompete : FirstRoundsToCompete ) )
        {
            if ( isTrial || m_isQueueMeasured )
                Compete( sample.m_now, longestQueueUs, isTrial );
            else
            {
                // several senders with a queue of their own look the same until they leave room
                m_isQueueMeasured = true;
                m_queuedRounds = 1;
                SetState( sample.m_now, STATE_MEASURE );
            }
        }
    }
    else
    if ( queueUs <= tooLongUs || STATE_START == m_state )
    {
        m_queuedRounds = 0;
        m_unqueuedFlight = 0;
        m_isQueueMeasured = false;
        if ( m_isCompeting && queueUs <= m_allowedQueueUs )
            EndCompetition( sample.m_now );
        else
        if ( !m_isCompeting && queueUs <= m_allowedQueueUs && 0 == m_trialDelayUs )
            m_competeWindow = 0;            // the others are gone. In a trial their queue counts as delay of the path
    }

    if ( 0 != m_trialDelayUs )
    {
        if ( m_bandwidth >= Percent( m_trialBandwidth, TrialGrowth ) && queueUs <= Percent( m_allowedQueueUs, TrialQueue ) + LeastQueueUs + GetVariation() )
            EndTrial( sample.m_now, true );
    }
    MeasureSustainedRate( sample.m_now );

    // with more on its way than the path holds at the fastest rate it ever had, and a queue of that size, it was full also when
    // the sender then had to wait. A few packets that leave together are no queue
    const bool wasPathFull = STATE_START == m_state && 0 != m_baseDelayUs && longestQueueUs > m_baseDelayUs / 4 &&
                             m_roundFlight > Percent( m_bandwidth * m_baseDelayUs / 1000000, 125 );

    m_roundEnd = sample.m_delivered;
    m_roundStart = sample.m_now;
    m_roundDelivered = 0;
    m_roundSent = 0;
    m_roundRate = 0;
    m_previousSendRate = m_roundSendRate;
    m_roundSendRate = m_sendRate;
    m_roundDelayUs = 0;
    m_roundDelays = 0;
    m_roundDelayCount = 0;
    m_roundRisesUs = 0;
    m_roundFallsUs = 0;
    m_previousLongestUs = m_roundLongestUs;
    m_roundLongestUs = 0;
    m_roundFlight = 0;
    m_roundFilled = false;

    if ( ( STATE_START == m_state || STATE_PROBE == m_state ) && ( filled || wasPathFull ) )
    {
        UInt32 growth = STATE_START == m_state ? 125 : ( m_allowedQueueUs < GentleQueueUs && 0 == m_growthRounds ? 104 : 110 );
        if ( m_bandwidth >= Percent( m_growthRate, growth ) )
        {
            m_growthRate = m_bandwidth;
            if ( averageDelayUs > m_unqueuedDelayUs )
                m_unqueuedDelayUs = averageDelayUs;     // the path was not full: what the packets waited was no queue of its own
            m_growthRounds = STATE_START == m_state ? 0 : m_growthRounds + 1;
            if ( m_growthRounds > 1 && !m_isCompeting && longestQueueUs < m_windowQueueUs / 4 )
                m_window = DRN_UNLIMITED;       // the path carries more than it did
        }
        else
        if ( STATE_START == m_state )
            ++m_growthRounds;
        else
        if ( m_stateRounds > 1 )
            SetState( sample.m_now, STATE_YIELD );
    }
}

/*-------------------------------------------------------------------------*/

/** Learns what the path loses at any rate: what is lost although nothing waits in a queue */
void
CDRNModelController::EndLossSpan( bool isQueueFull )
{GUCEF_TRACE;

    Int64 share = (Int64) ( m_spanLost * LossUnit / m_spanPackets );
    if ( !isQueueFull )
        m_lossShare = (UInt32) ( (Int64) m_lossShare + ( share - (Int64) m_lossShare ) / ( STATE_START == m_state ? 2 : 8 ) );
    m_spanPackets = 0;
    m_spanLost = 0;
}

/*-------------------------------------------------------------------------*/

/** Whether packets were lost in a queue that is much shorter than what is allowed: then it may be used in full */
bool
CDRNModelController::IsQueueShort( void ) const
{GUCEF_TRACE;

    return m_windowQueueUs <= m_allowedQueueUs / 4 * 3;
}

/*-------------------------------------------------------------------------*/

/** @param isTrial the others were there shortly before: the window from then is used again */
void
CDRNModelController::Compete( UInt64 now, UInt32 queueUs, bool isTrial )
{GUCEF_TRACE;

    m_isCompeting = true;
    m_undoLost = 0;             // the window from before was another one, or none
    m_competeRounds = 0;
    UInt64 flight = m_unqueuedFlight > m_roundFlight ? m_unqueuedFlight : m_roundFlight;
    if ( isTrial && m_competeWindow > flight )
    {
        m_window = m_competeWindow;
        LimitWindow( flight );      // the path may give less than it did
    }
    else
    {
        m_window = flight > GetFloor() ? flight : GetFloor();
        m_windowMax = m_window;
        m_windowTime = now;
    }
    m_windowQueueUs = queueUs;
    if ( !isTrial )
        m_competeTime = now;
}

/*-------------------------------------------------------------------------*/

/** Packets were lost in a queue that was full */
void
CDRNModelController::ReduceWindow( UInt64 now, UInt64 bytesInFlight, UInt32 queueUs )
{GUCEF_TRACE;

    m_undoWindow = m_window;
    m_undoWindowMax = m_windowMax;
    m_undoLost = m_spanLost;
    UInt64 flight = m_window < bytesInFlight ? m_window : bytesInFlight;
    if ( STATE_DRAIN == m_state )
    {
        // the start sends more than the path and its queue hold: the rest was lost, it is not on its way
        UInt64 heldBytes = m_bandwidth * ( m_baseDelayUs + queueUs ) / 1000000;
        flight = flight < heldBytes ? flight : heldBytes;
    }
    m_windowMax = flight < m_windowMax ? Percent( flight, 85 ) : flight;
    // the loss that an own probe made says less about the path, but where the queue is used in full it is the usual loss
    m_windowQueueUs = queueUs;
    bool isOwnProbe = !m_isCompeting && ( STATE_PROBE == m_state || STATE_YIELD == m_state ) && !IsQueueShort();
    m_window = Percent( flight, isOwnProbe || m_isCompeting ? ProbeLossReduction : LossReduction );
    m_window = m_window > GetFloor() ? m_window : GetFloor();
    m_windowTime = now;
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::EndCompetition( UInt64 now )
{GUCEF_TRACE;

    m_competeWindow = m_window;
    m_competeTime = now;
    m_window = DRN_UNLIMITED;
    m_isCompeting = false;
    m_queuedRounds = 0;
}

/*-------------------------------------------------------------------------*/

/** Without a limit it would grow for as long as no loss counts as that of a full queue. @param leastBytes what it may keep: a bandwidth that fell takes nothing away by itself */
void
CDRNModelController::LimitWindow( UInt64 leastBytes )
{GUCEF_TRACE;

    if ( DRN_UNLIMITED == m_window )
        return;
    UInt32 longestUs = m_roundLongestUs > m_previousLongestUs ? m_roundLongestUs : m_previousLongestUs;
    longestUs = longestUs > m_baseDelayUs ? longestUs : m_baseDelayUs;
    UInt64 mostBytes = m_bandwidth * longestUs / 1000000 * MostWindowParts;
    mostBytes = mostBytes > leastBytes ? mostBytes : leastBytes;
    mostBytes = mostBytes > GetFloor() ? mostBytes : GetFloor();
    if ( m_window > mostBytes )
        m_window = mostBytes;
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::EnlargeWindow( UInt64 bytes )
{GUCEF_TRACE;

    UInt64 before = m_window;
    m_window += bytes;
    LimitWindow( before );
}

/*-------------------------------------------------------------------------*/

/** The window grows with the third power of the time around the size at which packets were lost, or by half a packet a round */
void
CDRNModelController::GrowWindow( UInt64 now, UInt64 bytesAcked )
{GUCEF_TRACE;

    UInt64 before = m_window;
    UInt64 roundUs = m_baseDelayUs + GetRecentQueue();
    m_window += Percent( m_packetSize, 53 ) * bytesAcked / m_window;
    Int64 turnMs = (Int64) CubeRoot( m_windowMax / m_packetSize * 750000000 );
    Int64 timeMs = (Int64) ( ( now - m_windowTime + roundUs ) / 1000 ) - turnMs;
    timeMs = timeMs < 100000 ? timeMs : 100000;
    Int64 grown = (Int64) m_windowMax + timeMs * timeMs * timeMs / 1000000 * (Int64) m_packetSize / 2500;
    Int64 most = (Int64) ( m_window + bytesAcked / 2 );
    if ( grown > most )
        grown = most;
    if ( grown > (Int64) m_window )
        m_window = (UInt64) grown;
    LimitWindow( before );
}

/*-------------------------------------------------------------------------*/

/** What was seen with little on its way. A path that is still slower than its base delay became longer, or has a queue of others: that varies, a longer path does not */
void
CDRNModelController::EndMeasure( UInt64 now )
{GUCEF_TRACE;

    UInt32 shortestUs = m_baseDelayUs + GetRecentQueue();
    UInt32 differenceUs = shortestUs > m_measuredDelayUs ? shortestUs - m_measuredDelayUs : m_measuredDelayUs - shortestUs;
    m_measuresAlike = differenceUs <= shortestUs / 64 + 500 ? m_measuresAlike + 1 : 0;
    m_measuredDelayUs = shortestUs;
    if ( m_measuresAlike >= MeasuresToBelieve )
    {
        m_measuresAlike = 0;
        SetBaseDelay( now, shortestUs );
        m_confirmedDelayUs = shortestUs;
    }
    m_baseDelayTime = now;
    if ( 0 != m_measuredDelayCount )
    {
        // little was on its way: what the packets still waited was no queue of its own. A queue of others counts too, and is gone when they are
        UInt32 meanUs = (UInt32) ( m_measuredDelays / m_measuredDelayCount );
        UInt32 weight = m_measuredDelayCount < FullMeasuredDelays ? m_measuredDelayCount : FullMeasuredDelays;
        if ( m_isQueueShared || weight < FullMeasuredDelays / 4 )
            weight = FullMeasuredDelays / 4;    // with the short queue that is allowed then, one low measurement takes most of what is on its way
        m_unqueuedDelayUs = meanUs > m_unqueuedDelayUs ? meanUs : m_unqueuedDelayUs - ( m_unqueuedDelayUs - meanUs ) / FullMeasuredDelays * weight;
    }
}

/*-------------------------------------------------------------------------*/

/** What was measured before does not hold any more */
void
CDRNModelController::SetBaseDelay( UInt64 now, UInt32 delayUs )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DelaySpans; ++i )
        m_delays[ i ] = 0;
    m_delays[ m_delayIndex ] = delayUs;
    if ( delayUs != m_baseDelayUs )
        m_deepestQueueUs = 0;       // it was measured from the other one
    m_baseDelayUs = delayUs;
    m_delaySpanStart = now;
}

/*-------------------------------------------------------------------------*/

/** Below it the base delay grows by itself, or what is on its way is enough */
UInt32
CDRNModelController::GetLeastTrialDelay( UInt32 baseDelayUs ) const
{GUCEF_TRACE;

    UInt32 longerUs = m_allowedQueueUs / 2 + LeastQueueUs;
    return baseDelayUs + ( longerUs > UnconfirmedDelayUs ? longerUs : UnconfirmedDelayUs );
}

/*-------------------------------------------------------------------------*/

/** At the end of a round. While there is little to send the rate says nothing: what is known stays */
void
CDRNModelController::MeasureSustainedRate( UInt64 now )
{GUCEF_TRACE;

    if ( !m_roundFilled )
    {
        m_sustainedStart = now;
        m_sustainedBytes = 0;
        return;
    }
    m_sustainedBytes += m_roundDelivered;
    if ( now < m_sustainedStart + SustainedUs )
        return;
    m_sustainedRate = m_sustainedBytes * 1000000 / ( now - m_sustainedStart );
    m_highestRate -= m_highestRate / HighestRateFall;
    if ( m_sustainedRate > m_highestRate )
        m_highestRate = m_sustainedRate;
    m_sustainedStart = now;
    m_sustainedBytes = 0;
}

/*-------------------------------------------------------------------------*/

/** As on a path that became longer. One whose base delay was given, and not seen since, may have been longer from the start: what it could give is not known */
bool
CDRNModelController::IsRateLost( UInt64 now ) const
{GUCEF_TRACE;

    return now >= m_nextTrialTime && now >= m_shortDelayTime + NoShortDelayUs &&
           ( !m_isBaseDelaySeen || now >= m_shortDelayTime + LongDelayUs || m_sustainedRate < Percent( m_highestRate, TrialShare ) );
}

/*-------------------------------------------------------------------------*/

/** @param delayUs seen with little on its way */
bool
CDRNModelController::IsTrialDue( UInt64 now, UInt32 delayUs ) const
{GUCEF_TRACE;

    return !m_isCompeting && 0 != m_bandwidth && delayUs > GetLeastTrialDelay( m_baseDelayUs ) && IsRateLost( now );
}

/*-------------------------------------------------------------------------*/

/** Finds out whether the path became longer: as if the delay were its base delay */
void
CDRNModelController::BeginTrial( UInt64 now, UInt32 delayUs )
{GUCEF_TRACE;

    m_trialDelayUs = m_baseDelayUs;
    m_trialConfirmedUs = m_confirmedDelayUs;
    m_trialBandwidth = m_bandwidth;
    m_isBaseDelaySeen = true;
    m_trialMeanUs = 0 != m_measuredDelayCount ? (UInt32) ( m_measuredDelays / m_measuredDelayCount ) : m_averageDelayUs;
    m_isTrialQueueMeasured = m_isQueueMeasured;
    SetBaseDelay( now, delayUs );
    m_confirmedDelayUs = delayUs;
    BeginStart( now );
}

/*-------------------------------------------------------------------------*/

/** @param isLonger the path became longer: the base delay stays */
void
CDRNModelController::EndTrial( UInt64 now, bool isLonger )
{GUCEF_TRACE;

    if ( isLonger )
    {
        m_highestRate = 0;              // what it gave with the shorter delay says nothing about others that send
    }
    else
    {
        // round trips that were shorter still count
        UInt32 delayUs = m_trialDelayUs < m_baseDelayUs ? m_trialDelayUs : m_baseDelayUs;
        SetBaseDelay( now, delayUs );
        m_confirmedDelayUs = m_trialConfirmedUs < delayUs ? m_trialConfirmedUs : delayUs;
        m_isQueueMeasured = m_isTrialQueueMeasured;     // a queue of others that stayed still counts
    }
    m_nextTrialTime = now + m_trialWaitUs;
    m_trialWaitUs = 2 * m_trialWaitUs < MostTrialWaitUs ? 2 * m_trialWaitUs : MostTrialWaitUs;
    m_trialDelayUs = 0;
}

/*-------------------------------------------------------------------------*/

/** For when the path ended the start, not a queue. A path that is filled gives nothing for it but a queue: hence only a few times */
void
CDRNModelController::RepeatStart( UInt64 now )
{GUCEF_TRACE;

    --m_startsLeft;
    BeginStart( now );
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::BeginStart( UInt64 now )
{GUCEF_TRACE;

    m_growthRate = m_bandwidth;
    m_growthRounds = 0;
    m_spanPackets = 0;
    m_spanLost = 0;
    SetState( now, STATE_START );
}

/*-------------------------------------------------------------------------*/

/** From one state to the next */
void
CDRNModelController::Advance( const CDRNDeliverySample& sample )
{GUCEF_TRACE;

    UInt64 now = sample.m_now;
    UInt32 queueUs = GetRecentQueue();
    switch ( m_state )
    {
        case STATE_START:
        {
            bool lossy = m_spanPackets >= MinLossPackets && IsLossExcessive( m_spanPackets, m_spanLost, StartLossTolerated );
            bool isQueued = queueUs > m_allowedQueueUs + GetVariation();
            if ( 0 != m_trialDelayUs && m_baseDelayUs + queueUs <= m_trialMeanUs + m_allowedQueueUs )
                isQueued = false;           // they took as long before it: with a few packets on their way it shows late that the delay varies
            if ( m_growthRounds >= 3 || lossy || isQueued )
                SetState( now, STATE_DRAIN );
            break;
        }
        case STATE_DRAIN:
        case STATE_YIELD:
        {
            if ( sample.m_bytesInFlight <= GetPathBytes() || m_stateRounds >= 3 )
            {
                if ( STATE_DRAIN == m_state )
                    SetState( now, STATE_MEASURE );     // whether what ended the start was a queue
                else
                    Cruise( now );
            }
            break;
        }
        case STATE_CRUISE:
        {
            if ( m_stateRounds < m_cruiseRounds )
                break;
            UInt32 allowedUs = m_allowedQueueUs > LeastSwingUs ? m_allowedQueueUs : LeastSwingUs;
            if ( 0 != m_startsLeft && !m_isCompeting && DRN_UNLIMITED == m_window && !m_isQueueShared && GetVariation() > allowedUs )
                RepeatStart( now );         // few packets show the variation late
            else
            {
                m_growthRate = m_bandwidth;
                m_growthRounds = 0;
                m_spanPackets = 0;
                m_spanLost = 0;
                SetState( now, STATE_PROBE );
            }
            break;
        }
        case STATE_PROBE:
        {
            if ( m_spanPackets >= MinLossPackets / 2 && IsLossExcessive( m_spanPackets, m_spanLost, LossTolerated ) )
                SetState( now, STATE_YIELD );
            else
            if ( queueUs > m_allowedQueueUs + GetVariation() && m_stateRounds > 0 )
                SetState( now, STATE_YIELD );
            break;
        }
        case STATE_MEASURE:
        {
            if ( now >= m_stateTime + MeasureUs && m_stateRounds > 1 && ( m_measuredDelayCount >= LeastMeasuredDelays || m_stateRounds > MostMeasureRounds ) )
            {
                m_measureTime = now;
                m_spanPackets = 0;
                m_spanLost = 0;
                EndMeasure( now );
                UInt32 delayUs = m_baseDelayUs + GetRecentQueue();
                if ( IsTrialDue( now, delayUs ) )
                    BeginTrial( now, delayUs );
                else
                    Cruise( now );
            }
            break;
        }
    }
    if ( STATE_CRUISE == m_state && !m_isCompeting &&
         ( now >= m_baseDelayTime + MeasureIntervalUs || now >= m_measureTime + MaxMeasureIntervalUs || ( now >= m_measureTime + LostMeasureIntervalUs && IsRateLost( now ) ) ) )
        SetState( now, STATE_MEASURE );
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::UpdateLimits( void )
{GUCEF_TRACE;

    UInt64 initial = (UInt64) m_initialPackets * m_packetSize;
    UInt64 rttUs = GetRoundTrip();
    UInt64 bandwidth = m_bandwidth;
    UInt64 pathBytes = GetPathBytes();
    UInt64 queueBytes = bandwidth * m_allowedQueueUs / 1000000;
    if ( DRN_UNLIMITED != m_window && !m_isCompeting )
    {
        // packets are lost in a queue of this length
        UInt32 shorterUs = m_windowQueueUs / 2 > LeastAllowanceUs ? m_windowQueueUs / 2 : LeastAllowanceUs;
        if ( 0 != bandwidth )
        {
            // what one acknowledgement reports waits for it, not in the queue
            UInt64 reportUs = m_bytesPerSample * 1000000 / bandwidth + 1000;
            if ( shorterUs < reportUs )
                shorterUs = reportUs < m_allowedQueueUs ? (UInt32) reportUs : m_allowedQueueUs;
        }
        if ( shorterUs < m_allowedQueueUs )
            queueBytes = bandwidth * shorterUs / 1000000;
    }
    UInt64 rate = bandwidth;
    queueBytes += bandwidth * GetVariation() / 1000000;
    UInt64 flight = pathBytes + queueBytes;
    switch ( m_state )
    {
        case STATE_START:
        {
            UInt64 initialRate = initial * 1000000 / rttUs;
            rate = Percent( rate > initialRate ? rate : initialRate, StartGain );
            flight = Percent( pathBytes, StartFlightGain ) + queueBytes;
            flight = flight > initial ? flight : initial;
            if ( m_isPathDead )
            {
                flight = 2 * GetFloor();
                rate = flight * 1000000 / rttUs;
            }
            break;
        }
        case STATE_DRAIN:
        {
            flight = pathBytes;         // a queue on top of it empties by itself
            break;
        }
        case STATE_CRUISE:
        {
            break;
        }
        case STATE_PROBE:
        {
            UInt32 gain = m_growthRounds > 1 ? FastProbeGain : ( m_allowedQueueUs < GentleQueueUs && 0 == m_growthRounds ? GentleProbeGain : ProbeGain );
            rate = Percent( rate, gain );
            // packets that wait on the way for other reasons count as on their way too, else the probe fills only what they take
            UInt64 variedBytes = GetVariation() > OwnVariationUs ? bandwidth * ( GetVariation() + OwnVariationUs ) / 1000000 : 0;
            UInt64 probeFlight = Percent( pathBytes + variedBytes, gain );
            flight = probeFlight > flight ? probeFlight : flight;
            break;
        }
        case STATE_YIELD:
        {
            rate = Percent( rate, YieldGain );
            break;
        }
        case STATE_MEASURE:
        {
            flight = Percent( pathBytes, MeasureGain );
            rate = Percent( rate, MeasureGain );     // so that what leaves together makes no queue either
            break;
        }
    }
    // what the path loses at any rate is sent on top, so that the bandwidth is what arrives
    rate += rate / LossUnit * ( m_lossShare < MaxLossMadeUp ? m_lossShare : MaxLossMadeUp );
    if ( !m_isCompeting && m_window < flight )
        flight = m_window;
    bool isWindowUsed = DRN_UNLIMITED != m_window && IsQueueShort() && STATE_START != m_state && STATE_DRAIN != m_state;
    if ( ( m_isCompeting || isWindowUsed ) && STATE_MEASURE != m_state )
    {
        // in a short queue those that react to loss only would leave nothing to a sender that yields: a part of what the window allows more is used
        flight = m_isCompeting ? m_window : flight + ( m_window - flight ) / ShortQueuePart;
        UInt64 windowRate = Percent( flight * 1000000 / ( rttUs + GetRecentQueue() ), 120 );
        rate = windowRate > rate ? windowRate : rate;
    }
    UInt64 leastRate = GetFloor() * 1000000 / ( rttUs + GetRecentQueue() );
    rate = rate > leastRate ? rate : leastRate;
    m_sendRate = rate < m_maxBytesPerSecond ? rate : m_maxBytesPerSecond;
    m_roundSendRate = m_sendRate > m_roundSendRate ? m_sendRate : m_roundSendRate;
    m_maxBytesInFlight = flight > GetFloor() ? flight : GetFloor();
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::OnPersistentLoss( UInt64 now )
{GUCEF_TRACE;

    // a second one in a row knows less than the first
    if ( 0 == m_undoBandwidth || now >= m_undoTime + UndoUs )
    {
        m_undoBandwidth = m_isBandwidthMeasured ? m_bandwidth : 0;
        m_undoTime = now;
        m_undoSent = 0;
        m_undoAcked = 0;
    }
    UInt64 highestRate = m_highestRate;
    Restart( now, 0, m_baseDelayUs );
    m_highestRate = highestRate;            // the path may have become longer meanwhile
    m_isPathDead = true;
    UpdateLimits();
}

/*-------------------------------------------------------------------------*/

/** Packets from before it arrived: the path only paused */
void
CDRNModelController::UndoPersistentLoss( UInt64 now )
{GUCEF_TRACE;

    if ( now < m_undoTime + UndoUs && m_undoBandwidth > m_bandwidth )
    {
        SetBandwidth( m_undoBandwidth );
        m_rateIndex = ( m_rateIndex + 1 ) % RateRounds;     // the end of the round that runs writes its own rate
        m_isBandwidthMeasured = true;
        Cruise( now );
    }
    m_undoBandwidth = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::OnNotLost( UInt64 now, UInt64 packets )
{GUCEF_TRACE;

    if ( 0 == packets )
        return;
    m_isPathDead = false;
    m_spanLost -= packets < m_spanLost ? packets : m_spanLost;
    if ( 0 != m_undoBandwidth )
        UndoPersistentLoss( now );
    if ( 0 != m_undoLost )
    {
        m_undoLost -= packets < m_undoLost ? packets : m_undoLost;
        if ( 0 == m_undoLost && now < m_windowTime + UndoUs && m_window < m_undoWindow )
        {
            UInt64 before = m_window;
            m_window = m_undoWindow;
            LimitWindow( before );
            m_windowMax = m_undoWindowMax;
        }
    }
    UpdateLimits();
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::OnPathChanged( UInt64 now )
{GUCEF_TRACE;

    m_lossShare = 0;
    m_undoBandwidth = 0;
    m_pathTime = now;
    Restart( now, 0, 0 );
}

/*-------------------------------------------------------------------------*/

void
CDRNModelController::OnTransportQueue( UInt64 /* now */, UInt32 /* queuedBytes */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CDRNModelController::GetSendRate( void ) const
{GUCEF_TRACE;

    return m_sendRate;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNModelController::GetMaxBytesInFlight( void ) const
{GUCEF_TRACE;

    return m_maxBytesInFlight;
}

/*-------------------------------------------------------------------------*/

/** A few packets that leave together make a round that looks filled, and arrive at a rate that the path does not have */
bool
CDRNModelController::IsPathMeasured( void ) const
{GUCEF_TRACE;

    return STATE_START != m_state && m_filledRounds >= RateRounds && 0 != m_bandwidth;
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNModelController::GetBandwidth( void ) const
{GUCEF_TRACE;

    return m_bandwidth;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNModelController::GetBaseDelay( void ) const
{GUCEF_TRACE;

    // one that is tried does not count before it is found true
    return 0 != m_trialDelayUs && m_trialDelayUs < m_baseDelayUs ? m_trialDelayUs : m_baseDelayUs;
}

/*-------------------------------------------------------------------------*/

const char*
CDRNModelController::GetStateName( void ) const
{GUCEF_TRACE;

    if ( m_isCompeting )
        return "compete";
    switch ( m_state )
    {
        case STATE_START: return "start";
        case STATE_DRAIN: return "drain";
        case STATE_CRUISE: return "cruise";
        case STATE_PROBE: return "probe";
        case STATE_YIELD: return "yield";
        case STATE_MEASURE: return "measure";
    }
    return "";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
