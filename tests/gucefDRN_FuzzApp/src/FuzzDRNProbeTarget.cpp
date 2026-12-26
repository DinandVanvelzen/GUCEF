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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNPROBETARGET_H
#include "FuzzDRNProbeTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNPROBETARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNPROBETARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNPROBEPAIR_H
#include "FuzzDRNProbePair.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNPROBEPAIR_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNPROBEPAIR_H ? */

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

// flags of a record of an input
static const UInt8 ProbeRecordToControlling = 0x01;
static const UInt8 ProbeRecordRealProbe = 0x02;       /**< the next probe of the other side, changed by the bytes of the record */
static const UInt8 ProbeRecordOtherAddress = 0x04;    /**< from an address the receiver was not told of */

static const UInt32 MaxProbeRecords = 64;

CFuzzDRNProbeTarget::CFuzzDRNProbeTarget( void )
    : CFuzzDRNTarget( "probe", "connectivity probes and the packet of a change of address" )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNProbeTarget::Run( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    CFuzzDRNProbePair pair;
    DRN::CDRNLinkMove linkMove;
    UInt8 token[ DRN::CDRNLinkMove::TokenSize ];
    memset( token, 9, sizeof( token ) );
    linkMove.SetIssuedToken( token );
    linkMove.SetReceivedToken( 1, token );

    CFuzzDRNGuard::Begin();
    CFuzzDRNInput input( data, size );
    bool hasAuthentic = false;
    for ( UInt32 n=0; n<MaxProbeRecords && !input.IsAtEnd(); ++n )
    {
        UInt8 flags = input.ReadByte();
        UInt32 blockSize = 0;
        const UInt8* block = input.ReadBlock( blockSize );
        UInt32 to = 0 != ( flags & ProbeRecordToControlling ) ? 0 : 1;
        DRN::CDRNEndpoint from = pair.GetAddress( 1-to );
        if ( 0 != ( flags & ProbeRecordOtherAddress ) )
            from = DRN::CDRNEndpoint( "udp://10.0.0." + CORE::UInt32ToString( 1 + ( n % 250 ) ) + ":9" );
        CORE::CDynamicBuffer payload;
        CFuzzDRNEnvironment::AdvanceTime( 1 );
        if ( 0 != ( flags & ProbeRecordRealProbe ) )
        {
            DRN::CDRNEndpoint probeFrom;
            DRN::CDRNEndpoint probeTo;
            if ( pair.checkers[ 1-to ].TakeProbe( CFuzzDRNEnvironment::GetTime(), probeFrom, probeTo, payload ) )
            {
                UInt8* bytes = static_cast< UInt8* >( payload.GetBufferPtr() );
                for ( UInt32 i=0; i<blockSize && i<payload.GetDataSize(); ++i )
                {
                    bytes[ i ] = (UInt8) ( bytes[ i ] ^ block[ i ] );
                    hasAuthentic = hasAuthentic || 0 == block[ i ];
                }
                pair.checkers[ to ].OnProbe( CFuzzDRNEnvironment::GetTime(), from, pair.GetAddress( to ), payload );
            }
        }
        else
        {
            payload.CopyFrom( blockSize, block );
            // what is signed with the key comes from a holder of it: the other side, or a probe kept from another pair with
            // the same key, after which the receiver rightly holds on to that sender
            if ( pair.checkers[ to ].OnProbe( CFuzzDRNEnvironment::GetTime(), from, pair.GetAddress( to ), payload ) )
                hasAuthentic = true;

            DRN::CDRNWireReader reader( block, blockSize );
            const UInt8* cookie = GUCEF_NULL;
            const UInt8* tokenId = GUCEF_NULL;
            const UInt8* tag = GUCEF_NULL;
            if ( DRN::CDRNLinkMove::ReadPathMoved( reader, cookie, tokenId, tag ) && linkMove.CheckPathMoved( cookie, tokenId, tag ) )
                CFuzzDRNReport::Fail( "probe: a change of address is taken without the token" );
            linkMove.OnHelloRetry( CFuzzDRNEnvironment::GetTime(), block, blockSize );
            if ( blockSize >= DRN::CDRNLinkMove::ChallengeSize )
            {
                DRN::CDRNEndpoint newAddress;
                if ( linkMove.OnResponse( CFuzzDRNEnvironment::GetTime(), from, block, newAddress ) )
                    CFuzzDRNReport::Fail( "probe: an answer to a challenge is taken that was not asked" );
            }
        }
    }
    CFuzzDRNGuard::End( GetName() );

    // the two sides still find each other, unless the input held probes that are signed with their key
    for ( UInt32 i=0; i<600; ++i )
    {
        pair.Exchange();
        if ( DRN::CDRNConnectivityChecker::STATE_CHECKING != pair.checkers[ 0 ].GetState() && DRN::CDRNConnectivityChecker::STATE_CHECKING != pair.checkers[ 1 ].GetState() )
            break;
    }
    if ( !hasAuthentic && ( DRN::CDRNConnectivityChecker::STATE_CONNECTED != pair.checkers[ 0 ].GetState() ||
                            DRN::CDRNConnectivityChecker::STATE_CONNECTED != pair.checkers[ 1 ].GetState() ) )
        CFuzzDRNReport::Fail( "probe: the two sides do not find each other after the input" );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNProbeTarget::MakeSeeds( CFuzzDRNSeedWriter& seeds )
{GUCEF_TRACE;

    CFuzzDRNOutput output;
    CFuzzDRNProbePair pair;
    DRN::CDRNEndpoint from;
    DRN::CDRNEndpoint to;
    CORE::CDynamicBuffer payload;
    for ( UInt32 i=0; i<4; ++i )
    {
        CFuzzDRNEnvironment::AdvanceTime( 25 );
        if ( !pair.checkers[ 0 ].TakeProbe( CFuzzDRNEnvironment::GetTime(), from, to, payload ) )
            continue;
        pair.checkers[ 1 ].OnProbe( CFuzzDRNEnvironment::GetTime(), from, to, payload );
        output.WriteByte( 0 );
        output.WriteBlock( payload.GetConstBufferPtr(), payload.GetDataSize() );
        output.WriteByte( ProbeRecordRealProbe | ProbeRecordToControlling );
        static const UInt8 change[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 };
        output.WriteBlock( change, sizeof( change ) );
    }
    seeds.Add( "probes", output );
}

}; /* namespace DRNFUZZ */
