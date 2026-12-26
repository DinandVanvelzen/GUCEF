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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H
#include "TestDRNSimulatedNat.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDNAT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

UInt64
CSimulatedNat::MakeAddress( UInt32 host, UInt16 port )
{GUCEF_TRACE;

    return ( (UInt64) host << 16 ) | port;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedNat::GetHost( UInt64 address )
{GUCEF_TRACE;

    return (UInt32) ( address >> 16 );
}

/*-------------------------------------------------------------------------*/

UInt16
CSimulatedNat::GetPort( UInt64 address )
{GUCEF_TRACE;

    return (UInt16) ( address & 0xFFFF );
}

/*-------------------------------------------------------------------------*/

CSimulatedNat::CSimulatedNat( void )
    : m_publicHost( 0 )
    , m_insideHosts()
    , m_mappingBehaviour( SIMNAT_ENDPOINT_INDEPENDENT )
    , m_filteringBehaviour( SIMNAT_ADDRESS_AND_PORT_DEPENDENT )
    , m_hairpin( false )
    , m_timeoutUs( 0 )
    , m_mappings()
    , m_rebinds()
    , m_nextRebind( 0 )
    , m_nextPort( 40000 )
    , m_refused( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSimulatedNat::SetPublicHost( UInt32 host )
{GUCEF_TRACE;

    m_publicHost = host;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedNat::GetPublicHost( void ) const
{GUCEF_TRACE;

    return m_publicHost;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedNat::AddInsideHost( UInt32 host )
{GUCEF_TRACE;

    m_insideHosts.push_back( host );
}

/*-------------------------------------------------------------------------*/

bool
CSimulatedNat::IsInside( UInt32 host ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_insideHosts.size(); ++i )
        if ( m_insideHosts[ i ] == host )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedNat::SetBehaviour( TSimulatedNatBehaviour mapping, TSimulatedNatBehaviour filtering )
{GUCEF_TRACE;

    m_mappingBehaviour = mapping;
    m_filteringBehaviour = filtering;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedNat::SetHairpin( bool hairpin )
{GUCEF_TRACE;

    m_hairpin = hairpin;
}

/*-------------------------------------------------------------------------*/

bool
CSimulatedNat::HasHairpin( void ) const
{GUCEF_TRACE;

    return m_hairpin;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedNat::SetMappingTimeout( UInt64 timeoutUs )
{GUCEF_TRACE;

    m_timeoutUs = timeoutUs;
}

/*-------------------------------------------------------------------------*/

void
CSimulatedNat::Rebind( void )
{GUCEF_TRACE;

    m_mappings.clear();
}

/*-------------------------------------------------------------------------*/

void
CSimulatedNat::AddRebind( UInt64 atTime )
{GUCEF_TRACE;

    m_rebinds.push_back( atTime );
}

/*-------------------------------------------------------------------------*/

void
CSimulatedNat::Advance( UInt64 now )
{GUCEF_TRACE;

    for ( ; m_nextRebind < m_rebinds.size() && m_rebinds[ m_nextRebind ] <= now; ++m_nextRebind )
        Rebind();
    for ( size_t i=m_mappings.size(); i>0 && 0 != m_timeoutUs; --i )
        if ( now > m_mappings[ i - 1 ].lastOutgoing + m_timeoutUs )
            m_mappings.erase( m_mappings.begin() + ( i - 1 ) );
}

/*-------------------------------------------------------------------------*/

void
CSimulatedNat::TranslateOutgoing( UInt64 now, CSimulatedPacket& packet )
{GUCEF_TRACE;

    Advance( now );
    UInt64 remoteKey = SIMNAT_ENDPOINT_INDEPENDENT == m_mappingBehaviour ? 0 :
                       SIMNAT_ADDRESS_DEPENDENT == m_mappingBehaviour ? GetHost( packet.to ) : packet.to;
    size_t index = 0;
    while ( index < m_mappings.size() && ( m_mappings[ index ].inside != packet.from || m_mappings[ index ].remoteKey != remoteKey ) )
        ++index;
    if ( index == m_mappings.size() )
    {
        CMapping added;
        added.inside = packet.from;
        added.remoteKey = remoteKey;
        added.lastOutgoing = now;
        added.port = m_nextPort++;
        m_mappings.push_back( added );
    }
    CMapping& mapping = m_mappings[ index ];
    mapping.lastOutgoing = now;
    size_t d = 0;
    while ( d < mapping.destinations.size() && mapping.destinations[ d ] != packet.to )
        ++d;
    if ( d == mapping.destinations.size() )
        mapping.destinations.push_back( packet.to );
    packet.from = MakeAddress( m_publicHost, mapping.port );
}

/*-------------------------------------------------------------------------*/

bool
CSimulatedNat::TranslateIncoming( UInt64 now, CSimulatedPacket& packet )
{GUCEF_TRACE;

    Advance( now );
    for ( size_t i=0; i<m_mappings.size(); ++i )
    {
        const CMapping& mapping = m_mappings[ i ];
        if ( mapping.port != GetPort( packet.to ) )
            continue;
        bool allowed = SIMNAT_ENDPOINT_INDEPENDENT == m_filteringBehaviour;
        for ( size_t d=0; d<mapping.destinations.size() && !allowed; ++d )
            allowed = SIMNAT_ADDRESS_DEPENDENT == m_filteringBehaviour ? GetHost( mapping.destinations[ d ] ) == GetHost( packet.from )
                                                                       : mapping.destinations[ d ] == packet.from;
        if ( !allowed )
            break;
        packet.to = mapping.inside;
        return true;
    }
    ++m_refused;
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedNat::GetMappingCount( UInt64 now )
{GUCEF_TRACE;

    Advance( now );
    return (UInt32) m_mappings.size();
}

/*-------------------------------------------------------------------------*/

UInt64
CSimulatedNat::GetPacketsRefused( void ) const
{GUCEF_TRACE;

    return m_refused;
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
