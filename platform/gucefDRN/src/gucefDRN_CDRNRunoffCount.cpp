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

#include "gucefDRN_CDRNRunoffCount.h"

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

CDRNRunoffCount::CDRNRunoffCount( void )
    : m_candidates()
    , m_votes()
    , m_exhausted( 0 )
    , m_outPeerId( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNRunoffCount::operator==( const CDRNRunoffCount& other ) const
{GUCEF_TRACE;

    return m_candidates == other.m_candidates && m_votes == other.m_votes && m_exhausted == other.m_exhausted && m_outPeerId == other.m_outPeerId;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRunoffCount::operator!=( const CDRNRunoffCount& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CDRNRunoffCount::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    CDRNLeadershipProtocol::WriteNumbers( writer, m_candidates );
    CDRNLeadershipProtocol::WriteNumbers( writer, m_votes );
    writer.WriteVarUInt32( m_exhausted );
    writer.WriteVarUInt32( m_outPeerId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRunoffCount::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !CDRNLeadershipProtocol::ReadNumbers( reader, m_candidates, DRN_MAX_ROSTER_MEMBERS ) ||
         !CDRNLeadershipProtocol::ReadNumbers( reader, m_votes, DRN_MAX_ROSTER_MEMBERS ) ||
         !reader.ReadVarUInt32( m_exhausted ) ||
         !reader.ReadVarUInt32( m_outPeerId ) )
        return false;
    if ( m_candidates.size() != m_votes.size() )
        return false;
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
