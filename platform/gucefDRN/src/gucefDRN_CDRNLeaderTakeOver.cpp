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

#include "gucefDRN_CDRNLeaderTakeOver.h"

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

CDRNLeaderTakeOver::CDRNLeaderTakeOver( void )
    : m_term( 0 )
    , m_rosterVersion( 0 )
    , m_peerId( 0 )
    , m_sessionTime( 0 )
    , m_checks()
{GUCEF_TRACE;

    memset( m_digest, 0, sizeof( m_digest ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderTakeOver::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_term );
    writer.WriteVarUInt32( m_rosterVersion );
    writer.WriteVarUInt32( m_peerId );
    writer.WriteBytes( m_digest, sizeof( m_digest ) );
    writer.WriteVarUInt64( m_sessionTime );
    writer.WriteVarUInt32( (UInt32) m_checks.size() );
    for ( UInt32 i=0; i<m_checks.size(); ++i )
        m_checks[ i ].Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderTakeOver::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_term ) ||
         !reader.ReadVarUInt32( m_rosterVersion ) ||
         !reader.ReadVarUInt32( m_peerId ) ||
         !reader.ReadBytes( m_digest, sizeof( m_digest ) ) ||
         !reader.ReadVarUInt64( m_sessionTime ) )
        return false;
    UInt32 checksCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, checksCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    m_checks.clear();
    m_checks.reserve( checksCount );
    for ( UInt32 i=0; i<checksCount; ++i )
    {
        CDRNLeaderCheck entry;
        if ( !entry.Read( reader ) )
            return false;
        m_checks.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
