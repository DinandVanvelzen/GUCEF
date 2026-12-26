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

#include <stdexcept>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CDSTORECODEC_H
#include "CDStoreCodec.h"
#define GUCEF_CORE_CDSTORECODEC_H
#endif /* GUCEF_CORE_CDSTORECODEC_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

#include "TestDRNPlan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

namespace {

/*-------------------------------------------------------------------------*/

/** What goes into one set of link plans, and what came out */
class CPlanInput
{
    public:

    DRN::CDRNSessionSettings session;
    DRN::CDRNPlanSettings settings;
    DRN::CDRNNodeSettings node;
    DRN::TDRNLinkPlanVector links;
    CORE::CString refusal;

    bool Build( void )
    {GUCEF_TRACE;

        return DRN::CDRNPlanBuilder::BuildLinks( session, settings, links, refusal, &node );
    }

    /** Refused, with nothing built and both texts in the reason */
    bool Refused( const char* first, const char* second = "" )
    {GUCEF_TRACE;

        bool refused = !Build() && links.empty() && refusal.HasSubstr( first ) >= 0 && ( '\0' == *second || refusal.HasSubstr( second ) >= 0 );
        if ( !refused )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "expected a refusal with " << first << " and " << second << ", got: " << refusal );
        return refused;
    }

    DRN::CDRNConnectionSettings& Add( const char* name )
    {GUCEF_TRACE;

        settings.m_connections.push_back( DRN::CDRNConnectionSettings( name ) );
        return settings.m_connections.back();
    }

    void Set( DRN::TDRNPlanValue id, UInt64 value )
    {GUCEF_TRACE;

        settings.m_values.Set( id, value );
    }

    void Set( const char* controller )
    {GUCEF_TRACE;

        settings.m_values.Set( DRN::DRN_PLANVALUE_CONTROLLER, CORE::CString( controller ) );
    }
};

/*-------------------------------------------------------------------------*/

/** What goes into one grid plan, and what came out */
class CGridInput
{
    public:

    DRN::CDRNDataGridSettings grid;
    DRN::CDRNGridPlanSettings gridSettings;
    DRN::CDRNPlanSettings settings;
    DRN::CDRNGridPlan plan;
    CORE::CString refusal;

    CGridInput( void )
    {GUCEF_TRACE;

        grid.m_name = "units";
    }

    bool Build( void )
    {GUCEF_TRACE;

        CPlanInput input;
        input.settings = settings;
        if ( !input.Build() )
        {
            refusal = input.refusal;
            return false;
        }
        return DRN::CDRNPlanBuilder::BuildGrid( grid, gridSettings, settings, input.links, plan, refusal );
    }

    bool Refused( const char* first, const char* second = "" )
    {GUCEF_TRACE;

        bool refused = !Build() && refusal.HasSubstr( first ) >= 0 && ( '\0' == *second || refusal.HasSubstr( second ) >= 0 );
        if ( !refused )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "expected a refusal with " << first << " and " << second << ", got: " << refusal );
        return refused;
    }
};

/*-------------------------------------------------------------------------*/

/** A machinery of an application, with a value of its own */
class CPlanTestMachinery : public DRN::CDRNBalancedMachinery
{
    public:

    static UInt64 ackDelay;

    virtual void GetDefaultValues( DRN::CDRNPlanValues& values ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        values.Set( DRN::DRN_PLANVALUE_ACK_DELAY_US, ackDelay, DRN::DRN_PLANORIGIN_DEFAULT );
    }
};
UInt64 CPlanTestMachinery::ackDelay = 1234;

/*-------------------------------------------------------------------------*/

static bool
SameHash( const DRN::TDRNLinkPlanVector& first, const DRN::TDRNLinkPlanVector& second )
{GUCEF_TRACE;

    UInt8 a[ DRN::DRN_HANDSHAKE_HASH_SIZE ];
    UInt8 b[ DRN::DRN_HANDSHAKE_HASH_SIZE ];
    DRN::CDRNPlanBuilder::GetAgreementHash( first, a );
    DRN::CDRNPlanBuilder::GetAgreementHash( second, b );
    return 0 == memcmp( a, b, sizeof( a ) );
}

/*-------------------------------------------------------------------------*/

/** The tree a JSON text stands for, false without the codec */
static bool
ParseJson( const CORE::CString& json, CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryGetJsonCodec( codec ) )
    {
        CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true );
        if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryGetJsonCodec( codec ) )
            return false;
    }
    CORE::CDynamicBuffer text;
    text.CopyFrom( json.ByteSize()-1, json.C_String() );
    CORE::CDynamicBufferAccess access( &text, false );
    return codec->BuildDataTree( &tree, &access );
}

/*-------------------------------------------------------------------------*/

/** A repeatable sequence of numbers */
class CPlanRandom
{
    public:

    UInt32 state;

    explicit CPlanRandom( UInt32 seed ) : state( seed ) {}

    UInt32 Below( UInt32 limit )
    {GUCEF_TRACE;

        state = state * 1664525 + 1013904223;
        return ( state >> 8 ) % limit;
    }

    bool OneIn( UInt32 n )
    {GUCEF_TRACE;

        return 0 == Below( n );
    }
};

/*-------------------------------------------------------------------------*/

static void
RandomValues( CPlanRandom& random, DRN::CDRNPlanValues& values, bool forConnection )
{GUCEF_TRACE;

    static const char* const numbers[] = { "0", "1", "2", "3", "16", "300", "1200", "9000", "70000", "1000", "9999", "15000", "20000", "50000", "250000", "600000", "3000000", "10000000", "60000000", "4294967295", "5000000000" };
    static const char* const controllers[] = { "model", "fixed", "transport", "none", "unknown" };
    for ( UInt32 i=0; i<DRN::DRN_PLANVALUE_COUNT; ++i )
    {
        const DRN::TDRNPlanValue id = (DRN::TDRNPlanValue) i;
        if ( !random.OneIn( forConnection ? 40 : 14 ) || ( forConnection && DRN::CDRNPlanValues::IsGridValue( id ) && !random.OneIn( 8 ) ) )
            continue;
        if ( DRN::DRN_PLANVALUE_PROBE_FROM_OLDEST == id )
            values.Set( id, CORE::CString( random.OneIn( 8 ) ? "7" : ( random.OneIn( 2 ) ? "true" : "false" ) ) );
        else
        if ( DRN::DRN_PLANVALUE_CONTROLLER == id )
            values.Set( id, CORE::CString( controllers[ random.Below( 5 ) ] ) );
        else
            values.Set( id, CORE::CString( numbers[ random.Below( sizeof( numbers ) / sizeof( numbers[ 0 ] ) ) ] ) );
    }
}

/*-------------------------------------------------------------------------*/

static void
RandomInput( CPlanRandom& random, CPlanInput& input )
{GUCEF_TRACE;

    static const char* const presets[] = { "", "", "", "action", "largeworld", "lockstep", "turnbased", "distribution", "datacenter", "mobile", "unknown" };
    static const char* const machineries[] = { "", "", "balanced", "latency", "throughput" };
    static const char* const names[] = { "main", "files", "voice", "extra" };
    static const char* const channels[] = { "udp", "tcp", "websocket" };

    input.settings.m_preset = presets[ random.Below( sizeof( presets ) / sizeof( presets[ 0 ] ) ) ];
    input.settings.m_machinery = machineries[ random.Below( 5 ) ];
    RandomValues( random, input.settings.m_values, false );
    const UInt32 count = random.Below( 4 );
    for ( UInt32 i=0; i<count; ++i )
    {
        DRN::CDRNConnectionSettings& connection = input.Add( names[ random.OneIn( 8 ) ? random.Below( 4 ) : i + 1 ] );
        connection.m_machinery = machineries[ random.Below( 5 ) ];
        if ( random.OneIn( 4 ) )
            connection.m_channel = channels[ random.Below( 3 ) ];
        if ( random.OneIn( 6 ) )
            connection.m_topology = DRN::DRN_CONNECTIONTOPOLOGY_DIRECT;
        if ( random.OneIn( 4 ) )
            connection.m_open = DRN::DRN_CONNECTIONOPEN_AT_JOIN;
        if ( random.OneIn( 3 ) )
        {
            connection.m_yieldTo.clear();
            for ( UInt32 n=random.Below( 3 ); n>0; --n )
                connection.m_yieldTo.push_back( names[ random.Below( 4 ) ] );
        }
        connection.m_closeAfterIdleMs = random.Below( 100000 );
        RandomValues( random, connection.m_values, true );
    }
    if ( random.OneIn( 4 ) )
        input.settings.m_transfersConnection = names[ random.Below( 4 ) ];
    input.session.m_securityPolicy.m_relayOnly = random.OneIn( 8 );
    if ( random.OneIn( 8 ) )
        input.session.m_maxBytesPerSecondPerLink = random.Below( 1000000 );
}

/*-------------------------------------------------------------------------*/

/** Nothing in a set of accepted plans speaks against anything else in it */
static bool
IsWithoutContradictions( const CPlanInput& input )
{GUCEF_TRACE;

    const DRN::TDRNLinkPlanVector& links = input.links;
    if ( links.empty() || !( links[ 0 ].m_name == "main" ) || DRN::DRN_CONNECTIONOPEN_AT_JOIN != links[ 0 ].m_open || DRN::DRN_CONNECTIONTOPOLOGY_AS_SESSION != links[ 0 ].m_topology )
        return false;
    UInt32 carriers = 0;
    for ( UInt32 i=0; i<links.size(); ++i )
    {
        const DRN::CDRNLinkPlan& link = links[ i ];
        const bool isStream = link.m_channel == "tcp" || link.m_channel == "websocket";
        carriers += link.m_carriesTransfers ? 1 : 0;
        if ( link.m_connection != i || DRN::CDRNPlanBuilder::FindConnection( links, link.m_name ) != i )
            return false;
        for ( UInt32 n=0; n<link.m_yieldTo.size(); ++n )
            if ( link.m_yieldTo[ n ] >= links.size() || links[ link.m_yieldTo[ n ] ].m_priority >= link.m_priority )
                return false;
        if ( 0 == link.m_linkTimeoutUs || link.m_echoIntervalUs >= link.m_linkTimeoutUs || link.m_ackDelayUs >= link.m_linkTimeoutUs || link.m_collectDelayUs >= link.m_linkTimeoutUs )
            return false;
        if ( 0 == link.m_maxProbeIntervalUs || link.m_minRetransmitTimeoutUs < 10000 || link.m_minRetransmitTimeoutUs > link.m_maxProbeIntervalUs || 0 == link.m_initialPackets )
            return false;
        if ( 0 == link.m_classWeights[ DRN::DRN_SENDCLASS_INTERACTIVE ] || 0 == link.m_classWeights[ DRN::DRN_SENDCLASS_STATE ] || 0 == link.m_classWeights[ DRN::DRN_SENDCLASS_BACKGROUND ] )
            return false;
        if ( isStream ? ( 0 != link.m_maxPacketSize || link.m_controller == "model" ) : ( link.m_maxPacketSize < 256 || link.m_maxPacketSize > 65507 ) )
            return false;
        if ( input.session.m_securityPolicy.m_relayOnly && DRN::DRN_CONNECTIONTOPOLOGY_DIRECT == link.m_topology )
            return false;
        if ( !DRN::CDRNGlobal::Instance()->GetCongestionControllerFactory().IsConstructible( link.m_controller ) )
            return false;
        for ( UInt32 v=0; v<DRN::DRN_PLANVALUE_COUNT; ++v )
            if ( link.m_values.IsSet( (DRN::TDRNPlanValue) v ) == DRN::CDRNPlanValues::IsGridValue( (DRN::TDRNPlanValue) v ) )
                return false;
    }
    return 1 == carriers;
}

/*-------------------------------------------------------------------------*/

} /* namespace */

/*-------------------------------------------------------------------------*/

void
PerformDRNPlanTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefDRN.Plan" );

    GUCEF_TESTFW_TESTCASE( "A configuration that says nothing about plans behaves as the node settings say" )
    try
    {
        CPlanInput input;
        ASSERT_TRUE( input.Build() );
        const DRN::CDRNLinkPlan& plan = input.links[ 0 ];
        ASSERT_TRUE( 1 == input.links.size() && plan.m_name == "main" && plan.m_machinery == "balanced" && plan.m_controller == "model" );
        ASSERT_TRUE( 2000 == plan.m_ackDelayUs && 16 == plan.m_ackEveryPackets && 50000 == plan.m_minRetransmitTimeoutUs );
        ASSERT_TRUE( 10000000 == plan.m_linkTimeoutUs && 250000 == plan.m_echoIntervalUs && 500000 == plan.m_maxProbeIntervalUs && !plan.m_probeFromOldest );
        ASSERT_TRUE( DRN::DRN_UNLIMITED == plan.m_maxBytesPerSecond && DRN::DRN_UNLIMITED == plan.m_maxStateBytesPerSecond && DRN::DRN_UNLIMITED == plan.m_maxBytesPerTick );
        ASSERT_TRUE( DRN::DRN_PLANORIGIN_MACHINERY == plan.m_values.GetOrigin( DRN::DRN_PLANVALUE_ACK_DELAY_US ) );
        ASSERT_TRUE( DRN::DRN_PLANORIGIN_DEFAULT == plan.m_values.GetOrigin( DRN::DRN_PLANVALUE_ECHO_INTERVAL_US ) );
        ASSERT_TRUE( plan.m_carriesTransfers && plan.m_warnings.IsNULLOrEmpty() );

        CGridInput grid;
        ASSERT_TRUE( grid.Build() );
        ASSERT_TRUE( 50000 == grid.plan.m_sendIntervalUs && DRN::DRN_UNLIMITED == grid.plan.m_maxBytesPerTick && DRN::DRN_UNLIMITED == grid.plan.m_maxBytesPerSecond );
        ASSERT_TRUE( 0 == grid.plan.m_relevanceIntervalUs && !grid.plan.m_values.IsSet( DRN::DRN_PLANVALUE_GRID_RELEVANCE_US ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The settings of node, session and grid are taken over" )
    try
    {
        CPlanInput input;
        input.node.m_ackDelayMs = 7;
        input.node.m_ackEveryPackets = 9;
        input.node.m_minRetransmitTimeoutMs = 70;
        input.node.m_linkTimeoutMs = 4000;
        input.node.m_echoIntervalMs = 90;
        input.session.m_maxBytesPerTickPerLink = 3000;
        input.session.m_maxBytesPerSecondPerLink = 40000;
        input.settings.m_machinery = "latency";
        ASSERT_TRUE( input.Build() );
        const DRN::CDRNLinkPlan& plan = input.links[ 0 ];
        ASSERT_TRUE( 7000 == plan.m_ackDelayUs && 9 == plan.m_ackEveryPackets && 70000 == plan.m_minRetransmitTimeoutUs );
        ASSERT_TRUE( 4000000 == plan.m_linkTimeoutUs && 90000 == plan.m_echoIntervalUs && 3000 == plan.m_maxBytesPerTick );
        // the limit of the session is one of grids and streams, not of the link
        ASSERT_TRUE( 40000 == plan.m_maxStateBytesPerSecond && DRN::DRN_UNLIMITED == plan.m_maxBytesPerSecond );
        ASSERT_TRUE( DRN::DRN_PLANORIGIN_BASE_SETTING == plan.m_values.GetOrigin( DRN::DRN_PLANVALUE_ACK_DELAY_US ) );

        CGridInput grid;
        grid.grid.m_sendRateHz = 100;
        grid.grid.m_maxBytesPerTick = 400;
        grid.grid.m_maxBytesPerSecond = 9000;
        grid.settings.m_preset = "turnbased";
        ASSERT_TRUE( grid.Build() );
        ASSERT_TRUE( 10000 == grid.plan.m_sendIntervalUs && 400 == grid.plan.m_maxBytesPerTick && 9000 == grid.plan.m_maxBytesPerSecond );
        grid.grid.m_sendRateHz = 0;
        ASSERT_TRUE( grid.Build() && 0 == grid.plan.m_sendIntervalUs );
        grid.grid.m_sendRateHz = 20;
        ASSERT_TRUE( grid.Build() && 200000 == grid.plan.m_sendIntervalUs );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Machinery, preset, settings and connection go one before the other and each value keeps its origin" )
    try
    {
        CPlanInput input;
        input.settings.m_preset = "mobile";                   // ack delay 20000, echo 2 s, link timeout 30 s
        input.node.m_echoIntervalMs = 700;
        input.node.m_linkTimeoutMs = 8000;
        input.Set( DRN::DRN_PLANVALUE_LINK_TIMEOUT_US, 9000000 );
        input.Set( DRN::DRN_PLANVALUE_COLLECT_DELAY_US, 11 );
        input.Add( "files" ).m_values.Set( DRN::DRN_PLANVALUE_COLLECT_DELAY_US, (UInt32) 22 );
        ASSERT_TRUE( input.Build() );
        const DRN::CDRNPlanValues& main = input.links[ 0 ].m_values;
        const DRN::CDRNPlanValues& files = input.links[ 1 ].m_values;
        ASSERT_TRUE( DRN::DRN_PLANORIGIN_DEFAULT == main.GetOrigin( DRN::DRN_PLANVALUE_REDUNDANCY ) );
        ASSERT_TRUE( DRN::DRN_PLANORIGIN_MACHINERY == main.GetOrigin( DRN::DRN_PLANVALUE_ACK_EVERY_PACKETS ) );
        ASSERT_TRUE( 20000 == input.links[ 0 ].m_ackDelayUs && DRN::DRN_PLANORIGIN_PRESET == main.GetOrigin( DRN::DRN_PLANVALUE_ACK_DELAY_US ) );
        ASSERT_TRUE( 700000 == input.links[ 0 ].m_echoIntervalUs && DRN::DRN_PLANORIGIN_BASE_SETTING == main.GetOrigin( DRN::DRN_PLANVALUE_ECHO_INTERVAL_US ) );
        ASSERT_TRUE( 9000000 == input.links[ 0 ].m_linkTimeoutUs && DRN::DRN_PLANORIGIN_SETTING == main.GetOrigin( DRN::DRN_PLANVALUE_LINK_TIMEOUT_US ) );
        ASSERT_TRUE( 11 == input.links[ 0 ].m_collectDelayUs && 22 == input.links[ 1 ].m_collectDelayUs );
        ASSERT_TRUE( DRN::DRN_PLANORIGIN_CONNECTION == files.GetOrigin( DRN::DRN_PLANVALUE_COLLECT_DELAY_US ) );

        // the machinery of the connection goes before that of the session, which goes before that of the preset
        input.settings.m_machinery = "throughput";
        input.settings.m_connections[ 0 ].m_machinery = "latency";
        ASSERT_TRUE( input.Build() );
        ASSERT_TRUE( input.links[ 0 ].m_machinery == "throughput" && input.links[ 1 ].m_machinery == "latency" );

        CGridInput grid;
        grid.settings.m_values.Set( DRN::DRN_PLANVALUE_GRID_SEND_INTERVAL_US, (UInt32) 1000 );
        ASSERT_TRUE( grid.Build() && 1000 == grid.plan.m_sendIntervalUs );
        grid.grid.m_sendRateHz = 100;
        ASSERT_TRUE( grid.Build() && 10000 == grid.plan.m_sendIntervalUs );
        grid.gridSettings.m_values.Set( DRN::DRN_PLANVALUE_GRID_SEND_INTERVAL_US, (UInt32) 3000 );
        ASSERT_TRUE( grid.Build() && 3000 == grid.plan.m_sendIntervalUs );
        ASSERT_TRUE( DRN::DRN_PLANORIGIN_CONNECTION == grid.plan.m_values.GetOrigin( DRN::DRN_PLANVALUE_GRID_SEND_INTERVAL_US ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Every preset gives its machinery and its values" )
    try
    {
        CORE::CString::StringVector names;
        DRN::CDRNPlanPresets::GetNames( names );
        ASSERT_TRUE( 7 == names.size() );
        static const char* const presets[] = { "action", "largeworld", "lockstep", "turnbased", "distribution", "datacenter", "mobile" };
        static const char* const machineries[] = { "latency", "balanced", "latency", "balanced", "throughput", "throughput", "balanced" };
        CPlanInput inputs[ 7 ];
        for ( UInt32 i=0; i<7; ++i )
        {
            inputs[ i ].settings.m_preset = presets[ i ];
            ASSERT_TRUE( inputs[ i ].Build() );
            ASSERT_TRUE( inputs[ i ].links[ 0 ].m_machinery == machineries[ i ] );
        }
        ASSERT_TRUE( 2 == inputs[ 0 ].links[ 0 ].m_redundancy && 3 == inputs[ 2 ].links[ 0 ].m_redundancy );
        ASSERT_TRUE( 60000000 == inputs[ 3 ].links[ 0 ].m_linkTimeoutUs && 2000000 == inputs[ 3 ].links[ 0 ].m_echoIntervalUs && 2000000 == inputs[ 3 ].links[ 0 ].m_maxProbeIntervalUs );
        ASSERT_TRUE( 32 == inputs[ 4 ].links[ 0 ].m_initialPackets );
        ASSERT_TRUE( inputs[ 5 ].links[ 0 ].m_controller == "fixed" && 1200 == inputs[ 5 ].links[ 0 ].m_maxPacketSize );
        ASSERT_TRUE( inputs[ 5 ].links[ 0 ].m_warnings.HasSubstr( "fixedBytesPerSecond" ) >= 0 );
        inputs[ 5 ].Set( DRN::DRN_PLANVALUE_FIXED_BYTES_PER_SECOND, 125000000 );
        ASSERT_TRUE( inputs[ 5 ].Build() && inputs[ 5 ].links[ 0 ].m_warnings.IsNULLOrEmpty() );
        ASSERT_TRUE( 30000000 == inputs[ 6 ].links[ 0 ].m_linkTimeoutUs && 2000000 == inputs[ 6 ].links[ 0 ].m_echoIntervalUs );
        ASSERT_TRUE( 20000 == inputs[ 6 ].links[ 0 ].m_ackDelayUs && 2000000 == inputs[ 6 ].links[ 0 ].m_maxProbeIntervalUs );

        CGridInput grid;
        grid.settings.m_preset = "turnbased";
        ASSERT_TRUE( grid.Build() && 200000 == grid.plan.m_sendIntervalUs );
        grid.settings.m_preset = "largeworld";
        grid.gridSettings.m_relevance = true;
        ASSERT_TRUE( grid.Build() && 250000 == grid.plan.m_relevanceIntervalUs );
        ASSERT_TRUE( DRN::DRN_PLANORIGIN_PRESET == grid.plan.m_values.GetOrigin( DRN::DRN_PLANVALUE_GRID_RELEVANCE_US ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The times of loss recovery follow the machinery, and no timeout under 10 ms is taken" )
    try
    {
        static const char* const machineries[] = { "latency", "balanced", "throughput" };
        static const UInt32 intervals[] = { 250000, 500000, 2000000 };
        static const UInt32 timeouts[] = { 15000, 50000, 50000 };
        static const bool fromOldest[] = { true, false, false };
        static const UInt32 steady[] = { 2000000, 0, 0 };
        for ( UInt32 i=0; i<3; ++i )
        {
            CPlanInput input;
            input.settings.m_machinery = machineries[ i ];
            ASSERT_TRUE( input.Build() && intervals[ i ] == input.links[ 0 ].m_maxProbeIntervalUs );
            ASSERT_TRUE( timeouts[ i ] == input.links[ 0 ].m_minRetransmitTimeoutUs && fromOldest[ i ] == input.links[ 0 ].m_probeFromOldest );
            ASSERT_TRUE( steady[ i ] == input.links[ 0 ].m_steadyProbingUs );
            input.settings.m_values.Set( DRN::DRN_PLANVALUE_PROBE_FROM_OLDEST, CORE::CString( fromOldest[ i ] ? "false" : "true" ) );
            ASSERT_TRUE( input.Build() && fromOldest[ i ] != input.links[ 0 ].m_probeFromOldest );
            input.Set( DRN::DRN_PLANVALUE_STEADY_PROBING_US, 700 );
            ASSERT_TRUE( input.Build() && 700 == input.links[ 0 ].m_steadyProbingUs );
            input.Set( DRN::DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, 10000 );
            ASSERT_TRUE( input.Build() && 10000 == input.links[ 0 ].m_minRetransmitTimeoutUs );
            input.Set( DRN::DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, 9999 );
            ASSERT_TRUE( input.Refused( "minRetransmitTimeoutUs = 9999 (setting)", "10 ms" ) );
        }
        {
            CPlanInput low;
            low.node.m_minRetransmitTimeoutMs = 9;
            ASSERT_TRUE( low.Refused( "minRetransmitTimeoutMs of the node settings", "10 ms" ) );
            CPlanInput bad;
            bad.settings.m_values.Set( DRN::DRN_PLANVALUE_PROBE_FROM_OLDEST, CORE::CString( "perhaps" ) );
            ASSERT_TRUE( bad.Refused( "probeFromOldest", "perhaps" ) );
        }
        CPlanInput input;
        input.node.m_minRetransmitTimeoutMs = 900;
        ASSERT_TRUE( input.Build() && 900000 == input.links[ 0 ].m_maxProbeIntervalUs && 900000 == input.links[ 0 ].m_minRetransmitTimeoutUs );
        input.Set( DRN::DRN_PLANVALUE_MAX_PROBE_INTERVAL_US, 800000 );
        ASSERT_TRUE( input.Refused( "minRetransmitTimeoutMs of the node settings", "maxProbeIntervalUs = 800000 (setting)" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Names that do not exist are refused" )
    try
    {
        { CPlanInput i; i.settings.m_preset = "nosuch"; ASSERT_TRUE( i.Refused( "preset", "nosuch" ) ); }
        { CPlanInput i; i.settings.m_machinery = "nosuch"; i.Add( "main" ).m_machinery = "latency"; ASSERT_TRUE( i.Refused( "machinery", "nosuch" ) ); }
        { CPlanInput i; i.Add( "files" ).m_machinery = "nosuch"; ASSERT_TRUE( i.Refused( "machinery", "nosuch" ) ); }
        { CPlanInput i; i.Set( "nosuch" ); ASSERT_TRUE( i.Refused( "controller", "nosuch" ) ); }
        { CPlanInput i; i.Add( "files" ).m_channel = "nosuch"; ASSERT_TRUE( i.Refused( "channel type", "nosuch" ) ); }
        { CPlanInput i; i.settings.m_transfersConnection = "nosuch"; ASSERT_TRUE( i.Refused( "transfers", "nosuch" ) ); }
        { CPlanInput i; i.Add( "files" ).m_yieldTo.push_back( "nosuch" ); ASSERT_TRUE( i.Refused( "files", "nosuch" ) ); }
        { CPlanInput i; i.settings.m_values.Set( DRN::DRN_PLANVALUE_ACK_DELAY_US, CORE::CString( "soon" ) ); ASSERT_TRUE( i.Refused( "ackDelayUs", "soon" ) ); }
        { CPlanInput i; i.settings.m_values.Set( DRN::DRN_PLANVALUE_ACK_DELAY_US, (Int32) -5 ); ASSERT_TRUE( i.Refused( "ackDelayUs", "-5" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_REDUNDANCY, (UInt64) 5000000 * 1000 ); ASSERT_TRUE( i.Refused( "redundancy", "5000000000" ) ); }
        { CGridInput g; g.gridSettings.m_connection = "nosuch"; ASSERT_TRUE( g.Refused( "units", "nosuch" ) ); }
        { CGridInput g; g.gridSettings.m_machinery = "nosuch"; ASSERT_TRUE( g.Refused( "machinery", "nosuch" ) ); }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Connections that cannot be are refused" )
    try
    {
        { CPlanInput i; i.Add( "" ); ASSERT_TRUE( i.Refused( "not a name" ) ); }
        { CPlanInput i; i.Add( "a,b" ); ASSERT_TRUE( i.Refused( "not a name" ) ); }
        { CPlanInput i; i.Add( " a" ); ASSERT_TRUE( i.Refused( "not a name" ) ); }
        { CPlanInput i; i.Add( "files" ); i.Add( "files" ); ASSERT_TRUE( i.Refused( "two connections", "files" ) ); }
        { CPlanInput i; i.Add( "main" ); i.Add( "main" ); ASSERT_TRUE( i.Refused( "two connections", "main" ) ); }
        { CPlanInput i; i.Add( "main" ).m_open = DRN::DRN_CONNECTIONOPEN_ON_DEMAND; ASSERT_TRUE( i.Refused( "main", "open=onDemand" ) ); }
        { CPlanInput i; i.Add( "main" ).m_topology = DRN::DRN_CONNECTIONTOPOLOGY_DIRECT; ASSERT_TRUE( i.Refused( "main", "topology=direct" ) ); }
        { CPlanInput i; i.Add( "files" ).m_topology = DRN::DRN_CONNECTIONTOPOLOGY_DIRECT; i.session.m_securityPolicy.m_relayOnly = true; ASSERT_TRUE( i.Refused( "relayOnly", "files" ) ); }
        { CPlanInput i; i.Add( "files" ).m_channel = "tcp"; i.session.m_securityPolicy.m_allowedChannelTypes.insert( "udp" ); ASSERT_TRUE( i.Refused( "allowedChannelTypes", "files" ) ); }
        { CPlanInput i; i.Add( "files" ).m_yieldTo.push_back( "files" ); ASSERT_TRUE( i.Refused( "yields to itself", "files" ) ); }
        { CPlanInput i; i.Add( "files" ).m_yieldTo.push_back( "main" ); ASSERT_TRUE( i.Refused( "twice", "files" ) ); }
        { CPlanInput i; i.Add( "files" ).m_yieldTo.push_back( "" ); ASSERT_TRUE( i.Refused( "not declared", "files" ) ); }
        { CPlanInput i; i.Add( "main" ).m_yieldTo.push_back( "files" ); i.Add( "files" ); ASSERT_TRUE( i.Refused( "yield to each other", "files" ) ); }
        {
            CPlanInput i;
            i.Add( "a" ).m_yieldTo[ 0 ] = "c";
            i.Add( "b" ).m_yieldTo[ 0 ] = "a";
            i.Add( "c" ).m_yieldTo[ 0 ] = "b";
            ASSERT_TRUE( i.Refused( "yield to each other" ) );
        }
        {
            // declared before what it yields to
            CPlanInput i;
            i.Add( "low" ).m_yieldTo[ 0 ] = "middle";
            i.settings.m_connections[ 0 ].m_yieldTo.push_back( "main" );
            i.Add( "middle" );
            ASSERT_TRUE( i.Build() );
            ASSERT_TRUE( 2 == i.links[ 1 ].m_priority && 1 == i.links[ 2 ].m_priority && 0 == i.links[ 0 ].m_priority );
        }
        {
            CPlanInput i;
            i.Add( "files" ).m_closeAfterIdleMs = 1500;
            i.settings.m_transfersConnection = "files";
            ASSERT_TRUE( i.Build() );
            ASSERT_TRUE( 1500000 == i.links[ 1 ].m_closeAfterIdleUs && 0 == i.links[ 0 ].m_closeAfterIdleUs );
            ASSERT_TRUE( i.links[ 1 ].m_carriesTransfers && !i.links[ 0 ].m_carriesTransfers );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings that exclude each other are refused with both names and where they came from" )
    try
    {
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_LINK_TIMEOUT_US, 0 ); ASSERT_TRUE( i.Refused( "linkTimeoutUs = 0 (setting)" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_MAX_PROBE_INTERVAL_US, 0 ); ASSERT_TRUE( i.Refused( "maxProbeIntervalUs = 0" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_INITIAL_PACKETS, 0 ); ASSERT_TRUE( i.Refused( "initialPackets" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_WEIGHT_INTERACTIVE, 0 ); ASSERT_TRUE( i.Refused( "weightInteractive" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_WEIGHT_STATE, 0 ); ASSERT_TRUE( i.Refused( "weightState" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_WEIGHT_BACKGROUND, 0 ); ASSERT_TRUE( i.Refused( "weightBackground" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_MAX_PACKET_SIZE, 255 ); ASSERT_TRUE( i.Refused( "maxPacketSize" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_MAX_PACKET_SIZE, 65508 ); ASSERT_TRUE( i.Refused( "maxPacketSize" ) ); }
        { CPlanInput i; i.settings.m_preset = "turnbased"; i.Set( DRN::DRN_PLANVALUE_LINK_TIMEOUT_US, 1000000 ); ASSERT_TRUE( i.Refused( "echoIntervalUs = 2000000 (preset \"turnbased\")", "linkTimeoutUs = 1000000 (setting)" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_ACK_DELAY_US, 10000000 ); ASSERT_TRUE( i.Refused( "ackDelayUs", "linkTimeoutUs" ) ); }
        { CPlanInput i; i.Add( "files" ).m_values.Set( DRN::DRN_PLANVALUE_COLLECT_DELAY_US, (UInt32) 10000000 ); ASSERT_TRUE( i.Refused( "collectDelayUs = 10000000 (setting of the connection or grid)", "linkTimeoutUs" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, 3000000 ); i.settings.m_preset = "mobile"; ASSERT_TRUE( i.Refused( "minRetransmitTimeoutUs", "maxProbeIntervalUs" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_MAX_PROBE_INTERVAL_US, 10000000 ); ASSERT_TRUE( i.Refused( "maxProbeIntervalUs", "linkTimeoutUs" ) ); }
        { CPlanInput i; i.Set( DRN::DRN_PLANVALUE_FIXED_BYTES_PER_SECOND, 1000 ); ASSERT_TRUE( i.Refused( "fixedBytesPerSecond", "controller = model" ) ); }
        { CPlanInput i; i.Set( "none" ); i.Set( DRN::DRN_PLANVALUE_FIXED_BYTES_PER_SECOND, 1000 ); ASSERT_TRUE( i.Refused( "fixedBytesPerSecond", "controller = none" ) ); }
        {
            // the controller a connection names goes before a rate of the session
            CPlanInput i;
            i.Set( "fixed" );
            i.Set( DRN::DRN_PLANVALUE_FIXED_BYTES_PER_SECOND, 1000 );
            i.Add( "files" ).m_values.Set( DRN::DRN_PLANVALUE_CONTROLLER, CORE::CString( "model" ) );
            ASSERT_TRUE( i.Build() && 1000 == i.links[ 0 ].m_fixedBytesPerSecond );
        }
        { CPlanInput i; i.Set( "model" ); i.Add( "files" ).m_channel = "tcp"; ASSERT_TRUE( i.Refused( "channel = tcp", "controller = model" ) ); }
        { CPlanInput i; DRN::CDRNConnectionSettings& c = i.Add( "files" ); c.m_channel = "websocket"; c.m_values.Set( DRN::DRN_PLANVALUE_MAX_PACKET_SIZE, (UInt32) 1200 ); ASSERT_TRUE( i.Refused( "channel = websocket", "maxPacketSize" ) ); }
        {
            CPlanInput i;
            i.settings.m_preset = "datacenter";
            i.Add( "files" ).m_channel = "tcp";
            ASSERT_TRUE( i.Build() && 0 == i.links[ 1 ].m_maxPacketSize && i.links[ 1 ].m_controller == "fixed" );
            i.settings.m_preset.Clear();
            ASSERT_TRUE( i.Build() && i.links[ 1 ].m_controller == "transport" );
        }
        {
            // what the node settings have always taken stays taken
            CPlanInput i;
            i.node.m_echoIntervalMs = 60000;
            i.node.m_linkTimeoutMs = 60000;
            ASSERT_TRUE( i.Build() );
            i.node.m_echoIntervalMs = 250;
            i.node.m_linkTimeoutMs = 200;
            ASSERT_TRUE( i.Build() && 200000 == i.links[ 0 ].m_linkTimeoutUs );
        }
        { CPlanInput i; i.Add( "files" ).m_values.Set( DRN::DRN_PLANVALUE_GRID_SEND_INTERVAL_US, (UInt32) 1 ); ASSERT_TRUE( i.Refused( "gridSendIntervalUs", "value of a grid" ) ); }
        { CGridInput g; g.gridSettings.m_values.Set( DRN::DRN_PLANVALUE_ACK_DELAY_US, (UInt32) 1 ); ASSERT_TRUE( g.Refused( "ackDelayUs", "value of a connection" ) ); }
        { CGridInput g; g.gridSettings.m_sendClass = DRN::DRN_SENDCLASS_CONTROL; ASSERT_TRUE( g.Refused( "units", "sendClass" ) ); }
        { CGridInput g; g.grid.m_sendRateHz = 1000001; ASSERT_TRUE( g.Refused( "sendRateHz" ) ); }
        { CGridInput g; g.gridSettings.m_relevance = true; g.settings.m_values.Set( DRN::DRN_PLANVALUE_GRID_RELEVANCE_US, (UInt32) 0 ); ASSERT_TRUE( g.Refused( "relevance = true", "gridRelevanceIntervalUs = 0 (setting)" ) ); }
        { CGridInput g; g.gridSettings.m_values.Set( DRN::DRN_PLANVALUE_GRID_RELEVANCE_US, (UInt32) 5 ); ASSERT_TRUE( g.Refused( "relevance = false", "gridRelevanceIntervalUs = 5" ) ); }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The machinery of an application gives its values, and values that cannot be are refused" )
    try
    {
        static CORE::CTFactory< DRN::CIDRNMachinery, CPlanTestMachinery, MT::CMutex > factory;
        DRN::CDRNGlobal::Instance()->GetMachineryFactory().RegisterConcreteFactory( "plantest", &factory );
        CPlanInput input;
        input.settings.m_machinery = "plantest";
        CPlanTestMachinery::ackDelay = 1234;
        ASSERT_TRUE( input.Build() && 1234 == input.links[ 0 ].m_ackDelayUs && 500000 == input.links[ 0 ].m_maxProbeIntervalUs );
        ASSERT_TRUE( DRN::DRN_PLANORIGIN_MACHINERY == input.links[ 0 ].m_values.GetOrigin( DRN::DRN_PLANVALUE_ACK_DELAY_US ) );
        CPlanTestMachinery::ackDelay = (UInt64) 5000000 * 1000;
        ASSERT_TRUE( input.Refused( "plantest", "ackDelayUs" ) );
        DRN::CDRNGlobal::Instance()->GetMachineryFactory().UnregisterConcreteFactory( "plantest" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A value far from what a machinery is made for is taken and said" )
    try
    {
        CPlanInput input;
        input.settings.m_machinery = "latency";
        input.Set( DRN::DRN_PLANVALUE_COLLECT_DELAY_US, 50000 );
        ASSERT_TRUE( input.Build() && 50000 == input.links[ 0 ].m_collectDelayUs );
        ASSERT_TRUE( input.links[ 0 ].m_warnings.HasSubstr( "collectDelayUs" ) >= 0 && input.links[ 0 ].m_warnings.HasSubstr( "throughput" ) >= 0 );
        input.settings.m_machinery = "throughput";
        input.Set( DRN::DRN_PLANVALUE_ACK_EVERY_PACKETS, 1 );
        ASSERT_TRUE( input.Build() && input.links[ 0 ].m_warnings.HasSubstr( "ackEveryPackets" ) >= 0 && input.links[ 0 ].m_warnings.HasSubstr( "collectDelayUs" ) < 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "All settings come back through a configuration" )
    try
    {
        CPlanInput input;
        input.settings.m_preset = "action";
        input.settings.m_machinery = "balanced";
        input.settings.m_transfersConnection = "files";
        input.Set( DRN::DRN_PLANVALUE_STATE_BYTES_PER_SECOND, (UInt64) 5000000 * 1000 );
        DRN::CDRNConnectionSettings& files = input.Add( "files" );
        files.m_machinery = "throughput";
        files.m_open = DRN::DRN_CONNECTIONOPEN_AT_JOIN;
        files.m_closeAfterIdleMs = 5;
        files.m_topology = DRN::DRN_CONNECTIONTOPOLOGY_DIRECT;
        files.m_channel = "tcp";
        files.m_yieldTo.push_back( "voice" );
        files.m_values.Set( DRN::DRN_PLANVALUE_ALLOWED_QUEUE_US, (UInt32) 77 );
        input.Add( "voice" ).m_yieldTo.clear();

        CORE::CDataNode node( "Plan" );
        ASSERT_TRUE( input.settings.SaveConfig( node ) );
        ASSERT_TRUE( input.settings.SaveConfig( node ) );      // saving again does not add the connections again
        DRN::CDRNPlanSettings loaded;
        ASSERT_TRUE( loaded.LoadConfig( node ) );
        ASSERT_TRUE( loaded.m_preset == "action" && loaded.m_machinery == "balanced" && loaded.m_transfersConnection == "files" );
        ASSERT_TRUE( (UInt64) 5000000 * 1000 == loaded.m_values.GetNumber( DRN::DRN_PLANVALUE_STATE_BYTES_PER_SECOND, 0 ) && 2 == loaded.m_connections.size() );
        const DRN::CDRNConnectionSettings& copy = loaded.m_connections[ 0 ];
        ASSERT_TRUE( copy.m_name == "files" && copy.m_machinery == "throughput" && DRN::DRN_CONNECTIONOPEN_AT_JOIN == copy.m_open && 5 == copy.m_closeAfterIdleMs );
        ASSERT_TRUE( DRN::DRN_CONNECTIONTOPOLOGY_DIRECT == copy.m_topology && copy.m_channel == "tcp" && 2 == copy.m_yieldTo.size() && copy.m_yieldTo[ 1 ] == "voice" );
        ASSERT_TRUE( 77 == copy.m_values.GetNumber( DRN::DRN_PLANVALUE_ALLOWED_QUEUE_US, 0 ) );
        ASSERT_TRUE( loaded.m_connections[ 1 ].m_yieldTo.empty() );

        DRN::CDRNGridPlanSettings grid;
        grid.m_machinery = "latency";
        grid.m_connection = "files";
        grid.m_sendClass = DRN::DRN_SENDCLASS_BACKGROUND;
        grid.m_maxSubscribers = 99;
        grid.m_relevance = true;
        grid.m_values.Set( DRN::DRN_PLANVALUE_GRID_BYTES_PER_TICK, (UInt32) 123 );
        CORE::CDataNode gridNode( "Plan" );
        ASSERT_TRUE( grid.SaveConfig( gridNode ) );
        DRN::CDRNGridPlanSettings gridCopy;
        ASSERT_TRUE( gridCopy.LoadConfig( gridNode ) );
        ASSERT_TRUE( gridCopy.m_machinery == "latency" && gridCopy.m_connection == "files" && DRN::DRN_SENDCLASS_BACKGROUND == gridCopy.m_sendClass );
        ASSERT_TRUE( 99 == gridCopy.m_maxSubscribers && gridCopy.m_relevance && 123 == gridCopy.m_values.GetNumber( DRN::DRN_PLANVALUE_GRID_BYTES_PER_TICK, 0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings come back through JSON" )
    try
    {
        CPlanInput input;
        input.settings.m_preset = "mobile";
        input.settings.m_transfersConnection = "files";
        input.Set( DRN::DRN_PLANVALUE_ACK_EVERY_PACKETS, 12 );
        input.Add( "files" ).m_values.Set( DRN::DRN_PLANVALUE_ALLOWED_QUEUE_US, (UInt32) 77 );
        input.Add( "voice" ).m_yieldTo.clear();
        ASSERT_TRUE( input.Build() );
        const CORE::CString expected = DRN::CDRNPlanBuilder::DescribePlan( input.links, DRN::TDRNGridPlanVector() );

        CORE::CDataNode node;
        ASSERT_TRUE( input.settings.SaveConfig( node ) );
        CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
        CORE::CDataNode probe;
        ASSERT_TRUE( ParseJson( "{}", probe ) );
        ASSERT_TRUE( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryGetJsonCodec( codec ) );
        if ( codec.IsNULL() )
            throw std::runtime_error( "The JSON codec plugin is not loaded" );
        CORE::CDynamicBuffer text;
        CORE::CDynamicBufferAccess access( &text, false );
        ASSERT_TRUE( codec->StoreDataTree( &node, &access ) );
        CORE::CDataNode tree;
        access.Setpos( 0 );
        ASSERT_TRUE( codec->BuildDataTree( &tree, &access ) );
        CPlanInput copy;
        ASSERT_TRUE( copy.settings.LoadConfig( tree ) );
        ASSERT_TRUE( copy.Build() );
        ASSERT_TRUE( expected == DRN::CDRNPlanBuilder::DescribePlan( copy.links, DRN::TDRNGridPlanVector() ) );

        // lists as a person writes them
        static const char* const written[] =
        {
            "{ \"connections\": { \"connection\": [ { \"name\": \"a\" }, { \"name\": \"b\", \"yieldTo\": [ \"main\", \"a\" ] } ] } }",
            "{ \"connections\": [ { \"name\": \"a\" }, { \"name\": \"b\", \"yieldTo\": \"main, a\" } ] }"
        };
        for ( UInt32 i=0; i<2; ++i )
        {
            CORE::CDataNode hand;
            ASSERT_TRUE( ParseJson( written[ i ], hand ) );
            DRN::CDRNPlanSettings loaded;
            ASSERT_TRUE( loaded.LoadConfig( hand ) );
            ASSERT_TRUE( 2 == loaded.m_connections.size() && loaded.m_connections[ 1 ].m_name == "b" );
            ASSERT_TRUE( 2 == loaded.m_connections[ 1 ].m_yieldTo.size() && loaded.m_connections[ 1 ].m_yieldTo[ 1 ] == "a" );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "A configuration with a name or value that does not exist is refused" )
    try
    {
        static const char* const planBad[][ 2 ] = { { "ackDelyUs", "5" }, { "ackDelayUs", "soon" }, { "ackDelayUs", "" }, { "redundancy", "-1" }, { "controller", "" } };
        for ( UInt32 i=0; i<5; ++i )
        {
            CORE::CDataNode node( "Plan" );
            node.SetAttribute( planBad[ i ][ 0 ], CORE::CString( planBad[ i ][ 1 ] ) );
            DRN::CDRNPlanSettings loaded;
            ASSERT_TRUE( !loaded.LoadConfig( node ) );
        }
        static const char* const connectionBad[][ 2 ] = { { "open", "later" }, { "topology", "mesh" }, { "closeAfterIdleMs", "never" }, { "yeildTo", "main" }, { "weightState", "x" } };
        for ( UInt32 i=0; i<5; ++i )
        {
            CORE::CDataNode node( "Plan" );
            CORE::CDataNode* connection = node.AddChild( "connections" )->AddChild( "connection" );
            connection->SetAttribute( "name", CORE::CString( "files" ) );
            connection->SetAttribute( connectionBad[ i ][ 0 ], CORE::CString( connectionBad[ i ][ 1 ] ) );
            DRN::CDRNPlanSettings loaded;
            ASSERT_TRUE( !loaded.LoadConfig( node ) );
        }
        {
            CORE::CDataNode node( "Plan" );
            node.AddChild( "connections" )->AddChild( "conection" );
            DRN::CDRNPlanSettings loaded;
            ASSERT_TRUE( !loaded.LoadConfig( node ) );
        }
        {
            CORE::CDataNode node( "Plan" );
            node.AddChild( "connections" )->AddChild( "connection" );
            DRN::CDRNPlanSettings loaded;
            ASSERT_TRUE( !loaded.LoadConfig( node ) );
        }
        static const char* const gridBad[][ 2 ] = { { "sendClass", "urgent" }, { "maxSubscribers", "many" }, { "relevance", "perhaps" }, { "relevence", "true" } };
        for ( UInt32 i=0; i<4; ++i )
        {
            CORE::CDataNode node( "Plan" );
            node.SetAttribute( gridBad[ i ][ 0 ], CORE::CString( gridBad[ i ][ 1 ] ) );
            DRN::CDRNGridPlanSettings loaded;
            ASSERT_TRUE( !loaded.LoadConfig( node ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Members with old and new versions keep what both have" )
    try
    {
        const UInt32 ranges = DRN::DRN_FEATURE_ACK_RANGES;
        const UInt32 runs = DRN::DRN_FEATURE_GRID_RUNS;
        const UInt32 unknown = 0x80000000;
        static const UInt8 minors[]      = { 0, 5, 6, 7, 7, 9, 7 };
        const UInt32 offered[]           = { ranges, ranges|runs, ranges, ranges|runs, DRN::DRN_FEATURE_CONNECTIONS, ranges|unknown, 0 };
        const UInt32 expected[]          = { 0, 0, 0, ranges|runs, 0, ranges, 0 };
        for ( UInt32 i=0; i<7; ++i )
        {
            DRN::CDRNLinkPlan plan;
            plan.m_features = 0xFFFF;
            DRN::CDRNPlanBuilder::Negotiate( ranges|runs, minors[ i ], offered[ i ], plan );
            ASSERT_TRUE( expected[ i ] == plan.m_features && minors[ i ] == plan.m_peerMinor );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The agreement hash is equal exactly when members can work together" )
    try
    {
        CPlanInput first;
        first.Add( "files" );
        first.Add( "voice" ).m_yieldTo.push_back( "files" );
        ASSERT_TRUE( first.Build() );

        // another order, other local choices
        CPlanInput same;
        DRN::CDRNConnectionSettings& voice = same.Add( "voice" );
        voice.m_yieldTo[ 0 ] = "files";
        voice.m_yieldTo.push_back( "main" );
        voice.m_machinery = "latency";
        voice.m_open = DRN::DRN_CONNECTIONOPEN_AT_JOIN;
        same.Add( "files" ).m_closeAfterIdleMs = 1;
        same.settings.m_preset = "mobile";
        same.settings.m_transfersConnection = "files";
        same.node.m_ackDelayMs = 2;
        ASSERT_TRUE( same.Build() );
        ASSERT_TRUE( SameHash( first.links, same.links ) );

        for ( UInt32 i=0; i<5; ++i )
        {
            CPlanInput other;
            other.settings = first.settings;
            switch ( i )
            {
                case 0: other.settings.m_connections[ 0 ].m_name = "other"; other.settings.m_connections[ 1 ].m_yieldTo[ 1 ] = "other"; break;
                case 1: other.settings.m_connections[ 0 ].m_topology = DRN::DRN_CONNECTIONTOPOLOGY_DIRECT; break;
                case 2: other.settings.m_connections[ 0 ].m_channel = "tcp"; break;
                case 3: other.settings.m_connections[ 1 ].m_yieldTo.pop_back(); break;
                default: other.Add( "extra" ); break;
            }
            ASSERT_TRUE( other.Build() );
            ASSERT_TRUE( !SameHash( first.links, other.links ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "The description names every value and where it came from" )
    try
    {
        CPlanInput input;
        input.settings.m_preset = "mobile";
        input.node.m_echoIntervalMs = 900;
        input.Add( "files" ).m_machinery = "throughput";
        input.settings.m_transfersConnection = "files";
        ASSERT_TRUE( input.Build() );
        DRN::CDRNPlanBuilder::Negotiate( DRN::DRN_FEATURE_ACK_RANGES, 7, DRN::DRN_FEATURE_ACK_RANGES, input.links[ 0 ] );
        CGridInput grid;
        grid.grid.m_valueType = CORE::DATATABLE_TYPE_FLOAT32;
        grid.grid.m_sendRateHz = 30;
        ASSERT_TRUE( grid.Build() );
        DRN::TDRNGridPlanVector grids;
        grids.push_back( grid.plan );
        const CORE::CString text = DRN::CDRNPlanBuilder::DescribePlan( input.links, grids );
        static const char* const expected[] =
        {
            "connection \"main\": machinery balanced, controller model", "preset mobile", "opened at the join", "channel of the session",
            "yields to nobody", "connection \"files\": machinery throughput", "opened on demand, closed after 30000 ms", "yields to \"main\"; carries the transfers",
            "peer: protocol minor 7", "ackDelayUs = 20000 (preset \"mobile\")", "echoIntervalUs = 900000 (echoIntervalMs of the node settings)",
            "allowedQueueUs = 25000 (machinery)", "redundancy = 0 (default)", "maxBytesPerSecond = 0 (default) no limit", "probeFromOldest = false (default)", "steadyProbingUs = 0 (default)",
            "grid \"units\": machinery balanced, connection \"main\", send class state", "values of type", "relevance off",
            "gridSendIntervalUs = 33333 (sendRateHz of the grid settings)"
        };
        for ( UInt32 i=0; i<sizeof( expected ) / sizeof( expected[ 0 ] ); ++i )
        {
            if ( text.HasSubstr( expected[ i ] ) < 0 )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "not described: " << expected[ i ] << "\n" << text );
            ASSERT_TRUE( text.HasSubstr( expected[ i ] ) >= 0 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Thousands of random settings are refused with a reason or give plans without contradictions" )
    try
    {
        CPlanRandom random( 8191 );
        UInt32 accepted = 0;
        UInt32 refused = 0;
        UInt32 failures = 0;
        for ( UInt32 round=0; round<6000 && failures < 5; ++round )
        {
            CPlanInput input;
            RandomInput( random, input );
            DRN::TDRNLinkPlanVector links;
            CORE::CString refusal;
            const bool built = DRN::CDRNPlanBuilder::BuildLinks( input.session, input.settings, links, refusal );
            bool good = built ? refusal.IsNULLOrEmpty() : links.empty() && !refusal.IsNULLOrEmpty();
            input.links = links;
            if ( built )
                good = good && IsWithoutContradictions( input );
            built ? ++accepted : ++refused;

            // the same settings read back from a configuration give the same result; what a configuration does not take, is not built either
            CORE::CDataNode node( "Plan" );
            DRN::CDRNPlanSettings loaded;
            DRN::TDRNLinkPlanVector loadedLinks;
            CORE::CString loadedRefusal;
            good = input.settings.SaveConfig( node ) && good;
            if ( loaded.LoadConfig( node ) )
            {
                good = built == DRN::CDRNPlanBuilder::BuildLinks( input.session, loaded, loadedLinks, loadedRefusal ) && good;
                good = DRN::CDRNPlanBuilder::DescribePlan( links, DRN::TDRNGridPlanVector() ) == DRN::CDRNPlanBuilder::DescribePlan( loadedLinks, DRN::TDRNGridPlanVector() ) && good;
                good = good && refusal == loadedRefusal;
            }
            else
            {
                good = !built && good;
            }
            if ( !good )
            {
                ++failures;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "round " << round << ": " << refusal << " / " << loadedRefusal << "\n" <<
                                 DRN::CDRNPlanBuilder::DescribePlan( links, DRN::TDRNGridPlanVector() ) );
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "plan: " << accepted << " accepted, " << refused << " refused" );
        ASSERT_TRUE( 0 == failures );
        ASSERT_TRUE( accepted > 500 && refused > 500 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
