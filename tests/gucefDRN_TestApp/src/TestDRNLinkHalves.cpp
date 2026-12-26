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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "TestDRNLinkHalves.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

CLinkHalves::CGivenMeter::CGivenMeter( void )
    : DRN::CIDRNLatencyMeter()
    , given()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLinkHalves::CGivenMeter::~CGivenMeter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLinkHalves::CGivenMeter::OnPacketSent( UInt32 /* sequence */, UInt64 /* localSendTime */, UInt32 /* packetSize */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLinkHalves::CGivenMeter::OnPacketReceived( const DRN::CDRNPacketHeader& /* header */, UInt64 /* localReceiveTime */, UInt32 /* lostBefore */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLinkHalves::CGivenMeter::GetLatencyInfo( DRN::CDRNLatencyInfo& info ) const
{GUCEF_TRACE;

    info = given;
}

/*-------------------------------------------------------------------------*/

void
CLinkHalves::CGivenMeter::Reset( void )
{GUCEF_TRACE;

    given.Clear();
}

/*-------------------------------------------------------------------------*/

CLinkHalves::CLinkHalves( const CORE::CString& controller )
    : m_plan()
    , m_meter()
    , m_sender()
    , m_receiver()
{GUCEF_TRACE;

    m_plan.m_controller = controller;
    DRN::CIDRNMachineryPtr machinery( DRN::CDRNGlobal::Instance()->GetMachineryFactory().Create( m_plan.m_machinery ) );
    m_sender = machinery->CreateLinkSender( m_plan );
    m_receiver = machinery->CreateLinkReceiver( m_plan );
    Reset( true, 0, 1 );
}

/*-------------------------------------------------------------------------*/

CLinkHalves::~CLinkHalves()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLinkHalves::Reset( bool transportIsReliable, UInt32 maxPacketSize, UInt32 firstSequence )
{GUCEF_TRACE;

    m_plan.m_transportIsReliable = transportIsReliable;
    m_plan.m_maxPacketSize = maxPacketSize;
    m_plan.m_firstSequence = firstSequence;
    m_meter.Reset();
    m_receiver->Reset( 0, m_plan, *m_sender );
    m_sender->Reset( 0, 0, m_plan, *m_receiver, m_meter );
}

/*-------------------------------------------------------------------------*/

DRN::CIDRNLinkSender&
CLinkHalves::GetSender( void )
{GUCEF_TRACE;

    return *m_sender;
}

/*-------------------------------------------------------------------------*/

DRN::CIDRNLinkReceiver&
CLinkHalves::GetReceiver( void )
{GUCEF_TRACE;

    return *m_receiver;
}

/*-------------------------------------------------------------------------*/

bool
CLinkHalves::QueueMessage( UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* part1, UInt32 size1, const void* part2, UInt32 size2, UInt8 packetKind )
{GUCEF_TRACE;

    DRN::CDRNOutgoingMessage message( lane, msgClass, opcode, DRN::DRN_SENDCLASS_INTERACTIVE, part1, size1 );
    message.m_packetKind = packetKind;
    message.m_part2 = part2;
    message.m_size2 = size2;
    return m_sender->QueueMessage( message );
}

/*-------------------------------------------------------------------------*/

bool
CLinkHalves::BuildPacket( UInt64 now, bool force, const UInt8*& packet, UInt32& packetSize )
{GUCEF_TRACE;

    UInt8 packetKind = DRN::DRN_PACKETKIND_AEAD;
    return m_sender->BuildPacket( now, force, packet, packetSize, packetKind );
}

/*-------------------------------------------------------------------------*/

bool
CLinkHalves::BuildPacket( UInt64 now, bool force, const UInt8*& packet, UInt32& packetSize, UInt8& packetKind )
{GUCEF_TRACE;

    return m_sender->BuildPacket( now, force, packet, packetSize, packetKind );
}

/*-------------------------------------------------------------------------*/

void
CLinkHalves::CheckRetransmits( UInt64 now, UInt64 rto, UInt64 maxRto )
{GUCEF_TRACE;

    // a round trip that takes nothing leaves the minimum of the plan
    m_plan.m_minRetransmitTimeoutUs = (UInt32) rto;
    m_meter.given.sampleCount = 1;
    m_meter.given.smoothedRtt = 0;
    m_sender->ApplyPlan( m_plan );
    m_sender->SetOperational( 0 != maxRto );
    m_sender->Tick( now );
}

/*-------------------------------------------------------------------------*/

DRN::CDRNLinkReliability::TPacketResult
CLinkHalves::ProcessPacket( const UInt8* data                 ,
                            UInt32 size                       ,
                            UInt64 now                        ,
                            UInt64 lossDelay                  ,
                            DRN::CIDRNLinkMessageSink& sink   ,
                            DRN::CDRNPacketHeader& header     ,
                            UInt32& lostBefore                ,
                            UInt8 packetKind                  )
{GUCEF_TRACE;

    m_meter.given.sampleCount = 1;
    m_meter.given.smoothedRtt = (UInt32) ( lossDelay - 2000 );
    UInt32 refused = 0;
    return m_receiver->ProcessPacket( now, data, size, packetKind, sink, header, lostBefore, refused );
}

/*-------------------------------------------------------------------------*/

DRN::CDRNLinkReliability::TPacketResult
CLinkHalves::ProcessPlainPacket( const UInt8* data, UInt32 size, DRN::CIDRNLinkMessageSink& sink, UInt32& refused )
{GUCEF_TRACE;

    DRN::CDRNPacketHeader header;
    UInt32 lostBefore = 0;
    return m_receiver->ProcessPacket( 0, data, size, DRN::DRN_PACKETKIND_PLAIN, sink, header, lostBefore, refused );
}

/*-------------------------------------------------------------------------*/

bool
CLinkHalves::IsAckOwed( void ) const
{GUCEF_TRACE;

    return m_receiver->IsAckOwed();
}

/*-------------------------------------------------------------------------*/

bool
CLinkHalves::IsAckDue( UInt64 now, UInt64 ackDelay, UInt32 ackEveryPackets )
{GUCEF_TRACE;

    m_plan.m_ackDelayUs = (UInt32) ackDelay;
    m_plan.m_ackEveryPackets = ackEveryPackets;
    m_receiver->ApplyPlan( m_plan );
    return m_receiver->IsAckDue( now );
}

/*-------------------------------------------------------------------------*/

void
CLinkHalves::SetPreAuthRestricted( bool restricted )
{GUCEF_TRACE;

    m_receiver->SetPreAuthRestricted( restricted );
}

/*-------------------------------------------------------------------------*/

void
CLinkHalves::SetReceiveLimits( UInt32 maxMessageSize, UInt32 maxFragmentGroups, UInt32 maxFragmentBytes )
{GUCEF_TRACE;

    m_receiver->SetReceiveLimits( maxMessageSize, maxFragmentGroups, maxFragmentBytes );
}

/*-------------------------------------------------------------------------*/

DRN::CDRNLinkReliability::TLimitViolation
CLinkHalves::GetLimitViolation( void ) const
{GUCEF_TRACE;

    return m_receiver->GetLimitViolation();
}

/*-------------------------------------------------------------------------*/

UInt32
CLinkHalves::GetOpenFragmentGroups( void ) const
{GUCEF_TRACE;

    return m_receiver->GetOpenFragmentGroups();
}

/*-------------------------------------------------------------------------*/

UInt32
CLinkHalves::GetOpenFragmentBytes( void ) const
{GUCEF_TRACE;

    return m_receiver->GetOpenFragmentBytes();
}

/*-------------------------------------------------------------------------*/

UInt32
CLinkHalves::GetUnackedCount( void ) const
{GUCEF_TRACE;

    return m_sender->GetUnackedCount();
}

/*-------------------------------------------------------------------------*/

UInt32
CLinkHalves::GetNextSequence( void ) const
{GUCEF_TRACE;

    return m_sender->GetNextSequence();
}

/*-------------------------------------------------------------------------*/

DRN::CDRNLinkStats
CLinkHalves::GetStats( void ) const
{GUCEF_TRACE;

    DRN::CDRNLinkStats stats;
    m_sender->AddStats( stats );
    m_receiver->AddStats( stats );
    return stats;
}

/*-------------------------------------------------------------------------*/

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
