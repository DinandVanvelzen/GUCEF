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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNMACHINERYPEER_H
#include "TestDRNMachineryPeer.h"
#define GUCEF_DRN_TESTAPP_TESTDRNMACHINERYPEER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNMACHINERYPEER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

/** A delta that nobody acknowledges for this long is lost */
static const UInt64 DeltaTimeoutUs = 400000;

/*-------------------------------------------------------------------------*/

CMachineryPeer::CMachineryPeer( void )
    : DRN::CIDRNLinkMessageSink()
    , m_sender()
    , m_receiver()
    , m_meter()
    , m_outgoing( GUCEF_NULL )
    , m_flow( 0 )
    , m_linkEpoch( 0 )
    , m_maxPacketSize( 0 )
    , m_now( 0 )
    , m_error( "" )
    , m_payload()
    , m_published()
    , m_publishedFormat( DRN::DRN_GRIDFORMAT_VALUES )
    , m_subscriber( 0 )
    , m_deltaSequence( 0 )
    , m_deltas()
    , m_deltasSent( 0 )
    , m_deltasLost( 0 )
    , m_replica()
    , m_replicaFormat( DRN::DRN_GRIDFORMAT_VALUES )
    , m_deltasReceived()
    , m_deltaAckDue( false )
    , m_changed()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN::DRN_LANE_COUNT; ++i )
    {
        m_nextNumber[ i ] = 0;
        m_receivedCount[ i ] = 0;
        m_received[ i ].resize( MaxNumbered, 0 );
    }
}

/*-------------------------------------------------------------------------*/

CMachineryPeer::~CMachineryPeer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMachineryPeer::Start( UInt64 now, const DRN::CDRNLinkPlan& plan, CSimulatedBottleneck& outgoing, UInt32 flow )
{GUCEF_TRACE;

    DRN::CIDRNMachineryPtr machinery( DRN::CDRNGlobal::Instance()->GetMachineryFactory().Create( plan.m_machinery ) );
    if ( machinery.IsNULL() )
        return false;
    m_sender = machinery->CreateLinkSender( plan );
    m_receiver = machinery->CreateLinkReceiver( plan );
    m_outgoing = &outgoing;
    m_flow = flow;
    m_maxPacketSize = plan.m_maxPacketSize;
    m_now = now;
    if ( m_sender.IsNULL() || m_receiver.IsNULL() || !m_sender->Reset( now, now, plan, *m_receiver, m_meter ) )
        return false;
    m_sender->SetOperational( true );
    m_linkEpoch = now;
    m_receiver->Reset( now, plan, *m_sender );
    return true;
}

/*-------------------------------------------------------------------------*/

DRN::CIDRNLinkSender&
CMachineryPeer::GetSender( void )
{GUCEF_TRACE;

    return *m_sender;
}

/*-------------------------------------------------------------------------*/

DRN::CIDRNLinkReceiver&
CMachineryPeer::GetReceiver( void )
{GUCEF_TRACE;

    return *m_receiver;
}

/*-------------------------------------------------------------------------*/

void
CMachineryPeer::SetError( const char* error )
{GUCEF_TRACE;

    if ( 0 == m_error[ 0 ] )
        m_error = error;
}

/*-------------------------------------------------------------------------*/

bool
CMachineryPeer::SendNumbered( UInt64 now, UInt8 lane, UInt8 sendClass, UInt32 size )
{GUCEF_TRACE;

    UInt32 number = m_nextNumber[ lane ];
    DRN::CDRNWireWriter writer( m_payload );
    writer.WriteUInt32( number );
    for ( UInt32 i=4; i<size; ++i )
        writer.WriteUInt8( (UInt8) ( number * 31 + i ) );
    DRN::CDRNOutgoingMessage message( lane, DRN::DRN_MSGCLASS_APP, DRN::DRN_APP_MESSAGE, sendClass, m_payload.GetConstBufferPtr(), size );
    if ( number >= MaxNumbered || !m_sender->QueueMessage( message ) )
        return false;
    ++m_nextNumber[ lane ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMachineryPeer::Publish( const DRN::CIDRNGridStorePtr& store, DRN::TDRNGridFormat format )
{GUCEF_TRACE;

    m_published = store;
    m_publishedFormat = format;
    m_subscriber = m_published->AddSubscriber( format );
}

/*-------------------------------------------------------------------------*/

void
CMachineryPeer::Subscribe( const DRN::CIDRNGridStorePtr& store, DRN::TDRNGridFormat format )
{GUCEF_TRACE;

    m_replica = store;
    m_replicaFormat = format;
}

/*-------------------------------------------------------------------------*/

bool
CMachineryPeer::TakeNumbered( const DRN::CDRNMessageView& message )
{GUCEF_TRACE;

    DRN::CDRNWireReader reader( message.payload, message.payloadSize );
    UInt32 number = 0;
    if ( !reader.ReadUInt32( number ) || number >= MaxNumbered )
    {
        SetError( "a message without a valid number" );
        return false;
    }
    for ( UInt32 i=4; i<message.payloadSize; ++i )
        if ( message.payload[ i ] != (UInt8) ( number * 31 + i ) )
            SetError( "a message with other content than was sent" );
    if ( 0 != m_received[ message.lane ][ number ] )
        SetError( "a message was delivered twice" );
    if ( DRN::DRN_LANE_RELIABLE_ORDERED == message.lane && number != m_receivedCount[ message.lane ] )
        SetError( "a message was delivered out of order" );
    m_received[ message.lane ][ number ] = 1;
    ++m_receivedCount[ message.lane ];
    return true;
}

/*-------------------------------------------------------------------------*/

/** delta := varint sequence, the body the store writes */
bool
CMachineryPeer::TakeDelta( const DRN::CDRNMessageView& message, bool reliable )
{GUCEF_TRACE;

    DRN::CDRNWireReader reader( message.payload, message.payloadSize );
    UInt32 sequence = 0;
    if ( m_replica.IsNULL() || !reader.ReadVarUInt32( sequence ) )
    {
        SetError( "a delta that cannot be read" );
        return false;
    }
    m_changed.clear();
    if ( !m_replica->ReadChanges( reader, m_replicaFormat, sequence, reliable, reliable ? DRN::DRN_GRIDREVISIONS_NAMED : DRN::DRN_GRIDREVISIONS_NONE, 1, m_changed ) || 0 != reader.GetRemaining() )
    {
        SetError( "the store does not take the body of a delta" );
        return false;
    }
    if ( !reliable )
    {
        m_deltasReceived.Insert( sequence );
        m_deltaAckDue = true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMachineryPeer::OnLinkMessage( const DRN::CDRNMessageView& message )
{GUCEF_TRACE;

    if ( DRN::DRN_MSGCLASS_APP == message.msgClass )
        return TakeNumbered( message );
    if ( DRN::DRN_MSGCLASS_REPL == message.msgClass && DRN::DRN_REPL_GRID_DELTA == message.opcode )
        return TakeDelta( message, DRN::DRNIsReliableLane( message.lane ) );
    if ( DRN::DRN_MSGCLASS_REPL == message.msgClass && DRN::DRN_REPL_GRID_ACK == message.opcode )
    {
        DRN::CDRNWireReader reader( message.payload, message.payloadSize );
        DRN::CDRNAckRanges arrived;
        if ( !arrived.Read( reader ) )
            SetError( "an acknowledgement of deltas that cannot be read" );
        else
            SettleDeltas( m_now, &arrived );
        return true;
    }
    SetError( "a message that nobody sent" );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CMachineryPeer::Receive( UInt64 now, const CSimulatedPacket& packet )
{GUCEF_TRACE;

    m_now = now;
    DRN::CDRNPacketHeader header;
    UInt32 lostBefore = 0;
    UInt32 refused = 0;
    DRN::CDRNLinkReliability::TPacketResult result = m_receiver->ProcessPacket( now, packet.GetData(), packet.GetSize(), packet.packetKind, *this, header, lostBefore, refused );
    if ( DRN::CDRNLinkReliability::PACKET_ACCEPTED == result )
        m_meter.OnPacketReceived( header, now - m_linkEpoch, lostBefore );
    if ( DRN::CDRNLinkReliability::PACKET_ACCEPTED != result && DRN::CDRNLinkReliability::PACKET_WINDOW_FULL != result )
        SetError( "a packet was refused" );
}

/*-------------------------------------------------------------------------*/

/** Which deltas arrived and which are lost: three later ones arrived, or the time is up */
void
CMachineryPeer::SettleDeltas( UInt64 now, const DRN::CDRNAckRanges* arrived )
{GUCEF_TRACE;

    size_t kept = 0;
    for ( size_t i=0; i<m_deltas.size(); ++i )
    {
        const CDelta delta = m_deltas[ i ];
        bool isThere = GUCEF_NULL != arrived && arrived->Contains( delta.sequence );
        bool isLost = !isThere && ( now >= delta.sendTime + DeltaTimeoutUs ||
                                    ( GUCEF_NULL != arrived && DRN::DRNIsNewerSequence( arrived->GetNewest(), delta.sequence + 2 ) ) );
        if ( !isThere && !isLost )
        {
            m_deltas[ kept++ ] = delta;
            continue;
        }
        m_published->OnDelta( m_subscriber, delta.sequence, isThere );
        if ( isLost )
            ++m_deltasLost;
    }
    m_deltas.resize( kept );
}

/*-------------------------------------------------------------------------*/

void
CMachineryPeer::WriteDeltas( UInt64 now )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<2; ++i )
    {
        bool reliable = 0 == i;
        UInt8 sendClass = reliable ? DRN::DRN_SENDCLASS_INTERACTIVE : DRN::DRN_SENDCLASS_STATE;
        while ( m_published->HasChanges( m_subscriber, reliable ) )
        {
            UInt32 allowance = m_sender->GetSendAllowance( now, sendClass );
            if ( allowance < 64 )
                break;
            UInt32 sequence = m_deltaSequence + 1;
            DRN::CDRNWireWriter writer( m_payload );
            writer.WriteVarUInt32( sequence );
            if ( 0 == m_published->WriteChanges( m_subscriber, now, sequence, reliable, allowance - writer.GetOffset(), writer ) )
                break;
            m_deltaSequence = sequence;
            DRN::CDRNOutgoingMessage message( reliable ? DRN::DRN_LANE_RELIABLE_ORDERED : DRN::DRN_LANE_UNRELIABLE ,
                                              DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_DELTA, sendClass, m_payload.GetConstBufferPtr(), writer.GetOffset() );
            if ( !m_sender->QueueMessage( message ) )
                SetError( "a delta within the allowance was not taken" );
            ++m_deltasSent;
            if ( reliable )
                m_published->OnDelta( m_subscriber, sequence, true );
            else
            {
                CDelta delta;
                delta.sequence = sequence;
                delta.sendTime = now;
                m_deltas.push_back( delta );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMachineryPeer::Pass( UInt64 now )
{GUCEF_TRACE;

    m_now = now;
    m_receiver->EndPass( now, *this );
    if ( !m_sender->Tick( now ) )
        SetError( "the sender gave the link up" );
    if ( m_deltaAckDue )
    {
        DRN::CDRNWireWriter writer( m_payload );
        m_deltasReceived.Write( writer );
        DRN::CDRNOutgoingMessage message( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_ACK, DRN::DRN_SENDCLASS_CONTROL, m_payload.GetConstBufferPtr(), writer.GetOffset() );
        m_sender->QueueMessage( message );
        m_deltaAckDue = false;
    }
    if ( !m_published.IsNULL() )
    {
        SettleDeltas( now, GUCEF_NULL );
        WriteDeltas( now );
    }

    const UInt8* packet = GUCEF_NULL;
    UInt32 size = 0;
    UInt8 kind = 0;
    while ( m_sender->BuildPacket( now, false, packet, size, kind ) )
    {
        if ( size > m_maxPacketSize )
            SetError( "a packet is larger than the path takes" );
        m_outgoing->Send( now, m_flow, packet, size, kind );
    }
    if ( m_receiver->IsAckDue( now ) )
    {
        if ( m_sender->BuildPacket( now, true, packet, size, kind ) )
            m_outgoing->Send( now, m_flow, packet, size, kind );
        else
            SetError( "a packet that was demanded was not built" );
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CMachineryPeer::GetNextTime( UInt64 now ) const
{GUCEF_TRACE;

    UInt64 next = m_sender->GetNextTime( now );
    UInt64 ack = m_receiver->GetNextAckTime();
    return ack < next ? ack : next;
}

/*-------------------------------------------------------------------------*/

bool
CMachineryPeer::IsQuiet( void ) const
{GUCEF_TRACE;

    if ( m_sender->HasQueuedOutput() || 0 != m_sender->GetUnackedCount() || 0 != m_sender->GetBytesInFlight() )
        return false;
    return m_published.IsNULL() ||
           ( m_deltas.empty() && !m_published->HasChanges( m_subscriber, false ) && !m_published->HasChanges( m_subscriber, true ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CMachineryPeer::GetReceivedCount( UInt8 lane ) const
{GUCEF_TRACE;

    return m_receivedCount[ lane ];
}

/*-------------------------------------------------------------------------*/

UInt32
CMachineryPeer::GetDeltasSent( void ) const
{GUCEF_TRACE;

    return m_deltasSent;
}

/*-------------------------------------------------------------------------*/

UInt32
CMachineryPeer::GetDeltasLost( void ) const
{GUCEF_TRACE;

    return m_deltasLost;
}

/*-------------------------------------------------------------------------*/

const char*
CMachineryPeer::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
