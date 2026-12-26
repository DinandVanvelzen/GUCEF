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

#include "gucefDRN_CDRNLeaderParticipant.h"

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

CDRNLeaderParticipant::CDRNLeaderParticipant( void )
    : m_ballot()
    , m_number()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLeaderParticipant::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    m_ballot.Write( writer );
    m_number.Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeaderParticipant::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    if ( !m_ballot.Read( reader ) ||
         !m_number.Read( reader ) )
        return false;
    if ( m_ballot.m_peerId != m_number.m_peerId )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLeaderParticipant::GetPeerId( void ) const
{GUCEF_TRACE;

    return m_ballot.m_peerId;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
