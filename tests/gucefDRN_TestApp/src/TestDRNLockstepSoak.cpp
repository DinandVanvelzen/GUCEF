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

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_DRN_CDRNCLOCK_H
#include "gucefDRN_CDRNClock.h"
#define GUCEF_DRN_CDRNCLOCK_H
#endif /* GUCEF_DRN_CDRNCLOCK_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_CHILD_PROCESS_H
#include "gucef_test_child_process.h"
#define GUCEF_TEST_CHILD_PROCESS_H
#endif /* GUCEF_TEST_CHILD_PROCESS_H ? */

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

/** The turns every run of the soak test has */
const UInt32 SoakTurns = 10000;

/** 150 ms, up to 30 ms more and 2 packets of a hundred lost, on the packets of either side: a round trip of 300 ms and more */
const char* const SoakParams = "?delay=150&jitter=30&loss=0.02";

const UInt32 SoakRttUs = 300000;

const UInt32 SoakTimeoutMs = 600000;

/** Of the file a host in a process of its own writes when it listens, after the path of its results */
const char* const HostReadyExtension = ".ready";

CORE::CString g_testAppExecutable;

/*-------------------------------------------------------------------------*/

void
SetSoakSettings( CTestDRNLockstepGroup& group )
{GUCEF_TRACE;

    group.channelType = "lossy-udp";
    group.channelParams = SoakParams;
    group.settings.SetTicksPerTurn( 1 );
    group.settings.SetTickIntervalUs( 10000 );
    group.settings.SetMaxInputDelayTurns( 400 );
}

/*-------------------------------------------------------------------------*/

/** What the process of a member got to, as "name=value" lines */
CORE::CString
DescribeResult( CTestDRNLockstepPeer& peer, UInt32 turns, bool replayed )
{GUCEF_TRACE;

    const DRN::CDRNLockstepLog& log = peer.lockstep->GetLog();
    return "turn=" + CORE::ToString( turns ) +
           "\nhash=" + CORE::ToString( peer.model.capturedHash ) +
           "\ncaptured=" + CORE::ToString( (UInt32) ( peer.model.captured ? 1 : 0 ) ) +
           "\nreplayed=" + CORE::ToString( (UInt32) ( replayed ? 1 : 0 ) ) +
           "\nlogHashes=" + CORE::ToString( log.GetHashCount() ) +
           "\nerrors=" + CORE::ToString( peer.model.turnErrors + peer.model.orderErrors + peer.desyncCount + (UInt32) ( log.IsComplete() ? 0 : 1 ) ) +
           "\ncommands=" + CORE::ToString( peer.issuedCommands ) +
           "\nlostPackets=" + CORE::ToString( peer.GetDroppedPacketCount() ) +
           "\nrttUs=" + CORE::ToString( peer.GetRttUs() ) +
           "\ninputDelay=" + CORE::ToString( peer.lockstep->GetInputDelay() ) +
           "\nwaitedMs=" + CORE::ToString( peer.lockstep->GetWaitedUs() / 1000 ) + "\n";
}

/*-------------------------------------------------------------------------*/

/** The value of a line of DescribeResult(), empty when there is none */
CORE::CString
ResultValue( const CORE::CString& result, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString::StringVector lines = result.ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size(); ++i )
        if ( 0 == lines[ i ].HasSubstr( name + "=", true ) )
            return lines[ i ].SubstrToChar( '=', false ).RemoveChar( '\r' );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

UInt32
ResultNumber( const CORE::CString& result, const CORE::CString& name )
{GUCEF_TRACE;

    return CORE::StringToUInt32( ResultValue( result, name ), 0 );
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
SetDRNLockstepMemberExecutable( const char* argv0 )
{GUCEF_TRACE;

    if ( GUCEF_NULL != argv0 )
        g_testAppExecutable = CORE::CombinePath( CORE::RelativePath( "$MODULEDIR$" ), CORE::ExtractFilename( argv0 ) );
}

/*-------------------------------------------------------------------------*/

int
RunDRNLockstepMemberOnly( int argCount, char** args )
{GUCEF_TRACE;

    if ( argCount < 5 )
        return 2;
    bool isHost = CORE::CString( args[ 0 ] ) == "host";
    UInt32 memberCount = CORE::StringToUInt32( args[ 2 ], 0 );
    UInt32 turns = CORE::StringToUInt32( args[ 3 ], 0 );
    CORE::CString resultPath = args[ 4 ];

    int result = 0;
    {
        // a group of one: the others are in processes of their own
        CTestDRNLockstepGroup group;
        SetSoakSettings( group );
        CTestDRNLockstepPeer* peer = group.AddIdlePeer();
        peer->noise = 31 * TESTFW::TestProcessId();
        peer->model.captureAtTurn = turns;
        DRN::CDRNEndpoint endpoint( args[ 1 ] );
        if ( !( isHost ? peer->Host( endpoint, group.settings ) : peer->Join( endpoint, group.settings ) ) )
            result = 3;
        // tells the process that started this one that the members can join
        if ( 0 == result && isHost && !CORE::WriteStringAsTextFile( resultPath + HostReadyExtension, "ready" ) )
            result = 8;
        if ( 0 == result && isHost && ( !group.PumpUntilCount( peer->acceptedCount, memberCount - 1, 60000 ) || !peer->lockstep->Start( group.runData ) ) )
            result = 4;
        if ( 0 == result && !group.PumpUntilState( *peer, TSession::LOCKSTEPSTATE_RUNNING, 60000 ) )
            result = 5;
        if ( 0 == result && ( !group.PumpUntilTurn( turns, SoakTimeoutMs ) || !peer->IsRunning() ) )
            result = 6;
        CORE::CString description;
        if ( 0 == result )
        {
            // the log goes through a file
            CORE::CString logPath = resultPath + ".lockstep";
            DRN::CDRNLockstepLog log;
            bool saved = peer->lockstep->GetLog().SaveToFile( logPath );
            description = DescribeResult( *peer, turns, false );
            if ( isHost )
            {
                // the members leave when they are there, the last one closes the door
                group.PumpUntilSize( peer->droppedMembers, memberCount - 1, 60000 );
                peer->lockstep->End();
            }
            else
                peer->lockstep->Leave();
            group.PumpFor( 3000 );
            if ( !saved || !log.LoadFromFile( logPath ) || !CTestDRNLockstepGroup::ReplaysToSameHashes( log, turns, peer->model.capturedHash ) )
                result = 7;
            else
                description = description.ReplaceSubstr( "replayed=0", "replayed=1" );
        }
        if ( !CORE::WriteStringAsTextFile( resultPath, "exit=" + CORE::ToString( result ) + "\n" + description ) )
            result = 8;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

void
PerformDRNLockstepSoakTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING DRN lockstep soak TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "DRNLockstepSoak" );

    GUCEF_TESTFW_LONG_TESTCASE( "Test: 2, 3 and 4 members in one process stay in step over 10,000 turns with 150 ms delay, jitter and 2 percent loss" )
        try
        {
            // the three runs at the same time: most of it is waiting
            CTestDRNLockstepGroup groups[ 3 ];
            for ( UInt32 i=0; i<3; ++i )
            {
                SetSoakSettings( groups[ i ] );
                // the links of the groups that are open end when nobody pumps them while the others open
                groups[ i ].pumpedAlong = i > 0 ? &groups[ i-1 ] : GUCEF_NULL;
                REQUIRE_TRUE( groups[ i ].Open( i + 2 ) );
                for ( UInt32 n=0; n<groups[ i ].peers.size(); ++n )
                    groups[ i ].peers[ n ]->model.captureAtTurn = SoakTurns;
            }
            for ( UInt32 i=0; i<3; ++i )
                groups[ i ].pumpedAlong = GUCEF_NULL;
            for ( UInt32 i=0; i<3; ++i )
                REQUIRE_TRUE( groups[ i ].peers[ 0 ]->lockstep->Start( groups[ i ].runData ) );
            UInt64 start = DRN::CDRNClock::NowInMilliseconds();
            bool done = false;
            while ( !done && DRN::CDRNClock::NowInMilliseconds() - start < SoakTimeoutMs )
            {
                done = true;
                for ( UInt32 i=0; i<3; ++i )
                {
                    groups[ i ].PumpOnce();
                    for ( UInt32 n=0; n<groups[ i ].peers.size(); ++n )
                        done = done && ( groups[ i ].peers[ n ]->model.captured || groups[ i ].peers[ n ]->HasEnded() );
                }
                MT::ThreadDelay( 1 );
            }
            UInt64 duration = DRN::CDRNClock::NowInMilliseconds() - start;
            ASSERT_TRUE( done );

            TESTFW::CScopedTestDir dir( "gucefDRN_TestApp_Lockstep" );
            for ( UInt32 i=0; i<3; ++i )
            {
                CTestDRNLockstepGroup& group = groups[ i ];
                CTestDRNLockstepPeer& host = *group.peers[ 0 ];
                REQUIRE_TRUE( i + 2 == group.peers.size() );
                ASSERT_TRUE( group.AreModelsClean() );
                for ( UInt32 n=0; n<group.peers.size(); ++n )
                {
                    CTestDRNLockstepPeer& peer = *group.peers[ n ];
                    GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Soak with " << (UInt32) group.peers.size() << " members in one process, member " << n+1 << " after " << duration << " ms: "
                               << DescribeResult( peer, peer.lockstep->GetTurn(), false ).ReplaceChar( '\n', ' ' ) );
                    ASSERT_TRUE( peer.model.captured && peer.IsRunning() && 0 == peer.desyncCount && peer.droppedMembers.empty() );
                    ASSERT_TRUE( peer.model.capturedHash == host.model.capturedHash );
                    // it went through the bad link
                    ASSERT_TRUE( peer.GetDroppedPacketCount() > 50 && peer.GetRttUs() >= SoakRttUs );
                    ASSERT_TRUE( peer.issuedCommands > 1000 );
                    const DRN::CDRNLockstepLog& log = peer.lockstep->GetLog();
                    ASSERT_TRUE( log.IsComplete() && CTestDRNLockstepGroup::HaveSameHashes( host.lockstep->GetLog(), log, SoakTurns / 10 ) );
                    CORE::CString path = CORE::CombinePath( dir.GetPath(), CORE::ToString( i ) + "_" + CORE::ToString( n ) );
                    DRN::CDRNLockstepLog loaded;
                    ASSERT_TRUE( log.SaveToFile( path ) && loaded.LoadFromFile( path ) );
                    ASSERT_TRUE( CTestDRNLockstepGroup::ReplaysToSameHashes( loaded, SoakTurns, peer.model.capturedHash ) );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: 2, 3 and 4 members in processes of their own stay in step over 10,000 turns with 150 ms delay, jitter and 2 percent loss" )
        try
        {
            REQUIRE_TRUE( !g_testAppExecutable.IsNULLOrEmpty() );
            TESTFW::CScopedTestDir dir( "gucefDRN_TestApp_Lockstep" );
            CORE::CProcess::TStringMap environment;
            TESTFW::KeepChildExitCodeUnderSanitizers( environment );
            const UInt32 processCount = 2 + 3 + 4;
            CORE::CProcess processes[ processCount ];
            CORE::CString results[ processCount ];
            UInt32 index = 0;
            for ( UInt32 members=2; members<=4; ++members )
            {
                CORE::CString endpoint = CTestDRNLockstepGroup::MakeEndpoint( "lossy-udp", CTestDRNLockstepGroup::NextPort(), SoakParams ).ToString();
                for ( UInt32 i=0; i<members; ++i, ++index )
                {
                    results[ index ] = CORE::CombinePath( dir.GetPath(), CORE::ToString( members ) + "_" + CORE::ToString( i ) );
                    CORE::CProcess::TStringVector args;
                    args.push_back( GUCEF_DRN_TESTAPP_LOCKSTEPMEMBER_ONLY_ARG );
                    args.push_back( 0 == i ? "host" : "join" );
                    args.push_back( endpoint );
                    args.push_back( CORE::ToString( members ) );
                    args.push_back( CORE::ToString( SoakTurns ) );
                    args.push_back( results[ index ] );
                    REQUIRE_TRUE( processes[ index ].Launch( g_testAppExecutable, args, dir.GetPath(), environment ) );
                    // a member that asks before the host listens gives up
                    if ( 0 == i )
                    {
                        const CORE::CString readyPath = results[ index ] + HostReadyExtension;
                        const UInt64 launched = DRN::CDRNClock::NowInMilliseconds();
                        while ( !CORE::FileExists( readyPath ) && DRN::CDRNClock::NowInMilliseconds() - launched < 60000 )
                            MT::ThreadDelay( 10 );
                        REQUIRE_TRUE( CORE::FileExists( readyPath ) );
                    }
                }
            }
            for ( UInt32 i=0; i<processCount; ++i )
            {
                Int32 exitCode = -1;
                bool exited = processes[ i ].WaitForExit( SoakTimeoutMs, exitCode );
                if ( !exited )
                    processes[ i ].Terminate( false );
                if ( !exited || 0 != exitCode )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Soak: process " << i+1 << " of " << processCount << ( exited ? " ended with exit code " : " did not end, exit code " ) << exitCode );
                ASSERT_TRUE( exited && 0 == exitCode );
            }
            index = 0;
            for ( UInt32 members=2; members<=4; ++members )
            {
                CORE::CString hostHash;
                for ( UInt32 i=0; i<members; ++i, ++index )
                {
                    CORE::CString result;
                    ASSERT_TRUE( CORE::LoadTextFileAsString( results[ index ], result ) );
                    GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Soak with " << members << " members in processes of their own, member " << i+1 << ": " << result.ReplaceChar( '\n', ' ' ) );
                    if ( 0 == i )
                        hostHash = ResultValue( result, "hash" );
                    ASSERT_TRUE( !hostHash.IsNULLOrEmpty() && ResultValue( result, "hash" ) == hostHash && SoakTurns == ResultNumber( result, "turn" ) );
                    ASSERT_TRUE( 1 == ResultNumber( result, "captured" ) && 1 == ResultNumber( result, "replayed" ) && "0" == ResultValue( result, "errors" ) );
                    ASSERT_TRUE( ResultNumber( result, "logHashes" ) >= SoakTurns / 10 && ResultNumber( result, "commands" ) > 1000 );
                    ASSERT_TRUE( ResultNumber( result, "lostPackets" ) > 50 && ResultNumber( result, "rttUs" ) >= SoakRttUs );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
