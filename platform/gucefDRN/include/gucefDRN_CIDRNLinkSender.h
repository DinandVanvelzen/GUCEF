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

#ifndef GUCEF_DRN_CIDRNLINKSENDER_H
#define GUCEF_DRN_CIDRNLINKSENDER_H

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

#ifndef GUCEF_DRN_CDRNACKRANGES_H
#include "gucefDRN_CDRNAckRanges.h"
#define GUCEF_DRN_CDRNACKRANGES_H
#endif /* GUCEF_DRN_CDRNACKRANGES_H ? */

#ifndef GUCEF_DRN_CDRNLINKPLAN_H
#include "gucefDRN_CDRNLinkPlan.h"
#define GUCEF_DRN_CDRNLINKPLAN_H
#endif /* GUCEF_DRN_CDRNLINKPLAN_H ? */

#ifndef GUCEF_DRN_CIDRNLATENCYMETER_H
#include "gucefDRN_CIDRNLatencyMeter.h"
#define GUCEF_DRN_CIDRNLATENCYMETER_H
#endif /* GUCEF_DRN_CIDRNLATENCYMETER_H ? */

#ifndef GUCEF_DRN_CDRNLINKRELIABILITY_H
#include "gucefDRN_CDRNLinkReliability.h"
#define GUCEF_DRN_CDRNLINKRELIABILITY_H
#endif /* GUCEF_DRN_CDRNLINKRELIABILITY_H ? */

#ifndef GUCEF_DRN_CDRNOUTGOINGMESSAGE_H
#include "gucefDRN_CDRNOutgoingMessage.h"
#define GUCEF_DRN_CDRNOUTGOINGMESSAGE_H
#endif /* GUCEF_DRN_CDRNOUTGOINGMESSAGE_H ? */

#ifndef GUCEF_DRN_CDRNPATHBUDGET_H
#include "gucefDRN_CDRNPathBudget.h"
#define GUCEF_DRN_CDRNPATHBUDGET_H
#endif /* GUCEF_DRN_CDRNPATHBUDGET_H ? */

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

class CIDRNLinkReceiver;

/*-------------------------------------------------------------------------*/

/**
 *  The sending half of a link: queues, order of the send classes, filling of packets, pacing and repair. Made by a
 *  machinery together with the receiving half. The link (CDRNPeerLink) does the handshake, the packet protection and the
 *  channel, and owns both halves.
 *
 *  A pass of the link:
 *
 *      Tick( now )
 *      while ( BuildPacket( now, false, ... ) ) protect the packet and hand it to the channel
 *
 *  and in between grids and streams ask GetSendAllowance() and queue what fits, so that their values are written as late
 *  as possible. The next pass is due at GetNextTime(). Times are microseconds of CDRNClock; packets carry the time of the
 *  link clock, which is that time minus the link epoch.
 *
 *  The link has the halves before the peer authenticated: the handshake goes through them too, see SetOperational().
 *
 *  No clock, thread, lock or socket; one thread at a time. After warming up nothing allocates.
 */
class GUCEF_DRN_EXPORT_CPP CIDRNLinkSender
{
    public:

    CIDRNLinkSender( void );

    virtual ~CIDRNLinkSender();

    /**
     *  Begins with nothing sent
     *  @param linkEpoch the time at which the link clock starts
     *  @param plan with the members the link sets: transportIsReliable, maxPacketSize, firstSequence and what is known of the path
     *  @param receiver the other half: gives the acknowledgements every packet carries. Not owned, outlives the use of the sender
     *  @param meter what the link measures of the path, by its own meter or that of the channel: for a sender that does not
     *         measure itself. Not owned, outlives the use of the sender
     *  @return false when the plan cannot be carried out: it names a congestion controller that does not exist
     */
    virtual bool Reset( UInt64 now, UInt64 linkEpoch, const CDRNLinkPlan& plan, CIDRNLinkReceiver& receiver, const CIDRNLatencyMeter& meter ) = 0;

    /** Values of the plan changed while running, or the peer's features became known. Called between two passes */
    virtual void ApplyPlan( const CDRNLinkPlan& plan ) = 0;

    /**
     *  Whether the link carries the messages of others. Before that, and again while it closes, it has the few packets of
     *  the handshake or the closing only, which have a deadline of their own: the time after which they are repeated does
     *  not grow then. false after Reset()
     */
    virtual void SetOperational( bool isOperational ) = 0;

    /**
     *  Shares a path with other connections: called after Reset(), without it the sender has a budget of its own.
     *  @param budget not owned, outlives the use of the sender; NULL = its own again
     *  @param connection what CDRNPathBudget::AddConnection() returned
     */
    virtual void SetPathBudget( CDRNPathBudget* budget, UInt32 connection ) = 0;

    /**
     *  What the node gives this link of its line, see CDRNUpstreamBudget; DRN_UNLIMITED = no limit. Once per pass. It holds for
     *  all messages, whatever else the sender always lets some of them send. 0 = nothing of the line: messages wait, only
     *  acknowledgements, probes and what the closing of the link needs leave
     */
    virtual void SetMaxSendRate( UInt64 maxBytesPerSecond ) = 0;

    /** What waits in the channel, once per pass */
    virtual void OnTransportQueue( UInt64 now, UInt32 queuedBytes ) = 0;

    // messages

    /**
     *  Without a time: messages are queued from places that have none, and reading the clock for each would cost more than
     *  queueing it. What is queued counts from the next call that has a time.
     *  @return false when it was not taken: it is larger than GetMaxPayload(), or the lane or packet kind is not possible here
     */
    virtual bool QueueMessage( const CDRNOutgoingMessage& message ) = 0;

    /** The largest payload that is taken on a lane, never more than CDRNLinkReliability::MaxMessageSize; larger ones than GetMaxUnfragmentedPayload() are split */
    virtual UInt32 GetMaxPayload( UInt8 lane ) const = 0;

    /** The largest payload that goes out in one packet */
    virtual UInt32 GetMaxUnfragmentedPayload( void ) const = 0;

    /** What was queued so far belongs together and goes out now, within the rate of the path, whatever was meant to wait */
    virtual void Commit( UInt64 now ) = 0;

    /** Something waits to be sent, whether or not it may go now */
    virtual bool HasQueuedOutput( void ) const = 0;

    /**
     *  Bytes of messages of a send class that wait to be sent for the first time. A sender that does not tell the classes
     *  apart gives all that waits, whatever the class
     */
    virtual UInt64 GetQueuedBytes( UInt32 sendClass ) const = 0;

    /**
     *  Bytes of all messages that are kept: waiting for the channel, or for an acknowledgement. The link closes when a peer
     *  that takes too little makes this too much. Called with every message
     */
    virtual UInt64 GetKeptBytes( void ) const = 0;

    /** The payload that a message of this send class queued now may have to leave in this pass, 0 = better wait */
    virtual UInt32 GetSendAllowance( UInt64 now, UInt32 sendClass ) = 0;

    // packets

    /**
     *  Timeouts: declares packets lost, probes. Once per pass before the packets are built
     *  @return false when the link does not work anymore and has to close
     */
    virtual bool Tick( UInt64 now ) = 0;

    /**
     *  The next packet that may leave now. It counts as sent.
     *  @param force a packet even if there is nothing to carry and no credit: only the header, with acknowledgement and times
     *  @param packet valid until the next call
     *  @param packetKind TDRNPacketKind: how the link has to protect it
     *  @return false when nothing may leave now
     */
    virtual bool BuildPacket( UInt64 now, bool force, const UInt8*& packet, UInt32& packetSize, UInt8& packetKind ) = 0;

    /**
     *  The receiver gives what the peer acknowledged, once per packet that acknowledges something
     *  @param header of the packet of the peer: ackSequence and ackBits name what arrived there, echoHold how long the peer waited
     *  @param ranges what the message DRN_LINK_ACK_RANGES of the packet names, GUCEF_NULL = the header says it all
     *  @return false when it names a packet that was never sent: the link closes with DRN_LINKREASON_PROTOCOL_ERROR
     */
    virtual bool OnAcknowledged( UInt64 now, const CDRNPacketHeader& header, const CDRNAckRanges* ranges ) = 0;

    /**
     *  Whether acknowledgements come in packets that nobody but the peer can have made. Only then does one of a packet that
     *  was never sent end the link: OnAcknowledged() returns false for it. Without, it is passed over. false after Reset()
     */
    virtual void SetAcksAuthenticated( bool areAuthenticated );

    /**
     *  The packet BuildPacket() gave last did not leave: it could not be protected, or the channel did not take it. Its
     *  reliable messages wait again
     *  @param maxPacketSize not 0 when the packet was too large: what the channel takes, as for SetMaxPacketSize()
     *  @return the link goes on with the pass, for the next packet is another one. false, the default: it tries again in the next pass
     */
    virtual bool OnPacketNotSent( UInt64 now, UInt32 maxPacketSize );

    /** Whether the packet BuildPacket() gave last asks for an acknowledgement */
    virtual bool IsLastAckWanted( void ) const;

    // the search for a larger datagram

    /**
     *  Asks for a packet that is filled up to a size, to learn whether the path carries it. It leaves with one of the next
     *  BuildPacket(), its loss says nothing about congestion and nothing that has to arrive depends on it
     *  @param packetSize before protection
     *  @return false when the sender does not do this, or one is on its way: at most one is
     */
    virtual bool RequestSizeTest( UInt32 packetSize );

    /**
     *  What became of that packet, once
     *  @param packetSize the size that was asked for
     *  @param arrived false = it is lost
     *  @return false when there is nothing to tell
     */
    virtual bool TakeSizeTestResult( UInt32& packetSize, bool& arrived );

    /** Another path from here on: relay to direct, other relay, new address */
    virtual void OnPathChanged( UInt64 now ) = 0;

    /**
     *  The size of a datagram that works on the path changed, 0 for a stream. Messages that wait are split for the new size.
     *  A message of which a part left keeps the parts it has: the peer joins equal parts only
     */
    virtual void SetMaxPacketSize( UInt32 maxPacketSize ) = 0;

    /** When Tick() or BuildPacket() have something to do at the latest, DRN_TIME_NEVER = not before something is queued or arrives */
    virtual UInt64 GetNextTime( UInt64 now ) const = 0;

    // state

    /** The sequence of the next packet */
    virtual UInt32 GetNextSequence( void ) const = 0;

    /** The sequence of the last packet BuildPacket() gave that is not PLAIN, 0 = none yet */
    virtual UInt32 GetLastSequence( void ) const = 0;

    /**
     *  For the receiver: whether the packet with this sequence left at this time of the link clock, the sendTime of its header.
     *  False when it was not sent or is not remembered
     */
    virtual bool WasSentAt( UInt32 sequence, UInt64 sendTime ) const = 0;

    /** Reliable messages queued and not acknowledged yet */
    virtual UInt32 GetUnackedCount( void ) const = 0;

    virtual UInt64 GetBytesInFlight( void ) const = 0;

    /** Bytes per second the path allows this link at present, DRN_UNLIMITED = no limit */
    virtual UInt64 GetSendRate( UInt64 now ) const = 0;

    /** In microseconds, 0 = not measured */
    virtual UInt32 GetSmoothedRtt( void ) const = 0;

    /**
     *  Bytes of files that are worth keeping here, sent or waiting, so that the path stays full until the next pass, and no more:
     *  what the path holds, within what the lanes and the peer allow, and what leaves until files are queued again.
     *  0 = not known, the default: a sender without a controller
     */
    virtual UInt64 GetFileAllowance( UInt64 now ) const;

    /** Unreliable messages that waited so long that they were dropped instead of sent */
    virtual UInt64 GetExpiredMessageCount( void ) const;

    /** Adds the counters of the sending side to stats */
    virtual void AddStats( CDRNLinkStats& stats ) const = 0;

    protected:

    /**
     *  Room in a buffer, before anything is noted of what goes there. What the buffer has stays
     *  @throw std::bad_alloc without memory: the buffer is as it was
     */
    static void MakeRoom( CORE::CDynamicBuffer& buffer, UInt32 size );

    private:

    CIDRNLinkSender( const CIDRNLinkSender& src );
    CIDRNLinkSender& operator=( const CIDRNLinkSender& src );
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIDRNLinkSender, MT::CMutex > CIDRNLinkSenderPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CIDRNLINKSENDER_H ? */
