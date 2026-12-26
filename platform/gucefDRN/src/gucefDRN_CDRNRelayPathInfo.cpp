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
    : m_relayKey()
    , m_relayEndpoint()
    , m_realm()
    , m_ownPeerId( 0 )
    , m_pingUs( 0 )
    , m_isUsable( false )
    , m_isOtherKnown( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNRelayPathInfo::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteString( m_relayKey );
    writer.WriteString( m_relayEndpoint );
    writer.WriteString( m_realm );
    writer.WriteVarUInt32( m_ownPeerId );
    writer.WriteVarUInt32( m_pingUs );
    writer.WriteBool( m_isUsable );
    writer.WriteBool( m_isOtherKnown );
}

/*-------------------------------------------------------------------------*/

bool
CDRNRelayPathInfo::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !CDRNLeadershipProtocol::ReadBoundedString( reader, m_relayKey, 128 ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, m_relayEndpoint, 512 ) ||
         !CDRNLeadershipProtocol::ReadBoundedString( reader, m_realm, 256 ) ||
         !reader.ReadVarUInt32( m_ownPeerId ) ||
         !reader.ReadVarUInt32( m_pingUs ) ||
         !reader.ReadBool( m_isUsable ) ||
         !reader.ReadBool( m_isOtherKnown ) )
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
