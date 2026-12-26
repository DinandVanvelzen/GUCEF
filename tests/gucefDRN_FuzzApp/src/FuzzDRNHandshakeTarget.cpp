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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNHANDSHAKETARGET_H
#include "FuzzDRNHandshakeTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNHANDSHAKETARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNHANDSHAKETARGET_H ? */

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

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

// flags of the first byte of an input, the bits above hold the number of steps of the valid handshake before it
static const UInt8 HandshakeInputSecured = 0x01;
static const UInt32 HandshakeStepShift = 1;
static const UInt32 HandshakeStepCount = 8;

static const UInt8 HandshakeRecordToAcceptor = 0x01;
static const UInt8 HandshakeRecordStep = 0x04;

static const UInt32 MaxHandshakeRecords = 16;

/*-------------------------------------------------------------------------*/

CFuzzDRNHandshakeTarget::CFuzzDRNHandshakeTarget( void )
    : CFuzzDRNTarget( "handshake", "packets at either end before and during authentication" )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNHandshakeTarget::Run( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    CFuzzDRNInput input( data, size );
    UInt8 mode = input.ReadByte();
    bool secured = 0 != ( mode & HandshakeInputSecured ) && CFuzzDRNEnvironment::HasCrypto();
    UInt32 steps = ( mode >> HandshakeStepShift ) % HandshakeStepCount;

    CFuzzDRNLinkPair pair;
    if ( !pair.Start( secured ) )
        CFuzzDRNReport::Fail( "handshake: no connect" );
    pair.Step( steps );

    CFuzzDRNGuard::Begin();
    for ( UInt32 n=0; n<MaxHandshakeRecords && !input.IsAtEnd(); ++n )
    {
        UInt8 flags = input.ReadByte();
        UInt32 packetSize = 0;
        const UInt8* packet = input.ReadBlock( packetSize );
        CFuzzDRNChannel* channel = pair.GetChannel( 0 != ( flags & HandshakeRecordToAcceptor ) );
        if ( GUCEF_NULL != channel && packetSize > 0 )
            channel->Inject( packet, packetSize );
        if ( 0 != ( flags & HandshakeRecordStep ) )
            pair.Step();
    }
    pair.Step( 12 );
    CFuzzDRNGuard::End( GetName() );

    // whatever became of this link, the accepting node takes the next one
    if ( !pair.CanStillConnect() )
        CFuzzDRNReport::Fail( "handshake: the accepting node takes no further connect" );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNHandshakeTarget::MakeSeeds( CFuzzDRNSeedWriter& seeds )
{GUCEF_TRACE;

    for ( UInt32 secured=0; secured<2; ++secured )
    {
        if ( 1 == secured && !CFuzzDRNEnvironment::HasCrypto() )
            break;
        TFuzzDRNPacketRecordVector packets;
        {
            CFuzzDRNLinkPair pair;
            CFuzzDRNNetwork::SetCapture( &packets );
            if ( !pair.Start( 1 == secured ) || !pair.WaitForLink() )
                return;
            pair.Step( 3 );
            CFuzzDRNNetwork::SetCapture( GUCEF_NULL );
        }
        for ( size_t i=0; i<packets.size() && i<6; ++i )
        {
            for ( UInt32 steps=0; steps<HandshakeStepCount; steps+=2 )
            {
                CFuzzDRNOutput output;
                output.WriteByte( (UInt8) ( secured | ( steps << HandshakeStepShift ) ) );
                output.WriteByte( (UInt8) ( ( packets[ i ].fromAcceptor ? 0 : HandshakeRecordToAcceptor ) | HandshakeRecordStep ) );
                output.WriteBlock( packets[ i ].data.GetConstBufferPtr(), packets[ i ].data.GetDataSize() );
                seeds.Add( CORE::CString( 1 == secured ? "secured" : "open" ) + "_packet" + CORE::UInt32ToString( (UInt32) i ) + "_step" + CORE::UInt32ToString( steps ), output );
            }
        }
    }
}

}; /* namespace DRNFUZZ */
