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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBURSTLOSS_H
#include "TestDRNSimulatedBurstLoss.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBURSTLOSS_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBURSTLOSS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

CSimulatedBurstLoss::CSimulatedBurstLoss( void )
    : CSimulatedPacketFilter()
    , m_random()
    , m_goodToBad( 0 )
    , m_badToGood( 1 )
    , m_lossGood( 0 )
    , m_lossBad( 1 )
    , m_bad( false )
    , m_lost( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSimulatedBurstLoss::Configure( Float64 goodToBad, Float64 badToGood, Float64 lossGood, Float64 lossBad )
{GUCEF_TRACE;

    m_goodToBad = goodToBad;
    m_badToGood = badToGood;
    m_lossGood = lossGood;
    m_lossBad = lossBad;
    m_bad = false;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedBurstLoss::SetSeed( UInt32 seed )
{GUCEF_TRACE;

    m_random.Seed( seed );
}

/*-------------------------------------------------------------------------*/

UInt64
CSimulatedBurstLoss::GetPacketsLost( void ) const
{GUCEF_TRACE;

    return m_lost;
}

/*-------------------------------------------------------------------------*/

bool
CSimulatedBurstLoss::OnPacket( UInt64 now, CSimulatedPacket& packet )
{GUCEF_TRACE;

    if ( m_random.GetFraction() < ( m_bad ? m_badToGood : m_goodToBad ) )
        m_bad = !m_bad;
    if ( m_random.GetFraction() >= ( m_bad ? m_lossBad : m_lossGood ) )
        return true;
    ++m_lost;
    return false;
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
