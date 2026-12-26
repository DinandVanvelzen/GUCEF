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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDRNSessionTestAccess.h"
#include "TestDRNLockstepGroup.h"
#include "TestDRNLockstepCustody.h"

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
typedef DRN::CDRNLockstepRosterChange TChange;

/*-------------------------------------------------------------------------*/

/** Members that elect their leader, with a run that is some turns old */
bool
StartRun( CTestDRNLockstepGroup& group, UInt32 count, DRN::TDRNTopology topology = DRN::DRN_TOPOLOGY_PEER_TO_PEER )
{GUCEF_TRACE;

    group.elects = true;
    group.topology = topology;
    group.settings.SetHashIntervalTurns( 5 );
    group.settings.SetStallEventMs( 200 );
    return group.Start( count ) && group.PumpUntilTurn( 60, 10000 );
}

/*-------------------------------------------------------------------------*/

/** Whether all that run get so many turns further */
bool
PlayOn( CTestDRNLockstepGroup& group, UInt32 turns, UInt32 timeoutInMs = 10000 )
{GUCEF_TRACE;

    UInt32 turn = 0;
    for ( size_t i=0; i<group.peers.size(); ++i )
        if ( group.peers[ i ]->IsRunning() && group.peers[ i ]->lockstep->GetTurn() > turn )
            turn = group.peers[ i ]->lockstep->GetTurn();
    return group.PumpUntilTurn( turn + turns, timeoutInMs );
}

/*-------------------------------------------------------------------------*/

/** Whether every member that runs executed every command that the ones that run gave, each once and in order */
bool
HasEveryCommandOnce( const CTestDRNLockstepGroup& group )
{GUCEF_TRACE;

    for ( size_t giver=0; giver<group.peers.size(); ++giver )
    {
        const CTestDRNLockstepPeer& peer = *group.peers[ giver ];
        for ( size_t i=0; i<group.peers.size() && peer.IsRunning(); ++i )
            if ( group.peers[ i ]->IsRunning() && group.peers[ i ]->model.GetCommandCount( peer.lockstep->GetMemberId() ) != peer.issuedCommands )
                return false;
    }
    return group.AreModelsClean();
}

/*-------------------------------------------------------------------------*/

/** The changes of the roster in the log of a member, in the order they came, and the turns they came with */
void
GetChanges( const CTestDRNLockstepPeer& peer, GUCEF::vector< TChange >& changes, GUCEF::vector< UInt32 >& turns )
{GUCEF_TRACE;

    changes.clear();
    turns.clear();
    const DRN::CDRNLockstepLog& log = peer.lockstep->GetLog();
    DRN::CDRNLockstepTurn turn;
    bool hasHash = false;
    UInt64 hash = 0;
    for ( UInt32 i=0; i<log.GetTurnCount() && log.GetTurn( i, turn, hasHash, hash ); ++i )
    {
        for ( UInt32 n=0; n<turn.GetRosterChangeCount(); ++n )
        {
            changes.push_back( turn.GetRosterChange( n ) );
            turns.push_back( turn.GetTurn() );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Whether the things of a member are looked after by these three at every member that runs, 0 for nobody */
bool
HaveCustodians( const CTestDRNLockstepGroup& group, UInt32 ownerId, UInt32 first, UInt32 second, UInt32 third )
{GUCEF_TRACE;

    const UInt32 wanted[ CTestDRNLockstepModel::ThingsPerMember ] = { first, second, third };
    for ( size_t i=0; i<group.peers.size(); ++i )
        for ( UInt32 n=0; n<CTestDRNLockstepModel::ThingsPerMember && group.peers[ i ]->IsRunning(); ++n )
            if ( group.peers[ i ]->model.GetCustodian( ( ownerId - 1 ) * CTestDRNLockstepModel::ThingsPerMember + n ) != wanted[ n ] )
                return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** A change of the roster as it comes in a turn */
TChange
MakeChange( TChange::TKind kind, UInt32 memberId )
{GUCEF_TRACE;

    TChange change;
    change.SetKind( kind );
    change.SetMemberId( memberId );
    return change;
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNLockstepCustodyTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING DRN LockstepCustody TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "DRNLockstepCustody" );

    GUCEF_TESTFW_TESTCASE( "Test: Within a turn returns come before drops, each by member id" )
        try
        {
            DRN::CDRNLockstepSettings settings;
            DRN::CDRNLockstepSequencer sequencer;
            sequencer.Reset( settings );
            for ( UInt32 i=1; i<=6; ++i )
                sequencer.AddMember( "m", CORE::CString::Empty, i );
            sequencer.Start( 2 );
            CORE::CString whyNot;
            const UInt8 none = 0;
            DRN::CDRNLockstepTurn turn;
            ASSERT_TRUE( sequencer.DropMember( 5, DRN::DRN_LOCKSTEP_DROP_VOTED ) && sequencer.DropMember( 3, DRN::DRN_LOCKSTEP_DROP_LEFT ) );
            for ( UInt32 i=1; i<=6; ++i )
                sequencer.OnInput( i, 1, 0, &none, 1, whyNot );
            sequencer.Seal( turn );
            ASSERT_TRUE( 2 == turn.GetRosterChangeCount() && 3 == turn.GetRosterChange( 0 ).GetMemberId() && 5 == turn.GetRosterChange( 1 ).GetMemberId() );
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_DROP_LEFT == turn.GetRosterChange( 0 ).GetReason() && DRN::DRN_LOCKSTEP_DROP_VOTED == turn.GetRosterChange( 1 ).GetReason() );

            // 5 and 3 come back while 2 and 6 go
            for ( UInt32 i=5; i>=3; i-=2 )
            {
                ASSERT_TRUE( sequencer.BeginRejoin( i, 10 + i, 1 ) );
                sequencer.SetRejoinState( i, 0, 77 );
            }
            ASSERT_TRUE( sequencer.DropMember( 6, DRN::DRN_LOCKSTEP_DROP_VOTED ) );
            ASSERT_TRUE( sequencer.OnLoaded( 5, 2, 0, 77, whyNot ) && sequencer.OnProgress( 5, 2, 1, whyNot ) );
            ASSERT_TRUE( sequencer.DropMember( 2, DRN::DRN_LOCKSTEP_DROP_ALONE ) );
            ASSERT_TRUE( sequencer.OnLoaded( 3, 2, 0, 77, whyNot ) && sequencer.OnProgress( 3, 2, 1, whyNot ) );
            for ( UInt32 i=1; i<=4; i+=3 )
                ASSERT_TRUE( sequencer.OnInput( i, 1, 1, &none, 1, whyNot ) );
            REQUIRE_TRUE( sequencer.CanSeal() );
            sequencer.Seal( turn );
            const UInt32 ids[ 6 ] = { 3, 3, 5, 5, 2, 6 };
            const TChange::TKind kinds[ 6 ] = { TChange::KIND_CONNECTED, TChange::KIND_ADDED, TChange::KIND_CONNECTED, TChange::KIND_ADDED, TChange::KIND_DROPPED, TChange::KIND_DROPPED };
            REQUIRE_TRUE( 6 == turn.GetRosterChangeCount() );
            for ( UInt32 i=0; i<6; ++i )
                ASSERT_TRUE( ids[ i ] == turn.GetRosterChange( i ).GetMemberId() && kinds[ i ] == turn.GetRosterChange( i ).GetKind() );
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_DROP_ALONE == turn.GetRosterChange( 4 ).GetReason() );

            // every reason there is survives the wire
            CORE::CDynamicBuffer buffer;
            DRN::CDRNWireWriter writer( buffer );
            turn.Write( writer );
            DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
            DRN::CDRNLockstepTurn read;
            ASSERT_TRUE( read.Read( reader, settings ) && DRN::DRN_LOCKSTEP_DROP_ALONE == read.GetRosterChange( 4 ).GetReason() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A member comes back in a later turn than the one it is dropped in" )
        try
        {
            DRN::CDRNLockstepSettings settings;
            DRN::CDRNLockstepSequencer sequencer;
            sequencer.Reset( settings );
            for ( UInt32 i=1; i<=2; ++i )
                sequencer.AddMember( "m", CORE::CString::Empty, i );
            sequencer.Start( 2 );
            CORE::CString whyNot;
            const UInt8 none = 0;
            DRN::CDRNLockstepTurn turn;
            for ( UInt32 i=1; i<=2; ++i )
                sequencer.OnInput( i, 1, 0, &none, 1, whyNot );
            sequencer.Seal( turn );
            ASSERT_TRUE( sequencer.DropMember( 2, DRN::DRN_LOCKSTEP_DROP_VOTED ) && sequencer.BeginRejoin( 2, 9, 1 ) );
            sequencer.SetRejoinState( 2, 0, 5 );
            ASSERT_TRUE( sequencer.OnLoaded( 2, 2, 0, 5, whyNot ) && sequencer.OnProgress( 2, 2, 1, whyNot ) );
            ASSERT_TRUE( !sequencer.FindMember( 2 )->GetInfo().IsActive() );
            ASSERT_TRUE( sequencer.OnInput( 1, 1, 1, &none, 1, whyNot ) );
            sequencer.Seal( turn );
            ASSERT_TRUE( 2 == turn.GetRosterChangeCount() && TChange::KIND_CONNECTED == turn.GetRosterChange( 0 ).GetKind() && TChange::KIND_DROPPED == turn.GetRosterChange( 1 ).GetKind() );
            ASSERT_TRUE( sequencer.OnProgress( 2, 2, 2, whyNot ) && sequencer.FindMember( 2 )->GetInfo().IsActive() );
            ASSERT_TRUE( sequencer.OnInput( 1, 1, 2, &none, 1, whyNot ) );
            sequencer.Seal( turn );
            ASSERT_TRUE( 1 == turn.GetRosterChangeCount() && TChange::KIND_ADDED == turn.GetRosterChange( 0 ).GetKind() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The members decide to go on without one or two: all drop them in one turn, for that reason" )
        try
        {
            for ( UInt32 round=0; round<2; ++round )
            {
                CTestDRNLockstepGroup group;
                REQUIRE_TRUE( StartRun( group, 4 ) );
                REQUIRE_TRUE( group.TakeAway( 3 ) );
                group.driver.SetMissing( 4 );
                if ( 1 == round )
                {
                    REQUIRE_TRUE( group.TakeAway( 1 ) );
                    group.driver.SetMissing( 2 );
                }
                REQUIRE_TRUE( group.PumpUntilCount( group.peers[ 2 ]->stalledCount, 1, 5000 ) );
                group.PumpFor( 200 );
                group.driver.Drop( 4 );
                if ( 1 == round )
                    group.driver.Drop( 2 );
                REQUIRE_TRUE( PlayOn( group, 60 ) );
                GUCEF::vector< TChange > changes[ 2 ];
                GUCEF::vector< UInt32 > turns[ 2 ];
                GetChanges( *group.peers[ 0 ], changes[ 0 ], turns[ 0 ] );
                GetChanges( *group.peers[ 2 ], changes[ 1 ], turns[ 1 ] );
                for ( UInt32 i=0; i<2; ++i )
                {
                    REQUIRE_TRUE( 1 + round == changes[ i ].size() );
                    ASSERT_TRUE( turns[ 0 ] == turns[ 1 ] && turns[ i ][ 0 ] == turns[ i ][ round ] );
                    ASSERT_TRUE( 4 == changes[ i ][ round ].GetMemberId() && ( 0 == round || 2 == changes[ i ][ 0 ].GetMemberId() ) );
                    ASSERT_TRUE( TChange::KIND_DROPPED == changes[ i ][ 0 ].GetKind() && DRN::DRN_LOCKSTEP_DROP_VOTED == changes[ i ][ 0 ].GetReason() );
                }
                ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) && HasEveryCommandOnce( group ) && group.AreInStep( 15 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Of two members the other one goes on alone, as the host it was or as a new one" )
        try
        {
            for ( UInt32 round=0; round<2; ++round )
            {
                CTestDRNLockstepGroup group;
                REQUIRE_TRUE( StartRun( group, 2 ) );
                CTestDRNLockstepPeer& left = *group.peers[ round ];
                REQUIRE_TRUE( group.TakeAway( 1 - round ) );
                group.driver.SetMissing( 2 - round );
                REQUIRE_TRUE( group.PumpUntilCount( left.stalledCount, 1, 5000 ) );
                group.driver.Drop( 2 - round, DRN::CDRNDroppedMemberInfo::REASON_ALONE );
                if ( 1 == round )
                    REQUIRE_TRUE( group.ChangeHost( 1 ) );
                REQUIRE_TRUE( PlayOn( group, 60 ) );
                GUCEF::vector< TChange > changes;
                GUCEF::vector< UInt32 > turns;
                GetChanges( left, changes, turns );
                ASSERT_TRUE( 1 == changes.size() && 2 - round == changes[ 0 ].GetMemberId() && DRN::DRN_LOCKSTEP_DROP_ALONE == changes[ 0 ].GetReason() );
                ASSERT_TRUE( left.lockstep->IsHost() && group.PumpUntilQuiet( 10000 ) && HasEveryCommandOnce( group ) && group.AreInStep( 0 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The lockstep run leaves a missing member to the session: no time, no vote and no host drops it" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetDropAfterMs( 700 );
            REQUIRE_TRUE( StartRun( group, 3 ) );
            group.peers[ 2 ]->frozen = true;
            group.driver.SetMissing( 3 );
            REQUIRE_TRUE( group.PumpUntilCount( group.peers[ 0 ]->stalledCount, 1, 5000 ) && group.PumpUntilCount( group.peers[ 1 ]->stalledCount, 1, 5000 ) );
            ASSERT_TRUE( !group.peers[ 0 ]->lockstep->Vote( 3, true ) && !group.peers[ 1 ]->lockstep->Vote( 3, true ) && !group.peers[ 0 ]->lockstep->DropMember( 3 ) );
            group.PumpFor( 2000 );
            ASSERT_TRUE( group.peers[ 0 ]->IsRunning() && group.peers[ 0 ]->droppedMembers.empty() );
            group.driver.SetBack( 3, 3 );
            group.peers[ 2 ]->frozen = false;
            REQUIRE_TRUE( PlayOn( group, 60 ) );
            ASSERT_TRUE( group.peers[ 0 ]->droppedMembers.empty() && group.peers[ 2 ]->IsRunning() );
            ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) && HasEveryCommandOnce( group ) && group.AreInStep( 15 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member that is heard but gives no input is dropped as without an election, counted from when it was heard again" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetDropAfterMs( 1000 );
            group.nodeSettings.m_ownThread = true;
            REQUIRE_TRUE( StartRun( group, 3 ) );
            group.peers[ 2 ]->frozen = true;
            group.driver.SetMissing( 3 );
            group.PumpFor( 1500 );
            ASSERT_TRUE( group.peers[ 0 ]->droppedMembers.empty() );
            group.driver.SetBack( 3, 3 );
            group.PumpFor( 500 );
            ASSERT_TRUE( group.peers[ 0 ]->droppedMembers.empty() );
            ASSERT_TRUE( group.PumpUntilSize( group.peers[ 1 ]->droppedMembers, 1, 3000 ) );
            GUCEF::vector< TChange > changes;
            GUCEF::vector< UInt32 > turns;
            REQUIRE_TRUE( PlayOn( group, 20 ) );
            GetChanges( *group.peers[ 0 ], changes, turns );
            ASSERT_TRUE( 1 == changes.size() && DRN::DRN_LOCKSTEP_DROP_TIMEOUT == changes[ 0 ].GetReason() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A dropped member comes back as another peer with a new host in between, while a second one is dropped" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( StartRun( group, 5 ) );
            CORE::CDynamicBuffer token( group.peers[ 4 ]->lockstep->GetRejoinToken() );
            REQUIRE_TRUE( group.TakeAway( 4 ) );
            group.driver.SetMissing( 5 );
            group.driver.Drop( 5 );
            REQUIRE_TRUE( PlayOn( group, 20 ) );
            REQUIRE_TRUE( group.TakeAway( 0 ) && group.ChangeHost( 1 ) );
            group.driver.Drop( 1 );
            REQUIRE_TRUE( PlayOn( group, 20 ) );
            group.endpoint = group.peers[ 1 ]->GetOwnEndpoint();
            CTestDRNLockstepPeer* back = group.AddPeer( &token );
            REQUIRE_TRUE( GUCEF_NULL != back && group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_RUNNING, 15000 ) );
            REQUIRE_TRUE( group.TakeAway( 3 ) );
            group.driver.Drop( 4 );
            REQUIRE_TRUE( group.PumpUntilSize( group.peers[ 1 ]->addedMembers, 1, 10000 ) && PlayOn( group, 100 ) );
            GUCEF::vector< TChange > changes[ 2 ];
            GUCEF::vector< UInt32 > turns[ 2 ];
            GetChanges( *group.peers[ 1 ], changes[ 0 ], turns[ 0 ] );
            GetChanges( *group.peers[ 2 ], changes[ 1 ], turns[ 1 ] );
            ASSERT_TRUE( changes[ 0 ].size() == changes[ 1 ].size() && turns[ 0 ] == turns[ 1 ] );
            bool isAdded = false;
            for ( size_t i=0; i<changes[ 0 ].size(); ++i )
                isAdded = isAdded || ( TChange::KIND_ADDED == changes[ 0 ][ i ].GetKind() && 5 == changes[ 0 ][ i ].GetMemberId() && changes[ 0 ][ i ].GetPeerId() == back->session->GetLocalPeerId() && back->session->GetLocalPeerId() > 5 );
            ASSERT_TRUE( isAdded && 5 == back->lockstep->GetMemberId() );
            // it has its place back and can lose it again
            REQUIRE_TRUE( group.TakeAway( 5 ) );
            group.driver.Drop( 6 );
            REQUIRE_TRUE( PlayOn( group, 40 ) );
            ASSERT_TRUE( 4 == group.peers[ 2 ]->droppedMembers.size() && group.PumpUntilQuiet( 10000 ) && group.AreInStep( 20 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A game of two teams shares out what a lost player had, and gives it back, the same at everyone" )
        try
        {
            CTestDRNLockstepGroup group;
            group.teams = 2;            // 1, 3, 5 and 2, 4, 6
            REQUIRE_TRUE( StartRun( group, 6 ) );
            CORE::CDynamicBuffer tokens[ 6 ];
            for ( UInt32 i=0; i<6; ++i )
                tokens[ i ] = group.peers[ i ]->lockstep->GetRejoinToken();

            // several teammates
            REQUIRE_TRUE( group.TakeAway( 4 ) );
            group.driver.Drop( 5 );
            REQUIRE_TRUE( PlayOn( group, 30 ) );
            ASSERT_TRUE( HaveCustodians( group, 5, 1, 3, 1 ) && HaveCustodians( group, 1, 0, 0, 0 ) && HaveCustodians( group, 6, 0, 0, 0 ) );
            const UInt32 orders = group.peers[ 0 ]->model.GetOrderCount( 13 );
            REQUIRE_TRUE( PlayOn( group, 60 ) );
            ASSERT_TRUE( group.peers[ 0 ]->model.GetOrderCount( 13 ) > orders );

            // a custodian goes: what it had and what it held, one teammate is left
            REQUIRE_TRUE( group.TakeAway( 2 ) );
            group.driver.Drop( 3 );
            REQUIRE_TRUE( PlayOn( group, 30 ) );
            ASSERT_TRUE( HaveCustodians( group, 3, 1, 1, 1 ) && HaveCustodians( group, 5, 1, 1, 1 ) );

            // it comes back: its own things only
            CTestDRNLockstepPeer* back = group.AddPeer( &tokens[ 2 ] );
            REQUIRE_TRUE( GUCEF_NULL != back && group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_RUNNING, 15000 ) );
            REQUIRE_TRUE( group.PumpUntilSize( group.peers[ 1 ]->addedMembers, 1, 10000 ) && PlayOn( group, 30 ) );
            ASSERT_TRUE( 3 == back->lockstep->GetMemberId() && HaveCustodians( group, 3, 0, 0, 0 ) && HaveCustodians( group, 5, 1, 1, 1 ) );

            // a change of host changes nothing, the old host that is dropped is a dropped player like others
            REQUIRE_TRUE( group.ChangeHost( 1 ) && PlayOn( group, 30 ) );
            ASSERT_TRUE( HaveCustodians( group, 5, 1, 1, 1 ) );
            REQUIRE_TRUE( group.TakeAway( 0 ) );
            group.driver.Drop( 1 );
            REQUIRE_TRUE( PlayOn( group, 30 ) );
            ASSERT_TRUE( HaveCustodians( group, 1, 3, 3, 3 ) && HaveCustodians( group, 5, 3, 3, 3 ) );

            // the last of the team, a second loss for it
            REQUIRE_TRUE( group.TakeAway( 6 ) );
            group.driver.Drop( 7 );
            REQUIRE_TRUE( PlayOn( group, 30 ) );
            ASSERT_TRUE( HaveCustodians( group, 1, 0, 0, 0 ) && HaveCustodians( group, 3, 0, 0, 0 ) && HaveCustodians( group, 5, 0, 0, 0 ) );

            // the first one that was lost comes back to the new host
            group.endpoint = group.peers[ 1 ]->GetOwnEndpoint();
            CTestDRNLockstepPeer* last = group.AddPeer( &tokens[ 4 ] );
            REQUIRE_TRUE( GUCEF_NULL != last && group.PumpUntilState( *last, TSession::LOCKSTEPSTATE_RUNNING, 15000 ) );
            const UInt32 ordersBefore = last->model.GetOrderCount( 12 );
            REQUIRE_TRUE( PlayOn( group, 100 ) );
            ASSERT_TRUE( 5 == last->lockstep->GetMemberId() && last->model.GetOrderCount( 12 ) > ordersBefore && HaveCustodians( group, 1, 0, 0, 0 ) );
            ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) && group.AreInStep( 20 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: In a turn with returns and drops the game takes back first and shares out after all are gone" )
        try
        {
            DRN::CDRNLockstepRunInfo info;
            for ( UInt32 i=1; i<=8; ++i )
            {
                DRN::CDRNLockstepMemberInfo member;
                member.SetMemberId( i );
                member.SetIsActive( true );
                info.GetMembers().push_back( member );
            }
            CTestDRNLockstepModel models[ 2 ];
            CORE::CDynamicBuffer state;
            for ( UInt32 round=0; round<2; ++round )
            {
                CTestDRNLockstepModel& model = models[ round ];
                model.teams = 2;
                ASSERT_TRUE( model.BeginLockstepRun( info ) );
                DRN::CDRNLockstepTurn turn;
                turn.Clear( 0 );
                turn.AddRosterChange( MakeChange( TChange::KIND_DROPPED, 1 ) );
                model.SimulateLockstepTick( turn, 0 );
                ASSERT_TRUE( 3 == model.GetCustodian( 0 ) && 5 == model.GetCustodian( 1 ) && 7 == model.GetCustodian( 2 ) );
                // 1 comes back, two of its team go: none of them gets what the other one had
                turn.Clear( 1 );
                turn.AddRosterChange( MakeChange( TChange::KIND_ADDED, 1 ) );
                turn.AddRosterChange( MakeChange( TChange::KIND_DROPPED, 3 ) );
                turn.AddRosterChange( MakeChange( TChange::KIND_DROPPED, 5 ) );
                model.SimulateLockstepTick( turn, 0 );
                ASSERT_TRUE( 0 == model.GetCustodian( 0 ) && 0 == model.GetCustodian( 1 ) && 0 == model.GetCustodian( 2 ) );
                for ( UInt32 thing=6; thing<9; ++thing )
                    ASSERT_TRUE( ( 0 == thing % 2 ? 1u : 7u ) == model.GetCustodian( thing ) && ( 0 == ( thing + 6 ) % 2 ? 1u : 7u ) == model.GetCustodian( thing + 6 ) );
            }
            ASSERT_TRUE( models[ 0 ].GetLockstepStateHash() == models[ 1 ].GetLockstepStateHash() );
            CTestDRNLockstepModel loaded;
            loaded.teams = 2;
            ASSERT_TRUE( models[ 0 ].SaveLockstepState( state ) && loaded.LoadLockstepState( state ) && loaded.GetLockstepStateHash() == models[ 0 ].GetLockstepStateHash() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The members decide to end: the run ends with the name of what they chose" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( StartRun( group, 3 ) );
            for ( UInt32 i=0; i<3; ++i )
                DRN::CDRNSessionTestAccess::CloseByVote( *group.peers[ i ]->session, "technical fault" );
            for ( UInt32 i=0; i<3; ++i )
            {
                ASSERT_TRUE( group.PumpUntilState( *group.peers[ i ], TSession::LOCKSTEPSTATE_ENDED, 5000 ) );
                ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_BY_VOTE == group.peers[ i ]->lockstep->GetEndReason() && "technical fault" == group.peers[ i ]->lockstep->GetEndText() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMPLETED DRN LockstepCustody TESTS" );
}
