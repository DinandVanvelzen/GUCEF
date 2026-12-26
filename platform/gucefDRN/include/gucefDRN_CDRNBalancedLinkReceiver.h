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

#ifndef GUCEF_DRN_CIDRNLINKRECEIVER_H
#include "gucefDRN_CIDRNLinkReceiver.h"
#define GUCEF_DRN_CIDRNLINKRECEIVER_H
#endif /* GUCEF_DRN_CIDRNLINKRECEIVER_H ? */

#ifndef GUCEF_DRN_CDRNACKRANGES_H
#include "gucefDRN_CDRNAckRanges.h"
#define GUCEF_DRN_CDRNACKRANGES_H
#endif /* GUCEF_DRN_CDRNACKRANGES_H ? */

#ifndef GUCEF_DRN_CDRNRECEIVEGROUPS_H
#include "gucefDRN_CDRNReceiveGroups.h"
#define GUCEF_DRN_CDRNRECEIVEGROUPS_H
#endif /* GUCEF_DRN_CDRNRECEIVEGROUPS_H ? */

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
 *  The receiving half of a link of the machinery "balanced". Messages go to the sink at once. Fragments are not joined: a
 *  packet with one is refused as malformed. Packets of kind PLAIN are counted and dropped.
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
                                                              UInt32& lostBefore            ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CDRNLinkReliability::TLimitViolation GetLimitViolation( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void EndPass( UInt64 now, CIDRNLinkMessageSink& sink ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsAckDue( UInt64 now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetNextAckTime( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void FillHeader( UInt64 now, CDRNPacketHeader& header ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetAckRangesSize( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteAckRanges( UInt64 now, CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnAckSent( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetOpenFragmentGroups( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetOpenFragmentBytes( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void AddStats( CDRNLinkStats& stats ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CDRNLinkReliability::TPacketResult Check( const CDRNWireReader& messages, UInt8 packetKind, bool& hasRanges, bool& wantsAck );
    bool Deliver( const CDRNMessageView& message, CIDRNLinkMessageSink& sink );
    bool TakeMessage( const CDRNMessageView& message, UInt32 sequence, CIDRNLinkMessageSink& sink );
    void SetAckDelay( UInt64 now );

    CDRNLinkPlan m_plan;
    CIDRNLinkSender* m_sender;
    bool m_preAuthRestricted;
    UInt32 m_maxMessageSize;
    CDRNLinkReliability::TLimitViolation m_limitViolation;
    CDRNSequenceWindow m_window;            /**< of packets */
    CDRNAckRanges m_received;
    CDRNAckRanges m_acknowledged;           /**< what the peer said last */
    CDRNReceiveGroups m_ordered;            /**< lane 0 */
    CDRNSequenceWindow m_unordered;         /**< lane 1 */
    bool m_anySequenced;                    /**< lane 2 */
    UInt32 m_newestSequenced;
    UInt64 m_newestSendTime;                /**< of the newest packet, as the peer wrote it */
    UInt64 m_newestReceiveTime;
    UInt32 m_plainReceived;
    UInt32 m_owedPackets;                   /**< packets that want an acknowledgement and have none yet */
    UInt64 m_owedSince;
    CORE::CDynamicBuffer m_rangesPayload;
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
