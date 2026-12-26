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

#include "gucefDRN_CDRNLockstepRunInfo.h"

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

CDRNLockstepRunInfo::CDRNLockstepRunInfo( void )
    : m_settings()
    , m_members()
    , m_runData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLockstepMemberInfo*
CDRNLockstepRunInfo::FindMember( UInt32 memberId )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_members.size(); ++i )
        if ( m_members[ i ].GetMemberId() == memberId )
            return &m_members[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepMemberInfo*
CDRNLockstepRunInfo::FindMember( UInt32 memberId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_members.size(); ++i )
        if ( m_members[ i ].GetMemberId() == memberId )
            return &m_members[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepMemberInfo*
CDRNLockstepRunInfo::FindMemberByPeer( UInt32 peerId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_members.size(); ++i )
        if ( 0 != peerId && m_members[ i ].GetPeerId() == peerId )
            return &m_members[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepRunInfo::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    m_settings.Write( writer );
    writer.WriteVarUInt32( (UInt32) m_members.size() );
    for ( size_t i=0; i<m_members.size(); ++i )
        m_members[ i ].Write( writer );
    writer.WriteSizedBytes( m_runData.GetConstBufferPtr(), m_runData.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepRunInfo::Read( CDRNWireReader& reader )
{GUCEF_TRACE;

    m_members.clear();
    UInt32 count = 0;
    if ( !m_settings.Read( reader ) || !reader.ReadVarUInt32( count ) || count < 1 || count > m_settings.GetMaxMembers() )
        return false;
    UInt32 lastId = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        CDRNLockstepMemberInfo info;
        if ( !info.Read( reader ) || info.GetMemberId() <= lastId || info.GetMemberId() > m_settings.GetMaxMembers() )
            return false;
        lastId = info.GetMemberId();
        m_members.push_back( info );
    }
    const UInt8* data = GUCEF_NULL;
    UInt32 size = 0;
    if ( CDRNLockstepProtocol::HostMemberId != m_members[ 0 ].GetMemberId() || !reader.ReadSizedBytes( data, size ) || size > m_settings.GetMaxRunDataBytes() )
        return false;
    m_runData.SetDataSize( 0 );
    if ( size > 0 )
        m_runData.CopyFrom( 0, size, data );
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
