/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "TestDRNLeadershipDriver.h"
#include "TestDRNSessionTestAccess.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef DRN::CDRNSessionTestAccess TAccess;

/** What an object of the protocol is after it went to another member. False when it cannot be written and read */
template < class T >
static bool
SendThroughWire( const T& source, T& destination )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    DRN::CDRNWireWriter writer( buffer );
    source.Write( writer );
    DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
    return destination.Read( reader ) && 0 == reader.GetRemaining();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestDRNLeadershipDriver::CPump::CPump( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestDRNLeadershipDriver::CPump::~CPump()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestDRNLeadershipDriver::CTestDRNLeadershipDriver( CPump& pump )
    : m_pump( &pump )
    , m_sessions()
    , m_newLeader( GUCEF_NULL )
    , m_roster()
    , m_answers()
    , m_term( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestDRNLeadershipDriver::~CTestDRNLeadershipDriver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeadershipDriver::AddSession( DRN::CDRNSession& session )
{GUCEF_TRACE;

    if ( !HasSession( session ) )
        m_sessions.push_back( &session );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeadershipDriver::RemoveSession( DRN::CDRNSession& session )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_sessions.size(); ++i )
    {
        if ( m_sessions[ i ] == &session )
        {
            m_sessions.erase( m_sessions.begin() + i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipDriver::HasSession( const DRN::CDRNSession& session ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_sessions.size(); ++i )
    {
        if ( m_sessions[ i ] == &session )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeadershipDriver::PumpOnce( void )
{GUCEF_TRACE;

    m_pump->PumpNodes();
    MT::ThreadDelay( 1 );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipDriver::TakeAway( DRN::CDRNSession& session, UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt32 peerId = session.GetLocalPeerId();
    RemoveSession( session );
    TAccess::CutLinks( session );
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    for ( ;; )
    {
        bool isLinked = false;
        for ( UInt32 i=0; i<m_sessions.size() && !isLinked; ++i )
            isLinked = TAccess::IsLinked( *m_sessions[ i ], peerId );
        if ( !isLinked )
            return true;
        if ( DRN::CDRNClock::NowInMilliseconds() >= end )
            return false;
        PumpOnce();
    }
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipDriver::ChangeLeader( DRN::CDRNSession& newLeader, const TSessionVector* contributors, UInt32 timeoutInMs )
{GUCEF_TRACE;

    if ( !Suspend( newLeader, contributors ) || !Take() )
        return false;
    UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( !AreReady() )
    {
        if ( DRN::CDRNClock::NowInMilliseconds() >= end )
            return false;
        PumpOnce();
    }
    return Resume();
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipDriver::Suspend( DRN::CDRNSession& newLeader, const TSessionVector* contributors )
{GUCEF_TRACE;

    m_newLeader = GUCEF_NULL;
    m_answers.clear();
    if ( !HasSession( newLeader ) )
        return false;

    ++m_term;
    for ( UInt32 i=0; i<m_sessions.size(); ++i )
    {
        DRN::CDRNSession& session = *m_sessions[ i ];
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        TAccess::GetUsers( session ).Suspend();
        bool contributes = &session == &newLeader || GUCEF_NULL == contributors;
        for ( UInt32 c=0; !contributes && c<contributors->size(); ++c )
            contributes = (*contributors)[ c ] == &session;
        if ( !contributes )
            continue;

        DRN::CDRNLeaderTakeOverAck answer;
        answer.m_term = m_term;
        answer.m_rosterVersion = TAccess::GetRosterService( session ).GetRoster().m_version;
        answer.m_peerId = session.GetLocalPeerId();
        answer.m_isAccepted = true;
        answer.m_highestTerm = m_term;
        DRN::CDRNLeaderTakeOverAck received;
        if ( !TAccess::GetUsers( session ).WriteContributions( answer.m_blocks ) || !SendThroughWire( answer, received ) )
            return false;
        m_answers.push_back( received );
    }
    m_newLeader = &newLeader;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipDriver::Take( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_newLeader )
        return false;
    MT::CScopeMutex lock( m_newLeader->GetNode().GetLock() );
    DRN::CDRNLeaderRoster roster;
    TAccess::GetRosterService( *m_newLeader ).BuildRoster( roster );
    roster.m_term = m_term;
    roster.m_leaderPeerId = m_newLeader->GetLocalPeerId();
    if ( !SendThroughWire( roster, m_roster ) )
        return false;
    return ( m_newLeader->IsSequencer() || TAccess::BecomeLeader( *m_newLeader, m_roster, m_newLeader->GetSessionTime() ) ) &&
           TAccess::GetUsers( *m_newLeader ).Take( m_answers );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipDriver::AreReady( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_newLeader )
        return false;
    MT::CScopeMutex lock( m_newLeader->GetNode().GetLock() );
    return TAccess::GetUsers( *m_newLeader ).AreReady();
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNLeadershipDriver::Resume( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_newLeader )
        return false;
    DRN::TDRNLeadershipBlockVector blocks;
    {
        MT::CScopeMutex lock( m_newLeader->GetNode().GetLock() );
        if ( !TAccess::GetUsers( *m_newLeader ).WriteResumes( blocks ) )
            return false;
    }
    bool allGoOn = true;
    for ( UInt32 i=0; i<m_sessions.size(); ++i )
    {
        DRN::CDRNSession& session = *m_sessions[ i ];
        UInt64 sessionTime = m_newLeader->GetSessionTime();
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        DRN::TDRNLeadershipBlockVector received( blocks.size() );
        for ( UInt32 b=0; b<blocks.size(); ++b )
            allGoOn = SendThroughWire( blocks[ b ], received[ b ] ) && allGoOn;
        if ( &session != m_newLeader && !TAccess::FollowLeader( session, m_roster, sessionTime ) )
        {
            allGoOn = false;
            continue;
        }
        allGoOn = TAccess::GetUsers( session ).Resume( received ) && allGoOn;
    }
    m_newLeader = GUCEF_NULL;
    return allGoOn;
}

/*-------------------------------------------------------------------------*/

const DRN::CDRNLeaderRoster&
CTestDRNLeadershipDriver::GetRoster( void ) const
{GUCEF_TRACE;

    return m_roster;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeadershipDriver::SetMissing( UInt32 peerId, UInt32 missingForMs )
{GUCEF_TRACE;

    DRN::CDRNMissingMemberInfo info;
    info.m_peerId = peerId;
    info.m_missingForMs = missingForMs;
    info.m_timesMissing = 1;
    for ( UInt32 i=0; i<m_sessions.size(); ++i )
        TAccess::NotifyMemberMissing( *m_sessions[ i ], info );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeadershipDriver::SetBack( UInt32 oldPeerId, UInt32 peerId, bool wasDropped )
{GUCEF_TRACE;

    DRN::CDRNMemberReturnInfo info;
    info.m_oldPeerId = oldPeerId;
    info.m_peerId = peerId;
    info.m_wasDropped = wasDropped;
    for ( UInt32 i=0; i<m_sessions.size(); ++i )
        TAccess::NotifyMemberBack( *m_sessions[ i ], info );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNLeadershipDriver::Drop( UInt32 peerId, DRN::CDRNDroppedMemberInfo::TReason reason )
{GUCEF_TRACE;

    DRN::CDRNDroppedMemberInfo info;
    info.m_peerId = peerId;
    info.m_term = m_term;
    info.m_reason = reason;
    for ( UInt32 i=0; i<m_sessions.size(); ++i )
        TAccess::DropMember( *m_sessions[ i ], info );
}
