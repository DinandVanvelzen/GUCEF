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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNATNETWORK_H
#include "TestDRNSimulatedNatNetwork.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNATNETWORK_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNATNETWORK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

CSimulatedNatNetwork::CSimulatedNatNetwork( void )
    : CSimulatedPacketFilter()
    , m_nats()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSimulatedNatNetwork::AddNat( CSimulatedNat& nat )
{GUCEF_TRACE;

    m_nats.push_back( &nat );
}

/*-------------------------------------------------------------------------*/

CSimulatedNat*
CSimulatedNatNetwork::FindByInsideHost( UInt32 host ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_nats.size(); ++i )
        if ( m_nats[ i ]->IsInside( host ) )
            return m_nats[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CSimulatedNatNetwork::OnPacket( UInt64 now, CSimulatedPacket& packet )
{GUCEF_TRACE;

    CSimulatedNat* source = FindByInsideHost( CSimulatedNat::GetHost( packet.from ) );
    CSimulatedNat* destination = FindByInsideHost( CSimulatedNat::GetHost( packet.to ) );
    if ( GUCEF_NULL != destination )
        return destination == source;
    if ( GUCEF_NULL == source )
        return true;
    if ( CSimulatedNat::GetHost( packet.to ) == source->GetPublicHost() && !source->HasHairpin() )
        return false;
    source->TranslateOutgoing( now, packet );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSimulatedNatNetwork::OnDelivery( UInt64 now, CSimulatedPacket& packet )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_nats.size(); ++i )
        if ( m_nats[ i ]->GetPublicHost() == CSimulatedNat::GetHost( packet.to ) )
            return m_nats[ i ]->TranslateIncoming( now, packet );
    return true;
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
