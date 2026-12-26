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

#include "gucefDRN_CDRNLockstepMemberInfo.h"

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

CDRNLockstepMemberInfo::CDRNLockstepMemberInfo( void )
    : m_memberId( 0 )
    , m_name()
    , m_peerId( 0 )
    , m_active( false )
    , m_epoch( 0 )
    , m_activeFromTurn( 0 )
    , m_userId()
{GUCEF_TRACE;

    memset( m_tokenHash, 0, sizeof( m_tokenHash ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepMemberInfo::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_memberId );
    writer.WriteString( m_name );
    writer.WriteVarUInt32( m_peerId );
    writer.WriteBool( m_active );
    writer.WriteVarUInt32( m_epoch );
    writer.WriteVarUInt32( m_activeFromTurn );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepMemberInfo::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    return reader.ReadVarUInt32( m_memberId ) && m_memberId >= 1 && m_memberId <= CDRNLockstepProtocol::MaxMembers &&
           CDRNLockstepProtocol::ReadBoundedString( reader, m_name, CDRNLockstepProtocol::MaxNameLength ) &&
           reader.ReadVarUInt32( m_peerId ) && reader.ReadBool( m_active ) && reader.ReadVarUInt32( m_epoch ) && reader.ReadVarUInt32( m_activeFromTurn );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepMemberInfo::WriteIdentity( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteBytes( m_tokenHash, sizeof( m_tokenHash ) );
    writer.WriteString( m_userId.ByteSize() > CDRNLockstepProtocol::MaxUserIdLength + 1 ? CORE::CString::Empty : m_userId );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepMemberInfo::ReadIdentity( CDRNWireReader& reader )
{GUCEF_TRACE;

    return reader.ReadBytes( m_tokenHash, sizeof( m_tokenHash ) ) &&
           CDRNLockstepProtocol::ReadBoundedString( reader, m_userId, CDRNLockstepProtocol::MaxUserIdLength );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
