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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestDRNLockstepGroup.h"
#include "TestDRNLockstepRawEnd.h"
#include "TestDRNLockstep.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define REQUIRE_TRUE(t) do { if ( !(t) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw CORE::CString( "required: " #t ); } } while ( 0 )

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef DRN::CDRNLockstep TSession;

/*-------------------------------------------------------------------------*/

/** Until the session of the peer is there, or gone */
bool
PumpUntilActive( CTestDRNLockstepGroup& group, CTestDRNLockstepPeer& peer, bool active, UInt32 timeoutInMs )
{GUCEF_TRACE;

    for ( UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs; DRN::CDRNClock::NowInMilliseconds() < end; )
    {
        if ( active == peer.session->IsActive() )
            return true;
        group.PumpFor( 5 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNLockstepSessionTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING DRN lockstep session TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "DRNLockstepSession" );

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A run waits for every member of the session, and one that comes later and stays out is taken out of the session" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetJoinTimeoutMs( 1500 );
            REQUIRE_TRUE( group.Open( 2 ) );
            TSession& host = *group.peers[ 0 ]->lockstep;
            TSession::TPeerIdVector outside;
            host.GetPeersOutside( outside );
            ASSERT_TRUE( outside.empty() );

            CTestDRNLockstepPeer* onlooker = group.AddIdlePeer();
            REQUIRE_TRUE( onlooker->JoinSessionOnly( group.endpoint ) && PumpUntilActive( group, *onlooker, true, 5000 ) );
            host.GetPeersOutside( outside );
            REQUIRE_TRUE( 1 == outside.size() && onlooker->session->GetLocalPeerId() == outside[ 0 ] );
            ASSERT_TRUE( !host.Start( group.runData ) && TSession::LOCKSTEPSTATE_READY == host.GetState() );
            // before the start nobody is hurried
            group.PumpFor( 2000 );
            ASSERT_TRUE( onlooker->session->IsActive() );
            REQUIRE_TRUE( onlooker->OpenLockstep( group.settings ) && group.PumpUntilState( *onlooker, TSession::LOCKSTEPSTATE_READY, 5000 ) );
            host.GetPeersOutside( outside );
            ASSERT_TRUE( outside.empty() );
            REQUIRE_TRUE( group.StartOpen() );

            CTestDRNLockstepPeer* late = group.AddIdlePeer();
            REQUIRE_TRUE( late->JoinSessionOnly( group.endpoint ) && PumpUntilActive( group, *late, true, 5000 ) );
            host.GetPeersOutside( outside );
            ASSERT_TRUE( 1 == outside.size() );
            group.PumpFor( 500 );
            ASSERT_TRUE( late->session->IsActive() );
            ASSERT_TRUE( PumpUntilActive( group, *late, false, 5000 ) );
            UInt32 turn = host.GetTurn();
            REQUIRE_TRUE( group.PumpUntilTurn( turn + 100, 10000 ) );
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( group.peers[ i ]->IsRunning() && group.peers[ i ]->droppedMembers.empty() && 0 == group.peers[ i ]->stalledCount );
            host.GetPeersOutside( outside );
            ASSERT_TRUE( outside.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: With onlookers allowed the run starts without them and leaves them alone" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetJoinTimeoutMs( 1000 );
            group.settings.SetIsEveryMemberNeeded( false );
            REQUIRE_TRUE( group.Open( 2 ) );
            CTestDRNLockstepPeer* onlooker = group.AddIdlePeer();
            REQUIRE_TRUE( onlooker->JoinSessionOnly( group.endpoint ) && PumpUntilActive( group, *onlooker, true, 5000 ) );
            REQUIRE_TRUE( group.peers[ 0 ]->lockstep->Start( group.runData ) );
            REQUIRE_TRUE( group.PumpUntilState( *group.peers[ 1 ], TSession::LOCKSTEPSTATE_RUNNING, 5000 ) );
            group.PumpFor( 2500 );
            TSession::TPeerIdVector outside;
            group.peers[ 0 ]->lockstep->GetPeersOutside( outside );
            ASSERT_TRUE( 1 == outside.size() && onlooker->session->IsActive() );
            ASSERT_TRUE( group.peers[ 0 ]->IsRunning() && group.peers[ 1 ]->IsRunning() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A session has one run after the other, through the server" )
        try
        {
            CTestDRNLockstepGroup group;
            group.topology = DRN::DRN_TOPOLOGY_CLIENT_SERVER;
            REQUIRE_TRUE( group.Start( 3 ) );
            for ( UInt32 round=0; round<3; ++round )
            {
                REQUIRE_TRUE( group.PumpUntilTurn( 60, 10000 ) );
                ASSERT_TRUE( group.AreModelsClean( 0 == round ) );
                ASSERT_TRUE( !group.peers[ 0 ]->lockstep->Open( group.peers[ 0 ]->model, "host" ) );

                // in the first round the members are the first to leave and to come back, then the host is
                for ( UInt32 i=0; i<3; ++i )
                {
                    CTestDRNLockstepPeer& peer = *group.peers[ 0 == round ? 2-i : i ];
                    ASSERT_TRUE( peer.lockstep->Close() );
                    group.PumpFor( 1 == round ? 0 : 30 );
                }
                for ( UInt32 i=1; i<3; ++i )
                    ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), group.peers[ i ]->lockstep->GetLog(), 4 ) );
                group.settings.SetContentId( "test of round " + CORE::ToString( round ) );
                for ( UInt32 i=0; i<3; ++i )
                {
                    CTestDRNLockstepPeer& peer = *group.peers[ 0 == round ? 2-i : i ];
                    REQUIRE_TRUE( peer.OpenLockstep( group.settings ) );
                    group.PumpFor( 1 == round ? 0 : 30 );
                }
                for ( UInt32 i=1; i<3; ++i )
                    REQUIRE_TRUE( group.PumpUntilState( *group.peers[ i ], TSession::LOCKSTEPSTATE_READY, 10000 ) );
                REQUIRE_TRUE( group.StartOpen() );
                ASSERT_TRUE( round+2 == group.peers[ 1 ]->startedCount && group.settings.GetContentId() == group.peers[ 1 ]->lockstep->GetSettings().GetContentId() );
            }
            REQUIRE_TRUE( group.PumpUntilTurn( 60, 10000 ) );
            for ( UInt32 i=1; i<3; ++i )
                ASSERT_TRUE( group.peers[ i ]->IsRunning() && 0 == group.peers[ i ]->desyncCount );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A session has one run after the other, peer to peer" )
        try
        {
            CTestDRNLockstepGroup group;
            group.topology = DRN::DRN_TOPOLOGY_PEER_TO_PEER;
            REQUIRE_TRUE( group.Start( 3 ) );
            for ( UInt32 round=0; round<3; ++round )
            {
                REQUIRE_TRUE( group.PumpUntilTurn( 60, 10000 ) );
                ASSERT_TRUE( group.AreModelsClean( 0 == round ) );
                ASSERT_TRUE( !group.peers[ 0 ]->lockstep->Open( group.peers[ 0 ]->model, "host" ) );

                // in the first round the members are the first to leave and to come back, then the host is
                for ( UInt32 i=0; i<3; ++i )
                {
                    CTestDRNLockstepPeer& peer = *group.peers[ 0 == round ? 2-i : i ];
                    ASSERT_TRUE( peer.lockstep->Close() );
                    group.PumpFor( 1 == round ? 0 : 30 );
                }
                for ( UInt32 i=1; i<3; ++i )
                    ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), group.peers[ i ]->lockstep->GetLog(), 4 ) );
                group.settings.SetContentId( "test of round " + CORE::ToString( round ) );
                for ( UInt32 i=0; i<3; ++i )
                {
                    CTestDRNLockstepPeer& peer = *group.peers[ 0 == round ? 2-i : i ];
                    REQUIRE_TRUE( peer.OpenLockstep( group.settings ) );
                    group.PumpFor( 1 == round ? 0 : 30 );
                }
                for ( UInt32 i=1; i<3; ++i )
                    REQUIRE_TRUE( group.PumpUntilState( *group.peers[ i ], TSession::LOCKSTEPSTATE_READY, 10000 ) );
                REQUIRE_TRUE( group.StartOpen() );
                ASSERT_TRUE( round+2 == group.peers[ 1 ]->startedCount && group.settings.GetContentId() == group.peers[ 1 ]->lockstep->GetSettings().GetContentId() );
            }
            REQUIRE_TRUE( group.PumpUntilTurn( 60, 10000 ) );
            for ( UInt32 i=1; i<3; ++i )
                ASSERT_TRUE( group.peers[ i ]->IsRunning() && 0 == group.peers[ i ]->desyncCount );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member closes the run and takes its place again on the same session" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( group.Start( 3 ) );
            REQUIRE_TRUE( group.PumpUntilTurn( 40, 10000 ) );
            CTestDRNLockstepPeer& member = *group.peers[ 2 ];
            REQUIRE_TRUE( member.lockstep->Close() );
            REQUIRE_TRUE( member.OpenLockstep( group.settings, &member.lockstep->GetRejoinToken() ) );
            REQUIRE_TRUE( group.PumpUntilState( member, TSession::LOCKSTEPSTATE_RUNNING, 10000 ) );
            // the member can be back before the host is at the turn that takes it out
            REQUIRE_TRUE( group.PumpUntilSize( group.peers[ 0 ]->droppedMembers, 1, 5000 ) );
            ASSERT_TRUE( 3 == member.lockstep->GetMemberId() && 1 == group.peers[ 0 ]->droppedMembers.size() );
            REQUIRE_TRUE( group.PumpUntilSize( group.peers[ 1 ]->addedMembers, 1, 5000 ) );
            UInt32 turn = group.peers[ 0 ]->lockstep->GetTurn();
            REQUIRE_TRUE( group.PumpUntilTurn( turn + 100, 10000 ) );
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( group.peers[ i ]->IsRunning() && 0 == group.peers[ i ]->desyncCount );
            ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), member.lockstep->GetLog(), 5 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member whose session joins again takes its place again with the same objects" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( group.Start( 3 ) );
            REQUIRE_TRUE( group.PumpUntilTurn( 40, 10000 ) );
            CTestDRNLockstepPeer& member = *group.peers[ 2 ];
            CORE::CDynamicBuffer token( member.lockstep->GetRejoinToken() );
            REQUIRE_TRUE( member.JoinSessionAgain( group.endpoint ) );
            ASSERT_TRUE( TSession::LOCKSTEPSTATE_CLOSED == member.lockstep->GetState() );
            REQUIRE_TRUE( member.OpenLockstep( group.settings, &token ) );
            REQUIRE_TRUE( group.PumpUntilState( member, TSession::LOCKSTEPSTATE_RUNNING, 10000 ) );
            ASSERT_TRUE( 3 == member.lockstep->GetMemberId() );
            UInt32 turn = group.peers[ 0 ]->lockstep->GetTurn();
            REQUIRE_TRUE( group.PumpUntilTurn( turn + 100, 10000 ) );
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( group.peers[ i ]->IsRunning() && 0 == group.peers[ i ]->desyncCount );
            ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), member.lockstep->GetLog(), 5 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Who closes is gone at once: the others go on without a member, and end without the host" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( group.Start( 3 ) );
            REQUIRE_TRUE( group.PumpUntilTurn( 40, 10000 ) );
            ASSERT_TRUE( group.peers[ 2 ]->lockstep->Close() );
            REQUIRE_TRUE( group.PumpUntilSize( group.peers[ 0 ]->droppedMembers, 1, 700 ) && group.PumpUntilSize( group.peers[ 1 ]->droppedMembers, 1, 700 ) );
            ASSERT_TRUE( 3 == group.peers[ 0 ]->droppedMembers[ 0 ] && 0 == group.peers[ 0 ]->stalledCount && 0 == group.peers[ 1 ]->stalledCount );
            UInt32 turn = group.peers[ 0 ]->lockstep->GetTurn();
            REQUIRE_TRUE( group.PumpUntilTurn( turn + 50, 10000 ) );
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->Close() );
            ASSERT_TRUE( group.PumpUntilState( *group.peers[ 1 ], TSession::LOCKSTEPSTATE_ENDED, 700 ) );
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_BY_HOST == group.peers[ 1 ]->lockstep->GetEndReason() );
            ASSERT_TRUE( group.peers[ 1 ]->session->IsActive() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A run cannot be closed from within its own events" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( group.Open( 2 ) );
            group.peers[ 1 ]->closeInEvent = true;
            group.peers[ 1 ]->closedInEvent = true;
            REQUIRE_TRUE( group.StartOpen() );
            ASSERT_TRUE( 1 == group.peers[ 1 ]->startedCount && !group.peers[ 1 ]->closedInEvent );
            ASSERT_TRUE( group.PumpUntilTurn( 40, 10000 ) && group.peers[ 1 ]->IsRunning() );
            ASSERT_TRUE( group.peers[ 1 ]->lockstep->Close() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A session that is not configured for it has no run" )
        try
        {
            CTestDRNLockstepGroup group;
            group.endpoint = CTestDRNLockstepGroup::MakeEndpoint( "udp", CTestDRNLockstepGroup::NextPort(), CORE::CString::Empty );
            CTestDRNLockstepPeer* host = group.AddIdlePeer();
            REQUIRE_TRUE( host->HostSessionOnly( group.endpoint, group.settings, DRN::DRN_TOPOLOGY_CLIENT_SERVER, false ) );
            ASSERT_TRUE( !host->OpenLockstep( group.settings ) );
            CTestDRNLockstepPeer* member = group.AddPeer();
            REQUIRE_TRUE( GUCEF_NULL != member && group.PumpUntilState( *member, TSession::LOCKSTEPSTATE_ENDED, 5000 ) );
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_REFUSED == member->lockstep->GetEndReason() );
            ASSERT_TRUE( member->session->IsActive() && !member->session->GetSettings().m_lockstep.IsEnabled() );

            // settings that cannot work are found when the session is hosted, not at the start
            CTestDRNLockstepPeer* wrong = group.AddIdlePeer();
            DRN::CDRNLockstepSettings settings( group.settings );
            settings.SetTicksPerTurn( 0 );
            ASSERT_TRUE( !wrong->HostSessionOnly( CTestDRNLockstepGroup::MakeEndpoint( "udp", CTestDRNLockstepGroup::NextPort(), CORE::CString::Empty ), settings ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A hello for a run that is over is not answered" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( group.Open( 2 ) );
            CTestDRNLockstepPeer* peer = group.AddIdlePeer();
            REQUIRE_TRUE( peer->JoinSessionOnly( group.endpoint ) );
            CTestDRNLockstepRawEnd raw( *peer->session );
            for ( UInt32 i=0; i<5000 && GUCEF_NULL == peer->session->FindStream( DRN::CDRNLockstepProtocol::TurnStreamName ); ++i )
                group.PumpFor( 1 );
            REQUIRE_TRUE( raw.Publish( false ) );
            REQUIRE_TRUE( raw.SendHello( group.settings.GetContentId(), CORE::CDynamicBuffer(), DRN::CDRNLockstepProtocol::Version, true ) );
            group.PumpFor( 500 );
            ASSERT_TRUE( 0 == raw.memberId && 0 == raw.refusal );
            REQUIRE_TRUE( raw.SendHello( group.settings.GetContentId(), CORE::CDynamicBuffer() ) );
            ASSERT_TRUE( group.PumpUntilCount( raw.memberId, 3, 5000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
