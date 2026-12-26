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

#ifndef GUCEF_DRN_CDRNUNPACEDLINKSENDER_H
#define GUCEF_DRN_CDRNUNPACEDLINKSENDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CIDRNLINKSENDER_H
#include "gucefDRN_CIDRNLinkSender.h"
#define GUCEF_DRN_CIDRNLINKSENDER_H
#endif /* GUCEF_DRN_CIDRNLINKSENDER_H ? */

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
 *  The sending half of a link of every machinery whose plan names the controller "none". Messages are queued, BuildPacket() turns the queue into packets
 *  that leave at once: within the size of a datagram on datagram channels, one per run of equal packet kind on stream
 *  channels. On channels whose transport is not reliable the messages of the reliable lanes are kept until they are
 *  acknowledged, split where they are too large for a datagram, and sent again
 *
 *      - when a later packet is acknowledged and theirs is not after the round trip time, or
 *      - after twice the round trip time without an acknowledgement, at least the minimum of the plan.
 *
 *  Nothing limits the rate: it does not have the congestion controller of the plan, does not share a budget, and takes no
 *  account of the send classes. GetSendAllowance() is always a whole packet. Nor does it look at the limits that the peer
 *  keeps to: one that joins only a few messages at a time (CDRNSecurityPolicy::maxFragmentGroups) closes the link when more
 *  large ones are queued at once.
 */
class GUCEF_DRN_EXPORT_CPP CDRNUnpacedLinkSender : public CIDRNLinkSender
{
    public:

    CDRNUnpacedLinkSender( void );

    virtual ~CDRNUnpacedLinkSender();

    virtual bool Reset( UInt64 now, UInt64 linkEpoch, const CDRNLinkPlan& plan, CIDRNLinkReceiver& receiver, const CIDRNLatencyMeter& meter ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ApplyPlan( const CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetOperational( bool isOperational ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetPathBudget( CDRNPathBudget* budget, UInt32 connection ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetMaxSendRate( UInt64 maxBytesPerSecond ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnTransportQueue( UInt64 now, UInt32 queuedBytes ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool QueueMessage( const CDRNOutgoingMessage& message ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetMaxPayload( UInt8 lane ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetMaxUnfragmentedPayload( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void Commit( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool HasQueuedOutput( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetQueuedBytes( UInt32 sendClass ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetKeptBytes( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetSendAllowance( UInt64 now, UInt32 sendClass ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Tick( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool BuildPacket( UInt64 now, bool force, const UInt8*& packet, UInt32& packetSize, UInt8& packetKind ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnAcknowledged( UInt64 now, const CDRNPacketHeader& header, const CDRNAckRanges* ranges ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPathChanged( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetMaxPacketSize( UInt32 maxPacketSize ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetNextTime( UInt64 now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetNextSequence( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetLastSequence( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool WasSentAt( UInt32 sequence, UInt64 sendTime ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetUnackedCount( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetBytesInFlight( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetSendRate( UInt64 now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetSmoothedRtt( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void AddStats( CDRNLinkStats& stats ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The most bytes a queue of encoded messages holds */
    static const UInt32 MaxQueueSize = 0x7FFFFFFF;

    /** Whether a message can be added to a queue of encoded messages of this size */
    static bool FitsInQueue( UInt32 queueSize, UInt64 payloadSize );

    private:

    class CPendingMessage
    {
        public:
        UInt32 id;
        bool inUse;
        bool acked;
        bool needsSend;
        UInt64 lastSendTime;
        UInt32 sendCount;
        UInt8 packetKind;
        UInt8 lane;
        UInt32 laneSequence;
        CORE::CDynamicBuffer encoded;

        CPendingMessage( void );
    };

    class CSentPacket
    {
        public:
        UInt32 sequence;
        bool valid;
        bool acked;
        bool lossHandled;
        UInt64 sendTime;
        GUCEF::vector< UInt32 > pendingIds;

        CSentPacket( void );
    };

    /** Encoded unreliable messages of one packet kind, datagram channels */
    class CUnreliableQueue
    {
        public:
        CORE::CDynamicBuffer queue;
        GUCEF::vector< UInt32 > sizes;
        UInt32 readIndex;
        UInt32 readOffset;
        CUnreliableQueue( void );
        bool HasMessages( void ) const;
        void Clear( void );
    };

    /** The end of a run of messages of one kind in the stream queue */
    class CStreamRun
    {
        public:
        UInt32 end;
        UInt8 packetKind;
    };

    typedef GUCEF::vector< CPendingMessage > TPendingVector;
    typedef GUCEF::vector< CSentPacket > TSentVector;

    UInt32 GetBodyBudget( void ) const;
    static void EncodeMessage( CDRNWireWriter& writer, UInt8 lane, UInt8 msgClass, UInt32 opcode, UInt32 laneSequence,
                               const void* part1, UInt32 size1, const void* part2, UInt32 size2 );
    CPendingMessage& AddPending( UInt8 packetKind, UInt8 lane, UInt32 laneSequence );
    UInt32 GetLaneFloor( UInt8 lane );
    void ReleaseWithinLaneWindows( void );
    UInt8 ChooseDatagramKind( void ) const;
    void GrowPending( void );
    bool IsAwaitingAck( const CSentPacket& record ) const;
    void GrowSent( void );
    bool AcceptMessage( const CDRNOutgoingMessage& message );
    void MakePendingRoom( UInt32 count, UInt32 encodedSize );
    void QueueReliableDatagram( const CDRNOutgoingMessage& message, UInt8 packetKind );
    void FinishPacket( CDRNWireWriter& writer, UInt32 bodyStart, UInt64 now, const UInt8*& packet, UInt32& packetSize, UInt8 packetKind );
    UInt64 GetRetransmitTimeout( void ) const;
    UInt64 GetLossDelay( void ) const;
    void AckSentPacket( UInt32 sequence );
    void AckPending( UInt32 id );
    void MarkForResend( UInt32 id );

    CIDRNLinkReceiver* m_receiver;              /**< not owned */
    const CIDRNLatencyMeter* m_meter;           /**< not owned */
    UInt64 m_linkEpoch;
    bool m_transportIsReliable;
    bool m_isOperational;
    UInt32 m_maxPacketSize;
    UInt32 m_minRetransmitTimeoutUs;

    UInt32 m_nextSequence;
    UInt32 m_lastSequence;                      /**< of the last packet that is not PLAIN, 0 = none yet */
    UInt32 m_nextLaneSequence[ 2 ];
    UInt32 m_nextFragmentGroup;
    CORE::CDynamicBuffer m_streamQueue;         /**< stream channels: everything queued, after room for the header */
    UInt32 m_streamQueueEnd;
    UInt32 m_streamBodyStart;                   /**< stream channels: where the part not sent yet starts */
    GUCEF::vector< CStreamRun > m_streamRuns;   /**< stream channels: the runs of equal kind, only while a non AEAD message or more than a packet holds is queued */
    UInt32 m_streamRunsHead;
    CUnreliableQueue m_unreliable[ DRN_PACKETKIND_COUNT ];  /**< datagram channels: encoded unreliable messages per packet kind */
    UInt32 m_needsSendMacCount;                 /**< of m_needsSendCount, the MAC messages */
    UInt32 m_nextPlainSequence;                 /**< sequence of the next PLAIN packet */
    TPendingVector m_pending;                   /**< ring of reliable messages kept until acked, indexed by id */
    UInt32 m_pendingHead;                       /**< id of the oldest message kept */
    UInt32 m_pendingNext;                       /**< id of the next message */
    UInt32 m_releaseNext;                       /**< id of the first message still waiting for its lane window, every one before it may be sent */
    UInt32 m_laneFloorId[ 2 ];                  /**< per reliable lane: no message of the lane before this id is unacknowledged */
    UInt64 m_pendingBytes;                      /**< encoded size of the messages in the ring */
    UInt32 m_needsSendCount;
    UInt32 m_timeoutCount;                      /**< timeouts since a packet was last acknowledged */
    TSentVector m_sent;                         /**< ring of the packets sent, indexed by sequence, grows while its packets are awaited */
    GUCEF::vector< UInt32 > m_packetIds;
    CORE::CDynamicBuffer m_datagram;
    CORE::CDynamicBuffer m_scratch;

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

#endif /* GUCEF_DRN_CDRNUNPACEDLINKSENDER_H ? */
