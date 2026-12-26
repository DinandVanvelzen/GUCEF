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

#include "gucefDRN_CDRNRelayPathInfo.h"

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

CDRNRelayPathInfo::CDRNRelayPathInfo( void )
    : relayKey()
    , relayEndpoint()
    , realm()
    , ownPeerId( 0 )
    , pingUs( 0 )
    , isUsable( false )
    , isOtherKnown( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNRelayPathInfo::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteString( relayKey );
    writer.WriteString( relayEndpoint );
    writer.WriteString( realm );
    writer.WriteVarUInt32( ownPeerId );
    writer.WriteVarUInt32( pingUs );
    writer.WriteBool( isUsable );
    writer.WriteBool( isOtherKnown );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayPathInfo::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !CDRNLeadershipProtocol::ReadBoundedString( reader, relayKey, 128 ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, relayEndpoint, 512 ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, realm, 256 ) ||
         !reader.ReadVarUInt32( ownPeerId ) ||
         !reader.ReadVarUInt32( pingUs ) ||
         !reader.ReadBool( isUsable ) ||
         !reader.ReadBool( isOtherKnown ) )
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
