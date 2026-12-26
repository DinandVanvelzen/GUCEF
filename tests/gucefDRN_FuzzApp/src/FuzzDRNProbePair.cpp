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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNPROBEPAIR_H
#include "FuzzDRNProbePair.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNPROBEPAIR_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNPROBEPAIR_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#include "FuzzDRNEnvironment.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

CFuzzDRNProbePair::CFuzzDRNProbePair( void )
{GUCEF_TRACE;

    static const UInt8 key[ 32 ] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    for ( UInt32 i=0; i<2; ++i )
        m_addresses[ i ] = DRN::CDRNEndpoint( "udp://192.168.1." + CORE::UInt32ToString( i+1 ) + ":4000" );
    for ( UInt32 i=0; i<2; ++i )
    {
        checkers[ i ].Reset( key, sizeof( key ), 0 == i, 77 );
        checkers[ i ].AddLocalCandidate( m_addresses[ i ], DRN::DRN_CANDIDATE_LOCAL );
        checkers[ i ].AddRemoteCandidate( m_addresses[ 1-i ], DRN::DRN_CANDIDATE_LOCAL );
        checkers[ i ].Start( CFuzzDRNEnvironment::GetTime(), DRN::CDRNConnectivityChecker::DefaultProbeIntervalUs, DRN::CDRNConnectivityChecker::DefaultDurationUs );
    }
}

/*-------------------------------------------------------------------------*/

const DRN::CDRNEndpoint&
CFuzzDRNProbePair::GetAddress( UInt32 side ) const
{GUCEF_TRACE;

    return m_addresses[ side ];
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNProbePair::Exchange( void )
{GUCEF_TRACE;

    CFuzzDRNEnvironment::AdvanceTime( 5 );
    for ( UInt32 i=0; i<2; ++i )
    {
        DRN::CDRNEndpoint from;
        DRN::CDRNEndpoint to;
        CORE::CDynamicBuffer payload;
        for ( UInt32 n=0; n<8 && checkers[ i ].TakeProbe( CFuzzDRNEnvironment::GetTime(), from, to, payload ); ++n )
            checkers[ 1-i ].OnProbe( CFuzzDRNEnvironment::GetTime(), from, to, payload );
    }
}

}; /* namespace DRNFUZZ */
