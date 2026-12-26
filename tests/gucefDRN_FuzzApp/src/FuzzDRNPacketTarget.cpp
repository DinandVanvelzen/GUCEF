/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#include <string.h>

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNPACKETTARGET_H
#include "FuzzDRNPacketTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNPACKETTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNPACKETTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#include "FuzzDRNReport.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

CFuzzDRNPacketTarget::CFuzzDRNPacketTarget( void )
    : CFuzzDRNTarget( "packet", "the packet header and the framing of the messages in a packet" )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNPacketTarget::Run( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    DRN::CDRNWireReader reader( data, size );
    DRN::CDRNPacketHeader header;
    if ( !DRN::CDRNPacketCodec::ReadHeader( reader, header ) )
        return;

    CORE::CDynamicBuffer again;
    DRN::CDRNWireWriter writer( again );
    DRN::CDRNPacketCodec::WriteHeader( writer, header );

    DRN::CDRNMessageView message;
    UInt32 messageCount = 0;
    while ( reader.GetRemaining() > 0 )
    {
        UInt32 before = reader.GetPosition();
        if ( !DRN::CDRNPacketCodec::ReadMessage( reader, message ) )
            return;
        if ( reader.GetPosition() <= before )
            CFuzzDRNReport::Fail( "packet: a message took no bytes" );
        if ( message.payloadSize > 0 && ( message.payload < data || message.payload + message.payloadSize > data + size ) )
            CFuzzDRNReport::Fail( "packet: a payload lies outside the packet" );

        DRN::CDRNWireWriter single( again );
        DRN::CDRNPacketCodec::WriteHeader( single, header );
        UInt32 headerSize = single.GetOffset();
        DRN::CDRNPacketCodec::WriteMessage( single, message.msgClass, message.opcode, message.lane, message.laneSequence, message.payload, message.payloadSize );
        if ( single.GetOffset() - headerSize != DRN::CDRNPacketCodec::GetMessageSize( message.opcode, message.lane, message.laneSequence, message.payloadSize ) )
            CFuzzDRNReport::Fail( "packet: the size said for a message is not the size it takes" );
        DRN::CDRNWireReader readAgain( again.GetConstBufferPtr(), single.GetOffset() );
        DRN::CDRNPacketHeader headerAgain;
        DRN::CDRNMessageView messageAgain;
        if ( !DRN::CDRNPacketCodec::ReadHeader( readAgain, headerAgain ) || !DRN::CDRNPacketCodec::ReadMessage( readAgain, messageAgain ) )
            CFuzzDRNReport::Fail( "packet: what was taken cannot be written and read again" );
        if ( headerAgain.sequence != header.sequence || headerAgain.ackSequence != header.ackSequence || headerAgain.ackBits != header.ackBits ||
             messageAgain.msgClass != message.msgClass || messageAgain.opcode != message.opcode || messageAgain.lane != message.lane ||
             messageAgain.payloadSize != message.payloadSize ||
             ( message.payloadSize > 0 && 0 != memcmp( messageAgain.payload, message.payload, message.payloadSize ) ) )
            CFuzzDRNReport::Fail( "packet: a message reads back as another one" );
        if ( ++messageCount > size )
            CFuzzDRNReport::Fail( "packet: more messages than bytes" );
    }
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNPacketTarget::MakeSeeds( CFuzzDRNSeedWriter& seeds )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    DRN::CDRNPacketHeader header;
    header.sequence = 7;
    header.sendTime = 123456;
    header.ackSequence = 3;
    header.ackBits = 5;
    header.echoTime = 100;
    header.echoHold = 10;
    DRN::CDRNPacketCodec::WriteHeader( writer, header );
    seeds.Add( "header", static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), writer.GetOffset() );
    for ( UInt8 lane=0; lane<DRN::DRN_LANE_COUNT; ++lane )
        DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_APP, DRN::DRN_APP_MESSAGE, lane, 5, "payload", 7 );
    DRN::CDRNPacketCodec::WriteMessage( writer, DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ECHO, DRN::DRN_LANE_UNRELIABLE, 0, "", 0 );
    seeds.Add( "messages", static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), writer.GetOffset() );
}

}; /* namespace DRNFUZZ */
