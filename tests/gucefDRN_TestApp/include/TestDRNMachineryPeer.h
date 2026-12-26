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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNMACHINERYPEER_H
#define GUCEF_DRN_TESTAPP_TESTDRNMACHINERYPEER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#include "TestDRNSimulatedBottleneck.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;

/**
 *  One end of a link of which both halves come from a machinery, over a CSimulatedBottleneck: what a link does for them,
 *  without handshake and packet protection. Sends numbered messages, publishes a grid and holds a replica of one, and
 *  checks what arrives.
 */
class CMachineryPeer : public DRN::CIDRNLinkMessageSink
{
    public:

    CMachineryPeer( void );

    virtual ~CMachineryPeer();

    /** @param outgoing where its packets go, not owned */
    bool Start( UInt64 now, const DRN::CDRNLinkPlan& plan, CSimulatedBottleneck& outgoing, UInt32 flow );

    DRN::CIDRNLinkSender& GetSender( void );
    DRN::CIDRNLinkReceiver& GetReceiver( void );

    /** A message with the next number of its lane; the other end checks number and content. @param size at least 4 */
    bool SendNumbered( UInt64 now, UInt8 lane, UInt8 sendClass, UInt32 size );

    /** The store is published to the other end whenever the link may send */
    void Publish( const DRN::CIDRNGridStorePtr& store, DRN::TDRNGridFormat format );

    /** What the other end publishes goes into the store */
    void Subscribe( const DRN::CIDRNGridStorePtr& store, DRN::TDRNGridFormat format );

    void Receive( UInt64 now, const CSimulatedPacket& packet );

    /** Everything a link does once per pass, after the packets that arrived */
    void Pass( UInt64 now );

    /** When the next pass is due at the latest */
    UInt64 GetNextTime( UInt64 now ) const;

    /** Nothing waits, nothing is on its way and the subscriber has every change */
    bool IsQuiet( void ) const;

    /** Of a lane, each message once */
    UInt32 GetReceivedCount( UInt8 lane ) const;

    UInt32 GetDeltasSent( void ) const;
    UInt32 GetDeltasLost( void ) const;

    /** What went wrong first, empty = nothing */
    const char* GetError( void ) const;

    virtual bool OnLinkMessage( const DRN::CDRNMessageView& message ) GUCEF_VIRTUAL_OVERRIDE;

    /** Most messages per lane one run can have */
    static const UInt32 MaxNumbered = 4096;

    private:

    class CDelta
    {
        public:
        UInt32 sequence;
        UInt64 sendTime;
    };

    CMachineryPeer( const CMachineryPeer& src );
    CMachineryPeer& operator=( const CMachineryPeer& src );

    void SetError( const char* error );
    void WriteDeltas( UInt64 now );
    void SettleDeltas( UInt64 now, const DRN::CDRNAckRanges* arrived );
    bool TakeNumbered( const DRN::CDRNMessageView& message );
    bool TakeDelta( const DRN::CDRNMessageView& message, bool reliable );

    DRN::CIDRNLinkSenderPtr m_sender;
    DRN::CIDRNLinkReceiverPtr m_receiver;
    DRN::CDRNLatencyMeter m_meter;
    CSimulatedBottleneck* m_outgoing;
    UInt32 m_flow;
    UInt64 m_linkEpoch;
    UInt32 m_maxPacketSize;
    UInt64 m_now;
    const char* m_error;

    UInt32 m_nextNumber[ DRN::DRN_LANE_COUNT ];
    UInt32 m_receivedCount[ DRN::DRN_LANE_COUNT ];
    GUCEF::vector< UInt8 > m_received[ DRN::DRN_LANE_COUNT ];
    CORE::CDynamicBuffer m_payload;

    DRN::CIDRNGridStorePtr m_published;
    DRN::TDRNGridFormat m_publishedFormat;
    UInt32 m_subscriber;
    UInt32 m_deltaSequence;
    GUCEF::vector< CDelta > m_deltas;       /**< on their way */
    UInt32 m_deltasSent;
    UInt32 m_deltasLost;

    DRN::CIDRNGridStorePtr m_replica;
    DRN::TDRNGridFormat m_replicaFormat;
    DRN::CDRNAckRanges m_deltasReceived;
    bool m_deltaAckDue;
    GUCEF::vector< UInt32 > m_changed;
};

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNMACHINERYPEER_H ? */
