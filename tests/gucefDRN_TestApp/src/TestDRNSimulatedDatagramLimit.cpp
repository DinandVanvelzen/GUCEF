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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDATAGRAMLIMIT_H
#include "TestDRNSimulatedDatagramLimit.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDATAGRAMLIMIT_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDDATAGRAMLIMIT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

CSimulatedDatagramLimit::CSimulatedDatagramLimit( void )
    : CSimulatedPacketFilter()
    , m_changes()
    , m_nextChange( 0 )
    , m_maxSize( 0 )
    , m_lost( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSimulatedDatagramLimit::SetMaxSize( UInt32 maxSize )
{GUCEF_TRACE;

    m_maxSize = maxSize;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedDatagramLimit::AddChange( UInt64 atTime, UInt32 maxSize )
{GUCEF_TRACE;

    CChange change;
    change.atTime = atTime;
    change.maxSize = maxSize;
    m_changes.push_back( change );
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedDatagramLimit::GetMaxSize( void ) const
{GUCEF_TRACE;

    return m_maxSize;
}

/*-------------------------------------------------------------------------*/

UInt64
CSimulatedDatagramLimit::GetPacketsLost( void ) const
{GUCEF_TRACE;

    return m_lost;
}

/*-------------------------------------------------------------------------*/

bool
CSimulatedDatagramLimit::OnPacket( UInt64 now, CSimulatedPacket& packet )
{GUCEF_TRACE;

    for ( ; m_nextChange < m_changes.size() && m_changes[ m_nextChange ].atTime <= now; ++m_nextChange )
        m_maxSize = m_changes[ m_nextChange ].maxSize;
    if ( 0 == m_maxSize || packet.GetSize() <= m_maxSize )
        return true;
    ++m_lost;
    return false;
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
