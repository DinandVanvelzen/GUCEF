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

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#include "gucefDRN_CDRNLeadershipUsers.h"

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

CDRNLeadershipUsers::CDRNLeadershipUsers( CDRNSession& session )
    : m_session( &session )
    , m_users()
    , m_isSuspended( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNLeadershipUsers::~CDRNLeadershipUsers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipUsers::IsRegistered( const CIDRNLeadershipUser* user ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_users.size(); ++i )
    {
        if ( m_users[ i ] == user )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipUsers::Add( CIDRNLeadershipUser& user )
{GUCEF_TRACE;

    CORE::CString name = user.GetLeadershipUserName();
    if ( name.IsNULLOrEmpty() || name.ByteSize() > DRN_MAX_LEADERSHIP_NAME + 1 || m_users.size() >= DRN_MAX_LEADERSHIP_USERS )
        return false;
    for ( UInt32 i=0; i<m_users.size(); ++i )
    {
        if ( m_users[ i ] == &user || m_users[ i ]->GetLeadershipUserName() == name )
            return false;
    }
    m_users.push_back( &user );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipUsers::Remove( CIDRNLeadershipUser& user )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_users.size(); ++i )
    {
        if ( m_users[ i ] == &user )
        {
            m_users.erase( m_users.begin() + i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeadershipUsers::GetNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    CORE::CString::StringSet sorted;
    for ( UInt32 i=0; i<m_users.size(); ++i )
        sorted.insert( m_users[ i ]->GetLeadershipUserName() );
    for ( CORE::CString::StringSet::const_iterator i=sorted.begin(); i!=sorted.end(); ++i )
        names.push_back( *i );
}

/*-------------------------------------------------------------------------*/

void
CDRNLeadershipUsers::Suspend( void )
{GUCEF_TRACE;

    if ( m_isSuspended )
        return;
    m_isSuspended = true;
    TUserVector users( m_users );
    for ( UInt32 i=0; i<users.size(); ++i )
    {
        if ( IsRegistered( users[ i ] ) )
            users[ i ]->OnLeadershipSuspended( *m_session );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipUsers::IsSuspended( void ) const
{GUCEF_TRACE;

    return m_isSuspended;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeadershipUsers::Reset( void )
{GUCEF_TRACE;

    m_isSuspended = false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipUsers::IsSizeAllowed( const CORE::CString& userName, UInt32 size ) const
{GUCEF_TRACE;

    UInt32 limit = m_session->GetSettings().m_leaderElection.m_maxContributionBytes;
    if ( size <= limit )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "DRNSession: The block of \"" << userName << "\" has " << size << " bytes, more than maxContributionBytes (" << limit << ")" );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipUsers::WriteContributions( TDRNLeadershipBlockVector& blocks )
{GUCEF_TRACE;

    blocks.clear();
    TUserVector users( m_users );
    for ( UInt32 i=0; i<users.size(); ++i )
    {
        if ( !IsRegistered( users[ i ] ) )
            continue;
        CDRNLeadershipBlock block;
        block.m_userName = users[ i ]->GetLeadershipUserName();
        CDRNWireWriter writer( block.m_block );
        users[ i ]->WriteContribution( *m_session, writer );
        block.m_block.SetDataSize( writer.GetOffset() );
        if ( !IsSizeAllowed( block.m_userName, writer.GetOffset() ) )
            return false;
        blocks.push_back( block );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipUsers::Take( const TDRNLeaderTakeOverAckVector& answers )
{GUCEF_TRACE;

    TUserVector users( m_users );
    for ( UInt32 i=0; i<users.size(); ++i )
    {
        if ( !IsRegistered( users[ i ] ) )
            continue;
        CORE::CString name = users[ i ]->GetLeadershipUserName();
        TDRNContributionVector contributions;
        for ( UInt32 a=0; a<answers.size(); ++a )
        {
            const TDRNLeadershipBlockVector& blocks = answers[ a ].m_blocks;
            for ( UInt32 b=0; b<blocks.size() && answers[ a ].m_isAccepted; ++b )
            {
                if ( blocks[ b ].m_userName != name )
                    continue;
                CDRNContribution contribution;
                contribution.m_peerId = answers[ a ].m_peerId;
                contribution.m_block = blocks[ b ].m_block;
                contributions.push_back( contribution );
                break;
            }
        }
        if ( !users[ i ]->OnLeadershipTaken( *m_session, contributions ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: \"" << name << "\" cannot take over the leadership" );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipUsers::AreReady( void ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_users.size(); ++i )
    {
        if ( !m_users[ i ]->IsReadyToLead( *m_session ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipUsers::WriteResumes( TDRNLeadershipBlockVector& blocks )
{GUCEF_TRACE;

    blocks.clear();
    TUserVector users( m_users );
    for ( UInt32 i=0; i<users.size(); ++i )
    {
        if ( !IsRegistered( users[ i ] ) )
            continue;
        CDRNLeadershipBlock block;
        block.m_userName = users[ i ]->GetLeadershipUserName();
        CDRNWireWriter writer( block.m_block );
        users[ i ]->WriteResume( *m_session, writer );
        block.m_block.SetDataSize( writer.GetOffset() );
        if ( !IsSizeAllowed( block.m_userName, writer.GetOffset() ) )
            return false;
        blocks.push_back( block );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLeadershipUsers::Resume( const TDRNLeadershipBlockVector& blocks )
{GUCEF_TRACE;

    m_isSuspended = false;
    bool allGoOn = true;
    TUserVector users( m_users );
    for ( UInt32 i=0; i<users.size(); ++i )
    {
        if ( !IsRegistered( users[ i ] ) )
            continue;
        CORE::CString name = users[ i ]->GetLeadershipUserName();
        const CDRNLeadershipBlock* found = GUCEF_NULL;
        for ( UInt32 b=0; b<blocks.size() && GUCEF_NULL == found; ++b )
        {
            if ( blocks[ b ].m_userName == name )
                found = &blocks[ b ];
        }
        bool goesOn = false;
        if ( GUCEF_NULL != found )
        {
            CDRNWireReader reader( found->m_block );
            goesOn = users[ i ]->OnLeadershipResumed( *m_session, reader );
        }
        if ( !goesOn )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNSession: \"" << name << "\" cannot go on under the new leader" );
            allGoOn = false;
        }
    }
    return allGoOn;
}

/*-------------------------------------------------------------------------*/

void
CDRNLeadershipUsers::OnMemberMissing( UInt32 peerId )
{GUCEF_TRACE;

    TUserVector users( m_users );
    for ( UInt32 i=0; i<users.size(); ++i )
    {
        if ( IsRegistered( users[ i ] ) )
            users[ i ]->OnMemberMissing( *m_session, peerId );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLeadershipUsers::OnMemberBack( UInt32 oldPeerId, UInt32 peerId )
{GUCEF_TRACE;

    TUserVector users( m_users );
    for ( UInt32 i=0; i<users.size(); ++i )
    {
        if ( IsRegistered( users[ i ] ) )
            users[ i ]->OnMemberBack( *m_session, oldPeerId, peerId );
    }
}

/*-------------------------------------------------------------------------*/

void
CDRNLeadershipUsers::OnMemberDropped( const CDRNDroppedMemberInfo& info )
{GUCEF_TRACE;

    TUserVector users( m_users );
    for ( UInt32 i=0; i<users.size(); ++i )
    {
        if ( IsRegistered( users[ i ] ) )
            users[ i ]->OnMemberDropped( *m_session, info );
    }
}

/*-------------------------------------------------------------------------*/

UInt64
CDRNLeadershipUsers::GetProgress( void ) const
{GUCEF_TRACE;

    UInt64 highest = 0;
    for ( UInt32 i=0; i<m_users.size(); ++i )
    {
        UInt64 progress = m_users[ i ]->GetProgress( *m_session );
        if ( progress > highest )
            highest = progress;
    }
    return highest;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
