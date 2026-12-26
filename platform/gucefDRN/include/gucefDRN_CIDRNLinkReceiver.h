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

#ifndef GUCEF_DRN_CIDRNLINKRECEIVER_H
#define GUCEF_DRN_CIDRNLINKRECEIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_DRN_CDRNLINKPLAN_H
#include "gucefDRN_CDRNLinkPlan.h"
#define GUCEF_DRN_CDRNLINKPLAN_H
#endif /* GUCEF_DRN_CDRNLINKPLAN_H ? */

#ifndef GUCEF_DRN_CDRNLINKRELIABILITY_H
#include "gucefDRN_CDRNLinkReliability.h"
#define GUCEF_DRN_CDRNLINKRELIABILITY_H
#endif /* GUCEF_DRN_CDRNLINKRELIABILITY_H ? */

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

class CIDRNLinkSender;

/*-------------------------------------------------------------------------*/

/**
 *  The receiving half of a link: duplicates, order, joining of fragments, limits, and when to acknowledge. Made by a
 *  machinery together with the sending half (CIDRNLinkSender), see there for who does what.
 *
 *  For every packet that arrived the link takes the protection off and calls ProcessPacket(); at the end of the pass, when
 *  no packet waits at the socket anymore, EndPass(). When IsAckDue() says so and no packet leaves anyway, the link has the
 *  sender build one with force.
 *
 *  When messages go to the sink:
 *
 *      - messages of the link itself (DRN_MSGCLASS_LINK), and everything in a packet that comes while the receiver is
 *        restricted, at once, from within ProcessPacket(). What was collected before goes first, so that nothing that came
 *        before the end of the link is lost;
 *      - all others at once, or collected until EndPass().
 *
 *  So what is collected came over an operational link. When that link has keys, all of it was protected as its packetKind
 *  says, and the link takes it so. The receiver leaves packetKind as it was. The link counts every message against the
 *  receive limits when it gets it, wherever it comes from.
 *
 *  A sink may cause anything a link does, also that another packet is processed before the call to the sink returns. The
 *  message it was given has to stay as it is until then. Only EndPass() is never called from within a sink.
 *
 *  No clock, thread, lock or socket; one thread at a time. After warming up nothing allocates.
 */
class GUCEF_DRN_EXPORT_CPP CIDRNLinkReceiver
{
    public:

    CIDRNLinkReceiver( void );

    virtual ~CIDRNLinkReceiver();

    /**
     *  Begins with nothing received
     *  @param sender the other half: gets what the peer acknowledges. Not owned, outlives the use of the receiver
     */
    virtual void Reset( UInt64 now, const CDRNLinkPlan& plan, CIDRNLinkSender& sender ) = 0;

    /**
     *  Values of the plan changed while running, or the peer's features became known. Called between two passes, and like
     *  SetPreAuthRestricted( false ) from within the sink when the message makes the link operational
     */
    virtual void ApplyPlan( const CDRNLinkPlan& plan ) = 0;

    /**
     *  Before the link is operational the receiver is restricted.
     *  A packet is only taken if its messages are link messages of the handshake (no fragments, nothing on lanes 1 and 2)
     *  and lane 0 holds back at most DRN_PREAUTH_HOLD_SLOTS messages; anything else refuses the whole packet without
     *  keeping any of it, so that the peer sends it again once the link is operational. Messages after a WELCOME are taken.
     */
    virtual void SetPreAuthRestricted( bool restricted ) = 0;

    /** 0 = no limit, see CDRNPolicyLimits */
    virtual void SetReceiveLimits( UInt32 maxMessageSize, UInt32 maxFragmentGroups, UInt32 maxFragmentBytes ) = 0;

    /**
     *  Takes a packet apart whose protection was checked. Its messages go to the sink, at once or in EndPass(); what the peer
     *  acknowledges goes to the sender. A packet is taken, and acknowledged later, whole or not at all.
     *
     *  The first bytes of the packet still name its protocol, as BuildPacket() of the sender gave it.
     *
     *  @param packetKind TDRNPacketKind it arrived in; PLAIN packets acknowledge nothing and are never acknowledged
     *  @param header filled with the header of the packet; not for a PLAIN packet, of which nothing may be believed
     *  @param lostBefore packets missing right before this one, 0 for a PLAIN packet
     *  @param refusedMessages messages of a PLAIN packet that may not travel in one and were dropped
     *  @return PACKET_PROTOCOL_ERROR when the sender does not take the acknowledgement: the link closes
     */
    virtual CDRNLinkReliability::TPacketResult ProcessPacket( UInt64 now                    ,
                                                              const UInt8* packet           ,
                                                              UInt32 packetSize             ,
                                                              UInt8 packetKind              ,
                                                              CIDRNLinkMessageSink& sink    ,
                                                              CDRNPacketHeader& header      ,
                                                              UInt32& lostBefore            ,
                                                              UInt32& refusedMessages       ) = 0;

    /** What went over a limit with the last PACKET_LIMIT_EXCEEDED */
    virtual CDRNLinkReliability::TLimitViolation GetLimitViolation( void ) const = 0;

    /**
     *  No packet waits at the socket anymore: what was collected goes to the sink. Called once per pass, also while the link
     *  is closing, and before a link closes because its channel was disconnected. The time between two calls is part of the
     *  longest wait for an acknowledgement
     */
    virtual void EndPass( UInt64 now, CIDRNLinkMessageSink& sink ) = 0;

    // acknowledgement

    /**
     *  For the sender: a pass of the sender has a packet for the acknowledgement, although it is not due. With a peer that
     *  takes DRN_LINK_ACK_RANGES, and so knows how long this side waits, it stays false: there an acknowledgement goes with
     *  a packet that leaves anyway, or when it is due
     */
    virtual bool IsAckOwed( void ) const = 0;

    /** Whether an acknowledgement has to leave now, with a packet of its own if there is no other */
    virtual bool IsAckDue( UInt64 now ) const = 0;

    /**
     *  The same after one packet of a pass, while more of them may wait to be taken. What is only a matter of time is left
     *  to the end of the pass: one acknowledgement covers all that the pass took
     */
    virtual bool IsAckDueWithinPass( UInt64 now ) const = 0;

    /** When an acknowledgement is due, DRN_TIME_NEVER = nothing to acknowledge */
    virtual UInt64 GetNextAckTime( void ) const = 0;

    /** For the sender: fills ackSequence, ackBits, echoTime and echoHold of a packet that leaves */
    virtual void FillHeader( UInt64 now, CDRNPacketHeader& header ) const = 0;

    /**
     *  For the sender: the bytes of the message DRN_LINK_ACK_RANGES for a packet that leaves now, 0 = the header says it all,
     *  the peer does not know the message, or it can wait for another packet. Asked only for a packet of kind
     *  DRN_PACKETKIND_AEAD that does leave
     */
    virtual UInt32 GetAckRangesSize( UInt64 now ) = 0;

    /** For the sender: writes that message. Called right after GetAckRangesSize() with the same time */
    virtual void WriteAckRanges( UInt64 now, CDRNWireWriter& writer ) = 0;

    /** For the sender: a packet with the acknowledgements left. GetLastSequence() of the sender is its sequence already */
    virtual void OnAckSent( UInt64 now ) = 0;

    /**
     *  For the sender: what its path asks of the acknowledgements, whenever that changes. After Reset() ( false, DRN_UNLIMITED )
     *  @param isUrgent a connection that goes first shares the path of the peer's data: acknowledgements go after 2 packets or
     *         1 ms, so that the peer sends in small steps and keeps the queue short
     *  @param bytesPerSecond what the path to the peer carries: packets that only acknowledge take at most a twentieth of
     *         it and come less often instead, one per 100 ms at the least. DRN_UNLIMITED = not known, also when little
     *         was sent: that says nothing of the path
     */
    virtual void SetAckConditions( bool isUrgent, UInt64 bytesPerSecond ) = 0;

    /**
     *  For the link, once per pass: the longest time this side waits before it acknowledges, when the peer has to be told
     *  @param waitUs at most CDRNLinkReliability::MaxAckWait
     *  @return false when the peer knows it, or does not know the message (CDRNLinkReliability::AckWaitOpcode)
     */
    virtual bool TakeAckWait( UInt64 now, UInt32& waitUs ) = 0;

    /**
     *  For the sender: the longest time the peer waits before it acknowledges, as it announced, at most
     *  CDRNLinkReliability::MaxAckWait. CDRNLinkReliability::DefaultAckWait for a peer that announced nothing
     */
    virtual UInt32 GetPeerAckWait( void ) const = 0;

    /**
     *  For the link of the initiator: it has the keys of the link and waits for the first packet that has them too. What comes
     *  without them until then is handled, a peer may still refuse, but does not count as received: the next packets of
     *  this side have the keys, and must not name one that anybody could have sent in the place of one the peer sends now
     */
    virtual void AwaitProtected( void ) = 0;

    /**
     *  For the link, once: the first packet that has the keys of the link came in and is given next, none without them follows.
     *  Anybody could have sent what came before. Nothing of it stays: no sequence, no message that is held back, no part of
     *  one, no acknowledgement that is owed. Only the first message of lane 0 counts as taken, it is HELLO or CHALLENGE, which
     *  the keys are made from: when the peer sends it again it is a duplicate.
     *
     *  The peer forgets the same way when it gets its first packet with the keys. What it acknowledged before that can name
     *  packets it never got, also in a packet that has the keys. So until the peer shows that it is operational, its
     *  acknowledgement is taken only when the time it echoes is that of the packet it names (CIDRNLinkSender::WasSentAt())
     */
    virtual void ForgetUnprotected( UInt64 now ) = 0;

    // state

    /** Messages being joined from fragments, and their size */
    virtual UInt32 GetOpenFragmentGroups( void ) const = 0;
    virtual UInt32 GetOpenFragmentBytes( void ) const = 0;

    /** Adds the counters of the receiving side to stats */
    virtual void AddStats( CDRNLinkStats& stats ) const = 0;

    private:

    CIDRNLinkReceiver( const CIDRNLinkReceiver& src );
    CIDRNLinkReceiver& operator=( const CIDRNLinkReceiver& src );
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIDRNLinkReceiver, MT::CMutex > CIDRNLinkReceiverPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CIDRNLINKRECEIVER_H ? */
