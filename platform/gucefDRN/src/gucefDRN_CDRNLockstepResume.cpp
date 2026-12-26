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

#include "gucefDRN_CDRNLockstepResume.h"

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

CDRNLockstepResume::CDRNLockstepResume( void )
    : m_hasRun( false )
    , m_term( 0 )
    , m_hostMemberId( 0 )
    , m_nextTurn( 0 )
    , m_members()
{GUCEF_TRACE;

    memset( m_digest, 0, sizeof( m_digest ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepResume::Set( const CDRNLockstepHistory& history, UInt32 term )
{GUCEF_TRACE;

    m_hasRun = history.IsInRun();
    m_members.clear();
    if ( !m_hasRun )
        return;
    m_term = term;
    m_hostMemberId = history.GetOwnMemberId();
    m_nextTurn = history.GetNextTurn();
    memcpy( m_digest, history.GetDigest(), sizeof( m_digest ) );
    m_members = history.GetMembers();
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepResume::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteUInt8( ResumeVersion );
    writer.WriteBool( m_hasRun );
    if ( !m_hasRun )
        return;
    writer.WriteVarUInt32( m_term );
    writer.WriteVarUInt32( m_hostMemberId );
    writer.WriteVarUInt32( m_nextTurn );
    writer.WriteBytes( m_digest, sizeof( m_digest ) );
    writer.WriteVarUInt32( (UInt32) m_members.size() );
    for ( size_t i=0; i<m_members.size(); ++i )
        m_members[ i ].Write( writer );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepResume::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    UInt8 version = 0;
    m_members.clear();
    if ( !reader.ReadUInt8( version ) || ResumeVersion != version || !reader.ReadBool( m_hasRun ) )
        return false;
    if ( !m_hasRun )
        return 0 == reader.GetRemaining();
    UInt32 count = 0;
    if ( !reader.ReadVarUInt32( m_term ) || !reader.ReadVarUInt32( m_hostMemberId ) || !reader.ReadVarUInt32( m_nextTurn ) || GUCEF_UINT32MAX == m_nextTurn ||
         !reader.ReadBytes( m_digest, sizeof( m_digest ) ) || !reader.ReadVarUInt32( count ) || count < 1 || count > CDRNLockstepProtocol::MaxMembers )
        return false;
    UInt32 lastId = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        CDRNLockstepMemberInfo info;
        if ( !info.Read( reader ) || info.GetMemberId() <= lastId )
            return false;
        lastId = info.GetMemberId();
        m_members.push_back( info );
    }
    const CDRNLockstepMemberInfo* host = FindMember( m_hostMemberId );
    return GUCEF_NULL != host && host->IsActive() && 0 == reader.GetRemaining();
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepMemberInfo*
CDRNLockstepResume::FindMember( UInt32 memberId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_members.size(); ++i )
        if ( m_members[ i ].GetMemberId() == memberId )
            return &m_members[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
