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

#include "gucefDRN_CDRNRunoffResult.h"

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

CDRNRunoffResult::CDRNRunoffResult( void )
    : m_winnerPeerId( 0 )
    , m_counts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNRunoffResult::operator==( const CDRNRunoffResult& other ) const
{GUCEF_TRACE;

    return m_winnerPeerId == other.m_winnerPeerId && m_counts == other.m_counts;
}

/*-------------------------------------------------------------------------*/

bool
CDRNRunoffResult::operator!=( const CDRNRunoffResult& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CDRNRunoffResult::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_winnerPeerId );
    writer.WriteVarUInt32( (UInt32) m_counts.size() );
    for ( UInt32 i=0; i<m_counts.size(); ++i )
        m_counts[ i ].Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRunoffResult::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_winnerPeerId ) )
        return false;
    UInt32 countsCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, countsCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    m_counts.clear();
    m_counts.reserve( countsCount );
    for ( UInt32 i=0; i<countsCount; ++i )
    {
        CDRNRunoffCount entry;
        if ( !entry.Read( reader ) )
            return false;
        m_counts.push_back( entry );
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
