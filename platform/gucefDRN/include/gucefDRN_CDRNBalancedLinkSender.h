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

#ifndef GUCEF_DRN_CDRNBALANCEDLINKSENDER_H
#define GUCEF_DRN_CDRNBALANCEDLINKSENDER_H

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

#ifndef GUCEF_DRN_CDRNACKRANGES_H
#include "gucefDRN_CDRNAckRanges.h"
#define GUCEF_DRN_CDRNACKRANGES_H
#endif /* GUCEF_DRN_CDRNACKRANGES_H ? */

#ifndef GUCEF_DRN_CDRNLINKPLAN_H
#include "gucefDRN_CDRNLinkPlan.h"
#define GUCEF_DRN_CDRNLINKPLAN_H
#endif /* GUCEF_DRN_CDRNLINKPLAN_H ? */

#ifndef GUCEF_DRN_CDRNLOSSRECOVERY_H
#include "gucefDRN_CDRNLossRecovery.h"
#define GUCEF_DRN_CDRNLOSSRECOVERY_H
#endif /* GUCEF_DRN_CDRNLOSSRECOVERY_H ? */

#ifndef GUCEF_DRN_CDRNPACER_H
#include "gucefDRN_CDRNPacer.h"
#define GUCEF_DRN_CDRNPACER_H
#endif /* GUCEF_DRN_CDRNPACER_H ? */

#ifndef GUCEF_DRN_CDRNPEERALLOWANCE_H
#include "gucefDRN_CDRNPeerAllowance.h"
#define GUCEF_DRN_CDRNPEERALLOWANCE_H
#endif /* GUCEF_DRN_CDRNPEERALLOWANCE_H ? */

#ifndef GUCEF_DRN_CDRNPATHBUDGET_H
#include "gucefDRN_CDRNPathBudget.h"
#define GUCEF_DRN_CDRNPATHBUDGET_H
#endif /* GUCEF_DRN_CDRNPATHBUDGET_H ? */

#ifndef GUCEF_DRN_CDRNSENDSCHEDULER_H
#include "gucefDRN_CDRNSendScheduler.h"
#define GUCEF_DRN_CDRNSENDSCHEDULER_H
#endif /* GUCEF_DRN_CDRNSENDSCHEDULER_H ? */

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
 *  The sending half of a link of the machinery "balanced": loss recovery, a congestion controller, a pacer and send classes.
 *
 *  A message waits in the queue of its send class and gets its place in a packet, its lane sequence and its split into
 *  fragments when the packet leaves. As long as all but the files can leave they go in the order in which they were queued,
 *  control before the others and files last. When more waits CDRNSendScheduler decides between the classes, and within a class
 *  the lanes take turns: neither an unreliable message nor one of the unordered lane waits for a backlog on another lane. On a
 *  lane what was lost goes first. Files always go in the order of the queue, for the end of a transfer comes after its data.
 *  The messages of DRN_LANE_RELIABLE_ORDERED are one queue of all classes, for they arrive in order: it has the class of the
 *  most urgent message in it, but goes before all others only when its next message is one of control.
 *
 *  How much leaves is up to the controller of the plan ("model", or "transport" on a stream), by CDRNPathBudget: its own, or
 *  one that is shared with other connections. Beside that
 *
 *      - probes go when CDRNLossRecovery asks for them, filled with the messages that wait longest for an acknowledgement;
 *      - messages other than files and streams have a least rate (CDRNLinkPlan::leastLatencyBytesPerSecond) that no controller takes
 *        away. It ends while more than a quarter of the packets is lost for 5 seconds, or nothing is acknowledged;
 *      - before the link is operational and while it closes nothing is held back, and messages go in the order of the queue.
 *        While it closes files stay behind.
 *
 *  While files go beside messages of the interactive and state classes the queue on the path is kept at half of what the plan
 *  allows, for those messages wait in it.
 *
 *  An unreliable message that could not leave for MaxUnreliableWaitUs is dropped: newer ones follow it. When more of them come than can
 *  leave for that long they are dropped much sooner, so that those that leave are recent.
 *
 *  A sequence is left out now and then while files are sent, so that a peer that acknowledges what it did not get is found.
 *
 *  A stream channel loses nothing: there messages leave whole, and are forgotten when they do.
 */
class GUCEF_DRN_EXPORT_CPP CDRNBalancedLinkSender : public CIDRNLinkSender
{
    public:

    CDRNBalancedLinkSender( void );
    virtual ~CDRNBalancedLinkSender();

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
    virtual void SetAcksAuthenticated( bool areAuthenticated ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnPacketNotSent( UInt64 now, UInt32 maxPacketSize ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsLastAckWanted( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPathChanged( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetMaxPacketSize( UInt32 maxPacketSize ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetNextTime( UInt64 now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetNextSequence( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetLastSequence( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool WasSentAt( UInt32 sequence, UInt64 sendTime ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The packets it takes to carry the reliable messages that are kept: a message that is split counts for each part */
    virtual UInt32 GetUnackedCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt64 GetBytesInFlight( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetSendRate( UInt64 now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetSmoothedRtt( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetFileAllowance( UInt64 now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetExpiredMessageCount( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void AddStats( CDRNLinkStats& stats ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The most bytes the queue of a stream channel holds */
    static const UInt32 MaxQueueSize = 0x7FFFFFFF;

    /** Whether a message can be added to a queue of this size */
    static bool FitsInQueue( UInt32 queueSize, UInt64 payloadSize );

    /** How long an unreliable message waits for its place at most, on a datagram channel */
    static const UInt32 MaxUnreliableWaitUs = 250000;

    protected:

    /** After how many packets a sequence is left out: not to be foreseen by the peer */
    virtual UInt32 DrawSkipInterval( void );

    private:

    /** The queues: one per send class, and as many for the streams (DRN_MSGCLASS_STREAM) of these classes, which have no part in the least rate */
    static const UInt32 QueueCount = 2 * DRN_SENDCLASS_COUNT;

    enum TPartState
    {
        PART_WAITING = 0,           /**< it never left */
        PART_SENT,
        PART_LOST,                  /**< it waits to go again */
        PART_ACKNOWLEDGED
    };

    enum TPermit
    {
        PERMIT_NOTHING = 0,
        PERMIT_LATENCY,             /**< the least rate: no files and streams */
        PERMIT_ALL
    };

    enum TSource
    {
        SOURCE_NONE = 0,
        SOURCE_REPAIR,
        SOURCE_ORDERED,
        SOURCE_UNORDERED,
        SOURCE_UNRELIABLE,

        SOURCE_COUNT
    };

    /** What goes into one packet: a whole message, or a fragment of it */
    class CPart
    {
        public:

        UInt32 laneSequence;
        UInt32 packetSequence;      /**< of the last packet it left in */
        UInt8 state;                /**< TPartState */

        CPart( void );
    };

    /** A reliable message, kept until all of it is acknowledged; on a stream channel until it left */
    class CMessage
    {
        public:

        UInt32 serial;              /**< another one each time the object is used again */
        UInt32 next;                /**< in its queue */
        UInt64 order;               /**< when it was queued, relative to the others */
        UInt8 lane;
        UInt8 msgClass;
        UInt8 packetKind;
        UInt8 queue;
        UInt32 opcode;
        UInt32 group;               /**< of fragments */
        UInt32 partSize;            /**< payload bytes per fragment, 0 = it goes whole */
        UInt32 partsSent;
        UInt32 partsAcknowledged;
        UInt32 keptBytes;
        CORE::CDynamicBuffer payload;
        GUCEF::vector< CPart > parts;

        CMessage( void );
    };

    class CPartReference
    {
        public:

        UInt32 message;
        UInt32 serial;
        UInt32 part;
        bool isFirstTime;           /**< it did not leave before */
    };

    typedef GUCEF::vector< CPartReference > TPartReferenceVector;

    /** The reliable messages that left in a packet, by sequence */
    class CSentPacket
    {
        public:

        UInt32 sequence;
        UInt64 sendTime;        /**< of the link clock, as in its header */
        bool isAwaited;             /**< neither acknowledged nor lost */
        TPartReferenceVector parts; /**< also after it was lost: it may arrive after all */

        CSentPacket( void );
    };

    /** First in, first out */
    class CPartQueue
    {
        public:

        CPartQueue( void );
        void Clear( void );
        bool IsEmpty( void ) const;
        const CPartReference& GetFirst( void ) const;
        void RemoveFirst( void );
        void Add( const CPartReference& reference );
        void Reserve( UInt32 parts );

        private:

        TPartReferenceVector m_parts;
        UInt32 m_first;
    };

    /** Reliable messages that did not leave completely, linked by CMessage::next */
    class CMessageQueue
    {
        public:

        UInt32 first;
        UInt32 last;

        CMessageQueue( void );
    };

    /** Encoded unreliable messages */
    class CUnreliableQueue
    {
        public:

        class CEntry
        {
            public:

            UInt64 order;
            UInt64 time;            /**< of the first pass that saw it */
            UInt32 size;
        };

        CORE::CDynamicBuffer bytes;
        GUCEF::vector< CEntry > entries;
        UInt32 firstEntry;
        UInt32 firstByte;
        UInt32 unseen;              /**< entries that no pass saw yet, the last ones */
        UInt64 lateSince;           /**< since when the oldest one always waited long, 0 = it does not */

        CUnreliableQueue( void );
        void Clear( void );
        bool IsEmpty( void ) const;
        void RemoveFirst( void );
    };

    /** A reliable lane: which of its sequences the peer has */
    class CLaneWindow
    {
        public:

        UInt32 next;
        UInt32 floor;               /**< the oldest that is not acknowledged */
        UInt32 acknowledged[ DRN_RELIABLE_LANE_WINDOW / 32 ];

        CLaneWindow( void );
        void Reset( void );
        void Acknowledge( UInt32 laneSequence );
    };

    /**
     *  How the lanes of a send class share what it may send while it is short: the one that sent the least bytes goes next. The
     *  places are SOURCE_ORDERED, SOURCE_UNORDERED and SOURCE_UNRELIABLE; what was lost goes at the cost of its lane
     */
    class CLaneShares
    {
        public:

        UInt64 served[ SOURCE_COUNT ];
        UInt64 position;            /**< how far the one was that sent last */

        CLaneShares( void );
        UInt64 GetServed( UInt32 source, UInt32 packetSize ) const;
        void OnSent( UInt32 source, UInt32 size, UInt32 packetSize );
    };

    /** What a class would send next */
    class CCandidate
    {
        public:

        TSource source;
        UInt8 queue;
        UInt8 packetKind;
        UInt32 size;                /**< in the packet */
        UInt64 order;               /**< 0 for what was lost */
        UInt8 share;                /**< the place of its lane in CLaneShares, SOURCE_NONE = the lanes do not share */

        CCandidate( void );
    };

    /** A message on the ordered lane of which the peer has all parts, but not all that comes before it */
    class CHeldGroup
    {
        public:

        UInt32 lastLaneSequence;
        UInt32 payloadSize;
        UInt32 parts;
    };

    typedef GUCEF::vector< CHeldGroup > THeldGroupVector;
    typedef GUCEF::vector< CMessage* > TMessageVector;
    typedef GUCEF::vector< CSentPacket > TSentVector;
    typedef GUCEF::vector< UInt32 > TIndexVector;

    CDRNBalancedLinkSender( const CDRNBalancedLinkSender& src );
    CDRNBalancedLinkSender& operator=( const CDRNBalancedLinkSender& src );

    CDRNPathBudget& GetBudget( void );
    const CDRNPathBudget& GetBudget( void ) const;
    void Clear( void );
    UInt32 GetBodyBudget( void ) const;
    UInt32 GetLinePacketSize( void ) const;
    void NoteTime( UInt64 now );
    void ApplyPacketSize( void );
    void SetPacerLimits( void );
    void UpdateAllowedQueue( UInt64 now );

    // messages
    UInt32 AllocateMessage( UInt32 payloadSize );
    void ReleaseMessage( UInt32 index );
    void CompleteGroup( const CMessage& message );
    void ReleaseHeldGroups( void );
    UInt32 AddMessage( const CDRNOutgoingMessage& message, UInt8 packetKind );
    void AcceptMessage( const CDRNOutgoingMessage& message, UInt8 packetKind, UInt32 payloadSize );
    void SplitMessage( CMessage& message );
    void Append( CMessageQueue& queue, UInt32 index );
    void RemoveFirst( CMessageQueue& queue );
    bool IsValid( const CPartReference& reference ) const;
    void DropExpired( UInt64 now );

    // choice
    UInt32 GetOrderedClass( bool latencyOnly ) const;
    bool HasWindow( const CMessage& message ) const;
    UInt32 GetPartSize( const CMessage& message, UInt32 part, UInt32 laneSequence ) const;
    void Consider( CCandidate& best, TSource source, UInt8 queue, UInt8 packetKind, UInt32 size, UInt64 order ) const;
    void FindCandidate( UInt32 sendClass, UInt8 packetKind, bool latencyOnly, CCandidate& candidate ) const;
    void FindCandidates( UInt8 packetKind, bool latencyOnly );
    bool IsShort( UInt64 now, TPermit permit );
    bool SelectClass( UInt32 room, UInt32& sendClass );
    void ChargeClass( UInt32 sendClass, UInt32 size );
    bool IsAnythingSendable( bool latencyOnly ) const;

    // packets
    UInt64 GetLeastRate( void ) const;
    UInt32 GetCredit( UInt64 now );
    TPermit GetPermit( UInt64 now );
    void WritePart( CDRNWireWriter& writer, UInt32 index, UInt32 part );
    void WriteCandidate( CDRNWireWriter& writer, const CCandidate& candidate );
    UInt32 WriteAwaited( CDRNWireWriter& writer, UInt32 room, UInt8& packetKind );
    bool HasEchoWindow( void ) const;
    bool IsEchoDue( UInt64 now );
    void WriteEcho( CDRNWireWriter& writer );
    void SkipSequence( void );
    UInt32 GetBarePacketCharge( UInt64 now, UInt32 lineSize ) const;
    void FinishPacket( CDRNWireWriter& writer, UInt64 now, const UInt8*& packet, UInt32& packetSize, UInt8 packetKind, UInt32 flags );
    CSentPacket& GetSentPlace( UInt32 sequence );
    void GrowSent( void );

    // acknowledgement
    bool TakeRanges( UInt64 now, const CDRNAckRanges& ranges, bool isComplete );
    void Acknowledge( UInt32 sequence );
    void Repair( UInt32 sequence );
    void QueueRepair( const CPartReference& reference );
    void TakeBack( UInt64 now, UInt32 sequence, UInt32 maxPacketSize );
    bool Unsend( const CPartReference& reference );
    void RetryRefused( void );
    void NoteAnswered( UInt32 sequence );
    void MeasurePeerPause( UInt64 sendTime );
    void MeasureEndsWait( void );
    void WatchLoss( UInt64 now );
    void SetAckConditions( void );

    // connection
    CIDRNLinkReceiver* m_receiver;              /**< not owned */
    UInt64 m_linkEpoch;
    UInt64 m_now;                               /**< the last time the sender was told */
    CDRNLinkPlan m_plan;
    bool m_transportIsReliable;
    bool m_isOperational;
    bool m_isClosing;
    bool m_areAcksAuthenticated;
    bool m_peerHasRanges;
    UInt32 m_maxPacketSize;

    // parts
    CDRNLossRecovery m_recovery;
    CDRNPacer m_pacer;
    CDRNSendScheduler m_scheduler;
    CDRNPathBudget m_ownBudget;
    UInt32 m_ownConnection;
    CDRNPathBudget* m_budget;                   /**< not owned, NULL = its own */
    UInt32 m_connection;
    UInt64 m_maxSendRate;
    UInt32 m_peerAckWaitUs;

    // time
    UInt64 m_passTime;
    UInt32 m_passIntervalUs;                    /**< the longest time between two passes of late */
    UInt64 m_answeredTime;                      /**< of the link clock: when the newest packet left that was acknowledged since the last pass, 0 = none */
    UInt32 m_answeredRttUs;                     /**< its round trip */
    UInt32 m_endsWaitUs;                        /**< see CDRNDeliverySample */
    UInt32 m_ownWaitUs;                         /**< the part of this end */
    UInt32 m_peerWaitUs;                        /**< the part of the peer */
    UInt32 m_peerPauseUs;                       /**< see MeasurePeerPause() */
    UInt64 m_peerSendTime;                      /**< of the clock of the peer: of the packet it was measured with last */
    UInt32 m_newestAnswered;                    /**< the newest sequence that was acknowledged before this pass */
    UInt32 m_newestInAnswer;                    /**< of the packets after it that were acknowledged since: the newest, */
    UInt64 m_firstAnswered;                     /**< when the first of them left, of the link clock, */
    UInt64 m_lastAnswered;                      /**< and when the last, */
    UInt32 m_answeredCount;                     /**< and how many there are */
    bool m_isBehindOthers;                      /**< a more sensitive connection sends as well */
    UInt64 m_latencyTime;                       /**< when a message of the application other than a file left for the last time, 0 = never */
    UInt64 m_fileTime;                          /**< same of files */
    bool m_isQueueReduced;                      /**< files share the link with other messages: less may wait on the path */
    UInt64 m_heldBackTime;                      /**< when something had to wait for the last time, 0 = never */

    // messages
    TMessageVector m_messages;                  /**< NULL where nothing is kept */
    UInt32 m_nextSerial;
    TIndexVector m_freeSmall;
    TIndexVector m_freeLarge;
    TIndexVector m_freePlaces;                  /**< without a message */
    UInt64 m_freeSmallBytes;
    UInt64 m_freeLargeBytes;
    UInt64 m_nextOrder;
    UInt32 m_nextFragmentGroup;
    CMessageQueue m_ordered;
    UInt32 m_orderedCount[ QueueCount ];        /**< the messages in m_ordered per queue they would be in */
    CMessageQueue m_unordered[ QueueCount ][ DRN_PACKETKIND_COUNT ];
    mutable CPartQueue m_repairs[ QueueCount ][ DRN_PACKETKIND_COUNT ];
    CUnreliableQueue m_unreliable[ QueueCount ][ DRN_PACKETKIND_COUNT ];
    mutable UInt32 m_waitingCount[ QueueCount ];    /**< entries in the three above per queue */
    CLaneWindow m_lanes[ 2 ];
    UInt32 m_freshCount;                        /**< reliable messages that did not leave completely */
    UInt32 m_unreliableCount;
    UInt32 m_lostParts;
    UInt32 m_awaitedParts;
    UInt32 m_keptParts;
    UInt64 m_keptBytes;
    UInt64 m_unreliableBytes;
    UInt64 m_queuedBytes[ DRN_SENDCLASS_COUNT ];
    UInt64 m_expiredMessages;

    // packets
    CCandidate m_candidates[ DRN_SENDCLASS_COUNT ];
    CLaneShares m_shares[ DRN_SENDCLASS_COUNT ];
    TSentVector m_sent;                         /**< by sequence, the size is a power of 2 */
    UInt32 m_oldestAwaited;                     /**< no packet before it is awaited */
    TPartReferenceVector m_packetParts;         /**< of the packet that is built */
    UInt32 m_packetLatencyBytes;
    bool m_isShort;                             /**< more waits than can leave: the send classes share */
    bool m_packetHasFiles;
    bool m_packetWantsAck;
    UInt32 m_nextSequence;
    UInt32 m_lastSequence;                      /**< of the last packet that is not PLAIN, 0 = none yet */
    UInt32 m_nextPlainSequence;
    bool m_isLastPlain;
    bool m_isLastAckWanted;
    UInt32 m_untilSkip;                         /**< packets with files before a sequence is left out, 0 = to be drawn */
    UInt32 m_probesDue;
    UInt32 m_probeFrom;                         /**< the next probe goes on with the packets from here */
    CORE::CDynamicBuffer m_datagram;
    CDRNAckRanges m_headerRanges;
    UInt32 m_publicBytes;                       /**< of packets that nobody acknowledges, since the last one that asked for it */
    mutable CPartQueue m_refused;               /**< lost parts that wait until the channel may take them */
    UInt64 m_refusedUntil;
    UInt32 m_refusedSize;                       /**< the channel does not take messages of so many bytes in a packet, GUCEF_UINT32MAX = not known */
    UInt32 m_firstProtected;                    /**< the first sequence that left when acknowledgements were authenticated */
    bool m_isPeerWindowOwn;                     /**< what the peer acknowledges does not go back to packets that came without the keys */
    UInt64 m_foreignAcksSince;                  /**< the peer acknowledges packets that were not sent here, all this time, 0 = it does not */
    UInt32 m_lastHeaderSize;                    /**< of the packet BuildPacket() gave last */
    UInt32 m_lastBodySize;

    // the least rate
    CDRNPeerAllowance m_peerAllowance;
    THeldGroupVector m_heldGroups;
    UInt32 m_packetMessages;                    /**< complete with the packet that is built */
    CDRNPacer m_leastPacer;
    bool m_isLeastRateOff;
    UInt64 m_lossWindowTime;
    UInt64 m_lossWindowAcknowledged;
    UInt64 m_lossWindowLost;
    UInt32 m_lossWindowsBad;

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

#endif /* GUCEF_DRN_CDRNBALANCEDLINKSENDER_H ? */
