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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestDRNTestUtils.h"
#include "TestDRNNodeMachinery.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace DRNTEST;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/*-------------------------------------------------------------------------*/

/** What the factory of a counted machinery made: a class so that it can be zeroed by assignment */
class CCounts
{
    public:

    UInt32 senders;
    UInt32 receivers;
    DRN::CDRNLinkPlan plan;     /**< that the last sender was made of */

    CCounts( void ) : senders( 0 ), receivers( 0 ), plan() {}
};

static const UInt32 SlotCount = 4;
static CCounts g_counts[ SlotCount ];

/** A machinery that of the module is, counting the halves it makes */
template< class TMachinery, UInt32 TSlot >
class CTCountedMachinery : public TMachinery
{
    public:

    virtual DRN::CIDRNLinkSenderPtr CreateLinkSender( const DRN::CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++g_counts[ TSlot ].senders;
        g_counts[ TSlot ].plan = plan;
        return TMachinery::CreateLinkSender( plan );
    }

    virtual DRN::CIDRNLinkReceiverPtr CreateLinkReceiver( const DRN::CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        ++g_counts[ TSlot ].receivers;
        return TMachinery::CreateLinkReceiver( plan );
    }
};

static CORE::CTFactory< DRN::CIDRNMachinery, CTCountedMachinery< DRN::CDRNBalancedMachinery, 0 >, MT::CMutex > g_countedBalanced;
static CORE::CTFactory< DRN::CIDRNMachinery, CTCountedMachinery< DRN::CDRNLatencyMachinery, 1 >, MT::CMutex > g_countedLatency;
static CORE::CTFactory< DRN::CIDRNMachinery, CTCountedMachinery< DRN::CDRNThroughputMachinery, 2 >, MT::CMutex > g_countedThroughput;
static CORE::CTFactory< DRN::CIDRNMachinery, CTCountedMachinery< DRN::CDRNBalancedMachinery, 3 >, MT::CMutex > g_countedSecond;

static CORE::CTFactory< DRN::CIDRNMachinery, DRN::CDRNBalancedMachinery, MT::CMutex > g_plainBalanced;
static CORE::CTFactory< DRN::CIDRNMachinery, DRN::CDRNLatencyMachinery, MT::CMutex > g_plainLatency;
static CORE::CTFactory< DRN::CIDRNMachinery, DRN::CDRNThroughputMachinery, MT::CMutex > g_plainThroughput;

static const char* const BuiltInNames[ 3 ] = { "balanced", "latency", "throughput" };
static const char* const CountedNames[ 3 ] = { "counted balanced", "counted latency", "counted throughput" };

/** What the halves of the three are made of: ackDelayUs and ackEveryPackets */
static const UInt32 AckDelaysUs[ 3 ] = { 2000, 1000, 5000 };
static const UInt32 AckEvery[ 3 ] = { 16, 2, 64 };

/*-------------------------------------------------------------------------*/

static void
ResetCounts( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<SlotCount; ++i )
        g_counts[ i ] = CCounts();
}

/*-------------------------------------------------------------------------*/

static void
RegisterCountedMachineries( void )
{GUCEF_TRACE;

    DRN::CDRNMachineryFactory& factory = DRN::CDRNGlobal::Instance()->GetMachineryFactory();
    factory.RegisterConcreteFactory( CountedNames[ 0 ], &g_countedBalanced );
    factory.RegisterConcreteFactory( CountedNames[ 1 ], &g_countedLatency );
    factory.RegisterConcreteFactory( CountedNames[ 2 ], &g_countedThroughput );
    ResetCounts();
}

/*-------------------------------------------------------------------------*/

static DRN::CDRNNodeSettings
MachinerySettings( const CORE::CString& machinery )
{GUCEF_TRACE;

    DRN::CDRNNodeSettings settings;
    settings.pulseIntervalMs = 1;
    settings.plan.machinery = machinery;
    return settings;
}

/*-------------------------------------------------------------------------*/

/** Sends reliable messages both ways and waits until all have arrived */
static bool
Exchange( CLinkedPair& pair, UInt32 count )
{GUCEF_TRACE;

    const UInt32 wantedA = pair.recorderA.messageCount + count;
    const UInt32 wantedB = pair.recorderB.messageCount + count;
    const UInt8 payload[ 64 ] = { 0 };
    for ( UInt32 i=0; i<count; ++i )
    {
        MT::CScopeMutex lockA( pair.nodeA.GetLock() );
        if ( !pair.linkA->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, i, payload, sizeof( payload ) ) )
            return false;
        lockA.EarlyUnlock();
        MT::CScopeMutex lockB( pair.nodeB.GetLock() );
        if ( !pair.linkB->Send( DRN::DRN_LANE_RELIABLE_ORDERED, DRN::DRN_MSGCLASS_APP, i, payload, sizeof( payload ) ) )
            return false;
    }
    return PumpUntil( pair.recorderA.messageCount, wantedA ) && PumpUntil( pair.recorderB.messageCount, wantedB );
}

/*-------------------------------------------------------------------------*/

static bool
Link( CLinkedPair& pair, const DRN::CDRNNodeSettings& settingsA, const DRN::CDRNNodeSettings& settingsB )
{GUCEF_TRACE;

    const DRN::CDRNEndpoint endpoint = LoopbackEndpoint( "udp", NextTestPort() );
    return pair.Setup( settingsA, settingsB, endpoint, endpoint );
}

/*-------------------------------------------------------------------------*/

/** Waits for a connector to give up or succeed */
class CConnectorDone : public CTestCondition
{
    public:
    DRN::CDRNConnectorPtr connector;
    explicit CConnectorDone( const DRN::CDRNConnectorPtr& c ) : connector( c ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return connector->IsDone(); }
};

/*-------------------------------------------------------------------------*/

/** A node of these settings starts, listens and links nowhere */
static void
ExpectRefused( const DRN::CDRNNodeSettings& settings )
{GUCEF_TRACE;

    DRN::CDRNNode good;
    ASSERT_TRUE( good.SetSettings( MachinerySettings( CORE::CString::Empty ) ) );
    const DRN::CDRNEndpoint endpoint = LoopbackEndpoint( "udp", NextTestPort() );
    ASSERT_TRUE( good.Listen( endpoint ) );

    DRN::CDRNNode node;
    ASSERT_TRUE( node.SetSettings( settings ) );
    ASSERT_FALSE( node.Start() );
    ASSERT_FALSE( node.Listen( LoopbackEndpoint( "udp", NextTestPort() ) ) );
    ASSERT_TRUE( 0 == node.GetListenEndpoints().GetCount() );
    ASSERT_TRUE( node.GetLinkSettings().plan.machinery.IsNULLOrEmpty() );

    DRN::CDRNConnectorPtr connector = node.Connect( DRN::CDRNEndpointList( endpoint ) );
    CConnectorDone done( connector );
    ASSERT_TRUE( PumpUntil( done, 10000 ) );
    ASSERT_FALSE( connector->HasSucceeded() );
}

/*-------------------------------------------------------------------------*/

}; /* namespace anonymous */

/*-------------------------------------------------------------------------*/

void
PerformDRNNodeMachineryTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.NodeMachinery" );

    GUCEF_TESTFW_TESTCASE( "The links a node opens and those it accepts are built of the machinery of its settings" )
    try
    {
        DRN::CDRNMachineryFactory& factory = DRN::CDRNGlobal::Instance()->GetMachineryFactory();
        for ( UInt32 i=0; i<3; ++i )
        {
            // the counting one takes the built-in name: the last registration wins
            factory.RegisterConcreteFactory( BuiltInNames[ i ], 0 == i ? static_cast< DRN::CDRNMachineryFactory::TFactory* >( &g_countedBalanced ) :
                                                                1 == i ? static_cast< DRN::CDRNMachineryFactory::TFactory* >( &g_countedLatency ) :
                                                                         static_cast< DRN::CDRNMachineryFactory::TFactory* >( &g_countedThroughput ) );
            ResetCounts();
            {
                CLinkedPair pair;
                ASSERT_TRUE( Link( pair, MachinerySettings( BuiltInNames[ i ] ), MachinerySettings( BuiltInNames[ i ] ) ) );
                ASSERT_TRUE( 2 == g_counts[ i ].senders && 2 == g_counts[ i ].receivers );
                ASSERT_TRUE( g_counts[ i ].plan.machinery == BuiltInNames[ i ] );
                ASSERT_TRUE( AckDelaysUs[ i ] == g_counts[ i ].plan.ackDelayUs );
                ASSERT_TRUE( AckEvery[ i ] == g_counts[ i ].plan.ackEveryPackets );
                ASSERT_TRUE( 50000 == g_counts[ i ].plan.minRetransmitTimeoutUs );
                ASSERT_TRUE( AckDelaysUs[ i ] / 1000 == pair.nodeA.GetLinkSettings().ackDelayMs );
                ASSERT_TRUE( Exchange( pair, 100 ) );
            }
        }
        factory.RegisterConcreteFactory( BuiltInNames[ 0 ], &g_plainBalanced );
        factory.RegisterConcreteFactory( BuiltInNames[ 1 ], &g_plainLatency );
        factory.RegisterConcreteFactory( BuiltInNames[ 2 ], &g_plainThroughput );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Nodes of different machineries link, each with its own, under the default policy" )
    try
    {
        const DRN::CDRNSecurityPolicy policy;
        UInt8 policyHash[ DRN::DRN_HANDSHAKE_HASH_SIZE ];
        policy.GetPolicyHash( policyHash );
        ASSERT_TRUE( 20000 == policy.limits.maxMessagesPerSecond && 64 * 1024 * 1024 == policy.limits.maxBytesPerSecond );

        RegisterCountedMachineries();
        for ( UInt32 a=0; a<3; ++a )
        {
            for ( UInt32 b=0; b<3; ++b )
            {
                ResetCounts();
                CLinkedPair pair;
                ASSERT_TRUE( Link( pair, MachinerySettings( CountedNames[ a ] ), MachinerySettings( CountedNames[ b ] ) ) );
                ASSERT_TRUE( ( a == b ? 2u : 1u ) == g_counts[ a ].senders );
                ASSERT_TRUE( ( a == b ? 2u : 1u ) == g_counts[ b ].senders );
                ASSERT_TRUE( pair.nodeA.GetLinkSettings().limits == policy.limits && pair.nodeB.GetLinkSettings().limits == policy.limits );
                ASSERT_TRUE( 0 == memcmp( policyHash, pair.nodeA.GetLinkSettings().policyHash, sizeof( policyHash ) ) );
                ASSERT_TRUE( 0 == memcmp( policyHash, pair.nodeB.GetLinkSettings().policyHash, sizeof( policyHash ) ) );
                ASSERT_TRUE( Exchange( pair, 100 ) );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "What the application says goes to the links, also where it equals a default" )
    try
    {
        RegisterCountedMachineries();

        DRN::CDRNNode plain;
        const DRN::CDRNNodeSettings defaults;
        ASSERT_TRUE( plain.GetLinkSettings().plan.machinery == "balanced" );
        ASSERT_TRUE( plain.GetLinkSettings().ackDelayMs == defaults.ackDelayMs && plain.GetLinkSettings().ackEveryPackets == defaults.ackEveryPackets );
        ASSERT_TRUE( plain.GetLinkSettings().minRetransmitTimeoutMs == defaults.minRetransmitTimeoutMs );
        ASSERT_TRUE( plain.GetLinkSettings().linkTimeoutMs == defaults.linkTimeoutMs && plain.GetLinkSettings().echoIntervalMs == defaults.echoIntervalMs );

        // equal to the default of the plan, over a machinery that proposes otherwise
        DRN::CDRNNodeSettings written = MachinerySettings( CountedNames[ 1 ] );
        written.plan.values.Set( DRN::DRN_PLANVALUE_ACK_DELAY_US, (UInt32) 5000 );
        written.plan.values.Set( DRN::DRN_PLANVALUE_ACK_EVERY_PACKETS, (UInt32) 64 );
        written.plan.values.Set( DRN::DRN_PLANVALUE_LINK_TIMEOUT_US, (UInt32) 10000000 );
        written.linkTimeoutMs = 20000;
        CLinkedPair pair;
        ASSERT_TRUE( Link( pair, written, written ) );
        ASSERT_TRUE( 5000 == g_counts[ 1 ].plan.ackDelayUs && 64 == g_counts[ 1 ].plan.ackEveryPackets );
        ASSERT_TRUE( 10000 == pair.nodeA.GetLinkSettings().linkTimeoutMs );

        // a node setting that differs from its default goes over the machinery
        DRN::CDRNNodeSettings nodeSetting = MachinerySettings( "latency" );
        nodeSetting.ackDelayMs = 7;
        DRN::CDRNNode node;
        ASSERT_TRUE( node.SetSettings( nodeSetting ) );
        ASSERT_TRUE( 7 == node.GetLinkSettings().ackDelayMs && 2 == node.GetLinkSettings().ackEveryPackets );

        // a preset gives its machinery and its values
        DRN::CDRNNodeSettings preset = MachinerySettings( CORE::CString::Empty );
        preset.plan.preset = "mobile";
        ASSERT_TRUE( node.SetSettings( preset ) );
        ASSERT_TRUE( node.GetLinkSettings().plan.machinery == "balanced" );
        ASSERT_TRUE( 20 == node.GetLinkSettings().ackDelayMs && 30000 == node.GetLinkSettings().linkTimeoutMs && 2000 == node.GetLinkSettings().echoIntervalMs );
        preset.plan.preset = "action";
        ASSERT_TRUE( node.SetSettings( preset ) );
        ASSERT_TRUE( node.GetLinkSettings().plan.machinery == "latency" && 1 == node.GetLinkSettings().ackDelayMs );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings of which no plan can be made refuse the node at its start" )
    try
    {
        ExpectRefused( MachinerySettings( "no such machinery" ) );

        DRN::CDRNNodeSettings settings = MachinerySettings( CORE::CString::Empty );
        settings.plan.preset = "no such preset";
        ExpectRefused( settings );

        settings = MachinerySettings( CORE::CString::Empty );
        settings.plan.values.Set( DRN::DRN_PLANVALUE_ECHO_INTERVAL_US, (UInt32) 2000000 );
        settings.plan.values.Set( DRN::DRN_PLANVALUE_LINK_TIMEOUT_US, (UInt32) 1000000 );
        ExpectRefused( settings );

        settings = MachinerySettings( CORE::CString::Empty );
        settings.plan.connections.push_back( DRN::CDRNConnectionSettings( "files" ) );
        ExpectRefused( settings );

        settings = MachinerySettings( CORE::CString::Empty );
        settings.plan.connections.push_back( DRN::CDRNConnectionSettings( DRN::CDRNConnectionSettings::MainConnectionName ) );
        settings.plan.connections[ 0 ].channel = "tcp";
        ExpectRefused( settings );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Links that exist keep their machinery, new ones get the new one, a running node keeps settings it can plan" )
    try
    {
        RegisterCountedMachineries();
        CLinkedPair pair;
        ASSERT_TRUE( Link( pair, MachinerySettings( CountedNames[ 0 ] ), MachinerySettings( CountedNames[ 0 ] ) ) );
        ASSERT_TRUE( 2 == g_counts[ 0 ].senders );

        ASSERT_FALSE( pair.nodeB.SetSettings( MachinerySettings( "no such machinery" ) ) );
        ASSERT_TRUE( pair.nodeB.GetSettings().plan.machinery == CountedNames[ 0 ] );

        ASSERT_TRUE( pair.nodeB.SetSettings( MachinerySettings( CountedNames[ 1 ] ) ) );
        ASSERT_TRUE( Exchange( pair, 20 ) );
        ASSERT_TRUE( 2 == g_counts[ 0 ].senders && 0 == g_counts[ 1 ].senders );

        DRN::CDRNNode third;
        ASSERT_TRUE( third.SetSettings( MachinerySettings( CountedNames[ 2 ] ) ) );
        DRN::CDRNConnectorPtr connector = third.Connect( DRN::CDRNEndpointList( pair.nodeB.GetListenEndpoints().Get( 0 ) ) );
        ASSERT_TRUE( PumpUntil( pair.recorderB.operationalCount, 2 ) );
        ASSERT_TRUE( 1 == g_counts[ 1 ].senders && 1 == g_counts[ 2 ].senders );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A machinery registered after the settings were set is found, and the last registration of a name wins" )
    try
    {
        ResetCounts();
        DRN::CDRNMachineryFactory& factory = DRN::CDRNGlobal::Instance()->GetMachineryFactory();
        DRN::CDRNNode node;
        ASSERT_TRUE( node.SetSettings( MachinerySettings( "registered later" ) ) );
        ASSERT_FALSE( node.Start() );
        factory.RegisterConcreteFactory( "registered later", &g_countedBalanced );
        ASSERT_TRUE( node.Start() );
        DRN::CDRNNode listener;
        ASSERT_TRUE( listener.SetSettings( MachinerySettings( "registered for a listener" ) ) );
        ASSERT_FALSE( listener.Listen( LoopbackEndpoint( "udp", NextTestPort() ) ) );
        factory.RegisterConcreteFactory( "registered for a listener", &g_countedBalanced );
        ASSERT_TRUE( listener.Listen( LoopbackEndpoint( "udp", NextTestPort() ) ) );
        factory.RegisterConcreteFactory( "registered later", &g_countedSecond );
        DRN::CDRNNodeSettings other = MachinerySettings( "registered later" );
        {
            CLinkedPair pair;
            ASSERT_TRUE( Link( pair, other, other ) );
        }
        ASSERT_TRUE( 0 == g_counts[ 0 ].senders && 2 == g_counts[ 3 ].senders );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The plan is saved and loaded with the settings and copied with them" )
    try
    {
        DRN::CDRNNodeSettings settings;
        settings.plan.preset = "mobile";
        settings.plan.machinery = "latency";
        settings.plan.values.Set( DRN::DRN_PLANVALUE_ACK_DELAY_US, (UInt32) 5000 );
        CORE::CDataNode config( "DRNNodeSettings" );
        ASSERT_TRUE( settings.SaveConfig( config ) );
        DRN::CDRNNodeSettings loaded;
        ASSERT_TRUE( loaded.LoadConfig( config ) );
        ASSERT_TRUE( loaded.plan.preset == "mobile" && loaded.plan.machinery == "latency" );
        ASSERT_TRUE( loaded.plan.values.IsSet( DRN::DRN_PLANVALUE_ACK_DELAY_US ) && 5000 == loaded.plan.values.GetNumber( DRN::DRN_PLANVALUE_ACK_DELAY_US, 0 ) );

        const DRN::CDRNNodeSettings copied( loaded );
        DRN::CDRNNodeSettings assigned;
        assigned = loaded;
        ASSERT_TRUE( copied.plan.machinery == "latency" && assigned.plan.machinery == "latency" && assigned.plan.preset == "mobile" );
        ASSERT_TRUE( assigned.plan.values.IsSet( DRN::DRN_PLANVALUE_ACK_DELAY_US ) );

        CORE::CDataNode* planNode = config.FindChild( "Plan" );
        ASSERT_TRUE( GUCEF_NULL != planNode );
        if ( GUCEF_NULL != planNode )
            planNode->SetAttribute( "noSuchSetting", "1" );
        DRN::CDRNNodeSettings bad;
        ASSERT_FALSE( bad.LoadConfig( config ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Receive limits for a rate are proposed, stay finite, and both sides of a link need the same" )
    try
    {
        DRN::CDRNSecurityPolicy policy;
        const DRN::CDRNSecurityPolicy defaults;
        ASSERT_FALSE( policy.SetLimitsForReceiveRate( 0 ) );
        ASSERT_TRUE( policy == defaults );

        ASSERT_TRUE( policy.SetLimitsForReceiveRate( 125000000 ) );
        ASSERT_TRUE( 156250000 == policy.limits.maxBytesPerSecond && 156250 == policy.limits.maxMessagesPerSecond );
        ASSERT_TRUE( 312500 == policy.anomalies.floodPacketsPerSecond && policy != defaults );
        ASSERT_TRUE( policy.SetLimitsForReceiveRate( 1000 ) );
        ASSERT_TRUE( 1250 == policy.limits.maxBytesPerSecond && 20000 == policy.limits.maxMessagesPerSecond && 10000 == policy.anomalies.floodPacketsPerSecond );
        policy.anomalies.floodPacketsPerSecond = 0;
        ASSERT_TRUE( policy.SetLimitsForReceiveRate( 0xFFFFFFFF ) );
        ASSERT_TRUE( 0xFFFFFFFF == policy.limits.maxBytesPerSecond && 4294968 == policy.limits.maxMessagesPerSecond && 0 == policy.anomalies.floodPacketsPerSecond );

        DRN::CDRNNodeSettings raisedA = MachinerySettings( "throughput" );
        DRN::CDRNNodeSettings raisedB = MachinerySettings( "latency" );
        ASSERT_TRUE( raisedA.securityPolicy.SetLimitsForReceiveRate( 125000000 ) );
        ASSERT_TRUE( raisedB.securityPolicy.SetLimitsForReceiveRate( 125000000 ) );
        {
            CLinkedPair pair;
            ASSERT_TRUE( Link( pair, raisedA, raisedB ) );
            ASSERT_TRUE( 156250 == pair.nodeA.GetLinkSettings().limits.maxMessagesPerSecond );
        }

        // one side only: another policy, and the handshake refuses it
        DRN::CDRNNode raised;
        DRN::CDRNNode other;
        ASSERT_TRUE( raised.SetSettings( raisedA ) && other.SetSettings( MachinerySettings( "throughput" ) ) );
        const DRN::CDRNEndpoint endpoint = LoopbackEndpoint( "udp", NextTestPort() );
        ASSERT_TRUE( raised.Listen( endpoint ) );
        DRN::CDRNConnectorPtr connector = other.Connect( DRN::CDRNEndpointList( endpoint ) );
        CConnectorDone done( connector );
        ASSERT_TRUE( PumpUntil( done, 10000 ) );
        ASSERT_FALSE( connector->HasSucceeded() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
