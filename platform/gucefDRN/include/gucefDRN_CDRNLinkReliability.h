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

#ifndef GUCEF_DRN_CDRNLINKRELIABILITY_H
#define GUCEF_DRN_CDRNLINKRELIABILITY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNPACKETCODEC_H
#include "gucefDRN_CDRNPacketCodec.h"
#define GUCEF_DRN_CDRNPACKETCODEC_H
#endif /* GUCEF_DRN_CDRNPACKETCODEC_H ? */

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

class CDRNAckRanges;

/*-------------------------------------------------------------------------*/

/**
 *  Remembers which of the last 1024 sequence numbers were seen, wrap-safe
 */
class GUCEF_DRN_EXPORT_CPP CDRNSequenceWindow
{
    public:

    static const UInt32 WindowSize = DRN_RECEIVE_WINDOW_SIZE;

    enum TAcceptResult
    {
        SEQUENCE_NEWEST     ,   /**< newer than all before */
        SEQUENCE_LATE       ,   /**< older than the newest but not seen before (reordered) */
        SEQUENCE_DUPLICATE  ,   /**< seen before */
        SEQUENCE_TOO_OLD        /**< older than the window */
    };

    CDRNSequenceWindow( void );

    void Reset( void );

    /**
     *  How many packets later than older a packet with the sequence newer was sent. No packet has the sequence 0, so it does
     *  not count where the sequence wraps
     */
    static UInt32 GetDistance( UInt32 newer, UInt32 older ) { return newer - older - ( newer < older && 0 != newer ? 1 : 0 ); }

    /** @param gap set to the number of packets skipped when the result is SEQUENCE_NEWEST, see GetDistance() */
    TAcceptResult Accept( UInt32 sequence, UInt32& gap );

    bool HasAny( void ) const;
    UInt32 GetHighest( void ) const;

    /** bit n = sequence highest-1-n was seen */
    UInt32 GetAckBits( void ) const;

    /**
     *  Which of the newest sequences were seen, as far as the object holds ranges: the newest ones go first
     *  @param span how many sequences from the highest on back, at most WindowSize count
     */
    void GetRanges( UInt32 span, CDRNAckRanges& ranges ) const;

    private:

    UInt32 FindRunEnd( UInt32 distance, UInt32 span, bool isSet ) const;

    bool IsSet( UInt32 sequence ) const;
    void Set( UInt32 sequence );
    void Unset( UInt32 sequence );

    bool m_any;
    UInt32 m_highest;
    UInt32 m_bits[ WindowSize / 32 ];
};

/*-------------------------------------------------------------------------*/

/**
 *  Counters of a link
 */
class GUCEF_DRN_EXPORT_CPP CDRNLinkStats
{
    public:

    UInt64 m_packetsSent;
    UInt64 m_packetsReceived;
    UInt64 m_bytesSent;
    UInt64 m_bytesReceived;
    UInt64 m_messagesSent;
    UInt64 m_messagesReceived;
    UInt64 m_packetsLost;             /**< gaps in the sequences received from the peer */
    UInt64 m_duplicatePackets;        /**< received again, dropped */
    UInt64 m_tooOldPackets;           /**< older than the receive window, dropped */
    UInt64 m_staleMessages;           /**< lane 2 messages dropped because a newer packet was already delivered */
    UInt64 m_duplicateMessages;       /**< reliable messages received again, dropped */
    UInt64 m_packetsAcked;            /**< of our packets, acknowledged by the peer */
    UInt64 m_messagesResent;          /**< reliable messages sent again */
    UInt64 m_fragmentedMessages;      /**< reliable messages that were split into fragments */
    UInt64 m_preAuthRefusedPackets;   /**< received before the link was operational with more than the handshake, dropped */
    UInt64 m_rateLimitedPackets;      /**< received while the peer was over a receive limit, dropped or deferred */
    UInt64 m_windowRefusedPackets;    /**< received with a reliable message beyond what its lane holds, dropped unacknowledged */
    UInt64 m_plainTooFarPackets;      /**< PLAIN packets whose sequence lies too far ahead of the newest one, dropped */

    CDRNLinkStats( void );
    void Clear( void );
};

/*-------------------------------------------------------------------------*/

/**
 *  Receives the messages of a packet in delivery order
 */
class GUCEF_DRN_EXPORT_CPP CIDRNLinkMessageSink
{
    public:

    virtual ~CIDRNLinkMessageSink();

    /** @return false to stop processing the rest of the packet */
    virtual bool OnLinkMessage( const CDRNMessageView& message ) = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  What the two halves of a link (CIDRNLinkSender, CIDRNLinkReceiver) and the link itself have in common, whatever the
 *  machinery that made them. Not an object.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLinkReliability
{
    public:

    enum TPacketResult
    {
        PACKET_ACCEPTED         ,
        PACKET_DUPLICATE        ,
        PACKET_TOO_OLD          ,
        PACKET_MALFORMED        ,
        PACKET_REFUSED          ,   /**< restricted: the packet carries more than the handshake, nothing of it was taken */
        PACKET_LIMIT_EXCEEDED   ,   /**< a message or the fragments went over a receive limit, see GetLimitViolation() */
        PACKET_WINDOW_FULL      ,   /**< a reliable message lies beyond what its lane holds: nothing of it was taken or acknowledged */
        PACKET_TOO_FAR_AHEAD    ,   /**< PLAIN: the sequence lies more than MaxPlainSequenceLead ahead of the newest one, not taken */
        PACKET_PROTOCOL_ERROR       /**< it acknowledges a packet that was never sent, or has a fragment that contradicts the others of its message: the link closes */
    };

    enum TLimitViolation
    {
        LIMIT_NONE              ,
        LIMIT_MESSAGE_SIZE      ,
        LIMIT_FRAGMENT_GROUPS   ,
        LIMIT_FRAGMENT_BYTES
    };

    /** Microseconds between two acknowledgements sent for missing packets */
    static const UInt32 GapAckInterval = 2000;

    /**
     *  The message of a link with the longest time this side waits before it acknowledges, { varint microseconds }, on lane 0
     *  between nodes that both announced DRN_FEATURE_ACK_RANGES
     */
    static const UInt32 AckWaitOpcode = DRN_LINK_ACK_WAIT;

    /** In microseconds: the wait of a peer that announces none, and the most that is believed and announced */
    static const UInt32 DefaultAckWait = 5000;
    static const UInt32 MaxAckWait = 250000;

    /** How far ahead of the newest PLAIN sequence a PLAIN packet may be (the first one: of 0) */
    static const UInt32 MaxPlainSequenceLead = 65536;

    /**
     *  The largest message there is, whatever the limits that are set: a sender refuses a larger one, a receiver takes a
     *  fragment of a larger one as a breach of its limit. It bounds the memory a peer can have us hold for a message
     */
    static const UInt32 MaxMessageSize = DRN_MAX_STREAM_PACKET_SIZE;

    /** The time from since to now, 0 when now is the older one: the time of a pass is taken before what happens in it */
    static UInt64 GetElapsed( UInt64 now, UInt64 since ) { return now > since ? now - since : 0; }

    /** The size limit that holds for a message when maxMessageSize is set, 0 = not set */
    static UInt32 GetMessageSizeLimit( UInt32 maxMessageSize ) { return 0 != maxMessageSize && maxMessageSize < MaxMessageSize ? maxMessageSize : MaxMessageSize; }

    private:

    CDRNLinkReliability( void );    /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLINKRELIABILITY_H ? */
