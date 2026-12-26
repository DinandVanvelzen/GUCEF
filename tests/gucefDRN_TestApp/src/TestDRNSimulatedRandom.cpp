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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#include "TestDRNSimulatedRandom.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

CSimulatedRandom::CSimulatedRandom( void )
    : m_state( 0 )
{GUCEF_TRACE;

    Seed( 1 );
}

/*-------------------------------------------------------------------------*/

void
CSimulatedRandom::Seed( UInt32 seed )
{GUCEF_TRACE;

    m_state = (UInt64) seed + 1;
    GetNext();
    GetNext();
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedRandom::GetNext( void )
{GUCEF_TRACE;

    // a linear congruential generator; its high bits are the good ones
    m_state = m_state * 6364136223846793005ULL + 1442695040888963407ULL;
    return (UInt32) ( m_state >> 32 );
}

/*-------------------------------------------------------------------------*/

Float64
CSimulatedRandom::GetFraction( void )
{GUCEF_TRACE;

    return (Float64) GetNext() / 4294967296.0;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedRandom::GetBelow( UInt32 bound )
{GUCEF_TRACE;

    return (UInt32) ( ( (UInt64) GetNext() * bound ) >> 32 );
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
