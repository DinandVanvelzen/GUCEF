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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLINKTARGET_H
#include "FuzzDRNLinkTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNLINKTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLINKTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H
#include "FuzzDRNLinkPair.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLINKPAIR_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#include "FuzzDRNNetwork.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNNETWORK_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#include "FuzzDRNEnvironment.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H ? */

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

// flags of a record of an input
static const UInt8 LinkRecordToAcceptor = 0x01;
static const UInt8 LinkRecordNextSequence = 0x02;     /**< the sequence of the header is replaced by the next one of the sender */
static const UInt8 LinkRecordStep = 0x04;             /**< time passes after it */

// flags of the first byte of an input
static const UInt8 LinkInputSecured = 0x01;

static const UInt32 MaxLinkRecords = 64;

/*-------------------------------------------------------------------------*/

CFuzzDRNLinkTarget::CFuzzDRNLinkTarget( void )
    : CFuzzDRNTarget( "link", "packets on an operational link: fragments, acknowledgements, ack wait, repeats" )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNLinkTarget::Run( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    CFuzzDRNInput input( data, size );
    bool secured = 0 != ( input.ReadByte() & LinkInputSecured ) && CFuzzDRNEnvironment::HasCrypto();

    CFuzzDRNLinkPair pair;
    if ( !pair.Start( secured ) || !pair.WaitForLink() )
        CFuzzDRNReport::Fail( "link: no link without an input" );
    pair.Step( 3 );

    CFuzzDRNGuard::Begin();
    UInt32 injected[ 2 ] = { 0, 0 };
    CORE::CDynamicBuffer rebuilt;
    for ( UInt32 n=0; n<MaxLinkRecords && !input.IsAtEnd(); ++n )
    {
        UInt8 flags = input.ReadByte();
        UInt32 packetSize = 0;
        const UInt8* packet = input.ReadBlock( packetSize );
        bool toAcceptor = 0 != ( flags & LinkRecordToAcceptor );
        CFuzzDRNChannel* channel = pair.GetChannel( toAcceptor );
        DRN::CDRNPeerLinkPtr sender = pair.GetLink( !toAcceptor );
        if ( GUCEF_NULL == channel || sender.IsNULL() )
            break;

        if ( 0 != ( flags & LinkRecordNextSequence ) )
        {
            DRN::CDRNWireReader reader( packet, packetSize );
            DRN::CDRNPacketHeader header;
            if ( DRN::CDRNPacketCodec::ReadHeader( reader, header ) )
            {
                header.sequence = sender->GetNextSequence() + injected[ toAcceptor ? 1 : 0 ]++;
                DRN::CDRNWireWriter writer( rebuilt );
                DRN::CDRNPacketCodec::WriteHeader( writer, header );
                writer.WriteBytes( packet + reader.GetPosition(), reader.GetRemaining() );
                packet = static_cast< const UInt8* >( rebuilt.GetConstBufferPtr() );
                packetSize = writer.GetOffset();
            }
        }
        if ( packetSize > 0 )
            channel->Inject( packet, packetSize );
        if ( 0 != ( flags & LinkRecordStep ) )
            pair.Step( 2 );
    }
    pair.Step( 8 );
    CFuzzDRNGuard::End( GetName() );

    if ( pair.IsOperational() )
    {
        // a valid message is still taken: on a protected link always, else when the input left the sequences of the lanes alone
        DRN::CDRNPeerLinkPtr from = pair.GetLink( false );
        DRN::CDRNPeerLinkPtr to = pair.GetLink( true );
        CFuzzDRNMessageCounter counter;
        counter.Watch( *to );
        bool arrived = false;
        for ( UInt32 i=0; i<200 && !arrived && pair.IsOperational(); ++i )
        {
            from->Send( DRN::DRN_LANE_UNRELIABLE, DRN::DRN_MSGCLASS_APP, DRN::DRN_APP_MESSAGE, "still", 5 );
            from->Flush();
            pair.Step();
            arrived = counter.GetCount( DRN::DRN_MSGCLASS_APP ) > 0;
        }
        if ( !arrived && secured )
            CFuzzDRNReport::Fail( "link: a protected link takes no valid message after the input" );
    }
    else
    if ( secured )
    {
        CFuzzDRNReport::Fail( "link: packets without the keys ended a protected link" );
    }
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNLinkTarget::MakeSeeds( CFuzzDRNSeedWriter& seeds )
{GUCEF_TRACE;

    TFuzzDRNPacketRecordVector packets;
    {
        CFuzzDRNLinkPair pair;
        if ( !pair.Start( false ) || !pair.WaitForLink() )
            return;
        CFuzzDRNNetwork::SetCapture( &packets );
        DRN::CDRNPeerLinkPtr connecting = pair.GetLink( false );
        DRN::CDRNPeerLinkPtr accepting = pair.GetLink( true );
        UInt8 large[ 6000 ];
        for ( UInt32 i=0; i<sizeof( large ); ++i )
            large[ i ] = (UInt8) i;
        for ( UInt8 lane=0; lane<DRN::DRN_LANE_COUNT; ++lane )
        {
            connecting->Send( lane, DRN::DRN_MSGCLASS_APP, DRN::DRN_APP_MESSAGE, "small", 5 );
            accepting->Send( lane, DRN::DRN_MSGCLASS_APP, DRN::DRN_APP_MESSAGE, "small", 5 );
        }
        connecting->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, DRN::DRN_APP_MESSAGE, large, sizeof( large ) );
        accepting->Send( DRN::DRN_LANE_RELIABLE_UNORDERED, DRN::DRN_MSGCLASS_APP, DRN::DRN_APP_MESSAGE, large, 3000 );
        pair.Step( 60 );
        CFuzzDRNNetwork::SetCapture( GUCEF_NULL );
    }

    CFuzzDRNOutput all;
    all.WriteByte( 0 );
    UInt32 count = 0;
    for ( size_t i=0; i<packets.size(); ++i )
    {
        CFuzzDRNOutput one;
        UInt8 flags = (UInt8) ( LinkRecordNextSequence | ( packets[ i ].fromAcceptor ? 0 : LinkRecordToAcceptor ) );
        one.WriteByte( 0 );
        one.WriteByte( flags );
        one.WriteBlock( packets[ i ].data.GetConstBufferPtr(), packets[ i ].data.GetDataSize() );
        seeds.Add( "packet" + CORE::UInt32ToString( (UInt32) i ), one );
        if ( count < MaxLinkRecords )
        {
            all.WriteByte( flags );
            all.WriteBlock( packets[ i ].data.GetConstBufferPtr(), packets[ i ].data.GetDataSize() );
            ++count;
        }
    }
    seeds.Add( "exchange", all );

    CFuzzDRNOutput secured;
    secured.WriteByte( LinkInputSecured );
    secured.WriteByte( LinkRecordToAcceptor );
    secured.WriteBlock( "\xD4\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F\x10\x11\x12\x13\x14", 21 );
    seeds.Add( "secured", secured );
}

}; /* namespace DRNFUZZ */
