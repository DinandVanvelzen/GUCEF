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
 *  as possible. The next pass is due at GetNextTime(). Every call gets the time in microseconds of CDRNClock; packets
 *  carry the time of the link clock, which is that time minus the link epoch.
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
     *  @return false when the plan names a congestion controller that does not exist
     */
    virtual bool Reset( UInt64 now, UInt64 linkEpoch, const CDRNLinkPlan& plan, CIDRNLinkReceiver& receiver ) = 0;

    /** Values of the plan changed while running, or the peer's features became known. Called between two passes */
    virtual void ApplyPlan( const CDRNLinkPlan& plan ) = 0;

    /**
     *  Shares a path with other connections: called after Reset(), without it the sender has a budget of its own.
     *  @param budget not owned, outlives the use of the sender; NULL = its own again
     *  @param connection what CDRNPathBudget::AddConnection() returned
     */
    virtual void SetPathBudget( CDRNPathBudget* budget, UInt32 connection ) = 0;

    /** What the node gives this link of its line, see CDRNUpstreamBudget; DRN_UNLIMITED = no limit. Once per pass */
    virtual void SetMaxSendRate( UInt64 maxBytesPerSecond ) = 0;

    /** What waits in the channel, once per pass */
    virtual void OnTransportQueue( UInt64 now, UInt32 queuedBytes ) = 0;

    // messages

    /** @return false when it was not taken: it is larger than GetMaxPayload(), or the lane or packet kind is not possible here */
    virtual bool QueueMessage( UInt64 now, const CDRNOutgoingMessage& message ) = 0;

    /** The largest payload that is taken on a lane; larger ones than GetMaxUnfragmentedPayload() are split */
    virtual UInt32 GetMaxPayload( UInt8 lane ) const = 0;

    /** The largest payload that goes out in one packet */
    virtual UInt32 GetMaxUnfragmentedPayload( void ) const = 0;

    /** What was queued so far belongs together and goes out now, within the rate of the path, whatever was meant to wait */
    virtual void Commit( UInt64 now ) = 0;

    /** Something waits to be sent, whether or not it may go now */
    virtual bool HasQueuedOutput( void ) const = 0;

    /** Bytes of messages of a send class that wait to be sent for the first time */
    virtual UInt64 GetQueuedBytes( UInt32 sendClass ) const = 0;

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
     *  The receiver gives what the peer acknowledged, once per packet
     *  @return false when it names a packet that was never sent: the link closes with DRN_LINKREASON_PROTOCOL_ERROR
     */
    virtual bool OnAcknowledged( UInt64 now, const CDRNAckRanges& ranges ) = 0;

    /** Another path from here on: relay to direct, other relay, new address */
    virtual void OnPathChanged( UInt64 now ) = 0;

    /** The size of a datagram that works on the path changed */
    virtual void SetMaxPacketSize( UInt32 maxPacketSize ) = 0;

    /** When Tick() or BuildPacket() have something to do at the latest, DRN_TIME_NEVER = not before something is queued or arrives */
    virtual UInt64 GetNextTime( UInt64 now ) const = 0;

    // state

    /** The sequence of the next packet */
    virtual UInt32 GetNextSequence( void ) const = 0;

    /** Reliable messages queued and not acknowledged yet */
    virtual UInt32 GetUnackedCount( void ) const = 0;

    virtual UInt64 GetBytesInFlight( void ) const = 0;

    /** Bytes per second the path allows this link at present, DRN_UNLIMITED = no limit */
    virtual UInt64 GetSendRate( UInt64 now ) const = 0;

    /** In microseconds, 0 = not measured */
    virtual UInt32 GetSmoothedRtt( void ) const = 0;

    /** Adds the counters of the sending side to stats */
    virtual void AddStats( CDRNLinkStats& stats ) const = 0;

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
