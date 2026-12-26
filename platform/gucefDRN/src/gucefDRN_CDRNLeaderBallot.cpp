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

#include "gucefDRN_CDRNLeaderBallot.h"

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

CDRNLeaderBallot::CDRNLeaderBallot( void )
    : term( 0 )
    , rosterVersion( 0 )
    , peerId( 0 )
    , ranking()
    , views()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderBallot::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( term );
    writer.WriteVarUInt32( rosterVersion );
    writer.WriteVarUInt32( peerId );
    CDRNLeadershipProtocol::WriteNumbers( writer, ranking );
    writer.WriteVarUInt32( (UInt32) views.size() );
    for ( UInt32 i=0; i<views.size(); ++i )
        views[ i ].Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderBallot::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( term ) ||
         !reader.ReadVarUInt32( rosterVersion ) ||
         !reader.ReadVarUInt32( peerId ) ||
         !CDRNLeadershipProtocol::ReadNumbers( reader, ranking, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    UInt32 viewsCount = 0;
    if ( !CDRNLeadershipProtocol::ReadCount( reader, viewsCount, DRN_MAX_ROSTER_MEMBERS ) )
        return false;
    views.clear();
    views.reserve( viewsCount );
    for ( UInt32 i=0; i<viewsCount; ++i )
    {
        CDRNLeaderViewReference entry;
        if ( !entry.Read( reader ) )
            return false;
        views.push_back( entry );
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
