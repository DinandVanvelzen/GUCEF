/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#define GUCEF_TESTFW_IMPL

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CALLBACK_H
#include "gucef_test_log_callback.h"
#define GUCEF_TEST_LOG_CALLBACK_H
#endif /* GUCEF_TEST_LOG_CALLBACK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#include "TestDRNTestUtils.h"
#include "TestDRNLossyChannel.h"
#include "TestDRNMemoryChannel.h"
#include "TestDRNWire.h"
#include "TestDRNLinks.h"
#include "TestDRNHandshake.h"
#include "TestDRNSessions.h"
#include "TestDRNReplication.h"
#include "TestDRNStreamResume.h"
#include "TestDRNItemProtection.h"
#include "TestDRNTablePublisher.h"
#include "TestDRNRelay.h"
#include "TestDRNSecurity.h"
#include "TestDRNEncryption.h"
#include "TestDRNDataTables.h"
#include "TestDRNDataTablePerformance.h"
#include "TestDRNResourceTransfer.h"
#include "TestDRNNamespace.h"
#include "TestDRNLimits.h"
#include "TestDRNRpcTransport.h"
#include "TestDRNLockOrder.h"
#include "TestDRNRoster.h"
#include "TestDRNLeaderFigures.h"
#include "TestDRNLeaderRanking.h"
#include "TestDRNLeaderRunoff.h"
#include "TestDRNLeaderElection.h"
#include "TestDRNRelayRoute.h"
#include "TestDRNStandbyLinks.h"
#include "TestDRNRelayOnly.h"
#include "TestDRNReconnect.h"
#include "TestDRNMemberVote.h"
#include "TestDRNLeaderChange.h"
#include "TestDRNLeadershipUser.h"
#include "TestDRNLockstepCustody.h"
#include "TestDRNLockstepLeaderChange.h"
#include "TestDRNLeaderChangeData.h"
#include "TestDRNLeaderData.h"
#include "TestDRNLeadershipDriverTests.h"
#include "TestDRNLockstep.h"
#include "TestDRNMachinery.h"
#include "TestDRNLossRecovery.h"
#include "TestDRNCongestion.h"
#include "TestDRNPacing.h"
#include "TestDRNSimulation.h"
#include "TestDRNPlan.h"
#include "TestDRNGridStore.h"
#include "TestDRNWireWriter.h"
#include "TestDRNConnectivity.h"
#include "TestDRNMtuSearch.h"
#include "TestDRNLinkMove.h"
#include "TestDRNLinkParts.h"
#include "TestDRNLinkReceiver.h"
#include "TestDRNLinkSender.h"
#include "TestDRNGridParts.h"
#include "TestDRNTransferPacing.h"
#include "TestDRNGridCommit.h"
#include "TestDRNChannelBatch.h"
#include "TestDRNLatencyMachinery.h"
#include "TestDRNThroughputMachinery.h"
#include "TestDRNConnections.h"
#include "TestDRNDirectLinks.h"
#include "TestDRNAddressChange.h"
#include "TestDRNOrderingGroups.h"
#include "TestDRNRelevance.h"
#include "TestDRNDatagramSize.h"
#include "TestDRNNodeMachinery.h"
#include "TestDRNMalformedInput.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Logs the events of the test framework and flushes the log, so that the log shows how far a run got
 */
static void
DRNTestEventCallback( GUCEF::TESTFW::ETestEvent eventType ,
                      const char* suiteName               ,
                      const char* caseName                ,
                      const char* message                 ,
                      const char* file                    ,
                      GUCEF::Int32 line                   ,
                      GUCEF::UInt32 failureCount          ,
                      void* userData                      )
{GUCEF_TRACE;

    GUCEF::TESTFW::TestFrameworkLogCallback( eventType, suiteName, caseName, message, file, line, failureCount, userData );
    GUCEF::CORE::CLogStreamScope::FlushLogs();
}

/*-------------------------------------------------------------------------*/

/** A suite by its name on the command line: a struct for the aggregate initialisation of the table */
struct SDRNTestSuite
{
    const char* name;
    void (*performTests)( void );
};

/** Run after the suites that are named in the main function, each when it is named or when nothing is */
static const SDRNTestSuite DRNTestSuites[] =
{
    { "machinery"       , PerformDRNMachineryTests },
    { "lossrecovery"    , PerformDRNLossRecoveryTests },
    { "congestion"      , PerformDRNCongestionTests },
    { "pacing"          , PerformDRNPacingTests },
    { "simulation"      , PerformDRNSimulationTests },
    { "plan"            , PerformDRNPlanTests },
    { "gridstore"       , PerformDRNGridStoreTests },
    { "wirewriter"      , PerformDRNWireWriterTests },
    { "connectivity"    , PerformDRNConnectivityTests },
    { "mtusearch"       , PerformDRNMtuSearchTests },
    { "linkmove"        , PerformDRNLinkMoveTests },
    { "linkparts"       , PerformDRNLinkPartsTests },
    { "receiver"        , PerformDRNLinkReceiverTests },
    { "sender"          , PerformDRNLinkSenderTests },
    { "gridparts"       , PerformDRNGridPartsTests },
    { "transferpacing"  , PerformDRNTransferPacingTests },
    { "commit"          , PerformDRNGridCommitTests },
    { "channels"        , PerformDRNChannelBatchTests },
    { "latency"         , PerformDRNLatencyMachineryTests },
    { "throughput"      , PerformDRNThroughputMachineryTests },
    { "connections"     , PerformDRNConnectionsTests },
    { "directlinks"     , PerformDRNDirectLinksTests },
    { "addresschange"   , PerformDRNAddressChangeTests },
    { "ordergroups"     , PerformDRNOrderingGroupsTests },
    { "relevance"       , PerformDRNRelevanceTests },
    { "datagramsize"    , PerformDRNDatagramSizeTests },
    { "nodemachinery"   , PerformDRNNodeMachineryTests }
};

/*-------------------------------------------------------------------------*/

GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    using namespace GUCEF;

    try
    {
        // as a child process of the tests the test app is one member of a lockstep run and nothing else, without a log
        if ( argc > 2 && 0 == strcmp( argv[ 1 ], GUCEF_DRN_TESTAPP_LOCKSTEPMEMBER_ONLY_ARG ) )
        {
            DRN::CDRNGlobal::Instance();
            DRNTEST::EnsureCryptoCodecPluginLoaded();
            RegisterLossyChannelFactories();
            int memberResult = RunDRNLockstepMemberOnly( argc - 2, argv + 2 );
            UnregisterLossyChannelFactories();
            return memberResult;
        }

        CORE::CString logFilename = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( logFilename, "gucefDRN_TestApp_Log.txt" );
        CORE::CFileAccess logFileAccess( logFilename, "w" );

        CORE::CStdLogger logger( logFileAccess );
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        // initializes the module, as every application using gucefDRN has to do
        DRN::CDRNGlobal::Instance();
        if ( !DRNTEST::EnsureCryptoCodecPluginLoaded() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "gucefDRN_TestApp: codecspluginMONOCYPHER is not available, encrypted links cannot be made" );
        RegisterLossyChannelFactories();
        RegisterMemoryChannelFactories();

        SetDRNLockstepMemberExecutable( argv[ 0 ] );

        GUCEF_TESTFW_INIT( "gucefDRN_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( DRNTestEventCallback, GUCEF_NULL );

        // the suites to run can be named on the command line: wire, links, handshake, sessions, replication, relay, security, encryption, protection, tables, tableperf, rpc, rpcperf, rpcthreads, lockorder, resources, namespace, limits, lockstep, lockstepnetwork, lockstepsession, lockstepsoak, roster, leaderfigures, leaderranking, leaderrunoff, leaderelection, relayroute, standbylinks, relayonly, reconnect, membervote, leaderchange, leadershipuser, lockstepcustody, lockstepleaderchange, leaderchangedata, leaderdata, leadershipdriver and those of DRNTestSuites (default all)
        // "ipv6" among them runs the suites with the endpoints of LoopbackEndpoint() on ::1
        int suiteArgs = argc - 1;
        for ( int i=1; i<argc; ++i )
        {
            if ( CORE::CString( argv[ i ] ) == "ipv6" )
            {
                DRNTEST::SetLoopbackIPv6( true );
                --suiteArgs;
            }
        }
        bool runAll = suiteArgs < 1;
        bool runWire = runAll, runLinks = runAll, runHandshake = runAll, runSessions = runAll, runReplication = runAll, runRelay = runAll, runSecurity = runAll, runEncryption = runAll, runProtection = runAll, runTables = runAll, runTablePerformance = runAll, runRpc = runAll, runRpcPerf = runAll, runRpcThreads = runAll, runLockOrder = runAll, runResources = runAll, runNamespace = runAll, runLimits = runAll, runLockstep = runAll, runLockstepNetwork = runAll, runLockstepSession = runAll, runLockstepSoak = runAll;
        bool runRoster = runAll, runLeaderFigures = runAll, runLeaderRanking = runAll, runLeaderRunoff = runAll, runLeaderElection = runAll, runRelayRoute = runAll, runStandbyLinks = runAll, runRelayOnly = runAll, runReconnect = runAll, runMemberVote = runAll, runLeaderChange = runAll, runLeadershipUser = runAll, runLockstepCustody = runAll, runLockstepLeaderChange = runAll, runLeaderChangeData = runAll, runLeaderData = runAll, runLeadershipDriver = runAll;
        for ( int i=1; i<argc; ++i )
        {
            CORE::CString arg = argv[ i ];
            runWire = runWire || arg == "wire";
            runLinks = runLinks || arg == "links";
            runHandshake = runHandshake || arg == "handshake";
            runSessions = runSessions || arg == "sessions";
            runReplication = runReplication || arg == "replication";
            runRelay = runRelay || arg == "relay";
            runSecurity = runSecurity || arg == "security";
            runEncryption = runEncryption || arg == "encryption";
            runProtection = runProtection || arg == "protection";
            runTables = runTables || arg == "tables";
            runTablePerformance = runTablePerformance || arg == "tableperf";
            runRpc = runRpc || arg == "rpc";
            runRpcPerf = runRpcPerf || arg == "rpcperf";
            runRpcThreads = runRpcThreads || arg == "rpcthreads";
            runLockOrder = runLockOrder || arg == "lockorder";
            runResources = runResources || arg == "resources";
            runNamespace = runNamespace || arg == "namespace";
            runLimits = runLimits || arg == "limits";
            runLockstep = runLockstep || arg == "lockstep";
            runLockstepNetwork = runLockstepNetwork || arg == "lockstepnetwork";
            runLockstepSession = runLockstepSession || arg == "lockstepsession";
            runLockstepSoak = runLockstepSoak || arg == "lockstepsoak";
            runRoster = runRoster || arg == "roster";
            runLeaderFigures = runLeaderFigures || arg == "leaderfigures";
            runLeaderRanking = runLeaderRanking || arg == "leaderranking";
            runLeaderRunoff = runLeaderRunoff || arg == "leaderrunoff";
            runLeaderElection = runLeaderElection || arg == "leaderelection";
            runRelayRoute = runRelayRoute || arg == "relayroute";
            runStandbyLinks = runStandbyLinks || arg == "standbylinks";
            runRelayOnly = runRelayOnly || arg == "relayonly";
            runReconnect = runReconnect || arg == "reconnect";
            runMemberVote = runMemberVote || arg == "membervote";
            runLeaderChange = runLeaderChange || arg == "leaderchange";
            runLeadershipUser = runLeadershipUser || arg == "leadershipuser";
            runLockstepCustody = runLockstepCustody || arg == "lockstepcustody";
            runLockstepLeaderChange = runLockstepLeaderChange || arg == "lockstepleaderchange";
            runLeaderChangeData = runLeaderChangeData || arg == "leaderchangedata";
            runLeaderData = runLeaderData || arg == "leaderdata";
            runLeadershipDriver = runLeadershipDriver || arg == "leadershipdriver";
        }

        if ( DRNTEST::IsLoopbackIPv6() && !GUCEF::COMCORE::CSocket::IsIPv6Available() )
        {
            GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.IPv6" );
            GUCEF_TESTFW_TESTCASE( "The suites over IPv6" )
            GUCEF_TESTFW_SKIP_IF( true, "this machine has no IPv6" );
            GUCEF_TESTFW_TESTCASE_END
            runWire = runLinks = runHandshake = runSessions = runRelay = runSecurity = runEncryption = runLimits = false;
        }

        if ( runWire )
            PerformDRNWireTests();
        if ( runLinks )
            PerformDRNLinkTests();
        if ( runHandshake )
            PerformDRNHandshakeTests();
        if ( runSessions )
            PerformDRNSessionTests();
        if ( runReplication )
        {
            PerformDRNReplicationTests();
            PerformDRNStreamResumeTests();
        }
        if ( runRelay )
            PerformDRNRelayTests();
        if ( runSecurity )
            PerformDRNSecurityTests();
        if ( runEncryption )
            PerformDRNEncryptionTests();
        if ( runProtection )
            PerformDRNItemProtectionTests();
        if ( runTables )
        {
            PerformDRNDataTableTests();
            PerformDRNTablePublisherTests();
        }
        if ( runTablePerformance )
            PerformDRNDataTablePerformanceTests();
        if ( runRpc )
            PerformDRNRpcTransportTests();
        if ( runRpcPerf && !runRpc )
            PerformDRNRpcTransportPerformanceTests();
        if ( runRpcThreads && !runRpc )
            PerformDRNRpcTransportThreadingTests();
        if ( runLockOrder )
            PerformDRNLockOrderTests();
        if ( runResources )
            PerformDRNResourceTransferTests();
        if ( runNamespace )
            PerformDRNNamespaceTests();
        if ( runLimits )
            PerformDRNLimitTests();
        if ( runLockstep )
            PerformDRNLockstepTests();
        if ( runLockstepNetwork )
            PerformDRNLockstepNetworkTests();
        if ( runLockstepSession )
            PerformDRNLockstepSessionTests();
        if ( runLockstepSoak )
            PerformDRNLockstepSoakTests();
        if ( runRoster )
            PerformDRNRosterTests();
        if ( runLeaderFigures )
            PerformDRNLeaderFiguresTests();
        if ( runLeaderRanking )
            PerformDRNLeaderRankingTests();
        if ( runLeaderRunoff )
            PerformDRNLeaderRunoffTests();
        if ( runLeaderElection )
            PerformDRNLeaderElectionTests();
        if ( runRelayRoute )
            PerformDRNRelayRouteTests();
        if ( runStandbyLinks )
            PerformDRNStandbyLinksTests();
        if ( runRelayOnly )
            PerformDRNRelayOnlyTests();
        if ( runReconnect )
            PerformDRNReconnectTests();
        if ( runMemberVote )
            PerformDRNMemberVoteTests();
        if ( runLeaderChange )
            PerformDRNLeaderChangeTests();
        if ( runLeadershipUser )
            PerformDRNLeadershipUserTests();
        if ( runLockstepCustody )
            PerformDRNLockstepCustodyTests();
        if ( runLockstepLeaderChange )
            PerformDRNLockstepLeaderChangeTests();
        if ( runLeaderChangeData )
            PerformDRNLeaderChangeDataTests();
        if ( runLeaderData )
            PerformDRNLeaderDataTests();
        if ( runLeadershipDriver )
            PerformDRNLeadershipDriverTests();
        for ( UInt32 n=0; n<sizeof( DRNTestSuites ) / sizeof( DRNTestSuites[ 0 ] ); ++n )
        {
            bool runSuite = runAll;
            for ( int i=1; i<argc; ++i )
                runSuite = runSuite || 0 == strcmp( argv[ i ], DRNTestSuites[ n ].name );
            if ( runSuite )
                DRNTestSuites[ n ].performTests();
        }
        PerformDRNMalformedInputTests( argc, argv );   // suite "malformed"

        CORE::CLogStreamScope::FlushLogs();

        CORE::CString xmlPath = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( xmlPath, "gucefDRN_TestApp_Results.xml" );
        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );

        UnregisterMemoryChannelFactories();
        UnregisterLossyChannelFactories();
        return GUCEF_TESTFW_EXITCODE;
    }
    catch ( ... )
    {
        CORE::ShowErrorMessage( "Unknown exception"                                                                 ,
                                "Unhandled exception during program execution, the application will now terminate"  );
    }
    return 1;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
