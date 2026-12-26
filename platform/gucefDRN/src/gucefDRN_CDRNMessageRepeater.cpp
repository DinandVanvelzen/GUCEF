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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

#include "gucefDRN_CDRNMessageRepeater.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNMessageRepeater::CKnownPacket::CKnownPacket( void )
    : sequence( 0 )
    , received( false )
    , repeatedBits( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNMessageRepeater::CDRNMessageRepeater( void )
    : m_copies( 0 )
    , m_maxPayload( DefaultMaxPayload )
    , m_newest( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNMessageRepeater::~CDRNMessageRepeater()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNMessageRepeater::Reset( UInt32 copies, UInt32 maxPayload )
{GUCEF_TRACE;

    m_copies = copies;
    m_maxPayload = maxPayload;
    for ( UInt32 i=0; i<KnownPacketCount; ++i )
        m_known[ i ] = CKnownPacket();
    m_newest = 0;
}

/*-------------------------------------------------------------------------*/

void
CDRNMessageRepeater::OnSent( UInt32 /* packetSequence */, const CDRNMessageView& /* message */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNMessageRepeater::WriteNext( UInt32 /* packetSequence */, UInt32 /* maxBytes */, CDRNWireWriter& /* writer */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

CDRNMessageRepeater::CKnownPacket&
CDRNMessageRepeater::GetKnownPacket( UInt32 sequence )
{GUCEF_TRACE;

    if ( 0 == m_newest || DRNIsNewerSequence( sequence, m_newest ) )
        m_newest = sequence;
    CKnownPacket& packet = m_known[ sequence % KnownPacketCount ];
    if ( packet.sequence != sequence )
    {
        packet.sequence = sequence;
        packet.received = false;
        packet.repeatedBits = 0;
    }
    return packet;
}

/*-------------------------------------------------------------------------*/

void
CDRNMessageRepeater::OnPacketReceived( UInt32 packetSequence )
{GUCEF_TRACE;

    if ( 0 == m_newest || DRNIsNewerSequence( packetSequence, m_newest ) || m_newest - packetSequence < KnownPacketCount )
        GetKnownPacket( packetSequence ).received = true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMessageRepeater::Read( CDRNWireReader& reader, bool& isNew, CDRNMessageView& message )
{GUCEF_TRACE;

    isNew = false;
    UInt32 sequence = 0;
    UInt8 index = 0;
    if ( !reader.ReadVarUInt32( sequence ) || !reader.ReadUInt8( index ) || !reader.ReadUInt8( message.lane ) ||
         !reader.ReadUInt8( message.msgClass ) || !reader.ReadVarUInt32( message.opcode ) )
        return false;
    if ( 0 == sequence || index >= MaxMessagesPerPacket || DRNIsReliableLane( message.lane ) || message.lane >= DRN_LANE_COUNT )
        return false;
    message.laneSequence = 0;
    message.payload = reader.GetCurrentPtr();
    message.payloadSize = reader.GetRemaining();
    reader.SkipBytes( message.payloadSize );

    // older than what is remembered: whether it was delivered is not known
    if ( 0 != m_newest && !DRNIsNewerSequence( sequence, m_newest ) && m_newest - sequence >= KnownPacketCount )
        return true;
    CKnownPacket& packet = GetKnownPacket( sequence );
    UInt32 bit = (UInt32) 1 << index;
    isNew = !packet.received && 0 == ( packet.repeatedBits & bit );
    packet.repeatedBits |= bit;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
