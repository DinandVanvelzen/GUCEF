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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDUPLICATOR_H
#include "TestDRNSimulatedDuplicator.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDUPLICATOR_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDUPLICATOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

CSimulatedDuplicator::CSimulatedDuplicator( void )
    : CSimulatedPacketFilter()
    , m_random()
    , m_rate( 0 )
    , m_delayUs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSimulatedDuplicator::Configure( Float64 rate, UInt32 delayUs )
{GUCEF_TRACE;

    m_rate = rate;
    m_delayUs = delayUs;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedDuplicator::SetSeed( UInt32 seed )
{GUCEF_TRACE;

    m_random.Seed( seed );
}

/*-------------------------------------------------------------------------*/

bool
CSimulatedDuplicator::OnPacket( UInt64 now, CSimulatedPacket& packet )
{GUCEF_TRACE;

    if ( m_random.GetFraction() < m_rate )
    {
        ++packet.copies;
        packet.copyDelayUs = m_delayUs;
    }
    return true;
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
