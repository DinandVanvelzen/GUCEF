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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETQUEUE_H
#include "TestDRNSimulatedPacketQueue.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETQUEUE_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETQUEUE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

CSimulatedPacketQueue::CSimulatedPacketQueue( void )
    : m_ring()
    , m_head( 0 )
    , m_count( 0 )
{GUCEF_TRACE;

    m_ring.resize( 64, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CSimulatedPacketQueue::Grow( void )
{GUCEF_TRACE;

    GUCEF::vector< CSimulatedPacket* > ring;
    ring.resize( m_ring.size() * 2, GUCEF_NULL );
    for ( UInt32 i=0; i<m_count; ++i )
        ring[ i ] = Get( i );
    m_ring.swap( ring );
    m_head = 0;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedPacketQueue::Insert( CSimulatedPacket* packet )
{GUCEF_TRACE;

    if ( m_count == m_ring.size() )
        Grow();
    UInt32 mask = (UInt32) m_ring.size() - 1;
    UInt32 i = m_count;
    for ( ; i>0 && m_ring[ ( m_head + i - 1 ) & mask ]->arrivalTime > packet->arrivalTime; --i )
        m_ring[ ( m_head + i ) & mask ] = m_ring[ ( m_head + i - 1 ) & mask ];
    m_ring[ ( m_head + i ) & mask ] = packet;
    ++m_count;
}

/*-------------------------------------------------------------------------*/

CSimulatedPacket*
CSimulatedPacketQueue::GetFront( void ) const
{GUCEF_TRACE;

    return 0 == m_count ? GUCEF_NULL : m_ring[ m_head ];
}

/*-------------------------------------------------------------------------*/

void
CSimulatedPacketQueue::PopFront( void )
{GUCEF_TRACE;

    if ( 0 == m_count )
        return;
    m_head = ( m_head + 1 ) & ( (UInt32) m_ring.size() - 1 );
    --m_count;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedPacketQueue::GetCount( void ) const
{GUCEF_TRACE;

    return m_count;
}

/*-------------------------------------------------------------------------*/

CSimulatedPacket*
CSimulatedPacketQueue::Get( UInt32 index ) const
{GUCEF_TRACE;

    return m_ring[ ( m_head + index ) & ( (UInt32) m_ring.size() - 1 ) ];
}

/*-------------------------------------------------------------------------*/

void
CSimulatedPacketQueue::Sort( void )
{GUCEF_TRACE;

    UInt32 mask = (UInt32) m_ring.size() - 1;
    for ( UInt32 n=1; n<m_count; ++n )
    {
        CSimulatedPacket* packet = m_ring[ ( m_head + n ) & mask ];
        UInt32 i = n;
        for ( ; i>0 && m_ring[ ( m_head + i - 1 ) & mask ]->arrivalTime > packet->arrivalTime; --i )
            m_ring[ ( m_head + i ) & mask ] = m_ring[ ( m_head + i - 1 ) & mask ];
        m_ring[ ( m_head + i ) & mask ] = packet;
    }
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
