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

#include "gucefDRN_CDRNLeaderScore.h"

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

CDRNLeaderScore::CDRNLeaderScore( void )
    : m_peerId( 0 )
    , m_score( 0 )
    , m_network( 0 )
    , m_node( 0 )
    , m_isRelayOnly( false )
    , m_relayOnlyDeduction( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderScore::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_peerId );
    writer.WriteVarUInt32( m_score );
    writer.WriteVarUInt32( m_network );
    writer.WriteVarUInt32( m_node );
    writer.WriteBool( m_isRelayOnly );
    writer.WriteVarUInt32( m_relayOnlyDeduction );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderScore::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !reader.ReadVarUInt32( m_peerId ) ||
         !reader.ReadVarUInt32( m_score ) ||
         !reader.ReadVarUInt32( m_network ) ||
         !reader.ReadVarUInt32( m_node ) ||
         !reader.ReadBool( m_isRelayOnly ) ||
         !reader.ReadVarUInt32( m_relayOnlyDeduction ) )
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
