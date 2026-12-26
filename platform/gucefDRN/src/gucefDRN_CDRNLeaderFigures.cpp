/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#include "gucefDRN_CDRNLeaderFigures.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNLeaderFigures::CDRNLeaderFigures( void )
    : m_peerId( 0 )
    , m_isEligible( true )
    , m_links()
    , m_ramMiB( 0 )
    , m_cores( 0 )
    , m_slowMHz( 0 )
    , m_fastMHz( 0 )
    , m_added()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderFigures::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_peerId );
    writer.WriteBool( m_isEligible );
    writer.WriteVarUInt32( (UInt32) m_links.size() );
    for ( UInt32 i=0; i<m_links.size(); ++i )
        m_links[ i ].Write( writer );
    writer.WriteVarUInt32( m_ramMiB );
    writer.WriteVarUInt32( m_cores );
    writer.WriteVarUInt32( m_slowMHz );
    writer.WriteVarUInt32( m_fastMHz );
    CDRNLeadershipProtocol::WriteNamedNumbers( writer, m_added );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderFigures::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_peerId ) ||
         !reader.ReadBool( m_isEligible ) )
        return false;
    UInt32 linksCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, linksCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    m_links.clear();
    m_links.reserve( linksCount );
    for ( UInt32 i=0; i<linksCount; ++i )
    {
        CDRNLeaderLinkFigures entry;
        if ( !entry.Read( reader ) )
            return false;
        m_links.push_back( entry );
    }
    if ( !reader.ReadVarUInt32( m_ramMiB ) ||
         !reader.ReadVarUInt32( m_cores ) ||
         !reader.ReadVarUInt32( m_slowMHz ) ||
         !reader.ReadVarUInt32( m_fastMHz ) ||
         !CDRNLeadershipProtocol::ReadNamedNumbers( reader, m_added, DRN_MAX_LEADER_FIGURES ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

const CDRNLeaderLinkFigures*
CDRNLeaderFigures::FindLink( UInt32 toPeerId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_links.size(); ++i )
    {
        if ( m_links[ i ].m_peerId == toPeerId )
            return &m_links[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
