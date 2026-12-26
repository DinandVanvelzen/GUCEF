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

#include "gucefDRN_CDRNLeaderTakeOverAck.h"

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

CDRNLeaderTakeOverAck::CDRNLeaderTakeOverAck( void )
    : m_term( 0 )
    , m_rosterVersion( 0 )
    , m_peerId( 0 )
    , m_isAccepted( false )
    , m_highestTerm( 0 )
    , m_hasPromisedOther( false )
    , m_blocks()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderTakeOverAck::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_term );
    writer.WriteVarUInt32( m_rosterVersion );
    writer.WriteVarUInt32( m_peerId );
    writer.WriteBool( m_isAccepted );
    writer.WriteVarUInt32( m_highestTerm );
    writer.WriteBool( m_hasPromisedOther );
    writer.WriteVarUInt32( (UInt32) m_blocks.size() );
    for ( UInt32 i=0; i<m_blocks.size(); ++i )
        m_blocks[ i ].Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderTakeOverAck::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_term ) ||
         !reader.ReadVarUInt32( m_rosterVersion ) ||
         !reader.ReadVarUInt32( m_peerId ) ||
         !reader.ReadBool( m_isAccepted ) ||
         !reader.ReadVarUInt32( m_highestTerm ) ||
         !reader.ReadBool( m_hasPromisedOther ) )
        return false;
    UInt32 blocksCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, blocksCount, DRN_MAX_LEADERSHIP_USERS ) )
        return false;
    m_blocks.clear();
    m_blocks.reserve( blocksCount );
    for ( UInt32 i=0; i<blocksCount; ++i )
    {
        CDRNLeadershipBlock entry;
        if ( !entry.Read( reader ) )
            return false;
        m_blocks.push_back( entry );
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
