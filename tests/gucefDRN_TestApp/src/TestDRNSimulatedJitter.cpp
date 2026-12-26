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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H
#include "TestDRNSimulatedJitter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDJITTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

CSimulatedJitter::CSimulatedJitter( void )
    : CSimulatedPacketFilter()
    , m_random()
    , m_maxExtraUs( 0 )
    , m_keepOrder( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSimulatedJitter::Configure( UInt32 maxExtraUs, bool keepOrder )
{GUCEF_TRACE;

    m_maxExtraUs = maxExtraUs;
    m_keepOrder = keepOrder;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedJitter::SetSeed( UInt32 seed )
{GUCEF_TRACE;

    m_random.Seed( seed );
}

/*-------------------------------------------------------------------------*/

bool
CSimulatedJitter::OnPacket( UInt64 now, CSimulatedPacket& packet )
{GUCEF_TRACE;

    packet.extraDelayUs += m_random.GetBelow( m_maxExtraUs + 1 );
    packet.keepsOrder = packet.keepsOrder || m_keepOrder;
    return true;
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
