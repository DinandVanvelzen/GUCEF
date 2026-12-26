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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRELAYTARGET_H
#include "FuzzDRNRelayTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNRELAYTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRELAYTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H
#include "FuzzDRNLinkPair.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#include "FuzzDRNGuard.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#include "FuzzDRNReport.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGECOUNTER_H
#include "FuzzDRNMessageCounter.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGECOUNTER_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGECOUNTER_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

static const UInt8 RelayRecordToService = 0x01;

static const UInt32 MaxRelayRecords = 32;

/*-------------------------------------------------------------------------*/

CFuzzDRNRelayTarget::CFuzzDRNRelayTarget( void )
    : CFuzzDRNTarget( "relay", "relay messages, at the service and at a client of it" )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNRelayTarget::Run( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    CFuzzDRNLinkPair pair;
    if ( !pair.Start( false, true ) || !pair.WaitForLink() )
        CFuzzDRNReport::Fail( "relay: no link without an input" );
    pair.Step( 3 );

    // the connecting node is a client: it binds, so that it has a binding that reads what the service says
    pair.GetNode( false ).BindAtRelay( DRN::CDRNEndpoint( "fuzz://127.0.0.1:1500" ), "realm" );
    pair.Step( 20 );

    CFuzzDRNGuard::Begin();
    CFuzzDRNInput input( data, size );
    for ( UInt32 n=0; n<MaxRelayRecords && !input.IsAtEnd(); ++n )
    {
        UInt8 flags = input.ReadByte();
        UInt8 opcode = input.ReadByte();
        UInt32 payloadSize = 0;
        const UInt8* payload = input.ReadBlock( payloadSize );
        DRN::TDRNPeerLinkVector links;
        pair.GetNode( 0 == ( flags & RelayRecordToService ) ).GetLinks( links );
        for ( size_t i=0; i<links.size(); ++i )
        {
            if ( !links[ i ]->IsOperational() )
                continue;
            links[ i ]->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_RELAY, opcode, payload, payloadSize );
            links[ i ]->Flush();
            break;
        }
        pair.Step( 2 );
    }
    pair.Step( 6 );
    CFuzzDRNGuard::End( GetName() );

    if ( !pair.CanStillConnect() )
        CFuzzDRNReport::Fail( "relay: the service node takes no further connect" );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNRelayTarget::MakeSeeds( CFuzzDRNSeedWriter& seeds )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    for ( UInt32 i=0; i<5; ++i )
    {
        DRN::CDRNWireWriter writer( buffer );
        UInt8 flags = RelayRecordToService;
        UInt8 opcode = DRN::DRN_RELAY_BIND;
        switch ( i )
        {
            case 0: writer.WriteString( "realm2" ); writer.WriteVarUInt32( 0 ); writer.WriteString( "" ); break;
            case 1: opcode = DRN::DRN_RELAY_FORWARD; writer.WriteVarUInt32( 1 ); writer.WriteSizedBytes( "payload", 7 ); break;
            case 2: opcode = DRN::DRN_RELAY_UNBIND; writer.WriteString( "realm" ); break;
            case 3: flags = 0; writer.WriteVarUInt32( 0 ); writer.WriteVarUInt32( 7 ); writer.WriteString( "realm" ); break;
            default: flags = 0; opcode = DRN::DRN_RELAY_FORWARD; writer.WriteVarUInt32( 7 ); writer.WriteSizedBytes( "\xD4\x01payload", 9 ); break;
        }
        CFuzzDRNOutput output;
        output.WriteByte( flags );
        output.WriteByte( opcode );
        output.WriteBlock( buffer.GetConstBufferPtr(), writer.GetOffset() );
        seeds.Add( "relay" + CORE::UInt32ToString( i ), output );
    }
}

}; /* namespace DRNFUZZ */
