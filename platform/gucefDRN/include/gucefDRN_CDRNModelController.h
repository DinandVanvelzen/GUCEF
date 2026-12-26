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

#ifndef GUCEF_DRN_CDRNMODELCONTROLLER_H
#define GUCEF_DRN_CDRNMODELCONTROLLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H
#include "gucefDRN_CIDRNCongestionController.h"
#define GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H
#endif /* GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Follows a model of the path, for datagram channels: its bandwidth, the highest delivery rate of the last rounds, and its
 *  base delay, the shortest round trip of the last seconds. A round is the time in which everything on its way is
 *  acknowledged. The model gives the send rate, and a limit of what is on its way: what the path holds plus the allowed
 *  queue.
 *
 *  - start: more than doubles the rate every round, until the rate grows no further, a queue forms or packets are lost
 *  - drain: no more on its way than the path holds, until the queue made at the start is gone
 *  - cruise: at the bandwidth of the path; every few rounds
 *  - probe: a round or more above it, to find out whether the path gives more, and
 *  - yield: below it, until the queue made by that is gone
 *  - measure: with half of what the path holds on its way: after the start, when no short round trip was seen for some
 *    seconds, and before it competes
 *
 *  A sender that has little to send tells nothing about the bandwidth unless it is higher than what is known, so a low
 *  rate of the application never lowers the estimate. Loss counts as congestion only as far as it exceeds what the path
 *  loses at any rate. A queue that stays although this side keeps to its limit is made by others that react to loss only:
 *  as long as it is there, a window that grows and falls as theirs do keeps a fair part of the path.
 *  Before it does so it makes room and looks again, because several senders with this controller can make such a queue too.
 *  The same window is used in part where all of the queue is much shorter than what is allowed.
 *
 *  Delays that vary on the way are told from a queue by how they change: a queue grows or shrinks over many packets, while the
 *  delay of a path that varies goes up and down from one acknowledgement to the next. What packets wait on such a path without
 *  a queue of its own is allowed on top. A delay that keeps one value for some round trips and then another looks like a
 *  queue: with changes every 50 to 200 ms and little queue allowed only a small part of the path is used.
 *
 *  A path that became longer looks like a queue of others too. When a queue stays although room was made, the start is run as
 *  if the longer delay were the base delay: that one is kept only when the rate grows several times without a queue. Such a
 *  start makes a queue for others, hence it needs a rate that is a small part of what it was, a delay that was never short for
 *  some time, and a wait that doubles from one to the next as long as the delay stays.
 *
 *  CDRNLinkPlan::fixedBytesPerSecond is an upper limit of the rate. Times are those of the calls, whole numbers are used
 *  throughout.
 */
class GUCEF_DRN_EXPORT_CPP CDRNModelController : public CIDRNCongestionController
{
    public:

    static const CORE::CString ControllerName;     /**< "model" */

    CDRNModelController( void );

    virtual ~CDRNModelController();

    virtual const CORE::CString& GetControllerName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void Start( UInt64 now, const CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ApplyPlan( const CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetAllowedQueue( UInt32 allowedQueueUs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetQueueShared( bool isShared ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetPacketSize( UInt32 maxPacketSize ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPacketSent( UInt64 now, UInt32 size, UInt64 bytesInFlight, bool senderIsIdle ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnAcknowledged( const CDRNDeliverySample& sample ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPersistentLoss( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPathChanged( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnTransportQueue( UInt64 now, UInt32 queuedBytes ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetSendRate( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetMaxBytesInFlight( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetBandwidth( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsPathMeasured( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetBaseDelay( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const char* GetStateName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Packets that were reported as lost arrived after all: what was concluded from their loss is taken back */
    void OnNotLost( UInt64 now, UInt64 packets );

    private:

    enum TState
    {
        STATE_START,
        STATE_DRAIN,
        STATE_CRUISE,
        STATE_PROBE,
        STATE_YIELD,
        STATE_MEASURE
    };

    static const UInt32 RateRounds = 10;
    static const UInt32 DelaySpans = 5;
    static const UInt32 RecentDelays = 4;

    void Restart( UInt64 now, UInt64 bytesPerSecond, UInt32 baseDelayUs );
    void SetState( UInt64 now, TState state );
    void Cruise( UInt64 now );
    void UpdateBandwidth( void );
    void SetBandwidth( UInt64 bytesPerSecond );
    void MeasureDelay( UInt64 now, UInt32 rttUs );
    UInt32 GetRecentQueue( void ) const;
    UInt64 GetRoundTrip( void ) const;
    UInt64 GetPathBytes( void ) const;
    UInt64 GetFloor( void ) const;
    UInt32 GetTooLongQueue( void ) const;
    UInt32 GetVariation( void ) const;
    UInt32 GetSwing( UInt64 risesUs, UInt64 fallsUs ) const;
    UInt32 GetBurstSwing( void ) const;
    void UpdateSwing( void );
    void CheckOverload( const CDRNDeliverySample& sample );
    bool IsLossExcessive( UInt64 packets, UInt64 lost, UInt32 tolerated ) const;
    void EndRound( const CDRNDeliverySample& sample );
    void EndLossSpan( bool isQueueFull );
    bool IsQueueShort( void ) const;
    void ReduceWindow( UInt64 now, UInt64 bytesInFlight, UInt32 queueUs );
    void LimitWindow( UInt64 leastBytes );
    void EnlargeWindow( UInt64 bytes );
    void GrowWindow( UInt64 now, UInt64 bytesAcked );
    void Compete( UInt64 now, UInt32 queueUs, bool isTrial );
    void EndCompetition( UInt64 now );
    void UndoPersistentLoss( UInt64 now );
    void EndMeasure( UInt64 now );
    void SetBaseDelay( UInt64 now, UInt32 delayUs );
    UInt32 GetLeastTrialDelay( UInt32 baseDelayUs ) const;
    void MeasureSustainedRate( UInt64 now );
    bool IsRateLost( UInt64 now ) const;
    bool IsTrialDue( UInt64 now, UInt32 delayUs ) const;
    void BeginTrial( UInt64 now, UInt32 delayUs );
    void EndTrial( UInt64 now, bool isLonger );
    void RepeatStart( UInt64 now );
    void BeginStart( UInt64 now );
    void Advance( const CDRNDeliverySample& sample );
    void UpdateLimits( void );

    UInt64 m_maxBytesPerSecond;         /**< of the plan */
    UInt32 m_allowedQueueUs;
    bool m_isQueueShared;               /**< another connection bears the queue that is made here */
    UInt32 m_initialPackets;
    UInt32 m_packetSize;

    TState m_state;
    UInt64 m_stateTime;                 /**< when it began */
    UInt32 m_stateRounds;               /**< rounds that ended in it */
    UInt64 m_delivered;                 /**< all bytes acknowledged, as the samples count them */
    UInt64 m_stateDelivered;            /**< that when the state began */
    UInt32 m_cruiseRounds;              /**< how many this time */
    UInt32 m_random;
    UInt64 m_sendRate;                  /**< the results */
    UInt64 m_maxBytesInFlight;

    UInt64 m_rates[ RateRounds ];       /**< the highest delivery rate per round, in a ring */
    UInt32 m_rateIndex;
    UInt64 m_bandwidth;                 /**< the highest of them */
    bool m_isBandwidthMeasured;         /**< false: known from before or from a sender with little to send */
    UInt32 m_filledRounds;              /**< one after the other, up to the newest one: at most RateRounds */

    UInt32 m_delays[ DelaySpans ];      /**< the shortest round trip per span of time, in a ring, 0 = none */
    UInt32 m_delayIndex;
    UInt64 m_delaySpanStart;
    UInt32 m_endsWaitUs;                /**< what the ends need longer than usual to answer, see CDRNDeliverySample */
    UInt32 m_baseDelayUs;
    UInt64 m_baseDelayTime;             /**< when a round trip was about as short as that */
    UInt32 m_confirmedDelayUs;          /**< the base delay before it grew without measurements that agree */
    UInt32 m_trialDelayUs;              /**< the base delay from before a longer one is tried, 0 = none is */
    UInt32 m_trialConfirmedUs;          /**< m_confirmedDelayUs then */
    UInt64 m_trialBandwidth;            /**< the bandwidth then */
    UInt32 m_trialMeanUs;               /**< what the packets took just before it */
    UInt64 m_nextTrialTime;             /**< not before */
    UInt64 m_trialWaitUs;               /**< until the one after it */
    UInt64 m_shortDelayTime;            /**< of the last round trip that a longer path would not give */
    bool m_isBaseDelaySeen;             /**< there was one, or a trial, since the base delay was given */
    UInt64 m_sustainedStart;            /**< of the measurement of the rate over a longer time */
    UInt64 m_sustainedBytes;
    UInt64 m_sustainedRate;             /**< what was delivered over the last such time, in bytes per second */
    UInt64 m_highestRate;               /**< the highest of those, falls slowly */
    bool m_isTrialQueueMeasured;        /**< m_isQueueMeasured then */
    UInt64 m_measureTime;               /**< when STATE_MEASURE ended last */
    UInt32 m_measuredDelayUs;           /**< by the last measurement */
    UInt32 m_measuresAlike;             /**< how many before it gave the same */
    UInt32 m_recentDelays[ RecentDelays ];
    UInt32 m_recentDelayIndex;

    UInt64 m_roundEnd;                  /**< the round ends when a packet sent after so much was delivered is acknowledged */
    UInt64 m_roundStart;
    UInt64 m_roundDelivered;
    UInt64 m_roundSent;
    UInt64 m_roundRate;
    UInt64 m_roundFlight;               /**< the most that was on its way */
    UInt32 m_roundDelayUs;              /**< the shortest */
    UInt64 m_roundDelays;               /**< their sum */
    UInt32 m_roundDelayCount;
    UInt32 m_variationUs;               /**< how much the delay varies without a queue */
    UInt32 m_lastDelayUs;               /**< the round trip before, 0 = none */
    UInt64 m_roundRisesUs;              /**< by how much round trips were longer than the one before, their sum */
    UInt64 m_roundFallsUs;              /**< same, shorter */
    UInt32 m_risesUs;                   /**< averages of the last rounds */
    UInt32 m_fallsUs;
    UInt32 m_swingUs;                   /**< how much the path makes the delay go up and down in a round */
    UInt32 m_averageDelayUs;            /**< of all round trips of the last rounds */
    UInt32 m_unqueuedDelayUs;           /**< average round trip without a queue of its own, 0 = not known */
    UInt64 m_measuredDelays;            /**< sum of the round trips while measuring */
    UInt32 m_measuredDelayCount;
    UInt32 m_startsLeft;                /**< how often the start may still be repeated */
    UInt64 m_bytesPerSample;            /**< how much one acknowledgement reports, on average */
    UInt32 m_roundLongestUs;
    UInt32 m_previousLongestUs;         /**< of the round before */
    UInt32 m_previousQueueUs;           /**< what every packet of the round before waited */
    UInt32 m_deepestQueueUs;            /**< seen in the last rounds: about what the queue of the path holds */
    bool m_roundFilled;                 /**< the sender had enough to send */
    UInt64 m_roundSendRate;             /**< the highest rate it was allowed to send at */
    UInt64 m_previousSendRate;          /**< of the round before */
    UInt64 m_checkStart;                /**< of the span over which it is judged whether the path gives less */
    UInt64 m_checkDelivered;
    UInt64 m_checkRate;                 /**< of the span before when it gave less, else 0 */

    UInt64 m_growthRate;                /**< the bandwidth that has to be exceeded for the path to count as not filled */
    UInt32 m_growthRounds;              /**< rounds without, or in a probe with, growth */

    UInt64 m_spanPackets;               /**< since loss was judged last */
    UInt64 m_spanLost;
    UInt32 m_lossShare;                 /**< what the path loses at any rate, in 1/65536 */
    UInt32 m_queuedLossShare;           /**< what it loses when the queue is about as long as it gets */

    UInt32 m_queuedRounds;              /**< in succession, with a queue above what is allowed */
    bool m_isCompeting;
    bool m_isQueueMeasured;             /**< the queue that is too long stayed when this side left room */
    UInt32 m_competeRounds;             /**< since that began */
    UInt64 m_window;                    /**< limit of the bytes on their way after packets were lost in a queue, DRN_UNLIMITED = none */
    UInt64 m_windowMax;                 /**< when it fell last */
    UInt64 m_windowTime;
    UInt32 m_windowQueueUs;             /**< how long the queue was then */
    bool m_isPathDead;                  /**< nothing was acknowledged since the last persistent loss */
    UInt64 m_pathTime;                  /**< when the path changed, until something that left after it arrived */
    UInt64 m_undoBandwidth;             /**< before the last persistent loss, 0 = none */
    UInt64 m_undoTime;
    UInt64 m_undoSent;                  /**< bytes, since then */
    UInt64 m_undoAcked;
    UInt64 m_undoWindow;                /**< before it fell last */
    UInt64 m_undoWindowMax;
    UInt64 m_undoLost;                  /**< packets whose loss made it fall, and that did not arrive since */
    UInt64 m_unqueuedFlight;            /**< what was on its way when the queue became too long */
    UInt64 m_competeWindow;             /**< at the end of the last competition, 0 = there was none */
    UInt64 m_competeTime;               /**< when the first of a series began, or the last ended */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNMODELCONTROLLER_H ? */
