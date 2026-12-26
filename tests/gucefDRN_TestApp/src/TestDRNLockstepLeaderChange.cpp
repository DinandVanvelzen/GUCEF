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
#include "TestDRNLockstepLeaderChange.h"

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

/** The same without the driver: the sessions elect by themselves */
bool
StartElectingRun( CTestDRNLockstepGroup& group, UInt32 count, DRN::TDRNTopology topology )
{GUCEF_TRACE;

    group.electsItself = true;
    if ( !StartRun( group, count, topology ) )
        return false;
    // who is a member has to be known to all before one is lost
    for ( UInt32 tries=0; tries<10000; ++tries )
    {
        bool isSettled = true;
        for ( UInt32 i=0; i<count && isSettled; ++i )
        {
            MT::CScopeMutex lock( group.peers[ i ]->session->GetNode().GetLock() );
            const DRN::CDRNRosterService& service = DRN::CDRNSessionTestAccess::GetRosterService( *group.peers[ i ]->session );
            isSettled = service.GetRoster().m_members.size() == count && GUCEF_NULL == service.GetRosterUnderWay();
        }
        if ( isSettled )
            return true;
        group.PumpFor( 1 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Until one of these members (a bit each) is the host of all of them in a later term. Its place, -1 when there is none */
Int32
WaitForHost( CTestDRNLockstepGroup& group, UInt32 members, UInt32 afterTerm, UInt32 timeoutInMs = 30000 )
{GUCEF_TRACE;

    const UInt64 end = DRN::CDRNClock::NowInMilliseconds() + timeoutInMs;
    while ( DRN::CDRNClock::NowInMilliseconds() < end )
    {
        Int32 host = -1;
        bool isAgreed = true;
        UInt32 hostMemberId = 0;
        for ( UInt32 i=0; i<group.peers.size() && isAgreed; ++i )
        {
            if ( 0 == ( members & ( 1u << i ) ) )
                continue;
            const CTestDRNLockstepPeer& peer = *group.peers[ i ];
            isAgreed = peer.IsRunning() && peer.session->GetTerm() > afterTerm && !peer.session->IsElecting() &&
                       ( 0 == hostMemberId || peer.lockstep->GetHostMemberId() == hostMemberId );
            hostMemberId = peer.lockstep->GetHostMemberId();
            if ( peer.lockstep->IsHost() )
                host = (Int32) i;
        }
        if ( isAgreed && host >= 0 && group.peers[ host ]->lockstep->GetMemberId() == hostMemberId )
            return host;
        group.PumpFor( 1 );
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

/** As the members decide it: the leader drops a missing member */
bool
DropAtHost( CTestDRNLockstepGroup& group, UInt32 host, UInt32 peerId )
{GUCEF_TRACE;

    DRN::TDRNPeerIdVector peerIds;
    peerIds.push_back( peerId );
    MT::CScopeMutex lock( group.peers[ host ]->session->GetNode().GetLock() );
    return DRN::CDRNSessionTestAccess::GetRosterService( *group.peers[ host ]->session ).DropMembers( peerIds, DRN::CDRNDroppedMemberInfo::REASON_VOTED );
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

/** Works some members of the group for a while, the others hang */
void
PumpOnly( CTestDRNLockstepGroup& group, UInt32 members, UInt32 milliseconds )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<group.peers.size(); ++i )
        group.peers[ i ]->frozen = 0 == ( members & ( 1u << i ) );
    group.PumpFor( milliseconds );
    for ( UInt32 i=0; i<group.peers.size(); ++i )
        group.peers[ i ]->frozen = false;
}

/*-------------------------------------------------------------------------*/

/** A run of three members of which so many turns are known */
void
MakeHistory( DRN::CDRNLockstepHistory& history, UInt32 turnCount, UInt32 ownMemberId = 2, UInt32 seed = 0 )
{GUCEF_TRACE;

    DRN::CDRNLockstepRunInfo info;
    info.GetSettings().SetMaxInputDelayTurns( 8 );
    for ( UInt32 i=1; i<=3; ++i )
    {
        DRN::CDRNLockstepMemberInfo member;
        member.SetMemberId( i );
        member.SetPeerId( i );
        member.SetIsActive( true );
        member.SetEpoch( 1 );
        info.GetMembers().push_back( member );
    }
    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( "start", 5, digest );
    history.Begin( info, ownMemberId, 1, 1, 0, digest, 3 );
    for ( UInt32 i=0; i<turnCount; ++i )
    {
        DRN::CDRNLockstepTurn turn;
        turn.Clear( i );
        UInt32 command = i + seed;
        turn.AddCommand( 1, &command, sizeof( command ) );
        CORE::CDynamicBuffer buffer;
        DRN::CDRNWireWriter writer( buffer );
        turn.Write( writer );
        history.Add( static_cast< const UInt8* >( buffer.GetConstBufferPtr() ), writer.GetOffset() );
    }
}

/*-------------------------------------------------------------------------*/

DRN::CDRNLockstepPosition
MakePosition( UInt32 peerId, const DRN::CDRNLockstepHistory& history, UInt32 maxTurnBytes )
{GUCEF_TRACE;

    DRN::CDRNLockstepPosition position;
    position.Set( history, maxTurnBytes );
    position.SetPeerId( peerId );
    return position;
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDRNLockstepLeaderChangeTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING DRN LockstepLeaderChange TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "DRNLockstepLeaderChange" );

    GUCEF_TESTFW_TESTCASE( "Test: A new host takes the furthest turns that are true, and no others" )
        try
        {
            typedef DRN::CDRNLockstepTakeOver TTakeOver;
            DRN::CDRNLockstepHistory own;
            DRN::CDRNLockstepHistory further;
            MakeHistory( own, 20 );
            MakeHistory( further, 24, 3 );
            ASSERT_TRUE( own.GetNextTurn() == 20 && further.GetNextTurn() == 24 && 0 != memcmp( own.GetDigest(), further.GetDigest(), CORE::CSha256::DigestSize ) );
            ASSERT_TRUE( 0 == memcmp( own.GetDigest(), further.GetDigestBefore( 20 ), CORE::CSha256::DigestSize ) );
            // a run keeps as many turns as members can be apart
            ASSERT_TRUE( 10 == own.GetFirstTurn() && GUCEF_NULL == own.GetTurn( 9 ) && GUCEF_NULL != own.GetTurn( 10 ) && GUCEF_NULL == own.GetTurn( 20 ) );

            TTakeOver takeOver;
            TTakeOver::TPositionVector positions;
            ASSERT_TRUE( takeOver.Begin( own, positions, 2 ) && takeOver.IsReady() && 20 == takeOver.GetHistory().GetNextTurn() );
            positions.push_back( MakePosition( 3, further, 100000 ) );
            ASSERT_TRUE( takeOver.Begin( own, positions, 2 ) && takeOver.IsReady() && 24 == takeOver.GetHistory().GetNextTurn() && 4 == takeOver.GetAddedTurns().size() );

            // the turns do not fit with it: they are asked for
            positions[ 0 ] = MakePosition( 3, further, 20 );
            ASSERT_TRUE( positions[ 0 ].GetTurnCount() < 4 );
            REQUIRE_TRUE( takeOver.Begin( own, positions, 2 ) && !takeOver.IsReady() && 3 == takeOver.GetHolder() && 20 == takeOver.GetWantedTurn() );
            CORE::CDynamicBuffer answer;
            {
                DRN::CDRNWireWriter writer( answer );
                writer.WriteVarUInt32( 4 );
                for ( UInt32 i=20; i<24; ++i )
                    writer.WriteSizedBytes( further.GetTurn( i )->GetConstBufferPtr(), further.GetTurn( i )->GetDataSize() );
                answer.SetDataSize( writer.GetOffset() );
            }
            {
                DRN::CDRNWireReader reader( answer );
                takeOver.OnTurns( 2, reader );          // nobody asked this one
                ASSERT_TRUE( !takeOver.IsReady() );
                takeOver.OnTurns( 3, reader );
                ASSERT_TRUE( takeOver.IsReady() && 24 == takeOver.GetHistory().GetNextTurn() && 0 == memcmp( takeOver.GetHistory().GetDigest(), further.GetDigest(), CORE::CSha256::DigestSize ) );
            }
            // it gives none, or does not answer
            {
                REQUIRE_TRUE( takeOver.Begin( own, positions, 2 ) && 3 == takeOver.GetHolder() );
                CORE::CDynamicBuffer none;
                DRN::CDRNWireWriter writer( none );
                writer.WriteVarUInt32( 0 );
                none.SetDataSize( writer.GetOffset() );
                DRN::CDRNWireReader reader( none );
                takeOver.OnTurns( 3, reader );
                ASSERT_TRUE( takeOver.IsReady() && 20 == takeOver.GetHistory().GetNextTurn() );
                REQUIRE_TRUE( takeOver.Begin( own, positions, 2 ) );
                takeOver.SkipHolder();
                ASSERT_TRUE( takeOver.IsReady() && 20 == takeOver.GetHistory().GetNextTurn() );
            }
            // turns that are not the ones the others have: the next best is taken
            DRN::CDRNLockstepHistory liar;
            DRN::CDRNLockstepHistory honest;
            MakeHistory( liar, 25, 3, 7 );
            MakeHistory( honest, 22, 1 );
            positions.clear();
            positions.push_back( MakePosition( 3, liar, 100000 ) );
            positions.push_back( MakePosition( 1, honest, 100000 ) );
            ASSERT_TRUE( takeOver.Begin( own, positions, 2 ) && takeOver.IsReady() && 22 == takeOver.GetHistory().GetNextTurn() );
            // further than two members can be apart
            MakeHistory( liar, 40, 3 );
            positions[ 0 ] = MakePosition( 3, liar, 100000 );
            ASSERT_TRUE( takeOver.Begin( own, positions, 2 ) && takeOver.IsReady() && 22 == takeOver.GetHistory().GetNextTurn() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Who has no part in the run, or has other turns than a later host, does not become its host" )
        try
        {
            DRN::CDRNLockstepTakeOver takeOver;
            DRN::CDRNLockstepTakeOver::TPositionVector positions;
            DRN::CDRNLockstepHistory none;
            DRN::CDRNLockstepHistory other;
            MakeHistory( other, 20, 3 );
            ASSERT_TRUE( takeOver.Begin( none, positions, 5 ) && takeOver.IsReady() );
            positions.push_back( MakePosition( 3, none, 1000 ) );
            ASSERT_TRUE( takeOver.Begin( none, positions, 5 ) && takeOver.IsReady() );
            positions.push_back( MakePosition( 3, other, 1000 ) );
            ASSERT_TRUE( !takeOver.Begin( none, positions, 5 ) && !takeOver.IsReady() );

            // the other one went on with a host of term 2 from turn 20, this one has turns of the old host beyond that
            other.Follow( 2, 3, 20, other.GetDigest() );
            ASSERT_TRUE( 2 == other.GetTerm() && 3 == other.GetHostMemberId() );
            DRN::CDRNLockstepHistory own;
            MakeHistory( own, 22 );
            positions.clear();
            positions.push_back( MakePosition( 3, other, 1000 ) );
            ASSERT_TRUE( !takeOver.Begin( own, positions, 5 ) );
            // a term that the session never had
            MakeHistory( own, 18 );
            ASSERT_TRUE( takeOver.Begin( own, positions, 1 ) && 18 == takeOver.GetHistory().GetNextTurn() );
            ASSERT_TRUE( takeOver.Begin( own, positions, 5 ) && 20 == takeOver.GetHistory().GetNextTurn() && 2 == takeOver.GetHistory().GetTerm() );

            // it learns the same from the new host
            ASSERT_TRUE( own.IsInRun() );
            own.Follow( 2, 3, 20, other.GetDigest() );
            ASSERT_TRUE( own.IsInRun() && 1 == own.GetTerm() );     // two turns are still to come
            own.Add( static_cast< const UInt8* >( other.GetTurn( 18 )->GetConstBufferPtr() ), other.GetTurn( 18 )->GetDataSize() );
            own.Add( static_cast< const UInt8* >( other.GetTurn( 19 )->GetConstBufferPtr() ), other.GetTurn( 19 )->GetDataSize() );
            ASSERT_TRUE( own.IsInRun() && 2 == own.GetTerm() );
            MakeHistory( own, 21 );
            own.Follow( 2, 3, 20, other.GetDigest() );
            ASSERT_TRUE( own.HasDiverged() && !own.IsInRun() );
            MakeHistory( own, 20, 2, 9 );
            own.Follow( 2, 3, 20, other.GetDigest() );
            ASSERT_TRUE( own.HasDiverged() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: What members tell a new host and the new host tells them survives the wire, a cut one is refused" )
        try
        {
            DRN::CDRNLockstepHistory history;
            MakeHistory( history, 20 );
            CORE::CDynamicBuffer buffer;
            {
                DRN::CDRNWireWriter writer( buffer );
                MakePosition( 2, history, 60 ).Write( writer );
                DRN::CDRNLockstepPosition read;
                DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
                ASSERT_TRUE( read.Read( reader ) && read.IsInRun() && 20 == read.GetNextTurn() && read.GetTurnCount() > 0 && read.GetTurnCount() < 10 );
                for ( UInt32 size=0; size<writer.GetOffset(); ++size )
                {
                    DRN::CDRNWireReader cut( buffer.GetConstBufferPtr(), size );
                    ASSERT_TRUE( !read.Read( cut ) );
                }
            }
            {
                DRN::CDRNLockstepResume resume;
                resume.Set( history, 4 );
                DRN::CDRNWireWriter writer( buffer );
                resume.Write( writer );
                DRN::CDRNLockstepResume read;
                DRN::CDRNWireReader reader( buffer.GetConstBufferPtr(), writer.GetOffset() );
                ASSERT_TRUE( read.Read( reader ) && read.HasRun() && 4 == read.GetTerm() && 20 == read.GetNextTurn() && 2 == read.GetHostMemberId() && 3 == read.GetMembers().size() );
                for ( UInt32 size=0; size<writer.GetOffset(); ++size )
                {
                    DRN::CDRNWireReader cut( buffer.GetConstBufferPtr(), size );
                    ASSERT_TRUE( !read.Read( cut ) );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A sequencer that goes on needs all input again, compares the open hashes again and knows the members by the hash of their token" )
        try
        {
            DRN::CDRNLockstepSettings settings;
            settings.SetHashIntervalTurns( 5 );
            settings.SetMaxInputDelayTurns( 10 );
            DRN::CDRNLockstepRunInfo::TMemberInfoVector members;
            UInt8 tokens[ 3 ][ DRN::CDRNLockstepProtocol::TokenSize ];
            for ( UInt32 i=1; i<=3; ++i )
            {
                memset( tokens[ i-1 ], (int) i, sizeof( tokens[ i-1 ] ) );
                UInt8 hash[ CORE::CSha256::DigestSize ];
                CORE::CSha256::Hash( tokens[ i-1 ], sizeof( tokens[ i-1 ] ), hash );
                DRN::CDRNLockstepMemberInfo member;
                member.SetMemberId( i );
                member.SetPeerId( i );
                member.SetIsActive( true );
                member.SetEpoch( i );
                member.SetTokenHash( hash );
                members.push_back( member );
            }
            DRN::CDRNLockstepSequencer sequencer;
            sequencer.Resume( settings, members, 2, 33, 4, false );
            CORE::CString whyNot;
            ASSERT_TRUE( 33 == sequencer.GetNextTurn() && 4 == sequencer.GetInputDelay() && 2 == sequencer.GetHostMemberId() && 4 == DRN::CDRNLockstepSequencer::GetResumeRound( settings, 33 ) );
            const UInt8 none = 0;
            ASSERT_TRUE( !sequencer.OnInput( 1, 1, 32, &none, 1, whyNot ) && !sequencer.OnInput( 1, 1, 34, &none, 1, whyNot ) );
            for ( UInt32 i=1; i<=3; ++i )
            {
                ASSERT_TRUE( !sequencer.CanSeal() );
                ASSERT_TRUE( !sequencer.OnResumed( i, i, 3, whyNot ) );                                 // older than what is compared
                ASSERT_TRUE( sequencer.OnResumed( i, i, 4 + i / 3, whyNot ) && !sequencer.OnResumed( i, i, 5, whyNot ) );
                ASSERT_TRUE( sequencer.OnInput( i, i, 33, &none, 1, whyNot ) );
            }
            ASSERT_TRUE( sequencer.CanSeal() );
            // member 3 has no hash of round 4, the others differ in it
            DRN::CDRNLockstepDesyncInfo desync;
            ASSERT_TRUE( sequencer.OnHash( 1, 1, 24, 7, whyNot ) && !sequencer.TakeDesync( desync ) && sequencer.OnHash( 2, 2, 24, 8, whyNot ) );
            ASSERT_TRUE( sequencer.TakeDesync( desync ) && 24 == desync.GetTurn() && 2 == desync.GetMemberIds().size() );

            ASSERT_TRUE( sequencer.FindMember( 1 ) == sequencer.FindMemberByToken( tokens[ 0 ], sizeof( tokens[ 0 ] ) ) );
            ASSERT_TRUE( GUCEF_NULL == sequencer.FindMemberByToken( tokens[ 1 ], sizeof( tokens[ 1 ] ) ) );      // the host itself
            ASSERT_TRUE( !sequencer.FindMember( 1 )->HasToken() );
            ASSERT_TRUE( !sequencer.DropMember( 2, DRN::DRN_LOCKSTEP_DROP_VOTED ) && sequencer.DropMember( 1, DRN::DRN_LOCKSTEP_DROP_VOTED ) );

            // nobody has the oldest round: it goes on with the first one somebody has
            sequencer.Resume( settings, members, 1, 33, 4, false );
            for ( UInt32 i=1; i<=3; ++i )
                ASSERT_TRUE( sequencer.OnResumed( i, i, 5, whyNot ) );
            ASSERT_TRUE( sequencer.OnHash( 1, 1, 29, 1, whyNot ) && sequencer.OnHash( 2, 2, 29, 1, whyNot ) && sequencer.OnHash( 3, 3, 29, 2, whyNot ) );
            ASSERT_TRUE( sequencer.TakeDesync( desync ) && 29 == desync.GetTurn() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A member knows its commands again in a sealed turn, and sees when they were changed" )
        try
        {
            DRN::CDRNLockstepSettings settings;
            settings.SetMaxInputDelayTurns( 4 );
            DRN::CDRNLockstepSentInput sent;
            DRN::CDRNLockstepTurn turn;
            ASSERT_TRUE( sent.IsInTurn( turn, 2 ) );
            sent.Reset( settings );
            CORE::CDynamicBuffer body;
            DRN::CDRNWireWriter writer( body );
            writer.WriteVarUInt32( 2 );
            writer.WriteSizedBytes( "abc", 3 );
            writer.WriteSizedBytes( "de", 2 );
            sent.AddInput( 7, static_cast< const UInt8* >( body.GetConstBufferPtr() ), writer.GetOffset() );
            turn.Clear( 7 );
            turn.AddCommand( 1, "zz", 2 );
            ASSERT_TRUE( !sent.IsInTurn( turn, 2 ) );           // left out
            turn.AddCommand( 2, "abc", 3 );
            ASSERT_TRUE( !sent.IsInTurn( turn, 2 ) );
            turn.AddCommand( 2, "de", 2 );
            turn.AddCommand( 3, "abc", 3 );
            ASSERT_TRUE( sent.IsInTurn( turn, 2 ) );
            turn.AddCommand( 2, "f", 1 );
            ASSERT_TRUE( !sent.IsInTurn( turn, 2 ) );           // one more
            turn.Clear( 7 );
            turn.AddCommand( 2, "abd", 3 );
            turn.AddCommand( 2, "de", 2 );
            ASSERT_TRUE( !sent.IsInTurn( turn, 2 ) );
            turn.Clear( 8 );
            turn.AddCommand( 2, "abd", 3 );
            ASSERT_TRUE( sent.IsInTurn( turn, 2 ) );            // nothing is known of that one
            ASSERT_TRUE( GUCEF_NULL != sent.GetInput( 7 ) && GUCEF_NULL == sent.GetInput( 2 ) );
            sent.AddInput( 12, static_cast< const UInt8* >( body.GetConstBufferPtr() ), writer.GetOffset() );
            ASSERT_TRUE( GUCEF_NULL == sent.GetInput( 7 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The host is lost: another member goes on with the run, every command counts once and all stay equal" )
        try
        {
            const DRN::TDRNTopology topologies[ 2 ] = { DRN::DRN_TOPOLOGY_PEER_TO_PEER, DRN::DRN_TOPOLOGY_CLIENT_SERVER };
            for ( UInt32 round=0; round<2; ++round )
            {
                CTestDRNLockstepGroup group;
                REQUIRE_TRUE( StartRun( group, 4, topologies[ round ] ) );
                REQUIRE_TRUE( group.TakeAway( 0 ) );
                ASSERT_TRUE( group.peers[ 1 ]->IsRunning() && group.peers[ 2 ]->IsRunning() && group.peers[ 3 ]->IsRunning() );
                REQUIRE_TRUE( group.ChangeHost( 2 ) );
                group.PumpFor( 50 );
                ASSERT_TRUE( group.peers[ 2 ]->lockstep->IsHost() && !group.peers[ 1 ]->lockstep->IsHost() );
                for ( UInt32 i=1; i<4; ++i )
                    ASSERT_TRUE( 3 == group.peers[ i ]->lockstep->GetHostMemberId() && 1 == group.peers[ i ]->startedCount );
                // the old host is a member that is waited for, until the session goes on without it
                ASSERT_TRUE( group.PumpUntilCount( group.peers[ 1 ]->stalledCount, 1, 5000 ) );
                group.PumpFor( 500 );
                ASSERT_TRUE( group.peers[ 1 ]->droppedMembers.empty() && group.peers[ 1 ]->lockstep->IsStalled() );
                group.driver.Drop( 1 );
                REQUIRE_TRUE( PlayOn( group, 100 ) );
                for ( UInt32 i=1; i<4; ++i )
                {
                    REQUIRE_TRUE( 1 == group.peers[ i ]->droppedMembers.size() );
                    ASSERT_TRUE( 1 == group.peers[ i ]->droppedMembers[ 0 ] && group.peers[ 1 ]->droppedAtTurn[ 0 ] == group.peers[ i ]->droppedAtTurn[ 0 ] );
                    ASSERT_TRUE( group.peers[ i ]->resumedCount == group.peers[ i ]->stalledCount && 1 == group.peers[ i ]->model.beginCount );
                }
                ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) );
                ASSERT_TRUE( HasEveryCommandOnce( group ) && group.AreInStep( 20 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The members elect another host by themselves when it is lost, and the run goes on" )
        try
        {
            const DRN::TDRNTopology topologies[ 2 ] = { DRN::DRN_TOPOLOGY_PEER_TO_PEER, DRN::DRN_TOPOLOGY_CLIENT_SERVER };
            for ( UInt32 round=0; round<2; ++round )
            {
                CTestDRNLockstepGroup group;
                REQUIRE_TRUE( StartElectingRun( group, 4, topologies[ round ] ) );
                REQUIRE_TRUE( group.TakeAway( 0 ) );
                const Int32 host = WaitForHost( group, 0xE, 1 );
                REQUIRE_TRUE( host > 0 );
                group.PumpFor( 500 );
                REQUIRE_TRUE( DropAtHost( group, (UInt32) host, 1 ) );
                ASSERT_TRUE( group.PumpUntilSize( group.peers[ 1 ]->droppedMembers, 1, 10000 ) );
                REQUIRE_TRUE( PlayOn( group, 100, 20000 ) );
                ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) );
                ASSERT_TRUE( HasEveryCommandOnce( group ) && group.AreInStep( 20 ) );
                for ( UInt32 i=1; i<4; ++i )
                    ASSERT_TRUE( 1 == group.peers[ i ]->startedCount && 0 == group.peers[ i ]->endedCount && 1 == group.peers[ i ]->model.beginCount );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The host hands over the leadership of the session and plays on" )
        try
        {
            const DRN::TDRNTopology topologies[ 2 ] = { DRN::DRN_TOPOLOGY_PEER_TO_PEER, DRN::DRN_TOPOLOGY_CLIENT_SERVER };
            for ( UInt32 round=0; round<2; ++round )
            {
                CTestDRNLockstepGroup group;
                REQUIRE_TRUE( StartElectingRun( group, 4, topologies[ round ] ) );
                REQUIRE_TRUE( group.peers[ 0 ]->session->HandOverLeadership() );
                REQUIRE_TRUE( WaitForHost( group, 0xF, 1 ) > 0 );
                REQUIRE_TRUE( PlayOn( group, 100, 20000 ) );
                ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) );
                ASSERT_TRUE( HasEveryCommandOnce( group ) && group.AreInStep( 20 ) );
                for ( UInt32 i=0; i<4; ++i )
                    ASSERT_TRUE( group.peers[ i ]->IsRunning() && 1 == group.peers[ i ]->startedCount && group.peers[ i ]->droppedMembers.empty() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The elected host asks a member for the turns that did not fit, over whatever link they have" )
        try
        {
            const DRN::TDRNTopology topologies[ 2 ] = { DRN::DRN_TOPOLOGY_PEER_TO_PEER, DRN::DRN_TOPOLOGY_CLIENT_SERVER };
            for ( UInt32 round=0; round<2; ++round )
            {
                CTestDRNLockstepGroup group;
                group.settings.SetInputDelayTurns( 12 );
                group.settings.SetAdaptsInputDelay( false );
                group.maxContributionBytes = 300;       // what is left of it takes no turn
                group.notEligible = 8;                  // the one with the turns
                REQUIRE_TRUE( StartElectingRun( group, 4, topologies[ round ] ) );
                PumpOnly( group, 2 | 4 | 8, 80 );
                PumpOnly( group, 1 | 8, 40 );
                const UInt64 mostTurns = group.peers[ 3 ]->lockstep->GetProgress( *group.peers[ 3 ]->session );
                REQUIRE_TRUE( mostTurns > group.peers[ 1 ]->lockstep->GetProgress( *group.peers[ 1 ]->session ) );
                REQUIRE_TRUE( mostTurns > group.peers[ 2 ]->lockstep->GetProgress( *group.peers[ 2 ]->session ) );
                REQUIRE_TRUE( group.TakeAway( 0 ) );
                const Int32 host = WaitForHost( group, 0xE, 1 );
                REQUIRE_TRUE( 1 == host || 2 == host );
                group.PumpFor( 200 );
                for ( UInt32 i=1; i<4; ++i )
                {
                    ASSERT_TRUE( mostTurns == group.peers[ i ]->lockstep->GetProgress( *group.peers[ i ]->session ) );
                    ASSERT_TRUE( 1 == group.peers[ i ]->startedCount );
                }
                REQUIRE_TRUE( DropAtHost( group, (UInt32) host, 1 ) );
                REQUIRE_TRUE( group.PumpUntilSize( group.peers[ 1 ]->droppedMembers, 1, 10000 ) );
                REQUIRE_TRUE( PlayOn( group, 60, 20000 ) );
                ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) );
                ASSERT_TRUE( HasEveryCommandOnce( group ) && group.AreInStep( 20 ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The leadership goes round all members and stays with one: nobody notices in the simulation" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( StartRun( group, 3 ) );
            const UInt32 hosts[ 6 ] = { 1, 2, 2, 0, 1, 0 };
            for ( UInt32 i=0; i<6; ++i )
            {
                REQUIRE_TRUE( group.ChangeHost( hosts[ i ] ) );
                REQUIRE_TRUE( PlayOn( group, 40 ) );
                for ( UInt32 n=0; n<3; ++n )
                    ASSERT_TRUE( group.peers[ n ]->IsRunning() && ( n == hosts[ i ] ) == group.peers[ n ]->lockstep->IsHost() && hosts[ i ] + 1 == group.peers[ n ]->lockstep->GetHostMemberId() );
            }
            ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) );
            ASSERT_TRUE( HasEveryCommandOnce( group ) && group.AreInStep( 40 ) );
            for ( UInt32 n=0; n<3; ++n )
                ASSERT_TRUE( 1 == group.peers[ n ]->startedCount && 0 == group.peers[ n ]->endedCount && group.peers[ n ]->droppedMembers.empty() && 1 == group.peers[ n ]->model.beginCount );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Turns that only one member got are given to the new host, with its answer or asked for" )
        try
        {
            for ( UInt32 round=0; round<2; ++round )
            {
                CTestDRNLockstepGroup group;
                group.settings.SetInputDelayTurns( 12 );
                group.settings.SetAdaptsInputDelay( false );
                group.maxContributionBytes = 0 == round ? 0 : 300;      // what is left of it takes no turn
                REQUIRE_TRUE( StartRun( group, 4 ) );
                // all give input the host has not seen, then only member 4 hears of the turns it seals with that
                PumpOnly( group, 2 | 4 | 8, 80 );
                PumpOnly( group, 1 | 8, 40 );
                const UInt64 mostTurns = group.peers[ 3 ]->lockstep->GetProgress( *group.peers[ 3 ]->session );
                ASSERT_TRUE( mostTurns > group.peers[ 1 ]->lockstep->GetProgress( *group.peers[ 1 ]->session ) );
                group.peers[ 1 ]->frozen = true;
                group.peers[ 2 ]->frozen = true;
                CTestDRNLeadershipDriver::TSessionVector all;
                for ( UInt32 i=1; i<4; ++i )
                    all.push_back( group.peers[ i ]->session );
                // what is on its way to them is lost
                DRN::CDRNSessionTestAccess::CutLinks( *group.peers[ 0 ]->session );
                group.driver.RemoveSession( *group.peers[ 0 ]->session );
                group.peers[ 0 ]->Stop( true );
                REQUIRE_TRUE( group.driver.Suspend( *group.peers[ 1 ]->session, &all ) );
                group.peers[ 1 ]->frozen = false;
                group.peers[ 2 ]->frozen = false;
                REQUIRE_TRUE( group.driver.Take() );
                ASSERT_TRUE( group.driver.AreReady() == ( 0 == round ) );
                for ( UInt32 i=0; i<5000 && !group.driver.AreReady(); ++i )
                    group.PumpFor( 1 );
                REQUIRE_TRUE( group.driver.AreReady() && group.driver.Resume() );
                group.PumpFor( 100 );
                for ( UInt32 i=1; i<4; ++i )
                    ASSERT_TRUE( group.peers[ i ]->IsRunning() && mostTurns == group.peers[ i ]->lockstep->GetProgress( *group.peers[ i ]->session ) );
                group.driver.Drop( 1 );
                REQUIRE_TRUE( PlayOn( group, 60 ) );
                ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) );
                ASSERT_TRUE( HasEveryCommandOnce( group ) && group.AreInStep( 20 ) );
                for ( UInt32 i=1; i<4; ++i )
                    ASSERT_TRUE( 1 == group.peers[ i ]->startedCount );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Turns that only the old host has count for nobody: it gets the state of the new one and is in step again" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetInputDelayTurns( 12 );
            group.settings.SetAdaptsInputDelay( false );
            REQUIRE_TRUE( StartRun( group, 3 ) );
            // the others give input the host has not seen, then it seals turns that nobody gets
            PumpOnly( group, 2 | 4, 80 );
            PumpOnly( group, 1, 40 );
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->GetProgress( *group.peers[ 0 ]->session ) > group.peers[ 1 ]->lockstep->GetProgress( *group.peers[ 1 ]->session ) );
            // the old host does not get to say what it has
            REQUIRE_TRUE( group.ChangeHost( 1, 0 ) );
            ASSERT_TRUE( group.PumpUntilCount( group.peers[ 0 ]->startedCount, 2, 10000 ) );
            ASSERT_TRUE( !group.peers[ 0 ]->lockstep->IsHost() && 1 == group.peers[ 0 ]->model.loadCount && 0 == group.peers[ 0 ]->endedCount );
            REQUIRE_TRUE( PlayOn( group, 100 ) );
            ASSERT_TRUE( 1 == group.peers[ 1 ]->startedCount && 1 == group.peers[ 2 ]->startedCount && group.peers[ 1 ]->droppedMembers.empty() );
            ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) );
            ASSERT_TRUE( group.AreInStep( 15 ) && 0 == group.peers[ 1 ]->model.turnErrors );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The new host is lost too, before anybody went on with it" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( StartRun( group, 4 ) );
            REQUIRE_TRUE( group.TakeAway( 0 ) );
            // nobody works between the two: the first change is not carried out yet
            REQUIRE_TRUE( group.driver.Suspend( *group.peers[ 1 ]->session ) && group.driver.Take() && group.driver.AreReady() && group.driver.Resume() );
            ASSERT_TRUE( !group.peers[ 1 ]->lockstep->IsHost() );
            REQUIRE_TRUE( group.TakeAway( 1 ) );
            REQUIRE_TRUE( group.ChangeHost( 3 ) );
            group.driver.Drop( 1 );
            group.driver.Drop( 2 );
            REQUIRE_TRUE( PlayOn( group, 60 ) );
            ASSERT_TRUE( group.peers[ 3 ]->lockstep->IsHost() && 2 == group.peers[ 2 ]->droppedMembers.size() && group.peers[ 2 ]->droppedAtTurn[ 0 ] == group.peers[ 2 ]->droppedAtTurn[ 1 ] );
            ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) );
            ASSERT_TRUE( HasEveryCommandOnce( group ) && group.AreInStep( 15 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A round that fails after the new host was chosen leaves nothing behind" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( StartRun( group, 3 ) );
            REQUIRE_TRUE( group.driver.Suspend( *group.peers[ 1 ]->session ) && group.driver.Take() );
            DRN::TDRNLeadershipBlockVector blocks;
            ASSERT_TRUE( DRN::CDRNSessionTestAccess::GetUsers( *group.peers[ 1 ]->session ).WriteResumes( blocks ) );
            // what a member had is carried out, nothing more without a leader; one can have a turn the others did not get
            group.PumpFor( 300 );
            UInt32 turnsWithoutLeader[ 3 ];
            for ( UInt32 i=0; i<3; ++i )
                turnsWithoutLeader[ i ] = group.peers[ i ]->lockstep->GetTurn();
            group.PumpFor( 200 );
            for ( UInt32 i=0; i<3; ++i )
                ASSERT_TRUE( group.peers[ i ]->IsRunning() && turnsWithoutLeader[ i ] == group.peers[ i ]->lockstep->GetTurn() );
            REQUIRE_TRUE( group.ChangeHost( 2 ) && PlayOn( group, 40 ) );
            REQUIRE_TRUE( group.ChangeHost( 1 ) && PlayOn( group, 40 ) );
            ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) );
            ASSERT_TRUE( HasEveryCommandOnce( group ) && group.AreInStep( 15 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member that lost its connection takes its place again with the new host and its old token" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( StartRun( group, 4 ) );
            CORE::CDynamicBuffer hostToken( group.peers[ 0 ]->lockstep->GetRejoinToken() );
            CORE::CDynamicBuffer memberToken( group.peers[ 3 ]->lockstep->GetRejoinToken() );
            ASSERT_TRUE( DRN::CDRNLockstepProtocol::TokenSize == hostToken.GetDataSize() && hostToken != memberToken );
            REQUIRE_TRUE( group.ChangeHost( 1 ) && PlayOn( group, 20 ) );
            group.endpoint = group.peers[ 1 ]->GetOwnEndpoint();
            // one that is dropped, and one that is back before that: the old host
            REQUIRE_TRUE( group.TakeAway( 3 ) );
            group.driver.Drop( 4 );
            REQUIRE_TRUE( PlayOn( group, 20 ) );
            CTestDRNLockstepPeer* back = group.AddPeer( &memberToken );
            REQUIRE_TRUE( GUCEF_NULL != back && group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_RUNNING, 15000 ) );
            ASSERT_TRUE( 4 == back->lockstep->GetMemberId() && 2 == back->lockstep->GetHostMemberId() && back->lockstep->GetRejoinToken() == memberToken );
            ASSERT_TRUE( group.PumpUntilSize( group.peers[ 2 ]->addedMembers, 1, 10000 ) && 4 == group.peers[ 2 ]->addedMembers[ 0 ] );
            REQUIRE_TRUE( group.TakeAway( 0 ) );
            CTestDRNLockstepPeer* oldHost = group.AddPeer( &hostToken );
            REQUIRE_TRUE( GUCEF_NULL != oldHost && group.PumpUntilState( *oldHost, TSession::LOCKSTEPSTATE_RUNNING, 15000 ) );
            ASSERT_TRUE( 1 == oldHost->lockstep->GetMemberId() && !oldHost->lockstep->IsHost() );
            REQUIRE_TRUE( PlayOn( group, 100 ) );
            // they are members like any other: one of them can be the host after this
            REQUIRE_TRUE( group.ChangeHost( 4 ) && PlayOn( group, 60 ) );
            ASSERT_TRUE( back->lockstep->IsHost() && 4 == oldHost->lockstep->GetHostMemberId() );
            ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) && group.AreInStep( 20 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member that is joining again when the host changes joins again with the new one" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( StartRun( group, 3 ) );
            CORE::CDynamicBuffer token( group.peers[ 2 ]->lockstep->GetRejoinToken() );
            REQUIRE_TRUE( group.TakeAway( 2 ) );
            group.driver.Drop( 3 );
            REQUIRE_TRUE( PlayOn( group, 10 ) );
            group.peers[ 0 ]->model.paddingBytes = 3000000;
            CTestDRNLockstepPeer* back = group.AddPeer( &token );
            REQUIRE_TRUE( GUCEF_NULL != back && group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_LOADING, 15000 ) );
            REQUIRE_TRUE( group.ChangeHost( 1 ) );
            ASSERT_TRUE( group.PumpUntilCount( back->startedCount, 1, 15000 ) && 1 == back->model.loadCount );
            ASSERT_TRUE( group.PumpUntilSize( group.peers[ 0 ]->addedMembers, 1, 10000 ) );
            REQUIRE_TRUE( PlayOn( group, 60 ) );
            ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) && group.AreInStep( 10 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The old host with turns nobody has and a member that was joining at it both join again with the new host" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetInputDelayTurns( 12 );
            group.settings.SetAdaptsInputDelay( false );
            REQUIRE_TRUE( StartRun( group, 3 ) );
            CORE::CDynamicBuffer token( group.peers[ 2 ]->lockstep->GetRejoinToken() );
            REQUIRE_TRUE( group.TakeAway( 2 ) );
            group.driver.Drop( 3 );
            REQUIRE_TRUE( PlayOn( group, 20 ) );
            group.peers[ 0 ]->model.paddingBytes = 3000000;
            CTestDRNLockstepPeer* back = group.AddPeer( &token );
            REQUIRE_TRUE( GUCEF_NULL != back && group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_LOADING, 15000 ) );
            PumpOnly( group, 2, 80 );
            PumpOnly( group, 1, 40 );
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->GetProgress( *group.peers[ 0 ]->session ) > group.peers[ 1 ]->lockstep->GetProgress( *group.peers[ 1 ]->session ) );
            REQUIRE_TRUE( group.ChangeHost( 1, 0 ) );
            ASSERT_TRUE( group.PumpUntilCount( group.peers[ 0 ]->startedCount, 2, 15000 ) );
            ASSERT_TRUE( group.PumpUntilCount( back->startedCount, 1, 15000 ) );
            REQUIRE_TRUE( PlayOn( group, 60 ) );
            ASSERT_TRUE( back->IsRunning() && group.peers[ 0 ]->IsRunning() && 2 == back->lockstep->GetHostMemberId() );
            ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) && group.AreInStep( 10 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Without a started run the change of host ends it, the members of the next one start again" )
        try
        {
            CTestDRNLockstepGroup group;
            group.elects = true;
            group.topology = DRN::DRN_TOPOLOGY_PEER_TO_PEER;
            REQUIRE_TRUE( group.Open( 3 ) );
            REQUIRE_TRUE( group.ChangeHost( 1 ) );
            for ( UInt32 i=0; i<3; ++i )
            {
                ASSERT_TRUE( group.PumpUntilState( *group.peers[ i ], TSession::LOCKSTEPSTATE_ENDED, 5000 ) );
                ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_HOST_LOST == group.peers[ i ]->lockstep->GetEndReason() && group.peers[ i ]->lockstep->Close() );
            }
            REQUIRE_TRUE( group.peers[ 1 ]->OpenLockstep( group.settings ) && group.peers[ 0 ]->OpenLockstep( group.settings ) && group.peers[ 2 ]->OpenLockstep( group.settings ) );
            ASSERT_TRUE( group.PumpUntilState( *group.peers[ 0 ], TSession::LOCKSTEPSTATE_READY, 5000 ) && group.PumpUntilState( *group.peers[ 2 ], TSession::LOCKSTEPSTATE_READY, 5000 ) );
            REQUIRE_TRUE( group.peers[ 1 ]->lockstep->Start( group.runData ) );
            ASSERT_TRUE( PlayOn( group, 60 ) && group.peers[ 1 ]->lockstep->IsHost() && group.peers[ 0 ]->IsRunning() );
            ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) && HasEveryCommandOnce( group ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member that ended its part during the pause is not waited for" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( StartRun( group, 4 ) );
            REQUIRE_TRUE( group.driver.Suspend( *group.peers[ 1 ]->session ) && group.driver.Take() );
            group.peers[ 3 ]->lockstep->Leave();
            group.peers[ 0 ]->lockstep->Leave();        // the host of before: the run is no longer its to end
            REQUIRE_TRUE( group.driver.AreReady() && group.driver.Resume() );
            REQUIRE_TRUE( PlayOn( group, 40 ) );
            ASSERT_TRUE( 2 == group.peers[ 1 ]->droppedMembers.size() && 2 == group.peers[ 2 ]->droppedMembers.size() );
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_LEFT == group.peers[ 3 ]->lockstep->GetEndReason() );
            ASSERT_TRUE( group.PumpUntilQuiet( 10000 ) && group.AreInStep( 15 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A host that is heard but says nothing about the run is suspected, one that waits for another member is not" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetLeaderStallMs( 900 );
            group.settings.SetDropAfterMs( 0 );
            group.nodeSettings.m_ownThread = true;        // the nodes work on while an application hangs
            REQUIRE_TRUE( StartRun( group, 3 ) );
            group.peers[ 2 ]->frozen = true;
            group.PumpFor( 2500 );
            ASSERT_TRUE( group.peers[ 1 ]->lockstep->IsStalled() && 1 == group.peers[ 1 ]->stalledCount && !group.peers[ 1 ]->lockstep->IsLeaderSuspected() );
            group.peers[ 2 ]->frozen = false;
            REQUIRE_TRUE( PlayOn( group, 20 ) );
            group.peers[ 0 ]->frozen = true;
            group.PumpFor( 1800 );
            ASSERT_TRUE( group.peers[ 1 ]->lockstep->IsLeaderSuspected() && group.peers[ 2 ]->lockstep->IsLeaderSuspected() );
            group.peers[ 0 ]->frozen = false;
            REQUIRE_TRUE( PlayOn( group, 20 ) );
            ASSERT_TRUE( !group.peers[ 1 ]->lockstep->IsLeaderSuspected() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMPLETED DRN LockstepLeaderChange TESTS" );
}
