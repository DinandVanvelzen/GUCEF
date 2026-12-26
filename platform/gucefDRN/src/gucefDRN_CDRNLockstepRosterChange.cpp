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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNLockstepRosterChange.h"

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

CDRNLockstepRosterChange::CDRNLockstepRosterChange( void )
    : m_kind( KIND_DROPPED )
    , m_memberId( 0 )
    , m_reason( DRN_LOCKSTEP_DROP_NONE )
    , m_peerId( 0 )
    , m_epoch( 0 )
    , m_activeFromTurn( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepRosterChange::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteUInt8( (UInt8) m_kind );
    writer.WriteVarUInt32( m_memberId );
    writer.WriteUInt8( (UInt8) m_reason );
    writer.WriteVarUInt32( m_peerId );
    writer.WriteVarUInt32( m_epoch );
    writer.WriteVarUInt32( m_activeFromTurn );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepRosterChange::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt8 kindValue = 0;
    UInt8 reasonValue = 0;
    if ( !reader.ReadUInt8( kindValue ) || kindValue < KIND_DROPPED || kindValue > KIND_CONNECTED ||
         !reader.ReadVarUInt32( m_memberId ) || m_memberId < 1 || m_memberId > CDRNLockstepProtocol::MaxMembers ||
         !reader.ReadUInt8( reasonValue ) || reasonValue > DRN_LOCKSTEP_DROP_ALONE ||
         !reader.ReadVarUInt32( m_peerId ) || !reader.ReadVarUInt32( m_epoch ) || !reader.ReadVarUInt32( m_activeFromTurn ) )
        return false;
    m_kind = (TKind) kindValue;
    m_reason = (TDRNLockstepDropReason) reasonValue;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepRosterChange::ApplyTo( CDRNLockstepMemberInfo& member ) const
{GUCEF_TRACE;

    if ( KIND_DROPPED != m_kind )
    {
        member.SetPeerId( m_peerId );
        member.SetEpoch( m_epoch );
    }
    if ( KIND_CONNECTED != m_kind )
        member.SetIsActive( KIND_ADDED == m_kind );
    if ( KIND_ADDED == m_kind )
        member.SetActiveFromTurn( m_activeFromTurn );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
