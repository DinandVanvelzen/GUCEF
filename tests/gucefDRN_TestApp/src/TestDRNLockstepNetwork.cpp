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

#ifndef GUCEF_DRN_CDRNBULKTRANSFER_H
#include "gucefDRN_CDRNBulkTransfer.h"
#define GUCEF_DRN_CDRNBULKTRANSFER_H
#endif /* GUCEF_DRN_CDRNBULKTRANSFER_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestDRNLossyChannel.h"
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

typedef DRN::CDRNLockstepProtocol TProtocol;
typedef DRN::CDRNLockstep TSession;

/*-------------------------------------------------------------------------*/

/** What a hostile member does with its place in the run */
enum EHostileAct
{
    HOSTILE_EMPTY_ENTRY = 0 ,
    HOSTILE_UNKNOWN_ENTRY ,
    HOSTILE_CUT_INPUT ,
    HOSTILE_WRONG_TURN ,
    HOSTILE_FAR_AHEAD ,
    HOSTILE_FUTURE_EPOCH ,
    HOSTILE_COUNT_CLAIM ,
    HOSTILE_TOO_MANY_COMMANDS ,
    HOSTILE_LARGE_COMMAND ,
    HOSTILE_HUGE_ENTRY ,
    HOSTILE_HASH_OF_FUTURE ,
    HOSTILE_LOADED_UNASKED ,
    HOSTILE_VOTE_NOBODY ,
    HOSTILE_VOTE_FLOOD ,
    HOSTILE_LEAVE_WITH_MORE ,
    HOSTILE_UNKNOWN_MESSAGE ,
    HOSTILE_LARGE_MESSAGE ,
    HOSTILE_MESSAGE_FLOOD ,
    HOSTILE_ACT_COUNT
};

/*-------------------------------------------------------------------------*/

void
DoHostileAct( CTestDRNLockstepRawEnd& raw, UInt32 hostPeerId, UInt32 act, const DRN::CDRNLockstepSettings& settings )
{GUCEF_TRACE;

    CORE::CDynamicBuffer entry;
    CORE::CDynamicBuffer noise( settings.GetMaxInputBytes() * 4 + 16, true );
    noise.SetDataSize( settings.GetMaxInputBytes() * 4 + 16 );
    DRN::CDRNWireWriter writer( entry );
    switch ( act )
    {
        case HOSTILE_EMPTY_ENTRY: break;
        case HOSTILE_UNKNOWN_ENTRY: { writer.WriteUInt8( 200 ); break; }
        case HOSTILE_CUT_INPUT: { writer.WriteUInt8( TProtocol::INPUT_COMMANDS ); writer.WriteUInt8( 0x81 ); break; }
        case HOSTILE_WRONG_TURN: { raw.AppendInput( 1, 3 ); return; }
        case HOSTILE_FAR_AHEAD:
        {
            for ( UInt32 i=0; i<settings.GetMaxInputDelayTurns()+100; ++i )
                raw.AppendInput( 1, i );
            return;
        }
        case HOSTILE_FUTURE_EPOCH: { raw.AppendInput( 9, 0 ); return; }
        case HOSTILE_COUNT_CLAIM:
        case HOSTILE_TOO_MANY_COMMANDS:
        case HOSTILE_LARGE_COMMAND:
        case HOSTILE_HUGE_ENTRY:
        {
            writer.WriteUInt8( TProtocol::INPUT_COMMANDS );
            writer.WriteVarUInt32( 1 );
            writer.WriteVarUInt32( 0 );
            if ( HOSTILE_COUNT_CLAIM == act )
                writer.WriteVarUInt32( GUCEF_UINT32MAX );
            else
            if ( HOSTILE_TOO_MANY_COMMANDS == act )
            {
                writer.WriteVarUInt32( settings.GetMaxCommandsPerTurn() + 1 );
                for ( UInt32 i=0; i<=settings.GetMaxCommandsPerTurn(); ++i )
                    writer.WriteSizedBytes( "x", 1 );
            }
            else
            {
                writer.WriteVarUInt32( 1 );
                writer.WriteSizedBytes( noise.GetConstBufferPtr(), HOSTILE_LARGE_COMMAND == act ? settings.GetMaxCommandBytes() + 1 : settings.GetMaxInputBytes() * 4 );
            }
            break;
        }
        case HOSTILE_HASH_OF_FUTURE:
        case HOSTILE_LOADED_UNASKED:
        {
            writer.WriteUInt8( HOSTILE_HASH_OF_FUTURE == act ? (UInt8) TProtocol::INPUT_HASH : (UInt8) TProtocol::INPUT_LOADED );
            writer.WriteVarUInt32( 1 );
            writer.WriteVarUInt32( 1000009 );
            writer.WriteUInt64( 5 );
            break;
        }
        case HOSTILE_VOTE_NOBODY:
        case HOSTILE_VOTE_FLOOD:
        {
            writer.WriteUInt8( TProtocol::INPUT_VOTE );
            writer.WriteVarUInt32( HOSTILE_VOTE_NOBODY == act ? 31 : 2 );
            writer.WriteBool( true );
            for ( UInt32 i=0; HOSTILE_VOTE_FLOOD == act && i<200; ++i )
                raw.Append( entry, writer.GetOffset() );
            break;
        }
        case HOSTILE_LEAVE_WITH_MORE: { writer.WriteUInt8( TProtocol::INPUT_LEAVE ); writer.WriteUInt8( 1 ); break; }
        case HOSTILE_UNKNOWN_MESSAGE: { raw.SendNoise( hostPeerId, 99, 4 ); return; }
        case HOSTILE_LARGE_MESSAGE: { raw.SendNoise( hostPeerId, DRN::DRN_LOCKSTEP_HELLO, 40000 ); return; }
        case HOSTILE_MESSAGE_FLOOD:
        {
            for ( UInt32 i=0; i<300; ++i )
                raw.SendHello( "test 1", CORE::CDynamicBuffer() );
            return;
        }
        default: break;
    }
    entry.SetBufferSize( writer.GetOffset() + 1, true, true );
    raw.Append( entry, writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

/** Adds a peer to the group that is a member by hand, before the start */
bool
AddRawMember( CTestDRNLockstepGroup& group, CTestDRNLockstepPeer*& peer, CTestDRNLockstepRawEnd*& raw )
{GUCEF_TRACE;

    peer = group.AddIdlePeer();
    if ( !peer->JoinSessionOnly( group.endpoint ) )
        return false;
    raw = GUCEF_NEW CTestDRNLockstepRawEnd( *peer->session );
    for ( UInt32 i=0; i<5000 && GUCEF_NULL == peer->session->FindStream( TProtocol::TurnStreamName ); ++i )
        group.PumpFor( 1 );
    return raw->Publish( false ) && raw->SendHello( group.settings.GetContentId(), CORE::CDynamicBuffer() ) && group.PumpUntilCount( raw->memberId, 1, 5000 );
}

/*-------------------------------------------------------------------------*/

/** A host by hand and an honest member that is READY with it */
bool
StartRawHost( CTestDRNLockstepGroup& group, CTestDRNLockstepRawEnd*& raw, CTestDRNLockstepPeer*& member )
{GUCEF_TRACE;

    group.endpoint = CTestDRNLockstepGroup::MakeEndpoint( "udp", CTestDRNLockstepGroup::NextPort(), CORE::CString::Empty );
    CTestDRNLockstepPeer* host = group.AddIdlePeer();
    if ( !host->HostSessionOnly( group.endpoint, group.settings ) )
        return false;
    raw = GUCEF_NEW CTestDRNLockstepRawEnd( *host->session );
    if ( !raw->Publish( true ) )
        return false;
    member = group.AddPeer();
    return GUCEF_NULL != member && group.PumpUntilCount( raw->helloFrom, 1, 5000 );
}

/*-------------------------------------------------------------------------*/

/** The entry that starts a run of the raw host and one member */
void
MakeStart( CTestDRNLockstepGroup& group, UInt32 memberPeerId, CORE::CDynamicBuffer& entry )
{GUCEF_TRACE;

    DRN::CDRNLockstepRunInfo info;
    info.SetSettings( group.settings );
    info.GetSettings().SetInputDelayTurns( 3 );
    for ( UInt32 i=1; i<=2; ++i )
    {
        DRN::CDRNLockstepMemberInfo member;
        member.SetMemberId( i );
        member.SetPeerId( 1 == i ? 1 : memberPeerId );
        member.SetIsActive( true );
        member.SetEpoch( 1 );
        info.GetMembers().push_back( member );
    }
    DRN::CDRNWireWriter writer( entry );
    writer.WriteUInt8( TProtocol::TURN_START );
    info.Write( writer );
    entry.SetDataSize( writer.GetOffset() );
}

/*-------------------------------------------------------------------------*/

/** Whether every member other than the one with the index is as far as asked, without an end, a stall or a difference */
bool
OthersPlayOn( CTestDRNLockstepGroup& group, UInt32 turns, UInt32 timeoutInMs )
{GUCEF_TRACE;

    UInt32 target = group.peers[ 0 ]->lockstep->GetTurn() + turns;
    if ( !group.PumpUntilTurn( target, timeoutInMs ) )
        return false;
    return group.peers[ 0 ]->IsRunning() && group.peers[ 1 ]->IsRunning() && 0 == group.peers[ 0 ]->desyncCount && 0 == group.peers[ 1 ]->desyncCount;
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNLockstepNetworkTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING DRN lockstep network TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "DRNLockstepNetwork" );

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A run of 3 members through the server stays the same everywhere, one leaves, the host ends it" )
        try
        {
            CTestDRNLockstepGroup group;
            group.topology = DRN::DRN_TOPOLOGY_CLIENT_SERVER;
            REQUIRE_TRUE( group.Start( 3 ) );
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->IsHost() && 1 == group.peers[ 0 ]->lockstep->GetMemberId() );
            REQUIRE_TRUE( group.PumpUntilTurn( 200, 20000 ) );
            ASSERT_TRUE( group.AreModelsClean() );
            for ( size_t i=1; i<group.peers.size(); ++i )
            {
                ASSERT_TRUE( group.runData == group.peers[ i ]->model.runData );
                ASSERT_TRUE( 0 == group.peers[ i ]->stalledCount );
            }
            // every command that was issued is executed everywhere, in the order in which it was issued
            for ( size_t i=0; i<group.peers.size(); ++i )
                group.peers[ i ]->commandsPerMille = 0;
            REQUIRE_TRUE( group.PumpUntilTurn( group.peers[ 0 ]->lockstep->GetTurn() + 80, 10000 ) );
            for ( size_t i=0; i<group.peers.size(); ++i )
                for ( size_t n=0; n<group.peers.size(); ++n )
                    ASSERT_TRUE( group.peers[ i ]->issuedCommands > 20 &&
                                 group.peers[ n ]->model.GetCommandCount( group.peers[ i ]->lockstep->GetMemberId() ) == group.peers[ i ]->issuedCommands );

            UInt32 leaver = group.peers.back()->lockstep->GetMemberId();
            group.peers.back()->lockstep->Leave();
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_LEFT == group.peers.back()->lockstep->GetEndReason() );
            for ( size_t i=0; i+1<group.peers.size(); ++i )
            {
                REQUIRE_TRUE( group.PumpUntilSize( group.peers[ i ]->droppedMembers, 1, 5000 ) );
                ASSERT_TRUE( leaver == group.peers[ i ]->droppedMembers[ 0 ] && group.peers[ i ]->droppedAtTurn[ 0 ] == group.peers[ 0 ]->droppedAtTurn[ 0 ] );
            }
            ASSERT_TRUE( OthersPlayOn( group, 50, 10000 ) );
            group.peers[ 0 ]->lockstep->End();
            for ( size_t i=1; i+1<group.peers.size(); ++i )
            {
                ASSERT_TRUE( group.PumpUntilState( *group.peers[ i ], TSession::LOCKSTEPSTATE_ENDED, 5000 ) );
                ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_BY_HOST == group.peers[ i ]->lockstep->GetEndReason() && 1 == group.peers[ i ]->endedCount );
            }
            for ( size_t i=1; i<group.peers.size(); ++i )
                ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), group.peers[ i ]->lockstep->GetLog(), 20 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A run of 4 members peer to peer stays the same everywhere, one leaves, the host ends it" )
        try
        {
            CTestDRNLockstepGroup group;
            group.topology = DRN::DRN_TOPOLOGY_PEER_TO_PEER;
            REQUIRE_TRUE( group.Start( 4 ) );
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->IsHost() && 1 == group.peers[ 0 ]->lockstep->GetMemberId() );
            REQUIRE_TRUE( group.PumpUntilTurn( 200, 20000 ) );
            ASSERT_TRUE( group.AreModelsClean() );
            for ( size_t i=1; i<group.peers.size(); ++i )
            {
                ASSERT_TRUE( group.runData == group.peers[ i ]->model.runData );
                ASSERT_TRUE( 0 == group.peers[ i ]->stalledCount );
            }
            // every command that was issued is executed everywhere, in the order in which it was issued
            for ( size_t i=0; i<group.peers.size(); ++i )
                group.peers[ i ]->commandsPerMille = 0;
            REQUIRE_TRUE( group.PumpUntilTurn( group.peers[ 0 ]->lockstep->GetTurn() + 80, 10000 ) );
            for ( size_t i=0; i<group.peers.size(); ++i )
                for ( size_t n=0; n<group.peers.size(); ++n )
                    ASSERT_TRUE( group.peers[ i ]->issuedCommands > 20 &&
                                 group.peers[ n ]->model.GetCommandCount( group.peers[ i ]->lockstep->GetMemberId() ) == group.peers[ i ]->issuedCommands );

            UInt32 leaver = group.peers.back()->lockstep->GetMemberId();
            group.peers.back()->lockstep->Leave();
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_LEFT == group.peers.back()->lockstep->GetEndReason() );
            for ( size_t i=0; i+1<group.peers.size(); ++i )
            {
                REQUIRE_TRUE( group.PumpUntilSize( group.peers[ i ]->droppedMembers, 1, 5000 ) );
                ASSERT_TRUE( leaver == group.peers[ i ]->droppedMembers[ 0 ] && group.peers[ i ]->droppedAtTurn[ 0 ] == group.peers[ 0 ]->droppedAtTurn[ 0 ] );
            }
            ASSERT_TRUE( OthersPlayOn( group, 50, 10000 ) );
            group.peers[ 0 ]->lockstep->End();
            for ( size_t i=1; i+1<group.peers.size(); ++i )
            {
                ASSERT_TRUE( group.PumpUntilState( *group.peers[ i ], TSession::LOCKSTEPSTATE_ENDED, 5000 ) );
                ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_BY_HOST == group.peers[ i ]->lockstep->GetEndReason() && 1 == group.peers[ i ]->endedCount );
            }
            for ( size_t i=1; i<group.peers.size(); ++i )
                ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), group.peers[ i ]->lockstep->GetLog(), 20 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Who has other content, no place or comes after the start is refused, who leaves before it makes room" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetMaxMembers( 3 );
            group.settings.SetIsEveryMemberNeeded( false );
            REQUIRE_TRUE( group.Open( 3 ) );
            CTestDRNLockstepPeer* full = group.AddPeer();
            REQUIRE_TRUE( GUCEF_NULL != full && group.PumpUntilState( *full, TSession::LOCKSTEPSTATE_ENDED, 10000 ) );
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_REFUSED == full->lockstep->GetEndReason() );

            group.peers[ 2 ]->lockstep->Leave();
            ASSERT_TRUE( group.PumpUntilCount( group.peers[ 0 ]->removedCount, 1, 5000 ) );
            DRN::CDRNLockstepSettings right( group.settings );
            group.settings.SetContentId( "test 2" );
            CTestDRNLockstepPeer* other = group.AddPeer();
            group.settings = right;
            REQUIRE_TRUE( GUCEF_NULL != other && group.PumpUntilState( *other, TSession::LOCKSTEPSTATE_ENDED, 10000 ) );
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_REFUSED == other->lockstep->GetEndReason() );

            CTestDRNLockstepPeer* third = group.AddPeer();
            REQUIRE_TRUE( GUCEF_NULL != third && group.PumpUntilState( *third, TSession::LOCKSTEPSTATE_READY, 10000 ) );
            ASSERT_TRUE( 3 == third->lockstep->GetMemberId() );
            REQUIRE_TRUE( group.peers[ 0 ]->lockstep->Start( group.runData ) );
            REQUIRE_TRUE( group.PumpUntilState( *third, TSession::LOCKSTEPSTATE_RUNNING, 5000 ) );

            // the run has started: neither a stranger nor somebody with a made up token gets in
            CTestDRNLockstepPeer* late = group.AddPeer();
            REQUIRE_TRUE( GUCEF_NULL != late && group.PumpUntilState( *late, TSession::LOCKSTEPSTATE_ENDED, 10000 ) );
            CORE::CDynamicBuffer token( third->lockstep->GetRejoinToken() );
            REQUIRE_TRUE( TProtocol::TokenSize == token.GetDataSize() );
            static_cast< UInt8* >( token.GetBufferPtr() )[ 5 ] ^= 1;
            CTestDRNLockstepPeer* thief = group.AddPeer( &token );
            REQUIRE_TRUE( GUCEF_NULL != thief && group.PumpUntilState( *thief, TSession::LOCKSTEPSTATE_ENDED, 10000 ) );
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_REFUSED == late->lockstep->GetEndReason() && DRN::DRN_LOCKSTEP_END_REFUSED == thief->lockstep->GetEndReason() );
            ASSERT_TRUE( OthersPlayOn( group, 50, 10000 ) && third->IsRunning() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The input delay grows to what the links need and shrinks when they need less, at the same turn everywhere" )
        try
        {
            {
                // 60 ms each way and turns of 5 ms: 24 turns are on their way
                CTestDRNLockstepGroup group;
                group.channelType = "lossy-udp";
                group.channelParams = "?delay=60";
                group.settings.SetInputDelayTurns( 3 );
                group.settings.SetMaxInputDelayTurns( 100 );
                REQUIRE_TRUE( group.Start( 3 ) );
                group.PumpFor( 6000 );
                UInt32 delay = group.peers[ 0 ]->lockstep->GetInputDelay();
                ASSERT_TRUE( delay >= 24 && delay <= 60 );
                UInt64 waited = group.peers[ 0 ]->lockstep->GetWaitedUs();
                group.PumpFor( 2000 );
                // it runs at its pace with that delay
                ASSERT_TRUE( group.peers[ 0 ]->lockstep->GetWaitedUs() - waited < 400000 );
                REQUIRE_TRUE( group.PumpUntilTurn( group.peers[ 0 ]->lockstep->GetTurn() + 1, 5000 ) );
                ASSERT_TRUE( !group.peers[ 0 ]->delays.empty() );
                for ( size_t i=1; i<group.peers.size(); ++i )
                {
                    size_t count = group.peers[ i ]->delays.size() < group.peers[ 0 ]->delays.size() ? group.peers[ i ]->delays.size() : group.peers[ 0 ]->delays.size();
                    ASSERT_TRUE( count > 0 );
                    for ( size_t n=0; n<count; ++n )
                        ASSERT_TRUE( group.peers[ i ]->delays[ n ] == group.peers[ 0 ]->delays[ n ] && group.peers[ i ]->delayTurns[ n ] == group.peers[ 0 ]->delayTurns[ n ] );
                }
                ASSERT_TRUE( group.AreModelsClean() );
            }
            {
                CTestDRNLockstepGroup group;
                group.settings.SetInputDelayTurns( 60 );
                group.settings.SetAdaptWindowMs( 200 );
                REQUIRE_TRUE( group.Start( 2 ) );
                group.PumpFor( 6000 );
                ASSERT_TRUE( group.peers[ 0 ]->lockstep->GetInputDelay() < 25 );
                ASSERT_TRUE( 0 == group.peers[ 0 ]->stalledCount && group.AreModelsClean() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A slow member slows the run down, nobody is dropped and the states stay the same" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetCatchUpTurnsPerUpdate( 4 );
            REQUIRE_TRUE( group.Start( 3 ) );
            // 4 turns of 5 ms in 60 ms at most: a third of the pace
            group.peers[ 2 ]->updateEveryMs = 60;
            UInt32 from = group.peers[ 0 ]->lockstep->GetTurn();
            group.PumpFor( 4000 );
            UInt32 turns = group.peers[ 0 ]->lockstep->GetTurn() - from;
            ASSERT_TRUE( turns > 100 && turns < 500 );
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->GetWaitedUs() > 1000000 );
            ASSERT_TRUE( group.peers[ 0 ]->droppedMembers.empty() && 0 == group.peers[ 0 ]->stalledCount );

            // once it is as fast as the others the run is as well
            group.peers[ 2 ]->updateEveryMs = 0;
            group.PumpFor( 1000 );
            from = group.peers[ 0 ]->lockstep->GetTurn();
            group.PumpFor( 2000 );
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->GetTurn() - from > 300 );
            ASSERT_TRUE( group.AreModelsClean() );
            for ( UInt32 i=1; i<3; ++i )
                ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), group.peers[ i ]->lockstep->GetLog(), 20 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member that hangs for a moment stalls the run, everybody is told, and it goes on with it" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetStallEventMs( 300 );
            REQUIRE_TRUE( group.Start( 3 ) );
            REQUIRE_TRUE( group.PumpUntilTurn( 40, 10000 ) );
            group.peers[ 2 ]->frozen = true;
            REQUIRE_TRUE( group.PumpUntilCount( group.peers[ 0 ]->stalledCount, 1, 5000 ) && group.PumpUntilCount( group.peers[ 1 ]->stalledCount, 1, 5000 ) );
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->IsStalled() && group.peers[ 1 ]->lockstep->IsStalled() );
            for ( UInt32 i=0; i<2; ++i )
                ASSERT_TRUE( 1 == group.peers[ i ]->lastStall.GetMemberIds().size() && 3 == group.peers[ i ]->lastStall.GetMemberIds()[ 0 ] && group.peers[ i ]->lastStall.GetTurn() == group.peers[ 0 ]->lastStall.GetTurn() );
            UInt32 turn = group.peers[ 0 ]->lockstep->GetTurn();
            group.PumpFor( 1000 );
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->GetTurn() == turn && turn == group.peers[ 0 ]->lastStall.GetTurn() );
            // told once
            ASSERT_TRUE( 1 == group.peers[ 0 ]->stalledCount && 1 == group.peers[ 1 ]->stalledCount );
            group.peers[ 2 ]->frozen = false;
            ASSERT_TRUE( group.PumpUntilCount( group.peers[ 0 ]->resumedCount, 1, 5000 ) && group.PumpUntilCount( group.peers[ 1 ]->resumedCount, 1, 5000 ) );
            ASSERT_TRUE( OthersPlayOn( group, 100, 10000 ) && group.peers[ 2 ]->IsRunning() && group.peers[ 0 ]->droppedMembers.empty() );
            ASSERT_TRUE( group.AreModelsClean() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member that vanished is dropped after the time that was set, at the same turn everywhere" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetStallEventMs( 200 );
            group.settings.SetDropAfterMs( 1000 );
            REQUIRE_TRUE( group.Start( 4 ) );
            REQUIRE_TRUE( group.PumpUntilTurn( 40, 10000 ) );
            group.peers[ 3 ]->frozen = true;
            for ( UInt32 i=0; i<3; ++i )
            {
                REQUIRE_TRUE( group.PumpUntilSize( group.peers[ i ]->droppedMembers, 1, 5000 ) );
                ASSERT_TRUE( 4 == group.peers[ i ]->droppedMembers[ 0 ] && group.peers[ i ]->droppedAtTurn[ 0 ] == group.peers[ 0 ]->droppedAtTurn[ 0 ] );
                ASSERT_TRUE( 1 == group.peers[ i ]->stalledCount && 1 == group.peers[ i ]->resumedCount );
            }
            ASSERT_TRUE( OthersPlayOn( group, 100, 10000 ) );
            ASSERT_TRUE( group.AreModelsClean() );
            ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), group.peers[ 2 ]->lockstep->GetLog(), 10 ) );
            // it wakes up and learns that the run went on without it
            group.peers[ 3 ]->frozen = false;
            ASSERT_TRUE( group.PumpUntilState( *group.peers[ 3 ], TSession::LOCKSTEPSTATE_ENDED, 10000 ) );
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_DROPPED == group.peers[ 3 ]->lockstep->GetEndReason() );
            ASSERT_TRUE( OthersPlayOn( group, 50, 10000 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member whose link is gone is waited for until most of the others vote to go on" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetStallEventMs( 200 );
            group.settings.SetDropAfterMs( 0 );
            group.nodeSettings.m_linkTimeoutMs = 1500;
            REQUIRE_TRUE( group.Start( 4 ) );
            REQUIRE_TRUE( group.PumpUntilTurn( 40, 10000 ) );
            ASSERT_TRUE( !group.peers[ 0 ]->lockstep->Vote( 4, true ) );     // nobody is waited for
            group.peers[ 3 ]->Stop( true );
            for ( UInt32 i=0; i<3; ++i )
                REQUIRE_TRUE( group.PumpUntilCount( group.peers[ i ]->stalledCount, 1, 5000 ) );
            // longer than the link lives
            group.PumpFor( 2500 );
            ASSERT_TRUE( group.peers[ 0 ]->droppedMembers.empty() && group.peers[ 1 ]->lockstep->IsStalled() );
            ASSERT_TRUE( !group.peers[ 1 ]->lockstep->Vote( 3, true ) && !group.peers[ 1 ]->lockstep->Vote( 2, true ) && !group.peers[ 1 ]->lockstep->Vote( 1, true ) );
            ASSERT_TRUE( group.peers[ 1 ]->lockstep->Vote( 4, true ) );
            group.PumpFor( 300 );
            ASSERT_TRUE( group.peers[ 0 ]->droppedMembers.empty() );
            ASSERT_TRUE( group.peers[ 1 ]->lockstep->Vote( 4, false ) && group.peers[ 2 ]->lockstep->Vote( 4, true ) );
            group.PumpFor( 300 );
            ASSERT_TRUE( group.peers[ 0 ]->droppedMembers.empty() );
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->Vote( 4, true ) );
            for ( UInt32 i=0; i<3; ++i )
                REQUIRE_TRUE( group.PumpUntilSize( group.peers[ i ]->droppedMembers, 1, 5000 ) );
            ASSERT_TRUE( OthersPlayOn( group, 100, 10000 ) && group.AreModelsClean() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A host that hears nobody does not play on alone, the run ends" )
        try
        {
            // the links outlive the wait in the first round, and are gone long before its end in the second
            for ( UInt32 round=0; round<2; ++round )
            {
                CTestDRNLockstepGroup group;
                group.settings.SetStallEventMs( 200 );
                group.settings.SetDropAfterMs( 0 == round ? 2000 : 2500 );
                group.nodeSettings.m_linkTimeoutMs = 0 == round ? 10000 : 1000;
                REQUIRE_TRUE( group.Start( 3 ) );
                REQUIRE_TRUE( group.PumpUntilTurn( 40, 10000 ) );
                // not at the same moment: the run waits for one of them first
                group.peers[ 1 ]->frozen = true;
                group.PumpFor( 5 );
                group.peers[ 2 ]->frozen = true;
                REQUIRE_TRUE( group.PumpUntilCount( group.peers[ 0 ]->stalledCount, 1, 5000 ) );
                UInt32 turn = group.peers[ 0 ]->lockstep->GetTurn();
                ASSERT_TRUE( group.PumpUntilState( *group.peers[ 0 ], TSession::LOCKSTEPSTATE_ENDED, 8000 ) );
                ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_CUT_OFF == group.peers[ 0 ]->lockstep->GetEndReason() );
                ASSERT_TRUE( turn == group.peers[ 0 ]->lockstep->GetTurn() );
                ASSERT_TRUE( group.peers[ 0 ]->droppedMembers.empty() && 1 == group.peers[ 0 ]->endedCount );
                ASSERT_TRUE( CTestDRNLockstepGroup::ReplaysToSameHashes( group.peers[ 0 ]->lockstep->GetLog() ) );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A host that hears nobody goes on alone when the settings or its user say so" )
        try
        {
            for ( UInt32 round=0; round<2; ++round )
            {
                CTestDRNLockstepGroup group;
                group.settings.SetStallEventMs( 200 );
                group.settings.SetDropAfterMs( 0 == round ? 1000 : 0 );
                group.settings.SetContinuesAlone( 0 == round );
                REQUIRE_TRUE( group.Start( 2 ) );
                REQUIRE_TRUE( group.PumpUntilTurn( 40, 10000 ) );
                group.peers[ 1 ]->frozen = true;
                REQUIRE_TRUE( group.PumpUntilCount( group.peers[ 0 ]->stalledCount, 1, 5000 ) );
                if ( 1 == round )
                    ASSERT_TRUE( group.peers[ 0 ]->lockstep->Vote( 2, true ) );
                ASSERT_TRUE( group.PumpUntilSize( group.peers[ 0 ]->droppedMembers, 1, 5000 ) );
                ASSERT_TRUE( group.PumpUntilTurn( group.peers[ 0 ]->lockstep->GetTurn() + 100, 5000 ) && group.peers[ 0 ]->IsRunning() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member that is heard but gives no input is dropped, also when it is the only other one" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetStallEventMs( 200 );
            group.settings.SetDropAfterMs( 1000 );
            group.nodeSettings.m_ownThread = true;    // the node works on while the application hangs
            REQUIRE_TRUE( group.Start( 2 ) );
            REQUIRE_TRUE( group.PumpUntilTurn( 40, 10000 ) );
            group.peers[ 1 ]->frozen = true;
            ASSERT_TRUE( group.PumpUntilSize( group.peers[ 0 ]->droppedMembers, 1, 5000 ) );
            ASSERT_TRUE( group.PumpUntilTurn( group.peers[ 0 ]->lockstep->GetTurn() + 100, 5000 ) && group.peers[ 0 ]->IsRunning() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: When the host vanishes the members are told, first as a stall, then as the end" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetStallEventMs( 200 );
            group.nodeSettings.m_linkTimeoutMs = 1500;
            REQUIRE_TRUE( group.Start( 3 ) );
            REQUIRE_TRUE( group.PumpUntilTurn( 40, 10000 ) );
            group.peers[ 0 ]->frozen = true;
            for ( UInt32 i=1; i<3; ++i )
            {
                ASSERT_TRUE( group.PumpUntilCount( group.peers[ i ]->stalledCount, 1, 5000 ) );
                ASSERT_TRUE( 1 == group.peers[ i ]->lastStall.GetMemberIds().size() && 1 == group.peers[ i ]->lastStall.GetMemberIds()[ 0 ] );
                ASSERT_TRUE( !group.peers[ i ]->lockstep->Vote( 1, true ) );
            }
            for ( UInt32 i=1; i<3; ++i )
            {
                ASSERT_TRUE( group.PumpUntilState( *group.peers[ i ], TSession::LOCKSTEPSTATE_ENDED, 10000 ) );
                ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_HOST_LOST == group.peers[ i ]->lockstep->GetEndReason() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member that lost its link joins again before it is dropped and plays on in its place" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetStallEventMs( 200 );
            group.settings.SetDropAfterMs( 20000 );
            REQUIRE_TRUE( group.Start( 3 ) );
            REQUIRE_TRUE( group.PumpUntilTurn( 60, 10000 ) );
            CORE::CDynamicBuffer token( group.peers[ 2 ]->lockstep->GetRejoinToken() );
            group.peers[ 2 ]->Stop( true );
            REQUIRE_TRUE( group.PumpUntilCount( group.peers[ 1 ]->stalledCount, 1, 5000 ) );
            CTestDRNLockstepPeer* back = group.AddPeer( &token );
            REQUIRE_TRUE( GUCEF_NULL != back && group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_RUNNING, 10000 ) );
            ASSERT_TRUE( 3 == back->lockstep->GetMemberId() && 1 == back->model.loadCount );
            ASSERT_TRUE( group.PumpUntilCount( group.peers[ 1 ]->resumedCount, 1, 5000 ) );
            ASSERT_TRUE( OthersPlayOn( group, 150, 10000 ) && back->IsRunning() );
            ASSERT_TRUE( group.peers[ 0 ]->droppedMembers.empty() && group.AreModelsClean( false ) );
            ASSERT_TRUE( back->issuedCommands > 10 && group.peers[ 1 ]->model.GetCommandCount( 3 ) > group.peers[ 2 ]->issuedCommands );
            ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), back->lockstep->GetLog(), 10 ) );
            // its log starts with the state it was given, and replays from there
            ASSERT_TRUE( back->lockstep->GetLog().HasStartState() && CTestDRNLockstepGroup::ReplaysToSameHashes( back->lockstep->GetLog() ) );
            DRN::CDRNLockstep::TMemberInfoVector members;
            group.peers[ 1 ]->lockstep->GetMembers( members );
            ASSERT_TRUE( 3 == members.size() && members[ 2 ].IsActive() && members[ 2 ].GetPeerId() == back->session->GetLocalPeerId() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A member that was dropped joins again during the run, with a large state, delay and loss" )
        try
        {
            CTestDRNLockstepGroup group;
            group.channelType = "lossy-udp";
            group.channelParams = "?delay=20&jitter=10&loss=0.02";
            group.settings.SetStallEventMs( 200 );
            group.settings.SetDropAfterMs( 600 );
            group.settings.SetMaxInputDelayTurns( 200 );
            REQUIRE_TRUE( group.Start( 3 ) );
            group.peers[ 0 ]->model.paddingBytes = 300000;
            REQUIRE_TRUE( group.PumpUntilTurn( 60, 15000 ) );
            CORE::CDynamicBuffer token( group.peers[ 2 ]->lockstep->GetRejoinToken() );
            group.peers[ 2 ]->Stop( true );
            REQUIRE_TRUE( group.PumpUntilSize( group.peers[ 1 ]->droppedMembers, 1, 10000 ) );
            ASSERT_TRUE( OthersPlayOn( group, 200, 20000 ) );
            UInt32 before = group.peers[ 0 ]->lockstep->GetTurn();
            CTestDRNLockstepPeer* back = group.AddPeer( &token );
            REQUIRE_TRUE( GUCEF_NULL != back && group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_RUNNING, 30000 ) );
            REQUIRE_TRUE( group.PumpUntilSize( back->addedMembers, 1, 20000 ) && group.PumpUntilSize( group.peers[ 0 ]->addedMembers, 1, 5000 ) && group.PumpUntilSize( group.peers[ 1 ]->addedMembers, 1, 5000 ) );
            ASSERT_TRUE( 3 == back->addedMembers[ 0 ] && back->addedAtTurn[ 0 ] == group.peers[ 0 ]->addedAtTurn[ 0 ] && back->addedAtTurn[ 0 ] == group.peers[ 1 ]->addedAtTurn[ 0 ] );
            // the others did not stop for it
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->GetTurn() > before && 1 == group.peers[ 0 ]->stalledCount );
            UInt32 commands = group.peers[ 1 ]->model.GetCommandCount( 3 );
            ASSERT_TRUE( OthersPlayOn( group, 400, 30000 ) && back->IsRunning() );
            ASSERT_TRUE( group.peers[ 1 ]->model.GetCommandCount( 3 ) > commands && group.AreModelsClean( false ) );
            ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), back->lockstep->GetLog(), 20 ) );
            ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), group.peers[ 1 ]->lockstep->GetLog(), 60 ) );
            ASSERT_TRUE( CTestDRNLockstepGroup::ReplaysToSameHashes( back->lockstep->GetLog() ) && CTestDRNLockstepGroup::ReplaysToSameHashes( group.peers[ 0 ]->lockstep->GetLog() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Joining again too soon, without a state or with one that does not load ends for that member only" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetStallEventMs( 200 );
            group.settings.SetDropAfterMs( 300 );
            group.settings.SetRejoinIntervalMs( 1500 );
            REQUIRE_TRUE( group.Start( 3 ) );
            REQUIRE_TRUE( group.PumpUntilTurn( 20, 10000 ) );
            CORE::CDynamicBuffer token( group.peers[ 2 ]->lockstep->GetRejoinToken() );
            group.peers[ 2 ]->Stop( true );
            REQUIRE_TRUE( group.PumpUntilSize( group.peers[ 0 ]->droppedMembers, 1, 5000 ) );

            // the member does not take the state
            CTestDRNLockstepPeer* back = group.AddPeer( &token );
            REQUIRE_TRUE( GUCEF_NULL != back );
            back->model.refuseLoad = true;
            ASSERT_TRUE( group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_ENDED, 10000 ) && DRN::DRN_LOCKSTEP_END_STATE_FAILED == back->lockstep->GetEndReason() );
            ASSERT_TRUE( OthersPlayOn( group, 20, 10000 ) );

            // at once again
            back = group.AddPeer( &token );
            REQUIRE_TRUE( GUCEF_NULL != back );
            ASSERT_TRUE( group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_ENDED, 10000 ) && DRN::DRN_LOCKSTEP_END_REFUSED == back->lockstep->GetEndReason() );
            group.PumpFor( 1600 );

            // the host has no state to give
            group.peers[ 0 ]->model.refuseSave = true;
            back = group.AddPeer( &token );
            REQUIRE_TRUE( GUCEF_NULL != back );
            ASSERT_TRUE( group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_ENDED, 10000 ) && DRN::DRN_LOCKSTEP_END_REFUSED == back->lockstep->GetEndReason() );
            group.peers[ 0 ]->model.refuseSave = false;
            group.PumpFor( 1600 );

            // and then it works
            back = group.AddPeer( &token );
            REQUIRE_TRUE( GUCEF_NULL != back );
            ASSERT_TRUE( group.PumpUntilSize( back->addedMembers, 1, 10000 ) );
            ASSERT_TRUE( OthersPlayOn( group, 50, 10000 ) && back->IsRunning() );
            ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( group.peers[ 0 ]->lockstep->GetLog(), back->lockstep->GetLog(), 3 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A difference in the state is told with its turn and member, and every member has the logs of all" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( group.Open( 3 ) );
            group.peers[ 2 ]->model.corruptAtTurn = 57;
            REQUIRE_TRUE( group.StartOpen() );
            for ( UInt32 i=0; i<3; ++i )
            {
                REQUIRE_TRUE( group.PumpUntilState( *group.peers[ i ], TSession::LOCKSTEPSTATE_ENDED, 10000 ) );
                ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_DESYNC == group.peers[ i ]->lockstep->GetEndReason() && 1 == group.peers[ i ]->desyncCount );
                // the hashes are taken every 10 turns: the first one after turn 57 is that of turn 59
                DRN::CDRNLockstepDesyncInfo::TMemberIdVector differing;
                group.peers[ i ]->desync.GetDifferingMembers( differing );
                ASSERT_TRUE( 59 == group.peers[ i ]->desync.GetTurn() && 3 == group.peers[ i ]->desync.GetMemberIds().size() && 1 == differing.size() && 3 == differing[ 0 ] );
            }
            for ( UInt32 i=0; i<3; ++i )
                REQUIRE_TRUE( group.PumpUntilSize( group.peers[ i ]->logMembers, 3, 10000 ) );
            TESTFW::CScopedTestDir dir( "gucefDRN_TestApp_Lockstep" );
            for ( UInt32 i=0; i<3; ++i )
            {
                for ( UInt32 memberId=1; memberId<=3; ++memberId )
                {
                    const DRN::CDRNLockstepLog* log = group.peers[ i ]->lockstep->GetMemberLog( memberId );
                    REQUIRE_TRUE( GUCEF_NULL != log && log->GetDiagnostics().GetDataSize() > 0 );
                    CORE::CString path = CORE::CombinePath( dir.GetPath(), CORE::ToString( i ) + "_" + CORE::ToString( memberId ) );
                    DRN::CDRNLockstepLog loaded;
                    REQUIRE_TRUE( log->SaveToFile( path ) && loaded.LoadFromFile( path ) );
                    // a simulation without the fault agrees with the members without it, and finds the turn of the other
                    CTestDRNLockstepModel model;
                    bool differs = false;
                    UInt32 differentTurn = 0;
                    ASSERT_TRUE( loaded.Replay( model, differs, differentTurn ) );
                    ASSERT_TRUE( 3 == memberId ? ( differs && 59 == differentTurn ) : !differs );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A run that does not end when the states differ tells it once and goes on" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetEndsOnDesync( false );
            REQUIRE_TRUE( group.Open( 2 ) );
            group.peers[ 1 ]->model.corruptAtTurn = 30;
            REQUIRE_TRUE( group.StartOpen() );
            REQUIRE_TRUE( group.PumpUntilTurn( 200, 10000 ) );
            for ( UInt32 i=0; i<2; ++i )
                ASSERT_TRUE( group.peers[ i ]->IsRunning() && 1 == group.peers[ i ]->desyncCount && 39 == group.peers[ i ]->desync.GetTurn() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Oversized, malformed and too many messages of a member end the run for that member only" )
        try
        {
            for ( UInt32 act=0; act<HOSTILE_ACT_COUNT; ++act )
            {
                CTestDRNLockstepGroup group;
                group.settings.SetDropAfterMs( 0 );
                REQUIRE_TRUE( group.Open( 2 ) );
                CTestDRNLockstepPeer* peer = GUCEF_NULL;
                CTestDRNLockstepRawEnd* raw = GUCEF_NULL;
                REQUIRE_TRUE( AddRawMember( group, peer, raw ) );
                ASSERT_TRUE( 3 == raw->memberId );
                REQUIRE_TRUE( group.peers[ 0 ]->lockstep->Start( group.runData ) );
                group.PumpFor( 20 );
                DoHostileAct( *raw, peer->session->GetSequencerPeerId(), act, group.settings );
                bool dropped = group.PumpUntilSize( group.peers[ 0 ]->droppedMembers, 1, 10000 ) && group.PumpUntilSize( group.peers[ 1 ]->droppedMembers, 1, 5000 );
                bool goesOn = dropped && OthersPlayOn( group, 40, 10000 );
                if ( !dropped || !goesOn )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Hostile act " << act << " is not dealt with" );
                ASSERT_TRUE( dropped && goesOn );
                ASSERT_TRUE( 1 == group.peers[ 0 ]->droppedMembers.size() && 3 == group.peers[ 0 ]->droppedMembers[ 0 ] );
                ASSERT_TRUE( group.AreModelsClean() );

                // it is out for the rest of the run, its token counts for nothing
                CORE::CDynamicBuffer token( raw->token );
                GUCEF_DELETE raw;
                peer->Stop();
                CTestDRNLockstepPeer* back = group.AddPeer( &token );
                ASSERT_TRUE( GUCEF_NULL != back && group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_ENDED, 10000 ) && DRN::DRN_LOCKSTEP_END_REFUSED == back->lockstep->GetEndReason() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Data nobody asked for and a stranger that takes no turns do not hold up a run" )
        try
        {
            CTestDRNLockstepGroup group;
            group.settings.SetIsEveryMemberNeeded( false );
            group.settings.SetStallEventMs( 200 );
            group.settings.SetMaxInputDelayTurns( 20 );
            REQUIRE_TRUE( group.Start( 2 ) );
            CTestDRNLockstepPeer* stranger = group.AddIdlePeer();
            REQUIRE_TRUE( stranger->JoinSessionOnly( group.endpoint ) );
            for ( UInt32 i=0; i<5000 && !stranger->session->IsActive(); ++i )
                group.PumpFor( 1 );
            UInt32 hostPeerId = stranger->session->GetSequencerPeerId();
            CORE::CDynamicBuffer data( 100000, true );
            data.SetDataSize( 100000 );
            DRN::CDRNBulkTransfer* state = stranger->session->GetBulkTransfers().OfferData( hostPeerId, TProtocol::StateTransferName, data );
            DRN::CDRNBulkTransfer* log = stranger->session->GetBulkTransfers().OfferData( hostPeerId, TProtocol::LogTransferName, data );
            REQUIRE_TRUE( GUCEF_NULL != state && GUCEF_NULL != log );
            for ( UInt32 i=0; i<5000 && !( state->IsFinished() && log->IsFinished() ); ++i )
                group.PumpFor( 1 );
            ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_COMPLETED != state->GetState() && state->IsFinished() );
            ASSERT_TRUE( DRN::CDRNBulkTransfer::TRANSFERSTATE_COMPLETED != log->GetState() && log->IsFinished() );

            // it subscribes to the turns and reads none of them
            ASSERT_TRUE( stranger->session->Subscribe( TProtocol::TurnStreamName, hostPeerId ) );
            ASSERT_TRUE( OthersPlayOn( group, 600, 30000 ) );
            ASSERT_TRUE( group.peers[ 0 ]->droppedMembers.empty() && group.AreModelsClean() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: What a host may not send ends the session of the member and harms nothing" )
        try
        {
            for ( UInt32 act=0; act<13; ++act )
            {
                CTestDRNLockstepGroup group;
                CTestDRNLockstepRawEnd* raw = GUCEF_NULL;
                CTestDRNLockstepPeer* member = GUCEF_NULL;
                REQUIRE_TRUE( StartRawHost( group, raw, member ) );
                UInt32 peerId = raw->helloFrom;
                DRN::CDRNLockstepSettings settings( group.settings );
                if ( 0 == act )
                    settings.SetMaxInputBytes( 0xFFFFFFFF );
                if ( 1 == act )
                    raw->SendNoise( peerId, 77, 3 );
                if ( 2 == act )
                    raw->SendNoise( peerId, DRN::DRN_LOCKSTEP_WELCOME, 900 );
                if ( 3 == act )
                    raw->SendWelcome( peerId, 1, settings );        // the place of the host
                if ( act != 1 && act != 2 && act != 3 )
                    raw->SendWelcome( peerId, 2, settings );
                if ( act >= 4 )
                {
                    REQUIRE_TRUE( group.PumpUntilState( *member, TSession::LOCKSTEPSTATE_READY, 5000 ) );
                    CORE::CDynamicBuffer entry;
                    MakeStart( group, peerId, entry );
                    if ( 4 == act )
                        raw->Append( entry, entry.GetDataSize() / 2 );
                    else
                    if ( 5 == act )
                    {
                        MakeStart( group, peerId + 1, entry );      // the member is not in it
                        raw->Append( entry, entry.GetDataSize() );
                    }
                    else
                        raw->Append( entry, entry.GetDataSize() );
                    if ( act >= 6 )
                    {
                        REQUIRE_TRUE( group.PumpUntilState( *member, TSession::LOCKSTEPSTATE_RUNNING, 5000 ) );
                        if ( 6 == act )
                            raw->Append( entry, entry.GetDataSize() );      // a second start
                        DRN::CDRNLockstepTurn turn;
                        turn.Clear( 7 == act ? 5 : 0 );
                        CORE::CDynamicBuffer large( group.settings.GetMaxCommandBytes() + 1, true );
                        large.SetDataSize( group.settings.GetMaxCommandBytes() + 1 );
                        if ( 8 == act )
                            turn.AddCommand( 1, large.GetConstBufferPtr(), large.GetDataSize() );
                        if ( 12 == act )
                            turn.AddCommand( 2, "never given", 11 );
                        if ( 9 == act )
                            turn.SetNewInputDelay( group.settings.GetMaxInputDelayTurns() + 1 );
                        DRN::CDRNWireWriter writer( entry );
                        writer.WriteUInt8( 10 == act ? (UInt8) TProtocol::TURN_STALL : (UInt8) TProtocol::TURN_TURN );
                        if ( 10 == act )
                        {
                            writer.WriteVarUInt32( 0 );
                            writer.WriteVarUInt32( GUCEF_UINT32MAX );
                        }
                        else
                            turn.Write( writer );
                        if ( 11 == act )
                        {
                            writer.SetOffset( 0 );
                            writer.WriteUInt8( TProtocol::TURN_DESYNC );
                            writer.WriteVarUInt32( 1 );
                            writer.WriteVarUInt32( 0x0FFFFFFF );
                        }
                        if ( act > 6 )
                            raw->Append( entry, writer.GetOffset() );
                    }
                }
                bool ended = group.PumpUntilState( *member, TSession::LOCKSTEPSTATE_ENDED, 5000 );
                if ( !ended )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Act " << act << " of the host is not noticed" );
                ASSERT_TRUE( ended && DRN::DRN_LOCKSTEP_END_PROTOCOL_ERROR == member->lockstep->GetEndReason() );
                GUCEF_DELETE raw;
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A state of the host that is too large is not taken, one that is damaged ends the session of the member" )
        try
        {
            for ( UInt32 act=0; act<4; ++act )
            {
                CTestDRNLockstepGroup group;
                if ( 0 == act )
                    group.settings.SetMaxStateBytes( 1000 );
                CTestDRNLockstepRawEnd* raw = GUCEF_NULL;
                CTestDRNLockstepPeer* member = GUCEF_NULL;
                REQUIRE_TRUE( StartRawHost( group, raw, member ) );
                UInt32 peerId = raw->helloFrom;
                raw->SendWelcome( peerId, 2, group.settings );
                REQUIRE_TRUE( group.PumpUntilState( *member, TSession::LOCKSTEPSTATE_READY, 5000 ) );

                // the start entry holds a valid run info, a state begins with a version and one
                CORE::CDynamicBuffer start;
                MakeStart( group, peerId, start );
                CORE::CDynamicBuffer blob;
                DRN::CDRNWireWriter writer( blob );
                writer.WriteUInt8( 1 );
                writer.WriteBytes( static_cast< const UInt8* >( start.GetConstBufferPtr() ) + 1, start.GetDataSize() - 1 );
                writer.WriteVarUInt32( 10 );
                writer.WriteVarUInt32( 5 );
                writer.WriteUInt64( 1 );
                writer.WriteVarUInt32( 2 == act ? 0 : 3 );                      // no input delay
                writer.WriteVarUInt32( 1 == act ? GUCEF_UINT32MAX : 0 );        // more turns than there can be
                writer.WriteVarUInt32( 3 == act ? 0x7FFFFFFF : 0 );             // a state larger than what is there
                for ( UInt32 i=0; 0 == act && i<2000; ++i )
                    writer.WriteUInt8( 0 );
                blob.SetDataSize( writer.GetOffset() );
                DRN::CDRNBulkTransfer* transfer = group.peers[ 0 ]->session->GetBulkTransfers().OfferData( peerId, TProtocol::StateTransferName, blob );
                REQUIRE_TRUE( GUCEF_NULL != transfer );
                if ( 0 == act )
                {
                    for ( UInt32 i=0; i<5000 && !transfer->IsFinished(); ++i )
                        group.PumpFor( 1 );
                    ASSERT_TRUE( transfer->IsFinished() && DRN::CDRNBulkTransfer::TRANSFERSTATE_COMPLETED != transfer->GetState() );
                    ASSERT_TRUE( TSession::LOCKSTEPSTATE_READY == member->lockstep->GetState() );
                }
                else
                    ASSERT_TRUE( group.PumpUntilState( *member, TSession::LOCKSTEPSTATE_ENDED, 5000 ) &&
                                 DRN::DRN_LOCKSTEP_END_PROTOCOL_ERROR == member->lockstep->GetEndReason() && 0 == member->model.loadCount );
                GUCEF_DELETE raw;
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: A run is the same with nodes that work on threads of their own, joining again and the logs included" )
        try
        {
            CTestDRNLockstepGroup group;
            group.nodeSettings.m_ownThread = true;
            group.settings.SetStallEventMs( 200 );
            REQUIRE_TRUE( group.Open( 3 ) );
            group.peers[ 1 ]->model.corruptAtTurn = 600;
            REQUIRE_TRUE( group.StartOpen() );
            REQUIRE_TRUE( group.PumpUntilTurn( 60, 10000 ) );
            CORE::CDynamicBuffer token( group.peers[ 2 ]->lockstep->GetRejoinToken() );
            group.peers[ 2 ]->Stop( true );
            CTestDRNLockstepPeer* back = group.AddPeer( &token );
            REQUIRE_TRUE( GUCEF_NULL != back && group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_RUNNING, 10000 ) );
            ASSERT_TRUE( 3 == back->lockstep->GetMemberId() );
            for ( UInt32 i=0; i<2; ++i )
                REQUIRE_TRUE( group.PumpUntilState( *group.peers[ i ], TSession::LOCKSTEPSTATE_ENDED, 20000 ) );
            REQUIRE_TRUE( group.PumpUntilState( *back, TSession::LOCKSTEPSTATE_ENDED, 10000 ) );
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_DESYNC == back->lockstep->GetEndReason() && 609 == back->desync.GetTurn() );
            REQUIRE_TRUE( group.PumpUntilSize( back->logMembers, 3, 10000 ) && group.PumpUntilSize( group.peers[ 0 ]->logMembers, 3, 10000 ) );
            ASSERT_TRUE( CTestDRNLockstepGroup::HaveSameHashes( *group.peers[ 0 ]->lockstep->GetMemberLog( 3 ), *back->lockstep->GetMemberLog( 1 ), 50 ) );
            ASSERT_TRUE( !CTestDRNLockstepGroup::HaveSameHashes( *group.peers[ 0 ]->lockstep->GetMemberLog( 2 ), group.peers[ 0 ]->lockstep->GetLog(), 0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The host can drop a member, and a member that leaves the session keeps the log of its run" )
        try
        {
            CTestDRNLockstepGroup group;
            REQUIRE_TRUE( group.Start( 3 ) );
            REQUIRE_TRUE( group.PumpUntilTurn( 20, 10000 ) );
            ASSERT_TRUE( !group.peers[ 1 ]->lockstep->DropMember( 3 ) && !group.peers[ 0 ]->lockstep->DropMember( 1 ) );
            ASSERT_TRUE( group.peers[ 0 ]->lockstep->DropMember( 3 ) );
            ASSERT_TRUE( group.PumpUntilState( *group.peers[ 2 ], TSession::LOCKSTEPSTATE_ENDED, 5000 ) && DRN::DRN_LOCKSTEP_END_DROPPED == group.peers[ 2 ]->lockstep->GetEndReason() );
            ASSERT_TRUE( OthersPlayOn( group, 30, 5000 ) );
            group.peers[ 1 ]->session->Leave();
            group.peers[ 1 ]->lockstep->Update();
            group.peers[ 1 ]->lockstep->Update();
            ASSERT_TRUE( group.peers[ 1 ]->HasEnded() && DRN::DRN_LOCKSTEP_END_HOST_LOST == group.peers[ 1 ]->lockstep->GetEndReason() );
            UInt32 turns = group.peers[ 1 ]->lockstep->GetLog().GetTurnCount();
            ASSERT_TRUE( turns >= 50 && group.peers[ 1 ]->lockstep->Close() && group.peers[ 1 ]->lockstep->Close() );
            ASSERT_TRUE( TSession::LOCKSTEPSTATE_CLOSED == group.peers[ 1 ]->lockstep->GetState() && DRN::DRN_LOCKSTEP_END_HOST_LOST == group.peers[ 1 ]->lockstep->GetEndReason() );
            ASSERT_TRUE( turns == group.peers[ 1 ]->lockstep->GetLog().GetTurnCount() && CTestDRNLockstepGroup::ReplaysToSameHashes( group.peers[ 1 ]->lockstep->GetLog() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
