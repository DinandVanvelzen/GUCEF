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

#include "gucefDRN_CDRNLeaderLinkFigures.h"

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

CDRNLeaderLinkFigures::CDRNLeaderLinkFigures( void )
    : peerId( 0 )
    , channelType()
    , isDirect( false )
    , isIncoming( false )
    , isOtherReachable( false )
    , hasSample( false )
    , rttUs( 0 )
    , varianceUs( 0 )
    , lossPermille( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderLinkFigures::operator==( const CDRNLeaderLinkFigures& other ) const
{GUCEF_TRACE;

    return peerId == other.peerId &&
           channelType == other.channelType &&
           isDirect == other.isDirect &&
           isIncoming == other.isIncoming &&
           isOtherReachable == other.isOtherReachable &&
           hasSample == other.hasSample &&
           rttUs == other.rttUs &&
           varianceUs == other.varianceUs &&
           lossPermille == other.lossPermille;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderLinkFigures::operator!=( const CDRNLeaderLinkFigures& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderLinkFigures::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( peerId );
    writer.WriteString( channelType );
    writer.WriteBool( isDirect );
    writer.WriteBool( isIncoming );
    writer.WriteBool( isOtherReachable );
    writer.WriteBool( hasSample );
    writer.WriteVarUInt32( rttUs );
    writer.WriteVarUInt32( varianceUs );
    writer.WriteVarUInt32( lossPermille );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderLinkFigures::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( peerId ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, channelType, 32 ) ||
         !reader.ReadBool( isDirect ) ||
         !reader.ReadBool( isIncoming ) ||
         !reader.ReadBool( isOtherReachable ) ||
         !reader.ReadBool( hasSample ) ||
         !reader.ReadVarUInt32( rttUs ) ||
         !reader.ReadVarUInt32( varianceUs ) ||
         !reader.ReadVarUInt32( lossPermille ) )
        return false;
    if ( lossPermille > 1000 )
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
