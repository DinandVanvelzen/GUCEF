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

#ifndef GUCEF_DRN_CDRNLOSSRECOVERY_H
#define GUCEF_DRN_CDRNLOSSRECOVERY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CDRNACKRANGES_H
#include "gucefDRN_CDRNAckRanges.h"
#define GUCEF_DRN_CDRNACKRANGES_H
#endif /* GUCEF_DRN_CDRNACKRANGES_H ? */

#ifndef GUCEF_DRN_CDRNDELIVERYSAMPLE_H
#include "gucefDRN_CDRNDeliverySample.h"
#define GUCEF_DRN_CDRNDELIVERYSAMPLE_H
#endif /* GUCEF_DRN_CDRNDELIVERYSAMPLE_H ? */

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
 *  Knows which packets of a link are on their way, and decides which of them arrived, which are lost and when to probe.
 *  Every transmission has a sequence of its own, so that an acknowledgement always tells which one it belongs to; what a
 *  packet carried is the business of the caller, who keeps it by sequence.
 *
 *  Use: OnPacketSent() for every packet that leaves. OnAcknowledged() for every acknowledgement, followed by
 *  TakeAcknowledged() until it returns false. TakeLost() until it returns false, after an acknowledgement and when
 *  GetNextTime() has come; then TakeProbes() and TakePersistentLoss(). Packets leave after the loop over TakeLost() and
 *  not in it: when IsFull(), each one that leaves pushes out another, which that loop then gives, without end.
 *
 *  A packet is lost when a newer one was acknowledged and
 *      - at least 3 sequences newer were: the tolerance for packets that overtake each other, or
 *      - it left 9/8 of a round trip ago, the longer of the smoothed one and the latest one with the wait at the receiver.
 *  When a packet that was declared lost arrives after all, the tolerance that was too small rises: to at most 16
 *  sequences and 2 round trips. It falls again, a step for every 5 seconds in which none did.
 *
 *  Without any acknowledgement for GetTimeout() nothing is declared lost: probes are due, and that time doubles with
 *  each time they are, as SetProbing() says. What becomes of the packets follows from the acknowledgement of a probe. For
 *  a caller that never calls TakeProbes(), TakeLost() gives the oldest packets instead, as many as there would be probes.
 *
 *  A caller that did not run for a while finds acknowledgements that waited for it. The time it was away does not count
 *  as silence of the path, nor as round trip, and it gets a moment to read before anything is due. It gets that once:
 *  what was due the last time it ran is due, and after a pause the next one counts in full until something is
 *  acknowledged.
 *
 *  Times are microseconds of one monotonic clock. The work per packet does not depend on how many are in flight. Memory
 *  follows the largest number of sequences in flight, at most MaxInFlight; after that nothing allocates. One thread at
 *  a time.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLossRecovery
{
    public:

    /** From the oldest packet in flight to the newest, in sequences: no acknowledgement can say more */
    static const UInt32 MaxInFlight = CDRNAckRanges::MaxSpan;

    /** What OnPacketSent() has to know about a packet, combined with | */
    enum TPacketFlags
    {
        PACKETFLAG_NONE             = 0x00,
        PACKETFLAG_WANTS_ACK        = 0x01,     /**< it carries more than acknowledgements and echoes: it is in flight until acknowledged or lost */
        PACKETFLAG_SENDER_LIMITED   = 0x02,     /**< nothing more waited to be sent, see CDRNDeliverySample::isSenderLimited */
        PACKETFLAG_SIZE_TEST        = 0x04,     /**< it tests a datagram size: its loss says nothing about congestion */
        PACKETFLAG_PROBE            = 0x08      /**< sent for TakeProbes(), it should want an acknowledgement as well */
    };

    CDRNLossRecovery( void );

    ~CDRNLossRecovery();

    /**
     *  Forgets everything
     *  @param firstSequence the sequence of the first packet, never 0
     *  @param maxAckDelayUs how long the peer really waits at most before it acknowledges, the time between two of its
     *                       passes included. When it waits longer than this says, probes leave that nobody needs, and
     *                       without end when the caller sends them although no message is open
     *  @param minTimeoutUs the shortest time without an acknowledgement after which probes are due, at least 10
     *                      milliseconds: a peer that lies about its wait could ask for packets without end
     */
    void Reset( UInt32 firstSequence, UInt32 maxAckDelayUs, UInt32 minTimeoutUs );

    /** Makes room for so many packets under way at once. More take more by themselves */
    void Reserve( UInt32 packets );

    /** The same values, changed while running */
    void SetTimes( UInt32 maxAckDelayUs, UInt32 minTimeoutUs );

    /**
     *  How eagerly to probe, after Reset() and while running. Reset() goes back to 500 milliseconds, false and 0
     *  @param maxProbeIntervalUs the time between probes doubles up to this, or not at all when the timeout is longer: 0
     *         is no doubling. The timeout itself is limited to the longest of this, 200 milliseconds and two of the
     *         latest round trips: a path that stood still for a while does not make it long
     *  @param fromOldestPacket the first probe is due a timeout after the oldest packet in flight left, instead of after
     *         the last acknowledgement: the end of a burst is repeated sooner, for a few more packets
     *  @param steadyProbingUs the time does not double as long as the oldest packet in flight is unanswered for less than
     *         this, 0 = it doubles from the first probes on. Only for a caller that calls TakeProbes()
     */
    void SetProbing( UInt32 maxProbeIntervalUs, bool fromOldestPacket, UInt32 steadyProbingUs );

    /**
     *  A packet leaves. When IsFull() the oldest one in flight is declared lost to make room
     *  @param sequence newer than all before, others are ignored. Sequences can be left out: a peer that acknowledges one
     *                  of them acknowledges what it did not receive
     *  @param size of the whole packet
     *  @param flags TPacketFlags
     */
    void OnPacketSent( UInt64 now, UInt32 sequence, UInt32 size, UInt32 flags );

    /**
     *  An acknowledgement arrived. One that repeats what is known, or that is older than one before, is harmless. So is
     *  one of sequences before the first one: others may have sent those. An empty one is allowed: the sample then has
     *  what was declared lost since the last one.
     *  @param sample what it says about the path, filled always
     *  @param isComplete false: it may leave out packets that arrived, so nothing is lost because of it
     *  @return false when it names a sequence that was never sent: nothing of it is taken, the link has to close with
     *          DRN_LINKREASON_PROTOCOL_ERROR
     */
    bool OnAcknowledged( UInt64 now, const CDRNAckRanges& ranges, CDRNDeliverySample& sample, bool isComplete = true );

    /** The next packet that arrived, once each; also one that was declared lost before: its messages need not go again */
    bool TakeAcknowledged( UInt32& sequence );

    /** The next packet that is lost at this time, once each: what it carried has to go again */
    bool TakeLost( UInt64 now, UInt32& sequence );

    /**
     *  The probes due at this time, once: so many packets have to go at once, whatever the congestion controller says.
     *  They carry the oldest messages not acknowledged, or new ones, and leave with PACKETFLAG_PROBE. When no message is
     *  open none has to be sent
     */
    UInt32 TakeProbes( UInt64 now );

    /** True once each time nothing was acknowledged for three probe timeouts: for CIDRNCongestionController::OnPersistentLoss() */
    bool TakePersistentLoss( UInt64 now );

    /**
     *  Another path from here on: packets stay in flight, the measurements start again and take packets sent from here
     *  on only. Losses of the others are given by TakeLost(), and are not in the samples
     */
    void OnPathChanged( UInt64 now );

    /** When TakeLost(), TakeProbes() or TakePersistentLoss() have something to give at the latest; DRN_TIME_NEVER = nothing is due */
    UInt64 GetNextTime( void ) const;

    /** On the present path: what left on an earlier one takes no room on it */
    UInt64 GetBytesInFlight( void ) const;

    UInt32 GetPacketsInFlight( void ) const;

    /** Nothing was acknowledged for so long that another packet pushes out the oldest: better send only probes */
    bool IsFull( void ) const;

    /** A packet that left before the one with this sequence is neither acknowledged nor lost */
    bool IsAnyInFlightBefore( UInt32 sequence ) const;

    /** Round trip times in microseconds, 0 = nothing measured yet */
    UInt32 GetSmoothedRtt( void ) const;
    UInt32 GetLatestRtt( void ) const;
    UInt32 GetMinRtt( void ) const;
    UInt32 GetRttVariance( void ) const;

    /** How long without an acknowledgement before something is done about it, in microseconds: SetProbing() says when it doubles */
    UInt32 GetTimeout( void ) const;

    /** Counts since Reset(). A packet declared lost that arrived after all is in all three */
    UInt64 GetPacketsAcknowledged( void ) const;
    UInt64 GetPacketsLost( void ) const;
    UInt64 GetPacketsNotLost( void ) const;

    /** How many sequences newer than a packet have to be acknowledged before it is lost: 3 to 16 */
    UInt32 GetReorderTolerance( void ) const;

    private:

    enum TPacketState
    {
        STATE_NEVER_SENT = 0,       /**< the sequence was left out */
        STATE_SENT,                 /**< it wants no acknowledgement */
        STATE_IN_FLIGHT,
        STATE_LOST_BY_ORDER,
        STATE_LOST_BY_TIME,
        STATE_GIVEN_UP,             /**< lost for a caller without probes */
        STATE_ACKNOWLEDGED
    };

    class CSentPacket
    {
        public:
        UInt64 sendTime;
        UInt64 delivered;           /**< of the link when it left */
        UInt64 pathDelivered;       /**< m_pathDelivered when it left */
        UInt64 deliveredTime;       /**< when that value was reached */
        UInt64 firstSentTime;       /**< when the packet left that brought it to that value */
        UInt32 sequence;
        UInt32 size;
        UInt32 older;               /**< once acknowledged: all sequences between this one and that one are too */
        UInt16 path;
        UInt8 flags;
        UInt8 state;                /**< TPacketState */
        bool senderLimited;

        CSentPacket( void );
    };

    typedef GUCEF::vector< CSentPacket > TSentVector;
    typedef GUCEF::vector< UInt32 > TSequenceVector;

    CDRNLossRecovery( const CDRNLossRecovery& src );
    CDRNLossRecovery& operator=( const CDRNLossRecovery& src );

    CSentPacket& GetPlace( UInt32 sequence );
    const CSentPacket& GetPlace( UInt32 sequence ) const;
    void GrowSent( void );
    void SkipSequences( UInt32 sequence );
    void SkipSettled( void );
    UInt32 FindNotAcknowledged( UInt32 sequence );
    bool WereAllSent( const CDRNAckRanges& ranges );
    void LeaveFlight( const CSentPacket& packet );

    void Acknowledge( CSentPacket& packet, UInt32 newestBefore, CDRNDeliverySample& sample );
    void OnNotLost( const CSentPacket& packet, UInt32 newestBefore );
    void MeasureRtt( UInt64 now, const CSentPacket& packet, UInt32 ackDelayUs, CDRNDeliverySample& sample );
    void ResetPath( void );
    void DetectLost( UInt64 now );
    void DeclareOldestLost( TPacketState state );
    void LowerTolerance( UInt64 now );
    bool IsDue( UInt64 now, UInt64 time ) const;
    bool CountsForPath( const CSentPacket& packet ) const;
    void GiveUpOldest( UInt64 now );
    bool IsProbingSteadily( UInt64 now ) const;
    void NoteTime( UInt64 now );
    UInt32 GetBaseTimeout( void ) const;
    UInt64 GetLossDelay( void ) const;
    UInt64 GetLossTime( void ) const;
    UInt64 GetProbeTime( void ) const;
    UInt64 GetPersistentLossTime( void ) const;
    UInt64 GetTimerTime( void ) const;

    TSentVector m_sent;                 /**< by sequence, the size is a power of 2 and at least twice what is in flight */
    UInt32 m_nextSequence;
    UInt32 m_oldest;                    /**< the oldest packet in flight, when there is any */
    UInt32 m_newestAcknowledged;
    UInt32 m_newestSkipped;             /**< the newest sequence that was left out and is remembered, 0 = none */
    TSequenceVector m_acknowledged;     /**< for TakeAcknowledged() */
    UInt32 m_acknowledgedRead;
    TSequenceVector m_lost;             /**< for TakeLost() */
    UInt32 m_lostRead;
    UInt32 m_maxAckDelayUs;
    UInt32 m_minTimeoutUs;
    UInt64 m_bytesInFlight;             /**< on the present path */
    UInt32 m_packetsInFlight;
    UInt32 m_smoothedRttUs;
    UInt32 m_latestRttUs;
    UInt64 m_latestTripUs;              /**< the latest round trip with the wait at the receiver, as far as that may wait */
    UInt32 m_minRttUs;
    UInt32 m_rttVarianceUs;
    UInt64 m_delivered;
    UInt64 m_pathDelivered;             /**< the same without the packets of an earlier path */
    UInt64 m_deliveredTime;
    UInt64 m_firstSentTime;             /**< when the newest packet left that was acknowledged */
    UInt64 m_senderLimitedUntil;        /**< the value of m_delivered beyond which the last pause of the sender does not show, 0 = there was none */
    UInt64 m_bytesLost;                 /**< since the last sample */
    UInt32 m_packetsLost;
    UInt64 m_silentSince;               /**< the first packet sent, or the last acknowledgement, after which nothing was acknowledged */
    UInt64 m_probeBase;                 /**< the time to the next probes starts here */
    UInt64 m_lastProbe;                 /**< the last probes, or the start of the path */
    UInt32 m_maxProbeIntervalUs;
    bool m_probeFromOldest;
    UInt32 m_steadyProbingUs;
    UInt64 m_steadyFrom;                /**< time before this does not count for that: another path, or the caller did not run */
    UInt32 m_probeCount;                /**< how often probes were due since the last acknowledgement */
    bool m_callerProbes;                /**< TakeProbes() is in use */
    UInt64 m_lastCall;
    UInt64 m_resumeTime;                /**< when the caller came back from its last pause, 0 = there was none */
    UInt64 m_notBefore;                 /**< no timer is due before */
    bool m_hadTimeToRead;               /**< after a pause, and nothing was acknowledged since */
    bool m_measuredSinceResume;
    UInt16 m_path;                      /**< counts the paths */
    UInt32 m_reorderTolerance;          /**< in sequences */
    UInt32 m_timeTolerance;             /**< in eighths of a round trip */
    UInt64 m_timeToleranceSince;        /**< the time tolerance rises for packets sent from here on: once per round trip */
    UInt64 m_toleranceTime;             /**< the last change of a tolerance, or packet that arrived after all */
    UInt64 m_totalAcknowledged;
    UInt64 m_totalLost;
    UInt64 m_totalNotLost;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOSSRECOVERY_H ? */
