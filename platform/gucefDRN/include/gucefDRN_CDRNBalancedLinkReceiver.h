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

#ifndef GUCEF_DRN_CDRNBALANCEDLINKRECEIVER_H
#define GUCEF_DRN_CDRNBALANCEDLINKRECEIVER_H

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

#ifndef GUCEF_DRN_CIDRNLINKRECEIVER_H
#include "gucefDRN_CIDRNLinkReceiver.h"
#define GUCEF_DRN_CIDRNLINKRECEIVER_H
#endif /* GUCEF_DRN_CIDRNLINKRECEIVER_H ? */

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
 *  The receiving half of a link of the machinery "balanced": duplicates, the order of the lanes, and on channels whose
 *  transport is not reliable the acknowledgements. Messages go to the sink at once.
 *
 *  An acknowledgement goes out with a packet of its own when one is owed for the delay of the plan or for its number of
 *  packets, and when packets of the peer are missing, so that it learns of the loss at once (at most once per
 *  CDRNLinkReliability::GapAckInterval).
 *
 *  With a peer that has DRN_FEATURE_ACK_RANGES
 *
 *      - every message but ECHO and the ranges themselves asks for an acknowledgement, not only the reliable ones;
 *      - an acknowledgement waits until it is due, the peer knows how long that can take (TakeAckWait()). While a reliable
 *        message is missing it is due sooner, and at once when that message came;
 *      - packets that only acknowledge go less often while they, or others, make a queue on the way to the peer;
 *      - DRN_LINK_ACK_RANGES goes along when packets arrived that the header does not reach: with every acknowledgement that
 *        is due, and with a packet that leaves anyway once 16 packets came since the last one. The ranges reach back to what
 *        the peer is known to have been told, which it is when it acknowledges a packet that told it, and at most over the
 *        window of the receiver. The newest CDRNAckRanges::MaxRanges go; what is beyond them the peer may send again.
 */
class GUCEF_DRN_EXPORT_CPP CDRNBalancedLinkReceiver : public CIDRNLinkReceiver
{
    public:

    CDRNBalancedLinkReceiver( void );

    virtual ~CDRNBalancedLinkReceiver();

    virtual void Reset( UInt64 now, const CDRNLinkPlan& plan, CIDRNLinkSender& sender ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ApplyPlan( const CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetPreAuthRestricted( bool restricted ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetReceiveLimits( UInt32 maxMessageSize, UInt32 maxFragmentGroups, UInt32 maxFragmentBytes ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDRNLinkReliability::TPacketResult ProcessPacket( UInt64 now                    ,
                                                              const UInt8* packet           ,
                                                              UInt32 packetSize             ,
                                                              UInt8 packetKind              ,
                                                              CIDRNLinkMessageSink& sink    ,
                                                              CDRNPacketHeader& header      ,
                                                              UInt32& lostBefore            ,
                                                              UInt32& refusedMessages       ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDRNLinkReliability::TLimitViolation GetLimitViolation( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void EndPass( UInt64 now, CIDRNLinkMessageSink& sink ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsAckOwed( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsAckDue( UInt64 now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsAckDueWithinPass( UInt64 now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetNextAckTime( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void FillHeader( UInt64 now, CDRNPacketHeader& header ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetAckRangesSize( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteAckRanges( UInt64 now, CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnAckSent( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetAckConditions( bool isUrgent, UInt64 bytesPerSecond ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool TakeAckWait( UInt64 now, UInt32& waitUs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetPeerAckWait( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void AwaitProtected( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ForgetUnprotected( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetOpenFragmentGroups( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetOpenFragmentBytes( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void AddStats( CDRNLinkStats& stats ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    class CHeldMessage
    {
        public:
        bool used;
        UInt32 laneSequence;
        UInt8 msgClass;
        UInt32 opcode;
        UInt8 packetKind;
        CORE::CDynamicBuffer payload;

        CHeldMessage( void );
    };

    class CFragmentAssembly
    {
        public:
        UInt8 msgClass;
        UInt32 opcode;
        UInt8 lane;
        UInt32 totalSize;
        UInt32 count;
        UInt32 partSize;            /**< of every fragment but the last one, which has the rest */
        UInt32 heldBytes;           /**< what the group counts for in m_fragmentBytes */
        UInt8 packetKind;           /**< the weakest of the fragments so far */
        UInt32 received;
        GUCEF::vector< UInt8 > got;
        CORE::CDynamicBuffer data;

        CFragmentAssembly( void );
    };

    /** What a FRAGMENT message says */
    class CFragment
    {
        public:
        UInt32 group;
        UInt32 index;
        UInt32 count;
        UInt32 totalSize;           /**< of the message */
        UInt32 offset;
        UInt8 msgClass;
        UInt32 opcode;
        UInt32 partSize;            /**< of every fragment but the last one, which has the rest */
        UInt32 bytes;               /**< of the message in this fragment */
        const UInt8* data;          /**< in the payload of the FRAGMENT message */

        CFragment( void );

        /** @return false when it cannot be read or cannot be a part of a message. The size of the message is not judged */
        bool Read( const CDRNMessageView& message );
    };

    typedef GUCEF::vector< CHeldMessage > THeldVector;
    typedef GUCEF::map< UInt32, CFragmentAssembly* > TFragmentMap;

    CDRNLinkReliability::TPacketResult ProcessPlainPacket( const UInt8* data, UInt32 size, CIDRNLinkMessageSink& sink, UInt32& refused );
    CDRNLinkReliability::TPacketResult CheckBeforeTaking( const CDRNWireReader& packetReader, UInt8 packetKind, bool& hasRanges, bool& isOperational );
    bool IsAckGenuine( const CDRNPacketHeader& header, bool isOperational );
    void ForgetReceived( UInt64 now );
    bool IsAckRanges( const CDRNMessageView& message, UInt8 packetKind ) const;
    UInt32 GetUntoldSpan( void ) const;
    void NoteTold( const CDRNPacketHeader& header, const CDRNAckRanges* ranges );
    UInt32 GetAckDelay( void ) const;
    bool IsEnoughOwed( void ) const;
    bool IsAnythingMissing( void ) const;
    void MeasureWayBack( UInt64 now, const CDRNPacketHeader& header );
    bool Deliver( const CDRNMessageView& message, CIDRNLinkMessageSink& sink );
    bool DeliverLaneOrdered( const CDRNMessageView& message, CIDRNLinkMessageSink& sink );
    bool DeliverLaneUnordered( const CDRNMessageView& message, CIDRNLinkMessageSink& sink );
    bool HandleFragment( const CDRNMessageView& message, CIDRNLinkMessageSink& sink );
    bool RefuseForLimit( CDRNLinkReliability::TLimitViolation violation );
    void ClearFragments( void );
    void ResizeHeldRing( UInt32 newSize );

    CIDRNLinkSender* m_sender;                  /**< not owned */
    bool m_transportIsReliable;
    UInt32 m_ackDelayUs;
    UInt32 m_ackEveryPackets;                   /**< 0 = no such limit */

    CDRNSequenceWindow m_receiveWindow;
    CDRNSequenceWindow m_plainReceiveWindow;    /**< PLAIN packets, duplicates only */
    UInt64 m_highestReceivedSendTime;           /**< link clock of the peer */
    UInt64 m_highestReceivedLocalTime;
    bool m_ackOwed;
    UInt64 m_ackOwedSince;
    UInt32 m_packetsSinceAck;                   /**< packets taken while an acknowledgement is owed */
    bool m_gapUnacked;                          /**< packets of the peer are missing and no packet went out since */
    UInt64 m_lastGapAckTime;                    /**< at first the time of Reset(): none goes out in the first interval */
    UInt64 m_lastAckTime;                       /**< when a packet with the acknowledgements left, 0 = none yet */
    bool m_cannotWait;                          /**< the acknowledgement that is owed would be too late with the next pass */

    // acknowledgements of a peer that shares keys with this side
    bool m_isProtectedAwaited;                  /**< packets are handled, but do not count as received */
    bool m_isAckChecked;                        /**< before it was operational others could make it name packets it never got */
    UInt32 m_lastBeforeKeys;                    /**< the last sequence of this side that the peer can acknowledge without being operational */
    bool m_isPeerOperational;                   /**< it showed that it is */
    UInt32 m_peerOperationalFrom;               /**< with the packet of this sequence, the oldest one that did */

    // what the path asks of the acknowledgements
    bool m_isUrgent;
    UInt32 m_ackIntervalUs;                     /**< the least time between two packets that only acknowledge, 0 = none */
    UInt32 m_wayBackIntervalUs;                 /**< the part of it that the queue on the way back asks for */
    UInt64 m_wayBackEchoTime;                   /**< of the last packet that was measured */
    UInt32 m_wayBackSamples;                    /**< since the last change */
    Int64 m_wayBackLeastUs;                     /**< the shortest time of these, by the clocks of both sides */
    Int64 m_wayBackMostUs;                      /**< the longest */
    Int64 m_wayBackBaseUs[ 2 ];                 /**< the shortest times of the period before and of this one */
    UInt64 m_wayBackBaseTime;                   /**< the start of this period, 0 = none yet */

    // ranges: only with a peer that takes them
    bool m_rangesEnabled;
    CDRNAckRanges m_ranges;                     /**< of the packet that is built */
    CDRNAckRanges m_peerRanges;                 /**< of the packet that is taken */
    UInt32 m_toldUpTo;                          /**< the peer knows of every packet up to this sequence that it arrived, or does not need to */
    UInt32 m_tellingSequence;                   /**< a packet of this side on its way that tells everything after m_toldUpTo, 0 = none */
    UInt32 m_tellingUpTo;                       /**< and up to which sequence */
    UInt32 m_packetsSinceRanges;                /**< packets that want an acknowledgement, since ranges went out */
    UInt64 m_lastRangesTime;            /**< when a packet that told everything left last */
    bool m_isAllTold;                           /**< the packet that is built has everything the peer does not know, ranges included */
    UInt32 m_plainReceived;                     /**< PLAIN packets */

    // the longest wait of either side
    UInt64 m_lastPassTime;                      /**< 0 = none yet */
    UInt32 m_passIntervalUs;                    /**< the longest time between two passes of late */
    UInt32 m_lastPassIntervalUs;                /**< the time between the last two */
    UInt32 m_announcedWaitUs;                   /**< 0 = the peer was told nothing */
    UInt64 m_announceTime;
    UInt32 m_peerAckWaitUs;

    bool m_lane2Any;
    UInt32 m_lane2Newest;
    UInt32 m_lane0Expected;
    THeldVector m_held;
    UInt32 m_heldCount;
    UInt32 m_heldRingSize;
    UInt32 m_lane1Base;                         /**< lane 1: the oldest lane sequence not received yet */
    UInt32 m_lane1Ahead;                        /**< lane 1: how many after it were received */
    bool m_wasMissing;                          /**< a reliable message was missing since the last acknowledgement */
    UInt32 m_lane1Received[ DRN_RELIABLE_LANE_WINDOW / 32 ];   /**< lane 1: received lane sequences from m_lane1Base on */
    TFragmentMap m_fragments;
    UInt32 m_fragmentBytes;

    // receive limits
    bool m_preAuthRestricted;
    UInt32 m_maxMessageSize;
    UInt32 m_maxFragmentGroups;
    UInt32 m_maxFragmentBytes;
    CDRNLinkReliability::TLimitViolation m_limitViolation;
    CDRNLinkReliability::TPacketResult m_refusal;   /**< what became of the packet when a message of it ends it, PACKET_ACCEPTED = nothing is wrong */

    CDRNLinkStats m_stats;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNBALANCEDLINKRECEIVER_H ? */
