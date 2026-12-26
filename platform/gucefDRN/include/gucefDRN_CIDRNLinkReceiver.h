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

    /** Values of the plan changed while running, or the peer's features became known. Called between two passes */
    virtual void ApplyPlan( const CDRNLinkPlan& plan ) = 0;

    /** Before the link is operational: see CDRNLinkReliability::SetPreAuthRestricted() */
    virtual void SetPreAuthRestricted( bool restricted ) = 0;

    /** 0 = no limit, see CDRNPolicyLimits */
    virtual void SetReceiveLimits( UInt32 maxMessageSize, UInt32 maxFragmentGroups, UInt32 maxFragmentBytes ) = 0;

    /**
     *  Takes a packet apart whose protection was checked. Its messages go to the sink, at once or in EndPass(); what the peer
     *  acknowledges goes to the sender. A packet is taken, and acknowledged later, whole or not at all.
     *
     *  @param packetKind TDRNPacketKind it arrived in; PLAIN packets acknowledge nothing and are never acknowledged
     *  @param header filled with the header of the packet
     *  @param lostBefore packets missing right before this one
     */
    virtual CDRNLinkReliability::TPacketResult ProcessPacket( UInt64 now                    ,
                                                              const UInt8* packet           ,
                                                              UInt32 packetSize             ,
                                                              UInt8 packetKind              ,
                                                              CIDRNLinkMessageSink& sink    ,
                                                              CDRNPacketHeader& header      ,
                                                              UInt32& lostBefore            ) = 0;

    /** What went over a limit with the last PACKET_LIMIT_EXCEEDED */
    virtual CDRNLinkReliability::TLimitViolation GetLimitViolation( void ) const = 0;

    /** No packet waits at the socket anymore: what was collected goes to the sink */
    virtual void EndPass( UInt64 now, CIDRNLinkMessageSink& sink ) = 0;

    // acknowledgement

    /** Whether an acknowledgement has to leave now, with a packet of its own if there is no other */
    virtual bool IsAckDue( UInt64 now ) const = 0;

    /** When an acknowledgement is due, DRN_TIME_NEVER = nothing to acknowledge */
    virtual UInt64 GetNextAckTime( void ) const = 0;

    /** For the sender: fills ackSequence, ackBits, echoTime and echoHold of a packet that leaves */
    virtual void FillHeader( UInt64 now, CDRNPacketHeader& header ) const = 0;

    /**
     *  For the sender: the bytes of the message DRN_LINK_ACK_RANGES for a packet that leaves now, 0 = the header says it all,
     *  or the peer does not know the message
     */
    virtual UInt32 GetAckRangesSize( UInt64 now ) = 0;

    /** For the sender: writes that message. Called right after GetAckRangesSize() with the same time */
    virtual void WriteAckRanges( UInt64 now, CDRNWireWriter& writer ) = 0;

    /** For the sender: a packet with the acknowledgements left */
    virtual void OnAckSent( UInt64 now ) = 0;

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
