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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSESSIONTESTACCESS_H
#define GUCEF_DRN_TESTAPP_TESTDRNSESSIONTESTACCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The friend of CDRNSession that the tests of the leadership use: the parts, the links and the simple forms of taking
 *  over and following, without an election. Defined by the test application only. Every call takes the node lock.
 */
class CDRNSessionTestAccess
{
    public:

    static CDRNReconnector& GetReconnector( CDRNSession& session )          { return *session.m_reconnector; }
    static CDRNLeadershipUsers& GetUsers( CDRNSession& session )            { return *session.m_leadershipUsers; }
    static CDRNRosterService& GetRosterService( CDRNSession& session )      { return *session.m_rosterService; }
    static CDRNMeshLinks& GetMeshLinks( CDRNSession& session )              { return *session.m_meshLinks; }
    static CDRNLeaderService& GetLeaderService( CDRNSession& session )      { return *session.m_leaderService; }
    /** As if so many members were in the session */
    static UInt32 SetMemberCount( CDRNSession& session, UInt32 count )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        UInt32 before = session.m_memberCount;
        session.m_memberCount = count;
        return before;
    }
    static UInt32 GetMemberSlotCount( const CDRNSession& session )          { return (UInt32) session.m_members.size(); }

    /** As if the clock of the leader the session time was counted with ran elsewhere: the nodes of a test have one clock */
    static void ShiftSessionEpoch( CDRNSession& session, UInt64 microseconds )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        session.m_sessionEpoch -= microseconds;
    }

    static bool HasSequencerLink( CDRNSession& session )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        return GUCEF_NULL != session.GetSequencerLink();
    }

    /** Hands a session message to a member as if it came over the link with the other one, or with its leader (0) */
    static void HandleSessionMessage( CDRNSession& session, UInt32 fromPeerId, UInt32 opcode, const CORE::CDynamicBuffer& payload )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        const CDRNSession::CMember* member = session.GetMember( 0 == fromPeerId ? session.m_sequencerPeerId : fromPeerId );
        CDRNPeerLink* link = GUCEF_NULL == member ? GUCEF_NULL : session.GetAnyLink( *member );
        if ( GUCEF_NULL == link )
            return;
        CDRNLinkMessage message;
        message.m_msgClass = DRN_MSGCLASS_SESSION;
        message.m_opcode = opcode;
        message.m_payload.LinkTo( payload.GetConstBufferPtr(), payload.GetDataSize() );
        session.HandleSessionMessage( link, message );
    }

    /** Puts a part of the test in the place of the one that gets the opcode; NULL leaves it. Returns the one it replaces */
    static CIDRNSessionPart* SwapPart( CDRNSession& session, UInt32 opcode, CIDRNSessionPart* part )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        CIDRNSessionPart* old = session.GetPartOf( opcode );
        for ( UInt32 i=0; i<CDRNSession::PartCount && GUCEF_NULL != part; ++i )
        {
            if ( session.m_parts[ i ] == old )
                session.m_parts[ i ] = part;
        }
        return old;
    }

    static bool SendPartMessage( CDRNSession& session, UInt32 toPeerId, UInt32 opcode, const CORE::CDynamicBuffer& payload )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        return session.SendPartMessage( toPeerId, opcode, payload );
    }

    static bool BecomeLeader( CDRNSession& session, const CDRNLeaderRoster& roster, UInt64 sessionTime )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        return session.BecomeLeader( roster, sessionTime );
    }

    static bool FollowLeader( CDRNSession& session, const CDRNLeaderRoster& roster, UInt64 sessionTime )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        return session.FollowLeader( roster, sessionTime );
    }

    static void NotifyMemberMissing( CDRNSession& session, const CDRNMissingMemberInfo& info )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        session.NotifyMemberMissing( info );
    }

    static void NotifyMemberBack( CDRNSession& session, const CDRNMemberReturnInfo& info )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        session.NotifyMemberBack( info );
    }

    /** As a decision of the members does it: the users and the application hear of it, then the member is removed */
    static void DropMember( CDRNSession& session, const CDRNDroppedMemberInfo& info )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        session.NotifyMemberDropped( info );
        session.RemoveMember( info.m_peerId, DRN_LEAVE_BY_VOTE, true );
    }

    static void CloseByVote( CDRNSession& session, const CORE::CString& choiceName )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        session.CloseByVote( choiceName );
    }

    static bool IsLinked( CDRNSession& session, UInt32 peerId )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        return session.m_meshLinks->IsLinked( peerId );
    }

    /** Whether the leader counts the member, and how long ago the newest packet that the member says it has was sent */
    static bool IsCounted( CDRNSession& session, UInt32 peerId, UInt64& ageUs )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        const CDRNSession::CMember* member = session.GetMember( peerId );
        CDRNPeerLink* link = GUCEF_NULL == member ? GUCEF_NULL : session.GetAnyLink( *member );
        if ( GUCEF_NULL == link )
            return false;
        const UInt64 now = CDRNClock::NowInMicroseconds();
        ageUs = now > link->GetLastSentThatArrived() ? now - link->GetLastSentThatArrived() : 0;
        return session.m_rosterService->IsHeardByClock( peerId, now );
    }

    /** The link with a member that carries no data, NULL if there is none */
    static CDRNPeerLinkPtr GetStandbyLink( CDRNSession& session, UInt32 peerId )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        const CDRNSession::CMember* member = session.GetMember( peerId );
        return GUCEF_NULL == member ? CDRNPeerLinkPtr() : member->standbyLink;
    }

    /** Closes every link of the session as if the process ended, the session itself says nothing */
    static void CutLinks( CDRNSession& session )
    {
        MT::CScopeMutex lock( session.GetNode().GetLock() );
        TDRNPeerLinkVector links;
        for ( UInt32 i=0; i<session.m_members.size(); ++i )
        {
            CDRNSession::CMember* member = session.m_members[ i ];
            if ( GUCEF_NULL == member )
                continue;
            if ( !member->link.IsNULL() )
                links.push_back( member->link );
            if ( !member->standbyLink.IsNULL() )
                links.push_back( member->standbyLink );
            member->link.Unlink();
            member->standbyLink.Unlink();
        }
        for ( UInt32 i=0; i<links.size(); ++i )
        {
            links[ i ]->SetSessionBinding( GUCEF_NULL, 0 );
            links[ i ]->Close( DRN_LINKREASON_CLOSED_BY_APP, "taken away" );
        }
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNSESSIONTESTACCESS_H ? */
