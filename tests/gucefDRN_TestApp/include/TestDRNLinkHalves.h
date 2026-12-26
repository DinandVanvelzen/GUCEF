/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H
#define GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;

/**
 *  The sender and the receiver of a machinery together, for tests that drive them by hand in times of their own. The times
 *  are those of the link clock. What a link gives its halves by its plan and its latency meter is given per call.
 */
class CLinkHalves
{
    public:

    /**
     *  As after Reset( true, 0, 1 )
     *  @param controller of the plan. With "none" a packet leaves whenever it is built, whatever the path does
     */
    CLinkHalves( const CORE::CString& controller = DRN::CDRNNoController::ControllerName );

    ~CLinkHalves();

    /**
     *  @param transportIsReliable the channel never loses or reorders
     *  @param maxPacketSize the datagram budget, 0 for stream channels
     *  @param firstSequence the sequence of the first packet sent, never 0
     */
    void Reset( bool transportIsReliable, UInt32 maxPacketSize, UInt32 firstSequence );

    DRN::CIDRNLinkSender& GetSender( void );
    DRN::CIDRNLinkReceiver& GetReceiver( void );

    bool QueueMessage( UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* part1, UInt32 size1, const void* part2, UInt32 size2,
                       UInt8 packetKind = DRN::DRN_PACKETKIND_AEAD );
    bool BuildPacket( UInt64 now, bool force, const UInt8*& packet, UInt32& packetSize );
    bool BuildPacket( UInt64 now, bool force, const UInt8*& packet, UInt32& packetSize, UInt8& packetKind );

    /** @param maxRto what the time grows to, 2 seconds is all a sender has; 0 = it does not grow */
    void CheckRetransmits( UInt64 now, UInt64 rto, UInt64 maxRto = 0 );

    /** @param lossDelay after which a packet that is not acknowledged while a later one is, counts as lost: at least 2000 */
    DRN::CDRNLinkReliability::TPacketResult ProcessPacket( const UInt8* data                 ,
                                                           UInt32 size                       ,
                                                           UInt64 now                        ,
                                                           UInt64 lossDelay                  ,
                                                           DRN::CIDRNLinkMessageSink& sink   ,
                                                           DRN::CDRNPacketHeader& header     ,
                                                           UInt32& lostBefore                ,
                                                           UInt8 packetKind = DRN::DRN_PACKETKIND_AEAD );
    DRN::CDRNLinkReliability::TPacketResult ProcessPlainPacket( const UInt8* data, UInt32 size, DRN::CIDRNLinkMessageSink& sink, UInt32& refused );
    bool IsAckOwed( void ) const;
    bool IsAckDue( UInt64 now, UInt64 ackDelay, UInt32 ackEveryPackets );
    void SetPreAuthRestricted( bool restricted );
    void SetReceiveLimits( UInt32 maxMessageSize, UInt32 maxFragmentGroups, UInt32 maxFragmentBytes );
    DRN::CDRNLinkReliability::TLimitViolation GetLimitViolation( void ) const;
    UInt32 GetOpenFragmentGroups( void ) const;
    UInt32 GetOpenFragmentBytes( void ) const;
    UInt32 GetUnackedCount( void ) const;
    UInt32 GetNextSequence( void ) const;
    DRN::CDRNLinkStats GetStats( void ) const;

    private:

    /** Says what it is told */
    class CGivenMeter : public DRN::CIDRNLatencyMeter
    {
        public:

        DRN::CDRNLatencyInfo given;

        CGivenMeter( void );
        virtual ~CGivenMeter();
        virtual void OnPacketSent( UInt32 sequence, UInt64 localSendTime, UInt32 packetSize ) GUCEF_VIRTUAL_OVERRIDE;
        virtual void OnPacketReceived( const DRN::CDRNPacketHeader& header, UInt64 localReceiveTime, UInt32 lostBefore ) GUCEF_VIRTUAL_OVERRIDE;
        virtual void GetLatencyInfo( DRN::CDRNLatencyInfo& info ) const GUCEF_VIRTUAL_OVERRIDE;
        virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;
    };

    CLinkHalves( const CLinkHalves& src );
    CLinkHalves& operator=( const CLinkHalves& src );

    DRN::CDRNLinkPlan m_plan;
    CGivenMeter m_meter;
    DRN::CIDRNLinkSenderPtr m_sender;
    DRN::CIDRNLinkReceiverPtr m_receiver;
};

/*-------------------------------------------------------------------------*/

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNLINKHALVES_H ? */
